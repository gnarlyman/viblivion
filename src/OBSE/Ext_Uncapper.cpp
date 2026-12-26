#include "OBSE/obse_prefix.h"
#include "OBSE/Ext_Uncapper.h"
#include "OBSE/PluginAPI.h"
#include "OBSE/Settings.h"

static bool s_uncapperActive = false;

static bool ElysUncapper_Query(const OBSEInterface* obse, PluginInfo* info)
{
	info->infoVersion = 1;
	info->name = "OBSE_Elys_Uncapper";
	info->version = 94;  // v0.96 reports 0x5E to scripts.

	if (obse->isEditor)
		return false;
	if (obse->obseVersion < 12 || obse->oblivionVersion != OBLIVION_VERSION_1_2_416)
		return false;

	const std::string obseIniPath = std::string(obse->GetOblivionDirectory()) + OBSEINI;
	// Opt-in only (OFF by default): require explicit bBuiltinUncapper=1 or bBuiltinElysUncapper=1,
	// with explicit =0 on either alias always taking precedence.
	const int shortOpt = (int)GetPrivateProfileInt("Extensions", "bBuiltinUncapper", -1, obseIniPath.c_str());
	const int longOpt = (int)GetPrivateProfileInt("Extensions", "bBuiltinElysUncapper", -1, obseIniPath.c_str());
	if (shortOpt == 0 || longOpt == 0)
		return false;
	return shortOpt > 0 || longOpt > 0;
}

static bool ElysUncapper_Load(const OBSEInterface*)
{
	s_uncapperActive = true;
	return true;
}

bool ElysUncapper_IsActive()
{
	return s_uncapperActive;
}

OBSE_REGISTER_EXTENSION(ElysUncapper_Query, ElysUncapper_Load);
