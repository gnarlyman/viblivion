#include "OBSE/obse_prefix.h"
// The run-time half of OBSE's script hooks. The patches themselves are gone: the game calls in directly
// (Script::ParseParameters, ScriptCompiler::Compile; see OBSE/Hooks.h).
#include "OBSE/Hooks_Script.h"
#include "OBSE/GameAPI.h"
#include "OBSE/ScriptUtils.h"
#include "OBSE/Hooks.h"
#include "OBSE/common/ICriticalSection.h"
#include <stack>
#include <vector>

static UInt32 s_parsingExpressionDepth = 0;

bool ParsingExpression()
{
	return s_parsingExpressionDepth > 0;
}

bool OBSEHooks::ParsingNestedFunction()
{
	return s_parsingExpressionDepth > 0;
}

// StandardCompile skips its end-of-line check while this runs (OBSE patched the check out)
bool ParseNestedFunction(SCRIPT_FUNCTION* cmd, ScriptLineBuffer* lineBuf, ScriptBuffer* scriptBuf)
{
	s_parsingExpressionDepth++;
	bool bParsed = cmd->pCompileFunction(cmd->sParamCount, cmd->pParameters, lineBuf, scriptBuf);
	if (s_parsingExpressionDepth > 0)
		s_parsingExpressionDepth--;
	return bParsed;
}

static std::stack<UInt8*> s_loopStartOffsets;

void RegisterLoopStart(UInt8* offsetPtr)
{
	s_loopStartOffsets.push(offsetPtr);
}

bool HandleLoopEnd(UInt32 offsetToEnd)
{
	if (!s_loopStartOffsets.size())
		return false;

	UInt8* startPtr = s_loopStartOffsets.top();
	s_loopStartOffsets.pop();

	*((UInt32*)startPtr) = offsetToEnd;
	return true;
}

// the activation recursion limit is the game's own; nothing to reset
void ResetActivationRecurseDepth()
{
}

TESObjectREFR* GetExecutingScriptRefr()
{
	ExtractArgsOverride::ExecutingScriptContext* context = ExtractArgsOverride::GetCurrentContext();
	return context ? context->callingRef : NULL;
}

namespace CompilerOverride { static void Reset(); }

// ScriptCompiler::Compile: OBSE's HandleBeginCompile
bool OBSEHooks::BeginCompile(ScriptCompileData* buf)
{
	s_parsingExpressionDepth = 0;
	CompilerOverride::Reset();
	// empty out the loop stack
	while (s_loopStartOffsets.size())
		s_loopStartOffsets.pop();

	// check array variables in set statements, loop structure and ResetAllVariables on string/array scripts
	return PrecompileScript(buf);
}

namespace CompilerOverride {
	static bool s_overridden;		// block being compiled has the override
	static Mode s_currentMode = kOverride_BlockType;

	bool IsActive()
	{
		return s_overridden;
	}

	static void Reset()
	{
		s_overridden = false;
		s_currentMode = kOverride_BlockType;
	}

	// plugin commands with the default parser keep the game's own parsing
	bool Cmd_Plugin_Default_Parse(UInt16 numParams, const ParamInfo* params, ScriptLineBuffer* lineBuf, ScriptBuffer* scriptBuf)
	{
		bool bOverride = s_overridden;
		s_overridden = false;
		bool result = Cmd_Default_Parse(numParams, params, lineBuf, scriptBuf);
		s_overridden = bOverride;
		return result;
	}

	// writes a call to @PushExecutionContext / @PopExecutionContext with no arguments
	static bool WriteContextCmd(ScriptCompileData* buf, const char* cmdName)
	{
		if (buf->uiOutputOffset + 4 + 10 >= 0x4000) {
			ScriptCompiler::ScriptError(buf, "MAX_SCRIPT_SIZE exceeded.");
			return false;
		}
		SCRIPT_FUNCTION* cmd = g_scriptCommands.GetByName(cmdName);
		*(UInt16*)(buf->pOutput + buf->uiOutputOffset) = (UInt16)cmd->eOutput;
		*(UInt16*)(buf->pOutput + buf->uiOutputOffset + 2) = 0;
		buf->uiOutputOffset += 4;
		return true;
	}
}

const char* OBSEHooks::CompileBlockName(const char* name)
{
	CompilerOverride::s_overridden = name[0] == '_';
	return CompilerOverride::s_overridden ? name + 1 : name;
}

bool OBSEHooks::CompileOverrideParams(UInt16 count, const SCRIPT_PARAMETER* params, SCRIPT_LINE* line, ScriptCompileData* buf, bool& result)
{
	if (!CompilerOverride::s_overridden)
		return false;
	// the mode stands where the game stores the argument count; ExtractArgs recognises it
	line->uiOffset = 0;
	line->Write16(CompilerOverride::s_currentMode);
	ExpressionParser parser(buf, line);
	result = parser.ParseArgs(params, count, false);
	return true;
}

bool OBSEHooks::CompileBlockBegun(ScriptCompileData* buf)
{
	if (!CompilerOverride::s_overridden)
		return true;
	// commands in the block get the script's calling ref from the context
	CompilerOverride::s_currentMode = CompilerOverride::kOverride_Command;
	return CompilerOverride::WriteContextCmd(buf, "@PushExecutionContext");
}

bool OBSEHooks::CompileBlockEnd(ScriptCompileData* buf)
{
	if (!CompilerOverride::s_overridden)
		return true;
	CompilerOverride::s_currentMode = CompilerOverride::kOverride_BlockType;
	return CompilerOverride::WriteContextCmd(buf, "@PopExecutionContext");
}

namespace ExtractArgsOverride {
	static std::vector<ExecutingScriptContext*>	s_stack;
	static ICriticalSection s_critSection;

	ExecutingScriptContext::ExecutingScriptContext(TESObjectREFR* thisObj, TESObjectREFR* container, UInt16 opcode)
	{
		callingRef = thisObj;
		containerRef = container;
		cmdOpcode = opcode;
		threadID = GetCurrentThreadId();
	}

	ExecutingScriptContext* PushContext(TESObjectREFR* thisObj, TESObjectREFR* containerObj, UInt8* scriptData, UInt32& offset)
	{
		UInt16* opcodePtr = (UInt16*)(scriptData + offset - 4);
		ExecutingScriptContext* context = new ExecutingScriptContext(thisObj, containerObj, *opcodePtr);

		s_critSection.Enter();
		s_stack.push_back(context);
		s_critSection.Leave();

		return context;
	}

	bool PopContext()
	{
		DWORD curThreadID = GetCurrentThreadId();
		bool popped = false;

		s_critSection.Enter();
		for (std::vector<ExecutingScriptContext*>::reverse_iterator iter = s_stack.rbegin(); iter != s_stack.rend(); ++iter) {
			ExecutingScriptContext* context = *iter;
			if (context->threadID == curThreadID) {
				delete context;
				s_stack.erase((++iter).base());
				popped = true;
				break;
			}
		}
		s_critSection.Leave();

		return popped;
	}

	ExecutingScriptContext* GetCurrentContext()
	{
		ExecutingScriptContext* context = NULL;
		DWORD curThreadID = GetCurrentThreadId();

		s_critSection.Enter();
		for (SInt32 i = (SInt32)s_stack.size() - 1; i >= 0; i--) {
			if (s_stack[i]->threadID == curThreadID) {
				context = s_stack[i];
				break;
			}
		}
		s_critSection.Leave();

		return context;
	}

	UInt32 GetContextDepthForCurrentThread()
	{
		DWORD curThreadID = GetCurrentThreadId();
		UInt32 count = 0;

		s_critSection.Enter();
		for (ExecutingScriptContext* ctx : s_stack) {
			if (ctx->threadID == curThreadID)
				count++;
		}
		s_critSection.Leave();

		return count;
	}

	void UnwindContextsTo(UInt32 targetDepth)
	{
		DWORD curThreadID = GetCurrentThreadId();

		s_critSection.Enter();
		UInt32 count = 0;
		for (ExecutingScriptContext* ctx : s_stack) {
			if (ctx->threadID == curThreadID)
				count++;
		}
		while (count > targetDepth) {
			bool erased = false;
			for (std::vector<ExecutingScriptContext*>::reverse_iterator iter = s_stack.rbegin(); iter != s_stack.rend(); ++iter) {
				ExecutingScriptContext* context = *iter;
				if (context->threadID == curThreadID) {
					delete context;
					s_stack.erase((++iter).base());
					count--;
					erased = true;
					break;
				}
			}
			if (!erased)
				break;
		}
		s_critSection.Leave();
	}

	bool ExtractArgs(const ParamInfo* paramInfo, UInt8* scriptData, Script* scriptObj, ScriptEventList* eventList, UInt32& opcodeOffset,
		va_list varArgs, bool bConvertTESForms, UInt16 numArgs)
	{
		// get thisObj and containerObj from currently executing script context, if available
		TESObjectREFR* thisObj = NULL;
		TESObjectREFR* containingObj = NULL;
		if (numArgs == CompilerOverride::kOverride_Command) {
			// context should be available
			ExecutingScriptContext* context = GetCurrentContext();
			if (!context) {
				_MESSAGE("ERROR: Could not get execution context in DoExtractExtendedArgs()");
				return false;
			}
			else {
				thisObj = context->callingRef;
				containingObj = context->containerRef;
			}
		}

		double dummyResult = 0;
		ExpressionEvaluator eval(paramInfo, (const char*)scriptData, thisObj, containingObj, scriptObj, eventList, dummyResult, opcodeOffset);
		return eval.ExtractDefaultArgs(varArgs, bConvertTESForms);
	}

	bool ExtractFormattedString(const ParamInfo* paramInfo, UInt8* scriptData, Script* scriptObj, ScriptEventList* eventList,
		UInt32& opcodeOffset, va_list varArgs, UInt32 fmtStringPos, char* fmtStringOut, UInt32 maxParams)
	{
		ExecutingScriptContext* context = GetCurrentContext();
		if (!context) {
			g_ErrOut.Show("ERROR: Could not get execution context in ExtractFormattedString()");
			return false;
		}

		double dummyResult = 0;
		ExpressionEvaluator eval(paramInfo, (const char*)scriptData, context->callingRef, context->containerRef, scriptObj, eventList,
			dummyResult, opcodeOffset);
		return eval.ExtractFormatStringArgs(varArgs, fmtStringPos, fmtStringOut, maxParams);
	}
}

// Script::ParseParameters: arguments compiled with the override (a negative count, already read)
bool OBSEHooks::ExtractArgsOverride(SInt16 asNumArgs, const SCRIPT_PARAMETER* apParams, const char* apData, UInt32& auiOffset,
	Script* apScript, ScriptLocals* apLocals, va_list aArgs)
{
	// the offset is past the mode word, at the expression args' count byte
	return ExtractArgsOverride::ExtractArgs(apParams, (UInt8*)apData, apScript, apLocals, auiOffset, aArgs, true, (UInt16)asNumArgs);
}
