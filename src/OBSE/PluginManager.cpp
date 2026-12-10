#include "OBSE/obse_prefix.h"
// Plugin handles, opcode bases, messaging and the query API as in OBSE; extensions are linked in, native plugins are
// loaded from viblivion/plugins (NativePlugins.cpp).
#include "OBSE/PluginManager.h"
#include "OBSE/EventManager.h"
#include "OBSE/NativePlugins.h"
#include "OBSE/Tasks.h"
#include "OBSE/GameAPI.h"
#include "OBSE/GameObjects.h"
#include "OBSE/ParamInfos.h"
#include "OBSE/Serialization.h"
#include "OBSE/StringVar.h"
#include "OBSE/ArrayVar.h"
#include "OBSE/FunctionScripts.h"
#include "OBSE/Utilities.h"
#include "OBSE/InventoryReference.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/TESLevItem.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/ProcessLists.h"

PluginManager g_pluginManager;

OBSEExtension* OBSEExtension::s_head;

OBSEExtension::OBSEExtension(_OBSEPlugin_Query q, _OBSEPlugin_Load l) : query(q), load(l), next(s_head)
{
	s_head = this;
}

PluginManager::LoadedPlugin* PluginManager::s_currentLoadingPlugin = NULL;
PluginHandle PluginManager::s_currentPluginHandle = 0;

static const OBSEInterface g_OBSEInterface =
{
	OBSE_VERSION_INTEGER,
	OBLIVION_VERSION_1_2_416,
	0,
	0,
	PluginManager::RegisterCommand,
	PluginManager::SetOpcodeBase,
	PluginManager::QueryInterface,
	PluginManager::GetPluginHandle,
	PluginManager::RegisterTypedCommand,
	PluginManager::GetOblivionDir,
	PluginManager::GetPluginLoaded,
	PluginManager::GetPluginVersion
};

static OBSEMessagingInterface g_OBSEMessagingInterface =
{
	OBSEMessagingInterface::kVersion,
	PluginManager::RegisterListener,
	PluginManager::Dispatch_Message
};

extern OBSESerializationInterface g_OBSESerializationInterface;

static OBSEStringVarInterface g_OBSEStringVarInterface =
{
	OBSEStringVarInterface::kVersion,
	PluginAPI::GetString,
	PluginAPI::SetString,
	PluginAPI::CreateString,
	RegisterStringVarInterface,
	AssignToStringVar,
	PluginAPI::GetStringWithSize
};

static OBSEArrayVarInterface g_OBSEArrayVarInterface =
{
	PluginAPI::ArrayAPI::CreateArray,
	PluginAPI::ArrayAPI::CreateStringMap,
	PluginAPI::ArrayAPI::CreateMap,
	PluginAPI::ArrayAPI::AssignArrayCommandResult,
	PluginAPI::ArrayAPI::SetElement,
	PluginAPI::ArrayAPI::AppendElement,
	PluginAPI::ArrayAPI::GetArraySize,
	PluginAPI::ArrayAPI::LookupArrayByID,
	PluginAPI::ArrayAPI::GetElement,
	PluginAPI::ArrayAPI::GetElements,
};

static OBSEScriptInterface g_OBSEScriptInterface =
{
	PluginAPI::CallFunctionScript,
	UserFunctionManager::GetFunctionParamTypes,
	ExtractArgsEx,
	ExtractFormatStringArgs,
	PluginAPI::IsUserFunction
};

static const OBSEEventManagerInterface g_OBSEEventManagerInterface =
{
	PluginAPI::DispatchEvent,
	PluginAPI::RegisterEvent,
	PluginAPI::UnRegisterEvent,
	PluginAPI::IsEventRegistered,
	PluginAPI::GetHandleGameEventFuncAddress,
	PluginAPI::RegisterEventNative
};

static PlayerCharacter* GetPlayer()
{
	return pPlayer;
}

static const char* GetModNameByIndex(UInt8 modIndex)
{
	return GetNthModName(modIndex);
}

static TESObjectCELL* GetRefParentCell(TESObjectREFR* ref)
{
	return ref ? ref->GetParentCell() : NULL;
}

namespace rhi { void RequestScreenshot(const char* pPath); }	// RHI/RHI.h, whose D3D9 types OBSE doesn't need

static void RequestScreenshot(const char* path)
{
	if (path && *path)
		rhi::RequestScreenshot(path);
}

static TESDataHandler* GetDataHandler()
{
	return pDataHandler;
}

static ProcessLists* GetProcessLists()
{
	return &g_processManager;
}

static UInt8 GetQuestStage(TESQuest* quest)
{
	return quest ? quest->GetCurrentStage() : 0;
}

// OBSE's own merge (GetNumItems / GetInventoryObject): the base container's counts plus their changes, then the items
// only the changes hold.
static void ForEachItem(TESObjectREFR* ref, OBSEGameInterface::ItemCallback callback, void* context)
{
	if (!ref || !callback)
		return;
	InventoryChanges* changes = InvUtil::GetChanges(ref);
	std::vector<ItemChange*> remaining;
	if (changes)
		for (InvUtil::EntryList* n = changes->pListofChanges; n; n = n->GetNext())
			if (n->GetItem())
				remaining.push_back(n->GetItem());

	auto Worn = [](ItemChange* change)
	{
		for (InvUtil::XList* n = change ? InvUtil::EntryExtend(change) : NULL; n; n = n->GetNext())
			if (InvUtil::IsWorn(n->GetItem()))
				return true;
		return false;
	};

	for (BSSimpleList<ContainerObject*>* n = InvUtil::BaseObjects(InvUtil::GetBaseContainer(ref)); n; n = n->GetNext())
	{
		ContainerObject* object = n->GetItem();
		if (!object || !object->pObj || dynamic_cast<TESLevItem*>(object->pObj))
			continue;
		SInt32 count = object->i_count;
		ItemChange* change = NULL;
		for (ItemChange*& entry : remaining)
			if (entry && InvUtil::EntryType(entry) == (TESForm*)object->pObj)
			{
				change = entry;
				count += InvUtil::EntryCount(entry);
				entry = NULL;
				break;
			}
		if (count > 0 && !callback((TESForm*)object->pObj, count, Worn(change), context))
			return;
	}
	for (ItemChange* entry : remaining)
		if (entry && InvUtil::EntryCount(entry) > 0 &&
			!callback(InvUtil::EntryType(entry), InvUtil::EntryCount(entry), Worn(entry), context))
			return;
}

// OBSE's GetMaxAV.
static float GetActorValueMax(Actor* actor, UInt32 actorValue)
{
	if (!actor || actorValue >= kActorVal_OblivionMax)
		return 0;
	ActorValue::Index av = (ActorValue::Index)actorValue;
	float modifier = 0;
	if (PlayerCharacter* player = OBLIVION_CAST(actor, Actor, PlayerCharacter))
		modifier = player->GetModifier(PlayerCharacter::MAGIC, av);
	else if (BaseProcess* process = actor->GetCurrentAIProcess())
		modifier = process->GetMagicModifier(av);
	return actor->GetBaseActorFloatValue(av) + modifier;
}

static SInt32 GetLevel(Actor* actor)
{
	return actor ? actor->GetLevel() : 0;
}

static const char* GetName(TESForm* form)
{
	if (!form)
		return "";
	if (TESObjectREFR* ref = OBLIVION_CAST(form, TESForm, TESObjectREFR))
		if (ref->GetObjectReference())
			form = (TESForm*)ref->GetObjectReference();
	const char* name = TESFullName::GetFullName(form);
	return name ? name : "";
}

static const OBSEGameInterface g_OBSEGameInterface =
{
	OBSEGameInterface::kVersion,
	GetPlayer,
	LookupFormByID,
	GetModNameByIndex,
	GetRefParentCell,
	RequestScreenshot,
	GetDataHandler,
	GetProcessLists,
	GetQuestStage,
	ForEachItem,
	GetActorValueMax,
	GetLevel,
	GetName
};

PluginManager::PluginManager()
{
}

PluginManager::~PluginManager()
{
	DeInit();
}

PluginManager::LoadResult PluginManager::LoadPlugin(OBSEExtension* ext, _OBSEPlugin_Query query, _OBSEPlugin_Load load, const char* kind)
{
	LoadedPlugin plugin;
	memset(&plugin, 0, sizeof(plugin));
	plugin.extension = ext;

	s_currentLoadingPlugin = &plugin;
	s_currentPluginHandle = (PluginHandle)m_plugins.size() + 1;	// +1 because 0 is reserved for internal use

	if (!query || !query(&g_OBSEInterface, &plugin.info) || !plugin.info.name)
	{
		_WARNING("%s query failed", kind);
		return kLoad_QueryFailed;
	}

	// the plugin may register commands from Load, so add it first
	m_plugins.push_back(plugin);
	s_currentLoadingPlugin = &m_plugins.back();

	if (!load || !load(&g_OBSEInterface))
	{
		_WARNING("%s %s failed to load", kind, plugin.info.name);
		m_plugins.pop_back();
		return kLoad_LoadFailed;
	}

	_MESSAGE("loaded %s %s version %d (handle %d)", kind, plugin.info.name, plugin.info.version, s_currentPluginHandle);
	return kLoad_Loaded;
}

bool PluginManager::Init(void)
{
	for (OBSEExtension* ext = OBSEExtension::s_head; ext; ext = ext->next)
		LoadPlugin(ext, ext->query, ext->load, "extension");

	// A native plugin that failed in Load may have registered callbacks already, so only a failed Query unloads it.
	for (const NativePlugins::Library& library : NativePlugins::Open())
		if (LoadPlugin(NULL, library.pQuery, library.pLoad, "native plugin") == kLoad_QueryFailed)
			NativePlugins::Close(library);

	s_currentLoadingPlugin = NULL;

	// alert any listeners that plugin load has finished
	Dispatch_Message(0, OBSEMessagingInterface::kMessage_PostLoad, NULL, 0, NULL);
	Dispatch_Message(0, OBSEMessagingInterface::kMessage_PostPostLoad, NULL, 0, NULL);

	return true;
}

void PluginManager::DeInit(void)
{
	m_plugins.clear();
}

UInt32 PluginManager::GetNumPlugins(void)
{
	return (UInt32)m_plugins.size();
}

UInt32 PluginManager::GetBaseOpcode(UInt32 idx)
{
	return idx < m_plugins.size() ? m_plugins[idx].baseOpcode : 0;
}

PluginHandle PluginManager::LookupHandleFromBaseOpcode(UInt32 baseOpcode)
{
	UInt32 idx = 1;
	for (LoadedPluginList::iterator iter = m_plugins.begin(); iter != m_plugins.end(); ++iter, idx++)
		if (iter->baseOpcode == baseOpcode)
			return idx;

	return kPluginHandle_Invalid;
}

PluginInfo* PluginManager::GetInfoByName(const char* name)
{
	for (LoadedPluginList::iterator iter = m_plugins.begin(); iter != m_plugins.end(); ++iter)
		if (iter->info.name && !_stricmp(name, iter->info.name))
			return &iter->info;

	return NULL;
}

PluginInfo* PluginManager::GetInfoFromHandle(PluginHandle handle)
{
	if (handle > 0 && handle <= m_plugins.size())
		return &m_plugins[handle - 1].info;

	return NULL;
}

PluginInfo* PluginManager::GetInfoFromBase(UInt32 baseOpcode)
{
	PluginHandle handle = LookupHandleFromBaseOpcode(baseOpcode);
	return handle != kPluginHandle_Invalid ? GetInfoFromHandle(handle) : NULL;
}

const char* PluginManager::GetPluginNameFromHandle(PluginHandle handle)
{
	if (handle == 0)
		return "OBSE";
	PluginInfo* info = GetInfoFromHandle(handle);
	return info ? info->name : NULL;
}

PluginHandle PluginManager::LookupHandleFromName(const char* pluginName)
{
	if (!_stricmp("OBSE", pluginName))
		return 0;

	UInt32 idx = 1;
	for (LoadedPluginList::iterator iter = m_plugins.begin(); iter != m_plugins.end(); ++iter, idx++)
		if (iter->info.name && !_stricmp(iter->info.name, pluginName))
			return idx;

	return kPluginHandle_Invalid;
}

bool PluginManager::RegisterCommand(CommandInfo* _info)
{
	return RegisterTypedCommand(_info, kRetnType_Default);
}

bool PluginManager::RegisterTypedCommand(CommandInfo* _info, CommandReturnType retnType)
{
	ASSERT(_info);
	ASSERT_STR(s_currentLoadingPlugin, "PluginManager::RegisterCommand: called outside of plugin load");

	CommandInfo info = *_info;
	if (!info.parse)
		info.parse = Cmd_Default_Parse;
	if (!info.shortName)
		info.shortName = "";
	if (!info.helpText)
		info.helpText = "";

	_MESSAGE("RegisterCommand %s (%04X)", info.longName, g_scriptCommands.GetCurID());
	g_scriptCommands.Add(&info, retnType, s_currentLoadingPlugin->baseOpcode);
	return true;
}

void PluginManager::SetOpcodeBase(UInt32 opcode)
{
	_MESSAGE("SetOpcodeBase %08X", opcode);

	ASSERT_STR(s_currentLoadingPlugin, "PluginManager::SetOpcodeBase: called outside of plugin load");

	if (opcode < kObseOpCodeStart)
		_ERROR("opcode base too low");

	s_currentLoadingPlugin->baseOpcode = opcode;
	g_scriptCommands.PadTo(opcode);
}

void* PluginManager::QueryInterface(UInt32 id)
{
	switch (id)
	{
	case kInterface_Serialization:	return (void*)&g_OBSESerializationInterface;
	case kInterface_StringVar:		return (void*)&g_OBSEStringVarInterface;
	case kInterface_Messaging:		return (void*)&g_OBSEMessagingInterface;
	case kInterface_ArrayVar:		return (void*)&g_OBSEArrayVarInterface;
	case kInterface_Script:			return (void*)&g_OBSEScriptInterface;
	case kInterface_Tasks:			return (void*)&TaskManager::g_kTasksInterface;
	case kInterface_Tasks2:			return (void*)&TaskManager::g_kTasks2Interface;
	case kInterface_EventManager:	return (void*)&g_OBSEEventManagerInterface;
	case kInterface_NativeHooks:	return (void*)&g_kNativeHooksInterface;
	case kInterface_Game:			return (void*)&g_OBSEGameInterface;
	default:
		_WARNING("unknown QueryInterface %08X", id);
		return NULL;
	}
}

PluginHandle PluginManager::GetPluginHandle(void)
{
	ASSERT_STR(s_currentPluginHandle, "A plugin has called OBSEInterface::GetPluginHandle outside of its Query/Load handlers");
	return s_currentPluginHandle;
}

const char* PluginManager::GetOblivionDir()
{
	static char s_dir[MAX_PATH];
	if (!s_dir[0])
		strcpy_s(s_dir, GetOblivionDirectory().c_str());
	return s_dir;
}

bool PluginManager::GetPluginLoaded(const char* pluginName)
{
	return pluginName && g_pluginManager.GetInfoByName(pluginName);
}

UInt32 PluginManager::GetPluginVersion(const char* pluginName)
{
	PluginInfo* plugin = pluginName ? g_pluginManager.GetInfoByName(pluginName) : NULL;
	return plugin ? plugin->version : 0;
}

// Plugin communication interface
struct PluginListener {
	PluginHandle	listener;
	OBSEMessagingInterface::EventCallback	handleMessage;
};

typedef std::vector<std::vector<PluginListener> > PluginListeners;
static PluginListeners s_pluginListeners;

bool PluginManager::RegisterListener(PluginHandle listener, const char* sender, OBSEMessagingInterface::EventCallback handler)
{
	// because this can be called while plugins are loading, gotta make sure number of plugins hasn't increased
	UInt32 numPlugins = g_pluginManager.GetNumPlugins() + 1;
	if (s_pluginListeners.size() < numPlugins)
		s_pluginListeners.resize(numPlugins + 5);	// add some extra room to avoid unnecessary re-alloc

	// handle > num plugins = invalid
	if (listener > g_pluginManager.GetNumPlugins() || !handler)
		return false;

	if (sender)
	{
		// is target loaded?
		PluginHandle target = g_pluginManager.LookupHandleFromName(sender);
		if (target == kPluginHandle_Invalid)
			return false;

		// is listener already registered?
		for (std::vector<PluginListener>::iterator iter = s_pluginListeners[target].begin(); iter != s_pluginListeners[target].end(); ++iter)
		{
			if (iter->listener == listener)
				return true;
		}

		// register new listener
		PluginListener newListener;
		newListener.handleMessage = handler;
		newListener.listener = listener;

		s_pluginListeners[target].push_back(newListener);
	}
	else
	{
		// register listener to every loaded plugin
		UInt32 idx = 0;
		for (PluginListeners::iterator iter = s_pluginListeners.begin(); iter != s_pluginListeners.end(); ++iter)
		{
			// don't add the listener to its own list
			if (idx && idx != listener)
			{
				bool skipCurrentList = false;
				for (std::vector<PluginListener>::iterator iterEx = iter->begin(); iterEx != iter->end(); ++iterEx)
				{
					if (iterEx->listener == listener)
					{
						skipCurrentList = true;
						break;
					}
				}
				if (skipCurrentList)
					continue;

				PluginListener newListener;
				newListener.handleMessage = handler;
				newListener.listener = listener;

				iter->push_back(newListener);
			}
			idx++;
		}
	}
	return true;
}

bool PluginManager::Dispatch_Message(PluginHandle sender, UInt32 messageType, void * data, UInt32 dataLen, const char* receiver)
{
	UInt32 numRespondents = 0;
	PluginHandle target = kPluginHandle_Invalid;

	if (!s_pluginListeners.size())	// no listeners yet registered
		return false;
	else if (sender >= s_pluginListeners.size())
		return false;

	if (receiver)
	{
		target = g_pluginManager.LookupHandleFromName(receiver);
		if (target == kPluginHandle_Invalid)
			return false;
	}

	const char* senderName = g_pluginManager.GetPluginNameFromHandle(sender);
	if (!senderName)
		return false;

	// s_pluginListeners can be resized during this call, iterate via index
	for (UInt32 i = 0; i < s_pluginListeners[sender].size(); i++)
	{
		PluginListener* listener = &s_pluginListeners[sender][i];

		OBSEMessagingInterface::Message msg;
		msg.data = data;
		msg.type = messageType;
		msg.sender = senderName;
		msg.dataLen = dataLen;

		if (target != kPluginHandle_Invalid)	// sending message to specific plugin
		{
			if (listener->listener == target)
			{
				listener->handleMessage(&msg);
				return true;
			}
		}
		else
		{
			listener->handleMessage(&msg);
			numRespondents++;
		}
	}

	return numRespondents ? true : false;
}

bool Cmd_IsPluginInstalled_Execute(COMMAND_ARGS)
{
	char pluginName[256];

	result = 0;

	if (!ExtractArgs(PASS_EXTRACT_ARGS, &pluginName)) return true;

	result = (g_pluginManager.GetInfoByName(pluginName) != NULL) ? 1 : 0;
	if (IsConsoleMode()) Console_Print("Plugin %s  is %s", pluginName, result == 1 ? "Active" : "Not Active");
	return true;
}

bool Cmd_GetPluginVersion_Execute(COMMAND_ARGS)
{
	char pluginName[256];

	result = -1;

	if (!ExtractArgs(PASS_EXTRACT_ARGS, &pluginName)) return true;

	PluginInfo* info = g_pluginManager.GetInfoByName(pluginName);

	if (info) result = info->version;
	if (IsConsoleMode()) Console_Print("Plugin %s  version %d", pluginName, (int)result);

	return true;
}

CommandInfo kCommandInfo_IsPluginInstalled =
{
	"IsPluginInstalled", "", 0, "returns 1 if the specified plugin is installed, else 0", 0, 1, kParams_OneString,
	HANDLER(Cmd_IsPluginInstalled_Execute), Cmd_Default_Parse, NULL, 0
};

CommandInfo kCommandInfo_GetPluginVersion =
{
	"GetPluginVersion", "", 0, "returns the version of the specified plugin, or -1 if the plugin is not installed", 0, 1, kParams_OneString,
	HANDLER(Cmd_GetPluginVersion_Execute), Cmd_Default_Parse, NULL, 0
};
