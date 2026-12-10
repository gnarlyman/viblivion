#include "OBSE/obse_prefix.h"
// Runs the built-in extensions (PluginAPI.h) the way OBSE ran plugin DLLs.
#pragma once

#include "OBSE/PluginAPI.h"
#include <vector>

class PluginManager
{
public:
	PluginManager();
	~PluginManager();

	bool	Init(void);
	void	DeInit(void);

	PluginInfo *	GetInfoByName(const char * name);
	PluginInfo *	GetInfoFromHandle(PluginHandle handle);
	PluginInfo *	GetInfoFromBase(UInt32 baseOpcode);
	const char *	GetPluginNameFromHandle(PluginHandle handle);

	UInt32			GetNumPlugins(void);
	UInt32			GetBaseOpcode(UInt32 idx);
	PluginHandle	LookupHandleFromBaseOpcode(UInt32 baseOpcode);
	PluginHandle	LookupHandleFromName(const char* pluginName);

	static bool			RegisterCommand(CommandInfo * _info);
	static bool			RegisterTypedCommand(CommandInfo * _info, CommandReturnType retnType);
	static void			SetOpcodeBase(UInt32 opcode);
	static void *		QueryInterface(UInt32 id);
	static PluginHandle	GetPluginHandle(void);
	static const char *	GetOblivionDir();
	static bool			GetPluginLoaded(const char* pluginName);
	static UInt32		GetPluginVersion(const char* pluginName);

	static bool Dispatch_Message(PluginHandle sender, UInt32 messageType, void * data, UInt32 dataLen, const char* receiver);
	static bool	RegisterListener(PluginHandle listener, const char* sender, OBSEMessagingInterface::EventCallback handler);

private:
	struct LoadedPlugin
	{
		OBSEExtension*	extension;	// NULL for a native plugin
		PluginInfo		info;
		UInt32			baseOpcode;
	};

	typedef std::vector <LoadedPlugin>	LoadedPluginList;

	enum LoadResult { kLoad_Loaded, kLoad_QueryFailed, kLoad_LoadFailed };
	// Query, then Load (kind names the plugin in the log).
	LoadResult	LoadPlugin(OBSEExtension* ext, _OBSEPlugin_Query query, _OBSEPlugin_Load load, const char* kind);

	LoadedPluginList	m_plugins;

	static LoadedPlugin		* s_currentLoadingPlugin;
	static PluginHandle		s_currentPluginHandle;
};

extern PluginManager	g_pluginManager;

extern CommandInfo kCommandInfo_IsPluginInstalled;
extern CommandInfo kCommandInfo_GetPluginVersion;
