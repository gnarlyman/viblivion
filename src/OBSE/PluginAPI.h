#include "OBSE/obse_prefix.h"
// The extension interface. 32-bit OBSE plugin DLLs can't load into this exe, so extensions are built in: each one
// fills an OBSEExtension (see OBSE_REGISTER_EXTENSION) and gets the same Query/Load calls and interfaces a plugin
// gets. Opcode bases and co-save chunks keep the values assigned by the OBSE team, so saves and ESPs stay valid.
#pragma once

#include "OBSE/CommandTable.h"

class TESObjectREFR;
class Script;
class TESForm;
struct ArrayKey;
namespace PluginAPI { class ArrayAPI; }
struct PluginInfo;

typedef UInt32	PluginHandle;	// treat this as an opaque type

enum
{
	kPluginHandle_Invalid = 0xFFFFFFFF
};

enum
{
	kInterface_Console = 0,
	kInterface_Serialization,
	kInterface_StringVar,
	kInterface_IO,
	kInterface_Messaging,
	kInterface_ArrayVar,
	kInterface_CommandTable,
	kInterface_Script,
	kInterface_Tasks,
	kInterface_Input,
	kInterface_EventManager,
	kInterface_Tasks2,
	kInterface_Max
};

struct OBSEInterface
{
	UInt32	obseVersion;
	UInt32	oblivionVersion;
	UInt32	editorVersion;
	UInt32	isEditor;
	bool	(* RegisterCommand)(CommandInfo* info);	// returns true for success, false for failure
	void	(* SetOpcodeBase)(UInt32 opcode);
	void *	(* QueryInterface)(UInt32 id);
	PluginHandle	(* GetPluginHandle)(void);
	bool	(* RegisterTypedCommand)(CommandInfo* info, CommandReturnType retnType);
	const char* (* GetOblivionDirectory)();
	bool	(* GetPluginLoaded)(const char* pluginName);
	UInt32	(* GetPluginVersion)(const char* pluginName);
};

struct OBSEConsoleInterface
{
	enum { kVersion = 2 };

	UInt32	version;
	bool	(* RunScriptLine)(const char * buf);
	bool	(* RunScriptLine2)(const char * buf, TESObjectREFR* callingRefr, bool bSuppressConsoleOutput);
};

struct OBSEStringVarInterface
{
	enum { kVersion = 2 };

	UInt32		version;
	const char* (* GetString)(UInt32 stringID);
	void		(* SetString)(UInt32 stringID, const char* newValue);
	UInt32		(* CreateString)(const char* value, void* owningScript);
	void		(* Register)(OBSEStringVarInterface* intfc);
	bool		(* Assign)(COMMAND_ARGS, const char* newValue);
	const char* (* GetStringWithSize)(UInt32 stringID, UInt32* len);
};

struct OBSEMessagingInterface
{
	struct Message {
		const char	* sender;
		UInt32		type;
		UInt32		dataLen;
		void		* data;
	};

	using EventCallback = void (*)(Message*);

	enum { kVersion = 1 };

	// OBSE messages
	enum {
		kMessage_PostLoad,		// all extensions loaded (no data)
		kMessage_ExitGame,		// exit to windows from main menu or in-game menu
		kMessage_ExitToMainMenu,// exit to main menu from in-game menu
		kMessage_LoadGame,		// after the game read the save, before serialization callbacks; data: .ess path
		kMessage_SaveGame,		// as above
		kMessage_Precompile,	// editor only
		kMessage_PreLoadGame,	// before the save is read; data: .ess path
		kMessage_ExitGame_Console,	// 'qqq' console command
		kMessage_PostLoadGame,	// the game's LoadGame() returned; data: bool, true if the game loaded
		kMessage_PostPostLoad,	// right after kMessage_PostLoad
		kMessage_RuntimeScriptError,	// data: char* error text
		kMessage_GameInitialized	// the main menu is up
	};

	UInt32	version;
	bool	(* RegisterListener)(PluginHandle listener, const char* sender, EventCallback handler);
	bool	(* Dispatch)(PluginHandle sender, UInt32 messageType, void * data, UInt32 dataLen, const char* receiver);
};

struct OBSEArrayElement;

struct OBSEArrayVarInterface
{
	struct Array;

	typedef OBSEArrayElement Element;

	Array* (* CreateArray)(const Element* data, UInt32 size, Script* callingScript);
	Array* (* CreateStringMap)(const char** keys, const OBSEArrayVarInterface::Element* values, UInt32 size, Script* callingScript);
	Array* (* CreateMap)(const double* keys, const OBSEArrayVarInterface::Element* values, UInt32 size, Script* callingScript);

	bool	(* AssignCommandResult)(Array* arr, double* dest);
	void	(* SetElement)(Array* arr, const Element& key, const Element& value);
	void	(* AppendElement)(Array* arr, const Element& value);

	UInt32	(* GetArraySize)(Array* arr);
	Array*	(* LookupArrayByID)(UInt32 id);
	bool	(* GetElement)(Array* arr, const Element& key, Element& outElement);
	bool	(* GetElements)(Array* arr, Element* elements, Element* keys);
};

char* CopyCString(const char* src);
#include "SDK/BSMemory/MemoryHeap.h"

struct OBSEArrayElement
{
protected:
	union
	{
		char	* str;
		OBSEArrayVarInterface::Array		* arr;
		TESForm		* form;
		double		num;
	};
	UInt8		type;

	friend class PluginAPI::ArrayAPI;
	void Reset() { if (type == kType_String) { FormHeap_Free(str); type = kType_Invalid; str = NULL; } }
public:
	enum
	{
		kType_Invalid,

		kType_Numeric,
		kType_Form,
		kType_String,
		kType_Array,
	};

	~OBSEArrayElement() { Reset(); }

	OBSEArrayElement() : type(kType_Invalid) { }
	OBSEArrayElement(const char* _str) : type(kType_String) { str = CopyCString(_str); }
	OBSEArrayElement(double _num) : num(_num), type(kType_Numeric) { }
	OBSEArrayElement(TESForm* _form) : form(_form), type(kType_Form) { }
	OBSEArrayElement(OBSEArrayVarInterface::Array* _array) : arr(_array), type(kType_Array) { }
	OBSEArrayElement(const OBSEArrayElement& rhs) { if (rhs.type == kType_String) { str = CopyCString(rhs.str); } else { num = rhs.num; } type = rhs.type; }
	OBSEArrayElement& operator=(const OBSEArrayElement& rhs) { if (this != &rhs) { Reset(); if (rhs.type == kType_String) str = CopyCString(rhs.str); else num = rhs.num; type = rhs.type; } return *this; }

	bool IsValid() const { return type != kType_Invalid; }
	UInt8 GetType() const { return type; }

	const char* String() { return type == kType_String ? str : NULL; }
	OBSEArrayVarInterface::Array * Array() { return type == kType_Array ? arr : NULL; }
	TESForm * Form() { return type == kType_Form ? form : NULL; }
	double Number() { return type == kType_Numeric ? num : 0.0; }
};

struct OBSECommandTableInterface
{
	const SCRIPT_FUNCTION*	(* Start)(void);
	const SCRIPT_FUNCTION*	(* End)(void);
	const SCRIPT_FUNCTION*	(* GetByOpcode)(UInt32 opcode);
	const SCRIPT_FUNCTION*	(* GetByName)(const char* name);
	UInt32				(* GetReturnType)(const SCRIPT_FUNCTION* cmd);
	UInt32				(* GetRequiredOBSEVersion)(const SCRIPT_FUNCTION* cmd);
	const PluginInfo*	(* GetParentPlugin)(const SCRIPT_FUNCTION* cmd);
	bool				(* Replace)(UInt32 opCode, CommandInfo* replaceWith);
};

struct OBSEScriptInterface
{
	bool	(* CallFunction)(Script* funcScript, TESObjectREFR* callingObj, TESObjectREFR* container,
		OBSEArrayElement * result, UInt8 numArgs, ...);
	UInt32	(* GetFunctionParams)(Script* funcScript, UInt8* paramTypesOut);
	bool	(* ExtractArgsEx)(const ParamInfo* paramInfo, const char* scriptDataIn, UInt32& scriptDataOffset, Script* scriptObj,
		ScriptEventList* eventList, ...);
	bool	(* ExtractFormatStringArgs)(UInt32 fmtStringPos, char* buffer, const ParamInfo* paramInfo, const char* scriptDataIn,
		UInt32& scriptDataOffset, Script* scriptObj, ScriptEventList* eventList, UInt32 maxParams, ...);
	bool	(* IsUserFunction)(Script* scriptObj);
};

// co-save records: chunked by extension (opcode base) and record type; see Serialization.cpp
struct OBSESerializationInterface
{
	enum { kVersion = 1 };

	typedef void (* EventCallback)(void * reserved);

	UInt32	version;
	void	(* SetSaveCallback)(PluginHandle plugin, EventCallback callback);
	void	(* SetLoadCallback)(PluginHandle plugin, EventCallback callback);
	void	(* SetNewGameCallback)(PluginHandle plugin, EventCallback callback);

	bool	(* WriteRecord)(UInt32 type, UInt32 version, const void * buf, UInt32 length);
	bool	(* OpenRecord)(UInt32 type, UInt32 version);
	bool	(* WriteRecordData)(const void * buf, UInt32 length);

	bool	(* GetNextRecordInfo)(UInt32 * type, UInt32 * version, UInt32 * length);
	UInt32	(* ReadRecordData)(void * buf, UInt32 length);

	// fix up a refid from the save for the current load order; false if its mod is gone
	bool	(* ResolveRefID)(UInt32 refID, UInt32 * outRefID);

	void	(* SetPreloadCallback)(PluginHandle plugin, EventCallback callback);

	bool	(* PeekNextRecordInfo)(UInt32 * type, UInt32 * version, UInt32 * length);
};

struct OBSEInputInterface
{
	void	(* DisableKey)(UInt16 dxCode);
	void	(* EnableKey)(UInt16 dxCode);
	void	(* DisableControl)(UInt16 controlCode);
	void	(* EnableControl)(UInt16 controlCode);
	bool	(* IsKeyPressedReal)(UInt16 dxCode);
	bool	(* IsKeyPressedSimulated)(UInt16 dxCode);
	bool	(* IsControlPressedReal)(UInt16 controlCode);
	bool	(* IsControlPressedSimulated)(UInt16 controlCode);
};

namespace EventManager { typedef void (*EventFunc)(void* arg0, void* arg1, TESObjectREFR* thisObj); }
namespace PluginAPI { struct PluginEventInfo; typedef void (__stdcall *HandleEventFunc)(UInt32 mask, TESObjectREFR* arg0, TESForm* arg1); }

struct OBSEEventManagerInterface
{
	bool	(* RegisterEventNative)(PluginAPI::PluginEventInfo* info);
	bool	(* RegisterEvent)(const char* eventName, EventManager::EventFunc func, void* arg0, void* arg1, TESObjectREFR* refr);
	bool	(* UnRegisterEvent)(const char* eventName, EventManager::EventFunc func, void* arg0, void* arg1, TESObjectREFR* refr);
	bool	(* IsEventRegistered)(const char* eventName, EventManager::EventFunc func, void* arg0, void* arg1, TESObjectREFR* refr);
	bool	(* DispatchEvent)(const char* eventName, const char* sender, UInt32 arrayId);
	PluginAPI::HandleEventFunc (* GetHandleGameEventFuncAddress)();
};

struct PluginInfo
{
	enum
	{
		kInfoVersion = 3
	};

	UInt32			infoVersion;
	const char *	name;
	UInt32			version;
};

typedef bool (* _OBSEPlugin_Query)(const OBSEInterface * obse, PluginInfo * info);
typedef bool (* _OBSEPlugin_Load)(const OBSEInterface * obse);

// A built-in extension: the plugin's Query and Load functions, linked into the exe.
struct OBSEExtension
{
	_OBSEPlugin_Query	query;
	_OBSEPlugin_Load	load;
	OBSEExtension*		next;

	OBSEExtension(_OBSEPlugin_Query q, _OBSEPlugin_Load l);
	static OBSEExtension* s_head;
};

// at file scope in the extension's source: OBSE_REGISTER_EXTENSION(MyExtension_Query, MyExtension_Load);
#define OBSE_REGISTER_EXTENSION(query, load) static OBSEExtension s_obseExtension_##load(query, load)
