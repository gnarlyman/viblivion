#include "OBSE/obse_prefix.h"
#include "OBSE/PluginManager.h"
#include "OBSE/Hooks.h"
#include "OBSE/Commands_Inventory.h"
#include "OBSE/ParamInfos.h"
#include "OBSE/Script.h"
#include "OBSE/ScriptUtils.h"

#if OBLIVION

#include "OBSE/GameObjects.h"
#include "OBSE/GameExtraData.h"
#include "OBSE/GameAPI.h"
#include "OBSE/GameForms.h"
#include "OBSE/Hooks_Gameplay.h"

#include "OBSE/ArrayVar.h"
#include "OBSE/GameMenus.h"
#include "OBSE/InventoryReference.h"
#include "OBSE/ExpressionEvaluator.h"
#include "OBSE/PluginManager.h"
#include "OBSE/Access.h"

#include "TESShared/ExtraDataObjects.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/MapMarkerData.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESAmmo.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectCONT.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESSoulGem.h"
#include "TESShared/TESLevItem.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESWeightForm.h"
#include "TESShared/TESValueForm.h"
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESAttackDamageForm.h"
#include "TESShared/TESQualityForm.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/FileIO/FileFinder.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include <algorithm>
#include <io.h>
#include <string_view>

using namespace InvUtil;

// the game's script commands, called directly
#define Cmd_AddItem_Execute Script::AddItemFunction
#define Cmd_RemoveItem_Execute Script::RemoveItemFunction
#define Cmd_EquipItem_Execute Script::EquipItemFunction
#define Cmd_UnequipItem_Execute Script::UnEquipItemFunction

// set while EquipItemSilent/UnequipItemSilent run: Actor::GetPickUpSoundName returns no sound
bool g_obseSuppressPickUpSound = false;

static const UInt32 kFormID_MapMarker = 0x10;

// ---- helpers for OBSE's views of the game's forms

// TESBipedModelForm part indices (bit indices of the slot mask)
enum
{
	kPart_Head = 0,
	kPart_Hair,
	kPart_UpperBody,
	kPart_LowerBody,
	kPart_Hand,
	kPart_Foot,
	kPart_RightRing,
	kPart_LeftRing,
	kPart_Amulet,
	kPart_Weapon,
	kPart_BackWeapon,
	kPart_SideWeapon,
	kPart_Quiver,
	kPart_Shield,
	kPart_Torch,
	kPart_Tail,
	kPart_Max
};

enum
{
	kBipedFlag_HidesRings = 0,
	kBipedFlag_HidesAmulets = 1,
	kBipedFlag_NotPlayable = 6,
	kBipedFlag_HeavyArmor = 7,
};

enum
{
	kBipedSlot_Head =		0x1 << kPart_Head,
	kBipedSlot_Hair =		0x1 << kPart_Hair,
	kBipedSlot_UpperBody =	0x1 << kPart_UpperBody,
	kBipedSlot_LowerBody =	0x1 << kPart_LowerBody,
	kBipedSlot_Hand =		0x1 << kPart_Hand,
	kBipedSlot_Foot =		0x1 << kPart_Foot,
	kBipedSlot_RightRing =	0x1 << kPart_RightRing,
	kBipedSlot_LeftRing =	0x1 << kPart_LeftRing,
	kBipedSlot_Amulet =		0x1 << kPart_Amulet,
	kBipedSlot_Weapon =		0x1 << kPart_Weapon,
	kBipedSlot_BackWeapon =	0x1 << kPart_BackWeapon,
	kBipedSlot_SideWeapon =	0x1 << kPart_SideWeapon,
	kBipedSlot_Quiver =		0x1 << kPart_Quiver,
	kBipedSlot_Shield =		0x1 << kPart_Shield,
	kBipedSlot_Torch =		0x1 << kPart_Torch,
	kBipedSlot_Tail =		0x1 << kPart_Tail,
	kBipedSlot_UpperLower =			kBipedSlot_UpperBody | kBipedSlot_LowerBody,
	kBipedSlot_UpperLowerFoot =		kBipedSlot_UpperLower | kBipedSlot_Foot,
	kBipedSlot_UpperLowerHandFoot =	kBipedSlot_UpperLowerFoot | kBipedSlot_Hand,
	kBipedSlot_UpperLowerHand =		kBipedSlot_UpperLower | kBipedSlot_Hand,
	kBipedSlot_BothRings =			kBipedSlot_RightRing | kBipedSlot_LeftRing,
	kBipedSlot_UpperHand =			kBipedSlot_UpperBody | kBipedSlot_Hand,
	kBipedSlot_None = 0,
};

static UInt32 BipedSlotForMask(UInt32 mask)
{
	switch (mask) {
		case kBipedSlot_Head: return kPart_Head;
		case kBipedSlot_Hair: return kPart_Hair;
		case kBipedSlot_UpperBody: return kPart_UpperBody;
		case kBipedSlot_LowerBody: return kPart_LowerBody;
		case kBipedSlot_Hand: return kPart_Hand;
		case kBipedSlot_Foot: return kPart_Foot;
		case kBipedSlot_RightRing: return kPart_RightRing;
		case kBipedSlot_LeftRing: return kPart_LeftRing;
		case kBipedSlot_Amulet: return kPart_Amulet;
		case kBipedSlot_Weapon: return kPart_Weapon;
		case kBipedSlot_BackWeapon: return kPart_BackWeapon;
		case kBipedSlot_SideWeapon: return kPart_SideWeapon;
		case kBipedSlot_Quiver: return kPart_Quiver;
		case kBipedSlot_Shield: return kPart_Shield;
		case kBipedSlot_Torch: return kPart_Torch;
		case kBipedSlot_Tail: return kPart_Tail;
		// combinations
		case kBipedSlot_UpperLower: return 18;
		case kBipedSlot_UpperLowerFoot: return 19;
		case kBipedSlot_UpperLowerHandFoot: return 20;
		case kBipedSlot_UpperLowerHand: return 21;
		case kBipedSlot_BothRings: return kPart_RightRing;
		case kBipedSlot_UpperHand: return 22;
		case kBipedSlot_None: return 255;
		default: return 0;
	}
}

static UInt32 BipedMaskForSlot(UInt32 slot)
{
	switch (slot) {
		case kPart_Head: return kBipedSlot_Head;
		case kPart_Hair: return kBipedSlot_Hair;
		case kPart_UpperBody: return kBipedSlot_UpperBody;
		case kPart_LowerBody: return kBipedSlot_LowerBody;
		case kPart_Hand: return kBipedSlot_Hand;
		case kPart_Foot: return kBipedSlot_Foot;
		case kPart_RightRing: return kBipedSlot_BothRings;
		case kPart_LeftRing: return kBipedSlot_BothRings;
		case kPart_Amulet: return kBipedSlot_Amulet;
		case kPart_Weapon: return kBipedSlot_Weapon;
		case kPart_BackWeapon: return kBipedSlot_BackWeapon;
		case kPart_SideWeapon: return kBipedSlot_SideWeapon;
		case kPart_Quiver: return kBipedSlot_Quiver;
		case kPart_Shield: return kBipedSlot_Shield;
		case kPart_Torch: return kBipedSlot_Torch;
		case kPart_Tail: return kBipedSlot_Tail;
		case 18: return kBipedSlot_UpperLower;
		case 19: return kBipedSlot_UpperLowerFoot;
		case 20: return kBipedSlot_UpperLowerHandFoot;
		case 21: return kBipedSlot_UpperLowerHand;
		case 22: return kBipedSlot_UpperHand;
		case 255: return kBipedSlot_None;
		default: return 0;
	}
}

static UInt16& BipedPartMask(TESBipedModelForm* bip) { return OBSEAccess::TESBipedModelForm_bipedModelData(bip).sBipedObjectSlots; }
static UInt8& BipedFlags(TESBipedModelForm* bip) { return OBSEAccess::TESBipedModelForm_bipedModelData(bip).sFlags; }
static UInt32 BipedGetSlot(TESBipedModelForm* bip) { return BipedSlotForMask(BipedPartMask(bip)); }
static void BipedSetSlot(TESBipedModelForm* bip, UInt32 slot) { BipedPartMask(bip) = (UInt16)BipedMaskForSlot(slot); }
static bool BipedIsPlayable(TESBipedModelForm* bip) { return (BipedFlags(bip) & (1 << kBipedFlag_NotPlayable)) == 0; }

static void SetFlagBit(UInt8& flags, UInt8 bit, bool bSet)
{
	if (bSet)
		flags |= bit;
	else
		flags &= ~bit;
}

static void BipedSetPlayable(TESBipedModelForm* bip, bool bPlayable)
{
	SetFlagBit(BipedFlags(bip), 1 << kBipedFlag_NotPlayable, !bPlayable);
}

static bool IsLightCarriable(TESObjectLIGH* light) { return light->GetCanCarry(); }

static float& AmmoSpeed(TESAmmo* ammo) { return OBSEAccess::TESAmmo_data(ammo).fSpeed; }
static UInt8& AmmoFlags(TESAmmo* ammo) { return OBSEAccess::TESAmmo_data(ammo).cFlags; }

// ingredient and potion value and flags (OBSE: value/goldValue, ingredFlags/moreFlags)
enum
{
	kAlchFlag_NoAutoCalc = 0x1,
	kAlchFlag_IsFood = 0x2,
};

static SInt32& IngredientValue(IngredientItem* ingred) { return OBSEAccess::IngredientItem_data(ingred).iCostOverride; }
static UInt8& IngredientFlags(IngredientItem* ingred) { return OBSEAccess::IngredientItem_data(ingred).iFlags; }
static UInt8& AlchemyFlags(AlchemyItem* alch) { return OBSEAccess::AlchemyItem_data(alch).iFlags; }

static float AlchemyGetGoldValue(AlchemyItem* alch)
{
	if (AlchemyFlags(alch) & kAlchFlag_NoAutoCalc)
		return (float)(UInt32)OBSEAccess::AlchemyItem_data(alch).iCostOverride;
	return static_cast<EffectItemList*>(alch)->EffectItemList::GetCost(NULL);
}

static void AlchemySetGoldValue(AlchemyItem* alch, UInt32 newValue)
{
	AlchemyFlags(alch) |= kAlchFlag_NoAutoCalc;
	OBSEAccess::AlchemyItem_data(alch).iCostOverride = newValue;
}

static bool AlchemyIsPoison(AlchemyItem* alch) { return alch->CanBePoison(); }

// OBSE's EnchantmentItem::MatchesType
static bool EnchantmentMatchesType(EnchantmentItem* ench, TESForm* form)
{
	switch (OBSEAccess::EnchantmentItem_data(ench).eCastingType) {
		case MagicSystem::CAST_ONCE:	// scroll
			return dynamic_cast<TESObjectBOOK*>(form) != NULL;
		case MagicSystem::WHEN_USED:	// staff
			{
				TESObjectWEAP* weapon = dynamic_cast<TESObjectWEAP*>(form);
				return weapon && weapon->GetData()->eType == WEAPON_STAFF;
			}
		case MagicSystem::WHEN_STRIKES:	// weapon
			{
				TESObjectWEAP* weapon = dynamic_cast<TESObjectWEAP*>(form);
				if (weapon && weapon->GetData()->eType != WEAPON_STAFF)
					return true;
				return dynamic_cast<TESAmmo*>(form) != NULL;
			}
		case MagicSystem::CONSTANT_EFFECT:	// apparel
			return dynamic_cast<TESObjectCLOT*>(form) != NULL || dynamic_cast<TESObjectARMO*>(form) != NULL;
		default:
			return false;
	}
}

static bool FormSupportsSimpleModel(TESForm* form)
{
	switch (form->GetFormType()) {
		case kFormType_Creature:
		case kFormType_NPC:
		case kFormType_Activator:
		case kFormType_Apparatus:
		case kFormType_Armor:
		case kFormType_Book:
		case kFormType_Clothing:
		case kFormType_Container:
		case kFormType_Door:
		case kFormType_Ingredient:
		case kFormType_Light:
		case kFormType_Misc:
		case kFormType_Stat:
		case kFormType_Grass:
		case kFormType_Tree:
		case kFormType_Flora:
		case kFormType_Furniture:
		case kFormType_Weapon:
		case kFormType_Ammo:
		case kFormType_SoulGem:
		case kFormType_Key:
		case kFormType_AlchemyItem:
		case kFormType_SigilStone:
		case kFormType_LeveledItem:
		case kFormType_ANIO:
			return true;
		default:
			return false;
	}
}

// OBSE's TESForm::GetFullName: refs use their base form, map markers their marker name, unnamed exterior
// cells their worldspace
static TESFullName* GetFullNameComponent(TESForm* form)
{
	if (!form)
		return NULL;
	TESFullName* fullName = NULL;
	TESObjectREFR* refr = dynamic_cast<TESObjectREFR*>(form);
	if (refr) {
		TESForm* base = (TESForm*)refr->GetObjectReference();
		if (base) {
			if (base->GetFormType() == kFormType_Stat) {
				ExtraMapMarker* mapMarker = (ExtraMapMarker*)refr->GetExtra()->GetExtraData(EXTRA_MAPMARKER);
				if (mapMarker && mapMarker->pMapData)
					fullName = &mapMarker->pMapData->LocationName;
			}
			else
				form = base;
		}
	}
	else if (form->GetFormType() == kFormType_Cell) {
		TESObjectCELL* cell = dynamic_cast<TESObjectCELL*>(form);
		if (cell && cell->GetWorldSpace() && !cell->TESFullName::GetFullName()[0])
			form = (TESForm*)cell->GetWorldSpace();
	}
	if (!fullName)
		fullName = dynamic_cast<TESFullName*>(form);
	return fullName;
}

// OBSE's BSStringT helpers
static bool CIEqual(char a, char b) { return tolower((unsigned char)a) == tolower((unsigned char)b); }

static bool StringIncludes(const char* str, const char* toFind)
{
	if (!str || !toFind)
		return false;
	std::string curr(str);
	std::string str2(toFind);
	return std::search(curr.begin(), curr.end(), str2.begin(), str2.end(), CIEqual) != curr.end();
}

static bool StringReplace(BSStringT<char>* str, const char* toReplace, const char* replaceWith)
{
	if (!str->m_data || !toReplace)
		return false;
	std::string curr(str->m_data);
	std::string strToReplace(toReplace);
	std::string::iterator it = std::search(curr.begin(), curr.end(), strToReplace.begin(), strToReplace.end(), CIEqual);
	if (it != curr.end()) {
		curr.replace(std::distance(curr.begin(), it), strToReplace.size(), replaceWith);
		str->Set(curr.c_str(), 0);
		return true;
	}
	return false;
}

static double StringCompare(const char* first, const char* second)
{
	if (!first)
		return -2;		// comparison could not be made
	std::string a(first);
	std::string b(second ? second : "");
	std::transform(a.begin(), a.end(), a.begin(), ::tolower);
	std::transform(b.begin(), b.end(), b.begin(), ::tolower);
	if (a < b)
		return -1;
	if (a > b)
		return 1;
	return 0;
}

static BSStringT<char>& FullNameString(TESFullName* name) { return OBSEAccess::TESFullName_cFullName(name); }
static BSStringT<char>& ModelPath(TESModel* model) { return OBSEAccess::TESModel_cModel(model); }
static BSStringT<char>& TexturePath(TESTexture* tex) { return OBSEAccess::TESTexture_TextureName(tex); }

// FileFinder::FindFile(path, 0, archive and loose, -1)
static bool FileExists(const char* path)
{
	return FileFinder::pFinder && FileFinder::pFinder->Exist(path, NULL, FileFinder::SKIP_NONE, (UInt32)-1) != FileFinder::NOTFOUND;
}

static bool IsClonedForm(UInt32 formID)
{
	return (formID & 0xff000000) == 0xff000000;
}

static TESForm* CloneForm(TESForm* formToClone)
{
	TESForm* clone = NULL;
	if (formToClone) {
		clone = TESDataHandler::CreateFormOfType((UInt8)formToClone->GetFormType());
		if (clone) {
			clone->Copy(formToClone);
			pDataHandler->AddFormToDataHandler(clone);
			pSaveLoadGame->AddCreatedBaseObject(clone);
		}
	}
	return clone;
}

// ---- container contents

typedef std::vector<ItemChange*> ExtraDataVec;
typedef std::map<TESForm*, UInt32> ExtraContainerMap;

class ExtraContainerInfo
{
public:
	ExtraContainerInfo(InventoryChanges* changes): m_vec(), m_map()
	{
		m_vec.reserve(128);
		if (changes) {
			for (EntryList* n = changes->pListofChanges; n; n = n->GetNext())
				Accept(n->GetItem());
		}
	}

	bool Accept(ItemChange* data)
	{
		if (data) {
			m_vec.push_back(data);
			m_map[EntryType(data)] = m_vec.size()-1;
		}
		return true;
	}

	bool IsValidContainerData(ContainerObject* containerData, SInt32& numObjects)
	{
		if (containerData) {
			numObjects = containerData->i_count;

			// make sure it isn't a leveled object
			if (dynamic_cast<TESLevItem*>(containerData->pObj))
				return false;

			ExtraContainerMap::iterator it = m_map.find((TESForm*)containerData->pObj);
			ExtraContainerMap::iterator itEnd = m_map.end();
			if (it != itEnd) {
				UInt32 index = (*it).second;
				ItemChange* extraData = m_vec[index];
				if (extraData)
					numObjects += EntryCount(extraData);
				// cleared so the second walk skips it
				m_vec[index] = NULL;
			}

			// is at least one still here?
			if (numObjects > 0)
				return true;
		}
		return false;
	}

	ExtraDataVec	m_vec;
	ExtraContainerMap m_map;
};

static bool Cmd_GetNumItems_Execute(COMMAND_ARGS)
{
	result = 0;

	// easy out if we don't have an object
	if(!thisObj) return true;

	UInt32	count = 0;

	InventoryChanges* containerChanges = GetChanges(thisObj);

	// initialize a map of the ExtraData information
	// this will walk through the containerChanges once
	ExtraContainerInfo info(containerChanges);

	TESContainer* container = GetBaseContainer(thisObj);

	// first walk the base container
	if (container) {
		for (BSSimpleList<ContainerObject*>* n = BaseObjects(container); n; n = n->GetNext()) {
			SInt32 numObjects = 0;
			if (info.IsValidContainerData(n->GetItem(), numObjects))
				count++;
		}
	}
	// now walk the remaining items
	if (containerChanges) {
		for (EntryList* n = containerChanges->pListofChanges; n; n = n->GetNext()) {
			ItemChange* entry = n->GetItem();
			if (entry && EntryCount(entry) > 0)
				count++;
		}
	}
	result = count;

	return true;
}

static TESForm * GetItemByIdx(TESObjectREFR * thisObj, UInt32 objIdx, SInt32 * outNumItems)
{
	if(!thisObj) return NULL;

	UInt32	count = 0;

	ExtraContainerInfo info(GetChanges(thisObj));

	TESContainer* container = NULL;
	TESForm* baseForm = (TESForm*)thisObj->GetObjectReference();
	if (baseForm)
		container = dynamic_cast<TESContainer*>(baseForm);

	// first walk the base container
	if (container) {
		for (BSSimpleList<ContainerObject*>* n = BaseObjects(container); n; n = n->GetNext()) {
			ContainerObject* containerData = n->GetItem();
			SInt32 numObjects = 0;
			if (info.IsValidContainerData(containerData, numObjects)) {
				if (count == objIdx) {
					if (outNumItems) *outNumItems = numObjects;
					return (TESForm*)containerData->pObj;
				}
				count++;
			}
		}
	}

	// now walk the remaining items in the map
	for (ExtraDataVec::iterator it = info.m_vec.begin(); it != info.m_vec.end(); ++it) {
		ItemChange* extraData = (*it);
		if (extraData && EntryCount(extraData) > 0) {
			if (count == objIdx) {
				if (outNumItems) *outNumItems = EntryCount(extraData);
				return EntryType(extraData);
			}
			count++;
		}
	}
	if (outNumItems) *outNumItems = 0;

	return NULL;
}

static bool Cmd_GetInventoryItemType_Execute(COMMAND_ARGS)
{
	result = 0;

	// easy out if we don't have an object
	if(!thisObj) return true;

	UInt32	objIdx = 0;
	if(!ExtractArgs(PASS_EXTRACT_ARGS, &objIdx)) return true;

	TESForm	* type = GetItemByIdx(thisObj, objIdx, NULL);
	if(type)
	{
		UInt32	id = type->GetFormID();
		if (IsConsoleMode())
			Console_Print("GetInvObj %d >> %s %08x (%s)", objIdx, GetFullName(type), id, GetObjectClassName(type));

		*((UInt32*)&result) = id;
	}

	return true;
}

// ---- equipment

enum
{
	kSlot_None = -1,
	// lower slots are TESBipedModelForm::kPart_*
	kSlot_RightRing = kPart_RightRing,
	kSlot_LeftRing,
	kSlot_Torch = kPart_Torch,	// 14
	kSlot_Weapon = kPart_Max,	// 16
	kSlot_Ammo,
	kSlot_RangedWeapon,
};

static bool ItemSlotMatches(TESForm* pForm, UInt32 slot)
{
	bool bMatches = false;
	if (pForm) {
		if (slot == kSlot_Weapon && dynamic_cast<TESObjectWEAP*>(pForm) != 0) {
			bMatches = true;
		} else if (slot == kSlot_Ammo && dynamic_cast<TESAmmo*>(pForm) != 0) {
			bMatches = true;
		} else if (slot == kSlot_Torch) {
			TESObjectLIGH * pLight = dynamic_cast<TESObjectLIGH*>(pForm);
			if (pLight && IsLightCarriable(pLight)) {
				bMatches = true;
			}
		} else {
			TESBipedModelForm	* pBip = dynamic_cast<TESBipedModelForm*>(pForm);
			if (pBip) {
				// if slot is an official slot match it
				if (slot < kPart_Max) {
					UInt32 inMask = BipedMaskForSlot(slot);
					if ((inMask & BipedPartMask(pBip)) != 0) {
						bMatches = true;
					}
				}
				// if slot is an unoffical multi-slot - it must match exactly
				else if (BipedGetSlot(pBip) == slot){
					bMatches = true;
				}
			}
		}
	}
	return bMatches;
}

static UInt32 GetItemSlot(TESForm* type)
{
	if (type) {
		TESBipedModelForm	* bip = dynamic_cast<TESBipedModelForm*>(type);
		if (bip) {
			return BipedGetSlot(bip);
		}
		else if (dynamic_cast<TESObjectWEAP*>(type) != 0) {
			return kSlot_Weapon;
		} else if (dynamic_cast<TESAmmo*>(type) != 0) {
			return kSlot_Ammo;
		} else {
			TESObjectLIGH* pLight = dynamic_cast<TESObjectLIGH*>(type);
			if (pLight && IsLightCarriable(pLight)) {
				return kSlot_Torch;
			}
		}
	}
	return kSlot_None;
}

static UInt32 GetItemSlotMask(TESForm * type)
{
	UInt32	result = 0;

	if(type)
	{
		TESBipedModelForm	* bip = dynamic_cast<TESBipedModelForm*>(type);
		TESObjectWEAP		* weap = dynamic_cast<TESObjectWEAP*>(type);

		if(bip)
		{
			result = BipedPartMask(bip);
		}
		else if(weap)
		{
			result = (weap->GetData()->eType == WEAPON_MARKSMAN_BOW) ? (1 << kSlot_RangedWeapon) : (1 << kSlot_Weapon);
		}
		else if(dynamic_cast<TESAmmo*>(type))
		{
			result = (1 << kSlot_Ammo);
		}
	}

	return result;
}

class FoundEquipped
{
public:
	virtual bool Found(ItemChange* entryData, double& result, ExtraDataList* extendData) = 0;
};

static inline bool IsRingSlot(UInt32 slot)
{
	return slot == kSlot_RightRing || slot == kSlot_LeftRing;
}

static bool FindEquipped(TESObjectREFR* thisObj, UInt32 slotIdx, FoundEquipped* foundEquippedFunctor, double& result) {
	InventoryChanges* containerChanges = GetChanges(thisObj);
	if (!containerChanges)
		return false;
	for (EntryList* n = containerChanges->pListofChanges; n; n = n->GetNext()) {
		ItemChange* entry = n->GetItem();
		// do the fast check first (an object must have extend data to be equipped)
		if (!entry || !EntryExtend(entry) || !EntryType(entry))
			continue;
		if (!ItemSlotMatches(EntryType(entry), slotIdx))
			continue;
		// ok, it's the right type, now is it equipped?
		for (XList* x = EntryExtend(entry); x; x = x->GetNext()) {
			ExtraDataList* extend = x->GetItem();
			if (!extend)
				continue;
			// handle rings
			bool bFound = false;
			if (IsRingSlot(slotIdx)) {
				if (slotIdx == kSlot_LeftRing && extend->GetExtraData(EXTRA_WORN_LEFT) != NULL)
					bFound = true;
				else if (slotIdx == kSlot_RightRing && extend->GetExtraData(EXTRA_WORN) != NULL)
					bFound = true;
			}
			else if (extend->GetExtraData(EXTRA_WORN) != NULL)
				bFound = true;

			if (bFound)
				return foundEquippedFunctor->Found(entry, result, extend);
		}
	}
	return false;
}

static bool FindEquippedByMask(TESObjectREFR* thisObj, UInt32 targetMask, UInt32 targetData, FoundEquipped* foundEquippedFunctor, double& result)
{
	InventoryChanges* containerChanges = GetChanges(thisObj);
	if (!containerChanges)
		return false;
	for (EntryList* n = containerChanges->pListofChanges; n; n = n->GetNext()) {
		ItemChange* entry = n->GetItem();
		// do the fast check first (an object must have extend data to be equipped)
		if (!entry || !EntryExtend(entry) || !EntryType(entry))
			continue;
		// does it match the slot?
		UInt32 slotMask = GetItemSlotMask(EntryType(entry));
		if ((slotMask & targetMask) != targetData)
			continue;
		for (XList* x = EntryExtend(entry); x; x = x->GetNext()) {
			ExtraDataList* extend = x->GetItem();
			if (!extend)
				continue;
			// is it equipped?
			bool isEquipped = extend->GetExtraData(EXTRA_WORN) != NULL;
			// special-case for left ring
			if (!isEquipped)
				isEquipped = (slotMask & (1 << kPart_LeftRing)) && extend->GetExtraData(EXTRA_WORN_LEFT) != NULL;
			if (isEquipped)
				return foundEquippedFunctor->Found(entry, result, extend);
		}
	}
	return false;
}

class feGetObject : public FoundEquipped
{
public:
	feGetObject() {}
	~feGetObject() {}
	virtual bool Found(ItemChange* entryData, double& result, ExtraDataList* extendData) {
		UInt32* refResult = (UInt32*)&result;
		if (entryData) {
			*refResult = EntryType(entryData)->GetFormID();
			return true;
		}
		return false;
	}
};

static bool Cmd_GetEquipmentSlotType_Execute(COMMAND_ARGS)
{
	UInt32	* refResult = (UInt32*)&result;

	*refResult = 0;

	// easy out if we don't have an object
	if(!thisObj) return true;

	UInt32	slotIdx = 0;
	if(!ExtractArgs(PASS_EXTRACT_ARGS, &slotIdx)) return true;
	feGetObject getObject;

	bool bFound = FindEquipped(thisObj, slotIdx, &getObject, result);
	if (IsConsoleMode())
	{
		if (!bFound)
			Console_Print("Nothing equipped in that slot.");
		else
		{
			TESForm* eqObj = LookupFormByID(*refResult);
			if (eqObj)
				Console_Print("GetEquippedObject %d >> %s (%08x)", slotIdx, GetFullName(eqObj), eqObj->GetFormID());
		}
	}
	return true;
}

static bool Cmd_GetEquipmentSlotMask_Execute(COMMAND_ARGS)
{
	UInt32	* refResult = (UInt32*)&result;
	*refResult = 0;

	if(!thisObj) return true;

	UInt32	slotMask = 0;
	UInt32	slotData = 0;

	if(!ExtractArgs(PASS_EXTRACT_ARGS, &slotMask, &slotData)) return true;
	if(!slotData) slotData = slotMask;

	feGetObject	getObject;
	FindEquippedByMask(thisObj, slotMask, slotData, &getObject, result);

	return true;
}

// ---- base values

enum {
	// basic values from 0 - 99
	kVal_Weight = 0,
	kVal_GoldValue,
	kVal_Health,
	kVal_Slot,
	kVal_Charge,
	kVal_QuestItem,
	kVal_Enchantment,
	kVal_Name,
	kVal_Model,
	kVal_Icon,
	kVal_Quality,
	kVal_CurHealth,
	// weapon values from 100 - 149
	kVal_Damage = 100,
	kVal_Reach,
	kVal_Speed,
	kVal_WeaponType,
	kVal_IgnoresResist,
	kVal_WeaponPoison,
	// for armor 150 - 199
	kVal_ArmorRating = 150,
	kVal_ArmorType,
	// for Soul Gems 200-209
	kVal_Soul = 200,
	kVal_SoulCapacity,
	// for ingredients 210 - 219
	kVal_Food = 210,
	// for Alchemy Items 220 - 229
	kVal_Poison = 220,

	// for biped model (clothing and armor) 230-239
	kVal_BipedMale = 230,
	kVal_BipedFemale,
	kVal_GroundMale,
	kVal_GroundFemale,
	kVal_IconMale,
	kVal_IconFemale,
	kVal_Playable,
	// for books
	kVal_BookIsScroll = 250,
	kVal_BookCantBeTaken,
	kVal_BookTeaches,
	kVal_ApparatusType = 260,
	kVal_TimeLeft
};

enum
{
	kBook_IsScroll = 1,
	kBook_CantBeTaken = 1 << 1,
};


static bool BookIsScroll(TESObjectBOOK* book) { return (OBSEAccess::TESObjectBOOK_Data(book).cFlags & kBook_IsScroll) != 0; }
static bool BookCantBeTaken(TESObjectBOOK* book) { return (OBSEAccess::TESObjectBOOK_Data(book).cFlags & kBook_CantBeTaken) != 0; }

static float BookTeaches(TESObjectBOOK* book)
{
	UInt8 teachesSkill = (UInt8)OBSEAccess::TESObjectBOOK_Data(book).eTeaches;
	if (teachesSkill == 255) return -1;
	return (float)(teachesSkill + kActorVal_Armorer);
}

static void BookSetTeaches(TESObjectBOOK* book, UInt32 skill)
{
	char& teachesSkill = OBSEAccess::TESObjectBOOK_Data(book).eTeaches;
	if (skill >= kActorVal_Armorer && skill <= kActorVal_Speechcraft)
		teachesSkill = (char)(skill - kActorVal_Armorer);
	else
		teachesSkill = (char)255;
}

static bool GetWeaponBaseValue(TESForm * type, UInt32 valueType, double& result)
{
	TESObjectWEAP* weapon = dynamic_cast<TESObjectWEAP*>(type);
	TESAmmo* ammo = NULL;
	if (!weapon) {
		ammo = dynamic_cast<TESAmmo*>(type);
		if (!ammo) {
			return false;
		}
	}

	switch (valueType) {
		case kVal_Reach:
		{
			if (weapon) {
					result = weapon->GetData()->fReach;
					return true;
			}
			break;
		}

		case kVal_Speed:
		{
			if (weapon) {
				result = weapon->GetData()->fSpeed;
				return true;
			} else if (ammo) {
				result = AmmoSpeed(ammo);
				return true;
			}
			break;
		}

		case kVal_WeaponType:
		{
			if (weapon) {
				result = (UInt8)weapon->GetData()->eType;
				return true;
			}
		}

		case kVal_IgnoresResist:
		{
			if (weapon) {
				result = weapon->GetData()->cFlags;
				return true;
			} else if (ammo) {
				result = AmmoFlags(ammo);
				return true;
			}
		}
	}
	return false;
}

static bool GetBookValue(TESObjectBOOK* book, UInt32 whichValue, double& result)
{
	if (!book) return true;
	result = 0;

	switch(whichValue) {
		case kVal_BookIsScroll:
			{
				result = BookIsScroll(book) ? 1 : 0;
				break;
			}
		case kVal_BookCantBeTaken:
			{
				result = BookCantBeTaken(book) ? 1 : 0;
				break;
			}
		case kVal_BookTeaches:
			{
				result = BookTeaches(book);
				break;
			}
		default:
			break;
	}
	return true;
}

enum EMode {
	kGet = 0,
	kSet,
	kMod,
	kCompare,
	kCopy,
} ;

static bool GetBaseValue(TESForm * type, UInt32 valueType, double& result)
{
	if (!type) return true;

	result = 0;

	switch(valueType) {
		case kVal_Weight:
		{
			TESWeightForm* weightForm = dynamic_cast<TESWeightForm*>(type);
			if (weightForm) {
				result = weightForm->GetFormWeight();
				return true;
			}
			break;
		}
		case kVal_GoldValue:
		{
			switch (type->GetFormType())
			{
			case kFormType_Ingredient:
				{
					IngredientItem* ingredient = dynamic_cast<IngredientItem*>(type);
					if (ingredient) {
						result = (UInt32)IngredientValue(ingredient);
						return true;
					}
					break;
				}
			case kFormType_AlchemyItem:
				{
					AlchemyItem* alchItem = dynamic_cast<AlchemyItem*>(type);
					if (alchItem) {
						result = AlchemyGetGoldValue(alchItem);
						return true;
					}
					break;
				}
			default:
				TESValueForm* valueForm = dynamic_cast<TESValueForm*>(type);
				if (valueForm) {
					result = (UInt32)OBSEAccess::TESValueForm_iValue(valueForm);
					return true;
				}
			}
			break;
		}
		case kVal_Health:
		{
			TESHealthForm* healthForm = dynamic_cast<TESHealthForm*>(type);
			if (healthForm) {
				result = OBSEAccess::TESHealthForm_iHealth(healthForm);
				return true;
			}
			break;
		}

		case kVal_Slot:
		{
			UInt32 slot = GetItemSlot(type);
			if (slot != kSlot_None) {
				result = slot;
				return true;
			}
			break;
		}

		case kVal_Charge:
		{
			TESEnchantableForm* enchantForm = dynamic_cast<TESEnchantableForm*>(type);
			if (enchantForm) {
				result = enchantForm->GetFormEnchantmentAmount();
				return true;
			}
			break;
		}

		case kVal_QuestItem :
		{
			result = type->GetQuestObject() ? 1 : 0;
			return true;
		}

		case kVal_Enchantment:
		{
			TESEnchantableForm* enchantForm = dynamic_cast<TESEnchantableForm*>(type);
			if (enchantForm) {
				UInt32* refResult = (UInt32*)&result;
				EnchantmentItem* enchantItem = enchantForm->GetFormEnchanting();
				if (!enchantItem) return true;
				*refResult = enchantItem->GetFormID();
				return true;
			}
			break;
		}

		case kVal_Damage:
		{
			TESAttackDamageForm* damageForm = dynamic_cast<TESAttackDamageForm*>(type);
			if (damageForm) {
				result = OBSEAccess::TESAttackDamageForm_sAttackDamage(damageForm);
				return true;
			}
			break;
		}

		case kVal_Reach:
		case kVal_Speed:
		case kVal_WeaponType:
		case kVal_IgnoresResist:
		{
			return GetWeaponBaseValue(type, valueType, result);
		}

		case kVal_ArmorRating:
		{
			TESObjectARMO* armor = dynamic_cast<TESObjectARMO*>(type);
			if (armor) {
				result = OBSEAccess::TESObjectARMO_data(armor).sRating;
				return true;
			}
			break;
		}

		case kVal_ArmorType:
		{
			TESObjectARMO* armor = dynamic_cast<TESObjectARMO*>(type);
			if (armor) {
				result = (BipedFlags(armor) & (1 << kBipedFlag_HeavyArmor)) ? 1 : 0;
				return true;
			}
			break;
		}

		case kVal_Soul:
		{
			TESSoulGem* soulGem = dynamic_cast<TESSoulGem*>(type);
			if (soulGem) {
				result = soulGem->GetSoul();
				return true;
			}
			break;
		}

		case kVal_SoulCapacity:
		{
			TESSoulGem* soulGem = dynamic_cast<TESSoulGem*>(type);
			if (soulGem) {
				result = soulGem->GetSoulCapacity();
				return true;
			}
			break;
		}

		case kVal_Food :
		{
			IngredientItem* ingredient = dynamic_cast<IngredientItem*>(type);
			if (ingredient) {
				result = (IngredientFlags(ingredient) & kAlchFlag_IsFood) ? 1 : 0;
				return true;
			} else {
				AlchemyItem* alchemyItem = dynamic_cast<AlchemyItem*>(type);
				if (alchemyItem) {
					result = (AlchemyFlags(alchemyItem) & kAlchFlag_IsFood) ? 1 : 0;
					return true;
				}
			}
			break;
		}

		case kVal_Playable:
		{
			TESBipedModelForm* biped = dynamic_cast<TESBipedModelForm*>(type);
			if (biped) {
				result = BipedIsPlayable(biped) ? 1 : 0;
				return true;
			}
			break;
		}

		case kVal_Poison :
		{
			AlchemyItem* alchemyItem = dynamic_cast<AlchemyItem*>(type);
			if (alchemyItem) {
				result = AlchemyIsPoison(alchemyItem) ? 1 : 0;
				return true;
			}
			break;
		}

		case kVal_BookIsScroll:
		case kVal_BookCantBeTaken:
		case kVal_BookTeaches:
		{
			TESObjectBOOK* book = dynamic_cast<TESObjectBOOK*>(type);
			if (book) {
				return GetBookValue(book, valueType, result);
			}
			break;
		}

		case kVal_ApparatusType:
			{
				TESObjectAPPA* apparatus = dynamic_cast<TESObjectAPPA*>(type);
				if (apparatus) {
					result = apparatus->GetData()->eType;
					return true;
				}
				break;
			}

		case kVal_Quality:
			{
				TESQualityForm* quality = dynamic_cast<TESQualityForm*>(type);
				if (quality) {
					result = OBSEAccess::TESQualityForm_cQuality(quality);
					return true;
				}
				break;
			}
	}

	return true;
}

static bool GetObjectValue(COMMAND_ARGS, UInt32 valueType)
{
	result = 0;
	TESForm* form = 0;

	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &form);
	form = TryGetREFRParent(form);
	if (!form) {
		if (!thisObj) return true;
		form = ((TESForm*)thisObj->GetObjectReference());
	}

	GetBaseValue(form, valueType, result);
	return true;
}

static bool Cmd_GetObjectValue_Execute(COMMAND_ARGS)
{
	result = 0;

	TESForm* form = 0;
	UInt32	valueType = 0;

	ExtractArgs(PASS_EXTRACT_ARGS, &valueType, &form);
	if (!form) {
		if (!thisObj) return true;
		form = ((TESForm*)thisObj->GetObjectReference());
	}

	GetBaseValue(form, valueType, result);

	return true;
}

static bool Cmd_GetBaseObject_Execute(COMMAND_ARGS)
{
	UInt32	* refResult = (UInt32*)&result;
	*refResult = 0;

	if(!thisObj || !((TESForm*)thisObj->GetObjectReference())) return true;

	*refResult = ((TESForm*)thisObj->GetObjectReference())->GetFormID();
	if (IsConsoleMode())
		Console_Print("GetBaseObject >> %08x", *refResult);

	return true;
}

static bool Cmd_GetType_Execute(COMMAND_ARGS)
{
	result= 0;
	TESForm* form = 0;

	if(!ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &form)) return true;
	form = TryGetREFRParent(form);
	if (!form) {
		if (!thisObj) return true;
		form = ((TESForm*)thisObj->GetObjectReference());
	}

	result = form->GetFormType();

	return true;
}

// ---- current values (extra data of a reference or inventory stack)

static bool GetCurrentValue(ExtraDataList& extraList, UInt32 whichValue, double& result)
{
	UInt8 extraType = 0;	// set the extra type based on the value requested
	switch (whichValue) {
		case kVal_Health:
		case kVal_CurHealth:
			extraType = EXTRA_HEALTH;
			break;
		case kVal_Charge:
			extraType = EXTRA_CHARGE;
			break;
		case kVal_WeaponPoison:
			extraType = EXTRA_POISON;
			break;
		case kVal_Soul:
			extraType = EXTRA_SOUL;
			break;
		case kVal_TimeLeft:
			extraType = EXTRA_TIMELEFT;
			break;
	}

	if (extraType != 0) {
		// now we need to see if there is an extra value form of the correct type
		BSExtraData* extraData = extraList.GetExtraData(extraType);
		if (extraData) {
			switch(whichValue) {
				case kVal_Health:
				case kVal_CurHealth:
					result = ((ExtraHealth*)extraData)->fHealth;
					return true;
				case kVal_Charge:
					result = ((ExtraCharge*)extraData)->fCharge;
					return true;
				case kVal_WeaponPoison:
				{
					ExtraPoison* xPoison = (ExtraPoison*)extraData;
					UInt32* refResult = (UInt32*)&result;
					*refResult = xPoison->pPoison ? xPoison->pPoison->GetFormID() : 0;
					return true;
				}
				case kVal_Soul:
					result = (UInt8)((ExtraSoul*)extraData)->cSoul;
					return true;
				case kVal_TimeLeft:
					result = ((ExtraTimeLeft*)extraData)->fTime;
					return true;
				default:
					break;
			}
		}
	}
	return false;
}

static bool GetCurrentValue_Execute(COMMAND_ARGS, UInt32 whichValue)
{
	result = 0;
	if (!thisObj) return true;
	ExtraDataList& extraList = *thisObj->GetExtra();
	if (GetCurrentValue(extraList, whichValue, result)) {
		return true;
	} else {
		return GetBaseValue(((TESForm*)thisObj->GetObjectReference()), whichValue, result);
	}
}

static bool Cmd_GetCurrentValue_Execute(COMMAND_ARGS)
{
	result = 0;

	// easy out if we don't have an object
	if(!thisObj) return true;

	UInt32 valueType = 0;
	if(!ExtractArgs(PASS_EXTRACT_ARGS, &valueType)) return true;
	return GetCurrentValue_Execute(PASS_COMMAND_ARGS, valueType);
}

static bool Cmd_GetCurrentHealth_Execute(COMMAND_ARGS)
{
	return GetCurrentValue_Execute(PASS_COMMAND_ARGS, kVal_Health);
}

static bool Cmd_GetCurrentCharge_Execute(COMMAND_ARGS)
{
	return GetCurrentValue_Execute(PASS_COMMAND_ARGS, kVal_Charge);
}

static bool Cmd_GetCurrentSoulLevel_Execute(COMMAND_ARGS)
{
	return GetCurrentValue_Execute(PASS_COMMAND_ARGS, kVal_Soul);
}

class feGetCurrentValue : public FoundEquipped
{
	UInt32 m_valueType;
public:
	feGetCurrentValue(UInt32 valueType) : m_valueType(valueType) {}
	~feGetCurrentValue() {}
	bool Found(ItemChange* entryData, double& result, ExtraDataList* extendData) {
		if (extendData) {
			if (GetCurrentValue(*extendData, m_valueType, result)) {
				return true;
			} else {
				return GetBaseValue(EntryType(entryData), m_valueType, result);
			}
		}
		return false;
	}
};

static bool GetEquippedCurrentValue_Execute(COMMAND_ARGS, UInt32 valueType)
{
	result = 0;

	// easy out if we don't have an object
	if(!thisObj) return true;

	UInt32 slotIdx = 0;
	if(!ExtractArgs(PASS_EXTRACT_ARGS, &slotIdx)) return true;

	feGetCurrentValue getCurrentValue(valueType);
	FindEquipped(thisObj, slotIdx, &getCurrentValue, result);
	return true;
}

static bool Cmd_GetEquippedCurrentValue_Execute(COMMAND_ARGS)
{
	result = 0;

	// easy out if we don't have an object
	if (!thisObj) return true;

	UInt32 valueType = 0;
	UInt32 slotIdx = 0;
	if(!ExtractArgs(PASS_EXTRACT_ARGS, &valueType, &slotIdx)) return true;

	feGetCurrentValue getCurrentValue(valueType);
	FindEquipped(thisObj, slotIdx, &getCurrentValue, result);
	return true;
}

class feGetBaseValue : public FoundEquipped
{
	UInt32 m_valueType;
public:
	feGetBaseValue(UInt32 valueType) : m_valueType(valueType) {}
	~feGetBaseValue() {}
	bool Found(ItemChange* entryData, double& result, ExtraDataList* extendData) {
		if (entryData) {
			return GetBaseValue(EntryType(entryData), m_valueType, result);
		}
		return false;
	}
};

static bool Cmd_GetEquippedObjectValue_Execute(COMMAND_ARGS)
{
	result = 0;

	// easy out if we don't have an object
	if(!thisObj) return true;

	UInt32 valueType = 0;
	UInt32 slotIdx = 0;
	if(!ExtractArgs(PASS_EXTRACT_ARGS, &valueType, &slotIdx)) return true;

	feGetBaseValue getBaseValue(valueType);
	FindEquipped(thisObj, slotIdx, &getBaseValue, result);
	return true;
}

// ---- changing values

static const bool bModT = true;
static const bool bModF = false;

class ChangeValueState
{
public:
	enum EValType {
		eInteger = 0,
		eFloat,
		eBool,
		eMagicItem,
		eString,
		eEffectSetting,
	};

	ChangeValueState(UInt32 whichVal, bool bForMod) :
		m_whichVal(whichVal), m_valType(ValTypeForVal(m_whichVal)), m_floatVal(0), m_intVal(0),
		m_magicItem(NULL), m_effectSetting(NULL), m_bForMod(bForMod) {
			memset(m_stringVal, 0, 256);
		}

	~ChangeValueState() {
	}

	static EValType ValTypeForVal(UInt32 whichVal) {
		switch(whichVal) {
			case kVal_Weight:
			case kVal_Reach:
			case kVal_Speed:
			case kVal_Quality:
				return eFloat;

			case kVal_GoldValue:
			case kVal_Health:
			case kVal_Slot:
			case kVal_Charge:
			case kVal_Damage:
			case kVal_WeaponType:
			case kVal_ArmorRating:
			case kVal_ArmorType:
			case kVal_Soul:
			case kVal_SoulCapacity:
			case kVal_ApparatusType:
			case kVal_BookTeaches:
				return eInteger;

			case kVal_QuestItem:
			case kVal_IgnoresResist:
			case kVal_Food:
			case kVal_Poison:
			case kVal_BookIsScroll:
			case kVal_Playable:
				return eBool;

			case kVal_Enchantment:
				return eMagicItem;

			case kVal_Name:
				return eString;

			default:
				return eFloat;
		}
	}

	UInt32 WhichValue() { return m_whichVal; }
	EValType ValueType() { return m_valType; }

	EValType UseValueType() {
		if (m_valType == eInteger && m_bForMod) {
			return eFloat;
		} else {
			return m_valType;
		}
	}

	float* FloatPtr() { return &m_floatVal; }
	UInt32* UInt32Ptr() { return &m_intVal; }
	MagicItem** MagicItemPtr() { return &m_magicItem; }
	char* StringPtr() { return m_stringVal; }

	float FloatVal() const { return m_floatVal; }
	UInt32 UInt32Val() const { return m_intVal; }
	bool BoolVal() const { return m_intVal != 0; }
	MagicItem* MagicItemVal() const { return m_magicItem; }
	const char* StringVal() const { return m_stringVal; }
	EffectSetting* EffectSettingVal() const { return m_effectSetting; }

	bool ForMod() const { return m_bForMod; }

private:
	char	m_stringVal[256];
	UInt32 m_whichVal;
	EValType m_valType;
	float	m_floatVal;
	UInt32	m_intVal;
	MagicItem* m_magicItem = NULL;
	EffectSetting* m_effectSetting = NULL;
	bool m_bForMod;
};

static bool ChangeWeaponBaseValue(TESForm* form, ChangeValueState& state, double& result)
{
	if (!form) return false;
	result = 0;
	TESObjectWEAP* weapon = dynamic_cast<TESObjectWEAP*>(form);
	TESAmmo* ammo = NULL;
	if (!weapon) {
		ammo = dynamic_cast<TESAmmo*>(form);
		if (!ammo) {
			return false;
		}
	}

	bool bMod = state.ForMod();
	UInt32 intVal = 0;
	float floatVal = 0.0;
	bool bVal = false;

	switch(state.UseValueType()) {
		case ChangeValueState::eInteger:
			intVal = state.UInt32Val();
			break;
		case ChangeValueState::eFloat:
			floatVal = state.FloatVal();
			break;
		case ChangeValueState::eBool:
			bVal = state.BoolVal();
			break;
		case ChangeValueState::eMagicItem:
		case ChangeValueState::eString:
			break;
		default:
			return false;
	}

	switch (state.WhichValue()) {
		case kVal_Reach:
		{
			if (weapon) {
				float& reach = weapon->GetData()->fReach;
				reach = SafeChangeFloat(reach, floatVal, bMod, false);
				return true;
			}
			break;
		}

		case kVal_Speed:
		{
			float& speedToSet = (weapon) ? weapon->GetData()->fSpeed : AmmoSpeed(ammo);
			speedToSet = SafeChangeFloat(speedToSet, floatVal, bMod, false);
			return true;
		}

		case kVal_IgnoresResist:
		{
			UInt8& ignoreResistToSet = (weapon) ? weapon->GetData()->cFlags : AmmoFlags(ammo);
			ignoreResistToSet = (bVal) ? 1 : 0;
			return true;
		}

		case kVal_WeaponType:
		{
			if (weapon) {
				weapon->GetData()->eType = (char)intVal;
				return true;
			}
			break;
		}

		default:
			return false;
	}
	return false;
}

static bool ChangeObjectBaseValue(TESForm* form, ChangeValueState& state, double& result)
{
	if (!form) return false;

	result = 0;

	bool bMod = state.ForMod();
	UInt32 intVal = 0;
	float floatVal = 0.0;
	bool bVal = false;
	MagicItem* magicItem = NULL;
	const char* string = NULL;

	switch(state.UseValueType()) {
		case ChangeValueState::eInteger:
			intVal = state.UInt32Val();
			break;
		case ChangeValueState::eFloat:
			floatVal = state.FloatVal();
			break;
		case ChangeValueState::eBool:
			bVal = state.BoolVal();
			break;
		case ChangeValueState::eMagicItem:
			magicItem = state.MagicItemVal();
			break;
		case ChangeValueState::eString:
			string = state.StringVal();
			break;
		default:
			return false;
	}

	UInt32 whichValue = state.WhichValue();

	switch(whichValue) {
		case kVal_Weight:
			{
				TESWeightForm* weightForm = dynamic_cast<TESWeightForm*>(form);
				if (weightForm) {
					weightForm->SetFormWeight(SafeChangeFloat(weightForm->GetFormWeight(), floatVal, bMod, false));
					return true;
				}
				break;
			}
		case kVal_GoldValue:
			{
				switch (form->GetFormType())
				{
				case kFormType_Ingredient:
					{
						IngredientItem* ingredient = dynamic_cast<IngredientItem*>(form);
						if (ingredient) {
							SInt32& value = IngredientValue(ingredient);
							value = (bMod) ? SafeModUInt32(value, floatVal) : intVal;
							form->AddChange(TESValueForm::kModified_GoldValue);
							return true;
						}
						break;
					}
				case kFormType_AlchemyItem:
					{
						AlchemyItem* alchItem = dynamic_cast<AlchemyItem*>(form);
						if (alchItem) {
							AlchemySetGoldValue(alchItem, (bMod) ? SafeModUInt32((UInt32)AlchemyGetGoldValue(alchItem), floatVal) : intVal);
							form->AddChange(TESValueForm::kModified_GoldValue);
							return true;
						}
						break;
					}
				default:
					TESValueForm* valueForm = dynamic_cast<TESValueForm*>(form);
					if (valueForm) {
						UInt32& value = OBSEAccess::TESValueForm_iValue(valueForm);
						value = (bMod) ? SafeModUInt32(value, floatVal) : intVal;
						form->AddChange(TESValueForm::kModified_GoldValue);
						return true;
					}
					break;
				}
			}
		case kVal_Health:
			{
				TESHealthForm* healthForm = dynamic_cast<TESHealthForm*>(form);
				if (healthForm) {
					UInt32& health = OBSEAccess::TESHealthForm_iHealth(healthForm);
					health = (bMod) ? SafeModUInt32(health, floatVal) : intVal;
					return true;
				}
				break;
			}
		case kVal_Slot:
			{
				TESBipedModelForm* bipedForm = dynamic_cast<TESBipedModelForm*>(form);
				if (bipedForm) {
					BipedSetSlot(bipedForm, intVal);
				}
				break;
			}
		case kVal_Charge:
		{
			TESEnchantableForm* enchantForm = dynamic_cast<TESEnchantableForm*>(form);
			if (enchantForm) {
				UInt16& charge = OBSEAccess::TESEnchantableForm_iAmountofEnchantment(enchantForm);
				charge = (UInt16)((bMod) ? SafeModUInt32(charge, floatVal) : intVal);
				return true;
			}
			break;
		}

		case kVal_QuestItem :
		{
			form->SetQuestObject(bVal);
			return true;
		}

		case kVal_Enchantment:
		{
			EnchantmentItem* enchantItem = NULL;
			if (magicItem) {
				enchantItem = dynamic_cast<EnchantmentItem*>(magicItem);
			}

			TESEnchantableForm* enchantForm = dynamic_cast<TESEnchantableForm*>(form);

			if (enchantForm) {
				EnchantmentItem* oldItem = enchantForm->GetFormEnchanting();

				if (state.ForMod()) {
					// the bForMod is a remove call
					enchantForm->SetFormEnchanting(NULL);
				} else if (enchantItem && EnchantmentMatchesType(enchantItem, form)) {
					enchantForm->SetFormEnchanting(enchantItem);
				}
				if (oldItem) {
					UInt32* refResult = (UInt32*)&result;
					*refResult = oldItem->GetFormID();
				}
				return true;
			}
			break;
		}

		case kVal_Damage:
		{
			TESAttackDamageForm* damageForm = dynamic_cast<TESAttackDamageForm*>(form);
			if (damageForm) {
				UInt16& damage = OBSEAccess::TESAttackDamageForm_sAttackDamage(damageForm);
				damage = (UInt16)((bMod) ? SafeModUInt32(damage, floatVal) : intVal);
				return true;
			}
			break;
		}

		case kVal_Reach:
		case kVal_Speed:
		case kVal_WeaponType:
		case kVal_IgnoresResist:
		{
			return ChangeWeaponBaseValue(form, state, result);
		}

		case kVal_ArmorRating:
		{
			TESObjectARMO* armor = dynamic_cast<TESObjectARMO*>(form);
			if (armor) {
				UInt16& rating = OBSEAccess::TESObjectARMO_data(armor).sRating;
				rating = (UInt16)((bMod) ? SafeModUInt32(rating, floatVal) : intVal);
				return true;
			}
			break;
		}

		case kVal_ArmorType:
		{
			TESObjectARMO* armor = dynamic_cast<TESObjectARMO*>(form);
			if (armor) {
				SetFlagBit(BipedFlags(armor), 1 << kBipedFlag_HeavyArmor, intVal != 0);
				return true;
			}
			break;
		}
		case kVal_Soul:
		{
			TESSoulGem* soulGem = dynamic_cast<TESSoulGem*>(form);
			if (soulGem && intVal <= SOUL_GRAND) {
				soulGem->SetSoul((SOUL_LEVEL)intVal);
				return true;
			}
			break;
		}

		case kVal_SoulCapacity:
		{
			TESSoulGem* soulGem = dynamic_cast<TESSoulGem*>(form);
			if (soulGem && intVal <= SOUL_GRAND) {
				soulGem->SetSoulCapacity((SOUL_LEVEL)intVal);
				return true;
			}
			break;
		}
		case kVal_Food :
		{
			IngredientItem* ingredient = dynamic_cast<IngredientItem*>(form);
			if (ingredient) {
				SetFlagBit(IngredientFlags(ingredient), kAlchFlag_IsFood, bVal);
				return true;
			} else {
				AlchemyItem* alchemyItem = dynamic_cast<AlchemyItem*>(form);
				if (alchemyItem) {
					SetFlagBit(AlchemyFlags(alchemyItem), kAlchFlag_IsFood, bVal);
					return true;
				}
			}
			break;
		}

		case kVal_Playable:
		{
			TESBipedModelForm* biped = dynamic_cast<TESBipedModelForm*>(form);
			if (biped) {
				BipedSetPlayable(biped, bVal);
				return true;
			}
			break;
		}

		case kVal_Name:
		{
			TESFullName* name = dynamic_cast<TESFullName*>(form);
			if (name) {
				name->SetFullName(string);
				return true;
			}
			break;
		}

		case kVal_BookIsScroll:
		{
			TESObjectBOOK* book = dynamic_cast<TESObjectBOOK*>(form);
			if (book) {
				SetFlagBit(OBSEAccess::TESObjectBOOK_Data(book).cFlags, kBook_IsScroll, bVal);
				return true;
			}
			break;
		}

		case kVal_BookCantBeTaken:
		{
			TESObjectBOOK* book = dynamic_cast<TESObjectBOOK*>(form);
			if (book) {
				SetFlagBit(OBSEAccess::TESObjectBOOK_Data(book).cFlags, kBook_CantBeTaken, bVal);
				return true;
			}
			break;
		}

		case kVal_BookTeaches:
		{
			TESObjectBOOK* book = dynamic_cast<TESObjectBOOK*>(form);
			if (book) {
				BookSetTeaches(book, intVal);
				return true;
			}
			break;
		}

		case kVal_Quality:
		{
			TESQualityForm* quality = dynamic_cast<TESQualityForm*>(form);
			if (quality) {
				float& q = OBSEAccess::TESQualityForm_cQuality(quality);
				q = SafeChangeFloat(q, floatVal, bMod, false);
				return true;
			}
			break;
		}

		case kVal_ApparatusType:
			{
				TESObjectAPPA* apparatus = dynamic_cast<TESObjectAPPA*>(form);
				if (apparatus && intVal <= 3) {	// retort
					apparatus->GetData()->eType = (UInt8)intVal;
					return true;
				}
				break;
			}
		case kVal_Poison:
		default:
			return false;
	}
	return false;
}

static bool ChangeCurrentHealth(TESForm* baseForm, ExtraDataList* baseExtraList, ChangeValueState& state, double& result)
{
	result = 0;
	if (!baseForm || !baseExtraList) return false;
	UInt32 whichVal = state.WhichValue();
	if (!(whichVal == kVal_Health || whichVal == kVal_CurHealth)) return false;

	TESHealthForm* healthForm = dynamic_cast<TESHealthForm*>(baseForm);
	if (healthForm) {
		// see if there is a current override
		ExtraHealth* xHealth = (ExtraHealth*)baseExtraList->GetExtraData(EXTRA_HEALTH);

		float baseHealth = (float)OBSEAccess::TESHealthForm_iHealth(healthForm);
		float nuHealthVal = 0;
		if (state.ForMod()) {
			float modBaseHealth = (xHealth) ? xHealth->fHealth : baseHealth;
			nuHealthVal = SafeChangeFloat(modBaseHealth, state.FloatVal(), true, false);
		} else if (whichVal == kVal_CurHealth) {
			nuHealthVal = state.FloatVal();
		} else {
			nuHealthVal = (float)state.UInt32Val();
		}

		if (nuHealthVal == baseHealth) {
			// putting back to base health
			if (xHealth)
				baseExtraList->RemoveExtra(xHealth, true);
		} else if (xHealth) {
			xHealth->fHealth = nuHealthVal;
		} else {
			baseExtraList->AddExtra(new ExtraHealth(nuHealthVal));
		}
	}
	return true;
}

static bool ChangeCurrentCharge(TESForm* baseForm, ExtraDataList* baseExtraList, ChangeValueState& state, double& result)
{
	result = 0;
	if (!baseForm || !baseExtraList) return false;
	if (state.WhichValue() != kVal_Charge) return false;

	TESEnchantableForm* enchantable = dynamic_cast<TESEnchantableForm*>(baseForm);
	if (enchantable) {
		// see if there is a current override
		ExtraCharge* xCharge = (ExtraCharge*)baseExtraList->GetExtraData(EXTRA_CHARGE);

		float baseCharge = enchantable->GetFormEnchantmentAmount();
		float nuChargeVal = 0;
		if (state.ForMod()) {
			float modBaseCharge = (xCharge) ? xCharge->fCharge : baseCharge;
			nuChargeVal = SafeChangeFloat(modBaseCharge, state.FloatVal(), true, false);
		} else {
			nuChargeVal = (float)state.UInt32Val();
		}

		if (nuChargeVal == baseCharge) {
			// fully charged
			if (xCharge)
				baseExtraList->RemoveExtra(xCharge, true);
		} else if (xCharge) {
			xCharge->fCharge = nuChargeVal;
		} else {
			baseExtraList->AddExtra(new ExtraCharge(nuChargeVal));
		}
	}
	return true;
}

static bool ChangeCurrentPoison(TESForm* baseForm, ExtraDataList* baseExtraList, ChangeValueState& state, double& result)
{
	result = 0;
	if (!baseForm || !baseExtraList) return false;
	if (state.WhichValue() != kVal_WeaponPoison) return false;

	TESObjectWEAP* weapon = dynamic_cast<TESObjectWEAP*>(baseForm);
	if (weapon) {
		// see if there is a current override
		ExtraPoison* xPoison = (ExtraPoison*)baseExtraList->GetExtraData(EXTRA_POISON);
		AlchemyItem* oldPoison = (xPoison) ? xPoison->pPoison : NULL;
		AlchemyItem* nuPoison = dynamic_cast<AlchemyItem*>(state.MagicItemVal());

		if (state.ForMod()) {
			// we need to remove the poison
			if (xPoison)
				baseExtraList->RemoveExtra(xPoison, true);
		} else if (nuPoison) {
			if (xPoison)
				xPoison->pPoison = nuPoison;
			else
				baseExtraList->AddExtra(new ExtraPoison(nuPoison));
		}
		if (oldPoison) {
			UInt32* refResult = (UInt32*)&result;
			*refResult = oldPoison->GetFormID();
		}
	}
	return true;
}

static bool Cmd_SetCurrentHealth_Execute(COMMAND_ARGS)
{
	result = 0;

	// easy out if we don't have an object
	if(!thisObj) return true;

	float value = 0;
	if(!ExtractArgs(PASS_EXTRACT_ARGS, &value)) return true;

	ChangeValueState state(kVal_CurHealth, bModF);
	*state.FloatPtr() = value;
	return ChangeCurrentHealth(((TESForm*)thisObj->GetObjectReference()), thisObj->GetExtra(), state, result);
}

static bool Cmd_SetCurrentSoulLevel_Execute(COMMAND_ARGS)
{
	result = 0;
	if (!thisObj) return true;
	TESSoulGem* soulGem = dynamic_cast<TESSoulGem*>((TESForm*)thisObj->GetObjectReference());
	// this needs to be a soul gem and to be a soul gem type without a soul normally in it
	if (!soulGem || soulGem->GetSoul() != 0) return true;

	UInt32 soulLevel = 0;
	if (!ExtractArgs(PASS_EXTRACT_ARGS, &soulLevel)) return true;
	if (soulLevel > SOUL_GRAND) return true;
	if (soulLevel > (UInt32)soulGem->GetSoulCapacity()) soulLevel = soulGem->GetSoulCapacity();

	ExtraSoul* xSoul = (ExtraSoul*)thisObj->GetExtra()->GetExtraData(EXTRA_SOUL);

	if (xSoul) {
		xSoul->cSoul = (char)soulLevel;
	} else if (soulLevel != 0) {
		// need to add a new ExtraSoul
		thisObj->GetExtra()->AddExtra(new ExtraSoul((SOUL_LEVEL)soulLevel));
	}
	return true;
}

static bool ChangeObjectValue_Execute(COMMAND_ARGS, ChangeValueState& state)
{
	result = 0;
	TESForm* form = NULL;

	switch(state.UseValueType()) {
		case ChangeValueState::eFloat:
			ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, state.FloatPtr(), &form);
			break;
		case ChangeValueState::eInteger:
		case ChangeValueState::eBool:
			ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, state.UInt32Ptr(), &form);
			break;

		case ChangeValueState::eMagicItem:
			ExtractArgs(PASS_EXTRACT_ARGS, state.MagicItemPtr(), &form);
			break;
		case ChangeValueState::eString:
			ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, state.StringPtr(), &form);
			break;
		default:
			return true;
	}

	form = TryGetREFRParent(form);
	if (!form) {
		if (!thisObj) return true;
		form = ((TESForm*)thisObj->GetObjectReference());
	}

	ChangeObjectBaseValue(form, state, result);
	return true;
}

class feChangeCurrentValue : public FoundEquipped
{
	ChangeValueState& m_cvs;
public:
	feChangeCurrentValue(ChangeValueState& cvs) : m_cvs(cvs) {}
	bool Found(ItemChange* entryData, double& result, ExtraDataList* extendData) {
		switch(m_cvs.WhichValue()) {
			case kVal_Health:
			case kVal_CurHealth:
				return ChangeCurrentHealth(EntryType(entryData), extendData, m_cvs, result);
			case kVal_Charge:
				return ChangeCurrentCharge(EntryType(entryData), extendData, m_cvs, result);
			case kVal_WeaponPoison:
				return ChangeCurrentPoison(EntryType(entryData), extendData, m_cvs, result);
			default:
				return false;
		}
	}
};

static bool ChangeEquippedCurrentValue_Execute(COMMAND_ARGS, ChangeValueState& state)
{
	result = 0;

	UInt32 slotIdx = 0;
	bool bArgsExtracted = false;

	switch(state.UseValueType()) {
		case ChangeValueState::eFloat:
			bArgsExtracted = ExtractArgs(PASS_EXTRACT_ARGS, state.FloatPtr(), &slotIdx);
			break;
		case ChangeValueState::eInteger:
		case ChangeValueState::eBool:
			bArgsExtracted = ExtractArgs(PASS_EXTRACT_ARGS, state.UInt32Ptr(), &slotIdx);
			break;

		case ChangeValueState::eMagicItem:
			bArgsExtracted = ExtractArgs(PASS_EXTRACT_ARGS, state.MagicItemPtr(), &slotIdx);
			break;
		case ChangeValueState::eString:
			bArgsExtracted = ExtractArgs(PASS_EXTRACT_ARGS, state.StringPtr(), &slotIdx);
			break;
		default:
			return true;
	}

	if (!thisObj || !bArgsExtracted) return true;

	feChangeCurrentValue changeCurrentVal(state);
	FindEquipped(thisObj, slotIdx, &changeCurrentVal, result);
	return true;
}

// Weight
static bool Cmd_GetWeight_Execute(COMMAND_ARGS)
{
	return GetObjectValue(PASS_COMMAND_ARGS, kVal_Weight);
}

static bool Cmd_SetWeight_Execute(COMMAND_ARGS)
{
	ChangeValueState state(kVal_Weight, bModF);
	return ChangeObjectValue_Execute(PASS_COMMAND_ARGS, state);
}

static bool Cmd_ModWeight_Execute(COMMAND_ARGS)
{
	ChangeValueState state(kVal_Weight, bModT);
	return ChangeObjectValue_Execute(PASS_COMMAND_ARGS, state);
}

// Gold Value
static bool Cmd_GetGoldValue_Execute(COMMAND_ARGS)
{
	return GetObjectValue(PASS_COMMAND_ARGS, kVal_GoldValue);
}

static bool Cmd_SetGoldValue_Execute(COMMAND_ARGS)
{
	ChangeValueState state(kVal_GoldValue, bModF);
	return ChangeObjectValue_Execute(PASS_COMMAND_ARGS, state);
}

static bool Cmd_ModGoldValue_Execute(COMMAND_ARGS)
{
	ChangeValueState state(kVal_GoldValue, bModT);
	return ChangeObjectValue_Execute(PASS_COMMAND_ARGS, state);
}

// Health
static bool Cmd_GetObjectHealth_Execute(COMMAND_ARGS)
{
	return GetObjectValue(PASS_COMMAND_ARGS, kVal_Health);
}

static bool Cmd_SetObjectHealth_Execute(COMMAND_ARGS)
{
	ChangeValueState state(kVal_Health, bModF);
	return ChangeObjectValue_Execute(PASS_COMMAND_ARGS, state);
}

static bool Cmd_ModObjectHealth_Execute(COMMAND_ARGS)
{
	ChangeValueState state(kVal_Health, bModT);
	return ChangeObjectValue_Execute(PASS_COMMAND_ARGS, state);
}

// Equipment Slot
static bool Cmd_GetEquipmentSlot_Execute(COMMAND_ARGS)
{
	return GetObjectValue(PASS_COMMAND_ARGS, kVal_Slot);
}

static bool Cmd_SetEquipmentSlot_Execute(COMMAND_ARGS)
{
	ChangeValueState state(kVal_Slot, bModF);
	return ChangeObjectValue_Execute(PASS_COMMAND_ARGS, state);
}

// EnchantmentCharge
static bool Cmd_GetObjectCharge_Execute(COMMAND_ARGS)
{
	return GetObjectValue(PASS_COMMAND_ARGS, kVal_Charge);
}

static bool Cmd_SetObjectCharge_Execute(COMMAND_ARGS)
{
	ChangeValueState state(kVal_Charge, bModF);
	return ChangeObjectValue_Execute(PASS_COMMAND_ARGS, state);
}

static bool Cmd_ModObjectCharge_Execute(COMMAND_ARGS)
{
	ChangeValueState state(kVal_Charge, bModT);
	return ChangeObjectValue_Execute(PASS_COMMAND_ARGS, state);
}

// QuestItem
static bool Cmd_IsQuestItem_Execute(COMMAND_ARGS)
{
	return GetObjectValue(PASS_COMMAND_ARGS, kVal_QuestItem);
}

static bool Cmd_SetQuestItem_Execute(COMMAND_ARGS)
{
	ChangeValueState state(kVal_QuestItem, bModF);
	return ChangeObjectValue_Execute(PASS_COMMAND_ARGS, state);
}

// Enchantment
static bool Cmd_GetEnchantment_Execute(COMMAND_ARGS)
{
	return GetObjectValue(PASS_COMMAND_ARGS, kVal_Enchantment);
}

static bool Cmd_RemoveEnchantment_Execute(COMMAND_ARGS)
{
	TESForm* form = NULL;
	ExtractArgs(PASS_EXTRACT_ARGS, &form);
	if (!form) {
		if (!thisObj) return true;
		form = ((TESForm*)thisObj->GetObjectReference());
	}

	ChangeValueState state(kVal_Enchantment, bModT);
	bool bChanged = ChangeObjectBaseValue(form, state, result);
	return true;
}

static bool Cmd_SetEnchantment_Execute(COMMAND_ARGS)
{
	ChangeValueState state(kVal_Enchantment, bModF);
	return ChangeObjectValue_Execute(PASS_COMMAND_ARGS, state);
}

// AttackDamage
static bool Cmd_GetAttackDamage_Execute(COMMAND_ARGS)
{
	return GetObjectValue(PASS_COMMAND_ARGS, kVal_Damage);
}

static bool Cmd_SetAttackDamage_Execute(COMMAND_ARGS)
{
	ChangeValueState state(kVal_Damage, bModF);
	return ChangeObjectValue_Execute(PASS_COMMAND_ARGS, state);
}

static bool Cmd_ModAttackDamage_Execute(COMMAND_ARGS)
{
	ChangeValueState state(kVal_Damage, bModT);
	return ChangeObjectValue_Execute(PASS_COMMAND_ARGS, state);
}

// WeaponReach
static bool Cmd_GetWeaponReach_Execute(COMMAND_ARGS)
{
	return GetObjectValue(PASS_COMMAND_ARGS, kVal_Reach);
}

static bool Cmd_SetWeaponReach_Execute(COMMAND_ARGS)
{
	ChangeValueState state(kVal_Reach, bModF);
	return ChangeObjectValue_Execute(PASS_COMMAND_ARGS, state);
}

static bool Cmd_ModWeaponReach_Execute(COMMAND_ARGS)
{
	ChangeValueState state(kVal_Reach, bModT);
	return ChangeObjectValue_Execute(PASS_COMMAND_ARGS, state);
}

// WeaponSpeed
static bool Cmd_GetWeaponSpeed_Execute(COMMAND_ARGS)
{
	return GetObjectValue(PASS_COMMAND_ARGS, kVal_Speed);
}

static bool Cmd_SetWeaponSpeed_Execute(COMMAND_ARGS)
{
	ChangeValueState state(kVal_Speed, bModF);
	return ChangeObjectValue_Execute(PASS_COMMAND_ARGS, state);
}

static bool Cmd_ModWeaponSpeed_Execute(COMMAND_ARGS)
{
	ChangeValueState state(kVal_Speed, bModT);
	return ChangeObjectValue_Execute(PASS_COMMAND_ARGS, state);
}

// WeaponType
static bool Cmd_GetWeaponType_Execute(COMMAND_ARGS)
{
	return GetObjectValue(PASS_COMMAND_ARGS, kVal_WeaponType);
}

static bool Cmd_SetWeaponType_Execute(COMMAND_ARGS)
{
	ChangeValueState state(kVal_WeaponType, bModF);
	return ChangeObjectValue_Execute(PASS_COMMAND_ARGS, state);
}

// IgnoresResistance
static bool Cmd_GetIgnoresResistance_Execute(COMMAND_ARGS)
{
	return GetObjectValue(PASS_COMMAND_ARGS, kVal_IgnoresResist);
}

static bool Cmd_SetIgnoresResistance_Execute(COMMAND_ARGS)
{
	ChangeValueState state(kVal_IgnoresResist, bModF);
	return ChangeObjectValue_Execute(PASS_COMMAND_ARGS, state);
}

// ArmorRating
static bool Cmd_GetArmorAR_Execute(COMMAND_ARGS)
{
	return GetObjectValue(PASS_COMMAND_ARGS, kVal_ArmorRating);
}

static bool Cmd_SetArmorAR_Execute(COMMAND_ARGS)
{
	ChangeValueState state(kVal_ArmorRating, bModF);
	return ChangeObjectValue_Execute(PASS_COMMAND_ARGS, state);
}

static bool Cmd_ModArmorAR_Execute(COMMAND_ARGS)
{
	ChangeValueState state(kVal_ArmorRating, bModT);
	return ChangeObjectValue_Execute(PASS_COMMAND_ARGS, state);
}

// ArmorType
static bool Cmd_GetArmorType_Execute(COMMAND_ARGS)
{
	return GetObjectValue(PASS_COMMAND_ARGS, kVal_ArmorType);
}

static bool Cmd_SetArmorType_Execute(COMMAND_ARGS)
{
	ChangeValueState state(kVal_ArmorType, bModF);
	return ChangeObjectValue_Execute(PASS_COMMAND_ARGS, state);
}

// SoulLevel
static bool Cmd_GetSoulLevel_Execute(COMMAND_ARGS)
{
	return GetObjectValue(PASS_COMMAND_ARGS, kVal_Soul);
}

static bool Cmd_SetSoulLevel_Execute(COMMAND_ARGS)
{
	ChangeValueState state(kVal_Soul, bModF);
	return ChangeObjectValue_Execute(PASS_COMMAND_ARGS, state);
}

// SoulGemCapacity
static bool Cmd_GetSoulGemCapacity_Execute(COMMAND_ARGS)
{
	return GetObjectValue(PASS_COMMAND_ARGS, kVal_SoulCapacity);
}

static bool Cmd_SetSoulGemCapacity_Execute(COMMAND_ARGS)
{
	ChangeValueState state(kVal_SoulCapacity, bModF);
	return ChangeObjectValue_Execute(PASS_COMMAND_ARGS, state);
}

// IsFood
static bool Cmd_IsFood_Execute(COMMAND_ARGS)
{
	return GetObjectValue(PASS_COMMAND_ARGS, kVal_Food);
}

// SetIsFood
static bool Cmd_SetIsFood_Execute(COMMAND_ARGS)
{
	ChangeValueState state(kVal_Food, bModF);
	return ChangeObjectValue_Execute(PASS_COMMAND_ARGS, state);
}

// IsPosion
static bool Cmd_IsPoison_Execute(COMMAND_ARGS)
{
	return GetObjectValue(PASS_COMMAND_ARGS, kVal_Poison);
}

// SetIsFood
static bool Cmd_SetIsPosion_Execute(COMMAND_ARGS)
{
	ChangeValueState state(kVal_Poison, bModF);
	return ChangeObjectValue_Execute(PASS_COMMAND_ARGS, state);
}

// IsPlayable
static bool Cmd_IsPlayable_Execute(COMMAND_ARGS)
{
	return GetObjectValue(PASS_COMMAND_ARGS, kVal_Playable);
}

static bool Cmd_IsPlayable2_Execute(COMMAND_ARGS)
{
	// only returns false if the "unplayable" flag is present and set
	result = 1;
	TESForm* form = NULL;

	if (ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &form))
	{
		form = TryGetREFRParent(form);
		if (!form)
			if (thisObj)
				form = ((TESForm*)thisObj->GetObjectReference());
	}
	if (form)
	{
		TESBipedModelForm* biped = dynamic_cast<TESBipedModelForm*>(form);
		if (biped)
			result = BipedIsPlayable(biped) ? 1 : 0;
	}
	return true;
}

// SetIsFood
static bool Cmd_SetIsPlayable_Execute(COMMAND_ARGS)
{
	ChangeValueState state(kVal_Playable, bModF);
	return ChangeObjectValue_Execute(PASS_COMMAND_ARGS, state);
}

// SetName
static bool Cmd_SetName_Execute(COMMAND_ARGS)
{
	TESForm* form = NULL;
	char	string[256];

	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &string, &form);
	if (!form)
	{
		if (!thisObj)
			return true;

		// don't use baseform, it may be a mapmarker. GetFullNameComponent() will use base if appropriate
		form = thisObj;

		// if we are changing the name of a mapmarker and the mapmenu is open, update map menu
		if (((TESForm*)thisObj->GetObjectReference()) && ((TESForm*)thisObj->GetObjectReference())->GetFormID() == kFormID_MapMarker)
		{
			MapMenu* mapMenu = (MapMenu*)GetMenuByType(kMenuType_Map);
			if (mapMenu)
				MapMenu_UpdateMarkerName(mapMenu, thisObj, string);
		}
	}

	TESFullName* name = GetFullNameComponent(form);
	if (name) {
		name->SetFullName(string);
		return true;
	}
	return true;
}

static bool Cmd_CompareName_Execute(COMMAND_ARGS)
{
	TESForm* form = NULL;
	char	textArg[256];

	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &textArg, &form);
	form = TryGetREFRParent(form);
	if (!form) {
		if (!thisObj) return true;
		form = ((TESForm*)thisObj->GetObjectReference());
	}

	TESFullName* name = dynamic_cast<TESFullName*>(form);
	if (name) {
		bool bFound = StringIncludes(FullNameString(name).m_data, textArg);
		result = (bFound) ? 1 : 0;
	}
	return true;
}

static bool Cmd_CopyName_Execute(COMMAND_ARGS)
{
	TESForm* srcForm = NULL;
	TESForm* targetForm = NULL;
	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &srcForm, &targetForm);
	srcForm = TryGetREFRParent(srcForm);
	targetForm = TryGetREFRParent(targetForm);

	if (!srcForm) return true;
	if (!targetForm) {
		if (!thisObj) return true;
		targetForm = ((TESForm*)thisObj->GetObjectReference());
	}

	TESFullName* targetName = dynamic_cast<TESFullName*>(targetForm);

	if (!targetName) return true;

	targetName->SetFullName(GetFullName(srcForm));
	return true;
}

static bool Cmd_ModName_Execute(COMMAND_ARGS)
{
	TESForm* form = NULL;
	char	string[256];

	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &string, &form);
	form = TryGetREFRParent(form);
	if (!form) {
		if (!thisObj) return true;
		form = ((TESForm*)thisObj->GetObjectReference());
	}

	TESFullName* name = dynamic_cast<TESFullName*>(form);
	if (name) {
		// we expect textArg to be in the following format: "toReplace|replaceWith"
		std::string strTextArg(string);
		std::string::size_type pipePos = strTextArg.find(GetSeparatorChar(scriptObj));
		if (pipePos != std::string::npos) {
			std::string toReplace(strTextArg.substr(0, pipePos));
			StringReplace(&FullNameString(name), toReplace.c_str(), &strTextArg[pipePos+1]);
		}
		return true;
	}
	return true;
}

static bool Cmd_AppendToName_Execute(COMMAND_ARGS)
{
	TESForm* form = NULL;
	char	string[256];

	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &string, &form);
	form = TryGetREFRParent(form);
	if (!form) {
		if (!thisObj) return true;
		form = ((TESForm*)thisObj->GetObjectReference());
	}

	TESFullName* name = dynamic_cast<TESFullName*>(form);
	if (name) {
		std::string curr(FullNameString(name).m_data ? FullNameString(name).m_data : "");
		curr += string;
		name->SetFullName(curr.c_str());
	}
	return true;
}

static BSStringT<char>* PathStringFromForm(TESForm* form, UInt32 whichValue, EMode mode)
{
	switch(whichValue) {
		case kVal_Model:
		{
			TESModel* model = dynamic_cast<TESModel*>(form);
			if (model && (FormSupportsSimpleModel(form) || mode == kCompare || mode == kGet)) {
				return &ModelPath(model);
			}
			break;
		}
		case kVal_Icon:
		{
			TESIcon* icon = dynamic_cast<TESIcon*>(form);
			if (icon) {
				return &TexturePath(icon);
			}
			break;
		}

		case kVal_BipedMale:
		case kVal_BipedFemale:
		{
			TESBipedModelForm* biped = dynamic_cast<TESBipedModelForm*>(form);
			if (biped) {
				TESModel& model = OBSEAccess::TESBipedModelForm_bipedModel(biped)[whichValue - kVal_BipedMale];
				return &ModelPath(&model);
			}
			break;
		}

		case kVal_GroundMale:
		case kVal_GroundFemale:
		{
			TESBipedModelForm* biped = dynamic_cast<TESBipedModelForm*>(form);
			if (biped) {
				TESModel& model = OBSEAccess::TESBipedModelForm_worldModel(biped)[whichValue - kVal_GroundMale];
				return &ModelPath(&model);
			}
			break;
		}

		case kVal_IconMale:
		case kVal_IconFemale:
		{
			TESBipedModelForm* biped = dynamic_cast<TESBipedModelForm*>(form);
			if (biped) {
				TESIcon& icon = OBSEAccess::TESBipedModelForm_inventoryIcon(biped)[whichValue - kVal_IconMale];
				return &TexturePath(&icon);
			}
			break;
		}
	}
	return NULL;
}

static bool PathFunc_Execute(COMMAND_ARGS, UInt32 whichValue, EMode mode)
{
	result = 0;

	TESForm* targetForm = NULL;
	TESForm* srcForm = NULL;
	char textArg[256] = { 0 };

	if (mode == kCopy) {
		ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &srcForm, &targetForm);
		if (!srcForm) return true;
		srcForm = TryGetREFRParent(srcForm);
	} else if (mode == kGet) {
		ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &targetForm);
	}
	else {
		ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &textArg, &targetForm);
		if (textArg[0] == '\0') return true;
	}

	targetForm = TryGetREFRParent(targetForm);
	if (!targetForm) {
		if (!thisObj) return true;
		targetForm = ((TESForm*)thisObj->GetObjectReference());
	}

	BSStringT<char>* theString = PathStringFromForm(targetForm, whichValue, mode);
	if (theString != NULL) {
		switch(mode) {
			case kSet:
				{
					theString->Set(textArg, 0);
					break;
				}
			case kMod:
				{
					// we expect textArg to be in the following format: "toReplace|replaceWith"
					std::string strTextArg(textArg);
					std::string::size_type pipePos = strTextArg.find(GetSeparatorChar(scriptObj));
					if (pipePos != std::string::npos) {
						std::string toReplace(strTextArg.substr(0, pipePos));
						StringReplace(theString, toReplace.c_str(), &strTextArg[pipePos+1]);
					}
					break;
				}

			case kCompare:
				{
					bool bFound = StringIncludes(theString->m_data, textArg);
					result = bFound ? 1 : 0;
					break;
				}
			case kCopy:
				{
					BSStringT<char>* srcString = PathStringFromForm(srcForm, whichValue, mode);
					if (srcString) {
						theString->Set(srcString->m_data, 0);
					}
					break;
				}

			case kGet:
				{
					std::string sFilePath;
					if(theString->m_data == nullptr) {
						result = 0;
						break;
					}
					if (whichValue == kVal_Icon)
						sFilePath = std::string("data\\textures\\menus\\icons\\") + std::string(theString->m_data);
					else
						sFilePath = std::string("data\\meshes\\") + std::string(theString->m_data);

					result = FileExists(sFilePath.c_str()) ? 1 : 0;

					break;
				}
			default:
				break;
		}
	}
	return true;
}

// SetModelPath
static bool Cmd_SetModelPath_Execute(COMMAND_ARGS)
{
	return PathFunc_Execute(PASS_COMMAND_ARGS, kVal_Model, kSet);
}

// ModModelPath
static bool Cmd_ModModelPath_Execute(COMMAND_ARGS)
{
	return PathFunc_Execute(PASS_COMMAND_ARGS, kVal_Model, kMod);
}

// CompareModelPath
static bool Cmd_CompareModelPath_Execute(COMMAND_ARGS)
{
	return PathFunc_Execute(PASS_COMMAND_ARGS, kVal_Model, kCompare);
}

// CopyModelPath
static bool Cmd_CopyModelPath_Execute(COMMAND_ARGS)
{
	return PathFunc_Execute(PASS_COMMAND_ARGS, kVal_Model, kCopy);
}

// SetIconPath
static bool Cmd_SetIconPath_Execute(COMMAND_ARGS)
{
	return PathFunc_Execute(PASS_COMMAND_ARGS, kVal_Icon, kSet);
}

// ModIconPath
static bool Cmd_ModIconPath_Execute(COMMAND_ARGS)
{
	return PathFunc_Execute(PASS_COMMAND_ARGS, kVal_Icon, kMod);
}

// CompareIconPath
static bool Cmd_CompareIconPath_Execute(COMMAND_ARGS)
{
	return PathFunc_Execute(PASS_COMMAND_ARGS, kVal_Icon, kCompare);
}

// CopyIconPath
static bool Cmd_CopyIconPath_Execute(COMMAND_ARGS)
{
	return PathFunc_Execute(PASS_COMMAND_ARGS, kVal_Icon, kCopy);
}

// SetMaleBipedPath
static bool Cmd_SetMaleBipedPath_Execute(COMMAND_ARGS)
{
	return PathFunc_Execute(PASS_COMMAND_ARGS, kVal_BipedMale, kSet);
}

// ModMaleBipedPath
static bool Cmd_ModMaleBipedPath_Execute(COMMAND_ARGS)
{
	return PathFunc_Execute(PASS_COMMAND_ARGS, kVal_BipedMale, kMod);
}

// CompareMaleBipedPath
static bool Cmd_CompareMaleBipedPath_Execute(COMMAND_ARGS)
{
	return PathFunc_Execute(PASS_COMMAND_ARGS, kVal_BipedMale, kCompare);
}

// CopyMaleBipedPath
static bool Cmd_CopyMaleBipedPath_Execute(COMMAND_ARGS)
{
	return PathFunc_Execute(PASS_COMMAND_ARGS, kVal_BipedMale, kCopy);
}

// SetFemaleBipedPath
static bool Cmd_SetFemaleBipedPath_Execute(COMMAND_ARGS)
{
	return PathFunc_Execute(PASS_COMMAND_ARGS, kVal_BipedFemale, kSet);
}

// ModFemaleBipedPath
static bool Cmd_ModFemaleBipedPath_Execute(COMMAND_ARGS)
{
	return PathFunc_Execute(PASS_COMMAND_ARGS, kVal_BipedFemale, kMod);
}

// CompareFemaleBipedPath
static bool Cmd_CompareFemaleBipedPath_Execute(COMMAND_ARGS)
{
	return PathFunc_Execute(PASS_COMMAND_ARGS, kVal_BipedFemale, kCompare);
}

// CopyFemaleBipedPath
static bool Cmd_CopyFemaleBipedPath_Execute(COMMAND_ARGS)
{
	return PathFunc_Execute(PASS_COMMAND_ARGS, kVal_BipedFemale, kCopy);
}

// SetMaleGroundPath
static bool Cmd_SetMaleGroundPath_Execute(COMMAND_ARGS)
{
	return PathFunc_Execute(PASS_COMMAND_ARGS, kVal_GroundMale, kSet);
}

// ModMaleGroundPath
static bool Cmd_ModMaleGroundPath_Execute(COMMAND_ARGS)
{
	return PathFunc_Execute(PASS_COMMAND_ARGS, kVal_GroundMale, kMod);
}

// CompareMaleGroundPath
static bool Cmd_CompareMaleGroundPath_Execute(COMMAND_ARGS)
{
	return PathFunc_Execute(PASS_COMMAND_ARGS, kVal_GroundMale, kCompare);
}

// CopyMaleGroundPath
static bool Cmd_CopyMaleGroundPath_Execute(COMMAND_ARGS)
{
	return PathFunc_Execute(PASS_COMMAND_ARGS, kVal_GroundMale, kCopy);
}

// SetFemaleGroundPath
static bool Cmd_SetFemaleGroundPath_Execute(COMMAND_ARGS)
{
	return PathFunc_Execute(PASS_COMMAND_ARGS, kVal_GroundFemale, kSet);
}

// ModFemaleGroundPath
static bool Cmd_ModFemaleGroundPath_Execute(COMMAND_ARGS)
{
	return PathFunc_Execute(PASS_COMMAND_ARGS, kVal_GroundFemale, kMod);
}

// CompareFemaleGroundPath
static bool Cmd_CompareFemaleGroundPath_Execute(COMMAND_ARGS)
{
	return PathFunc_Execute(PASS_COMMAND_ARGS, kVal_GroundFemale, kCompare);
}

// CopyFemaleGroundPath
static bool Cmd_CopyFemaleGroundPath_Execute(COMMAND_ARGS)
{
	return PathFunc_Execute(PASS_COMMAND_ARGS, kVal_GroundFemale, kCopy);
}

// SetMaleIconPath
static bool Cmd_SetMaleIconPath_Execute(COMMAND_ARGS)
{
	return PathFunc_Execute(PASS_COMMAND_ARGS, kVal_IconMale, kSet);
}

// ModMaleIconPath
static bool Cmd_ModMaleIconPath_Execute(COMMAND_ARGS)
{
	return PathFunc_Execute(PASS_COMMAND_ARGS, kVal_IconMale, kMod);
}

// CompareMaleIconPath
static bool Cmd_CompareMaleIconPath_Execute(COMMAND_ARGS)
{
	return PathFunc_Execute(PASS_COMMAND_ARGS, kVal_IconMale, kCompare);
}

// CopyMaleIconPath
static bool Cmd_CopyMaleIconPath_Execute(COMMAND_ARGS)
{
	return PathFunc_Execute(PASS_COMMAND_ARGS, kVal_IconMale, kCopy);
}

// SetFemaleIconPath
static bool Cmd_SetFemaleIconPath_Execute(COMMAND_ARGS)
{
	return PathFunc_Execute(PASS_COMMAND_ARGS, kVal_IconFemale, kSet);
}

// ModFemaleIconPath
static bool Cmd_ModFemaleIconPath_Execute(COMMAND_ARGS)
{
	return PathFunc_Execute(PASS_COMMAND_ARGS, kVal_IconFemale, kMod);
}

// CompareFemaleIconPath
static bool Cmd_CompareFemaleIconPath_Execute(COMMAND_ARGS)
{
	return PathFunc_Execute(PASS_COMMAND_ARGS, kVal_IconFemale, kCompare);
}

// CopyFemaleIconPath
static bool Cmd_CopyFemaleIconPath_Execute(COMMAND_ARGS)
{
	return PathFunc_Execute(PASS_COMMAND_ARGS, kVal_IconFemale, kCopy);
}

// Equipped Current Health
static bool Cmd_GetEquippedCurrentHealth_Execute(COMMAND_ARGS)
{
	return GetEquippedCurrentValue_Execute(PASS_COMMAND_ARGS, kVal_Health);
}

static bool Cmd_SetEquippedCurrentHealth_Execute(COMMAND_ARGS)
{
	ChangeValueState state(kVal_Health, bModF);
	return ChangeEquippedCurrentValue_Execute(PASS_COMMAND_ARGS, state);
}

static bool Cmd_ModEquippedCurrentHealth_Execute(COMMAND_ARGS)
{
	ChangeValueState state(kVal_Health, bModT);
	return ChangeEquippedCurrentValue_Execute(PASS_COMMAND_ARGS, state);
}

static bool Cmd_GetEquippedCurrentCharge_Execute(COMMAND_ARGS)
{
	return GetEquippedCurrentValue_Execute(PASS_COMMAND_ARGS, kVal_Charge);
}

static bool Cmd_SetEquippedCurrentCharge_Execute(COMMAND_ARGS)
{
	ChangeValueState state(kVal_Charge, bModF);
	return ChangeEquippedCurrentValue_Execute(PASS_COMMAND_ARGS, state);
}

static bool Cmd_ModEquippedCurrentCharge_Execute(COMMAND_ARGS)
{
	ChangeValueState state(kVal_Charge, bModT);
	return ChangeEquippedCurrentValue_Execute(PASS_COMMAND_ARGS, state);
}

static bool Cmd_GetEquippedWeaponPoison_Execute(COMMAND_ARGS)
{
	feGetCurrentValue getCurrentValue(kVal_WeaponPoison);
	bool bFound = FindEquipped(thisObj, kSlot_Weapon, &getCurrentValue, result);
	return true;
}

static bool Cmd_SetEquippedWeaponPoison_Execute(COMMAND_ARGS)
{
	if (!thisObj) return true;

	ChangeValueState state(kVal_WeaponPoison, bModF);
	bool bArgsExtracted = ExtractArgs(PASS_EXTRACT_ARGS, state.MagicItemPtr());
	if (!bArgsExtracted) return true;

	feChangeCurrentValue changeCurrentVal(state);
	bool bFound = FindEquipped(thisObj, kSlot_Weapon, &changeCurrentVal, result);
	return true;
}

static bool Cmd_RemoveEquippedWeaponPoison_Execute(COMMAND_ARGS)
{
	if (!thisObj) return true;

	ChangeValueState state(kVal_WeaponPoison, bModT);
	feChangeCurrentValue changeCurrentVal(state);
	bool bFound = FindEquipped(thisObj, kSlot_Weapon, &changeCurrentVal, result);
	return true;
}

static bool Cmd_GetBookCantBeTaken_Execute(COMMAND_ARGS)
{
	return GetObjectValue(PASS_COMMAND_ARGS, kVal_BookCantBeTaken);
}

static bool Cmd_SetBookCantBeTaken_Execute(COMMAND_ARGS)
{
	ChangeValueState state(kVal_BookCantBeTaken, bModF);
	return ChangeObjectValue_Execute(PASS_COMMAND_ARGS, state);
}

static bool Cmd_GetBookIsScroll_Execute(COMMAND_ARGS)
{
	return GetObjectValue(PASS_COMMAND_ARGS, kVal_BookIsScroll);
}

static bool Cmd_SetBookIsScroll_Execute(COMMAND_ARGS)
{
	ChangeValueState state(kVal_BookIsScroll, bModF);
	return ChangeObjectValue_Execute(PASS_COMMAND_ARGS, state);
}

static bool Cmd_GetBookSkillTaught_Execute(COMMAND_ARGS)
{
	return GetObjectValue(PASS_COMMAND_ARGS, kVal_BookTeaches);
}

static bool Cmd_SetBookSkillTaught_Execute(COMMAND_ARGS)
{
	ChangeValueState state(kVal_BookTeaches, bModF);
	return ChangeObjectValue_Execute(PASS_COMMAND_ARGS, state);
}

static bool Cmd_GetApparatusType_Execute(COMMAND_ARGS)
{
	return GetObjectValue(PASS_COMMAND_ARGS, kVal_ApparatusType);
}

static bool Cmd_SetApparatusType_Execute(COMMAND_ARGS)
{
	ChangeValueState state(kVal_ApparatusType, bModF);
	return ChangeObjectValue_Execute(PASS_COMMAND_ARGS, state);
}

static bool Cmd_GetQuality_Execute(COMMAND_ARGS)
{
	return GetObjectValue(PASS_COMMAND_ARGS, kVal_Quality);
}

static bool Cmd_SetQuality_Execute(COMMAND_ARGS)
{
	ChangeValueState state(kVal_Quality, bModF);
	return ChangeObjectValue_Execute(PASS_COMMAND_ARGS, state);
}

static bool Cmd_ModQuality_Execute(COMMAND_ARGS)
{
	ChangeValueState state(kVal_Quality, bModT);
	return ChangeObjectValue_Execute(PASS_COMMAND_ARGS, state);
}

// Is XXX functions
static bool IsType_Execute(COMMAND_ARGS, UInt8 typeID)
{
	result = 0;
	TESForm* form = 0;

	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &form);
	form = TryGetREFRParent(form);
	if (!form) {
		if (!thisObj) return true;
		form = ((TESForm*)thisObj->GetObjectReference());
	}

	if (form->GetFormType() == typeID) {
		result = 1;
	}
	return true;
}

static bool Cmd_IsWeapon_Execute(COMMAND_ARGS)
{
	return IsType_Execute(PASS_COMMAND_ARGS, kFormType_Weapon);
}

static bool Cmd_IsAmmo_Execute(COMMAND_ARGS)
{
	return IsType_Execute(PASS_COMMAND_ARGS, kFormType_Ammo);
}

static bool Cmd_IsAmmo_Eval(COMMAND_ARGS_EVAL)
{
	Console_Print("IsAmmo args: %p, %p, %p", thisObj, arg1, arg2);
	result = 1;
	return true;
}

static bool Cmd_IsArmor_Execute(COMMAND_ARGS)
{
	return IsType_Execute(PASS_COMMAND_ARGS, kFormType_Armor);
}

static bool Cmd_IsClothing_Execute(COMMAND_ARGS)
{
	return IsType_Execute(PASS_COMMAND_ARGS, kFormType_Clothing);
}

static bool Cmd_IsBook_Execute(COMMAND_ARGS)
{
	return IsType_Execute(PASS_COMMAND_ARGS, kFormType_Book);
}

static bool Cmd_IsIngredient_Execute(COMMAND_ARGS)
{
	return IsType_Execute(PASS_COMMAND_ARGS, kFormType_Ingredient);
}

static bool Cmd_IsContainer_Execute(COMMAND_ARGS)
{
	return IsType_Execute(PASS_COMMAND_ARGS, kFormType_Container);
}

static bool Cmd_IsKey_Execute(COMMAND_ARGS)
{
	return IsType_Execute(PASS_COMMAND_ARGS, kFormType_Key);
}

static bool Cmd_IsAlchemyItem_Execute(COMMAND_ARGS)
{
	return IsType_Execute(PASS_COMMAND_ARGS, kFormType_AlchemyItem);
}

static bool Cmd_IsApparatus_Execute(COMMAND_ARGS)
{
	return IsType_Execute(PASS_COMMAND_ARGS, kFormType_Apparatus);
}

static bool Cmd_IsSoulGem_Execute(COMMAND_ARGS)
{
	return IsType_Execute(PASS_COMMAND_ARGS, kFormType_SoulGem);
}

static bool Cmd_IsSigilStone_Execute(COMMAND_ARGS)
{
	return IsType_Execute(PASS_COMMAND_ARGS, kFormType_SigilStone);
}

static bool Cmd_IsDoor_Execute(COMMAND_ARGS)
{
	return IsType_Execute(PASS_COMMAND_ARGS, kFormType_Door);
}

static bool Cmd_IsActivator_Execute(COMMAND_ARGS)
{
	return IsType_Execute(PASS_COMMAND_ARGS, kFormType_Activator);
}

static bool Cmd_IsLight_Execute(COMMAND_ARGS)
{
	return IsType_Execute(PASS_COMMAND_ARGS, kFormType_Light);
}

static bool Cmd_IsMiscItem_Execute(COMMAND_ARGS)
{
	return IsType_Execute(PASS_COMMAND_ARGS, kFormType_Misc);
}

static bool Cmd_IsFurniture_Execute(COMMAND_ARGS)
{
	return IsType_Execute(PASS_COMMAND_ARGS, kFormType_Furniture);
}

static bool Cmd_IsFlora_Execute(COMMAND_ARGS)
{
	return IsType_Execute(PASS_COMMAND_ARGS, kFormType_Flora);
}

static bool Cmd_IsClonedForm_Execute(COMMAND_ARGS)
{
	result = 0;
	TESForm* form = NULL;

	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &form);
	form = TryGetREFRParent(form);
	if (!form) {
		if (!thisObj) return true;
		form = ((TESForm*)thisObj->GetObjectReference());
	}

	result = IsClonedForm(form->GetFormID()) ? 1 : 0;
	return true;
}

static bool Cmd_CloneForm_Execute(COMMAND_ARGS)
{
	result = 0;
	UInt32* refResult = (UInt32*)&result;
	TESForm* form = NULL;
	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &form);
	if (!form) {
		if (!thisObj) return true;
		form = ((TESForm*)thisObj->GetObjectReference());
	}

	TESForm* clonedForm = CloneForm(form);
	if (clonedForm) {
		*refResult = clonedForm->GetFormID();
	}

	return true;
}

static bool Cmd_CompareNames_Execute(COMMAND_ARGS)
{
	result = 0;
	TESForm* form = NULL;
	TESForm* base = NULL;
	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &form, &base);
	form = TryGetREFRParent(form);
	base = TryGetREFRParent(base);

	if (!form)
		return true;
	if (!base)
	{
		if (!thisObj)
			return true;
		base = ((TESForm*)thisObj->GetObjectReference());
	}

	TESFullName* first = dynamic_cast<TESFullName*>(base);
	TESFullName* second = dynamic_cast<TESFullName*>(form);
	if (first && second)
		result = StringCompare(FullNameString(first).m_data, FullNameString(second).m_data);

	return true;
}

static bool ContainerRespawns(TESObjectCONT* container) { return (OBSEAccess::TESObjectCONT_cContFlags(container) & 2) != 0; }

static bool Cmd_GetContainerRespawns_Execute(COMMAND_ARGS)
{
	result = 0;
	TESObjectCONT* container = NULL;
	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &container);
	if (!container) {
		if (!thisObj) return true;
		container = dynamic_cast<TESObjectCONT*>((TESForm*)thisObj->GetObjectReference());
		if (!container) return true;
	}

	result = ContainerRespawns(container) ? 1 : 0;
	return true;
}

static bool Cmd_SetContainerRespawns_Execute(COMMAND_ARGS)
{
	result = 0;
	UInt32 respawns = 0;
	TESObjectCONT* container = NULL;
	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &respawns, &container);
	if (!container) {
		if (!thisObj) return true;
		container = dynamic_cast<TESObjectCONT*>((TESForm*)thisObj->GetObjectReference());
		if (!container) return true;
	}
	char& flags = OBSEAccess::TESObjectCONT_cContFlags(container);
	if (respawns)
		flags |= 2;
	else
		flags &= ~2;
	return true;
}

static bool Cmd_IsLightCarriable_Execute(COMMAND_ARGS)
{
	TESForm* form = NULL;
	result = 0;

	if (ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &form))
	{
		form = TryGetREFRParent(form);
		if (!form)
			if (thisObj)
				form = ((TESForm*)thisObj->GetObjectReference());
	}
	if (form)
	{
		TESObjectLIGH* light = dynamic_cast<TESObjectLIGH*>(form);
		if (light)
			result = IsLightCarriable(light) ? 1 : 0;
	}

	return true;
}

static bool Cmd_GetLightRadius_Execute(COMMAND_ARGS)
{
	TESForm* form = NULL;
	result = 0;

	if (ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &form))
	{
		form = TryGetREFRParent(form);
		if (!form)
			if (thisObj)
				form = ((TESForm*)thisObj->GetObjectReference());
	}
	if (form)
	{
		TESObjectLIGH* light = dynamic_cast<TESObjectLIGH*>(form);
		if (light)
			result = OBSEAccess::TESObjectLIGH_data(light).radius;
	}

	return true;
}

static bool Cmd_SetLightRadius_Execute(COMMAND_ARGS)
{
	TESForm* form = NULL;
	UInt32 newRadius = 0;
	result = 0;

	if (ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &newRadius, &form))
	{
		form = TryGetREFRParent(form);
		if (!form)
			if (thisObj)
				form = ((TESForm*)thisObj->GetObjectReference());
	}
	if (form)
	{
		TESObjectLIGH* light = dynamic_cast<TESObjectLIGH*>(form);
		if (light)
		{
			OBSEAccess::TESObjectLIGH_data(light).radius = newRadius;
			result = 1;
		}
	}

	return true;
}

static bool Cmd_HasName_Execute(COMMAND_ARGS)
{
	TESForm* form = 0;
	result = 0;

	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &form);
	form = TryGetREFRParent(form);
	if (!form)
		form = thisObj;

	if (form) {
		TESFullName* fullname = GetFullNameComponent(form);
		result = (fullname && fullname->TESFullName::GetFullName()[0]) ? 1 : 0;
	}

	return true;
}

static bool Cmd_AddItemNS_Execute(COMMAND_ARGS)
{
	ToggleUIMessages(false);
	Cmd_AddItem_Execute(PASS_COMMAND_ARGS);
	ToggleUIMessages(true);
	return true;
}

static bool Cmd_RemoveItemNS_Execute(COMMAND_ARGS)
{
	ToggleUIMessages(false);
	Cmd_RemoveItem_Execute(PASS_COMMAND_ARGS);
	ToggleUIMessages(true);
	return true;
}

static bool Cmd_EquipItemNS_Execute(COMMAND_ARGS)
{
	ToggleUIMessages(false);
	Cmd_EquipItem_Execute(PASS_COMMAND_ARGS);
	ToggleUIMessages(true);
	return true;
}

static bool Cmd_UnequipItemNS_Execute(COMMAND_ARGS)
{
	ToggleUIMessages(false);
	Cmd_UnequipItem_Execute(PASS_COMMAND_ARGS);
	ToggleUIMessages(true);
	return true;
}

// effect codes valued at 5x their barter factor
enum {
	kEffectCode_WAWA = 0x41574157,
	kEffectCode_NEYE = 0x4559454E,
	kEffectCode_WABR = 0x52424157,
};

static UInt32 EffectItemsValue(EffectItemList* list)
{
	UInt32 value = 0;
	for (BSSimpleList<EffectItem*>* n = list; n; n = n->GetNext()) {
		EffectItem* eff = n->GetItem();
		if (!eff)
			continue;
		float barterFactor = eff->GetEffectSetting()->GetConstantEffectBarterFactor();
		switch ((UInt32)eff->GetEffectID())
		{
		case kEffectCode_WAWA:
		case kEffectCode_WABR:
		case kEffectCode_NEYE:
			value = (UInt32)(value + barterFactor * 5);
			break;
		default:
			value = (UInt32)(value + barterFactor * eff->GetMagnitude());
		}
	}
	return value;
}

// OBSE's EffectItemList::GetMagickaCost with no caster
static UInt32 EffectItemsMagickaCost(EffectItemList* list)
{
	UInt32 cost = 0;
	for (BSSimpleList<EffectItem*>* n = list; n; n = n->GetNext()) {
		EffectItem* eff = n->GetItem();
		if (eff)
			cost = (UInt32)(cost + eff->GetRawCost());
	}
	return cost;
}

static bool Cmd_GetFullGoldValue_Execute(COMMAND_ARGS)
//includes enchantment value in calculation
{
	TESForm* form = NULL;
	result = 0;
	UInt32 baseVal = 0;

	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &form);
	form = TryGetREFRParent(form);
	if (!form)
		if (thisObj)
			form = ((TESForm*)thisObj->GetObjectReference());

	if (!form)
		return true;

	switch (form->GetFormType())
	{
	case kFormType_Ingredient:
	{
		IngredientItem* ingredient = dynamic_cast<IngredientItem*>(form);
		if (ingredient)
			baseVal = IngredientValue(ingredient);
		break;
	}
	case kFormType_AlchemyItem:
	{
		AlchemyItem* alchItem = dynamic_cast<AlchemyItem*>(form);
		if (alchItem)
			baseVal = (UInt32)AlchemyGetGoldValue(alchItem);
		break;
	}
	default:
		TESValueForm* valueForm = dynamic_cast<TESValueForm*>(form);
		if (valueForm)
			baseVal = OBSEAccess::TESValueForm_iValue(valueForm);
	}

	result = baseVal;
	EnchantmentItem* enchItem = NULL;
	TESEnchantableForm* enchantForm = dynamic_cast<TESEnchantableForm*>(form);
	if (enchantForm)
		enchItem = enchantForm->GetFormEnchanting();
	if (!enchItem)		//not enchanted, so we're done
		return true;

	UInt32 enchCost = 0;
	if (!enchItem->IsAutoCalc()) {
		enchCost = OBSEAccess::EnchantmentItem_data(enchItem).iCostOverride;
	} else {
		enchCost = EffectItemsMagickaCost(enchItem);
	}

	switch (form->GetFormType())
	{
	case kFormType_Weapon:
	case kFormType_Ammo:
		enchCost = (UInt32)(0.4 * (enchCost + enchantForm->GetFormEnchantmentAmount()));
		break;
	case kFormType_Book:
		enchCost /= 2;
		break;
	case kFormType_Clothing:
	case kFormType_Armor:
		enchCost = EffectItemsValue(enchItem);
		break;
	default:		//what?
		break;
	}

	result = baseVal + enchCost;
	return true;
}

static bool Cmd_GetHotKeyItem_Execute(COMMAND_ARGS)
{
	UInt32 whichKey = 0;
	UInt32 * refResult = (UInt32*)&result;
	*refResult = 0;

	if (!ExtractArgs(PASS_EXTRACT_ARGS, &whichKey))
		return true;

	if (whichKey && whichKey <= 8)
	{
		NiTPointerList<TESForm*>& quickKey = QuickKeyList[--whichKey];
		if (quickKey.m_pkHead && quickKey.m_pkHead->m_element)
		{
			TESForm* item = quickKey.m_pkHead->m_element;
			*refResult = item->GetFormID();
			if (IsConsoleMode())
				Console_Print("GetHotKeyItem %d >> %s (%08x)", ++whichKey, GetFullName(item), *refResult);
		}
	}

	return true;
}

// the quick key extra of an entry's first extra data list
static ExtraQuickKey* FirstListQuickKey(ItemChange* entry, ExtraDataList** outList)
{
	XList* head = EntryExtend(entry);
	if (!head || head->IsEmpty())
		return NULL;
	ExtraDataList* xList = head->GetItem();
	if (!xList) {
		_MESSAGE("[WARNING]  Element  is invalid");
		return NULL;
	}
	*outList = xList;
	return (ExtraQuickKey*)xList->GetExtraData(EXTRA_QUICK_KEY);
}

static void _ClearHotKey ( UInt32 whichKey ) {
	if (whichKey > 7)
		return;

	// remove ExtraQuickKey from container changes (only the first extra list of each entry is checked)
	InventoryChanges* xChanges = GetChanges(pPlayer);
	if (xChanges) {
		for (EntryList* n = xChanges->pListofChanges; n; n = n->GetNext()) {
			ItemChange* entry = n->GetItem();
			if (!entry)
				continue;
			ExtraDataList* xList = NULL;
			ExtraQuickKey* qKey = FirstListQuickKey(entry, &xList);
			if (qKey && (UInt8)qKey->cquickkey == whichKey)
				xList->RemoveExtra(qKey, true);
		}
	}
	// clear quickkey
	NiTPointerList<TESForm*>& quickKey = QuickKeyList[whichKey];
	if (quickKey.m_pkHead && quickKey.m_pkHead->m_element) {
		TESForm* item = quickKey.m_pkHead->m_element;
		if (xChanges) {
			for (EntryList* n = xChanges->pListofChanges; n; n = n->GetNext()) {
				ItemChange* entry = n->GetItem();
				if (!entry || EntryType(entry) != item)
					continue;
				ExtraDataList* xList = NULL;
				ExtraQuickKey* qKey = FirstListQuickKey(entry, &xList);
				if (qKey && (UInt8)qKey->cquickkey > 7)
					xList->RemoveExtra(qKey, true);
			}
		}
		quickKey.RemoveAll();
	}
}

static bool Cmd_ClearHotKey_Execute(COMMAND_ARGS)
{
	UInt32 whichKey = 0;
	result = 0;

	if (!ExtractArgs(PASS_EXTRACT_ARGS, &whichKey))
		return true;

	whichKey -= 1;
	_ClearHotKey ( whichKey );
	return true;
}

static bool Cmd_SetHotKeyItem_Execute(COMMAND_ARGS)
{
	TESForm* qkForm = NULL;
	UInt32 whichKey = 0;
	result = 0;

	if(!ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &whichKey, &qkForm))
		return true;

	whichKey -= 1;
	if (whichKey > 7)
		return true;
	_ClearHotKey ( whichKey );

	if (!qkForm)
		return true;

	InventoryChanges* xChanges = GetChanges(pPlayer);
	if (xChanges) {
		for (EntryList* n = xChanges->pListofChanges; n; n = n->GetNext()) {
			ItemChange* entry = n->GetItem();
			if (!entry || EntryType(entry) != qkForm)
				continue;
			ExtraDataList* xList = NULL;
			ExtraQuickKey* qKey = FirstListQuickKey(entry, &xList);
			if (qKey)
				xList->RemoveExtra(qKey, true);
		}
	}
	NiTPointerList<TESForm*>& quickKey = QuickKeyList[whichKey];
	quickKey.RemoveAll();
	quickKey.AddHead(qkForm);

	if (qkForm->GetFormType() != kFormType_Spell)	//add ExtraQuickKey to new item's extra data list
	{
		if (xChanges)		//look up form in player's inventory
		{
			ItemChange* xEntry = FindEntry(xChanges, qkForm);
			if (xEntry)	{
				XList*& extend = EntryExtend(xEntry);
				if (!extend || extend->IsEmpty())
					ListAddHead(extend, new ExtraDataList());
				extend->GetItem()->AddExtra(new ExtraQuickKey((char)whichKey));
			}
			else
				Console_Print("SetHotKeyItem >> Item not found in inventory");
		}
	}
	return true;
}

static bool Cmd_IsModelPathValid_Execute(COMMAND_ARGS)
{
	return PathFunc_Execute(PASS_COMMAND_ARGS, kVal_Model, kGet);
}

static bool Cmd_IsIconPathValid_Execute(COMMAND_ARGS)
{
	return PathFunc_Execute(PASS_COMMAND_ARGS, kVal_Icon, kGet);
}

static bool IsBipedPathValid_Execute(COMMAND_ARGS, bool checkIcon)
{
	enum {
		kPath_Male,
		kPath_Female,
		kPath_MaleGround,
		kPath_FemaleGround
	};

	UInt32 whichPath = 0;
	TESForm* form = NULL;
	BSStringT<char>* filePath = NULL;
	result = 0;

	if (!ExtractArgs(PASS_EXTRACT_ARGS, &whichPath, &form))
		return true;

	if (!form)
	{
		if (thisObj)
			form = ((TESForm*)thisObj->GetObjectReference());
		else
			return true;
	}

	TESBipedModelForm* bip = dynamic_cast<TESBipedModelForm*>(form);
	if (bip)
	{
		switch(whichPath)
		{
		case kPath_MaleGround:
			if (!checkIcon)
				filePath = PathStringFromForm(form, kVal_GroundMale, kGet);
			break;
		case kPath_FemaleGround:
			if (!checkIcon)
				filePath = PathStringFromForm(form, kVal_GroundFemale, kGet);
			break;
		case kPath_Male:
			if (checkIcon)
				filePath = PathStringFromForm(form, kVal_IconMale, kGet);
			else
				filePath = PathStringFromForm(form, kVal_BipedMale, kGet);
			break;
		case kPath_Female:
			if (checkIcon)
				filePath = PathStringFromForm(form, kVal_IconFemale, kGet);
			else
				filePath = PathStringFromForm(form, kVal_BipedFemale, kGet);
			break;
		default:
			break;
		}

		if (filePath && filePath->m_data)
		{
			std::string sFilePath;
			if (checkIcon)
				sFilePath = std::string("data\\textures\\menus\\icons\\") + std::string(filePath->m_data);
			else
				sFilePath = std::string("data\\meshes\\") + std::string(filePath->m_data);

			result = FileExists(sFilePath.c_str()) ? 1 : 0;
		}
	}

	return true;
}

static bool Cmd_IsBipedModelPathValid_Execute(COMMAND_ARGS)
{
	return IsBipedPathValid_Execute(PASS_COMMAND_ARGS, false);
}

static bool Cmd_IsBipedIconPathValid_Execute(COMMAND_ARGS)
{
	return IsBipedPathValid_Execute(PASS_COMMAND_ARGS, true);
}

static bool IsBuiltinExtensionDllPath(const char* rawPath)
{
	if (!rawPath || !rawPath[0])
		return false;

	std::string path(rawPath);
	for (char& c : path)
		c = (c == '/') ? '\\' : (char)tolower((unsigned char)c);

	std::string_view rel(path);
	while (rel.starts_with(".\\") || rel.starts_with("\\"))
		rel.remove_prefix(rel.front() == '.' ? 2 : 1);
	if (rel.starts_with("data\\"))
		rel.remove_prefix(5);

	constexpr std::string_view prefix = "obse\\plugins\\";
	constexpr std::string_view suffix = ".dll";
	if (!rel.starts_with(prefix) || !rel.ends_with(suffix) || rel.size() <= prefix.size() + suffix.size())
		return false;

	std::string stem(rel.substr(prefix.size(), rel.size() - prefix.size() - suffix.size()));
	if ((stem == "obse_kyoma_menuque" || stem == "menuque" || stem == "menuque\\submodule.game") &&
		g_pluginManager.GetInfoByName("OBSE_Kyoma_MenuQue"))
		return true;

	return !stem.empty() && stem.find('\\') == std::string::npos && g_pluginManager.GetInfoByName(stem.c_str()) != NULL;
}

static bool LiveFileExists(const char* apName)
{
	if (!apName || !*apName)
		return false;
	if (FileFinder::pFinder &&
		FileFinder::pFinder->Exist(apName, NULL, FileFinder::SKIP_CWD | FileFinder::SKIP_PATHS, (UInt32)-1) != FileFinder::NOTFOUND)
		return true;

	std::string path(apName);
	std::replace(path.begin(), path.end(), '/', '\\');
	const char* rel = path.c_str();
	bool skipPaths = false;
	if (rel[1] == ':')
		skipPaths = true;
	else if (rel[0] == '.' && rel[1] == '\\')
	{
		skipPaths = true;
		rel += 2;
	}
	if (*rel == '\\')
		++rel;
	if (!*rel)
		return false;
	if (_access(rel, 0) != -1)
		return true;
	if (!skipPaths && FileFinder::pFinder)
	{
		for (UInt32 i = 0; i < FileFinder::pFinder->NumPaths(); ++i)
		{
			const char* searchPath = FileFinder::pFinder->Path(i);
			if (searchPath && _strnicmp(rel, searchPath, strlen(searchPath)) != 0)
			{
				std::string candidate(searchPath);
				candidate += rel;
				if (_access(candidate.c_str(), 0) != -1)
					return true;
			}
		}
	}
	return false;
}

static bool Cmd_FileExists_Execute(COMMAND_ARGS)
{
	char filePath[512] = { 0 };
	result = 0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &filePath))
		result = (IsBuiltinExtensionDllPath(filePath) || LiveFileExists(filePath)) ? 1 : 0;

	return true;
}

static bool Cmd_SetNameEx_Execute(COMMAND_ARGS)
{
	TESForm* form = NULL;
	char	newName[kMaxMessageLength];

	if(!ExtractFormatStringArgs(0, newName, paramInfo, arg1, opcodeOffset, scriptObj, eventList, kCommandInfo_SetNameEx.numParams, &form))
		return true;

	if (!form && thisObj)
	{
		form = thisObj;

		// if we are changing the name of a mapmarker and the mapmenu is open, update map menu
		if (((TESForm*)thisObj->GetObjectReference()) && ((TESForm*)thisObj->GetObjectReference())->GetFormID() == kFormID_MapMarker)
		{
			MapMenu* mapMenu = (MapMenu*)GetMenuByType(kMenuType_Map);
			if (mapMenu)
				MapMenu_UpdateMarkerName(mapMenu, thisObj, newName);
		}
	}

	if (!form)
		return true;

	TESFullName* name = GetFullNameComponent(form);
	if (name)
		name->SetFullName(newName);

	return true;
}

static bool BipedModelFlagFunc_Execute(COMMAND_ARGS, UInt32 flag, UInt32 mode)
{
	TESForm* form = NULL;
	UInt32 bToggleOn = 1;
	result = 0;

	bool bExtracted = false;
	if (mode == kGet)
		bExtracted = ExtractArgs(PASS_EXTRACT_ARGS, &form);
	else if (mode == kSet)
		bExtracted = ExtractArgs(PASS_EXTRACT_ARGS, &bToggleOn, &form);

	if (!bExtracted)
		return true;
	else if (!form)
	{
		if (thisObj)
			form = ((TESForm*)thisObj->GetObjectReference());
		else
			return true;
	}

	TESBipedModelForm* biped = dynamic_cast<TESBipedModelForm*>(form);
	if (biped)
	{
		if (mode == kGet)
			result = (BipedFlags(biped) & flag) == flag;
		else
			SetFlagBit(BipedFlags(biped), (UInt8)flag, bToggleOn != 0);
	}

	return true;
}

static bool Cmd_GetHidesRings_Execute(COMMAND_ARGS)
{
	return BipedModelFlagFunc_Execute(PASS_COMMAND_ARGS, 1 << kBipedFlag_HidesRings, kGet);
}

static bool Cmd_GetHidesAmulet_Execute(COMMAND_ARGS)
{
	return BipedModelFlagFunc_Execute(PASS_COMMAND_ARGS, 1 << kBipedFlag_HidesAmulets, kGet);
}

static bool Cmd_SetHidesRings_Execute(COMMAND_ARGS)
{
	return BipedModelFlagFunc_Execute(PASS_COMMAND_ARGS, 1 << kBipedFlag_HidesRings, kSet);
}

static bool Cmd_SetHidesAmulet_Execute(COMMAND_ARGS)
{
	return BipedModelFlagFunc_Execute(PASS_COMMAND_ARGS, 1 << kBipedFlag_HidesAmulets, kSet);
}

static bool Cmd_GetBipedSlotMask_Execute(COMMAND_ARGS)
{
	TESForm* form = NULL;
	result = -1;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &form))
	{
		if (!form && thisObj)
			form = ((TESForm*)thisObj->GetObjectReference());

		TESBipedModelForm* biped = dynamic_cast<TESBipedModelForm*>(form);
		if (biped)
			result = BipedPartMask(biped);
	}

	return true;
}

static bool Cmd_SetBipedSlotMask_Execute(COMMAND_ARGS)
{
	TESForm* form = NULL;
	UInt32 mask = 0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &mask, &form))
	{
		if (!form && thisObj)
			form = ((TESForm*)thisObj->GetObjectReference());

		TESBipedModelForm* biped = dynamic_cast<TESBipedModelForm*>(form);
		if (biped)
			BipedPartMask(biped) = (UInt16)mask;
	}

	return true;
}

static bool FormMatchesTypes(UInt32 types[], UInt32 numTypes, TESForm* form)
{
	if (!form)
		return false;
	else if (!numTypes)
		return true;

	for (UInt32 i = 0; i < numTypes; i++)
	{
		if ((UInt32)form->GetFormType() == types[i])
			return true;
	}

	return false;
}

static bool Cmd_GetItems_Execute(COMMAND_ARGS)
{
	// returns an array containing all items in calling object's inventory
	result = 0;
	if (!ExpressionEvaluator::Active())
	{
		ShowRuntimeError(scriptObj, "GetItems must be called within an OBSE expression.");
		return true;
	}

	ArrayID arrID = g_ArrayMap.Create(kDataType_Numeric, true, scriptObj->GetModIndex());
	result = arrID;

	UInt32 t[10] = { 0 };	// list of types to match, if omitted match all types
	if (!thisObj || !ExtractArgs(PASS_EXTRACT_ARGS, &t[0], &t[1], &t[2], &t[3], &t[4], &t[5], &t[6], &t[7], &t[8], &t[9]))
		return true;

	UInt32 numTypes = 0;	// how many types are specified?
	while (numTypes < 10 && t[numTypes])
		numTypes++;

	UInt32	count = 0;

	ExtraContainerInfo info(GetChanges(thisObj));

	TESContainer* container = NULL;
	TESForm* baseForm = (TESForm*)thisObj->GetObjectReference();
	if(baseForm)
		container = dynamic_cast<TESContainer*>(baseForm);

	// first walk the base container
	if(container)
	{
		for (BSSimpleList<ContainerObject*>* n = BaseObjects(container); n; n = n->GetNext())
		{
			ContainerObject* containerData = n->GetItem();
			SInt32 numObjects = 0;
			if (info.IsValidContainerData(containerData, numObjects) && FormMatchesTypes(t, numTypes, (TESForm*)containerData->pObj))
			{
				g_ArrayMap.SetElementFormID(arrID, count, containerData->pObj ? containerData->pObj->GetFormID() : 0);
				count++;
			}
		}
	}

	// now walk the remaining items in the map
	for (ExtraDataVec::iterator it = info.m_vec.begin(); it != info.m_vec.end(); ++it) {
		ItemChange* extraData = (*it);
		if (extraData && EntryCount(extraData) > 0 && FormMatchesTypes(t, numTypes, EntryType(extraData)))
		{
			g_ArrayMap.SetElementFormID(arrID, count, EntryType(extraData) ? EntryType(extraData)->GetFormID() : 0);
			count++;
		}
	}

	return true;
}

static bool Cmd_GetBaseItems_Execute(COMMAND_ARGS)
{
	// returns an array of arrays:
	// BaseItems[0]["item"] := form
	// BaseItems[0]["count"] := quantity

	result = 0;
	if (!ExpressionEvaluator::Active())
	{
		ShowRuntimeError(scriptObj, "GetBaseItems must be called within an OBSE expression.");
		return true;
	}

	ArrayID arr = g_ArrayMap.Create(kDataType_Numeric, true, scriptObj->GetModIndex());
	result = arr;

	TESForm* form = NULL;

	if (ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &form))
	{
		if (!form && thisObj)
			form = ((TESForm*)thisObj->GetObjectReference());
	}

	TESContainer* cont = dynamic_cast<TESContainer*>(form);
	if (cont)
	{
		UInt32 idx = 0;
		for (BSSimpleList<ContainerObject*>* n = BaseObjects(cont); n && n->GetItem(); n = n->GetNext())
		{
			ContainerObject* data = n->GetItem();
			ArrayID innerArr = g_ArrayMap.Create(kDataType_String, false, scriptObj->GetModIndex());
			g_ArrayMap.SetElementFormID(innerArr, "item", data->pObj ? data->pObj->GetFormID() : 0);
			g_ArrayMap.SetElementNumber(innerArr, "count", (double)data->i_count);
			g_ArrayMap.SetElementArray(arr, idx, innerArr);
			idx++;
		}
	}

	return true;
}

static bool ChangeCurrentCharge(COMMAND_ARGS, bool bMod)
{
	float val = 0;
	if (thisObj && ExtractArgs(PASS_EXTRACT_ARGS, &val))
	{
		TESEnchantableForm* ench = dynamic_cast<TESEnchantableForm*>((TESForm*)thisObj->GetObjectReference());
		if (ench)
		{
			ExtraDataList* xList = thisObj->GetExtra();
			ExtraCharge* xCharge = (ExtraCharge*)xList->GetExtraData(EXTRA_CHARGE);
			float maxCharge = ench->GetFormEnchantmentAmount();
			float curCharge = xCharge ? xCharge->fCharge : maxCharge;
			float nuCharge = bMod ? val + curCharge : val;

			if (nuCharge == maxCharge)
			{
				if (xCharge)
				{
					xList->RemoveExtra(xCharge, true);
					result = 1;
				}
			}
			else if (nuCharge <= maxCharge && nuCharge >= 0)
			{
				if (xCharge)
					xCharge->fCharge = nuCharge;
				else
					xList->AddExtra(new ExtraCharge(nuCharge));
				result = 1;
			}
		}
	}

	return true;
}

static bool Cmd_SetCurrentCharge_Execute(COMMAND_ARGS)
{
	return ChangeCurrentCharge(PASS_COMMAND_ARGS, false);
}

static bool Cmd_ModCurrentCharge_Execute(COMMAND_ARGS)
{
	return ChangeCurrentCharge(PASS_COMMAND_ARGS, true);
}

// OBSE's Actor::GetEquippedEntryDataList: one element per worn stack
static std::vector<ItemChange*> GetEquippedEntryDataList(Actor* actor)
{
	std::vector<ItemChange*> itemList;
	InventoryChanges* xChanges = GetChanges(actor);
	if (xChanges) {
		for (EntryList* n = xChanges->pListofChanges; n; n = n->GetNext()) {
			ItemChange* entry = n->GetItem();
			if (!entry || !EntryExtend(entry) || !EntryType(entry))
				continue;
			for (XList* x = EntryExtend(entry); x; x = x->GetNext())
				if (x->GetItem() && IsWorn(x->GetItem()))
					itemList.push_back(entry);
		}
	}
	return itemList;
}

static bool Cmd_EquipItem2_Execute(COMMAND_ARGS)
{
	// forces onEquip block to run

	Actor* actor = dynamic_cast<Actor*>(thisObj);
	if (actor) {
		std::vector<ItemChange*> preList = GetEquippedEntryDataList(actor);
		Cmd_EquipItem_Execute(PASS_COMMAND_ARGS);
		std::vector<ItemChange*> postList = GetEquippedEntryDataList(actor);

		// what was equipped (if anything)?
		for (UInt32 i = 0; i < postList.size(); i++) {
			if (std::find(preList.begin(), preList.end(), postList[i]) == preList.end()) {
				ItemChange* data = postList[i];
				XList* extend = EntryExtend(data);
				if (extend && extend->GetItem()) {
					// mark the event
					Script::SetActionFlag(actor, extend->GetItem(), ScriptEventMask::kEvent_OnEquip);
				}
				break;
			}
		}
	}

	return true;
}

static bool Cmd_EquipItem2NS_Execute(COMMAND_ARGS)
{
	ToggleUIMessages(false);
	Cmd_EquipItem2_Execute(PASS_COMMAND_ARGS);
	ToggleUIMessages(true);

	return true;
}

static bool Cmd_EquipMe_Execute(COMMAND_ARGS)
{
	Actor* owner = dynamic_cast<Actor*>(contObj);
	if (thisObj) {
		if (owner) {
			owner->EquipObject(thisObj->GetObjectReference(), 1, thisObj->GetExtra(), true, false);
		}
		else {	// inventory reference?
			InventoryReference* iref = InventoryReference::GetForRefID(thisObj->GetFormID());
			if (iref) {
				iref->SetEquipped(true);
			}
		}
	}

	return true;
}

static bool Cmd_UnequipMe_Execute(COMMAND_ARGS)
{
	Actor* owner = dynamic_cast<Actor*>(contObj);
	if (thisObj) {
		if (owner) {
			owner->UnEquipObject(thisObj->GetObjectReference(), 1, thisObj->GetExtra(), false, false, false);
		}
		else {
			InventoryReference* iref = InventoryReference::GetForRefID(thisObj->GetFormID());
			if (iref) {
				iref->SetEquipped(false);
			}
		}
	}

	return true;
}

static bool Cmd_IsEquipped_Execute(COMMAND_ARGS)
{
	result = 0;
	if (thisObj) {
		result = thisObj->GetExtra()->GetExtraData(EXTRA_WORN) != NULL ? 1.0 : 0.0;
	}

	return true;
}

// runs cmd with Actor::GetPickUpSoundName returning no sound
static bool OverrideGameSounds_Execute(Cmd_Execute cmd, COMMAND_ARGS)
{
	bool bWasSuppressed = g_obseSuppressPickUpSound;
	g_obseSuppressPickUpSound = true;
	bool cmdResult = cmd(PASS_COMMAND_ARGS);
	g_obseSuppressPickUpSound = bWasSuppressed;

	return cmdResult;
}

static bool Cmd_EquipItemSilent_Execute(COMMAND_ARGS)
{
	return OverrideGameSounds_Execute(Cmd_EquipItemNS_Execute, PASS_COMMAND_ARGS);
}

static bool Cmd_UnequipItemSilent_Execute(COMMAND_ARGS)
{
	return OverrideGameSounds_Execute(Cmd_UnequipItemNS_Execute, PASS_COMMAND_ARGS);
}

static bool Cmd_GetEquippedTorchTimeLeft_Execute(COMMAND_ARGS)
{
	result = -1.0;
	if (!thisObj)
		return true;
	feGetCurrentValue getCurrentVal(kVal_TimeLeft);
	FindEquipped(thisObj, kSlot_Torch, &getCurrentVal, result);
	return true;
}

static bool Cmd_SetGoldValue_T_Execute(COMMAND_ARGS)
{
	result = 0.0;
	UInt32 val = 0;
	TESForm* form = NULL;
	if (ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &val, &form)) {
		if (!form && thisObj) {
			form = ((TESForm*)thisObj->GetObjectReference());
		}

		if (form) {
			switch (form->GetFormType()) {
				case kFormType_Ingredient:
					{
						IngredientItem* ingred = dynamic_cast<IngredientItem*>(form);
						if (ingred) {
							IngredientValue(ingred) = val;
							result = 1.0;
						}
					}
					break;
				case kFormType_AlchemyItem:
					{
						AlchemyItem* alch = dynamic_cast<AlchemyItem*>(form);
						if (alch) {
							AlchemySetGoldValue(alch, val);
							result = 1.0;
						}
					}
					break;
				default:
					{
						TESValueForm* valueForm = dynamic_cast<TESValueForm*>(form);
						if (valueForm) {
							OBSEAccess::TESValueForm_iValue(valueForm) = val;
							result = 1.0;
						}
					}
			}
		}
	}

	return true;
}

#endif

CommandInfo kCommandInfo_GetNumItems =
{
	"GetNumItems",
	"gni",
	0,
	"return the number of items in an object's inventory",
	1,
	0,
	NULL,
	HANDLER(Cmd_GetNumItems_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetInventoryItemType =
{
	"GetInventoryItemType",
	"giit",
	0,
	"returns a ref to the type of the inventory item",
	1,
	1,
	kParams_OneInt,
	HANDLER(Cmd_GetInventoryItemType_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetInventoryObject =
{
	"GetInventoryObject",
	"GetInvObj",
	0,
	"returns the base object for the item in the specified inventory index",
	1,
	1,
	kParams_OneInt,
	HANDLER(Cmd_GetInventoryItemType_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetEquipmentSlotType =
{
	"GetEquipmentSlotType",
	"gest",
	0,
	"returns a ref to the type of the specified equipment slot",
	1,
	1,
	kParams_OneInt,
	HANDLER(Cmd_GetEquipmentSlotType_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetEquippedObject =
{
	"GetEquippedObject",
	"GetEqObj",
	0,
	"returns the base object of the item in the specified equipment slot",
	1,
	1,
	kParams_OneInt,
	HANDLER(Cmd_GetEquipmentSlotType_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_GetEquipmentSlotMask[2] =
{
	{	"int", kParamType_Integer, 0 },
	{	"int (optional)", kParamType_Integer, 1 },
};

CommandInfo kCommandInfo_GetEquipmentSlotMask =
{
	"GetEquipmentSlotMask",
	"",
	0,
	"returns a ref to the type of the specified equipment slot, selected by bitfield comparison",
	1,
	2,
	kParams_GetEquipmentSlotMask,
	HANDLER(Cmd_GetEquipmentSlotMask_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_GetObjectValue[2] =
{
	{	"int", kParamType_Integer, 0 },
	{	"int", kParamType_InventoryObject, 1 },
};

CommandInfo kCommandInfo_GetObjectValue =
{
	"GetObjectValue",
	"GetOV",
	0,
	"returns the specified value of the base object passed in",
	0,
	2,
	kParams_GetObjectValue,
	HANDLER(Cmd_GetObjectValue_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCurrentValue =
{
	"GetCurrentValue",
	"GetCV",
	0,
	"returns the current specified value of the reference",
	1,
	1,
	kParams_OneInt,
	HANDLER(Cmd_GetCurrentValue_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetBaseObject =
{
	"GetBaseObject",
	"GetBO",
	0,
	"returns the base object type of the reference",
	1,
	0,
	NULL,
	HANDLER(Cmd_GetBaseObject_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetType =
{
	"GetObjectType",
	"GetOT",
	0,
	"returns the type id of the specified object or the reference on which it was called",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_GetType_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsWeapon =
{
	"IsWeapon",
	"IsWEAP",
	0,
	"returns 1 if the specified base object is a weapon and 0 if it is not",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_IsWeapon_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsAmmo =
{
	"IsAmmo",
	"IsAmmo",
	0,
	"returns 1 if the specified base object is ammo and 0 if it is not",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_IsAmmo_Execute),
	Cmd_Default_Parse,
	HANDLER_EVAL(Cmd_IsAmmo_Eval),
	1
};

CommandInfo kCommandInfo_IsArmor =
{
	"IsArmor",
	"IsARMO",
	0,
	"returns 1 if the specified base object is armor and 0 if it is not",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_IsArmor_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsClothing =
{
	"IsClothing",
	"IsClot",
	0,
	"returns 1 if the specified base object is clothing and 0 if it is not",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_IsClothing_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsBook =
{
	"IsBook",
	"IsBook",
	0,
	"returns 1 if the specified base object is a book and 0 if it is not",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_IsBook_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsIngredient =
{
	"IsIngredient",
	"IsIngred",
	0,
	"returns 1 if the specified base object is an ingredient and 0 if it is not",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_IsIngredient_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsContainer =
{
	"IsContainer",
	"IsCont",
	0,
	"returns 1 if the specified base object is a container and 0 if it is not",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_IsContainer_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsKey =
{
	"IsKey",
	"IsKey",
	0,
	"returns 1 if the specified base object is a key and 0 if it is not",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_IsKey_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsAlchemyItem =
{
	"IsAlchemyItem",
	"IsPotion",
	0,
	"returns 1 if the specified base object is an alchemy item and 0 if it is not",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_IsAlchemyItem_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsApparatus =
{
	"IsApparatus",
	"IsAPPA",
	0,
	"returns 1 if the specified base object is an alchemy item and 0 if it is not",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_IsApparatus_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsSoulGem =
{
	"IsSoulGem",
	"IsGem",
	0,
	"returns 1 if the specified base object is a soul gem and 0 if it is not",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_IsSoulGem_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsSigilStone =
{
	"IsSigilStone",
	"IsSigil",
	0,
	"returns 1 if the specified base object is a sigil stone and 0 if it is not",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_IsSigilStone_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsDoor =
{
	"IsDoor",
	"IsDoor",
	0,
	"returns 1 if the specified base object is a door and 0 if it is not",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_IsDoor_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsActivator =
{
	"IsActivator",
	"IsACTI",
	0,
	"returns 1 if the specified base object is an activator and 0 if it is not",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_IsActivator_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsLight =
{
	"IsLight",
	"IsLIGH",
	0,
	"returns 1 if the specified base object is a light and 0 if it is not",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_IsLight_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsMiscItem =
{
	"IsMiscItem",
	"IsMisc",
	0,
	"returns 1 if the specified base object is a misc item and 0 if it is not",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_IsMiscItem_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsFurniture =
{
	"IsFurniture",
	"IsFurn",
	0,
	"returns 1 if the specified base object is furniture and 0 if it is not",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_IsFurniture_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_GetECV[2] =
{
	{	"value", kParamType_Integer, 0 },
	{	"slot", kParamType_Integer, 0 },
};

CommandInfo kCommandInfo_GetEquippedCurrentValue =
{
	"GetEquippedCurrentValue",
	"GetECV",
	0,
	"returns the current specified value for the given equipment slot",
	1,
	2,
	kParams_GetECV,
	HANDLER(Cmd_GetEquippedCurrentValue_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetEquippedObjectValue =
{
	"GetEquippedObjectValue",
	"GetEOV",
	0,
	"returns the specified base object value for the given equipment slot",
	1,
	2,
	kParams_GetECV,
	HANDLER(Cmd_GetEquippedObjectValue_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

#if 0
static ParamInfo kParams_SetECV[3] =
{
	{	"which value", kParamType_Integer, 0 },
	{	"float", kParamType_Float, 0 },
	{	"slot", kParamType_Integer, 0 },
};

CommandInfo kCommandInfo_SetEquippedCurrentValue =
{
	"SetEquippedCurrentValue",
	"SetECV",
	0,
	"sets the specified current value on the given equipment slot",
	1,
	3,
	kParams_SetECV,
	HANDLER(Cmd_SetEquippedCurrentValue_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetEquippedObjectValue =
{
	"SetEquippedObjectValue",
	"SetEOV",
	0,
	"sets the specified base value on the given equipment slot",
	1,
	3,
	kParams_SetECV,
	HANDLER(Cmd_SetEquippedObjectValue_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_SetModOV[4] =
{
	{	"which value", kParamType_Integer, 0 },
	{	"value", kParamType_Float, 0 },
	{	"magic item", kParamType_MagicItem, 0 },
	{	"type", kParamType_InventoryObject, 1}
};

CommandInfo kCommandInfo_SetObjectValue =
{
	"SetObjectValue",
	"SetOV",
	0,
	"sets the specified base value on the calling reference or passed object",
	0,
	4,
	kParams_SetModOV,
	HANDLER(Cmd_SetObjectValue_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_ModObjectValue =
{
	"ModObjectValue",
	"ModOV",
	0,
	"sets the specified base value on the calling reference or passed object",
	0,
	4,
	kParams_SetModOV,
	HANDLER(Cmd_ModObjectValue_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_TestSetObjectValue =
{
	"TestSetObjectValue",
	"TestSetOV",
	0,
	"sets the specified base value on the calling reference or passed object",
	0,
	4,
	kParams_SetModOV,
	HANDLER(Cmd_TestSetObjectValue_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_TestModObjectValue =
{
	"TestModObjectValue",
	"TestModOV",
	0,
	"sets the specified base value on the calling reference or passed object",
	0,
	4,
	kParams_SetModOV,
	HANDLER(Cmd_TestModObjectValue_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};
#endif

CommandInfo kCommandInfo_SetCurrentHealth =
{
	"SetCurrentHealth",
	"SetCHealth",
	0,
	"sets the current health to the specified value",
	0,
	1,
	kParams_OneFloat,
	HANDLER(Cmd_SetCurrentHealth_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_SetModObjectFloat[2] =
{
	{	"value", kParamType_Float, 0 },
	{	"type", kParamType_InventoryObject, 1}
};

static ParamInfo kParams_SetObjectInteger[2] =
{
	{	"value", kParamType_Integer, 0 },
	{	"type", kParamType_InventoryObject, 1}
};

static ParamInfo kParams_SetObjectMagicItem[2] =
{
	{	"value", kParamType_MagicItem, 0 },
	{	"type", kParamType_InventoryObject, 1}
};

static ParamInfo kParams_SetObjectString[2] =
{
	{	"value", kParamType_String, 0 },
	{	"type", kParamType_InventoryObject, 1}
};

static ParamInfo kParams_CopyObjectPath[2] =
{
	{	"src", kParamType_InventoryObject, 0},
	{	"dest", kParamType_InventoryObject, 1}
};

static ParamInfo kParams_SetEquippedInt[2] =
{
	{	"value", kParamType_Integer, 0 },
	{	"slot", kParamType_Integer, 0}
};

static ParamInfo kParams_ModEquippedFloat[2] =
{
	{	"value", kParamType_Float, 0 },
	{	"slot", kParamType_Integer, 0}
};

// Weight
CommandInfo kCommandInfo_GetWeight =
{
	"GetWeight",
	"",
	0,
	"returns the specified value of the base object passed in",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_GetWeight_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetWeight =
{
	"SetWeight",
	"",
	0,
	"Set the weight of the specified object or object reference.",
	0,
	2,
	kParams_SetModObjectFloat,
	HANDLER(Cmd_SetWeight_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_ModWeight =
{
	"ModWeight",
	"",
	0,
	"Modifies the weight of the specified object or object reference by the passed amount.",
	0,
	2,
	kParams_SetModObjectFloat,
	HANDLER(Cmd_ModWeight_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// Gold value
CommandInfo kCommandInfo_GetGoldValue =
{
	"GetGoldValue",
	"",
	0,
	"returns the fold value of the object or calling reference",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_GetGoldValue_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetGoldValue =
{
	"SetGoldValue",
	"",
	0,
	"Sets the weight of the specified object or object reference.",
	0,
	2,
	kParams_SetObjectInteger,
	HANDLER(Cmd_SetGoldValue_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_ModGoldValue =
{
	"ModGoldValue",
	"",
	0,
	"Modifies the weight of the specified object or object reference by the passed amount.",
	0,
	2,
	kParams_SetModObjectFloat,
	HANDLER(Cmd_ModGoldValue_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// Health
CommandInfo kCommandInfo_GetObjectHealth =
{
	"GetObjectHealth",
	"",
	0,
	"returns the health of the object or calling reference",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_GetObjectHealth_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetObjectHealth =
{
	"SetObjectHealth",
	"",
	0,
	"Sets the health of the specified object or object reference.",
	0,
	2,
	kParams_SetObjectInteger,
	HANDLER(Cmd_SetObjectHealth_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_ModObjectHealth =
{
	"ModObjectHealth",
	"",
	0,
	"Modifies the health of the specified object or object reference by the passed amount.",
	0,
	2,
	kParams_SetModObjectFloat,
	HANDLER(Cmd_ModObjectHealth_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// GetCurrentHealth
// SetCurrentHealth
// ModCurrentHealth

// EquipmentSlot
CommandInfo kCommandInfo_GetEquipmentSlot =
{
	"GetEquipmentSlot",
	"",
	0,
	"returns the equipment slot of the object or calling reference",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_GetEquipmentSlot_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetEquipmentSlot =
{
	"SetEquipmentSlot",
	"",
	0,
	"Sets the health of the specified object or object reference.",
	0,
	2,
	kParams_SetObjectInteger,
	HANDLER(Cmd_SetEquipmentSlot_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// Enchantment Charge
CommandInfo kCommandInfo_GetObjectCharge =
{
	"GetObjectCharge",
	"",
	0,
	"returns the enchantment charge of the object or calling reference",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_GetObjectCharge_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetObjectCharge =
{
	"SetObjectCharge",
	"",
	0,
	"Sets the enchantment charge of the specified object or object reference.",
	0,
	2,
	kParams_SetObjectInteger,
	HANDLER(Cmd_SetObjectCharge_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_ModObjectCharge =
{
	"ModObjectCharge",
	"",
	0,
	"Modifies the enchantment charge of the specified object or object reference by the passed amount.",
	0,
	2,
	kParams_SetModObjectFloat,
	HANDLER(Cmd_ModObjectCharge_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

//	GetCurrentEnchantentCharge
//	SetCurrentEnchantmentCharge	int
//	ModCurrentEnchantmentCharge	int

// Quest Item
CommandInfo kCommandInfo_IsQuestItem =
{
	"IsQuestItem",
	"",
	0,
	"returns 1 if the object or calling reference is a quest item",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_IsQuestItem_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetQuestItem =
{
	"SetQuestItem",
	"",
	0,
	"Sets whether the specified object or object reference is a quest item.",
	0,
	2,
	kParams_SetObjectInteger,
	HANDLER(Cmd_SetQuestItem_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// Enchantment
CommandInfo kCommandInfo_GetEnchantment =
{
	"GetEnchantment",
	"",
	0,
	"returns any enchantment of the object or calling reference",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_GetEnchantment_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetEnchantment =
{
	"SetEnchantment",
	"",
	0,
	"Sets the enchantment of the specified object or object reference.",
	0,
	2,
	kParams_SetObjectMagicItem,
	HANDLER(Cmd_SetEnchantment_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_RemoveEnchantment =
{
	"RemoveEnchantment",
	"",
	0,
	"removes and returns the enchantment on the calling object or reference",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_RemoveEnchantment_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// Attack Damage
CommandInfo kCommandInfo_GetAttackDamage =
{
	"GetAttackDamage",
	"",
	0,
	"returns the attack damage of the object or calling reference",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_GetAttackDamage_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetAttackDamage =
{
	"SetAttackDamage",
	"",
	0,
	"Sets the attack damage of the specified object or object reference.",
	0,
	2,
	kParams_SetObjectInteger,
	HANDLER(Cmd_SetAttackDamage_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_ModAttackDamage =
{
	"ModAttackDamage",
	"",
	0,
	"Modifies the attack damage of the specified object or object reference by the passed amount.",
	0,
	2,
	kParams_SetModObjectFloat,
	HANDLER(Cmd_ModAttackDamage_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// Weapon Reach
CommandInfo kCommandInfo_GetWeaponReach =
{
	"GetWeaponReach",
	"",
	0,
	"returns the weapon reach of the specified object or object reference.",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_GetWeaponReach_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetWeaponReach =
{
	"SetWeaponReach",
	"",
	0,
	"Set the weapon reach of the specified object or object reference.",
	0,
	2,
	kParams_SetModObjectFloat,
	HANDLER(Cmd_SetWeaponReach_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_ModWeaponReach =
{
	"ModWeaponReach",
	"",
	0,
	"Modifies the weapon reach of the specified object or object reference by the passed amount.",
	0,
	2,
	kParams_SetModObjectFloat,
	HANDLER(Cmd_ModWeaponReach_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// Weapon Speed
CommandInfo kCommandInfo_GetWeaponSpeed =
{
	"GetWeaponSpeed",
	"",
	0,
	"returns the weapon speed of the object or reference.",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_GetWeaponSpeed_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetWeaponSpeed =
{
	"SetWeaponSpeed",
	"",
	0,
	"Set the weapon speed of the specified object or object reference.",
	0,
	2,
	kParams_SetModObjectFloat,
	HANDLER(Cmd_SetWeaponSpeed_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_ModWeaponSpeed =
{
	"ModWeaponSpeed",
	"",
	0,
	"Modifies the weapon speed of the specified object or object reference by the passed amount.",
	0,
	2,
	kParams_SetModObjectFloat,
	HANDLER(Cmd_ModWeaponSpeed_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// Weapon Type
CommandInfo kCommandInfo_GetWeaponType =
{
	"GetWeaponType",
	"",
	0,
	"returns the weapon type of the object or calling reference.",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_GetWeaponType_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetWeaponType =
{
	"SetWeaponType",
	"",
	0,
	"Sets the weapon type of the specified object or object reference.",
	0,
	2,
	kParams_SetObjectInteger,
	HANDLER(Cmd_SetWeaponType_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// Ignores Resistance
CommandInfo kCommandInfo_GetIgnoresResistance =
{
	"GetIgnoresResistance",
	"",
	0,
	"returns 1 if the object or calling reference ignores weapon resistance.",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_GetIgnoresResistance_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetIgnoresResistance =
{
	"SetIgnoresResistance",
	"",
	0,
	"Sets the ingores Resistance of the specified object or object reference.",
	0,
	2,
	kParams_SetObjectInteger,
	HANDLER(Cmd_SetIgnoresResistance_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// GetCurrentWeaponPoision
// SetCurrentWeaponPoison ref

// Armor Rating
CommandInfo kCommandInfo_GetArmorAR =
{
	"GetArmorAR",
	"",
	0,
	"returns the armor rating of the object or calling reference",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_GetArmorAR_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetArmorAR =
{
	"SetArmorAR",
	"",
	0,
	"Sets the armor rating of the specified object or object reference.",
	0,
	2,
	kParams_SetObjectInteger,
	HANDLER(Cmd_SetArmorAR_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_ModArmorAR =
{
	"ModArmorAR",
	"",
	0,
	"Modifies the armor rating of the specified object or object reference by the passed amount.",
	0,
	2,
	kParams_SetModObjectFloat,
	HANDLER(Cmd_ModArmorAR_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// Armor Type
CommandInfo kCommandInfo_GetArmorType =
{
	"GetArmorType",
	"",
	0,
	"returns the armor type of the object or calling reference.",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_GetArmorType_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetArmorType =
{
	"SetArmorType",
	"",
	0,
	"Sets the armor type of the specified object or object reference.",
	0,
	2,
	kParams_SetObjectInteger,
	HANDLER(Cmd_SetArmorType_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// Soul Level
CommandInfo kCommandInfo_SoulLevel =
{
	"GetSoulLevel",
	"",
	0,
	"returns the soul level of the object or calling reference.",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_GetSoulLevel_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetSoulLevel =
{
	"SetSoulLevel",
	"",
	0,
	"Sets the soul level of the specified object or object reference.",
	0,
	2,
	kParams_SetObjectInteger,
	HANDLER(Cmd_SetSoulLevel_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// SoulGem Capacity
CommandInfo kCommandInfo_GetSoulGemCapacity =
{
	"GetSoulGemCapacity",
	"",
	0,
	"returns the soul gem capacity of the object or calling reference.",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_GetSoulGemCapacity_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetSoulGemCapacity =
{
	"SetSoulGemCapacity",
	"",
	0,
	"Sets the soul gem capacity of the specified object or object reference.",
	0,
	2,
	kParams_SetObjectInteger,
	HANDLER(Cmd_SetSoulGemCapacity_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsFood =
{
	"IsFood",
	"",
	0,
	"returns 1 if specified object or object reference is food.",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_IsFood_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// Set is Food
CommandInfo kCommandInfo_SetIsFood =
{
	"SetIsFood",
	"",
	0,
	"Sets the is food of the specified object or object reference.",
	0,
	2,
	kParams_SetObjectInteger,
	HANDLER(Cmd_SetIsFood_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsPlayable =
{
	"IsPlayable",
	"",
	0,
	"returns 1 if specified clothing or armor is playable.",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_IsPlayable_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsPlayable2 =
{
	"IsPlayable2",
	"",
	0,
	"returns 1 unless the object is clothing marked as unplayable",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_IsPlayable2_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// Set is Food
CommandInfo kCommandInfo_SetPlayable =
{
	"SetIsPlayable",
	"",
	0,
	"sets whether the specified clothing or armor is playable.",
	0,
	2,
	kParams_SetObjectInteger,
	HANDLER(Cmd_SetIsPlayable_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsPoison =
{
	"IsPoison",
	"",
	0,
	"returns 1 if specified object or object reference is poison.",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_IsPoison_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// SetName
CommandInfo kCommandInfo_SetName =
{
	"SetName",
	"",
	0,
	"Sets the name of the specified object or object reference.",
	0,
	2,
	kParams_SetObjectString,
	HANDLER(Cmd_SetName_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// CompareName
CommandInfo kCommandInfo_CompareName =
{
	"CompareName",
	"NameIncludes",
	0,
	"returns 1 if the name of the specified object or object reference includes the passed string.",
	0,
	2,
	kParams_SetObjectString,
	HANDLER(Cmd_CompareName_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// CopyName
CommandInfo kCommandInfo_CopyName =
{
	"CopyName",
	"",
	0,
	"copies the name of one object to another",
	0,
	2,
	kParams_CopyObjectPath,
	HANDLER(Cmd_CopyName_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// ModName
CommandInfo kCommandInfo_ModName =
{
	"ModName",
	"",
	0,
	"Modifies the name of the specified object or object reference.",
	0,
	2,
	kParams_SetObjectString,
	HANDLER(Cmd_ModName_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// AppendToName
CommandInfo kCommandInfo_AppendToName =
{
	"AppendToName",
	"",
	0,
	"appends a string to the name of the specified object or object reference.",
	0,
	2,
	kParams_SetObjectString,
	HANDLER(Cmd_AppendToName_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// SetModelPath
CommandInfo kCommandInfo_SetModelPath =
{
	"SetModelPath",
	"",
	0,
	"Sets the model path of the specified object or object reference.",
	0,
	2,
	kParams_SetObjectString,
	HANDLER(Cmd_SetModelPath_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// ModModelPath
CommandInfo kCommandInfo_ModModelPath =
{
	"ModModelPath",
	"",
	0,
	"Modifies the model path of the specified object or object reference.",
	0,
	2,
	kParams_SetObjectString,
	HANDLER(Cmd_ModModelPath_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// CompareModelPath
CommandInfo kCommandInfo_CompareModelPath =
{
	"CompareModelPath",
	"ModelPathIncludes",
	0,
	"Returns 1 if the given string is part of the model path.",
	0,
	2,
	kParams_SetObjectString,
	HANDLER(Cmd_CompareModelPath_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// CopyModelPath
CommandInfo kCommandInfo_CopyModelPath =
{
	"CopyModelPath",
	"",
	0,
	"copies the model path from one object to another",
	0,
	2,
	kParams_CopyObjectPath,
	HANDLER(Cmd_CopyModelPath_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// SetIconPath
CommandInfo kCommandInfo_SetIconPath =
{
	"SetIconPath",
	"",
	0,
	"Sets the icon path of the specified object or object reference.",
	0,
	2,
	kParams_SetObjectString,
	HANDLER(Cmd_SetIconPath_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// ModIconPath
CommandInfo kCommandInfo_ModIconPath =
{
	"ModIconPath",
	"",
	0,
	"Modifies the icon path of the specified object or object reference.",
	0,
	2,
	kParams_SetObjectString,
	HANDLER(Cmd_ModIconPath_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// CompareIconPath
CommandInfo kCommandInfo_CompareIconPath =
{
	"CompareIconPath",
	"IconPathIncludes",
	0,
	"Returns 1 if the given string is part of the icon path.",
	0,
	2,
	kParams_SetObjectString,
	HANDLER(Cmd_CompareIconPath_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// CopyIconPath
CommandInfo kCommandInfo_CopyIconPath =
{
	"CopyIconPath",
	"",
	0,
	"copies the icon path from one object to another",
	0,
	2,
	kParams_CopyObjectPath,
	HANDLER(Cmd_CopyIconPath_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// SetMaleBipedPath
CommandInfo kCommandInfo_SetMaleBipedPath =
{
	"SetMaleBipedPath",
	"",
	0,
	"Sets the male biped path of the specified object or object reference.",
	0,
	2,
	kParams_SetObjectString,
	HANDLER(Cmd_SetMaleBipedPath_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// ModMaleBipedPath
CommandInfo kCommandInfo_ModMaleBipedPath =
{
	"ModMaleBipedPath",
	"",
	0,
	"Modifies the male biped path of the specified object or object reference.",
	0,
	2,
	kParams_SetObjectString,
	HANDLER(Cmd_ModMaleBipedPath_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// CompareMaleBipedPath
CommandInfo kCommandInfo_CompareMaleBipedPath =
{
	"CompareMaleBipedPath",
	"MaleBipedPathIncludes",
	0,
	"Returns 1 if the given string is part of the MaleBiped path.",
	0,
	2,
	kParams_SetObjectString,
	HANDLER(Cmd_CompareMaleBipedPath_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// CopyMaleBipedPath
CommandInfo kCommandInfo_CopyMaleBipedPath =
{
	"CopyMaleBipedPath",
	"",
	0,
	"",
	0,
	2,
	kParams_CopyObjectPath,
	HANDLER(Cmd_CopyMaleBipedPath_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// SetFemaleBipedPath
CommandInfo kCommandInfo_SetFemaleBipedPath =
{
	"SetFemaleBipedPath",
	"",
	0,
	"Sets the female biped path of the specified object or object reference.",
	0,
	2,
	kParams_SetObjectString,
	HANDLER(Cmd_SetFemaleBipedPath_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// ModFemaleBipedPath
CommandInfo kCommandInfo_ModFemaleBipedPath =
{
	"ModFemaleBipedPath",
	"",
	0,
	"Modifies the Female biped path of the specified object or object reference.",
	0,
	2,
	kParams_SetObjectString,
	HANDLER(Cmd_ModFemaleBipedPath_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// CompareFemaleBipedPath
CommandInfo kCommandInfo_CompareFemaleBipedPath =
{
	"CompareFemaleBipedPath",
	"FemaleBipedPathIncludes",
	0,
	"Returns 1 if the given string is part of the FemaleBiped path.",
	0,
	2,
	kParams_SetObjectString,
	HANDLER(Cmd_CompareFemaleBipedPath_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// CopyFemaleBipedPath
CommandInfo kCommandInfo_CopyFemaleBipedPath =
{
	"CopyFemaleBipedPath",
	"",
	0,
	"",
	0,
	2,
	kParams_CopyObjectPath,
	HANDLER(Cmd_CopyFemaleBipedPath_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// SetMaleGroundPath
CommandInfo kCommandInfo_SetMaleGroundPath =
{
	"SetMaleGroundPath",
	"",
	0,
	"Sets the male ground path of the specified object or object reference.",
	0,
	2,
	kParams_SetObjectString,
	HANDLER(Cmd_SetMaleGroundPath_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// ModMaleGroundPath
CommandInfo kCommandInfo_ModMaleGroundPath =
{
	"ModMaleGroundPath",
	"",
	0,
	"Modifies the male Ground path of the specified object or object reference.",
	0,
	2,
	kParams_SetObjectString,
	HANDLER(Cmd_ModMaleGroundPath_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// CompareMaleGroundPath
CommandInfo kCommandInfo_CompareMaleGroundPath =
{
	"CompareMaleGroundPath",
	"MaleGroundPathIncludes",
	0,
	"Returns 1 if the given string is part of the MaleGround path.",
	0,
	2,
	kParams_SetObjectString,
	HANDLER(Cmd_CompareMaleGroundPath_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// CopyMaleGroundPath
CommandInfo kCommandInfo_CopyMaleGroundPath =
{
	"CopyMaleGroundPath",
	"",
	0,
	"",
	0,
	2,
	kParams_CopyObjectPath,
	HANDLER(Cmd_CopyMaleGroundPath_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// SetFemaleGroundPath
CommandInfo kCommandInfo_SetFemaleGroundPath =
{
	"SetFemaleGroundPath",
	"",
	0,
	"Sets the female ground path of the specified object or object reference.",
	0,
	2,
	kParams_SetObjectString,
	HANDLER(Cmd_SetFemaleGroundPath_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// ModFemaleGroundPath
CommandInfo kCommandInfo_ModFemaleGroundPath =
{
	"ModFemaleGroundPath",
	"",
	0,
	"Modifies the Female Ground path of the specified object or object reference.",
	0,
	2,
	kParams_SetObjectString,
	HANDLER(Cmd_ModFemaleGroundPath_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// CompareFemaleGroundPath
CommandInfo kCommandInfo_CompareFemaleGroundPath =
{
	"CompareFemaleGroundPath",
	"FemaleGroundPathIncludes",
	0,
	"Returns 1 if the given string is part of the FemaleGround path.",
	0,
	2,
	kParams_SetObjectString,
	HANDLER(Cmd_CompareFemaleGroundPath_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// CopyFemaleGroundPath
CommandInfo kCommandInfo_CopyFemaleGroundPath =
{
	"CopyFemaleGroundPath",
	"",
	0,
	"",
	0,
	2,
	kParams_CopyObjectPath,
	HANDLER(Cmd_CopyFemaleGroundPath_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// SetMaleIconPath
CommandInfo kCommandInfo_SetMaleIconPath =
{
	"SetMaleIconPath",
	"",
	0,
	"Sets the male icon path of the specified object or object reference.",
	0,
	2,
	kParams_SetObjectString,
	HANDLER(Cmd_SetMaleIconPath_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// ModMaleIconPath
CommandInfo kCommandInfo_ModMaleIconPath =
{
	"ModMaleIconPath",
	"",
	0,
	"Modifies the male Icon path of the specified object or object reference.",
	0,
	2,
	kParams_SetObjectString,
	HANDLER(Cmd_ModMaleIconPath_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// CompareMaleIconPath
CommandInfo kCommandInfo_CompareMaleIconPath =
{
	"CompareMaleIconPath",
	"MaleIconPathIncludes",
	0,
	"Returns 1 if the given string is part of the MaleIcon path.",
	0,
	2,
	kParams_SetObjectString,
	HANDLER(Cmd_CompareMaleIconPath_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// CopyMaleIconPath
CommandInfo kCommandInfo_CopyMaleIconPath =
{
	"CopyMaleIconPath",
	"",
	0,
	"",
	0,
	2,
	kParams_CopyObjectPath,
	HANDLER(Cmd_CopyMaleIconPath_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// SetFemaleIconPath
CommandInfo kCommandInfo_SetFemaleIconPath =
{
	"SetFemaleIconPath",
	"",
	0,
	"Sets the female icon path of the specified object or object reference.",
	0,
	2,
	kParams_SetObjectString,
	HANDLER(Cmd_SetFemaleIconPath_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// ModFemaleIconPath
CommandInfo kCommandInfo_ModFemaleIconPath =
{
	"ModFemaleIconPath",
	"",
	0,
	"Modifies the Female Icon path of the specified object or object reference.",
	0,
	2,
	kParams_SetObjectString,
	HANDLER(Cmd_ModFemaleIconPath_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// CompareFemaleIconPath
CommandInfo kCommandInfo_CompareFemaleIconPath =
{
	"CompareFemaleIconPath",
	"FemaleIconPathIncludes",
	0,
	"Returns 1 if the given string is part of the FemaleIcon path.",
	0,
	2,
	kParams_SetObjectString,
	HANDLER(Cmd_CompareFemaleIconPath_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// CopyFemaleIconPath
CommandInfo kCommandInfo_CopyFemaleIconPath =
{
	"CopyFemaleIconPath",
	"",
	0,
	"",
	0,
	2,
	kParams_CopyObjectPath,
	HANDLER(Cmd_CopyFemaleIconPath_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// GetEquippedCurrentHealth
CommandInfo kCommandInfo_GetEquippedCurrentHealth =
{
	"GetEquippedCurrentHealth",
	"GetECHealth",
	0,
	"returns the current health of the actor's specified equipment slot",
	1,
	1,
	kParams_OneInt,
	HANDLER(Cmd_GetEquippedCurrentHealth_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// SetEquippedCurrentHealth
CommandInfo kCommandInfo_SetEquippedCurrentHealth =
{
	"SetEquippedCurrentHealth",
	"SetECHealth",
	0,
	"Sets the health of the item in the specified equipment slot",
	1,
	2,
	kParams_SetEquippedInt,
	HANDLER(Cmd_SetEquippedCurrentHealth_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// ModEquippedCurrentHealth
CommandInfo kCommandInfo_ModEquippedCurrentHealth =
{
	"ModEquippedCurrentHealth",
	"ModECHealth",
	0,
	"modifies the health of the item in the specified equipment slot",
	1,
	2,
	kParams_ModEquippedFloat,
	HANDLER(Cmd_ModEquippedCurrentHealth_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// GetEquippedCurrentCharge
CommandInfo kCommandInfo_GetEquippedCurrentCharge =
{
	"GetEquippedCurrentCharge",
	"GetECCharge",
	0,
	"returns the current charge of the actor's specified equipment slot",
	1,
	1,
	kParams_OneInt,
	HANDLER(Cmd_GetEquippedCurrentCharge_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// SetEquippedCurrentCharge
CommandInfo kCommandInfo_SetEquippedCurrentCharge =
{
	"SetEquippedCurrentCharge",
	"SetECCharge",
	0,
	"Sets the charge of the item in the specified equipment slot",
	1,
	2,
	kParams_SetEquippedInt,
	HANDLER(Cmd_SetEquippedCurrentCharge_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// ModEquippedCurrentCharge
CommandInfo kCommandInfo_ModEquippedCurrentCharge =
{
	"ModEquippedCurrentCharge",
	"ModECCharge",
	0,
	"modifies the charge of the item in the specified equipment slot",
	1,
	2,
	kParams_ModEquippedFloat,
	HANDLER(Cmd_ModEquippedCurrentCharge_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// GetEquippedWeaponPoison
CommandInfo kCommandInfo_GetEquippedWeaponPoison =
{
	"GetEquippedWeaponPoison",
	"GetEWPoison",
	0,
	"gets the poison on the equipped weapon.",
	1,
	0,
	0,
	HANDLER(Cmd_GetEquippedWeaponPoison_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_RemoveEquippedWeaponPoison =
{
	"RemoveEquippedWeaponPoison",
	"RemEWPoison",
	0,
	"removes the poison on the equipped weapon and returns it.",
	1,
	0,
	0,
	HANDLER(Cmd_RemoveEquippedWeaponPoison_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

ParamInfo kParamInfo_OneMagicItem[1] =
{
	{	"poison", kParamType_MagicItem, 0 },
};

// SetEquippedWeaponPoison
CommandInfo kCommandInfo_SetEquippedWeaponPoison =
{
	"SetEquippedWeaponPoison",
	"SetEWPoison",
	0,
	"Sets the poison on the equipped weapon.",
	1,
	1,
	kParamInfo_OneMagicItem,
	HANDLER(Cmd_SetEquippedWeaponPoison_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// IsClonedForm
CommandInfo kCommandInfo_IsClonedForm =
{
	"IsClonedForm",
	"IsCloned",
	0,
	"returns if the specified form is a cloned object.",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_IsClonedForm_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

// CloneForm
CommandInfo kCommandInfo_CloneForm =
{
	"CloneForm",
	"",
	0,
	"Clones the specified base object.",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_CloneForm_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCurrentHealth =
{
	"GetCurrentHealth",
	"",
	0,
	"returns the current health of the reference",
	1,
	0,
	NULL,
	HANDLER(Cmd_GetCurrentHealth_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCurrentCharge =
{
	"GetCurrentCharge",
	"",
	0,
	"returns the current charge of the reference",
	1,
	0,
	NULL,
	HANDLER(Cmd_GetCurrentCharge_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCurrentSoulLevel =
{
	"GetCurrentSoulLevel",
	"",
	0,
	"returns the current soul level of the reference",
	1,
	0,
	NULL,
	HANDLER(Cmd_GetCurrentSoulLevel_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetBookCantBeTaken =
{
	"GetBookCantBeTaken",
	"",
	0,
	"returns 1 if the calling book or passed reference can't be taken",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_GetBookCantBeTaken_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetBookCantBeTaken =
{
	"SetBookCantBeTaken",
	"",
	0,
	"Sets whether the book can't be taken.",
	0,
	2,
	kParams_SetObjectInteger,
	HANDLER(Cmd_SetBookCantBeTaken_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetBookIsScroll =
{
	"GetBookIsScroll",
	"IsScroll",
	0,
	"returns 1 if the calling book or passed reference is a scroll.",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_GetBookIsScroll_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetBookIsScroll =
{
	"SetBookIsScroll",
	"",
	0,
	"Sets whether the book is a scroll.",
	0,
	2,
	kParams_SetObjectInteger,
	HANDLER(Cmd_SetBookIsScroll_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetBookSkillTaught =
{
	"GetBookSkillTaught",
	"",
	0,
	"returns the skill the calling book or passed reference teaches.",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_GetBookSkillTaught_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetBookSkillTaught =
{
	"SetBookSkillTaught",
	"",
	0,
	"Sets the skill the book teaches.",
	0,
	2,
	kParams_SetObjectInteger,
	HANDLER(Cmd_SetBookSkillTaught_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetApparatusType =
{
	"GetApparatusType",
	"GetAPPAType",
	0,
	"returns the type of the referenced or passed alchemy apparatus",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_GetApparatusType_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetQuality =
{
	"GetQuality",
	"",
	0,
	"returns the quality of the referenced or passed object",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_GetQuality_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetApparatusType =
{
	"SetApparatusType",
	"SetAPPAType",
	0,
	"Sets the type of the alchemy apparatus",
	0,
	2,
	kParams_SetObjectInteger,
	HANDLER(Cmd_SetApparatusType_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetQuality =
{
	"SetQuality",
	"",
	0,
	"Sets the quality of the object",
	0,
	2,
	kParams_SetModObjectFloat,
	HANDLER(Cmd_SetQuality_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_ModQuality =
{
	"ModQuality",
	"",
	0,
	"modifies the quality of the object",
	0,
	2,
	kParams_SetModObjectFloat,
	HANDLER(Cmd_ModQuality_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_CompareNames[2] =
{
	{	"compare to",	kParamType_InventoryObject,	0	},
	{	"base object",	kParamType_InventoryObject, 1	},
};

CommandInfo kCommandInfo_CompareNames =
{
	"CompareNames",
	"CompNames",
	0,
	"returns -1 if first < second, 1 if first > second, 0 if equal",
	0,
	2,
	kParams_CompareNames,
	HANDLER(Cmd_CompareNames_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_OneOptionalContainer[1] =
{
	{	"container",	kParamType_Container, 1	},
};

CommandInfo kCommandInfo_GetContainerRespawns =
{
	"GetContainerRespawns",
	"IsUnsafeContainer",
	0,
	"returns 1 if the container respawns",
	0,
	1,
	kParams_OneOptionalContainer,
	HANDLER(Cmd_GetContainerRespawns_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_SetContainerRespawns[2] =
{
	{	"respawns",		kParamType_Integer,		  0 },
	{	"container",	kParamType_Container, 1	},
};

CommandInfo kCommandInfo_SetContainerRespawns =
{
	"SetContainerRespawns",
	"SetUnsafeContainer",
	0,
	"sets whether the container respawns",
	0,
	2,
	kParams_SetContainerRespawns,
	HANDLER(Cmd_SetContainerRespawns_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsLightCarriable =
{
	"IsLightCarriable", "CanCarry",
	0,
	"returns true if the light can be placed in an inventory",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_IsLightCarriable_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetLightRadius =
{
	"GetLightRadius", "GetRadius",
	0,
	"returns the radius of the light",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_GetLightRadius_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetLightRadius =
{
	"SetLightRadius", "SetRadius",
	0,
	"sets the radius of the light",
	0,
	2,
	kParams_SetObjectInteger,
	HANDLER(Cmd_SetLightRadius_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCurrentSoulLevel =
{
	"SetCurrentSoulLevel", "",
	0,
	"sets the soul level of the current reference",
	1, 1, kParams_OneInt,
	HANDLER(Cmd_SetCurrentSoulLevel_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_HasName =
{
	"HasName",
	"",
	0,
	"returns 1 if the object has a name with 1 or more characters",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_HasName_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_AddItem[2] =
{
	{	"item",		kParamType_InventoryObject,	0	},
	{	"quantity",	kParamType_Integer,			0	},
};

CommandInfo kCommandInfo_AddItemNS =
{
	"AddItemNS",
	"",
	0,
	"version of AddItem which doesn't generate UI messages",
	1,
	2,
	kParams_AddItem,
	HANDLER(Cmd_AddItemNS_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_RemoveItemNS =
{
	"RemoveItemNS",
	"",
	0,
	"version of RemoveItem which doesn't generate UI messages",
	1,
	2,
	kParams_AddItem,
	HANDLER(Cmd_RemoveItemNS_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_EquipItem[2] =
{
	{	"item",		kParamType_InventoryObject,	0	},
	{	"lockEquip",kParamType_Integer,			1	},
};

CommandInfo kCommandInfo_EquipItemNS =
{
	"EquipItemNS",
	"",
	0,
	"version of EquipItem which doesn't generate UI messages",
	1,
	2,
	kParams_EquipItem,
	HANDLER(Cmd_EquipItemNS_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_UnequipItemNS =
{
	"UnequipItemNS",
	"",
	0,
	"version of UnequipItem which doesn't generate UI messages",
	1,
	2,
	kParams_EquipItem,
	HANDLER(Cmd_UnequipItemNS_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetFullGoldValue =
{
	"GetFullGoldValue",
	"",
	0,
	"returns gold value of item including enchantment value",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_GetFullGoldValue_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetHotKeyItem =
{
	"GetHotKeyItem", "",
	0,
	"returns the item or spell bound to the specified hotkey",
	0,
	1,
	kParams_OneInt,
	HANDLER(Cmd_GetHotKeyItem_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_ClearHotKey =
{
	"ClearHotKey", "ClearHotKeyItem",
	0,
	"clears the item or spell associated with the specified hotkey",
	0,
	1,
	kParams_OneInt,
	HANDLER(Cmd_ClearHotKey_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_SetHotKeyItem[2] =
{
	{	"hotkey",	kParamType_Integer,			0	},
	{	"item",		kParamType_InventoryObject,	0	},
};

CommandInfo kCommandInfo_SetHotKeyItem =
{
	"SetHotKeyItem", "",
	0,
	"sets the spell or item associated with a hotkey",
	0,
	2,
	kParams_SetHotKeyItem,
	HANDLER(Cmd_SetHotKeyItem_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

DEFINE_COMMAND(IsModelPathValid,
			   "returns true if the object's model path is valid",
			   0,
			   1,
			   kParams_OneOptionalInventoryObject);

DEFINE_COMMAND(IsIconPathValid,
			   "returns true if the object's icon path is valid",
			   0,
			   1,
			   kParams_OneOptionalInventoryObject);

DEFINE_COMMAND(IsBipedModelPathValid,
			   "returns true if the biped model path is valid",
			   0,
			   2,
			   kParams_GetObjectValue);

DEFINE_COMMAND(IsBipedIconPathValid,
			   "returns true if the biped icon path is valid",
			   0,
			   2,
			   kParams_GetObjectValue);

DEFINE_COMMAND(FileExists,
			   "returns true if the specified file exists",
			   0,
			   1,
			   kParams_OneString);

static ParamInfo kParams_SetNameEx[22] =
{
	FORMAT_STRING_PARAMS,
	{"inventory object", kParamType_InventoryObject,	1	},
};

DEFINE_COMMAND(SetNameEx,
			   "sets the name of the object based on the format string",
			   0,
			   22,
			   kParams_SetNameEx);

DEFINE_COMMAND(GetHidesAmulet,
			   returns true if the clothing hides amulets,
			   0,
			   1,
			   kParams_OneOptionalInventoryObject);

DEFINE_COMMAND(GetHidesRings,
			   returns true if the clothing hides rings,
			   0,
			   1,
			   kParams_OneOptionalInventoryObject);

DEFINE_COMMAND(SetHidesAmulet,
			   toggles the hides amulets flag,
			   0,
			   2,
			   kParams_OneInt_OneOptionalInventoryObject);

DEFINE_COMMAND(SetHidesRings,
			   toggles the hides rings flag,
			   0,
			   2,
			   kParams_OneInt_OneOptionalInventoryObject);

DEFINE_COMMAND(IsFlora,
			   returns true if the object is a harvestable plant,
			   0,
			   1,
			   kParams_OneOptionalInventoryObject);

DEFINE_COMMAND(GetBipedSlotMask,
			   returns the slot mask associated with a wearable item,
			   0,
			   1,
			   kParams_OneOptionalInventoryObject);

DEFINE_COMMAND(SetBipedSlotMask,
			   sets the slots used by a wearable item,
			   0,
			   2,
			   kParams_OneInt_OneOptionalInventoryObject);

static ParamInfo kParams_GetItems[] =
{
	{	"formType",	kParamType_Integer,	1	},
	{	"formType",	kParamType_Integer,	1	},
	{	"formType",	kParamType_Integer,	1	},
	{	"formType",	kParamType_Integer,	1	},
	{	"formType",	kParamType_Integer,	1	},
	{	"formType",	kParamType_Integer,	1	},
	{	"formType",	kParamType_Integer,	1	},
	{	"formType",	kParamType_Integer,	1	},
	{	"formType",	kParamType_Integer,	1	},
	{	"formType",	kParamType_Integer,	1	},
};

DEFINE_COMMAND(GetItems, returns an array containing calling objects inventory items, 1, 10, kParams_GetItems);

DEFINE_COMMAND(GetBaseItems, returns an array containing the inventory of a base container, 0, 1, kParams_OneOptionalActorBase);

DEFINE_COMMAND(SetCurrentCharge, sets the charge of the calling object, 1, 1, kParams_OneFloat);
DEFINE_COMMAND(ModCurrentCharge, mods the charge of the calling object, 1, 1, kParams_OneFloat);

DEFINE_COMMAND(EquipItem2, equips and runs onequip block, 1, 2, kParams_EquipItem);
DEFINE_COMMAND(EquipItem2NS, equips and runs onequip block without spam, 1, 2, kParams_EquipItem)
DEFINE_COMMAND(EquipMe, equips the calling object on its owner, 1, 0, NULL);
DEFINE_COMMAND(UnequipMe, unequips the calling object on its owner, 1, 0, NULL);

DEFINE_COMMAND(IsEquipped, returns 1 if the calling object is currently being worn, 1, 0, NULL);

DEFINE_COMMAND(EquipItemSilent, equips the item without messages or sounds, 1, 2, kParams_EquipItem);
DEFINE_COMMAND(UnequipItemSilent, unequips the item without messages or soudns, 1, 2, kParams_EquipItem);

DEFINE_COMMAND(GetEquippedTorchTimeLeft, returns the time left for the equipped torch, 1, 0, NULL);
DEFINE_COMMAND(SetGoldValue_T, sets the value of the item without saving the change in the savegame, 0, 2, kParams_SetObjectInteger);

bool OBSEHooks::PickUpSoundSuppressed()
{
	return g_obseSuppressPickUpSound;
}
