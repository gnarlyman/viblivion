#include "OBSE/obse_prefix.h"
#include "OBSE/PluginAPI.h"
#include "OBSE/Settings.h"
#include "OBSE/Utilities.h"

namespace
{
	static std::string GetObseIniPath()
	{
		std::string dir = GetOblivionDirectory();
		if (dir.empty())
			return OBSEINI;
#ifndef _WIN32
		if (dir.back() != '/' && dir.back() != '\\')
			dir.push_back('/');
#endif
		return dir + OBSEINI;
	}

	static bool IsBuiltinExtensionEnabled(const char* key, int defaultValue = 1)
	{
		std::string iniPath = GetObseIniPath();
		return GetPrivateProfileInt("Extensions", key, defaultValue, iniPath.c_str()) != 0;
	}

	static bool SkyBSA_Query(const OBSEInterface* obse, PluginInfo* info)
	{
		if (!info || !IsBuiltinExtensionEnabled("bBuiltinSkyBSA", 1))
			return false;
		info->infoVersion = PluginInfo::kInfoVersion;
		info->name = "SkyBSA";
		info->version = 110; // SkyBSA 1.1.0
		return true;
	}

	static bool SkyBSA_Load(const OBSEInterface* obse)
	{
		return true;
	}

	static bool ElysUSV_Query(const OBSEInterface* obse, PluginInfo* info)
	{
		if (!info || !IsBuiltinExtensionEnabled("bBuiltinSilentVoice", 1))
			return false;
		info->infoVersion = PluginInfo::kInfoVersion;
		info->name = "OBSE_Elys_USV";
		info->version = 93; // Elys Universal Silent Voice v0.93
		return true;
	}

	static bool ElysUSV_Load(const OBSEInterface* obse)
	{
		return true;
	}
}

OBSE_REGISTER_EXTENSION(SkyBSA_Query, SkyBSA_Load);
OBSE_REGISTER_EXTENSION(ElysUSV_Query, ElysUSV_Load);
