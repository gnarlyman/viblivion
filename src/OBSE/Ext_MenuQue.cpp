#include "OBSE/obse_prefix.h"
#include <cctype>
#include <cstring>
#include <deque>
#include <utility>
#include "OBSE/Ext_MenuQue.h"

#include "OBSE/ArrayVar.h"
#include "OBSE/CommandTable.h"
#include "OBSE/GameAPI.h"
#include "OBSE/GameForms.h"
#include "OBSE/GameMenus.h"
#include "OBSE/ParamInfos.h"
#include "OBSE/PluginAPI.h"
#include "OBSE/PluginManager.h"
#include "OBSE/GameObjects.h"
#include "OBSE/Commands_Player.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/Menus/GenericMenu.h"
#include "Oblivion/Interface/Menus/MagicPopupMenu.h"
#include "Oblivion/Interface/Menus/LevelUpMenu.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/TextEditMenu.h"
#include "Oblivion/Pathfinding/PathLow.h"
#include "Oblivion/Pathfinding/AStarWorld.h"
#include "TESShared/TESSkill.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/GamePlayFormulas.h"
#include "OBSE/Hooks.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObjectBOOK.h"
#include "OBSE/GameActorValues.h"
#include "TESShared/TESWorldSpace.h"
#include "TESShared/TESObjectCELL.h"
#include "OBSE/GameData.h"
#include "OBSE/Access.h"
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESQuestStage.h"
#include "OBSE/StringVar.h"
#include "OBSE/Utilities.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/FileIO/FileFinder.h"
#include "TESShared/TeleportData.h"
#include "TESShared/TESObjectREFR.h"

namespace
{
static_assert(SIZEOF_FMT_STRING_PARAMS == 21);
ParamInfo* noParams = nullptr;
ParamInfo params25D0[] = { {"quest", kParamType_Quest, 1} };
ParamInfo params25D3[] = { {"arg1", kParamType_Integer, 1}, {"arg2", kParamType_Float, 1}, {"arg3", kParamType_Float, 1}, {"arg4", kParamType_Float, 1}, {"arg5", kParamType_Float, 1}, {"arg6", kParamType_Float, 1}, {"arg7", kParamType_Float, 1} };
ParamInfo params25D5[] = { {"int", kParamType_Integer, 1}, {"int", kParamType_Integer, 1} };
ParamInfo params25D6[] = { FORMAT_STRING_PARAMS, {"int", kParamType_Integer, 0}, {"int", kParamType_Integer, 0}, {"int", kParamType_Integer, 1} };
ParamInfo params25D8[] = { FORMAT_STRING_PARAMS, {"int", kParamType_Integer, 0}, {"int", kParamType_Integer, 0}, {"float", kParamType_Float, 0}, {"int", kParamType_Integer, 1} };
ParamInfo params25DC[] = { FORMAT_STRING_PARAMS, {"int", kParamType_Integer, 0} };
ParamInfo params25DD[] = { FORMAT_STRING_PARAMS, {"int", kParamType_Integer, 0}, {"float", kParamType_Float, 1} };
ParamInfo params25E1[] = { FORMAT_STRING_PARAMS, {"int", kParamType_Integer, 0}, {"float", kParamType_Float, 0} };
ParamInfo params25E4[] = { FORMAT_STRING_PARAMS, {"int", kParamType_Integer, 0}, {"int", kParamType_Integer, 1}, {"int", kParamType_Integer, 1} };
ParamInfo params25E5[] = { {"int", kParamType_Integer, 1} };
ParamInfo params25E8[] = { {"quest", kParamType_Quest, 0} };
ParamInfo params25ED[] = { FORMAT_STRING_PARAMS, {"int", kParamType_Integer, 1} };
ParamInfo params26B0[] = { FORMAT_STRING_PARAMS, {"int", kParamType_Integer, 1}, {"float", kParamType_Float, 1} };
ParamInfo params26B2[] = { {"filePath", kParamType_String, 0}, {"closingID", kParamType_Integer, 1} };
ParamInfo params26B3[] = { {"int", kParamType_Integer, 0} };
ParamInfo params26B4[] = { {"skill", kParamType_Integer, 1}, {"level", kParamType_Integer, 1}, {"cost", kParamType_Integer, 1} };
ParamInfo params26B6[] = { {"eventID", kParamType_String, 0}, {"script", kParamType_MagicItem, 0}, {"menuType", kParamType_Integer, 0}, {"param1", kParamType_Integer, 1}, {"param2", kParamType_Integer, 1} };
ParamInfo params26B9[] = { FORMAT_STRING_PARAMS };
ParamInfo params26BA[] = { FORMAT_STRING_PARAMS, {"int", kParamType_Integer, 0}, {"int", kParamType_Integer, 1} };
ParamInfo params26BB[] = { {"float", kParamType_Float, 1}, {"float", kParamType_Float, 1}, {"float", kParamType_Float, 1} };
ParamInfo params26BC[] = { {"worldspace", kParamType_WorldSpace, 1}, {"bMustRetnMap", kParamType_Integer, 1} };
ParamInfo params26BE[] = { {"axis", kParamType_Axis, 0}, {"int", kParamType_Integer, 1} };
ParamInfo params26BF[] = { {"arrayID", kParamType_Integer, 0}, {"worldspace", kParamType_WorldSpace, 1} };
ParamInfo params26C0[] = { {"bUseFinal", kParamType_Integer, 1}, {"worldspace", kParamType_WorldSpace, 1} };
ParamInfo params26C4[] = { FORMAT_STRING_PARAMS, {"menuType", kParamType_Integer, 0} };
ParamInfo params26C8[] = { FORMAT_STRING_PARAMS, {"menuType", kParamType_Integer, 0}, {"newFloat", kParamType_Float, 1}, {"canCreateNew", kParamType_Integer, 1} };
ParamInfo params26C9[] = { FORMAT_STRING_PARAMS, {"menuType", kParamType_Integer, 0}, {"canCreateNew", kParamType_Integer, 1} };
ParamInfo params26CA[] = { FORMAT_STRING_PARAMS, {"menuType", kParamType_Integer, 0}, {"startFloat", kParamType_Float, 0}, {"endFloat", kParamType_Float, 0}, {"speedFloat", kParamType_Float, 0}, {"fadeFlags", kParamType_Integer, 1} };
ParamInfo params26CB[] = { FORMAT_STRING_PARAMS, {"menuType", kParamType_Integer, 0}, {"whichInfo", kParamType_Integer, 1} };
ParamInfo params27B0[] = { {"avToken", kParamType_InventoryObject, 0} };
ParamInfo params27B1[] = { {"avToken", kParamType_InventoryObject, 0}, {"index", kParamType_Integer, 1}, {"howManyTimes", kParamType_Float, 1} };
ParamInfo params27B3[] = { {"avToken", kParamType_InventoryObject, 0}, {"amount", kParamType_Float, 0} };
ParamInfo params27B6[] = { {"avToken", kParamType_InventoryObject, 0}, {"advances", kParamType_Integer, 0} };
ParamInfo params27B8[] = { {"avToken", kParamType_InventoryObject, 0}, {"index", kParamType_Integer, 1} };
ParamInfo params27B9[] = { {"nuVal", kParamType_Float, 0}, {"avToken", kParamType_InventoryObject, 0}, {"index", kParamType_Integer, 1} };
ParamInfo params27BB[] = { {"avToken", kParamType_InventoryObject, 0}, {"attribute", kParamType_Integer, 0} };
ParamInfo params27BD[] = { {"avToken", kParamType_InventoryObject, 0}, {"specialization", kParamType_Integer, 0} };
ParamInfo params27C0[] = { {"skill", kParamType_Integer, 0}, {"npc", kParamType_NPC, 1} };
ParamInfo params27C3[] = { {"int", kParamType_Integer, 0}, {"int", kParamType_Integer, 0} };

bool Execute(UInt32 opcode, UInt16 count, COMMAND_ARGS);

template <UInt32 Opcode, typename Params>
void Register(const OBSEInterface* obse, const char* name, Params& params, CommandReturnType type,
              bool parent = false, const char* alias = "")
{
	constexpr UInt16 count = std::extent_v<Params>;
	CommandInfo cmd = {name, alias, 0, "", parent, count, params, [](COMMAND_ARGS) {
		return Execute(Opcode, count, PASS_COMMAND_ARGS);
	}, Cmd_Default_Parse};
	if (type == kRetnType_Default)
		obse->RegisterCommand(&cmd);
	else
		obse->RegisterTypedCommand(&cmd, type);
}

void RegisterCommands(const OBSEInterface* obse)
{

	obse->SetOpcodeBase(0x25D0);
	Register<0x25D0>(obse, "mqSetMessageBoxSource", params25D0, kRetnType_Default);
	Register<0x25D1>(obse, "mqGetSelectedClass", noParams, kRetnType_Form);
	Register<0x25D2>(obse, "mqGetHighlightedClass", noParams, kRetnType_Form);
	Register<0x25D3>(obse, "Kyoma_Test", params25D3, kRetnType_Default);
	Register<0x25D4>(obse, "mqGetEnchMenuBaseItem", noParams, kRetnType_Form);
	Register<0x25D5>(obse, "mqGetMapMarkers", params25D5, kRetnType_Array);
	Register<0x25D6>(obse, "mqGetMenuChildFloatValue", params25D6, kRetnType_Default);
	Register<0x25D7>(obse, "mqGetMenuChildStringValue", params25D6, kRetnType_String);
	Register<0x25D8>(obse, "mqSetMenuChildFloatValue", params25D8, kRetnType_Default);
	Register<0x25D9>(obse, "mqSetMenuChildStringValue", params25D6, kRetnType_Default);
	Register<0x25DA>(obse, "mqGetMenuChildHasTrait", params25D6, kRetnType_Default);
	Register<0x25DB>(obse, "mqGetMenuChildName", params25D6, kRetnType_String);
	Register<0x25DC>(obse, "mqGetMenuChildCount", params25DC, kRetnType_Default);
	Register<0x25DD>(obse, "mqCreateMenuFloatValue", params25DD, kRetnType_Default);
	Register<0x25DE>(obse, "mqCreateMenuStringValue", params25DC, kRetnType_Default);
	Register<0x25DF>(obse, "mqGetMenuActiveFloatValue", params25DC, kRetnType_Default);
	Register<0x25E0>(obse, "mqGetMenuActiveStringValue", params25DC, kRetnType_String);
	Register<0x25E1>(obse, "mqSetMenuActiveFloatValue", params25E1, kRetnType_Default);
	Register<0x25E2>(obse, "mqSetMenuActiveStringValue", params25DC, kRetnType_Default);
	Register<0x25E3>(obse, "mqGetMenuActiveChildIndex", params25D5, kRetnType_Default);
	Register<0x25E4>(obse, "InsertXML", params25E4, kRetnType_Default, false, "mqInsertXML");
	Register<0x25E5>(obse, "mqGetCurrentQuests", params25E5, kRetnType_Array);
	Register<0x25E6>(obse, "mqGetCompletedQuests", noParams, kRetnType_Array);
	Register<0x25E7>(obse, "mqGetActiveQuest", noParams, kRetnType_Form);
	Register<0x25E8>(obse, "mqSetActiveQuest", params25E8, kRetnType_Default);
	Register<0x25E9>(obse, "mqGetQuestCompleted", params25E8, kRetnType_Default);
	Register<0x25EA>(obse, "mqUncompleteQuest", params25E8, kRetnType_Default);
	Register<0x25EB>(obse, "mqGetActiveQuestTargets", noParams, kRetnType_Array);
	Register<0x25EC>(obse, "InsertXMLTemplate", params25E4, kRetnType_Default);
	Register<0x25ED>(obse, "mqGetMenuGlobalStringValue", params25ED, kRetnType_String);
	Register<0x25EE>(obse, "mqSetMenuGlobalStringValue", params25ED, kRetnType_Default);

	obse->SetOpcodeBase(0x26B0);
	Register<0x26B0>(obse, "mqSetMenuGlobalFloatValue", params26B0, kRetnType_Default);
	Register<0x26B1>(obse, "mqGetMenuGlobalFloatValue", params25ED, kRetnType_Default);
	Register<0x26B2>(obse, "ShowGenericMenu", params26B2, kRetnType_Default);
	Register<0x26B3>(obse, "ShowMagicPopupMenu", params26B3, kRetnType_Default);
	Register<0x26B4>(obse, "ShowTrainingMenu", params26B4, kRetnType_Default);
	Register<0x26B5>(obse, "GetGenericButtonPressed", noParams, kRetnType_Default);
	Register<0x26B6>(obse, "SetMenuEventHandler", params26B6, kRetnType_Default);
	Register<0x26B7>(obse, "RemoveMenuEventHandler", params26B6, kRetnType_Default);
	Register<0x26B8>(obse, "GetMenuEventType", noParams, kRetnType_String);
	Register<0x26B9>(obse, "GetFontLoaded", params26B9, kRetnType_Default);
	Register<0x26BA>(obse, "UpdateLocalMap", params26BA, kRetnType_Default);
	Register<0x26BB>(obse, "GetLocalMapSeen", params26BB, kRetnType_Default);
	Register<0x26BC>(obse, "GetWorldMapData", params26BC, kRetnType_Array);
	Register<0x26BD>(obse, "IsTextEditInUse", params25E5, kRetnType_Default);
	Register<0x26BE>(obse, "GetMousePos", params26BE, kRetnType_Default);
	Register<0x26BF>(obse, "SetWorldMapData", params26BF, kRetnType_Default);
	Register<0x26C0>(obse, "GetWorldMapDoor", params26C0, kRetnType_Form);
	Register<0x26C1>(obse, "GetTextEditString", noParams, kRetnType_String);
	Register<0x26C2>(obse, "ShowTextEditMenu", params26B9, kRetnType_Default);
	Register<0x26C3>(obse, "SetTextEditString", params25ED, kRetnType_Default);
	Register<0x26C4>(obse, "tile_GetFloat", params26C4, kRetnType_Default);
	Register<0x26C5>(obse, "tile_GetString", params26C4, kRetnType_String);
	Register<0x26C6>(obse, "tile_HasTrait", params26C4, kRetnType_Default);
	Register<0x26C7>(obse, "GetLoadedFonts", params25E5, kRetnType_Array);
	Register<0x26C8>(obse, "tile_SetFloat", params26C8, kRetnType_Default);
	Register<0x26C9>(obse, "tile_SetString", params26C9, kRetnType_Default);
	Register<0x26CA>(obse, "tile_FadeFloat", params26CA, kRetnType_Default);
	Register<0x26CB>(obse, "tile_GetInfo", params26CB, kRetnType_Default);
	Register<0x26CC>(obse, "tile_GetName", params26CB, kRetnType_String);
	Register<0x26CD>(obse, "GetTextEditBox", noParams, kRetnType_String);
	Register<0x26CE>(obse, "GetMouseImage", noParams, kRetnType_String);
	Register<0x26CF>(obse, "SetMouseImage", params26B9, kRetnType_Default);

	obse->SetOpcodeBase(0x27B0);
	Register<0x27B0>(obse, "GetSkillCode", params27B0, kRetnType_Default);
	Register<0x27B1>(obse, "IncrementPlayerSkillUseF", params27B1, kRetnType_Default);
	Register<0x27B2>(obse, "TriggerPlayerSkillUseF", params27B1, kRetnType_Default);
	Register<0x27B3>(obse, "ModPlayerSkillExpF", params27B3, kRetnType_Default);
	Register<0x27B4>(obse, "GetPlayerSkillUseF", params27B0, kRetnType_Default);
	Register<0x27B5>(obse, "GetPlayerSkillAdvancesF", params27B0, kRetnType_Default);
	Register<0x27B6>(obse, "SetPlayerSkillAdvancesF", params27B6, kRetnType_Default);
	Register<0x27B7>(obse, "GetRequiredSkillExpF", params27B0, kRetnType_Default);
	Register<0x27B8>(obse, "GetSkillUseIncrementF", params27B8, kRetnType_Default);
	Register<0x27B9>(obse, "SetSkillUseIncrementF", params27B9, kRetnType_Default);
	Register<0x27BA>(obse, "GetSkillGoverningAttributeF", params27B0, kRetnType_Default);
	Register<0x27BB>(obse, "SetSkillGoverningAttributeF", params27BB, kRetnType_Default);
	Register<0x27BC>(obse, "GetSkillSpecializationF", params27B0, kRetnType_Default);
	Register<0x27BD>(obse, "SetSkillSpecializationF", params27BD, kRetnType_Default);
	Register<0x27BE>(obse, "GetAllSkills", noParams, kRetnType_Array);
	Register<0x27BF>(obse, "ShowLevelUpMenu", noParams, kRetnType_Default);
	Register<0x27C0>(obse, "SetTrainerSkillC", params27C0, kRetnType_Default);
	Register<0x27C1>(obse, "GetRequiredSkillExpC", params26B3, kRetnType_Default);
	Register<0x27C2>(obse, "GetSkillSpecializationC", params26B3, kRetnType_Default);
	Register<0x27C3>(obse, "SetSkillSpecializationC", params27C3, kRetnType_Default);
	Register<0x27C4>(obse, "GetTrainingMenuSkill", noParams, kRetnType_Default);
	Register<0x27C5>(obse, "GetTrainingMenuLevel", noParams, kRetnType_Default);
	Register<0x27C6>(obse, "GetTrainingMenuCost", noParams, kRetnType_Default);
	Register<0x27C7>(obse, "GetSkillForm", params26B3, kRetnType_Form);
	Register<0x27C8>(obse, "GetAVSkillMasteryLevelC", params26B3, kRetnType_Default, true);
	Register<0x27C9>(obse, "GetAVSkillMasteryLevelF", params27B0, kRetnType_Default, true);
	Register<0x27CA>(obse, "tile_GetVar", params26C4, kRetnType_Default);
}

struct Config
{
	bool enabled = false;
	bool duration, texture, rank, keys, fonts, skills, serialize, patch, overrides, editorIDs;
	UInt32 defaultSeconds, maxSeconds;
	int effectLimit;
	std::string rankText, fontDirectory;

	void Load()
	{
		auto file = GetOblivionDirectory() + "Data\\OBSE\\Plugins\\MenuQue.ini";
		auto read = [&](const char* section, const char* key, const char* fallback) {
			char value[512];
			GetPrivateProfileStringA(section, key, fallback, value, sizeof(value), file.c_str());
			return std::string(value);
		};
		auto number = [&](const char* section, const char* key, const char* fallback = "1") {
			return atoi(read(section, key, fallback).c_str());
		};
		duration = number("UI:General", "bFixMessageDuration") != 0;
		defaultSeconds = number("UI:General", "iDefaultMessageDuration", "3");
		maxSeconds = number("UI:General", "iMaxMessageDuration", "10");
		effectLimit = number("UI:General", "iActiveEffectLimit", "8");
		texture = number("UI:General", "bFixTextureCaseSensitivity") != 0;
		rank = number("UI:Stats", "bFixFactionRankText") != 0;
		rankText = read("UI:Stats", "sFactionRankText", "None") + "\x7f";
		keys = number("UI:Controls", "bExtendKeyConfig") != 0;
		fonts = number("UI:Fonts", "bAllowExtraFonts") != 0;
		fontDirectory = read("UI:Fonts", "sExtraFontDirectory", "Data\\Fonts\\Extra");
		skills = number("XSkills", "bEnabled") != 0;
		serialize = number("XSkills", "bUseSerialization") != 0;
		patch = number("XSkills", "bTryPatchUI") != 0;
		overrides = number("XSkills", "bOverrideCommands") != 0;
		editorIDs = number("XSkills", "bUseEditorIDs", "0") != 0;
		enabled = true;
	}
} config;

OBSESerializationInterface* serialization;
OBSEScriptInterface* scripts;
PluginHandle s_pluginHandle;
std::unordered_map<Tile*, UInt32> handles;
std::unordered_map<UInt32, Tile*> tiles;
UInt32 nextHandle = 1100;
Menu* generic;
int closingID, lastClick = -1;
std::deque<int> pendingClosingIDs;
std::set<Script*> readers;
std::map<int, std::string> fontNames;

UInt32 Handle(Tile* tile)
{
	if (!tile)
		return 0;
	auto [it, added] = handles.try_emplace(tile, nextHandle);
	if (added)
		tiles[nextHandle++] = tile;
	return it->second;
}

InterfaceManager* UI() { return InterfaceManager::Instance(false, false); }

Tile* Root(UInt32 id)
{
	if (id == 1)
		return UI() ? UI()->GetStringRoot() : nullptr;
	if (id == 2)
		return GetActiveTile();
	if (id >= 1100)
	{
		auto it = tiles.find(id);
		return it == tiles.end() ? nullptr : it->second;
	}
	auto root = Tile::GetMenuByClass(id);
	return !root && id == 1006 && UI() ? OBSEAccess::Reticle(UI()) : root;
}

const char* Name(Tile* tile) { return tile && tile->GetName() ? tile->GetName() : ""; }

std::string Path(Tile* tile)
{
	std::string path = Name(tile);
	while (tile && (tile = tile->GetParent()) && tile->GetType() != Tile::eMenu)
		path = Name(tile) + ("\\" + path);
	return path;
}

template<class F>
int Children(Tile* tile, bool reverse, const char* filter, F visit)
{
	int index = 0;
	if (tile)
	{
		auto& list = tile->xChildren;
		auto pos = reverse ? list.GetHeadPos() : list.GetTailPos();
		while (pos)
		{
			auto child = reverse ? list.GetNext(pos) : list.GetPrev(pos);
			if (child && (!filter || !_stricmp(Name(child), filter)))
			{
				if (visit(child, index))
					break;
				++index;
			}
		}
	}
	return index;
}

Tile* Child(Tile* parent, const char* filter, int index, bool reverse)
{
	Tile* found = nullptr;
	Children(parent, reverse, filter, [&](Tile* child, int n) {
		if (n != index)
			return false;
		found = child;
		return true;
	});
	return found;
}

Tile* Walk(Tile* tile, const std::string& path, bool indexed = true)
{
	for (size_t begin = 0; tile && (begin = path.find_first_not_of("\\/", begin)) != std::string::npos;)
	{
		auto part = path.substr(begin, path.find_first_of("\\/", begin) - begin);
		begin += part.size();
		auto hash = part.find('#');
		if (indexed && hash != std::string::npos)
		{
			char* end;
			auto n = strtoll(part.c_str() + hash + 1, &end, 10);
			if (*end || n == 0 || n < -INT_MAX || n > INT_MAX)
				return nullptr;
			part.resize(hash);
			tile = Child(tile, hash ? part.c_str() : nullptr, (int)std::abs(n) - 1, n < 0);
		}
		else if (indexed && part.starts_with("..."))
			tile = tile->GetParent();
		else
			tile = Child(tile, part.c_str(), 0, true);
	}
	return tile;
}

struct Fields
{
	std::string values[3];
	int count = 0;
	Fields(const std::string& input, Script* script, int maxFields = 2)
	{
		if (input.empty())
			return;
		char sep = IsConsoleOpen() && (!script || !script->GetFormID() || script->GetTemporary()) ? '@' : '|';
		size_t p = 0;
		while (count + 1 < maxFields)
		{
			auto next = input.find(sep, p);
			if (next == std::string::npos)
				break;
			values[count++] = input.substr(p, next - p);
			p = next + 1;
		}
		values[count++] = input.substr(p);
	}
};

int Insert(const Fields& fields, int menuType, bool instantiate, bool direct)
{
	auto menu = GetMenuByType(menuType);
	if (!menu || !fields.count)
		return 0;
	auto dest = Walk(menu->GetMenuTile(), fields.values[instantiate ? 0 : 1]);
	if (!dest)
		return 0;
	if (instantiate)
	{
		if (fields.count < 2 || fields.values[1].empty() || !menu->FindTemplate(fields.values[1].c_str()))
			return 0;
		auto tile = menu->RenderTemplate(dest, fields.values[1].c_str(), nullptr);
		if (!tile)
			return 0;
		if (fields.count == 3 && !fields.values[2].empty())
			tile->SetName(fields.values[2].c_str());
		return Handle(tile);
	}

	std::string xml = fields.values[0];
	if (xml.empty())
		return 0;
	if (std::tolower(static_cast<unsigned char>(xml.back())) == 'l')
	{
		auto path = "Data\\Menus\\prefabs\\" + xml;
		for (char& c : path)
			if (c == '/')
				c = '\\';
		if (path.size() >= MAX_PATH)
			return 0;
		std::unique_ptr<BSFile> file(FileFinder::GetBSFile(path.c_str(), NiFile::READ_ONLY, 0x2800, 4));
		if (!file || !static_cast<bool>(*file))
			return 0;
		xml.resize((std::min<UInt32>)(file->GetSize(), 1u << 20));
		xml.resize(file->NiBinaryStream::Read(xml.data(), (UInt32)xml.size()));
	}
	if (!direct)
		xml.insert(0, "<rect name=\"__mq_dummy\"></rect>");
	Tile* first = dest->ReadXMLText("MenuQue", xml.c_str());
	if (!first)
		return 0;
	if (!direct)
	{
		first->Release();
		delete first;
	}
	return 1;
}

const char* Text(Tile::Value* v)
{
	return v && !v->IsFloat() && !v->emptyString && v->xString.String() ? v->xString.String() : "";
}

bool TileCommand(UInt32 op, UInt16 count, COMMAND_ARGS)
{
	int root = 0, index = 0, option = 0, unused = 0;
	float number = 0, end = 0, speed = 0;
	char buffer[kMaxMessageLength] = {};
	auto extract = [&](auto... args) {
		return ExtractFormatStringArgs(0, buffer, paramInfo, arg1, opcodeOffset, scriptObj, eventList, count, &root, args...);
	};
	bool ok;
	switch (op)
	{
	case 0x25D8: ok = extract(&index, &number, &option); break;
	case 0x25D6: case 0x25D7: case 0x25D9: case 0x25DA: case 0x25DB: ok = extract(&index, &option); break;
	case 0x25DD: case 0x25E1: case 0x26B0: ok = extract(&number); break;
	case 0x25E4: case 0x25EC: ok = extract(&option, &unused); break;
	case 0x26C8: ok = extract(&number, &option); break;
	case 0x26C9: case 0x26CB: case 0x26CC: ok = extract(&option); break;
	case 0x26CA: ok = extract(&number, &end, &speed, &option); break;
	default: ok = extract(); break;
	}

	result = 0;
	std::string output;
	auto run = [&]() {
		if (!ok)
			return;
		Fields fields(buffer, scriptObj, op == 0x25EC ? 3 : 2);
		auto path = fields.values[0];
		if (op == 0x25E4 || op == 0x25EC)
		{
			result = Insert(fields, root, op == 0x25EC, option != 0);
			return;
		}
		if (op == 0x27CA)
		{
			result = Handle(Walk(Root(root), buffer));
			return;
		}
		bool modern = op >= 0x26C4;
		Tile* tile = Root(root);
		if (op >= 0x25D6 && op <= 0x25DC)
		{
			auto hash = path.find('#');
			if (hash == std::string::npos)
				return;
			tile = Walk(tile, path.substr(0, hash), false);
			auto slash = path.find_first_of("\\/", hash + 1);
			auto filter = path.substr(hash + 1, slash - hash - 1);
			const char* name = filter.starts_with('#') ? nullptr : filter.c_str();
			if (op == 0x25DC)
			{
				result = Children(tile, false, name, [](Tile*, int) { return false; });
				return;
			}
			tile = Child(tile, name, index, option != 0);
			if (op == 0x25DB)
			{
				output = Name(tile);
				return;
			}
			if (slash == std::string::npos)
				return;
			path.erase(0, slash + 1);
		}
		else if (op == 0x25DD || op == 0x25DE)
		{
			auto hash = path.find('#');
			if (hash == std::string::npos || (op == 0x25DE && fields.count < 2))
				return;
			tile = Walk(tile, path.substr(0, hash), false);
			path.erase(0, hash + 1);
		}
		else if (op >= 0x25DF && op <= 0x25E2)
			tile = GetActiveTile();
		else if (!modern)
			tile = Root(root == 1006 ? 1006 : 1);

		if (op == 0x26CB || op == 0x26CC)
		{
			tile = Walk(tile, path);
			if (op == 0x26CC)
				output = option ? Path(tile) : Name(tile);
			else if (tile)
			{
				const char* filter = fields.count > 1 ? fields.values[1].c_str() : nullptr;
				if (option)
				{
					tile = tile->GetParent();
					filter = option == 1 || option == -1 ? Name(tile) : nullptr;
				}
				result = Children(tile, option < 0, filter, [](Tile*, int) { return false; });
			}
			return;
		}
		auto slash = path.find_last_of("\\/");
		if (slash != std::string::npos)
		{
			tile = Walk(tile, path.substr(0, slash), modern);
			path.erase(0, slash + 1);
		}
		if (!tile || path.empty())
			return;
		int id = Tile::TextToTrait(path.c_str());
		bool create = option && (op == 0x26C8 || op == 0x26C9);
		if (!id && create && path.front() == '_')
			id = Tile::AddNewTrait(path.c_str(), -1);
		if ((id < 4001 || id > 4110) && id < 10000)
			return;
		auto v = tile->GetValue(id);
		if (op == 0x25DD || op == 0x25DE)
		{
			result = !v && tile->GetOrCreateValue(id);
			return;
		}
		if (!v && !create)
			return;
		switch (op)
		{
		case 0x25D6: case 0x25DF: case 0x26B1: case 0x26C4:
			if (v->IsFloat())
				result = v->fValue;
			break;
		case 0x25D7: case 0x25E0: case 0x25ED: case 0x26C5:
			output = Text(v);
			break;
		case 0x25DA: case 0x26C6: result = 1; break;
		case 0x25D8: case 0x25E1: case 0x26B0: case 0x26C8:
			tile->Set(id, number);
			result = modern;
			break;
		case 0x25D9: case 0x25E2: case 0x25EE: case 0x26C9:
			if (fields.count > 1 || modern)
			{
				tile->Set(id, fields.values[1].c_str());
				result = modern;
			}
			break;
		case 0x26CA: result = tile->MenuQueFade(id, number, end, speed, (UInt8)option); break;
		}
	};
	run();
	if (op == 0x25D7 || op == 0x25DB || op == 0x25E0 || op == 0x25ED || op == 0x26C5 || op == 0x26CC)
		AssignToStringVar(PASS_COMMAND_ARGS, output.c_str());
	return true;
}

void ReturnForm(double& result, TESForm* form)
{
	UInt32 id = form ? form->GetFormID() : 0;
	result = 0;
	memcpy(&result, &id, sizeof(id));
}

bool QuestMatches(TESQuest* quest, int filter)
{
	if (filter == 5 || filter == 4)
		return filter == 5 || quest->GetCompleted();
	if (!(quest->GetData()->ucFlags & 1))
		return false;
	if (!filter)
		return true;
	for (auto stage = quest->GetStageList(); stage && stage->m_item; stage = stage->m_pkNext)
	{
		if (filter == 2 && !stage->m_item->GetDone())
			continue;
		for (auto item = stage->m_item->GetStageItemList(); item && item->m_item; item = item->m_pkNext)
			if (item->m_item->HasLogEntry())
				return filter == 1 || filter == 2;
	}
	return filter == 3;
}

ArrayID QuestArray(UInt8 mod, int filter, bool targets)
{
	auto array = g_ArrayMap.Create(kDataType_Numeric, true, mod);
	double i = 0;
	if (targets)
	{
		for (auto p = pPlayer ? pPlayer->GetCurrentTargetList() : nullptr; p && p->m_item; p = p->m_pkNext)
		{
			auto target = p->m_item->GetReference(false);
			if (!target)
				break;
			auto row = g_ArrayMap.Create(kDataType_String, false, mod);
			g_ArrayMap.SetElementFormID(row, "Target", target->GetFormID());
			if (auto door = p->m_item->GetClosestLoadDoor())
				g_ArrayMap.SetElementFormID(row, "Door", door->GetFormID());
			g_ArrayMap.SetElementArray(array, i++, row);
		}
	}
	else if (pDataHandler)
	{
		for (auto p = pDataHandler->GetQuestList(); p && p->m_item; p = p->m_pkNext)
			if (QuestMatches(p->m_item, filter))
				g_ArrayMap.SetElementFormID(array, i++, p->m_item->GetFormID());
	}
	return array;
}

TESWorldSpace* ResolveFallbackWorld(MapMenu* map)
{
	auto usable = [](TESWorldSpace* w) -> TESWorldSpace* {
		std::set<TESWorldSpace*> seen;
		while (w && w->GetParentWorld() && seen.insert(w).second)
			w = w->GetParentWorld();
		return w && *w->GetTextureName() ? w : nullptr;
	};
	if (map)
	{
		if (auto w = usable(map->DisplayedWorld()))
			return w;
	}
	if (pPlayer && pPlayer->GetParentCell() && pDataHandler)
	{
		NiPoint3 pos = NiPoint3::ZERO;
		if (auto w = usable(pDataHandler->FindEntryPoint(pPlayer->GetParentCell(), pos, 0)))
			return w;
	}
	if (auto w = usable(dynamic_cast<TESWorldSpace*>(TESForm::GetFormByNumericID(0x3C))))
		return w;
	if (pDataHandler && pDataHandler->GetWorldSpaceList())
	{
		if (auto w = usable(pDataHandler->GetWorldSpaceList()->m_item))
			return w;
		return pDataHandler->GetWorldSpaceList()->m_item;
	}
	return nullptr;
}

template <typename T>
static inline T ReadUnaligned(const void* p)
{
	T v;
	memcpy(&v, p, sizeof(T));
	return v;
}

bool ExtractMapIntArg(const UInt8*& p, Script* scriptObj, ScriptEventList* eventList, int& out)
{
	ScriptEventList* ev = eventList;
	if (*p == 'r')
	{
		UInt16 idx = ReadUnaligned<UInt16>(p + 1);
		p += 3;
		Script::RefVariable* rv = scriptObj ? scriptObj->GetReferencedObject(idx, ev) : nullptr;
		if (!rv || !rv->pForm)
			return false;
		if (rv->pForm->GetFormType() == QUST_ID)
			ev = static_cast<TESQuest*>(rv->pForm)->GetScriptLocals();
		else if (auto ref = dynamic_cast<TESObjectREFR*>(rv->pForm))
			ev = ref->GetExtra()->GetScriptLocals();
		else
			ev = nullptr;
		if (!ev)
			return false;
	}
	switch (*p)
	{
	case 'n':
		out = (int)ReadUnaligned<UInt32>(p + 1);
		p += 5;
		return true;
	case 'z':
	{
		double d = 0;
		memcpy(&d, p + 1, sizeof(double));
		p += 9;
		out = (int)d;
		return true;
	}
	case 's':
	case 'f':
	{
		UInt16 idx = ReadUnaligned<UInt16>(p + 1);
		p += 3;
		SCRIPT_LOCAL* lv = ev ? ev->GetVariable(idx) : nullptr;
		if (!lv)
			return false;
		out = (int)lv->fValue;
		return true;
	}
	case 'G':
	{
		UInt16 idx = ReadUnaligned<UInt16>(p + 1);
		p += 3;
		Script::RefVariable* gv = scriptObj ? scriptObj->GetVariable(idx) : nullptr;
		TESGlobal* global = gv ? OBLIVION_CAST(gv->pForm, TESForm, TESGlobal) : nullptr;
		if (!global)
			return false;
		out = (int)global->GetValue();
		return true;
	}
	default:
		return false;
	}
}

bool ExtractNullableWorldArg(const UInt8*& p, Script* scriptObj, ScriptEventList* eventList, TESWorldSpace*& out)
{
	TESForm* form = nullptr;
	if (*p == 'r')
	{
		UInt16 idx = ReadUnaligned<UInt16>(p + 1);
		p += 3;
		Script::RefVariable* rv = scriptObj ? scriptObj->GetReferencedObject(idx, eventList) : nullptr;
		if (!rv)
			return false;
		form = rv->pForm;
	}
	else if (*p == 'f')
	{
		UInt16 idx = ReadUnaligned<UInt16>(p + 1);
		p += 3;
		SCRIPT_LOCAL* lv = eventList ? eventList->GetVariable(idx) : nullptr;
		if (!lv)
			return false;
		UInt32 fid = 0;
		Script::GetNumericIDFromDouble(fid, lv->fValue);
		form = fid ? TESForm::GetFormByNumericID(fid) : nullptr;
	}
	else
		return false;
	if (form)
	{
		if (form->GetFormType() != WRLD_ID)
			return false;
		out = static_cast<TESWorldSpace*>(form);
	}
	else
		out = nullptr;
	return true;
}

bool ExtractMapWorldAndInt(bool worldFirst, COMMAND_ARGS, TESWorldSpace*& world, int& value)
{
	const UInt8* base = (const UInt8*)arg1 + opcodeOffset;
	SInt16 numArgs = ReadUnaligned<SInt16>(base);
	if (numArgs < 0)
	{
		TESForm* form = nullptr;
		bool ok = worldFirst
			? ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &form, &value)
			: ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &value, &form);
		if (!ok)
			return false;
		if (form)
		{
			if (form->GetFormType() != WRLD_ID)
				return false;
			world = static_cast<TESWorldSpace*>(form);
		}
		else
			world = nullptr;
		return true;
	}
	const UInt8* p = base + 2;
	if (worldFirst)
	{
		if (numArgs >= 1 && !ExtractNullableWorldArg(p, scriptObj, eventList, world))
			return false;
		if (numArgs >= 2 && !ExtractMapIntArg(p, scriptObj, eventList, value))
			return false;
	}
	else
	{
		if (numArgs >= 1 && !ExtractMapIntArg(p, scriptObj, eventList, value))
			return false;
		if (numArgs >= 2 && !ExtractNullableWorldArg(p, scriptObj, eventList, world))
			return false;
	}
	return true;
}

TESObjectREFR* WorldDoor(MapMenu* map, TESWorldSpace* world, TESObjectREFR* ref, int flags)
{
	if (!world)
		world = ResolveFallbackWorld(map);
	if (!world || !pPlayer || !pPlayer->GetParentCell())
		return nullptr;
	auto cell = pPlayer->GetParentCell();
	auto current = pPlayer->GetWorldSpace();
	if (!ref && !(current && current->GetParentWorld()) && !cell->GetFakeExterior() &&
		(!cell->GetInterior() || (flags & 1)))
		return nullptr;

	bool locks = AStarWorld::GetIgnoringLocks(), disabled = AStarWorld::GetAllowDisabledDoors();
	bool minimal = AStarWorld::GetIgnoreMinimalUse();
	AStarWorld::SetIgnoringLocks((flags & 2) != 0);
	AStarWorld::SetAllowDisabledDoors((flags & 4) != 0);
	AStarWorld::SetIgnoreMinimalUse((flags & 8) != 0);
	PathLow path;
	TESObjectREFR* door = nullptr;
	if (ref)
	{
		path.BuildLowPathForActor(pPlayer, ref->GetLocationOnReference(), ref->GetParentCell(), ref->GetWorldSpace());
		door = path.FindWorldSpaceDoor(world, true);
	}
	if (!door)
	{
		path.BuildLowPathForActor(pPlayer, NiPoint3(FLT_MAX, FLT_MAX, FLT_MAX), nullptr, world);
		door = path.FindWorldSpaceDoor(world, (flags & 1) != 0);
	}
	AStarWorld::SetIgnoringLocks(locks);
	AStarWorld::SetAllowDisabledDoors(disabled);
	AStarWorld::SetIgnoreMinimalUse(minimal);
	if (!ref && door && door->GetTeleport())
	{
		if (TESObjectREFR* linked = door->GetTeleport()->GetLinkedDoor())
		{
			auto spaceWorld = [](TESObjectREFR* r) -> TESWorldSpace* {
				TESForm* sp = r ? r->GetSpace() : nullptr;
				if (auto w = dynamic_cast<TESWorldSpace*>(sp))
					return w;
				if (auto sub = dynamic_cast<TESObjectREFR*>(sp))
					return sub->GetWorldSpace();
				return nullptr;
			};
			auto inTarget = [world](TESWorldSpace* w) {
				return w && (w == world || w->GetParent() == world);
			};
			if (inTarget(spaceWorld(door)) && !inTarget(spaceWorld(linked)))
				door = linked;
		}
	}
	return door;
}

bool MapCommand(UInt32 op, UInt16 count, COMMAND_ARGS)
{
	result = 0;
	auto map = static_cast<MapMenu*>(GetMenuByType(Tile::eMapMenu));
	TESWorldSpace* world = nullptr;
	int flags = 0;
	ArrayID array = 0;
	if (op == 0x26BA)
	{
		char path[kMaxMessageLength] = {};
		int menu = 0, fog = -1;
		if (ExtractFormatStringArgs(0, path, paramInfo, arg1, opcodeOffset, scriptObj, eventList, count, &menu, &fog) &&
			map && GetMenuByType(menu))
			result = map->RenderLocalMap(Walk(Root(menu), path), fog);
		return true;
	}
	if (op == 0x26BB)
	{
		NiPoint3 pos(0, 0, 0);
		if (ExtractArgs(PASS_EXTRACT_ARGS, &pos.x, &pos.y, &pos.z))
		{
			if (thisObj && thisObj->GetParentCell())
			{
				auto location = thisObj->GetLocationOnReference();
				thisObj->GetParentCell()->AdjustCoordForNorthRotation(location, pos, true);
			}
			result = TESObjectCELL::GetSeenValue(pos);
		}
		return true;
	}
	if (op == 0x26C0)
	{
		if (ExtractMapWorldAndInt(false, PASS_COMMAND_ARGS, world, flags))
			ReturnForm(result, WorldDoor(map, world, thisObj, flags));
		return true;
	}
	bool write = op == 0x26BF;
	if (!write)
		result = array = g_ArrayMap.Create(kDataType_String, false, scriptObj->GetModIndex());
	int intArg = 0;
	if (!ExtractMapWorldAndInt(!write, PASS_COMMAND_ARGS, world, intArg))
		return true;
	if (write)
		array = (ArrayID)intArg;
	else
		flags = intArg;
	if (!world && pPlayer)
		world = pPlayer->GetWorldSpace();
	std::set<TESWorldSpace*> seen;
	while (world && world->GetParentWorld())
	{
		if (!seen.insert(world).second)
			return true;
		world = world->GetParentWorld();
	}
	if (flags && (!world || !*world->GetTextureName()))
		world = ResolveFallbackWorld(map);
	if (!world || !world->GetWorldMapData())
	{
		if (!write)
			g_ArrayMap.SetElementFormID(array, "Worldspace", world ? world->GetFormID() : 0);
		return true;
	}
	auto& data = *world->GetWorldMapData();
	if (write)
	{
		if (g_ArrayMap.Exists(array) && g_ArrayMap.SizeOf(array))
		{
			auto get = [&](const char* key) {
				double value = 0;
				g_ArrayMap.GetElementNumber(array, key, &value);
				return value;
			};
			data.iUsableWidth = (UInt32)get("Width");
			data.iUsableHeight = (UInt32)get("Height");
			data.sNWCellX = (SInt16)get("NW Cell X");
			data.sNWCellY = (SInt16)get("NW Cell Y");
			data.sSECellX = (SInt16)get("SE Cell X");
			data.sSECellY = (SInt16)get("SE Cell Y");
			std::string image;
			g_ArrayMap.GetElementString(array, "Image", image);
			world->SetTextureName(image.c_str());
			result = 1;
		}
		if (map && pPlayer)
			map->RefreshWorld();
	}
	else
	{
		g_ArrayMap.SetElementNumber(array, "Width", data.iUsableWidth);
		g_ArrayMap.SetElementNumber(array, "Height", data.iUsableHeight);
		g_ArrayMap.SetElementNumber(array, "NW Cell X", data.sNWCellX);
		g_ArrayMap.SetElementNumber(array, "NW Cell Y", data.sNWCellY);
		g_ArrayMap.SetElementNumber(array, "SE Cell X", data.sSECellX);
		g_ArrayMap.SetElementNumber(array, "SE Cell Y", data.sSECellY);
		g_ArrayMap.SetElementFormID(array, "Worldspace", world->GetFormID());
		if (*world->GetTextureName())
			g_ArrayMap.SetElementString(array, "Image", world->GetTextureName());
	}
	return true;
}

struct Experience
{
	UInt32 form;
	float value;
	UInt32 advances;
};
static_assert(sizeof(Experience) == 12);
std::map<UInt32, Experience> progress;
bool customSkills;

struct ExtraSkill
{
	OBSEHooks::SkillProvider provider;
	TESSkill* skill;
	std::string name;
	UInt32 form;
	UInt8 code;

	int Level(bool base = true) const { return provider.level(pPlayer, form, base); }
	bool Major() const { return pPlayer->GetClass() && pPlayer->GetClass()->IsMajorSkill((ActorValue::Index)code); }

	float Required(int level) const
	{
		auto cls = pPlayer->GetClass();
		bool specialized = cls && cls->GetSpecialization() == skill->GetSpecialization();
		float needed = GamePlayFormulas::GetSkillAdvancementUses(level > 0 ? level : 1, specialized, Major());
		return needed > 0 ? needed : 1;
	}

	Experience& Progress() const { return progress.try_emplace(form, Experience{form, 0, 0}).first->second; }

	void Advance(int oldLevel, int level) const
	{
		int delta = level - oldLevel;
		if (!delta)
			return;
		auto adjust = [delta](UInt32 value) {
			return delta < 0 && value < UInt32(-delta) ? 0u : value + delta;
		};
		auto& xp = Progress();
		xp.advances = adjust(xp.advances);
		if (Major())
			pPlayer->iSkillAdvanceCount = adjust(pPlayer->iSkillAdvanceCount);
		provider.setLevel(pPlayer, form, level);
		if (delta > 0)
			OBSEHooks::SkillUp(code);
	}

	void Change(float amount, bool use) const
	{
		int initial = Level(), level = initial;
		auto& xp = Progress().value;
		if (!std::isfinite(amount) || !std::isfinite(xp + amount) || (use && (level >= 100 || amount <= 0)))
			return;
		xp += amount;
		if (amount > 0)
		{
			for (float needed = Required(level); xp > needed && level < INT_MAX; needed = Required(level))
			{
				if (xp - needed == xp)
					break;
				xp -= needed;
				++level;
				if (use)
					break;
			}
		}
		while (xp < 0 && level > 1)
			xp += Required(--level);
		if (xp < 0)
			xp = 0;
		Advance(initial, level);
	}
};

std::map<UInt8, ExtraSkill> extras;

ExtraSkill* Extra(UInt32 code)
{
	if (code >= 0x60 && code <= 0xFE)
	{
		auto it = extras.find((UInt8)code);
		return it == extras.end() ? nullptr : &it->second;
	}
	if (code > 0x7FF)
		for (auto& [key, entry] : extras)
			if (entry.form == code)
				return &entry;
	return nullptr;
}

ExtraSkill* Extra(TESSkill* skill)
{
	for (auto& [key, entry] : extras)
		if (skill == entry.skill)
			return &entry;
	return nullptr;
}

TESSkill* Skill(int code)
{
	if (auto extra = Extra((UInt32)code))
		return extra->skill;
	return code >= 12 && code <= 32 && pDataHandler ? pDataHandler->GetSkill((char)(code - 12)) : nullptr;
}

bool Skills(UInt32 op, bool byCode, COMMAND_ARGS)
{
	result = op == 0x27B0 || op == 0x27B7 || op == 0x27BA || op == 0x27BC || op == 0x27C1 || op == 0x27C2 ? -1 : 0;
	int code = -1, arg = 0;
	float amount = 1;
	TESForm* token = nullptr;
	TESNPC* npc = nullptr;
	auto extractSkill = [&](auto... extra) {
		if (byCode)
			return ExtractArgs(PASS_EXTRACT_ARGS, &code, extra...);
		return ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &token, extra...);
	};
	bool ok = false;
	switch (op)
	{
	case 0x27BE:
	{
		auto array = g_ArrayMap.Create(kDataType_Numeric, true, scriptObj->GetModIndex());
		for (int av = 12; av <= 32; ++av)
			g_ArrayMap.SetElementNumber(array, double(av - 12), av);
		int index = 21;
		for (auto& [key, entry] : extras)
			g_ArrayMap.SetElementNumber(array, double(index++), key);
		result = array;
		return true;
	}
	case 0x27BF: LevelUpMenu::Create(); return true;
	case 0x27C4: case 0x27C5: case 0x27C6:
		if (auto menu = static_cast<TrainingMenu*>(GetMenuByType(Tile::eTrainingMenu)))
		{
			if (op == 0x27C4 && menu->TrainingSkill())
				result = menu->TrainingSkill()->GetIndex();
			if (op == 0x27C5)
				result = (UInt32)menu->TrainingLevel();
			if (op == 0x27C6)
				result = (UInt32)menu->TrainingCost();
		}
		return true;
	case 0x27B1: case 0x27B2:
		ok = extractSkill(&arg, &amount); break;
	case 0x27B3: ok = extractSkill(&amount); break;
	case 0x27B9:
		ok = byCode ? ExtractArgs(PASS_EXTRACT_ARGS, &amount, &code, &arg) :
			ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &amount, &token, &arg);
		break;
	case 0x27B6: case 0x27B8: case 0x27BB: case 0x27BD:
		ok = extractSkill(&arg); break;
	case 0x27C0: ok = ExtractArgs(PASS_EXTRACT_ARGS, &code, &npc); break;
	case 0x27C3: ok = ExtractArgs(PASS_EXTRACT_ARGS, &code, &arg); break;
	case 0x27C1: case 0x27C2: case 0x27C7: case 0x27C8:
		ok = ExtractArgs(PASS_EXTRACT_ARGS, &code); break;
	default: ok = extractSkill(); break;
	}
	if (auto form = dynamic_cast<TESSkill*>(token))
	{
		auto entry = Extra(form);
		code = entry ? entry->code : (int)form->GetIndex();
	}
	else if (auto global = dynamic_cast<TESGlobal*>(token))
	{
		auto entry = Extra(global->GetFormID());
		if (entry && entry->provider.isToken(global))
			code = entry->code;
	}
	auto extra = Extra((UInt32)code);
	auto skill = Skill(code);
	if (!ok || !skill)
		return true;
	auto av = skill->GetIndex();
	auto& data = OBSEAccess::TESSkill_data(skill);
	if (extra)
	{
		code = extra->code;
		switch (op)
		{
		case 0x27B1: case 0x27B2: case 0x27B3: case 0x27B4:
			if (pPlayer && op != 0x27B4)
				extra->Change(op == 0x27B3 ? amount : amount * data.fActionValue[arg == 1],
					op == 0x27B1 || (op == 0x27B2 && amount > 0));
			result = extra->Progress().value;
			return true;
		case 0x27B5: result = extra->Progress().advances; return true;
		case 0x27B6: if (arg >= 0) extra->Progress().advances = arg; return true;
		case 0x27B7: case 0x27C1: result = pPlayer ? extra->Required(extra->Level()) : 1; return true;
		case 0x27C8: case 0x27C9:
			if (auto actor = dynamic_cast<Actor*>(thisObj))
				result = SkillLevel::GetSkillLevel(extra->provider.level(actor, extra->form, true));
			return true;
		}
	}
	switch (op)
	{
	case 0x27B0: result = code; break;
	case 0x27B1: case 0x27B2: case 0x27B3: case 0x27B4:
		if (pPlayer)
		{
			if (op == 0x27B3)
				ChangeExperience(pPlayer, code, amount);
			else if (op == 0x27B2 && amount < 0)
				ChangeExperience(pPlayer, code, amount * data.fActionValue[arg == 1]);
			else if (op == 0x27B1 || (op == 0x27B2 && amount > 0))
				pPlayer->UseSkill(av, (SKILL_ACTION)(arg == 1), amount);
			result = pPlayer->GetSkillUsage(av);
		}
		break;
	case 0x27B5: if (pPlayer) result = (UInt32)pPlayer->fSkillLevels[code - 12]; break;
	case 0x27B6: if (pPlayer && arg >= 0) pPlayer->fSkillLevels[code - 12] = arg; break;
	case 0x27B7: case 0x27C1:
		result = pPlayer ? pPlayer->GetSkillAdvancementUses(av) : 1;
		if (!result)
			result = 1;
		break;
	case 0x27B8: result = data.fActionValue[arg == 1]; break;
	case 0x27B9: data.fActionValue[arg == 1] = amount; break;
	case 0x27BA: result = data.eAttribute; break;
	case 0x27BB:
		if ((unsigned)arg < 8)
		{
			data.eAttribute = (ActorValue::Index)arg;
			result = 1;
		}
		break;
	case 0x27BC: case 0x27C2: result = data.eSpecialization; break;
	case 0x27BD: case 0x27C3:
		if ((unsigned)arg < 3)
		{
			data.eSpecialization = (SPECIALIZATION)arg;
			result = 1;
		}
		break;
	case 0x27C0:
		if (!npc && thisObj)
			npc = dynamic_cast<TESNPC*>(thisObj->GetObjectReference());
		if (npc && extra)
			OBSEAccess::TESAIForm_AIData(npc).cTrainingSkill = extra->code;
		else if (npc)
			npc->SetTrainingSkill(av);
		break;
	case 0x27C7: ReturnForm(result, skill); break;
	case 0x27C8: case 0x27C9:
		if (auto actor = dynamic_cast<Actor*>(thisObj))
			result = SkillLevel::GetSkillLevel(actor->GetBaseActorValue(av));
		break;
	}
	return true;
}

enum Event { Click, Mouseover, Edit, EditDone, EditInput, Open, Close, Reload };
constexpr const char* events[] = {"OnClick", "OnMouseover", "OnTextEdit", "OnTextEditDone",
	"OnTextEditInput", "OnOpen", "OnClose", "OnReload"};

struct Handler
{
	Event event;
	Script* script;
	UInt16 menu;
	SInt16 filter;
	UInt8 path;
	bool removed = false;
};
std::vector<Handler> handlers;
std::map<Menu*, int> opened;
const char* currentEvent = "";
struct DispatchScope;
DispatchScope* dispatch;

struct DispatchScope
{
	DispatchScope* outer = dispatch;
	const char* previous = currentEvent;
	Tile* target;
	explicit DispatchScope(Event event, Tile* tile) : target(tile)
	{
		dispatch = this;
		currentEvent = events[event];
	}
	~DispatchScope()
	{
		currentEvent = previous;
		dispatch = outer;
		if (!dispatch)
			std::erase_if(handlers, [](const Handler& h) { return h.removed; });
	}
};

bool SetHandler(const char* name, Script* script, UInt16 menu, SInt16 filter, UInt8 path, bool remove)
{
	if (!script || !menu)
		return false;
	int e = 0;
	while (e < std::size(events) && _stricmp(events[e], name))
		++e;
	if (e == std::size(events))
		return false;
	UInt8 args[256] = {};
	auto count = scripts->GetFunctionParams(script, args);
	if (count != (e >= Open ? 1 : 3) || args[0] != Script::eVarType_Integer)
		return false;
	if (count == 3 && (args[1] != (e == EditInput ? Script::eVarType_Integer : Script::eVarType_String) ||
		args[2] != (e < Edit ? Script::eVarType_Integer : Script::eVarType_String)))
		return false;
	bool found = false;
	for (auto& h : handlers)
	{
		if (h.event != e || h.script != script || h.menu != menu || (h.filter != filter && (!remove || filter)))
			continue;
		if (!remove)
		{
			h.removed = false;
			return true;
		}
		found |= !h.removed;
		h.removed = true;
	}
	if (remove)
	{
		if (!dispatch)
			std::erase_if(handlers, [](const Handler& h) { return h.removed; });
		return found;
	}
	handlers.push_back({(Event)e, script, menu, filter, path});
	return true;
}

bool Dispatch(Event event, int menu, Tile* tile = nullptr, int id = 0)
{
	if (handlers.empty())
		return false;
	DispatchScope scope(event, tile);
	std::string name = Name(tile), path = Path(tile);
	// Copy one entry at a time. New registrations take effect on the next dispatch.
	for (size_t i = 0, n = handlers.size(); i < n && i < handlers.size(); ++i)
	{
		auto h = handlers[i];
		if (h.removed || h.menu != menu || h.event != event)
			continue;
		OBSEArrayElement ignored;
		auto menuArg = reinterpret_cast<void*>(static_cast<intptr_t>(menu));
		if (event >= Open)
			scripts->CallFunction(h.script, nullptr, nullptr, &ignored, 1, menuArg);
		else if (!h.filter || (h.filter < 0 ? id != 0 : h.filter == id))
			scripts->CallFunction(h.script, nullptr, nullptr, &ignored, 3, menuArg,
				static_cast<void*>((h.path == 1 ? path : name).data()), reinterpret_cast<void*>(static_cast<intptr_t>(id)));
	}
	return tile && !scope.target;
}

struct Widget { Tile* tile; int kind; };
std::vector<Widget> widgets;
std::unique_ptr<EditableTextField> custom;
Tile* editing;
std::string recent;

EditableTextField* Editor(Tile*& tile)
{
	if (custom)
	{
		tile = editing;
		return custom.get();
	}
	EditableTextField* first = nullptr;
	for (int id : {1040, 1041, 1048, 1042, 1036, 1051})
	{
		auto menu = GetMenuByType(id);
		Tile* box = nullptr;
		auto field = menu ? menu->MenuQueEditor(box) : nullptr;
		if (field && (!first || field->EditingText()))
		{
			first = field;
			tile = box;
			if (field->EditingText())
				break;
		}
	}
	return first;
}

void FinishEdit()
{
	if (!custom)
		return;
	recent = custom->GetEnteredText() ? custom->GetEnteredText() : "";
	custom->SetEditing(false);
	custom.reset();
	Tile* tile = std::exchange(editing, nullptr);
	if (tile)
	{
		if (tile->GetValue(Tile::eUser0))
			tile->Set(Tile::eUser0, recent.c_str());
		tile->Set(Tile::eString, recent.empty() ? Text(tile->GetValue(Tile::eUser1)) : recent.c_str());
	}
}

bool EditClick(Menu* menu, Tile* target)
{
	Tile* box = nullptr;
	for (auto [tile, kind] : widgets)
		if (kind == OBSEHooks::kMenuQueWidgetTextEdit && tile->GetMenu() == menu && (tile == target || tile->GetParent() == target))
		{
			box = tile;
			break;
		}
	bool switching = editing && editing != box;
	bool activate = box && editing != box;
	FinishEdit();
	if (activate)
	{
		editing = box;
		custom = std::make_unique<EditableTextField>();
		custom->SetFont((int)box->GetFloat(Tile::eFont));
		int width = (int)box->GetFloat(Tile::eWrapWidth);
		custom->SetMaxSize(width > 0 ? width : -1);
		auto value = box->GetValue(Tile::eUser0);
		custom->SetText(Text(value ? value : box->GetValue(Tile::eString)));
		custom->SetEditing(true);
		box->Set(Tile::eString, custom->GetDisplayText());
	}
	return box && !switching;
}

void Pulse(Tile* tile, int id, float value)
{
	tile->Set(id, -1000000);
	tile->Set(id, (int)value);
	tile->Set(id, 0);
}

double Mouse(bool x, int mode)
{
	auto ui = UI();
	if (!ui || mode < 0 || mode > 2)
		return -1;
	auto& position = OBSEAccess::CursorPosition(ui);
	double size = x ? ui->GetScreenWidth() : ui->GetScreenHeight();
	double fraction = 0.5 + (x ? position.x + 2 : 1 - position.z) / size;
	if (mode == 1)
		return fraction * (x ? ui->GetRealScreenWidth() : ui->GetRealScreenHeight());
	return mode == 2 ? fraction * size : fraction;
}

template<class F>
void Enumerate(const std::string& directory, const char* mask, F visit)
{
	WIN32_FIND_DATAA entry;
	auto search = FindFirstFileA((directory + "\\" + mask).c_str(), &entry);
	if (search == INVALID_HANDLE_VALUE)
		return;
	do
	{
		if (!(entry.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
			visit(directory + "\\" + entry.cFileName);
	} while (FindNextFileA(search, &entry));
	FindClose(search);
}

std::string Stem(std::string name)
{
	name.erase(0, name.find_last_of("\\/") + 1);
	return name.substr(0, name.find_last_of('.'));
}
}

namespace OBSEHooks
{
UInt8 MenuQueRegisterSkill(const SkillProvider& provider, TESGlobal* token, UInt32 category,
	TESSkill* skill, const char* name, UInt8 nativeCode)
{
	if (!customSkills || !token || !skill || category != 2 || !provider.level || !provider.setLevel ||
		!provider.isToken || !provider.occupied || !provider.isToken(token))
		return 0xFF;
	auto form = token->GetFormID();
	if (form <= 0x7FF || Extra(form) || Extra(skill))
		return 0xFF;
	UInt8 code = nativeCode;
	if (code == 0xFF)
	{
		code = 0x60;
		while (code < 0xFF && (extras.contains(code) || provider.occupied(code)))
			++code;
	}
	if (code < 0x60 || code == 0xFF || extras.contains(code))
		return 0xFF;
	extras.emplace(code, ExtraSkill{provider, skill, name ? name : "", form, code});
	if (config.editorIDs && token->GetFormEditorID())
		skill->SetFormEditorID(token->GetFormEditorID());
	return code;
}

void MenuQueClearSkills()
{
	extras.clear();
	progress.clear();
}

TESSkill* MenuQueSkill(int code)
{
	return Skill(code);
}

TESSkill* MenuQueStoredSkill(UInt8 raw)
{
	return raw < 21 ? Skill(raw + 12) : raw >= 0x60 ? Skill(raw) : nullptr;
}

TESSkill* MenuQueTrainingSkill(TESAIForm* trainer)
{
	return MenuQueStoredSkill(OBSEAccess::TESAIForm_AIData(trainer).cTrainingSkill);
}

int MenuQueSkillLevel(TESSkill* skill, bool base)
{
	if (auto extra = Extra(skill))
		return extra->Level(base);
	return base ? pPlayer->GetBaseActorValue(skill->GetIndex()) : pPlayer->GetActorValue(skill->GetIndex());
}

const char* MenuQueSkillName(TESSkill* skill)
{
	if (auto extra = Extra(skill))
		return extra->name.c_str();
	return ActorValue::GetActorValueName(skill->GetIndex());
}

bool MenuQueAdvanceSkill(TESSkill* skill)
{
	auto extra = Extra(skill);
	if (!extra)
		return false;
	int level = extra->Level();
	if (level < 100)
		extra->Advance(level, level + 1);
	return true;
}

void MenuQueExtraRows(Menu* menu, Tile* page, Tile* pane, int start)
{
	if (extras.empty())
		return;
	page->Set(Tile::eUser5, (float)start);
	for (auto& [code, entry] : extras)
	{
		auto row = menu->RenderTemplate(pane, "stat_skill_template", nullptr);
		if (!row)
			break;
		int base = entry.Level();
		auto texture = entry.skill->GetTextureName();
		std::string icon = texture ? texture : "";
		auto dot = icon.rfind('.');
		if (dot != std::string::npos)
			icon.insert(dot, "_small");
		row->SetName(entry.name.c_str());
		row->Set(Tile::eListIndex, (float)++start);
		row->Set(Tile::eUser2, entry.Progress().value / entry.Required(base));
		row->Set(Tile::eUser3, (float)entry.Level(false));
		row->Set(Tile::eUser4, entry.name.c_str());
		row->Set(Tile::eUser5, icon.c_str());
		row->Set(Tile::eUser6, (float)code);
		row->Set(Tile::eUser7, (float)base);
	}
}

bool MenuQueEnabled() { return config.enabled; }
bool MenuQueFixTextureCase() { return config.enabled && config.texture; }
bool MenuQueExtendKeys() { return config.enabled && config.keys; }
bool MenuQuePatchStats() { return config.enabled && config.skills && config.patch; }
const char* MenuQueRankText() { return config.enabled && config.rank ? config.rankText.c_str() : nullptr; }
int MenuQueGetActiveEffectLimit(int original)
{
	return config.enabled && config.effectLimit > 0 && config.effectLimit <= 255 ? config.effectLimit : original;
}

float MenuQueDuration(float seconds)
{
	if (!config.enabled || !config.duration)
		return seconds;
	if (seconds <= 0)
		seconds = (float)config.defaultSeconds;
	return config.maxSeconds && seconds > config.maxSeconds ? (float)config.maxSeconds : seconds;
}

bool MenuQuePauseFade(UInt8 mode)
{
	return IsConsoleOpen() || (mode > 1 && UI() && UI()->IsInMenuMode());
}

void MenuQueRegisterFontEntities()
{
	if (!config.enabled || !config.fonts)
		return;
	for (auto& [slot, name] : fontNames)
	{
		auto entity = "&" + name + ";";
		if (!Tile::TextToTrait(entity.c_str()))
			Tile::AddToTable(entity.data(), slot);
	}
}

void MenuQueLoadFonts(Font** slots)
{
	fontNames.clear();
	if (!config.enabled)
		return;
	for (int i = 0; i < 5; ++i)
		if (slots[i] && slots[i]->GetFilename())
			fontNames[i + 1] = Stem(slots[i]->GetFilename());
	if (!config.fonts)
		return;
	int next = 6;
	const bool isAbsPosix = !config.fontDirectory.empty() && config.fontDirectory[0] == '/';
	std::string relDir = config.fontDirectory;
	for (size_t i = isAbsPosix ? 1 : 0; i < relDir.size(); ++i)
		if (relDir[i] == '/')
			relDir[i] = '\\';
	while (!relDir.empty() && relDir.back() == '\\' && !(relDir.size() == 3 && relDir[1] == ':'))
		relDir.pop_back();
	const bool isAbsWin = relDir.size() >= 2 && relDir[1] == ':';
	std::string scanDir = (isAbsPosix || isAbsWin) ? relDir : (GetOblivionDirectory() + relDir);
	Enumerate(scanDir, "*.fnt", [&](const std::string& fullPath) {
		auto slash = fullPath.find_last_of("\\/");
		std::string fileOnly = slash == std::string::npos ? fullPath : fullPath.substr(slash + 1);
		std::string path = (relDir.empty() || relDir.back() == '/' || relDir.back() == '\\')
			? (relDir + fileOnly)
			: (relDir + "\\" + fileOnly);
		if (next >= FontManager::FontCount || path.size() >= MAX_PATH)
			return;
		auto font = std::make_unique<Font>(next + 1, path.data(), true);
		if (!font->pFontData)
			return;
		slots[next++] = font.release();
		fontNames[next] = Stem(fileOnly);
	});
	if (Tile::TextToTrait("visible"))
		MenuQueRegisterFontEntities();
}

void MenuQueLoadStrings(Tile* root)
{
	if (root && config.enabled)
		Enumerate(GetOblivionDirectory() + "Data\\Menus\\Strings", "*.xml", [root](const std::string& fullPath) {
			auto slash = fullPath.find_last_of("\\/");
			std::string rel = "Data\\Menus\\Strings\\" + (slash == std::string::npos ? fullPath : fullPath.substr(slash + 1));
			root->ReadStringSection(rel.c_str());
		});
}

void MenuQueGenericClick(Menu* menu, SInt32& id)
{
	if (!config.enabled)
		return;
	lastClick = id;
	readers.clear();
	if (menu != generic)
		closingID = 0;
	if (closingID && id != closingID)
		id = -1;
}

void MenuQueOpen(Menu* menu)
{
	if (!config.enabled || !menu || opened.contains(menu))
		return;
	auto type = menu->GetClass();
	if (type == Tile::eGenericMenu && !pendingClosingIDs.empty())
	{
		generic = menu;
		closingID = pendingClosingIDs.front();
		pendingClosingIDs.pop_front();
		lastClick = -1;
		readers.clear();
	}
	opened[menu] = type;
	Dispatch(Open, type);
}

void MenuQueClose(Menu* menu)
{
	if (auto node = opened.extract(menu))
	{
		if (editing && editing->GetMenu() == menu)
			FinishEdit();
		Dispatch(Close, node.mapped());
	}
	if (generic == menu)
	{
		generic = nullptr;
		closingID = 0;
	}
}

void MenuQueReload(Menu* menu)
{
	if (menu)
		Dispatch(Reload, menu->GetClass());
}

Tile* MenuQueActive(Tile* source, const char* name)
{
	auto tile = GetActiveTile();
	if (!tile || !source || tile->GetMenu() != source->GetMenu())
		return nullptr;
	if (!*name)
		return tile;
	for (; tile; tile = tile->GetParent())
		if (!_stricmp(Name(tile), name) || tile->GetFloat(4098) == 2.0f)
			return tile;
	return nullptr;
}

void MenuQueOnTileDestroyed(Tile* tile)
{
	for (auto scope = dispatch; scope; scope = scope->outer)
		if (scope->target == tile)
			scope->target = nullptr;
	if (auto node = handles.extract(tile))
		tiles.erase(node.mapped());
	if (editing == tile)
	{
		editing = nullptr;
		FinishEdit();
	}
	std::erase_if(widgets, [tile](const Widget& w) { return w.tile == tile; });
}

void MenuQueWidget(Tile* tile, int kind)
{
	if (kind == kMenuQueWidgetTextEdit && tile->GetType() != Tile::eText)
		return;
	for (auto& w : widgets)
		if (w.tile == tile)
		{
			w.kind = kind;
			return;
		}
	widgets.push_back({tile, kind});
}

bool MenuQueScroll(Menu* menu, int delta)
{
	for (auto [tile, kind] : widgets)
		if (kind == kMenuQueWidgetScroll && tile->GetMenu() == menu && tile->IsVisible() && tile->GetFloat(4098) == 2.0f)
		{
			tile->Set(Tile::eUser5, -delta / 120.0f);
			tile->Set(Tile::eUser5, 0);
			return true;
		}
	return false;
}

bool MenuQueDrag(Tile* target)
{
	for (auto [tile, kind] : widgets)
	{
		if (tile != target || (kind != kMenuQueWidgetDragRect
			&& kind != kMenuQueWidgetDragHorizontal && kind != kMenuQueWidgetDragVertical))
			continue;
		auto parent = tile->GetParent();
		float x = (float)Mouse(true, 2) - (parent ? parent->GetRealX() : 0);
		float y = (float)Mouse(false, 2) - (parent ? parent->GetRealY() : 0);
		auto axis = [&](float coord, int step, int offset, int output) {
			float resolution = tile->GetFloat(step);
			if (resolution)
				Pulse(tile, output, (coord - tile->GetFloat(offset)) / resolution);
		};
		if (kind == kMenuQueWidgetDragRect)
		{
			axis(x, Tile::eUser11, Tile::eUser15, Tile::eUser13);
			axis(y, Tile::eUser12, Tile::eUser16, Tile::eUser14);
		}
		else
			axis(kind == kMenuQueWidgetDragHorizontal ? x : y, Tile::eUser8, Tile::eUser10, Tile::eUser9);
		return true;
	}
	return false;
}

bool MenuQueMouseover(Menu* menu, Tile* tile, int id)
{
	if (!menu || !config.enabled)
		return false;
	Tile::RebindActive();
	for (auto [box, kind] : widgets)
	{
		if (kind != kMenuQueWidgetFocusBox || box->GetMenu() != menu)
			continue;
		auto locus = tile;
		while (locus && locus->GetFloat(Tile::eLocus) != 2.0f)
			locus = locus->GetParent();
		box->Set(Tile::eVisible, locus ? Tile::eTrue : Tile::eFalse);
		if (locus && box->GetParent())
		{
			auto parent = box->GetParent();
			float size = locus->GetFloat(4099);
			float offset = locus->GetFloat(Tile::eFocusInset) - size / 2;
			box->Set(Tile::eX, locus->GetRealX() - parent->GetRealX() + offset);
			box->Set(Tile::eY, locus->GetRealY() - parent->GetRealY() + offset);
			box->Set(Tile::eWidth, locus->GetFloat(Tile::eWidth) + size);
			box->Set(Tile::eHeight, locus->GetFloat(Tile::eHeight) + size);
			box->Set(Tile::eDepth, locus->GetRealDepth() - parent->GetRealDepth() + 0.5f);
		}
		break;
	}
	return Dispatch(Mouseover, menu->GetClass(), tile, id);
}

bool MenuQueClick(Menu* menu, Tile* tile, int id)
{
	if (!menu || !config.enabled)
		return false;
	if (EditClick(menu, tile))
		return true;
	return Dispatch(Click, menu->GetClass(), tile, id);
}

bool MenuQueInput(UInt32 key)
{
	if (custom)
	{
		custom->HandleKey((int)key);
		if (!custom->EditingText())
			FinishEdit();
		else
			editing->Set(Tile::eString, custom->GetDisplayText());
		return true;
	}
	if (generic && key == 0x80000008 && !MenuQueClick(generic, nullptr, 1))
	{
		if (generic)
			generic->DoClick(1, nullptr);
		return true;
	}
	return false;
}

void MenuQueFrame()
{
	if (!config.enabled)
		return;
	Tile::RebindActive();
	if (custom)
	{
		custom->BlinkCursor();
		editing->Set(Tile::eString, custom->GetDisplayText());
	}
}

void MenuQueEditDisplay(EditableTextField* field, const char* text)
{
	if (config.enabled && (!custom || custom.get() == field))
		recent = text ? text : "";
}
}

namespace
{
const char* Delegate(UInt32 op)
{
	switch (op)
	{
	case 0x25D1: return "GetClassMenuSelectedClass";
	case 0x25D2: return "GetClassMenuHighlightedClass";
	case 0x25D4: return "GetEnchMenuBaseItem";
	case 0x25D5: return "GetMapMarkers";
	case 0x25E6: return "GetCompletedQuests";
	case 0x25E7: return "GetActiveQuest";
	case 0x25E8: return "SetActiveQuest";
	case 0x25E9: return "IsQuestCompleted";
	case 0x25EA: return "UncompleteQuest";
	default: return nullptr;
	}
}

bool Execute(UInt32 op, UInt16 count, COMMAND_ARGS)
{
	if (auto name = Delegate(op))
	{
		auto command = g_scriptCommands.GetByName(name);
		if (command && command->pExecuteFunction)
			return command->pExecuteFunction(PASS_COMMAND_ARGS);
		return true;
	}
	if ((op >= 0x25D6 && op <= 0x25E2) || op == 0x25E4 || (op >= 0x25EC && op <= 0x26B1) ||
		(op >= 0x26C4 && op <= 0x26CC && op != 0x26C7) || op == 0x27CA)
		return TileCommand(op, count, PASS_COMMAND_ARGS);
	if (op >= 0x27B0)
		return Skills(op, false, PASS_COMMAND_ARGS);
	if ((op >= 0x26BA && op <= 0x26BC) || op == 0x26BF || op == 0x26C0)
		return MapCommand(op, count, PASS_COMMAND_ARGS);
	if (op == 0x25D3)
		return true;

	char buffer[kMaxMessageLength] = {};
	int first = 0, second = 0;
	Tile* box = nullptr;
	result = 0;
	switch (op)
	{
	case 0x25D0:
	{
		TESQuest* quest = nullptr;
		if (!ExtractArgs(PASS_EXTRACT_ARGS, &quest))
			break;
		auto script = quest ? quest->GetFormScript() :
			thisObj && !thisObj->GetTemporary() ? TESScriptableForm::GetFormScript(thisObj->GetObjectReference()) : nullptr;
		if (script)
		{
			MessageBox_SetScriptRefID(quest ? script->GetFormID() : thisObj->GetFormID());
			result = 1;
		}
		break;
	}
	case 0x25E3:
		if (ExtractArgs(PASS_EXTRACT_ARGS, &first, &second))
			if (auto active = GetActiveTile())
				result = Children(active->GetParent(), second != 0, first ? nullptr : Name(active),
					[active](Tile* child, int) { return child == active; });
		break;
	case 0x25E5:
		first = 2;
		if (!ExtractArgs(PASS_EXTRACT_ARGS, &first))
			first = -1;
		result = QuestArray(scriptObj->GetModIndex(), first, false);
		break;
	case 0x25EB:
		result = QuestArray(scriptObj->GetModIndex(), 0, true);
		break;
	case 0x26B2:
		if (ExtractArgs(PASS_EXTRACT_ARGS, buffer, &first) && *buffer && strlen(buffer) < MAX_PATH - 20 &&
			FileFinder::pFinder && FileFinder::pFinder->Exist(("Data\\Menus\\Generic\\" + std::string(buffer)).c_str(), 0, 0, 0xFFFFFFFF))
		{
			if (Tile* existing = Tile::GetMenuByClass(Tile::eGenericMenu))
				delete existing;
			pendingClosingIDs.push_back(first);
			if (GenericMenu::Create(buffer, nullptr, false, nullptr, Interface::eDONE))
				result = 1;
			else
				pendingClosingIDs.pop_back();
		}
		break;
	case 0x26B3:
		if (ExtractArgs(PASS_EXTRACT_ARGS, &first))
		{
			if (first >= 0 && !GetMenuByType(Tile::eMagicPopupMenu))
				MagicPopupMenu::Create();
			if (auto menu = static_cast<MagicPopupMenu*>(GetMenuByType(Tile::eMagicPopupMenu)))
			{
				if (first < 0)
					MagicPopupMenu::Close();
				else
					menu->RequestVisible(first != 0);
				result = 1;
			}
		}
		break;
	case 0x26B4:
	{
		int code = -1, level = -1, cost = -1;
		if (ExtractArgs(PASS_EXTRACT_ARGS, &code, &level, &cost))
		{
			auto actor = dynamic_cast<Actor*>(thisObj);
			auto base = actor ? actor->GetActorBase(false) : nullptr;
			TESSkill* skill;
			if (base && base->GetOffersService(1 << 14))
			{
				skill = OBSEHooks::MenuQueTrainingSkill(base);
				level = base->GetTrainingSkillLevel();
			}
			else
			{
				actor = nullptr;
				skill = Skill(code);
			}
			if (skill)
				result = TrainingMenu::Create(actor, skill, level, cost) != nullptr;
		}
		break;
	}
	case 0x26B5:
		result = readers.insert(scriptObj).second ? lastClick : -1;
		break;
	case 0x26B6: case 0x26B7:
	{
		TESForm* form = nullptr;
		int path = 1;
		if (ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, buffer, &form, &first, &second, &path))
			result = SetHandler(buffer, dynamic_cast<Script*>(form), (UInt16)first, (SInt16)second, (UInt8)path, op == 0x26B7);
		break;
	}
	case 0x26B8: AssignToStringVar(PASS_COMMAND_ARGS, currentEvent); break;
	case 0x26B9:
		if (ExtractFormatStringArgs(0, buffer, paramInfo, arg1, opcodeOffset, scriptObj, eventList, count))
			for (auto& [slot, name] : fontNames)
				if (!_stricmp(buffer, name.c_str()))
				{
					result = slot;
					break;
				}
		break;
	case 0x26BD:
		if (ExtractArgs(PASS_EXTRACT_ARGS, &first) && (!first || GetMenuByType(first)))
			result = Editor(box) != nullptr;
		break;
	case 0x26BE:
		result = -1;
		second = 1;
		if (ExtractArgs(PASS_EXTRACT_ARGS, &first, &second) && UI() && UI()->IsInMenuMode())
		{
			int axis = toupper((unsigned char)first);
			if (axis == 'X' || axis == 'Y')
				result = Mouse(axis == 'X', second);
		}
		break;
	case 0x26C1:
	{
		auto editor = Editor(box);
		const char* value = editor ? editor->GetEnteredText() : recent.c_str();
		AssignToStringVar(PASS_COMMAND_ARGS, value ? value : "");
		break;
	}
	case 0x26C2:
		if (ExtractFormatStringArgs(0, buffer, paramInfo, arg1, opcodeOffset, scriptObj, eventList, count))
		{
			Fields fields(buffer, scriptObj);
			if (GetMenuByType(Tile::eTextEditMenu))
				TextEditMenu::Close();
			result = TextEditMenu::Create(fields.values[0].c_str(), fields.values[1].c_str());
		}
		break;
	case 0x26C3:
		if (ExtractFormatStringArgs(0, buffer, paramInfo, arg1, opcodeOffset, scriptObj, eventList, count, &first))
			if (auto editor = Editor(box))
			{
				editor->SetText(buffer);
				if (box)
					box->Set(Tile::eString, editor->GetDisplayText());
				result = 1;
			}
		break;
	case 0x26C7:
	{
		auto array = g_ArrayMap.Create(kDataType_String, false, scriptObj->GetModIndex());
		if (ExtractArgs(PASS_EXTRACT_ARGS, &first))
			for (auto& [slot, name] : fontNames)
				if (!first || first == (slot < 6 ? 1 : 2))
					g_ArrayMap.SetElementNumber(array, name.c_str(), slot);
		result = array;
		break;
	}
	case 0x26CD:
		Editor(box);
		AssignToStringVar(PASS_COMMAND_ARGS, Path(box).c_str());
		break;
	case 0x26CE:
		AssignToStringVar(PASS_COMMAND_ARGS, UI() && UI()->GetCursor() ? Text(UI()->GetCursor()->GetValue(Tile::eFilename)) : "");
		break;
	case 0x26CF:
		if (ExtractFormatStringArgs(0, buffer, paramInfo, arg1, opcodeOffset, scriptObj, eventList, count) &&
			UI() && UI()->GetCursor() && strlen(buffer) < MAX_PATH - 24)
			UI()->SetCursorTexture(buffer, false);
		break;
	}
	return true;
}

void Reset(void*)
{
	handles.clear();
	tiles.clear();
	nextHandle = 1100;
	lastClick = -1;
	generic = nullptr;
	closingID = 0;
	pendingClosingIDs.clear();
	readers.clear();
	FinishEdit();
	recent.clear();
	progress.clear();
	for (auto& h : handlers)
		h.removed = true;
	if (!dispatch)
		handlers.clear();
}

void Save(void*)
{
	if (!customSkills || !config.serialize)
		return;
	serialization->WriteRecord('XSKL', 2, nullptr, 0);
	for (auto& [id, entry] : progress)
		serialization->WriteRecord('EXP ', 2, &entry, sizeof(entry));
	serialization->WriteRecord('XEND', 2, nullptr, 0);
}

void Load(void*)
{
	Reset(nullptr);
	UInt32 type, version, length;
	bool inside = false;
	while (serialization->GetNextRecordInfo(&type, &version, &length))
	{
		if (!config.serialize || (version != 1 && version != 2))
			continue;
		if (version == 1)
			type = (type << 24) | ((type << 8) & 0xFF0000) | ((type >> 8) & 0xFF00) | (type >> 24);
		if (type == 'XSKL')
			inside = length == 0;
		else if (type == 'XEND')
			inside = false;
		else if (inside && type == 'EXP ' && length == sizeof(Experience))
		{
			Experience entry;
			UInt32 id;
			if (serialization->ReadRecordData(&entry, length) == length && customSkills &&
				serialization->ResolveRefID(entry.form, &id) && id > 0x7FF && Extra(id) && std::isfinite(entry.value) && entry.value >= 0)
				progress[id] = {id, entry.value, entry.advances};
		}
	}
}

template <UInt32 Op>
bool SkillByCode(COMMAND_ARGS)
{
	return Skills(Op, true, PASS_COMMAND_ARGS);
}

bool SkillName(COMMAND_ARGS)
{
	UInt32 code = 0;
	const char* name = "";
	if (ExtractArgs(PASS_EXTRACT_ARGS, &code))
	{
		if (auto extra = Extra(code))
			name = extra->name.c_str();
		else if (code < kActorVal_OblivionMax)
			name = GetActorValueString(code);
	}
	AssignToStringVar(PASS_COMMAND_ARGS, name);
	return true;
}

template <bool Write>
bool BookSkill(COMMAND_ARGS)
{
	TESForm* form = nullptr;
	int code = -1;
	result = Write ? 0 : -1;
	bool ok = Write ? ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &code, &form) :
		ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &form);
	if (!ok)
		return true;
	if (!form && thisObj)
		form = thisObj->GetObjectReference();
	if (auto book = dynamic_cast<TESObjectBOOK*>(form))
	{
		auto& raw = OBSEAccess::TESObjectBOOK_Data(book).eTeaches;
		if (Write)
		{
			auto extra = Extra((UInt32)code);
			raw = (char)(extra ? extra->code : Skill(code) ? code - 12 : 0xFF);
		}
		else if ((UInt8)raw != 0xFF)
			result = (UInt8)raw < 21 ? raw + 12 : (UInt8)raw;
	}
	return true;
}

bool TrainerSkill(COMMAND_ARGS)
{
	TESNPC* npc = nullptr;
	result = 0;
	if (!ExtractArgs(PASS_EXTRACT_ARGS, &npc))
		return true;
	if (!npc && thisObj)
		npc = dynamic_cast<TESNPC*>(thisObj->GetObjectReference());
	if (npc && npc->GetOffersService(1 << 14))
	{
		auto raw = OBSEAccess::TESAIForm_AIData(npc).cTrainingSkill;
		result = raw < 21 ? raw + 12 : raw;
	}
	return true;
}

void OnMessage(OBSEMessagingInterface::Message* message)
{
	if (message->type != OBSEMessagingInterface::kMessage_PostLoad)
		return;
	auto base = g_scriptCommands.GetPluginBase(g_scriptCommands.GetByName("DumpActorValueF"));
	auto owner = base ? g_pluginManager.GetInfoFromBase(base) : nullptr;
	customSkills = config.skills && owner && owner->version == 0x0100FF00;
	if (!customSkills || !config.overrides)
		return;

	auto replace = [](const char* name, Cmd_Execute execute) {
		if (auto command = g_scriptCommands.GetByName(name))
			command->pExecuteFunction = execute;
	};
	replace("IncrementPlayerSkillUseC", SkillByCode<0x27B1>);
	replace("TriggerPlayerSkillUseC", SkillByCode<0x27B2>);
	replace("ModPlayerSkillExpC", SkillByCode<0x27B3>);
	replace("GetPlayerSkillUseC", SkillByCode<0x27B4>);
	replace("GetPlayerSkillAdvancesC", SkillByCode<0x27B5>);
	replace("SetPlayerSkillAdvancesC", SkillByCode<0x27B6>);
	replace("GetRequiredSkillExpC", SkillByCode<0x27C1>);
	replace("GetSkillUseIncrementC", SkillByCode<0x27B8>);
	replace("SetSkillUseIncrementC", SkillByCode<0x27B9>);
	replace("GetSkillGoverningAttributeC", SkillByCode<0x27BA>);
	replace("SetSkillGoverningAttributeC", SkillByCode<0x27BB>);
	replace("GetSkillSpecializationC", SkillByCode<0x27C2>);
	replace("SetSkillSpecializationC", SkillByCode<0x27C3>);
	replace("ActorValueToStringC", SkillName);
	replace("GetBookSkillTaught", BookSkill<false>);
	replace("SetBookSkillTaught", BookSkill<true>);
	replace("GetTrainerSkill", TrainerSkill);
	replace("SetTrainerSkillC", SkillByCode<0x27C0>);
	replace("GetAVSkillMasteryLevelC", SkillByCode<0x27C8>);
}

bool MenuQue_Query(const OBSEInterface* obse, PluginInfo* info)
{
	if (!obse || !info || obse->isEditor ||
		!GetPrivateProfileIntA("Extensions", "bBuiltinMenuQue", 1, (GetOblivionDirectory() + "Data\\OBSE\\obse.ini").c_str()))
		return false;
	info->infoVersion = 2; // MenuQue v16b reports format 2. The native host defaults to 3.
	info->name = "OBSE_Kyoma_MenuQue";
	info->version = 0x10;
	return true;
}

bool MenuQue_Load(const OBSEInterface* obse)
{
	s_pluginHandle = obse->GetPluginHandle();
	serialization = static_cast<OBSESerializationInterface*>(obse->QueryInterface(kInterface_Serialization));
	scripts = static_cast<OBSEScriptInterface*>(obse->QueryInterface(kInterface_Script));
	if (!serialization || !scripts || !obse->QueryInterface(kInterface_ArrayVar))
		return false;
	config.Load();
	auto messaging = static_cast<OBSEMessagingInterface*>(obse->QueryInterface(kInterface_Messaging));
	if (messaging && config.skills)
		messaging->RegisterListener(s_pluginHandle, "OBSE", OnMessage);
	serialization->SetSaveCallback(s_pluginHandle, Save);
	serialization->SetLoadCallback(s_pluginHandle, Load);
	serialization->SetNewGameCallback(s_pluginHandle, Reset);
	RegisterCommands(obse);
	return true;
}
}

OBSE_REGISTER_EXTENSION(MenuQue_Query, MenuQue_Load);
