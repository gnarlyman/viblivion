#include "OBSE/obse_prefix.h"
// Plugin handles, opcode bases, messaging and the query API as in OBSE; extensions are linked in, not loaded.
#include "OBSE/PluginManager.h"
#include "OBSE/GameAPI.h"
#include "OBSE/ParamInfos.h"
#include "OBSE/Serialization.h"
#include "OBSE/StringVar.h"
#include "OBSE/ArrayVar.h"
#include "OBSE/FunctionScripts.h"
#include "OBSE/Commands_Console.h"
#include "OBSE/Hooks_Input.h"
#include "OBSE/EventManager.h"
#include "OBSE/Utilities.h"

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

static OBSEConsoleInterface g_OBSEConsoleInterface =
{
	OBSEConsoleInterface::kVersion,
	RunScriptLine,
	RunScriptLineOnREFR
};

static const SCRIPT_FUNCTION* CommandTable_Start(void) { return g_scriptCommands.GetStart(); }
static const SCRIPT_FUNCTION* CommandTable_End(void) { return g_scriptCommands.GetEnd(); }
static const SCRIPT_FUNCTION* CommandTable_GetByOpcode(UInt32 opcode) { return g_scriptCommands.GetByOpcode(opcode); }
static const SCRIPT_FUNCTION* CommandTable_GetByName(const char* name) { return g_scriptCommands.GetByName(name); }
static UInt32 CommandTable_GetReturnType(const SCRIPT_FUNCTION* cmd) { return g_scriptCommands.GetReturnType(cmd); }
static UInt32 CommandTable_GetRequiredOBSEVersion(const SCRIPT_FUNCTION* cmd) { return g_scriptCommands.GetRequiredOBSEVersion(cmd); }
static const PluginInfo* CommandTable_GetParentPlugin(const SCRIPT_FUNCTION* cmd) { return g_scriptCommands.GetParentPlugin(cmd); }
static bool CommandTable_Replace(UInt32 opCode, CommandInfo* replaceWith) { return g_scriptCommands.Replace(opCode, replaceWith); }

static OBSECommandTableInterface g_OBSECommandTableInterface =
{
	CommandTable_Start,
	CommandTable_End,
	CommandTable_GetByOpcode,
	CommandTable_GetByName,
	CommandTable_GetReturnType,
	CommandTable_GetRequiredOBSEVersion,
	CommandTable_GetParentPlugin,
	CommandTable_Replace
};

static OBSEInputInterface g_OBSEInputInterface =
{
	PluginAPI::DisableKey,
	PluginAPI::EnableKey,
	PluginAPI::DisableControl,
	PluginAPI::EnableControl,
	PluginAPI::IsKeyPressedReal,
	PluginAPI::IsKeyPressedSimulated,
	PluginAPI::IsControlPressedReal,
	PluginAPI::IsControlPressedSimulated
};

static OBSEEventManagerInterface g_OBSEEventManagerInterface =
{
	PluginAPI::RegisterEventNative,
	PluginAPI::RegisterEvent,
	PluginAPI::UnRegisterEvent,
	PluginAPI::IsEventRegistered,
	PluginAPI::DispatchEvent,
	PluginAPI::GetHandleGameEventFuncAddress
};

PluginManager::PluginManager()
{
}

PluginManager::~PluginManager()
{
	DeInit();
}

bool PluginManager::Init(void)
{
	// Pass 1: query every registered extension first so handles and GetPluginLoaded/RegisterListener
	// are independent of C++ static constructor link order.
	for (OBSEExtension* ext = OBSEExtension::s_head; ext; ext = ext->next)
	{
		LoadedPlugin plugin;
		memset(&plugin, 0, sizeof(plugin));
		plugin.extension = ext;

		s_currentLoadingPlugin = &plugin;
		s_currentPluginHandle = (PluginHandle)m_plugins.size() + 1;	// +1 because 0 is reserved for internal use

		if (!ext->query || !ext->query(&g_OBSEInterface, &plugin.info) || !plugin.info.name)
		{
			_WARNING("extension query failed");
			continue;
		}

		m_plugins.push_back(plugin);
	}

	// Pass 2: load each queried extension with stable 1-based PluginHandles.
	for (size_t i = 0; i < m_plugins.size(); ++i)
	{
		LoadedPlugin& plugin = m_plugins[i];
		s_currentLoadingPlugin = &plugin;
		s_currentPluginHandle = (PluginHandle)(i + 1);

		if (!plugin.extension->load || !plugin.extension->load(&g_OBSEInterface))
		{
			_WARNING("extension %s failed to load", plugin.info.name);
			plugin.info.name = NULL;
			plugin.extension = NULL;
			continue;
		}

		_MESSAGE("loaded extension %s version %d (handle %d)", plugin.info.name, plugin.info.version, s_currentPluginHandle);
	}

	s_currentLoadingPlugin = NULL;
	s_currentPluginHandle = 0;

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
	case kInterface_Console:		return (void*)&g_OBSEConsoleInterface;
	case kInterface_Serialization:	return (void*)&g_OBSESerializationInterface;
	case kInterface_StringVar:		return (void*)&g_OBSEStringVarInterface;
	case kInterface_Messaging:		return (void*)&g_OBSEMessagingInterface;
	case kInterface_ArrayVar:		return (void*)&g_OBSEArrayVarInterface;
	case kInterface_CommandTable:	return (void*)&g_OBSECommandTableInterface;
	case kInterface_Script:			return (void*)&g_OBSEScriptInterface;
	case kInterface_Input:			return (void*)&g_OBSEInputInterface;
	case kInterface_EventManager:	return (void*)&g_OBSEEventManagerInterface;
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
		// register listener to OBSE (handle 0) and every loaded plugin except itself
		for (UInt32 idx = 0; idx < numPlugins; ++idx)
		{
			if (idx != listener)
			{
				std::vector<PluginListener>& list = s_pluginListeners[idx];
				bool skipCurrentList = false;
				for (std::vector<PluginListener>::iterator iterEx = list.begin(); iterEx != list.end(); ++iterEx)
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

				list.push_back(newListener);
			}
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
