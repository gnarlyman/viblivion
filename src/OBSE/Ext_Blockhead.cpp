#include "OBSE/obse_prefix.h"
// Clean-room native Blockhead v11.1 built-in OBSE extension (opcode base 0x27F0).
// Implemented strictly from the public modder contract / specification.

#include "OBSE/Ext_Blockhead.h"
#include "OBSE/Access.h"
#include "OBSE/Commands_Player.h"
#include "OBSE/Hooks.h"
#include "OBSE/Hooks_Input.h"
#include "OBSE/PluginAPI.h"
#include "OBSE/PluginManager.h"
#include "OBSE/CommandTable.h"
#include "OBSE/ParamInfos.h"
#include "OBSE/GameAPI.h"
#include "OBSE/GameForms.h"
#include "OBSE/ArrayVar.h"
#include "OBSE/StringVar.h"
#include "OBSE/FunctionScripts.h"
#include "OBSE/Settings.h"
#include "OBSE/Utilities.h"

#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Misc/Main.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "TESShared/BSString.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FileIO/FileFinder.h"
#include "TESShared/TESAnimation.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESHair.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESTexture.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>

extern OSInputGlobalsEx* g_inputGlobal;

namespace
{
	static constexpr UInt32 kBlockheadVersion = 0x0B014C55; // v11.1 (184634453)
	static constexpr UInt32 kBlockheadOpcodeBase = 0x27F0;
	static constexpr UInt32 kMaxEquipmentHandlerID = 16777214;

	struct BlockheadConfig
	{
		// [RaceMenuPoser]
		bool poserEnabled = true;
		float poserMovementSpeed = 1.5f;
		float poserRotationSpeed = 2.0f;

		// [InventoryIdleOverride]
		bool invIdleEnabled = false;
		std::string invHandToHandIdle;
		std::string invHandToHandTorchIdle;
		std::string invOneHandIdle;
		std::string invOneHandTorchIdle;
		std::string invTwoHandIdle;
		std::string invStaffIdle;
		std::string invBowIdle;

		// [BodyOverride]
		bool bodyTexPerNPC = true;
		bool bodyTexPerRace = true;
		bool bodyModelPerNPC = true;
		bool bodyModelPerRace = true;

		// [HeadOverride]
		bool headTexPerNPC = true;
		bool headTexPerRace = true;
		bool headModelPerNPC = true;
		bool headModelPerRace = true;
		bool hairGenderModels = true;
		bool hairGenderTextures = true;

		// [AnimationOverride]
		bool animPerNPC = true;
		bool animPerRace = true;

		// [EquipmentOverride]
		bool equipEnabled = true;
		bool equipCheckSourceType = true;
	};

	static bool s_blockheadActive = false;
	static bool s_poserCameraOverridden = false;
	static bool s_hasActiveOverrides = false;
	static BlockheadConfig s_cfg;
	static PluginHandle s_pluginHandle = kPluginHandle_Invalid;
	static const OBSEArrayVarInterface* s_arrayIntfc = nullptr;
	static const OBSEScriptInterface* s_scriptIntfc = nullptr;

	// Thread-safe interned TESModel / TESTexture pools and scripted override maps.
	// FaceGen & ModelLoader worker threads read overrides concurrently with the main thread.
	static SRWLOCK s_overrideLock = SRWLOCK_INIT;
	static SRWLOCK s_internLock = SRWLOCK_INIT;

	static std::unordered_map<std::string, std::unique_ptr<TESModel>> s_internedModels;
	static std::unordered_map<std::string, std::unique_ptr<TESTexture>> s_internedTextures;
	static std::unordered_map<std::string, std::unique_ptr<std::string>> s_internedStrings;

	struct OverrideKey
	{
		UInt32 npcFormID;
		SInt32 partID;
		SInt32 assetType;

		bool operator<(const OverrideKey& rhs) const
		{
			if (npcFormID != rhs.npcFormID) return npcFormID < rhs.npcFormID;
			if (partID != rhs.partID) return partID < rhs.partID;
			return assetType < rhs.assetType;
		}
	};

	static std::map<OverrideKey, std::string> s_scriptBodyOverrides;
	static std::map<OverrideKey, std::string> s_scriptHeadOverrides;
	static std::unordered_map<UInt32, std::string> s_scriptAgePrefixes;
	static std::set<UInt32> s_animOptOutNPCs;

	struct EquipmentHandler
	{
		UInt32 id = 0;
		Script* script = nullptr;
		TESObjectREFR* filterRef = nullptr;
		TESNPC* filterNPC = nullptr;
		TESRace* filterRace = nullptr;
		TESForm* filterItem = nullptr;
	};

	static std::vector<EquipmentHandler> s_equipmentHandlers;
	static UInt32 s_nextEquipmentHandlerID = 1;
	static bool s_evaluatingEquipment = false;

	// ---- Helpers ----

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

	static std::string GetBlockheadIniPath()
	{
		std::string dir = GetOblivionDirectory();
#ifdef _WIN32
		return dir + "Data\\OBSE\\Plugins\\Blockhead.ini";
#else
		if (!dir.empty() && dir.back() != '/' && dir.back() != '\\')
			dir.push_back('/');
		return dir + "Data/OBSE/Plugins/Blockhead.ini";
#endif
	}

	static float ReadIniFloat(const char* section, const char* key, float defVal, const char* iniPath)
	{
		char defBuf[32];
		snprintf(defBuf, sizeof(defBuf), "%.4f", defVal);
		char outBuf[64] = { 0 };
		GetPrivateProfileString(section, key, defBuf, outBuf, sizeof(outBuf), iniPath);
		char* endPtr = nullptr;
		float parsed = strtof(outBuf, &endPtr);
		return (endPtr && endPtr != outBuf) ? parsed : defVal;
	}

	static std::string ReadIniString(const char* section, const char* key, const char* defVal, const char* iniPath)
	{
		char outBuf[MAX_PATH] = { 0 };
		GetPrivateProfileString(section, key, defVal, outBuf, sizeof(outBuf), iniPath);
		return std::string(outBuf);
	}

	static void LoadBlockheadIni()
	{
		std::string ini = GetBlockheadIniPath();
		const char* p = ini.c_str();
#ifdef _WIN32
		if (GetFileAttributesA(p) != INVALID_FILE_ATTRIBUTES)
			s_hasActiveOverrides = true;
#endif

		s_cfg.poserEnabled = GetPrivateProfileInt("RaceMenuPoser", "Enabled", 1, p) != 0;
		s_cfg.poserMovementSpeed = ReadIniFloat("RaceMenuPoser", "MovementSpeed", 1.5f, p);
		s_cfg.poserRotationSpeed = ReadIniFloat("RaceMenuPoser", "RotationSpeed", 2.0f, p);

		s_cfg.invIdleEnabled = GetPrivateProfileInt("InventoryIdleOverride", "Enabled", 0, p) != 0;
		s_cfg.invHandToHandIdle = ReadIniString("InventoryIdleOverride", "HandToHandIdle", "", p);
		s_cfg.invHandToHandTorchIdle = ReadIniString("InventoryIdleOverride", "HandToHandTorchIdle", "", p);
		s_cfg.invOneHandIdle = ReadIniString("InventoryIdleOverride", "OneHandIdle", "", p);
		s_cfg.invOneHandTorchIdle = ReadIniString("InventoryIdleOverride", "OneHandTorchIdle", "", p);
		s_cfg.invTwoHandIdle = ReadIniString("InventoryIdleOverride", "TwoHandIdle", "", p);
		s_cfg.invStaffIdle = ReadIniString("InventoryIdleOverride", "StaffIdle", "", p);
		s_cfg.invBowIdle = ReadIniString("InventoryIdleOverride", "BowIdle", "", p);

		s_cfg.bodyTexPerNPC = GetPrivateProfileInt("BodyOverride", "OverrideTexturePerNPC", 1, p) != 0;
		s_cfg.bodyTexPerRace = GetPrivateProfileInt("BodyOverride", "OverrideTexturePerRace", 1, p) != 0;
		s_cfg.bodyModelPerNPC = GetPrivateProfileInt("BodyOverride", "OverrideModelPerNPC", 1, p) != 0;
		s_cfg.bodyModelPerRace = GetPrivateProfileInt("BodyOverride", "OverrideModelPerRace", 1, p) != 0;

		s_cfg.headTexPerNPC = GetPrivateProfileInt("HeadOverride", "OverrideTexturePerNPC", 1, p) != 0;
		s_cfg.headTexPerRace = GetPrivateProfileInt("HeadOverride", "OverrideTexturePerRace", 1, p) != 0;
		s_cfg.headModelPerNPC = GetPrivateProfileInt("HeadOverride", "OverrideModelPerNPC", 1, p) != 0;
		s_cfg.headModelPerRace = GetPrivateProfileInt("HeadOverride", "OverrideModelPerRace", 1, p) != 0;
		s_cfg.hairGenderModels = GetPrivateProfileInt("HeadOverride", "GenderVariantHairModels", 1, p) != 0;
		s_cfg.hairGenderTextures = GetPrivateProfileInt("HeadOverride", "GenderVariantHairTextures", 1, p) != 0;

		s_cfg.animPerNPC = GetPrivateProfileInt("AnimationOverride", "OverridePerNPC", 1, p) != 0;
		s_cfg.animPerRace = GetPrivateProfileInt("AnimationOverride", "OverridePerRace", 1, p) != 0;

		s_cfg.equipEnabled = GetPrivateProfileInt("EquipmentOverride", "Enabled", 1, p) != 0;
		s_cfg.equipCheckSourceType = GetPrivateProfileInt("EquipmentOverride", "CheckOverrideSourceType", 1, p) != 0;
	}

	static std::string NormalizeRelPath(const char* raw)
	{
		if (!raw)
			return std::string();
		while (*raw == '\\' || *raw == '/')
			++raw;
		std::string out;
		out.reserve(strlen(raw));
		bool prevSlash = false;
		for (; *raw; ++raw)
		{
			char c = (*raw == '/') ? '\\' : *raw;
			if (c == '\\')
			{
				if (prevSlash)
					continue;
				prevSlash = true;
			}
			else
			{
				prevSlash = false;
			}
			out.push_back(c);
		}
		return out;
	}

	static std::string LowerKey(const std::string& s)
	{
		std::string k = s;
		for (char& c : k)
		{
			if (c == '/')
				c = '\\';
			else
				c = (char)tolower((unsigned char)c);
		}
		return k;
	}

	static bool AssetExists(const char* rootFolder, const std::string& relPath)
	{
		if (!FileFinder::pFinder || relPath.size() < 3)
			return false;
		char full[MAX_PATH * 2];
		int n = snprintf(full, sizeof(full), "%s\\%s", rootFolder, relPath.c_str());
		if (n <= 0 || (size_t)n >= sizeof(full))
			return false;
		return FileFinder::pFinder->Exist(full, nullptr, FileFinder::SKIP_NONE, 0xFFFFFFFF) != FileFinder::NOTFOUND;
	}

	static TESModel* InternModel(const std::string& relPath)
	{
		std::string key = LowerKey(relPath);
		AcquireSRWLockShared(&s_internLock);
		auto it = s_internedModels.find(key);
		if (it != s_internedModels.end())
		{
			TESModel* res = it->second.get();
			ReleaseSRWLockShared(&s_internLock);
			return res;
		}
		ReleaseSRWLockShared(&s_internLock);

		AcquireSRWLockExclusive(&s_internLock);
		auto& slot = s_internedModels[key];
		if (!slot)
		{
			slot = std::make_unique<TESModel>();
			slot->SetModel(relPath.c_str());
			s_hasActiveOverrides = true;
		}
		TESModel* res = slot.get();
		ReleaseSRWLockExclusive(&s_internLock);
		return res;
	}

	static TESTexture* InternTexture(const std::string& relPath)
	{
		std::string key = LowerKey(relPath);
		AcquireSRWLockShared(&s_internLock);
		auto it = s_internedTextures.find(key);
		if (it != s_internedTextures.end())
		{
			TESTexture* res = it->second.get();
			ReleaseSRWLockShared(&s_internLock);
			return res;
		}
		ReleaseSRWLockShared(&s_internLock);

		AcquireSRWLockExclusive(&s_internLock);
		auto& slot = s_internedTextures[key];
		if (!slot)
		{
			slot = std::make_unique<TESTexture>();
			OBSEAccess::TESTexture_TextureName(slot.get()).Set(relPath.c_str(), 0);
			s_hasActiveOverrides = true;
		}
		TESTexture* res = slot.get();
		ReleaseSRWLockExclusive(&s_internLock);
		return res;
	}

	static const char* InternCString(const std::string& relPath)
	{
		std::string key = LowerKey(relPath);
		AcquireSRWLockShared(&s_internLock);
		auto it = s_internedStrings.find(key);
		if (it != s_internedStrings.end())
		{
			const char* res = it->second->c_str();
			ReleaseSRWLockShared(&s_internLock);
			return res;
		}
		ReleaseSRWLockShared(&s_internLock);

		AcquireSRWLockExclusive(&s_internLock);
		auto& slot = s_internedStrings[key];
		if (!slot)
		{
			slot = std::make_unique<std::string>(relPath);
			s_hasActiveOverrides = true;
		}
		const char* res = slot->c_str();
		ReleaseSRWLockExclusive(&s_internLock);
		return res;
	}

	static const char* GetOriginatingPlugin(TESForm* form)
	{
		if (!form)
			return nullptr;
		TESFile* file = form->GetFile(0);
		if (!file)
			return nullptr;
		const char* name = file->GetFilename();
		return (name && name[0]) ? name : nullptr;
	}

	static void FormatID8(UInt32 formID, char (&out)[16])
	{
		snprintf(out, sizeof(out), "%08X", (unsigned int)(formID & 0x00FFFFFFu));
	}

	static const char* HeadPartToken(UInt32 partID)
	{
		switch (partID)
		{
		case 0: return "Head";
		case 1: return "EarsMale";
		case 2: return "EarsFemale";
		case 3: return "Mouth";
		case 4: return "TeethLower";
		case 5: return "TeethUpper";
		case 6: return "Tongue";
		case 7: return "EyesLeft";
		case 8: return "EyesRight";
		default: return nullptr;
		}
	}

	static const char* BodyPartToken(UInt32 partID)
	{
		switch (partID)
		{
		case 2:  return "UpperBody";
		case 3:  return "LowerBody";
		case 4:  return "Hand";
		case 5:  return "Foot";
		case 15: return "Tail";
		default: return nullptr;
		}
	}

	static bool BuildSuffixedPath(const char* origRelPath, char sep, char sexChar, const char* extWithDot, std::string& outRel)
	{
		if (!origRelPath)
			return false;
		std::string norm = NormalizeRelPath(origRelPath);
		if (norm.size() < 4)
			return false;
		outRel = norm.substr(0, norm.size() - 4);
		outRel.push_back(sep);
		outRel.push_back(sexChar);
		outRel.append(extWithDot);
		return true;
	}

	// Head override resolver for assetType 1 (Textures / .dds) and 2 (Meshes / .nif).
	static bool ResolveHeadOverridePath(TESRace* apRace, TESNPC* apNPC, UInt32 partID, SInt32 assetType,
		const char* defaultRelPath, std::string& outRelPath)
	{
		const char* token = HeadPartToken(partID);
		if (!token)
			return false;
		if (assetType == 1 && partID >= 7)
			return false; // EyesLeft/EyesRight textures come from TESEyes, not head slots

		const char* root = (assetType == 1) ? "Textures" : "Meshes";
		const char* ext = (assetType == 1) ? "dds" : "nif";
		const char* dotExt = (assetType == 1) ? ".dds" : ".nif";

		// Tier 1: Scripted override (validated at assignment time)
		if (apNPC)
		{
			bool hasScriptCand = false;
			std::string scriptCand;
			AcquireSRWLockShared(&s_overrideLock);
			auto it = s_scriptHeadOverrides.find(OverrideKey{ apNPC->GetFormID(), (SInt32)partID, assetType });
			if (it != s_scriptHeadOverrides.end())
			{
				hasScriptCand = true;
				scriptCand = it->second;
			}
			ReleaseSRWLockShared(&s_overrideLock);

			if (hasScriptCand && !scriptCand.empty())
			{
				outRelPath = std::move(scriptCand);
				return true;
			}
		}

		// Tier 2: PerNPC
		const bool allowPerNPC = (assetType == 1) ? s_cfg.headTexPerNPC : s_cfg.headModelPerNPC;
		if (allowPerNPC && apNPC)
		{
			const char* plugin = GetOriginatingPlugin(apNPC);
			if (plugin)
			{
				char id8[16];
				FormatID8(apNPC->GetFormID(), id8);
				char cand[MAX_PATH * 2];
				int n = snprintf(cand, sizeof(cand), "Characters\\HeadAssetOverrides\\PerNPC\\%s\\%s_%s.%s",
					plugin, id8, token, ext);
				if (n > 0 && (size_t)n < sizeof(cand))
				{
					std::string candStr(cand, (size_t)n);
					if (AssetExists(root, candStr))
					{
						outRelPath = std::move(candStr);
						return true;
					}
				}
			}
		}

		// Tier 3: PerRace / Gender variant
		const bool allowPerRace = (assetType == 1) ? s_cfg.headTexPerRace : s_cfg.headModelPerRace;
		if (allowPerRace && apRace && apNPC)
		{
			const SEX sex = (SEX)apNPC->GetSex();
			const char sexChar = (sex == SEX_FEMALE) ? 'F' : 'M';
			const bool hasAssigned = (defaultRelPath && defaultRelPath[0] != '\0');
			if (hasAssigned)
			{
				// Assigned EarsMale (1) and EarsFemale (2) omit adjacent gender variant lookup.
				if (partID != 1 && partID != 2)
				{
					std::string candStr;
					if (BuildSuffixedPath(defaultRelPath, '_', sexChar, dotExt, candStr) && AssetExists(root, candStr))
					{
						outRelPath = std::move(candStr);
						return true;
					}
				}
			}
			else
			{
				// Unassigned race slot -> shared PerRace folder under actor's sex directory.
				const char* raceName = apRace->GetFullName();
				if (raceName && raceName[0])
				{
					char cand[MAX_PATH * 2];
					int n = snprintf(cand, sizeof(cand), "Characters\\HeadAssetOverrides\\PerRace\\%c\\%s_%s.%s",
						sexChar, raceName, token, ext);
					if (n > 0 && (size_t)n < sizeof(cand))
					{
						std::string candStr(cand, (size_t)n);
						if (AssetExists(root, candStr))
						{
							outRelPath = std::move(candStr);
							return true;
						}
					}
				}
			}
		}

		return false;
	}

	// Body override resolver for assetType 1 (Textures / .dds), 2 (Meshes / .nif), 3 (Meshes / .egt).
	static bool ResolveBodyOverridePath(TESRace* apRace, TESNPC* apNPC, SEX aeSex, UInt32 partID, SInt32 assetType,
		std::string& outRelPath)
	{
		const char* token = BodyPartToken(partID);
		if (!token)
			return false;

		const char* root = (assetType == 1) ? "Textures" : "Meshes";
		const char* ext = (assetType == 1) ? "dds" : ((assetType == 2) ? "nif" : "egt");

		// Tier 1: Scripted override (validated at assignment time)
		if (apNPC)
		{
			bool hasScriptCand = false;
			std::string scriptCand;
			AcquireSRWLockShared(&s_overrideLock);
			auto it = s_scriptBodyOverrides.find(OverrideKey{ apNPC->GetFormID(), (SInt32)partID, assetType });
			if (it != s_scriptBodyOverrides.end())
			{
				hasScriptCand = true;
				scriptCand = it->second;
			}
			ReleaseSRWLockShared(&s_overrideLock);

			if (hasScriptCand && !scriptCand.empty())
			{
				outRelPath = std::move(scriptCand);
				return true;
			}
		}

		// Tier 2: PerNPC (PerNPC EGT uses OverrideTexturePerNPC per Blockhead contract §3.3 / §5)
		bool allowPerNPC = false;
		if (assetType == 1 || assetType == 3)
			allowPerNPC = s_cfg.bodyTexPerNPC;
		else if (assetType == 2)
			allowPerNPC = s_cfg.bodyModelPerNPC;

		if (allowPerNPC && apNPC)
		{
			const char* plugin = GetOriginatingPlugin(apNPC);
			if (plugin)
			{
				char id8[16];
				FormatID8(apNPC->GetFormID(), id8);
				char cand[MAX_PATH * 2];
				int n = snprintf(cand, sizeof(cand), "Characters\\BodyAssetOverrides\\PerNPC\\%s\\%s_%s.%s",
					plugin, id8, token, ext);
				if (n > 0 && (size_t)n < sizeof(cand))
				{
					std::string candStr(cand, (size_t)n);
					if (AssetExists(root, candStr))
					{
						outRelPath = std::move(candStr);
						return true;
					}
				}
			}
		}

		// Tier 3: PerRace (PerRace EGT uses OverrideModelPerRace per Blockhead contract §3.3 / §5)
		bool allowPerRace = false;
		if (assetType == 1)
			allowPerRace = s_cfg.bodyTexPerRace;
		else if (assetType == 2 || assetType == 3)
			allowPerRace = s_cfg.bodyModelPerRace;

		if (allowPerRace && apRace)
		{
			const SEX resolvedSex = apNPC ? (SEX)apNPC->GetSex() : aeSex;
			const char sexChar = (resolvedSex == SEX_FEMALE) ? 'F' : 'M';
			const char* raceName = apRace->GetFullName();
			if (raceName && raceName[0])
			{
				char cand[MAX_PATH * 2];
				int n = snprintf(cand, sizeof(cand), "Characters\\BodyAssetOverrides\\PerRace\\%c\\%s_%s.%s",
					sexChar, raceName, token, ext);
				if (n > 0 && (size_t)n < sizeof(cand))
				{
					std::string candStr(cand, (size_t)n);
					if (AssetExists(root, candStr))
					{
						outRelPath = std::move(candStr);
						return true;
					}
				}
			}
		}

		return false;
	}

	static bool TryAgeTextureSequence(const std::string& prefixRelToTextures, SInt32 age, BSStringT<char>& aOutFilename)
	{
		if (age > 100)
			return false;

		char cand[MAX_PATH * 2];
		int n = snprintf(cand, sizeof(cand), "%s%d.dds", prefixRelToTextures.c_str(), (int)age);
		if (n > 0 && (size_t)n < sizeof(cand) && AssetExists("Textures", std::string(cand, (size_t)n)))
		{
			aOutFilename.SPrintF("Textures\\%s", cand);
			return true;
		}

		for (SInt32 dec = age - (age % 10); dec > 0; dec -= 10)
		{
			n = snprintf(cand, sizeof(cand), "%s%d.dds", prefixRelToTextures.c_str(), (int)dec);
			if (n > 0 && (size_t)n < sizeof(cand) && AssetExists("Textures", std::string(cand, (size_t)n)))
			{
				aOutFilename.SPrintF("Textures\\%s", cand);
				return true;
			}
		}
		return false;
	}

	static void NoopSaveCallback(void* /*reserved*/)
	{
	}

	// Reset all volatile session state across LoadGame / NewGame serialization callbacks.
	static void ResetSessionOverrides(void* /*reserved*/)
	{
		AcquireSRWLockExclusive(&s_overrideLock);
		s_scriptBodyOverrides.clear();
		s_scriptHeadOverrides.clear();
		s_scriptAgePrefixes.clear();
		s_animOptOutNPCs.clear();
		ReleaseSRWLockExclusive(&s_overrideLock);

		if (!s_evaluatingEquipment)
			s_equipmentHandlers.clear();
		s_poserCameraOverridden = false;
	}

	static TESNPC* ResolveCommandTargetNPC(TESForm* explicitNPCForm, TESObjectREFR* thisObj, bool hasExplicitArg)
	{
		if (hasExplicitArg)
			return OBLIVION_CAST(explicitNPCForm, TESForm, TESNPC);
		if (thisObj)
			return OBLIVION_CAST(thisObj->GetObjectReference(), TESForm, TESNPC);
		return nullptr;
	}

	// ---- Script Command Parameter Definitions (§2) ----

	static ParamInfo kParams_Blockhead_SetAsset[SIZEOF_FMT_STRING_PARAMS + 3] =
	{
		FORMAT_STRING_PARAMS,
		{ "body part",  kParamType_Integer, 0 },
		{ "asset type", kParamType_Integer, 0 },
		{ "npc",        kParamType_NPC,     1 },
	};

	static ParamInfo kParams_Blockhead_GetResetAsset[3] =
	{
		{ "body part",  kParamType_Integer, 0 },
		{ "asset type", kParamType_Integer, 0 },
		{ "npc",        kParamType_NPC,     1 },
	};

	static ParamInfo kParams_Blockhead_OptNPC[1] =
	{
		{ "npc", kParamType_NPC, 1 },
	};

	static ParamInfo kParams_Blockhead_SetFaceGenAge[2] =
	{
		{ "age", kParamType_Integer, 0 },
		{ "npc", kParamType_NPC,     1 },
	};

	static ParamInfo kParams_Blockhead_RefreshAnimData[1] =
	{
		{ "int", kParamType_Integer, 1 },
	};

	static ParamInfo kParams_Blockhead_SetAgeTexture[SIZEOF_FMT_STRING_PARAMS + 1] =
	{
		FORMAT_STRING_PARAMS,
		{ "npc", kParamType_NPC, 1 },
	};

	static ParamInfo kParams_Blockhead_ToggleAnimOverride[2] =
	{
		{ "state", kParamType_Integer, 0 },
		{ "npc",   kParamType_NPC,     1 },
	};

	static ParamInfo kParams_Blockhead_RegisterEquipHandler[5] =
	{
		{ "handler script",       kParamType_InventoryObject, 0 },
		{ "filter ref",           kParamType_Actor,           1 },
		{ "filter npc",           kParamType_NPC,             1 },
		{ "filter race",          kParamType_Race,            1 },
		{ "filter equipped item", kParamType_InventoryObject, 1 },
	};

	static ParamInfo kParams_Blockhead_UnregisterEquipHandler[1] =
	{
		{ "handler id", kParamType_Integer, 0 },
	};

	// Sentinel pointer to distinguish an omitted optional TESForm* argument from an explicit null/0 form ref.
	static TESForm* NoArgSentinel()
	{
		static char s_tag;
		return reinterpret_cast<TESForm*>(&s_tag);
	}

	// ---- Script Command Implementations (0x27F0 - 0x27FD) ----

	// 0x27F0: SetBodyAssetOverride formatString [vars...] bodyPart:int assetType:int [npc:NPC]
	static bool Cmd_SetBodyAssetOverride_Execute(COMMAND_ARGS)
	{
		result = 0;
		char fmtBuf[kMaxMessageLength] = { 0 };
		UInt32 bodyPart = 0;
		UInt32 assetType = 0;
		TESForm* npcArg = NoArgSentinel();

		if (!ExtractFormatStringArgs(0, fmtBuf, kParams_Blockhead_SetAsset, arg1, opcodeOffset, scriptObj, eventList,
			NUM_PARAMS(kParams_Blockhead_SetAsset), &bodyPart, &assetType, &npcArg))
			return true;

		TESNPC* npc = ResolveCommandTargetNPC(npcArg, thisObj, npcArg != NoArgSentinel());
		if (!npc)
			return true;

		if (assetType < 1 || assetType > 3)
			return true;

		std::string relPath = NormalizeRelPath(fmtBuf);
		const char* root = (assetType == 1) ? "Textures" : "Meshes";
		if (relPath.size() < 3 || !AssetExists(root, relPath))
			return true;

		AcquireSRWLockExclusive(&s_overrideLock);
		s_scriptBodyOverrides[OverrideKey{ npc->GetFormID(), (SInt32)bodyPart, (SInt32)assetType }] = std::move(relPath);
		ReleaseSRWLockExclusive(&s_overrideLock);

		result = 1;
		return true;
	}

	// 0x27F1: GetBodyAssetOverride bodyPart:int assetType:int [npc:NPC] -> String
	static bool Cmd_GetBodyAssetOverride_Execute(COMMAND_ARGS)
	{
		result = 0;
		UInt32 bodyPart = 0;
		UInt32 assetType = 0;
		TESForm* npcArg = NoArgSentinel();

		if (!ExtractArgsEx(kParams_Blockhead_GetResetAsset, arg1, opcodeOffset, scriptObj, eventList,
			&bodyPart, &assetType, &npcArg))
			return true;

		TESNPC* npc = ResolveCommandTargetNPC(npcArg, thisObj, npcArg != NoArgSentinel());
		if (!npc)
			return true; // Missing target leaves string unassigned with numeric result 0 (§2)

		std::string val;
		if (assetType >= 1 && assetType <= 3)
		{
			AcquireSRWLockShared(&s_overrideLock);
			auto it = s_scriptBodyOverrides.find(OverrideKey{ npc->GetFormID(), (SInt32)bodyPart, (SInt32)assetType });
			if (it != s_scriptBodyOverrides.end())
				val = it->second;
			ReleaseSRWLockShared(&s_overrideLock);
		}

		AssignToStringVar(PASS_COMMAND_ARGS, val.c_str());
		return true;
	}

	// 0x27F2: ResetBodyAssetOverride bodyPart:int assetType:int [npc:NPC]
	static bool Cmd_ResetBodyAssetOverride_Execute(COMMAND_ARGS)
	{
		result = 0;
		UInt32 bodyPart = 0;
		UInt32 assetType = 0;
		TESForm* npcArg = NoArgSentinel();

		if (!ExtractArgsEx(kParams_Blockhead_GetResetAsset, arg1, opcodeOffset, scriptObj, eventList,
			&bodyPart, &assetType, &npcArg))
			return true;

		TESNPC* npc = ResolveCommandTargetNPC(npcArg, thisObj, npcArg != NoArgSentinel());
		if (!npc || assetType < 1 || assetType > 3)
			return true;

		AcquireSRWLockExclusive(&s_overrideLock);
		s_scriptBodyOverrides.erase(OverrideKey{ npc->GetFormID(), (SInt32)bodyPart, (SInt32)assetType });
		ReleaseSRWLockExclusive(&s_overrideLock);
		return true;
	}

	// 0x27F3: GetFaceGenAge [npc:NPC]
	static bool Cmd_GetFaceGenAge_Execute(COMMAND_ARGS)
	{
		result = 0;
		TESForm* npcArg = NoArgSentinel();

		if (!ExtractArgsEx(kParams_Blockhead_OptNPC, arg1, opcodeOffset, scriptObj, eventList, &npcArg))
			return true;

		TESNPC* npc = ResolveCommandTargetNPC(npcArg, thisObj, npcArg != NoArgSentinel());
		if (!npc)
			return true;

		FaceGenData coord;
		npc->GetFaceCoord(coord);
		result = (double)BSFaceGenManager::GetFaceCoordAttribute(&coord, FANATT_AGE, FANTYPE_GEO);
		return true;
	}

	// 0x27F4: SetFaceGenAge age:int [npc:NPC]
	static bool Cmd_SetFaceGenAge_Execute(COMMAND_ARGS)
	{
		result = 0;
		UInt32 rawAge = 0;
		TESForm* npcArg = NoArgSentinel();

		if (!ExtractArgsEx(kParams_Blockhead_SetFaceGenAge, arg1, opcodeOffset, scriptObj, eventList, &rawAge, &npcArg))
			return true;

		TESNPC* npc = ResolveCommandTargetNPC(npcArg, thisObj, npcArg != NoArgSentinel());
		if (!npc || !npc->GetFormRace())
			return true;

		// Interpreted as unsigned and clamped to [15, 65] inclusive (§2)
		UInt32 clamped = rawAge;
		if (clamped < 15u)
			clamped = 15u;
		else if (clamped > 65u)
			clamped = 65u;

		npc->SetAge((SInt32)clamped);
		return true;
	}

	// 0x27F5: SetHeadAssetOverride formatString [vars...] headPart:int assetType:int [npc:NPC]
	static bool Cmd_SetHeadAssetOverride_Execute(COMMAND_ARGS)
	{
		result = 0;
		char fmtBuf[kMaxMessageLength] = { 0 };
		UInt32 headPart = 0;
		UInt32 assetType = 0;
		TESForm* npcArg = NoArgSentinel();

		if (!ExtractFormatStringArgs(0, fmtBuf, kParams_Blockhead_SetAsset, arg1, opcodeOffset, scriptObj, eventList,
			NUM_PARAMS(kParams_Blockhead_SetAsset), &headPart, &assetType, &npcArg))
			return true;

		TESNPC* npc = ResolveCommandTargetNPC(npcArg, thisObj, npcArg != NoArgSentinel());
		if (!npc)
			return true;

		if (assetType != 1 && assetType != 2)
			return true;

		std::string relPath = NormalizeRelPath(fmtBuf);
		const char* root = (assetType == 1) ? "Textures" : "Meshes";
		if (relPath.size() < 3 || !AssetExists(root, relPath))
			return true;

		AcquireSRWLockExclusive(&s_overrideLock);
		s_scriptHeadOverrides[OverrideKey{ npc->GetFormID(), (SInt32)headPart, (SInt32)assetType }] = std::move(relPath);
		ReleaseSRWLockExclusive(&s_overrideLock);

		result = 1;
		return true;
	}

	// 0x27F6: GetHeadAssetOverride headPart:int assetType:int [npc:NPC] -> String
	static bool Cmd_GetHeadAssetOverride_Execute(COMMAND_ARGS)
	{
		result = 0;
		UInt32 headPart = 0;
		UInt32 assetType = 0;
		TESForm* npcArg = NoArgSentinel();

		if (!ExtractArgsEx(kParams_Blockhead_GetResetAsset, arg1, opcodeOffset, scriptObj, eventList,
			&headPart, &assetType, &npcArg))
			return true;

		TESNPC* npc = ResolveCommandTargetNPC(npcArg, thisObj, npcArg != NoArgSentinel());
		if (!npc)
			return true;

		std::string val;
		if (assetType == 1 || assetType == 2)
		{
			AcquireSRWLockShared(&s_overrideLock);
			auto it = s_scriptHeadOverrides.find(OverrideKey{ npc->GetFormID(), (SInt32)headPart, (SInt32)assetType });
			if (it != s_scriptHeadOverrides.end())
				val = it->second;
			ReleaseSRWLockShared(&s_overrideLock);
		}

		AssignToStringVar(PASS_COMMAND_ARGS, val.c_str());
		return true;
	}

	// 0x27F7: ResetHeadAssetOverride headPart:int assetType:int [npc:NPC]
	static bool Cmd_ResetHeadAssetOverride_Execute(COMMAND_ARGS)
	{
		result = 0;
		UInt32 headPart = 0;
		UInt32 assetType = 0;
		TESForm* npcArg = NoArgSentinel();

		if (!ExtractArgsEx(kParams_Blockhead_GetResetAsset, arg1, opcodeOffset, scriptObj, eventList,
			&headPart, &assetType, &npcArg))
			return true;

		TESNPC* npc = ResolveCommandTargetNPC(npcArg, thisObj, npcArg != NoArgSentinel());
		if (!npc || (assetType != 1 && assetType != 2))
			return true;

		AcquireSRWLockExclusive(&s_overrideLock);
		s_scriptHeadOverrides.erase(OverrideKey{ npc->GetFormID(), (SInt32)headPart, (SInt32)assetType });
		ReleaseSRWLockExclusive(&s_overrideLock);
		return true;
	}

	// 0x27F8: ref.RefreshAnimData [unused:int]
	static bool Cmd_RefreshAnimData_Execute(COMMAND_ARGS)
	{
		UInt32 unusedInt = 0;
		if (!ExtractArgsEx(kParams_Blockhead_RefreshAnimData, arg1, opcodeOffset, scriptObj, eventList, &unusedInt))
			return true;

		if (thisObj)
			thisObj->InitAnimation();
		return true;
	}

	// 0x27F9: SetAgeTextureOverride formatString [vars...] [npc:NPC]
	static bool Cmd_SetAgeTextureOverride_Execute(COMMAND_ARGS)
	{
		result = 0;
		char fmtBuf[kMaxMessageLength] = { 0 };
		TESForm* npcArg = NoArgSentinel();

		if (!ExtractFormatStringArgs(0, fmtBuf, kParams_Blockhead_SetAgeTexture, arg1, opcodeOffset, scriptObj, eventList,
			NUM_PARAMS(kParams_Blockhead_SetAgeTexture), &npcArg))
			return true;

		TESNPC* npc = ResolveCommandTargetNPC(npcArg, thisObj, npcArg != NoArgSentinel());
		if (!npc)
			return true;

		AcquireSRWLockExclusive(&s_overrideLock);
		s_scriptAgePrefixes[npc->GetFormID()] = std::string(fmtBuf);
		ReleaseSRWLockExclusive(&s_overrideLock);
		return true;
	}

	// 0x27FA: ResetAgeTextureOverride [npc:NPC]
	static bool Cmd_ResetAgeTextureOverride_Execute(COMMAND_ARGS)
	{
		result = 0;
		TESForm* npcArg = NoArgSentinel();

		if (!ExtractArgsEx(kParams_Blockhead_OptNPC, arg1, opcodeOffset, scriptObj, eventList, &npcArg))
			return true;

		TESNPC* npc = ResolveCommandTargetNPC(npcArg, thisObj, npcArg != NoArgSentinel());
		if (!npc)
			return true;

		AcquireSRWLockExclusive(&s_overrideLock);
		s_scriptAgePrefixes.erase(npc->GetFormID());
		ReleaseSRWLockExclusive(&s_overrideLock);
		return true;
	}

	// 0x27FB: ToggleAnimOverride state:int [npc:NPC]
	static bool Cmd_ToggleAnimOverride_Execute(COMMAND_ARGS)
	{
		result = 0;
		UInt32 state = 0;
		TESForm* npcArg = NoArgSentinel();

		if (!ExtractArgsEx(kParams_Blockhead_ToggleAnimOverride, arg1, opcodeOffset, scriptObj, eventList, &state, &npcArg))
			return true;

		TESNPC* npc = ResolveCommandTargetNPC(npcArg, thisObj, npcArg != NoArgSentinel());
		if (!npc)
			return true;

		AcquireSRWLockExclusive(&s_overrideLock);
		if (state == 0)
			s_animOptOutNPCs.insert(npc->GetFormID());
		else
			s_animOptOutNPCs.erase(npc->GetFormID());
		ReleaseSRWLockExclusive(&s_overrideLock);
		return true;
	}

	// 0x27FC: RegisterEquipmentOverrideHandler handlerScript:InventoryObject [filterRef:Actor] [filterNPC:NPC] [filterRace:Race] [filterItem:InventoryObject]
	static bool Cmd_RegisterEquipmentOverrideHandler_Execute(COMMAND_ARGS)
	{
		result = 0;
		TESForm* scriptForm = nullptr;
		TESForm* filterRefForm = nullptr;
		TESForm* filterNPCForm = nullptr;
		TESForm* filterRaceForm = nullptr;
		TESForm* filterItemForm = nullptr;

		if (!ExtractArgsEx(kParams_Blockhead_RegisterEquipHandler, arg1, opcodeOffset, scriptObj, eventList,
			&scriptForm, &filterRefForm, &filterNPCForm, &filterRaceForm, &filterItemForm))
			return true;

		if (!s_cfg.equipEnabled || s_evaluatingEquipment || s_nextEquipmentHandlerID > kMaxEquipmentHandlerID)
			return true;

		Script* fnScript = OBLIVION_CAST(scriptForm, TESForm, Script);
		if (!fnScript || !s_scriptIntfc || !s_scriptIntfc->IsUserFunction(fnScript))
			return true;

		TESObjectREFR* filterRef = nullptr;
		if (filterRefForm)
		{
			filterRef = OBLIVION_CAST(filterRefForm, TESForm, TESObjectREFR);
			if (!filterRef)
				return true;
		}

		TESNPC* filterNPC = nullptr;
		if (filterNPCForm)
		{
			filterNPC = OBLIVION_CAST(filterNPCForm, TESForm, TESNPC);
			if (!filterNPC)
				return true;
		}

		TESRace* filterRace = nullptr;
		if (filterRaceForm)
		{
			filterRace = OBLIVION_CAST(filterRaceForm, TESForm, TESRace);
			if (!filterRace)
				return true;
		}

		EquipmentHandler handler;
		handler.id = s_nextEquipmentHandlerID++;
		handler.script = fnScript;
		handler.filterRef = filterRef;
		handler.filterNPC = filterNPC;
		handler.filterRace = filterRace;
		handler.filterItem = filterItemForm;
		s_equipmentHandlers.push_back(handler);

		result = (double)handler.id;
		return true;
	}

	// 0x27FD: UnregisterEquipmentOverrideHandler handlerID:int
	static bool Cmd_UnregisterEquipmentOverrideHandler_Execute(COMMAND_ARGS)
	{
		result = 0;
		UInt32 handlerID = 0;

		if (!ExtractArgsEx(kParams_Blockhead_UnregisterEquipHandler, arg1, opcodeOffset, scriptObj, eventList, &handlerID))
			return true;

		if (!s_cfg.equipEnabled || s_evaluatingEquipment || handlerID == 0)
			return true;

		for (auto it = s_equipmentHandlers.begin(); it != s_equipmentHandlers.end(); ++it)
		{
			if (it->id == handlerID)
			{
				s_equipmentHandlers.erase(it);
				result = 1;
				return true;
			}
		}
		return true;
	}

	static CommandInfo kBlockheadCommands[14] =
	{
		{ "SetBodyAssetOverride",             "", 0, "Sets a scripted body asset override for an NPC",              0, NUM_PARAMS(kParams_Blockhead_SetAsset),               kParams_Blockhead_SetAsset,               Cmd_SetBodyAssetOverride_Execute,             Cmd_Default_Parse, nullptr, 0 },
		{ "GetBodyAssetOverride",             "", 0, "Returns the scripted body asset override path for an NPC",    0, NUM_PARAMS(kParams_Blockhead_GetResetAsset),          kParams_Blockhead_GetResetAsset,          Cmd_GetBodyAssetOverride_Execute,             Cmd_Default_Parse, nullptr, 0 },
		{ "ResetBodyAssetOverride",           "", 0, "Clears a scripted body asset override for an NPC",            0, NUM_PARAMS(kParams_Blockhead_GetResetAsset),          kParams_Blockhead_GetResetAsset,          Cmd_ResetBodyAssetOverride_Execute,           Cmd_Default_Parse, nullptr, 0 },
		{ "GetFaceGenAge",                    "", 0, "Returns the NPC's FaceGen age",                               0, NUM_PARAMS(kParams_Blockhead_OptNPC),                 kParams_Blockhead_OptNPC,                 Cmd_GetFaceGenAge_Execute,                    Cmd_Default_Parse, nullptr, 0 },
		{ "SetFaceGenAge",                    "", 0, "Sets the NPC's FaceGen age (clamped 15..65)",                 0, NUM_PARAMS(kParams_Blockhead_SetFaceGenAge),          kParams_Blockhead_SetFaceGenAge,          Cmd_SetFaceGenAge_Execute,                    Cmd_Default_Parse, nullptr, 0 },
		{ "SetHeadAssetOverride",             "", 0, "Sets a scripted head asset override for an NPC",              0, NUM_PARAMS(kParams_Blockhead_SetAsset),               kParams_Blockhead_SetAsset,               Cmd_SetHeadAssetOverride_Execute,             Cmd_Default_Parse, nullptr, 0 },
		{ "GetHeadAssetOverride",             "", 0, "Returns the scripted head asset override path for an NPC",    0, NUM_PARAMS(kParams_Blockhead_GetResetAsset),          kParams_Blockhead_GetResetAsset,          Cmd_GetHeadAssetOverride_Execute,             Cmd_Default_Parse, nullptr, 0 },
		{ "ResetHeadAssetOverride",           "", 0, "Clears a scripted head asset override for an NPC",            0, NUM_PARAMS(kParams_Blockhead_GetResetAsset),          kParams_Blockhead_GetResetAsset,          Cmd_ResetHeadAssetOverride_Execute,           Cmd_Default_Parse, nullptr, 0 },
		{ "RefreshAnimData",                  "", 0, "Refreshes the calling reference's animation data",            1, NUM_PARAMS(kParams_Blockhead_RefreshAnimData),        kParams_Blockhead_RefreshAnimData,        Cmd_RefreshAnimData_Execute,                  Cmd_Default_Parse, nullptr, 0 },
		{ "SetAgeTextureOverride",            "", 0, "Sets a scripted age texture prefix for an NPC",               0, NUM_PARAMS(kParams_Blockhead_SetAgeTexture),          kParams_Blockhead_SetAgeTexture,          Cmd_SetAgeTextureOverride_Execute,            Cmd_Default_Parse, nullptr, 0 },
		{ "ResetAgeTextureOverride",          "", 0, "Clears a scripted age texture prefix for an NPC",             0, NUM_PARAMS(kParams_Blockhead_OptNPC),                 kParams_Blockhead_OptNPC,                 Cmd_ResetAgeTextureOverride_Execute,          Cmd_Default_Parse, nullptr, 0 },
		{ "ToggleAnimOverride",               "", 0, "Toggles Blockhead special animation overrides for an NPC",    0, NUM_PARAMS(kParams_Blockhead_ToggleAnimOverride),     kParams_Blockhead_ToggleAnimOverride,     Cmd_ToggleAnimOverride_Execute,               Cmd_Default_Parse, nullptr, 0 },
		{ "RegisterEquipmentOverrideHandler", "", 0, "Registers a UDF handler for equipment model overrides",       0, NUM_PARAMS(kParams_Blockhead_RegisterEquipHandler),   kParams_Blockhead_RegisterEquipHandler,   Cmd_RegisterEquipmentOverrideHandler_Execute, Cmd_Default_Parse, nullptr, 0 },
		{ "UnregisterEquipmentOverrideHandler","",0, "Unregisters an equipment override UDF handler by ID",         0, NUM_PARAMS(kParams_Blockhead_UnregisterEquipHandler), kParams_Blockhead_UnregisterEquipHandler, Cmd_UnregisterEquipmentOverrideHandler_Execute,Cmd_Default_Parse, nullptr, 0 },
	};

	static bool Blockhead_Query(const OBSEInterface* obse, PluginInfo* info)
	{
		if (!obse || !info || obse->isEditor)
			return false;
		std::string obseIni = GetObseIniPath();
		if (GetPrivateProfileInt("Extensions", "bBuiltinBlockhead", 1, obseIni.c_str()) == 0)
			return false;

		info->infoVersion = PluginInfo::kInfoVersion;
		info->name = "Blockhead";
		info->version = kBlockheadVersion;
		return true;
	}

	static bool Blockhead_Load(const OBSEInterface* obse)
	{
		if (!obse)
			return false;

		s_pluginHandle = obse->GetPluginHandle();
		s_arrayIntfc = static_cast<const OBSEArrayVarInterface*>(obse->QueryInterface(kInterface_ArrayVar));
		s_scriptIntfc = static_cast<const OBSEScriptInterface*>(obse->QueryInterface(kInterface_Script));
		auto* serIntfc = static_cast<OBSESerializationInterface*>(obse->QueryInterface(kInterface_Serialization));

		LoadBlockheadIni();

		if (serIntfc)
		{
			// Blockhead writes zero co-save records; clear volatile overrides on LoadGame and NewGame.
			serIntfc->SetSaveCallback(s_pluginHandle, NoopSaveCallback);
			serIntfc->SetLoadCallback(s_pluginHandle, ResetSessionOverrides);
			serIntfc->SetNewGameCallback(s_pluginHandle, ResetSessionOverrides);
		}

		obse->SetOpcodeBase(kBlockheadOpcodeBase);
		for (size_t i = 0; i < 14; ++i)
		{
			if (i == 1 || i == 6) // 0x27F1 GetBodyAssetOverride, 0x27F6 GetHeadAssetOverride
				obse->RegisterTypedCommand(&kBlockheadCommands[i], kRetnType_String);
			else
				obse->RegisterCommand(&kBlockheadCommands[i]);
		}

		s_blockheadActive = true;
		return true;
	}

	// Case-insensitive substring helper for _BLKD_ tag checks.
	static bool ContainsCaseInsensitive(const char* haystack, const char* needle)
	{
		if (!haystack || !needle || !needle[0])
			return false;
		size_t nlen = strlen(needle);
		for (const char* p = haystack; *p; ++p)
		{
			if (_strnicmp(p, needle, nlen) == 0)
				return true;
		}
		return false;
	}

	static void ScanSpecialAnimMatches(TESAnimation* anim, const std::string& specialAnimsDir, const std::string& requiredSuffixWithExt)
	{
		if (!anim || specialAnimsDir.empty() || requiredSuffixWithExt.empty())
			return;

		std::string pattern = specialAnimsDir + "\\*" + requiredSuffixWithExt;
		WIN32_FIND_DATAA fd;
		HANDLE hFind = FindFirstFileA(pattern.c_str(), &fd);
		if (hFind == INVALID_HANDLE_VALUE)
			return;

		do
		{
			if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
				continue;
			size_t fnLen = strlen(fd.cFileName);
			if (fnLen <= requiredSuffixWithExt.size())
				continue;
			if (_stricmp(fd.cFileName + fnLen - requiredSuffixWithExt.size(), requiredSuffixWithExt.c_str()) == 0)
				anim->AddKFFile(fd.cFileName);
		} while (FindNextFileA(hFind, &fd));
		FindClose(hFind);
	}
}

OBSE_REGISTER_EXTENSION(Blockhead_Query, Blockhead_Load);

// ============================================================================
// Engine Hook Entry Points (declared in OBSE/Hooks.h)
// ============================================================================

TESModel* OBSEHooks::BlockheadGetHeadModel(TESRace* apRace, TESNPC* apNPC, UInt32 auiPart, TESModel* apDefault)
{
	if (!s_blockheadActive)
		return apDefault;
	const char* defPath = apDefault ? apDefault->GetModel() : nullptr;
	std::string over;
	if (ResolveHeadOverridePath(apRace, apNPC, auiPart, 2, defPath, over))
		return InternModel(over);
	return apDefault;
}

TESTexture* OBSEHooks::BlockheadGetHeadTexture(TESRace* apRace, TESNPC* apNPC, UInt32 auiPart, TESTexture* apDefault)
{
	if (!s_blockheadActive)
		return apDefault;
	const char* defPath = apDefault ? apDefault->GetTextureName() : nullptr;
	std::string over;
	if (ResolveHeadOverridePath(apRace, apNPC, auiPart, 1, defPath, over))
		return InternTexture(over);
	return apDefault;
}

const char* OBSEHooks::BlockheadGetHairModelPath(TESHair* apHair, SInt32 aeSex)
{
	const char* defPath = apHair ? apHair->GetModel() : nullptr;
	if (!s_blockheadActive || !s_cfg.hairGenderModels || !defPath || !defPath[0])
		return defPath;
	const char sexChar = (aeSex == SEX_FEMALE) ? 'F' : 'M';
	std::string cand;
	if (BuildSuffixedPath(defPath, '-', sexChar, ".nif", cand) && AssetExists("Meshes", cand))
		return InternCString(cand);
	return defPath;
}

const char* OBSEHooks::BlockheadGetHairTexturePath(TESHair* apHair, SInt32 aeSex)
{
	const char* defPath = apHair ? apHair->GetTextureName() : nullptr;
	if (!s_blockheadActive || !s_cfg.hairGenderTextures || !defPath || !defPath[0])
		return defPath;
	const char sexChar = (aeSex == SEX_FEMALE) ? 'F' : 'M';
	std::string cand;
	if (BuildSuffixedPath(defPath, '-', sexChar, ".dds", cand) && AssetExists("Textures", cand))
		return InternCString(cand);
	return defPath;
}

bool OBSEHooks::BlockheadGetAgeDetailTexture(TESNPC* apNPC, SInt32 aeSex, SInt32 aiAge, const char* apOrigHeadTex,
	const char* apCurrentHeadTex, char* apOutPath, UInt32 auiOutSize)
{
	if (!apOutPath || !auiOutSize)
		return false;
	apOutPath[0] = '\0';

	if (!s_blockheadActive || !apNPC)
	{
		BSStringT<char> vanillaDetail;
		if (aiAge >= 0 && BSFaceGenManager::GetAsNearestDetailDDSFile(
				vanillaDetail, (SEX)aeSex, (UInt8)aiAge, apCurrentHeadTex ? apCurrentHeadTex : ""))
		{
			snprintf(apOutPath, auiOutSize, "%s", vanillaDetail.m_data);
			return apOutPath[0] != '\0';
		}
		return false;
	}

	if (aiAge > 100 || aeSex < 0 || aeSex >= SEX_COUNT)
		return false;

	BSStringT<char> resolved;

	// Tier 1: Scripted prefix (may be empty)
	bool hasScriptPrefix = false;
	std::string scriptPrefix;
	AcquireSRWLockShared(&s_overrideLock);
	auto it = s_scriptAgePrefixes.find(apNPC->GetFormID());
	if (it != s_scriptAgePrefixes.end())
	{
		hasScriptPrefix = true;
		scriptPrefix = it->second;
	}
	ReleaseSRWLockShared(&s_overrideLock);

	if (hasScriptPrefix && TryAgeTextureSequence(scriptPrefix, aiAge, resolved))
	{
		snprintf(apOutPath, auiOutSize, "%s", resolved.m_data);
		return true;
	}

	// Tier 2: PerNPC directory (Characters\AgeTextureOverrides\<Plugin>\<ID8>_<Age>.dds)
	const char* plugin = GetOriginatingPlugin(apNPC);
	if (plugin)
	{
		char id8[16];
		FormatID8(apNPC->GetFormID(), id8);
		char perNpcPrefix[MAX_PATH * 2];
		int n = snprintf(perNpcPrefix, sizeof(perNpcPrefix), "Characters\\AgeTextureOverrides\\%s\\%s_", plugin, id8);
		if (n > 0 && (size_t)n < sizeof(perNpcPrefix) &&
			TryAgeTextureSequence(std::string(perNpcPrefix, (size_t)n), aiAge, resolved))
		{
			snprintf(apOutPath, auiOutSize, "%s", resolved.m_data);
			return true;
		}
	}

	// Tier 3: Retained original head diffuse stem (when slot 0 was overridden and had an original diffuse),
	// otherwise the base path supplied by the current FaceGen call, plus base NPC sex ('M'/'F') + <Age>.dds.
	const char* ageSrc = (apOrigHeadTex && apOrigHeadTex[0]) ? apOrigHeadTex : apCurrentHeadTex;
	if (ageSrc)
	{
		size_t srcLen = strlen(ageSrc);
		if (srcLen >= 4)
		{
			std::string stem(ageSrc, srcLen - 4);
			stem.push_back((apNPC->GetSex() == SEX_FEMALE) ? 'F' : 'M');
			if (TryAgeTextureSequence(stem, aiAge, resolved))
			{
				snprintf(apOutPath, auiOutSize, "%s", resolved.m_data);
				return true;
			}
		}
	}

	// Complete miss for a valid NPC yields an empty path with no vanilla retry.
	return false;
}

TESModel* OBSEHooks::BlockheadGetBodyModel(TESRace* apRace, TESNPC* apNPC, SInt32 aeSex, UInt32 auiBipedSlot, TESModel* apDefault)
{
	if (!s_blockheadActive)
		return apDefault;
	std::string over;
	if (ResolveBodyOverridePath(apRace, apNPC, (SEX)aeSex, auiBipedSlot, 2, over))
		return InternModel(over);
	return apDefault;
}

const char* OBSEHooks::BlockheadGetBodyTexturePath(TESRace* apRace, TESNPC* apNPC, SInt32 aeSex, UInt32 auiBipedSlot, const char* apDefault)
{
	if (!s_blockheadActive)
		return apDefault;
	std::string over;
	if (ResolveBodyOverridePath(apRace, apNPC, (SEX)aeSex, auiBipedSlot, 1, over))
		return InternCString(over);
	return apDefault;
}

const char* OBSEHooks::BlockheadGetBodyEGTPath(TESRace* apRace, TESNPC* apNPC, SInt32 aeSex, UInt32 auiBipedSlot)
{
	if (!s_blockheadActive)
		return nullptr;
	std::string over;
	if (!ResolveBodyOverridePath(apRace, apNPC, (SEX)aeSex, auiBipedSlot, 3, over))
		return nullptr;
	return InternCString(over);
}

bool OBSEHooks::BlockheadGetBodyAuxFilename(char* apOut, UInt32 auiOutSize, const char* apDiffusePath, const char* apSuffix)
{
	if (!s_blockheadActive || !apOut || !auiOutSize)
		return false;
	apOut[0] = '\0';
	if (!apDiffusePath || !apDiffusePath[0] || !apSuffix)
		return true;

	size_t inLen = strlen(apDiffusePath);
	if (inLen >= 0x200)
		return false;

	const char* dot = strrchr(apDiffusePath, '.');
	if (!dot)
		return true; // No dot -> empty returned path
	size_t extLen = strlen(dot);
	if (extLen >= 50)
		return false;

	// Only backslash counts when locating the final directory separator.
	const char* lastBackslash = strrchr(apDiffusePath, '\\');
	const char* lastUnderscore = strrchr(apDiffusePath, '_');

	const char* stemEnd = dot;
	if (lastUnderscore && lastUnderscore < dot && (!lastBackslash || lastUnderscore > lastBackslash))
	{
		bool preserveFullStem = false;
		const char* afterUnderscore = lastUnderscore + 1;

		if (strstr(apDiffusePath, "HeadAssetOverrides") != nullptr)
		{
			static const char* const kHeadPrefixes[9] = {
				"Head", "EarsMale", "EarsFemale", "Mouth", "TeethLower",
				"TeethUpper", "Tongue", "EyesLeft", "EyesRight"
			};
			for (const char* pfx : kHeadPrefixes)
			{
				if (strncmp(afterUnderscore, pfx, strlen(pfx)) == 0)
				{
					preserveFullStem = true;
					break;
				}
			}
		}

		if (!preserveFullStem && strstr(apDiffusePath, "BodyAssetOverrides") != nullptr)
		{
			static const char* const kBodyPrefixes[5] = {
				"UpperBody", "LowerBody", "Hand", "Foot", "Tail"
			};
			for (const char* pfx : kBodyPrefixes)
			{
				if (strncmp(afterUnderscore, pfx, strlen(pfx)) == 0)
				{
					preserveFullStem = true;
					break;
				}
			}
		}

		if (!preserveFullStem)
			stemEnd = lastUnderscore;
	}

	std::string stem(apDiffusePath, (size_t)(stemEnd - apDiffusePath));
	bool hasRoot = (!stem.empty() && stem[0] == '\\') ||
		(stem.size() >= 2 && stem[1] == ':') ||
		(stem.size() >= 4 && _strnicmp(stem.c_str(), "data", 4) == 0);

	if (hasRoot)
		snprintf(apOut, auiOutSize, "%s%s%s", stem.c_str(), apSuffix, dot);
	else
		snprintf(apOut, auiOutSize, "Data\\%s%s%s", stem.c_str(), apSuffix, dot);
	return true;
}

void OBSEHooks::BlockheadRefreshSpecialAnims(TESObjectREFR* /*apRef*/, TESNPC* apNPC)
{
	if (!s_blockheadActive || !apNPC)
		return;

	// 1. Always remove existing _BLKD_ entries first, even when opted out or disabled in INI.
	BSSimpleList<const char*>* kfList = apNPC->GetKFFiles();
	if (kfList)
	{
		std::vector<const char*> toRemove;
		for (BSSimpleList<const char*>* cur = kfList; cur; cur = cur->m_pkNext)
		{
			if (cur->m_item && ContainsCaseInsensitive(cur->m_item, "_BLKD_"))
				toRemove.push_back(cur->m_item);
		}
		for (const char* item : toRemove)
		{
			kfList->Remove(item);
			delete[] item;
		}
	}

	// 2. Check opt-out set by ToggleAnimOverride(0) and race requirement.
	bool optedOut = false;
	AcquireSRWLockShared(&s_overrideLock);
	optedOut = (s_animOptOutNPCs.find(apNPC->GetFormID()) != s_animOptOutNPCs.end());
	ReleaseSRWLockShared(&s_overrideLock);

	TESRace* race = apNPC->GetRace();
	if (optedOut || !race)
		return;

	if (!s_cfg.animPerRace && !s_cfg.animPerNPC)
		return;

	const char* skelModel = apNPC->GetModel();
	if (!skelModel || !skelModel[0])
		return;
	const char* slash = strrchr(skelModel, '\\');
	if (!slash || slash == skelModel)
		return;
	std::string skelRel(skelModel, (size_t)(slash - skelModel));

	std::string baseDir = GetOblivionDirectory();
	std::string specialDir = baseDir + "Data\\Meshes\\" + skelRel + "\\SpecialAnims";

	// 3. PerRace appended before PerNPC in filesystem enumeration order; race display name >= 3 bytes.
	if (s_cfg.animPerRace)
	{
		const char* raceName = race->GetFullName();
		if (raceName && strlen(raceName) >= 3)
		{
			const char sexChar = (apNPC->GetSex() == SEX_FEMALE) ? 'F' : 'M';
			char suffix[MAX_PATH];
			int n = snprintf(suffix, sizeof(suffix), "_BLKD_PERRACE_%s_%c.kf", raceName, sexChar);
			if (n > 0 && (size_t)n < sizeof(suffix))
				ScanSpecialAnimMatches(apNPC, specialDir, std::string(suffix, (size_t)n));
		}
	}

	if (s_cfg.animPerNPC)
	{
		const char* plugin = GetOriginatingPlugin(apNPC);
		if (plugin)
		{
			char id8[16];
			FormatID8(apNPC->GetFormID(), id8);
			char suffix[MAX_PATH];
			int n = snprintf(suffix, sizeof(suffix), "_BLKD_PERNPC_%s_%s.kf", plugin, id8);
			if (n > 0 && (size_t)n < sizeof(suffix))
				ScanSpecialAnimMatches(apNPC, specialDir, std::string(suffix, (size_t)n));
		}
	}
}

void OBSEHooks::BlockheadApplyInventoryIdleOverrides(void* apKfFileList)
{
	if (!s_blockheadActive || !s_cfg.invIdleEnabled || !apKfFileList)
		return;

	struct IdleSlot
	{
		const char* basename;
		const std::string* configured;
	};

	const IdleSlot kSlots[11] = {
		{ "Idle.kf",                nullptr },
		{ "HandToHandIdle.kf",      &s_cfg.invHandToHandIdle },
		{ "HandToHandTorchIdle.kf", &s_cfg.invHandToHandTorchIdle },
		{ "OneHandIdle.kf",         &s_cfg.invOneHandIdle },
		{ "OneHandTorchIdle.kf",    &s_cfg.invOneHandTorchIdle },
		{ "TwoHandIdle.kf",         &s_cfg.invTwoHandIdle },
		{ "TwoHandTorchIdle.kf",    nullptr },
		{ "StaffIdle.kf",           &s_cfg.invStaffIdle },
		{ "StaffTorchIdle.kf",      nullptr },
		{ "BowIdle.kf",             &s_cfg.invBowIdle },
		{ "BowTorchIdle.kf",        nullptr },
	};

	auto* list = static_cast<BSSimpleList<const char*>*>(apKfFileList);
	size_t tablePos = 0;
	for (BSSimpleList<const char*>* cur = list; cur && cur->m_item; cur = cur->m_pkNext)
	{
		const char* item = cur->m_item;
		const char* slash = strrchr(item, '\\');
		if (!slash)
			break;
		const char* base = slash + 1;

		while (tablePos < 11 && _stricmp(base, kSlots[tablePos].basename) != 0)
			++tablePos;
		if (tablePos >= 11)
			break; // Unmatched or out-of-order entry ends the search

		const std::string* cfg = kSlots[tablePos].configured;
		++tablePos;

		if (!cfg || cfg->size() < 4 || !FileFinder::pFinder)
			continue;

		std::string dir(item, (size_t)(slash - item));
		std::string cand = "Meshes\\" + dir + "\\" + *cfg;
		if (cand.size() >= 0x104)
			continue;

		if (FileFinder::pFinder->Exist(cand.c_str(), nullptr, FileFinder::SKIP_NONE, 0xFFFFFFFF) != FileFinder::NOTFOUND)
		{
			// Replace the MAX_PATH (0x104) FormHeap entry in place with "Meshes\<Dir>\<INIValue>".
			memcpy(const_cast<char*>(item), cand.c_str(), cand.size() + 1);
		}
	}
}

TESModel* OBSEHooks::BlockheadEvalEquipmentOverride(TESObjectREFR* apWearer, TESForm* apItem, SInt32 aeSex, SInt32 aeBipedObject)
{
	if (!s_blockheadActive || !s_cfg.equipEnabled || s_evaluatingEquipment || s_equipmentHandlers.empty())
		return nullptr;
	if (!apWearer || !apItem || !s_scriptIntfc || !s_arrayIntfc || aeSex < 0 || aeSex >= SEX_COUNT)
		return nullptr;

	TESBipedModelForm* origBiped = OBLIVION_CAST(apItem, TESForm, TESBipedModelForm);
	if (!origBiped)
		return nullptr;

	const bool hasRing = origBiped->FillsBipedSlot(BO_RIGHT_RING, false) || origBiped->FillsBipedSlot(BO_LEFT_RING, false);
	bool hasOccupiedSlot = false;
	if ((aeBipedObject == BO_RIGHT_RING || aeBipedObject == BO_LEFT_RING) && hasRing)
	{
		hasOccupiedSlot = true;
	}
	else
	{
		for (UInt32 s = 0; s < 16; ++s)
		{
			if (origBiped->FillsBipedSlot((BIPED_OBJECT)s, true))
			{
				hasOccupiedSlot = true;
				break;
			}
		}
	}
	if (!hasOccupiedSlot)
		return nullptr;

	TESNPC* npc = OBLIVION_CAST(apWearer->GetObjectReference(), TESForm, TESNPC);
	if (!npc)
		return nullptr;
	TESRace* race = npc->GetRace();
	if (!race)
		return nullptr;

	struct EvalGuard
	{
		EvalGuard() { s_evaluatingEquipment = true; }
		~EvalGuard() { s_evaluatingEquipment = false; }
	} guard;

	bool hasWinner = false;
	SInt32 bestPriority = 0;
	UInt32 bestID = 0;
	TESModel* bestModel = nullptr;
	const uintptr_t isFemaleArg = (aeSex == SEX_FEMALE) ? 1u : 0u;

	for (const EquipmentHandler& h : s_equipmentHandlers)
	{
		if (!h.script)
			continue;
		if (h.filterRef && h.filterRef != apWearer)
			continue;
		if (h.filterNPC && h.filterNPC != npc)
			continue;
		if (h.filterRace && h.filterRace != race)
			continue;
		if (h.filterItem && h.filterItem != apItem)
			continue;

		OBSEArrayElement udfRes;
		if (!s_scriptIntfc->CallFunction(h.script, apWearer, nullptr, &udfRes, 4,
			(void*)apItem, (void*)npc, (void*)race, (void*)isFemaleArg))
			continue;

		if (udfRes.GetType() != OBSEArrayElement::kType_Array)
			continue;
		OBSEArrayVarInterface::Array* arr = udfRes.Array();
		if (!arr || s_arrayIntfc->GetArraySize(arr) != 2)
			continue;

		OBSEArrayElement elemPrio;
		OBSEArrayElement elemForm;
		if (!s_arrayIntfc->GetElement(arr, OBSEArrayElement(0.0), elemPrio) ||
			!s_arrayIntfc->GetElement(arr, OBSEArrayElement(1.0), elemForm))
			continue;

		if (elemPrio.GetType() != OBSEArrayElement::kType_Numeric ||
			elemForm.GetType() != OBSEArrayElement::kType_Form)
			continue;

		double rawPrio = elemPrio.Number();
		if (std::isnan(rawPrio))
			continue;
		if (rawPrio < 0.0)
			rawPrio = 0.0;
		else if (rawPrio > 100.0)
			rawPrio = 100.0;
		SInt32 prio = (SInt32)rawPrio;

		TESForm* replForm = elemForm.Form();
		if (!replForm)
			continue;
		if (s_cfg.equipCheckSourceType && replForm->GetFormType() != apItem->GetFormType())
			continue;

		TESBipedModelForm* replBiped = OBLIVION_CAST(replForm, TESForm, TESBipedModelForm);
		if (!replBiped)
			continue;
		TESModel& sexBipedModel = OBSEAccess::TESBipedModelForm_bipedModel(replBiped)[aeSex];
		if (sexBipedModel.GetModelLength() == 0)
			continue;

		// Winner maximizes (score, registration ID) lexicographically.
		if (!hasWinner || prio > bestPriority || (prio == bestPriority && h.id > bestID))
		{
			hasWinner = true;
			bestPriority = prio;
			bestID = h.id;
			bestModel = &sexBipedModel;
		}
	}

	return hasWinner ? bestModel : nullptr;
}

bool OBSEHooks::BlockheadRaceMenuPoserEnabled()
{
	return s_blockheadActive && s_cfg.poserEnabled;
}

bool OBSEHooks::BlockheadRaceMenuPoserCameraOverridden()
{
	if (!s_blockheadActive || !s_cfg.poserEnabled || !Interface::IsMenuIDVisible(Interface::eRaceSexMenu, 0))
	{
		s_poserCameraOverridden = false;
		return false;
	}
	return s_poserCameraOverridden;
}

bool OBSEHooks::BlockheadHasActiveOverrides()
{
	if (!s_blockheadActive)
		return false;
	if (s_hasActiveOverrides)
		return true;
	AcquireSRWLockShared(&s_overrideLock);
	const bool hasScript = !s_scriptBodyOverrides.empty() || !s_scriptHeadOverrides.empty() || !s_scriptAgePrefixes.empty();
	ReleaseSRWLockShared(&s_overrideLock);
	return hasScript;
}

void OBSEHooks::BlockheadRaceMenuRefreshPlayer3D()
{
	s_poserCameraOverridden = false;
	if (!s_blockheadActive || !s_cfg.poserEnabled || !pPlayer)
		return;

	TESModel* model = dynamic_cast<TESModel*>((TESForm*)pPlayer->GetObjectReference());
	if (!model)
		return;

	const char* rawSkel = model->TESModel::GetModel();
	std::string skelCopy(rawSkel ? rawSkel : "");
	const char* skelArg = skelCopy.empty() ? nullptr : skelCopy.c_str();

	const bool wasFirstPerson = !pPlayer->Is3rdPerson();
	if (wasFirstPerson)
		pPlayer->SetFirstPerson(false);
	PlayerCharacter_SetSkeletonPath(skelArg);
	if (wasFirstPerson)
		pPlayer->SetFirstPerson(true);
}

void OBSEHooks::BlockheadRaceMenuPoserInputTick()
{
	if (!s_blockheadActive || !s_cfg.poserEnabled || !Interface::IsMenuIDVisible(Interface::eRaceSexMenu, 0))
	{
		s_poserCameraOverridden = false;
		return;
	}
	if (!g_inputGlobal || !Interface::IsTopMenuID(Interface::eRaceSexMenu) || IsConsoleOpen())
		return;

	if (Tile* pMenuTile = (Tile*)Tile::GetMenuByClass(Interface::eRaceSexMenu))
	{
		if (RaceSexMenu* pRaceMenu = dynamic_cast<RaceSexMenu*>(pMenuTile->GetMenu()))
		{
			EditableTextField* pField = OBSEAccess::RaceSexMenu_pNameTextField(pRaceMenu);
			if (pField && pField->EditingText())
				return;
		}
	}

	SceneGraph* pWorldRoot = OBSEAccess::Main_spWorldRoot<Main>();
	NiAVObject* pCamNode = pWorldRoot ? pWorldRoot->GetAt(0) : nullptr;
	if (!pCamNode || !g_inputGlobal->CurrentKeyState)
		return;

	const UInt8* keys = g_inputGlobal->CurrentKeyState;
	const bool fwd = (keys[DIK_W] != 0) || (keys[DIK_UP] != 0);
	const bool back = (keys[DIK_S] != 0) || (keys[DIK_DOWN] != 0);
	const bool left = (keys[DIK_A] != 0) || (keys[DIK_LEFT] != 0);
	const bool right = (keys[DIK_D] != 0) || (keys[DIK_RIGHT] != 0);
	const bool shiftHeld = (keys[DIK_LSHIFT] != 0) || (keys[DIK_RSHIFT] != 0);
	const bool tabHeld = (keys[DIK_TAB] != 0);

	float fwdCoeff = 0.0f;
	if (back)
		fwdCoeff = -1.0f;
	else if (fwd)
		fwdCoeff = 1.0f;

	float latCoeff = 0.0f;
	if (left)
		latCoeff = -1.0f;
	else if (right)
		latCoeff = 1.0f;

	const NiMatrix3 worldRot = pCamNode->GetWorldRotate();
	bool moved = false;

	if (fwdCoeff != 0.0f || latCoeff != 0.0f)
	{
		NiPoint3 col0, col1;
		worldRot.GetCol(0, col0);
		worldRot.GetCol(1, col1);
		NiPoint3 delta = (col1 * fwdCoeff + col0 * latCoeff) * s_cfg.poserMovementSpeed;
		pCamNode->SetTranslate(pCamNode->GetTranslate() + delta);
		pCamNode->SetWorldTranslate(pCamNode->GetWorldTranslate() + delta);
		moved = true;
	}

	if (shiftHeld && g_inputGlobal->CurrentMouseState)
	{
		const LONG dx = g_inputGlobal->CurrentMouseState->lX;
		const LONG dy = g_inputGlobal->CurrentMouseState->lY;
		if (dx != 0 || dy != 0)
		{
			const float angleZ = ((float)dx / 100.0f) * s_cfg.poserRotationSpeed * 0.5f;
			const float angleX = ((float)dy / 100.0f) * s_cfg.poserRotationSpeed * 0.5f;
			NiMatrix3 rotZ, rotX;
			rotZ.MakeZRotation(angleZ);
			rotX.MakeXRotation(angleX);
			pCamNode->SetRotate(rotZ * worldRot * rotX);
			moved = true;
		}
	}

	if (moved)
		s_poserCameraOverridden = true;

	if (moved || shiftHeld || tabHeld)
		pCamNode->Update(0.0f, true);
}
