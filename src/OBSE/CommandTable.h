// OBSE commands are ordinary SCRIPT_FUNCTION entries: CommandInfo is OBSE's declaration record, CommandTable
// turns it into the table entry GetFunctionDef returns.
#pragma once
#include "OBSE/obse_prefix.h"
#include <vector>
#include <map>
#include <fstream>

typedef SCRIPT_PARAMETER ParamInfo;

// Vanilla parameter types, plus OBSE's extensions (0x26 and up).
constexpr SCRIPT_PARAM_TYPE kParamType_String = SCRIPT_PARAM_CHAR;
constexpr SCRIPT_PARAM_TYPE kParamType_Integer = SCRIPT_PARAM_INT;
constexpr SCRIPT_PARAM_TYPE kParamType_Float = SCRIPT_PARAM_FLOAT;
constexpr SCRIPT_PARAM_TYPE kParamType_InventoryObject = SCRIPT_PARAM_INVENTORY_OBJECT;
constexpr SCRIPT_PARAM_TYPE kParamType_ObjectRef = SCRIPT_PARAM_OBJECTREF;
constexpr SCRIPT_PARAM_TYPE kParamType_ActorValue = SCRIPT_PARAM_ACTOR_VALUE;
constexpr SCRIPT_PARAM_TYPE kParamType_Actor = SCRIPT_PARAM_ACTOR;
constexpr SCRIPT_PARAM_TYPE kParamType_SpellItem = SCRIPT_PARAM_SPELL_ITEM;
constexpr SCRIPT_PARAM_TYPE kParamType_Axis = SCRIPT_PARAM_AXIS;
constexpr SCRIPT_PARAM_TYPE kParamType_Cell = SCRIPT_PARAM_CELL;
constexpr SCRIPT_PARAM_TYPE kParamType_AnimationGroup = SCRIPT_PARAM_ANIM_GROUP;
constexpr SCRIPT_PARAM_TYPE kParamType_MagicItem = SCRIPT_PARAM_MAGIC_ITEM;
constexpr SCRIPT_PARAM_TYPE kParamType_Sound = SCRIPT_PARAM_SOUND;
constexpr SCRIPT_PARAM_TYPE kParamType_Topic = SCRIPT_PARAM_TOPIC;
constexpr SCRIPT_PARAM_TYPE kParamType_Quest = SCRIPT_PARAM_QUEST;
constexpr SCRIPT_PARAM_TYPE kParamType_Race = SCRIPT_PARAM_RACE;
constexpr SCRIPT_PARAM_TYPE kParamType_Class = SCRIPT_PARAM_CLASS;
constexpr SCRIPT_PARAM_TYPE kParamType_Faction = SCRIPT_PARAM_FACTION;
constexpr SCRIPT_PARAM_TYPE kParamType_Sex = SCRIPT_PARAM_SEX;
constexpr SCRIPT_PARAM_TYPE kParamType_Global = SCRIPT_PARAM_GLOBAL;
constexpr SCRIPT_PARAM_TYPE kParamType_Furniture = SCRIPT_PARAM_FURNITURE;
constexpr SCRIPT_PARAM_TYPE kParamType_TESObject = SCRIPT_PARAM_OBJECT;
constexpr SCRIPT_PARAM_TYPE kParamType_VariableName = SCRIPT_PARAM_SCRIPT_VAR;
constexpr SCRIPT_PARAM_TYPE kParamType_QuestStage = SCRIPT_PARAM_STAGE;
constexpr SCRIPT_PARAM_TYPE kParamType_MapMarker = SCRIPT_PARAM_MAP_MARKER;
constexpr SCRIPT_PARAM_TYPE kParamType_ActorBase = SCRIPT_PARAM_ACTOR_BASE;
constexpr SCRIPT_PARAM_TYPE kParamType_Container = SCRIPT_PARAM_CONTAINER_REF;
constexpr SCRIPT_PARAM_TYPE kParamType_WorldSpace = SCRIPT_PARAM_WORLD;
constexpr SCRIPT_PARAM_TYPE kParamType_CrimeType = SCRIPT_PARAM_CRIME_TYPE;
constexpr SCRIPT_PARAM_TYPE kParamType_AIPackage = SCRIPT_PARAM_PACKAGE;
constexpr SCRIPT_PARAM_TYPE kParamType_CombatStyle = SCRIPT_PARAM_COMBAT_STYLE;
constexpr SCRIPT_PARAM_TYPE kParamType_MagicEffect = SCRIPT_PARAM_MAGIC_EFFECT;
constexpr SCRIPT_PARAM_TYPE kParamType_Birthsign = SCRIPT_PARAM_BIRTH;
constexpr SCRIPT_PARAM_TYPE kParamType_FormType = SCRIPT_PARAM_FORM_TYPE;
constexpr SCRIPT_PARAM_TYPE kParamType_WeatherID = SCRIPT_PARAM_WEATHER;
constexpr SCRIPT_PARAM_TYPE kParamType_NPC = SCRIPT_PARAM_NPC;
constexpr SCRIPT_PARAM_TYPE kParamType_Owner = SCRIPT_PARAM_OWNER;
constexpr SCRIPT_PARAM_TYPE kParamType_EffectShader = SCRIPT_PARAM_SHADER_EFFECT;
constexpr SCRIPT_PARAM_TYPE kParamType_StringVar = SCRIPT_PARAM_INT;
constexpr SCRIPT_PARAM_TYPE kParamType_Array = (SCRIPT_PARAM_TYPE)0x26;	// only with the compiler override
constexpr SCRIPT_PARAM_TYPE kParamType_Climate = (SCRIPT_PARAM_TYPE)0x27;

typedef ScriptLocals ScriptEventList;
typedef SCRIPT_LINE ScriptLineBuffer;
typedef ScriptCompileData ScriptBuffer;

// OBSE's names for the SCRIPT_FUNCTION_ARGS; result and the data offset are references, as in the game.
#define COMMAND_ARGS const ParamInfo* paramInfo, const char* arg1, TESObjectREFR* thisObj, TESObjectREFR* contObj, \
	Script* scriptObj, ScriptEventList* eventList, double& result, UInt32& opcodeOffset
#define PASS_COMMAND_ARGS paramInfo, arg1, thisObj, contObj, scriptObj, eventList, result, opcodeOffset
#define PASS_EXTRACT_ARGS paramInfo, arg1, opcodeOffset, thisObj, contObj, scriptObj, eventList
#define COMMAND_ARGS_EVAL TESObjectREFR* thisObj, void* arg1, void* arg2, double& result
#define PASS_CMD_ARGS_EVAL thisObj, arg1, arg2, result

typedef bool (*Cmd_Execute)(COMMAND_ARGS);
typedef bool (*Cmd_Parse)(UInt16 numParams, const ParamInfo* paramInfo, ScriptLineBuffer* lineBuf, ScriptBuffer* scriptBuf);
typedef bool (*Cmd_Eval)(COMMAND_ARGS_EVAL);

bool Cmd_Default_Execute(COMMAND_ARGS);
bool Cmd_Unported_Execute(COMMAND_ARGS);
bool Cmd_Default_Parse(UInt16 numParams, const ParamInfo* paramInfo, ScriptLineBuffer* lineBuf, ScriptBuffer* scriptBuf);
bool Cmd_Default_Eval(COMMAND_ARGS_EVAL);

#define HANDLER(x)	x
#define HANDLER_PARSE(x) Cmd_Default_Parse
#define HANDLER_EVAL(x)	x

#define CommandInfo_Deprecated 0x8000

// OBSE's command declaration record; field order matches OBSE's initializers.
struct CommandInfo
{
	const char* longName;
	const char* shortName;
	UInt32		opcode;
	const char* helpText;
	UInt16		needsParent;
	UInt16		numParams;
	ParamInfo*	params;
	Cmd_Execute	execute;
	Cmd_Parse	parse;
	Cmd_Eval	eval;
	UInt32		flags;
};

#define DEFINE_COMMAND_CONDITIONAL(name, description, refRequired, numParams, paramInfo) \
	CommandInfo (kCommandInfo_ ## name) = { #name, "", 0, #description, refRequired, numParams, paramInfo, \
		HANDLER(Cmd_ ## name ## _Execute), Cmd_Default_Parse, HANDLER_EVAL(Cmd_ ## name ## _Eval), 0 };

#define DEFINE_COMMAND_CONDITIONAL_ALTNAME(name, altname, description, refRequired, numParams, paramInfo) \
	CommandInfo (kCommandInfo_ ## name) = { #name, #altname, 0, #description, refRequired, numParams, paramInfo, \
		HANDLER(Cmd_ ## name ## _Execute), Cmd_Default_Parse, HANDLER_EVAL(Cmd_ ## name ## _Eval), 0 };

#define DEFINE_COMMAND(name, description, refRequired, numParams, paramInfo) \
	CommandInfo (kCommandInfo_ ## name) = { #name, "", 0, #description, refRequired, numParams, paramInfo, \
		HANDLER(Cmd_ ## name ## _Execute), Cmd_Default_Parse, NULL, 0 };

#define DEFINE_COMMAND_DEPRECATED(name, description, refRequired, numParams, paramInfo) \
	CommandInfo (kCommandInfo_ ## name) = { #name, "", 0, #description, refRequired, numParams, paramInfo, \
		HANDLER(Cmd_ ## name ## _Execute), Cmd_Default_Parse, NULL, CommandInfo_Deprecated };

#define DEFINE_CMD_COND(name, description, refRequired, paramInfo) \
	CommandInfo (kCommandInfo_ ## name) = { #name, "", 0, #description, refRequired, \
		SIZEOF_ARRAY(paramInfo, ParamInfo), paramInfo, HANDLER(Cmd_ ## name ## _Execute), Cmd_Default_Parse, \
		HANDLER_EVAL(Cmd_ ## name ## _Eval), 1 };

#define DEFINE_COMMAND_PLUGIN(name, description, refRequired, numParams, paramInfo) \
	CommandInfo (kCommandInfo_ ## name) = { #name, "", 0, #description, refRequired, numParams, paramInfo, \
		HANDLER(Cmd_ ## name ## _Execute), NULL, NULL, 0 };

#define DEFINE_CMD_ALT(name, altName, description, refRequired, paramInfo) \
	CommandInfo (kCommandInfo_ ## name) = { #name, #altName, 0, #description, refRequired, \
		SIZEOF_ARRAY(paramInfo, ParamInfo), paramInfo, HANDLER(Cmd_ ## name ## _Execute), Cmd_Default_Parse, NULL, 0 };

// OBSE records return types for every command, as the result can't be told apart at run time.
enum CommandReturnType : UInt8
{
	kRetnType_Default,
	kRetnType_Form,
	kRetnType_String,
	kRetnType_Array,
	kRetnType_ArrayIndex,
	kRetnType_Ambiguous,

	kRetnType_Max
};

const UInt32 kObseOpCodeStart = 0x1400;

struct PluginInfo;

class CommandTable
{
public:
	CommandTable();
	~CommandTable();

	static void	Init(void);

	void	Read(SCRIPT_FUNCTION* start, SCRIPT_FUNCTION* end);
	void	Add(CommandInfo* info, CommandReturnType retnType = kRetnType_Default, UInt32 parentPluginOpcodeBase = 0);
	void	Add(const SCRIPT_FUNCTION& cmd, CommandReturnType retnType = kRetnType_Default);
	void	PadTo(UInt32 id, CommandInfo* info = NULL);
	bool	Replace(UInt32 opcodeToReplace, CommandInfo* replaceWith);
	void	SetBaseID(UInt32 id) { m_baseID = id; m_curID = id; }

	void	Dump(void);

	SCRIPT_FUNCTION* GetStart(void);
	SCRIPT_FUNCTION* GetEnd(void);

	SCRIPT_FUNCTION* GetByName(const char* name);
	SCRIPT_FUNCTION* GetByOpcode(UInt32 opcode);
	UInt32 GetPluginBase(const SCRIPT_FUNCTION* cmd) const;

	UInt32	GetMaxID(void) { return m_baseID + (UInt32)m_commands.size(); }
	void	SetCurID(UInt32 id) { m_curID = id; }
	UInt32	GetCurID(void) { return m_curID; }

	CommandReturnType	GetReturnType(const SCRIPT_FUNCTION* cmd);
	void				SetReturnType(UInt32 opcode, CommandReturnType retnType);

	UInt32				GetRequiredOBSEVersion(const SCRIPT_FUNCTION* cmd);
	PluginInfo*			GetParentPlugin(const SCRIPT_FUNCTION* cmd);
	bool				IsDeprecated(const SCRIPT_FUNCTION* cmd);

private:
	// entries are allocated one by one so the SCRIPT_FUNCTION pointers handed out stay valid
	typedef std::vector<SCRIPT_FUNCTION*>			CommandList;
	typedef std::map<UInt32, CommandReturnType>	OpcodeReturnTypeMap;

	CommandList	m_commands;

	UInt32		m_baseID;
	UInt32		m_curID;

	OpcodeReturnTypeMap	m_returnTypes;
	std::map<UInt32, UInt32> m_pluginBases;
	std::map<UInt32, UInt32>	m_flags;		// opcode to OBSE CommandInfo flags
	std::map<UInt32, UInt32>	m_parentPlugins;	// opcode to parent plugin opcode base

	std::vector<UInt32>	m_opcodesByRelease;	// first opcode of each OBSE release, from v0008

	void	RecordReleaseVersion(void);
	SCRIPT_FUNCTION* Slot(UInt32 opcode);
};

extern CommandTable	g_consoleCommands;
extern CommandTable	g_scriptCommands;

void ImportConsoleCommand(const char* name);

const char* SimpleStringForParamType(UInt32 paramType);
const char* StringForParamType(UInt32 paramType);
bool IsParamOptionalCallingRef(UInt32 paramType);
