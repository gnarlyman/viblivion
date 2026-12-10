#include "OBSE/obse_prefix.h"
// The extension interface. 32-bit OBSE plugin DLLs can't load into this exe, so extensions are built in: each one
// fills an OBSEExtension (see OBSE_REGISTER_EXTENSION) and gets the same Query/Load calls and interfaces a plugin
// gets. Opcode bases and co-save chunks keep the values assigned by the OBSE team, so saves and ESPs stay valid.
// Native 64-bit plugins built against these headers can load too: see "Native plugins" at the end.
#pragma once

#include "OBSE/CommandTable.h"

class TESObjectREFR;
class Script;
class TESForm;
class TESQuest;
class TESObjectCELL;
class PlayerCharacter;
class Actor;
class TESTopic;
class TESTopicInfo;
class TESDataHandler;
class ProcessLists;
struct ArrayKey;
namespace PluginAPI { class ArrayAPI; struct PluginEventInfo; }
struct PluginInfo;

// As declared in EventManager.h (a repeated typedef is allowed), so this header doesn't pull it in.
namespace EventManager { typedef void (*EventFunc)(void* arg0, void* arg1, TESObjectREFR* thisObj); }
namespace PluginAPI { typedef void (__stdcall *HandleEventFunc)(UInt32 mask, TESObjectREFR* arg0, TESForm* arg1); }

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
	kInterface_Max,

	// This port's own interfaces, numbered clear of xOBSE's.
	kInterface_NativeHooks = 0x100,
	kInterface_Game,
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

// Main-loop tasks, as xOBSE's Tasks and Tasks2 interfaces: each queued function runs once a frame on the main thread
// (OBSEHooks::OnFrame) until removed. A removable task (Tasks2) is dropped the frame it returns true. Removing a task
// keeps its handle valid, so ReEnqueueTask can queue it again. Tasks queued while tasks run start the next frame.
template<typename T> class Task;
template<typename T> using TaskFunc = T (*)();

struct OBSETasksInterface
{
	Task<void>*	(* EnqueueTask)(TaskFunc<void> func);
	void		(* RemoveTask)(Task<void>* task);
	bool		(* IsTaskPresent)(Task<void>* task);
};

struct OBSETasks2Interface
{
	enum { kVersion = 1 };

	UInt32		version;
	Task<void>*	(* EnqueueTask)(TaskFunc<void> func);
	void		(* RemoveTask)(Task<void>* task);
	bool		(* IsTaskPresent)(Task<void>* task);
	void		(* ReEnqueueTask)(Task<void>* task);
	Task<bool>*	(* EnqueueTaskRemovable)(TaskFunc<bool> func);
	void		(* RemoveTaskRemovable)(Task<bool>* task);
	bool		(* IsTaskPresentRemovable)(Task<bool>* task);
	void		(* ReEnqueueTaskRemovable)(Task<bool>* task);
	bool		(* HasTasks)();
};

// The script event system (EventManager.h), as xOBSE's interface: native handlers for the events scripts can
// SetEventHandler on (OnActivate, OnDeath, OnPackageChange...), and events of the plugin's own.
struct OBSEEventManagerInterface
{
	bool	(* DispatchEvent)(const char* eventName, const char* senderName, UInt32 argsArrayId);
	bool	(* RegisterEvent)(const char* eventName, EventManager::EventFunc func, void* arg0, void* arg1, TESObjectREFR* refr);
	bool	(* UnregisterEvent)(const char* eventName, EventManager::EventFunc func, void* arg0, void* arg1, TESObjectREFR* refr);
	bool	(* IsEventRegistered)(const char* eventName, EventManager::EventFunc func, void* arg0, void* arg1, TESObjectREFR* refr);
	PluginAPI::HandleEventFunc	(* GetGameHandleAddress)(void);
	bool	(* RegisterEventNative)(PluginAPI::PluginEventInfo* info);
};

// Engine notifications OBSE never had (this port's own). Listeners run inline on the thread running the game code
// (the main thread), so they must be short and must not throw. At most kMaxListeners each; they can't be removed.
struct OBSENativeHooksInterface
{
	enum { kVersion = 2, kMaxListeners = 8 };

	// A script run, from ScriptRunManager::Run: abBegin true before the script runs, false after. Nested runs
	// (a script running another) come as nested begin/end pairs. apOwner is null for quest and magic effect scripts.
	typedef void (* ScriptRunCallback)(Script* apScript, TESObjectREFR* apOwner, bool abBegin);
	// A quest stage set (TESQuest::SetStageDone found the stage), before the stage's result scripts run.
	typedef void (* QuestStageCallback)(TESQuest* apQuest, UInt8 aucStage);
	// Version 2.
	// A line the user entered in the console, before it runs (console built-ins and bat files' own lines included).
	typedef void (* ConsoleLineCallback)(const char* apLine);
	// An NPC starting to say a line in the dialogue menu: a greeting, the answer to a topic, or the next line of one.
	// apText is the subtitle text; any of the forms may be null.
	typedef void (* DialogueLineCallback)(Actor* apSpeaker, TESQuest* apQuest, TESTopic* apTopic, TESTopicInfo* apInfo,
		const char* apText);
	// A menu made (abOpen) or destroyed, by its class (Interface::enumMenus: 1001 message box ... 1051 text edit).
	// The HUD's menus are made once and never destroyed.
	typedef void (* MenuCallback)(UInt32 auiMenuClass, bool abOpen);

	UInt32	version;
	// false when the list is full or the callback is null
	bool	(* AddScriptRunListener)(ScriptRunCallback callback);
	bool	(* AddQuestStageListener)(QuestStageCallback callback);

	// Version 2.
	bool	(* AddConsoleLineListener)(ConsoleLineCallback callback);
	bool	(* AddDialogueLineListener)(DialogueLineCallback callback);
	bool	(* AddMenuListener)(MenuCallback callback);
};

// Game state a native plugin can't reach itself (this port's own). A native plugin can use the game headers' inline
// and virtual members, but not the executable's other functions or globals: nothing is exported from it.
struct OBSEGameInterface
{
	enum { kVersion = 3 };

	// ForEachItem's callback: return false to stop.
	typedef bool (* ItemCallback)(TESForm* apItem, SInt32 aiCount, bool abEquipped, void* apContext);

	UInt32		version;
	// The player, or null before the game has made one.
	PlayerCharacter*	(* GetPlayer)();
	// The loaded form with this ID, or null.
	TESForm*	(* LookupFormByID)(UInt32 formID);
	// The file name of the mod at this load order index, or "" when no file has it.
	const char*	(* GetModName)(UInt8 modIndex);
	// The cell the reference is in, or null (a reference in transit between cells has none).
	TESObjectCELL*	(* GetParentCell)(TESObjectREFR* ref);

	// Version 2.
	// Saves the next frame the game presents as a PNG at path (a relative path is against the working folder): the
	// back buffer at the game's render resolution with the display gamma applied, before it is scaled to the window.
	// The renderer writes it when it presents that frame, stalling that frame while it does (an uncompressed PNG:
	// about 200 ms at 3456x2104), and logs the result to RHI.log. A request made before the last one was taken
	// replaces it. The Vulkan renderer only; others ignore it.
	void	(* RequestScreenshot)(const char* path);

	// Version 3. Main thread only, like the game state they read.
	// The loaded game data (its lists of quests, globals and other forms are inline members), or null before it loads.
	TESDataHandler*	(* GetDataHandler)();
	// The AI's process lists (the high process list holds the actors near the player).
	ProcessLists*	(* GetProcessLists)();
	// The quest's current stage.
	UInt8	(* GetQuestStage)(TESQuest* quest);
	// Each item the reference holds, as its inventory shows it: its base container merged with what has changed
	// since, leveled lists left out. aiCount is above 0; abEquipped is whether any of the stack is worn.
	void	(* ForEachItem)(TESObjectREFR* ref, ItemCallback callback, void* context);
	// The actor value's maximum: base plus the modifiers that raise the maximum (Fortify effects and the like).
	float	(* GetActorValueMax)(Actor* actor, UInt32 actorValue);
	// The actor's level, with a level-with-player NPC's offset applied.
	SInt32	(* GetLevel)(Actor* actor);
	// The name the game shows for the form (a reference's is its base object's), or "" where it has none.
	const char*	(* GetName)(TESForm* form);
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

// Native plugins: shared libraries (.dll, .so, .dylib) in viblivion/plugins next to the executable, loaded after the
// built-in extensions when obse.ini has [Runtime] bLoadNativePlugins=1. Each gets the same Query/Load calls and
// interfaces as an extension. The exports and the build check are in OBSE/PluginABI.h.
