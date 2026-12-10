#include "OBSE/obse_prefix.h"
// Native plugins (PluginAPI.h): the exports a plugin library provides and the check that it was built against the
// same headers as the executable. A plugin reads game objects through these headers, so a plugin built against a
// different layout would misread them; the loader refuses it instead.
//
// In one source file of the plugin:
//     #include "OBSE/PluginABI.h"
//     TES4_PLUGIN_DECLARE_ABI();
//     TES4_PLUGIN_EXPORT bool TES4Plugin_Query(const OBSEInterface* obse, PluginInfo* info) { ... }
//     TES4_PLUGIN_EXPORT bool TES4Plugin_Load(const OBSEInterface* obse) { ... }
//
// The check compares kTES4PluginApiVersion (raised by hand when PluginAPI.h's interfaces change) and a hash of the
// sizes of the game classes plugins read most. A size changes with most layout changes but not all (a reorder keeps
// it), so build a plugin against the tree the executable was built from; the check catches the usual mistake.
#pragma once

#include "OBSE/PluginAPI.h"
#include "OBSE/GameObjects.h"
#include "OBSE/obse_version.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/TESScript.h"
#include "Oblivion/AI/BaseProcess.h"

#if defined(_WIN32)
#define TES4_PLUGIN_EXPORT extern "C" __declspec(dllexport)
#else
#define TES4_PLUGIN_EXPORT extern "C" __attribute__((visibility("default")))
#endif

#define TES4_PLUGIN_SYMBOL_ABI		"TES4Plugin_ABI"
#define TES4_PLUGIN_SYMBOL_QUERY	"TES4Plugin_Query"
#define TES4_PLUGIN_SYMBOL_LOAD		"TES4Plugin_Load"

enum { kTES4PluginApiVersion = 1 };

struct TES4PluginABI
{
	UInt32	size;			// sizeof(TES4PluginABI)
	UInt32	apiVersion;		// kTES4PluginApiVersion
	UInt32	layoutHash;		// TES4PluginLayoutHash()
	UInt32	obseVersion;	// OBSE_VERSION_INTEGER
};

// FNV-1a over the sizes of the game classes plugins read.
constexpr UInt32 TES4PluginLayoutHash()
{
	const UInt32 auiSizes[] =
	{
		sizeof(void*),
		sizeof(TESForm), sizeof(TESObjectREFR), sizeof(MobileObject), sizeof(Actor), sizeof(PlayerCharacter),
		sizeof(BaseProcess), sizeof(ExtraDataList), sizeof(TESObjectCELL), sizeof(TESWorldSpace), sizeof(TESQuest),
		sizeof(Script), sizeof(ScriptLocals),
	};
	UInt32 uiHash = 2166136261u;
	for (UInt32 uiSize : auiSizes)
		uiHash = (uiHash ^ uiSize) * 16777619u;
	return uiHash;
}

constexpr TES4PluginABI kTES4PluginABI =
	{ sizeof(TES4PluginABI), kTES4PluginApiVersion, TES4PluginLayoutHash(), OBSE_VERSION_INTEGER };

#define TES4_PLUGIN_DECLARE_ABI() TES4_PLUGIN_EXPORT const TES4PluginABI TES4Plugin_ABI = kTES4PluginABI
