#include "OBSE/obse_prefix.h"
// Clean-room native Blockhead v11.1 built-in OBSE extension (opcode base 0x27F0).
// Implemented strictly from the public modder contract / specification.

#include "OBSE/Ext_Blockhead.h"
#include "OBSE/Access.h"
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

	// Custom body modulation texture palette names per NPC FormID for ClearBodyTexturesFromPalette.
	static SRWLOCK s_paletteLock = SRWLOCK_INIT;
	static std::unordered_map<UInt32, std::vector<std::string>> s_customBodyPaletteKeys;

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

	// RaceSexMenu Poser state (main thread only)
	static bool s_poserCustomActive = false;
	static NiPoint3 s_poserCamPos = NiPoint3::ZERO;
	static float s_poserYaw = 0.0f;
	static float s_poserPitch = 0.0f;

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
		// Trim surrounding whitespace
		const char* start = outBuf;
		while (*start && isspace((unsigned char)*start))
			++start;
		size_t len = strlen(start);
		while (len > 0 && isspace((unsigned char)start[len - 1]))
			--len;
		return std::string(start, len);
	}

	static void LoadBlockheadIni()
	{
		std::string ini = GetBlockheadIniPath();
		const char* p = ini.c_str();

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
			slot = std::make_unique<std::string>(relPath);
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
		if (!origRelPath || !origRelPath[0])
			return false;
		std::string norm = NormalizeRelPath(origRelPath);
		size_t slash = norm.find_last_of('\\');
		size_t dot = norm.find_last_of('.');
		std::string stem;
		if (dot != std::string::npos && (slash == std::string::npos || dot > slash))
			stem = norm.substr(0, dot);
		else
			stem = norm;
		if (stem.empty())
			return false;
		outRel = stem;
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

		// Tier 1: Scripted override
		if (apNPC)
		{
			std::string scriptCand;
			AcquireSRWLockShared(&s_overrideLock);
			auto it = s_scriptHeadOverrides.find(OverrideKey{ apNPC->GetFormID(), (SInt32)partID, assetType });
			if (it != s_scriptHeadOverrides.end())
				scriptCand = it->second;
			ReleaseSRWLockShared(&s_overrideLock);

			if (!scriptCand.empty() && AssetExists(root, scriptCand))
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
				// Assigned EarsMale (1) and EarsFemale (2) are already gender-specific; keep original at Tier 3.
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
				// Unassigned race slot -> shared PerRace folder (ears only for matching sex).
				if ((partID == 1 && sex != SEX_MALE) || (partID == 2 && sex != SEX_FEMALE))
					return false;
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

		// Tier 1: Scripted override
		if (apNPC)
		{
			std::string scriptCand;
			AcquireSRWLockShared(&s_overrideLock);
			auto it = s_scriptBodyOverrides.find(OverrideKey{ apNPC->GetFormID(), (SInt32)partID, assetType });
			if (it != s_scriptBodyOverrides.end())
				scriptCand = it->second;
			ReleaseSRWLockShared(&s_overrideLock);

			if (!scriptCand.empty() && AssetExists(root, scriptCand))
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
		if (prefixRelToTextures.empty() || age < 0 || age > 100)
			return false;

		char cand[MAX_PATH * 2];
		int n = snprintf(cand, sizeof(cand), "%s%d.dds", prefixRelToTextures.c_str(), (int)age);
		if (n > 0 && (size_t)n < sizeof(cand) && AssetExists("Textures", std::string(cand, (size_t)n)))
		{
			aOutFilename.SPrintF("Textures\\%s", cand);
			return true;
		}

		for (SInt32 dec = (age / 10) * 10; dec >= 10; dec -= 10)
		{
			if (dec == age)
				continue;
			n = snprintf(cand, sizeof(cand), "%s%d.dds", prefixRelToTextures.c_str(), (int)dec);
			if (n > 0 && (size_t)n < sizeof(cand) && AssetExists("Textures", std::string(cand, (size_t)n)))
			{
				aOutFilename.SPrintF("Textures\\%s", cand);
				return true;
			}
		}
		return false;
	}

	static UInt32 HashStringFNV1a(const std::string& s)
	{
		UInt32 h = 2166136261u;
		for (char c : s)
		{
			unsigned char uc = (unsigned char)tolower((unsigned char)c);
			if (uc == '/') uc = '\\';
			h ^= uc;
			h *= 16777619u;
		}
		return h;
	}

	// Reset all volatile session state across PreLoadGame / LoadGame / NewGame (§6).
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

		s_poserCustomActive = false;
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
		result = 0;
		UInt32 unusedInt = 0;
		if (!ExtractArgsEx(kParams_Blockhead_RefreshAnimData, arg1, opcodeOffset, scriptObj, eventList, &unusedInt))
			return true;

		if (thisObj)
		{
			TESNPC* npc = OBLIVION_CAST(thisObj->GetObjectReference(), TESForm, TESNPC);
			if (npc)
				OBSEHooks::BlockheadRefreshSpecialAnims(thisObj, npc);
			if (thisObj->Get3D())
				thisObj->InitAnimation();
		}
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

		std::string prefix = NormalizeRelPath(fmtBuf);
		AcquireSRWLockExclusive(&s_overrideLock);
		if (prefix.empty())
			s_scriptAgePrefixes.erase(npc->GetFormID());
		else
			s_scriptAgePrefixes[npc->GetFormID()] = std::move(prefix);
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
			// Blockhead writes zero co-save records; clear volatile overrides on game transitions (§6).
			serIntfc->SetPreloadCallback(s_pluginHandle, ResetSessionOverrides);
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

		std::vector<std::string> matches;
		do
		{
			if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
				continue;
			size_t fnLen = strlen(fd.cFileName);
			if (fnLen <= requiredSuffixWithExt.size()) // must have a non-empty <AnimStem> before _BLKD_
				continue;
			if (_stricmp(fd.cFileName + fnLen - requiredSuffixWithExt.size(), requiredSuffixWithExt.c_str()) == 0)
				matches.emplace_back(fd.cFileName);
		} while (FindNextFileA(hFind, &fd));
		FindClose(hFind);

		std::sort(matches.begin(), matches.end());
		for (const std::string& fn : matches)
			anim->AddKFFile(fn.c_str());
	}

	static void ApplyPoserCameraToWorld(const NiPoint3& camPos, float yaw, float pitch)
	{
		SceneGraph* pWorldRoot = OBSEAccess::Main_spWorldRoot<Main>();
		if (!pWorldRoot || !pWorldRoot->GetAt(0))
			return;

		float cosPitch = cosf(pitch);
		NiPoint3 forward(cosPitch * cosf(yaw), cosPitch * sinf(yaw), sinf(pitch));
		NiPoint3 targetPos = camPos + forward * 10.0f;

		static NiCamera poserCamera;
		poserCamera.SetTranslate(camPos);
		poserCamera.Update(0.0f, true);
		poserCamera.LookAtWorldPoint(targetPos, NiPoint3::UNIT_Z);
		NiMatrix3 kCamRot = poserCamera.GetRotate();
		NiMatrix3 adjustRot;
		adjustRot.SetEntry(0, 0, kCamRot.GetEntry(0, 2));
		adjustRot.SetEntry(0, 1, kCamRot.GetEntry(0, 0));
		adjustRot.SetEntry(0, 2, kCamRot.GetEntry(0, 1));
		adjustRot.SetEntry(1, 0, kCamRot.GetEntry(1, 2));
		adjustRot.SetEntry(1, 1, kCamRot.GetEntry(1, 0));
		adjustRot.SetEntry(1, 2, kCamRot.GetEntry(1, 1));
		adjustRot.SetEntry(2, 0, kCamRot.GetEntry(2, 2));
		adjustRot.SetEntry(2, 1, kCamRot.GetEntry(2, 0));
		adjustRot.SetEntry(2, 2, kCamRot.GetEntry(2, 1));
		pWorldRoot->GetAt(0)->SetTranslate(camPos);
		pWorldRoot->GetAt(0)->SetRotate(adjustRot);
		pWorldRoot->GetAt(0)->Update(0.0f, false);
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

bool OBSEHooks::BlockheadGetAgeDetailTexture(TESNPC* apNPC, SInt32 aeSex, SInt8 acAge, const char* apFallbackHeadTex,
	char* apOutPath, UInt32 auiOutSize)
{
	if (!apOutPath || !auiOutSize)
		return false;
	apOutPath[0] = '\0';

	if (!s_blockheadActive)
	{
		BSStringT<char> vanillaDetail;
		if (acAge >= 0 && BSFaceGenManager::GetAsNearestDetailDDSFile(vanillaDetail, (SEX)aeSex, (UInt8)acAge, apFallbackHeadTex ? apFallbackHeadTex : ""))
		{
			snprintf(apOutPath, auiOutSize, "%s", vanillaDetail.m_data);
			return apOutPath[0] != '\0';
		}
		return false;
	}

	if (acAge < 0 || acAge > 100 || aeSex < 0 || aeSex >= SEX_COUNT)
		return false;

	BSStringT<char> resolved;

	// Priority 1: Scripted prefix (SetAgeTextureOverride)
	if (apNPC)
	{
		std::string scriptPrefix;
		AcquireSRWLockShared(&s_overrideLock);
		auto it = s_scriptAgePrefixes.find(apNPC->GetFormID());
		if (it != s_scriptAgePrefixes.end())
			scriptPrefix = it->second;
		ReleaseSRWLockShared(&s_overrideLock);

		if (!scriptPrefix.empty() && TryAgeTextureSequence(scriptPrefix, acAge, resolved))
		{
			snprintf(apOutPath, auiOutSize, "%s", resolved.m_data);
			return true;
		}

		// Priority 2: PerNPC directory (Characters\AgeTextureOverrides\<Plugin>\<ID8>_<Age>.dds)
		const char* plugin = GetOriginatingPlugin(apNPC);
		if (plugin)
		{
			char id8[16];
			FormatID8(apNPC->GetFormID(), id8);
			char perNpcPrefix[MAX_PATH * 2];
			int n = snprintf(perNpcPrefix, sizeof(perNpcPrefix), "Characters\\AgeTextureOverrides\\%s\\%s_", plugin, id8);
			if (n > 0 && (size_t)n < sizeof(perNpcPrefix) && TryAgeTextureSequence(std::string(perNpcPrefix, (size_t)n), acAge, resolved))
			{
				snprintf(apOutPath, auiOutSize, "%s", resolved.m_data);
				return true;
			}
		}
	}

	// Priority 3: Original un-overridden FaceGen head texture stem + <Sex><Age>.dds (§3.4)
	const char* origHeadTex = nullptr;
	if (apNPC && apNPC->GetRace())
	{
		TESTexture* raceHeadTex = apNPC->GetRace()->GetHeadPartTexture((RACE_HEAD_PART)0);
		if (raceHeadTex)
			origHeadTex = raceHeadTex->GetTextureName();
	}
	if (!origHeadTex || !origHeadTex[0])
		origHeadTex = apFallbackHeadTex;

	if (origHeadTex && origHeadTex[0])
	{
		std::string norm = NormalizeRelPath(origHeadTex);
		size_t slash = norm.find_last_of('\\');
		size_t dot = norm.find_last_of('.');
		if (dot != std::string::npos && (slash == std::string::npos || dot > slash))
		{
			std::string stem = norm.substr(0, dot);
			stem.push_back((aeSex == SEX_FEMALE) ? 'F' : 'M');
			if (TryAgeTextureSequence(stem, acAge, resolved))
			{
				snprintf(apOutPath, auiOutSize, "%s", resolved.m_data);
				return true;
			}
		}
	}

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

const char* OBSEHooks::BlockheadGetBodyEGTPath(TESRace* apRace, TESNPC* apNPC, SInt32 aeSex, UInt32 auiBipedSlot,
	char* apPaletteNameInOut, UInt32 auiPaletteNameSize)
{
	if (!s_blockheadActive)
		return nullptr;
	std::string over;
	if (!ResolveBodyOverridePath(apRace, apNPC, (SEX)aeSex, auiBipedSlot, 3, over))
		return nullptr;

	if (apNPC && apPaletteNameInOut && auiPaletteNameSize > 0)
	{
		UInt32 h = HashStringFNV1a(over);
		snprintf(apPaletteNameInOut, auiPaletteNameSize, "%08XModBlk_%u_%08X",
			(unsigned int)apNPC->GetFormID(), (unsigned int)auiBipedSlot, (unsigned int)h);
		AcquireSRWLockExclusive(&s_paletteLock);
		auto& vec = s_customBodyPaletteKeys[apNPC->GetFormID()];
		std::string keyStr(apPaletteNameInOut);
		if (std::find(vec.begin(), vec.end(), keyStr) == vec.end())
			vec.push_back(std::move(keyStr));
		ReleaseSRWLockExclusive(&s_paletteLock);
	}
	return InternCString(over);
}

void OBSEHooks::BlockheadCollectBodyPaletteKeys(UInt32 auiNPCFormID, void (*apRemoveFn)(const char*))
{
	if (!s_blockheadActive || !apRemoveFn)
		return;
	std::vector<std::string> keys;
	AcquireSRWLockExclusive(&s_paletteLock);
	auto it = s_customBodyPaletteKeys.find(auiNPCFormID);
	if (it != s_customBodyPaletteKeys.end())
	{
		keys = std::move(it->second);
		s_customBodyPaletteKeys.erase(it);
	}
	ReleaseSRWLockExclusive(&s_paletteLock);

	for (const std::string& k : keys)
		apRemoveFn(k.c_str());
}

bool OBSEHooks::BlockheadGetBodyNormalFilename(char* apOut, UInt32 auiOutSize, const char* apDiffusePath)
{
	if (!s_blockheadActive || !apOut || !auiOutSize || !apDiffusePath || !apDiffusePath[0])
		return false;

	// Blockhead 11.1 fix (§3.3): retain the full stem including _UpperBody/_LowerBody/_Hand/_Foot/_Tail
	// before _n.dds when the diffuse path sits in the conventional BodyAssetOverrides directory.
	if (!ContainsCaseInsensitive(apDiffusePath, "BodyAssetOverrides\\") &&
		!ContainsCaseInsensitive(apDiffusePath, "BodyAssetOverrides/"))
		return false;

	const char* dot = strrchr(apDiffusePath, '.');
	if (!dot)
		return false;

	static const char* const kTokens[5] = { "_UpperBody", "_LowerBody", "_Hand", "_Foot", "_Tail" };
	bool matchedToken = false;
	size_t stemLen = (size_t)(dot - apDiffusePath);
	for (const char* tok : kTokens)
	{
		size_t tlen = strlen(tok);
		if (stemLen > tlen && _strnicmp(dot - tlen, tok, tlen) == 0)
		{
			matchedToken = true;
			break;
		}
	}
	if (!matchedToken)
		return false;

	std::string stem(apDiffusePath, stemLen);
	bool hasRoot = (apDiffusePath[0] == '\\' || apDiffusePath[1] == ':' || _strnicmp(apDiffusePath, "data", 4) == 0);
	if (hasRoot)
		snprintf(apOut, auiOutSize, "%s_n%s", stem.c_str(), dot);
	else
		snprintf(apOut, auiOutSize, "Data\\%s_n%s", stem.c_str(), dot);
	return true;
}

void OBSEHooks::BlockheadRefreshSpecialAnims(TESObjectREFR* /*apRef*/, TESNPC* apNPC)
{
	if (!s_blockheadActive || !apNPC)
		return;

	// 1. Scrub any previously tagged _BLKD_ entries from apNPC's special animation list (§3.5).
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

	// Determine actor's skeleton directory relative to Data\Meshes (default Characters\_Male).
	std::string skelRel = "Characters\\_Male";
	const char* skelModel = apNPC->GetModel();
	if (skelModel && skelModel[0])
	{
		std::string norm = NormalizeRelPath(skelModel);
		size_t slash = norm.find_last_of('\\');
		if (slash != std::string::npos && slash > 0)
			skelRel = norm.substr(0, slash);
	}

	std::string baseDir = GetOblivionDirectory();
	std::string specialDir = baseDir + "Data\\Meshes\\" + skelRel + "\\SpecialAnims";

	// 3. PerRace added before PerNPC (§3.5); requires race display name length > 2.
	if (s_cfg.animPerRace)
	{
		const char* raceName = race->GetFullName();
		if (raceName && strlen(raceName) > 2)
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

const char* OBSEHooks::BlockheadGetInventoryIdleFile(const char* apSkelDirRelToMeshes, SInt32 aiWeaponIndex, bool abTorch)
{
	if (!s_blockheadActive || !s_cfg.invIdleEnabled || !apSkelDirRelToMeshes || !apSkelDirRelToMeshes[0])
		return nullptr;

	// aiWeaponIndex matches animWeaponInfo[1..5]: 1=HandToHand, 2=OneHand, 3=TwoHand, 4=Staff, 5=Bow.
	// Only the 7 INI keys in §5 exist (TwoHandTorchIdle, StaffTorchIdle, BowTorchIdle have no key).
	const std::string* configured = nullptr;
	switch (aiWeaponIndex)
	{
	case 1: configured = abTorch ? &s_cfg.invHandToHandTorchIdle : &s_cfg.invHandToHandIdle; break;
	case 2: configured = abTorch ? &s_cfg.invOneHandTorchIdle : &s_cfg.invOneHandIdle; break;
	case 3: configured = abTorch ? nullptr : &s_cfg.invTwoHandIdle; break;
	case 4: configured = abTorch ? nullptr : &s_cfg.invStaffIdle; break;
	case 5: configured = abTorch ? nullptr : &s_cfg.invBowIdle; break;
	default: break;
	}

	if (!configured || configured->empty())
		return nullptr;

	std::string rel = std::string(apSkelDirRelToMeshes) + "\\" + NormalizeRelPath(configured->c_str());
	if (!AssetExists("Meshes", rel))
		return nullptr;

	return InternCString(NormalizeRelPath(configured->c_str()));
}

TESModel* OBSEHooks::BlockheadEvalEquipmentOverride(TESObjectREFR* apWearer, TESForm* apItem, SInt32 aeSex)
{
	if (!s_blockheadActive || !s_cfg.equipEnabled || s_evaluatingEquipment || s_equipmentHandlers.empty())
		return nullptr;
	if (!apWearer || !apItem || !s_scriptIntfc || !s_arrayIntfc || aeSex < 0 || aeSex >= SEX_COUNT)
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

		// Highest priority wins; ties go to the most recently registered handler (§3.6).
		if (!hasWinner || prio >= bestPriority)
		{
			hasWinner = true;
			bestPriority = prio;
			bestModel = &sexBipedModel;
		}
	}

	return hasWinner ? bestModel : nullptr;
}

bool OBSEHooks::BlockheadRaceMenuPoserEnabled()
{
	return s_blockheadActive && s_cfg.poserEnabled;
}

void OBSEHooks::BlockheadRaceMenuPoserReset()
{
	s_poserCustomActive = false;
}

bool OBSEHooks::BlockheadRaceMenuPoserTick(bool abEditingText, float afDeltaSeconds,
	const NiPoint3& arDefaultCamPos, const NiPoint3& arDefaultTargetPos)
{
	if (!s_blockheadActive || !s_cfg.poserEnabled)
		return false;

	bool canAcceptInput = Interface::IsTopMenuID(Interface::eRaceSexMenu) &&
		!IsConsoleOpen() && !abEditingText && g_inputGlobal != nullptr;

	float moveFB = 0.0f;
	float moveLR = 0.0f;
	float rotYawDelta = 0.0f;
	float rotPitchDelta = 0.0f;

	if (canAcceptInput && g_inputGlobal->CurrentKeyState)
	{
		const UInt8* keys = g_inputGlobal->CurrentKeyState;
		bool fwd = (keys[DIK_W] != 0) || (keys[DIK_UP] != 0);
		bool back = (keys[DIK_S] != 0) || (keys[DIK_DOWN] != 0);
		bool left = (keys[DIK_A] != 0) || (keys[DIK_LEFT] != 0);
		bool right = (keys[DIK_D] != 0) || (keys[DIK_RIGHT] != 0);

		// Simultaneous forward/backward selects backward; simultaneous left/right selects left (§4).
		if (back)
			moveFB = -1.0f;
		else if (fwd)
			moveFB = 1.0f;

		if (left)
			moveLR = -1.0f;
		else if (right)
			moveLR = 1.0f;

		bool shiftHeld = (keys[DIK_LSHIFT] != 0) || (keys[DIK_RSHIFT] != 0);
		if (shiftHeld && g_inputGlobal->CurrentMouseState)
		{
			LONG dx = g_inputGlobal->CurrentMouseState->lX;
			LONG dy = g_inputGlobal->CurrentMouseState->lY;
			if (dx != 0 || dy != 0)
			{
				rotYawDelta = -(float)dx * 0.0025f * s_cfg.poserRotationSpeed;
				rotPitchDelta = -(float)dy * 0.0025f * s_cfg.poserRotationSpeed;
			}
		}
	}

	bool hasInput = (moveFB != 0.0f || moveLR != 0.0f || rotYawDelta != 0.0f || rotPitchDelta != 0.0f);
	if (!s_poserCustomActive && !hasInput)
		return false;

	if (!s_poserCustomActive)
	{
		s_poserCamPos = arDefaultCamPos;
		NiPoint3 d = arDefaultTargetPos - arDefaultCamPos;
		float horiz = sqrtf(d.x * d.x + d.y * d.y);
		s_poserYaw = (horiz > 1e-5f || fabsf(d.z) > 1e-5f) ? atan2f(d.y, d.x) : 0.0f;
		s_poserPitch = (horiz > 1e-5f || fabsf(d.z) > 1e-5f) ? atan2f(d.z, horiz) : 0.0f;
		s_poserCustomActive = true;
	}

	if (hasInput)
	{
		s_poserYaw += rotYawDelta;
		s_poserPitch += rotPitchDelta;
		const float kMaxPitch = 1.5358897f; // ~88 degrees
		if (s_poserPitch > kMaxPitch) s_poserPitch = kMaxPitch;
		if (s_poserPitch < -kMaxPitch) s_poserPitch = -kMaxPitch;

		float dt = (afDeltaSeconds > 0.0f && afDeltaSeconds < 0.25f) ? afDeltaSeconds : (1.0f / 60.0f);
		float step = s_cfg.poserMovementSpeed * 60.0f * dt;

		float cosPitch = cosf(s_poserPitch);
		NiPoint3 forward(cosPitch * cosf(s_poserYaw), cosPitch * sinf(s_poserYaw), sinf(s_poserPitch));
		NiPoint3 rightDir(sinf(s_poserYaw), -cosf(s_poserYaw), 0.0f);
		s_poserCamPos = s_poserCamPos + forward * (moveFB * step) + rightDir * (moveLR * step);
	}

	ApplyPoserCameraToWorld(s_poserCamPos, s_poserYaw, s_poserPitch);
	return true;
}
