#include "OBSE/obse_prefix.h"
// Native plugins (PluginAPI.h): the native hooks interface and the loader PluginManager::Init runs.
#pragma once

#include "OBSE/PluginAPI.h"

extern const OBSENativeHooksInterface g_kNativeHooksInterface;

namespace NativePlugins
{
	// A plugin library that passed the build check, with its entry points.
	struct Library
	{
		void*				pModule;
		std::string			kPath;
		_OBSEPlugin_Query	pQuery;
		_OBSEPlugin_Load	pLoad;
	};

	// The plugin libraries in viblivion/plugins next to the executable, when obse.ini has
	// [Runtime] bLoadNativePlugins=1; empty otherwise. Libraries that fail the build check are logged and unloaded.
	std::vector<Library> Open();
	// A library whose Query failed. One whose Load failed stays loaded: it may have registered callbacks.
	void Close(const Library& akLibrary);
}
