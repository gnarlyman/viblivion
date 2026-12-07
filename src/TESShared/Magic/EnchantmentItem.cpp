// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Magic/EnchantmentItem.cpp).
#include "Gamebryo2.0/CORELIBS/NiSystem/NiEndian.h"
#include <string.h>
#include "Oblivion/AI/Actor.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EffectSettingCollection.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESObjectWEAP.h"

// FUNCTION PC1.2.1 0x00418F50 XB1.2.1 ? PC1.2 0x00418DF0 PC1.1 0x00417F20 PC1.0 0x00418130 XB1.0 ?.
EnchantmentItem::~EnchantmentItem()
{
    RemoveAllEffects();
    TESForm::ClearData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00418EF0 XB1.2.1 0x8212C698 PC1.2 0x00418DB0 PC1.1 0x00417CE0 PC1.0 0x00417F10 XB1.0 ?.
void EnchantmentItem::InitializeData()
{
    memset(&data, 0, sizeof(data));
    data.iCostOverride = 0xFFFFFFFF;
    data.iChargeOverride = 0xFFFFFFFF;
    data.iFlags = 0;
    data.eCastingType = MagicSystem::WHEN_STRIKES;
    TESForm::InitializeData();
}

// Shared with SpellItem.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00418F10 XB1.2.1 0x8212C6B8 PC1.2 F0x0041CF90 PC1.1 0x00417D00 PC1.0 F0x0041BDE0 XB1.0 ?.
void EnchantmentItem::ClearData()
{
    RemoveAllEffects();
    TESForm::ClearData();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00419010 XB1.2.1 0x8212C6F0 PC1.2 0x00418E90 PC1.1 0x00417D20 PC1.0 0x00417F30 XB1.0 ?.
bool EnchantmentItem::CompareMagicItemData(MagicItem* apCompare)
{
    EnchantmentItem* penchantment = dynamic_cast<EnchantmentItem*>(apCompare);
    if (penchantment && penchantment->data.iChargeOverride == data.iChargeOverride && penchantment->data.iCostOverride == data.iCostOverride && penchantment->data.eCastingType == data.eCastingType &&
        penchantment->data.iFlags == data.iFlags)
        return false;
    return true;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00419060 XB1.2.1 0x8212C788 PC1.2 0x00418EE0 PC1.1 0x00417D70 PC1.0 0x00417F80 XB1.0 ?.
void EnchantmentItem::CopyMagicItemData(MagicItem* apCopy)
{
    EnchantmentItem* penchantment = dynamic_cast<EnchantmentItem*>(apCopy);
    if (penchantment) {
        data.iChargeOverride = penchantment->data.iChargeOverride;
        data.iCostOverride = penchantment->data.iCostOverride;
        data.eCastingType = penchantment->data.eCastingType;
        data.iFlags = penchantment->data.iFlags;
    }
}

// Shared with SpellItem::IsAutoCalc.
// Name src: EXE.
// FUNCTION PC1.2.1 0x00418FD0 XB1.2.1 0x8212CF28 PC1.2 0x0041D030 PC1.1 0x0041BE90 PC1.0 0x0041C000 XB1.0 ?.
bool EnchantmentItem::IsAutoCalc()
{
    return !IsFlagSet(COST_OVERRIDE);
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00418FE0 XB1.2.1 ? PC1.2 0x0041D040 PC1.1 0x00417F90 PC1.0 0x0041C010 XB1.0 ?.
void EnchantmentItem::SetAutoCalc(bool abValue)
{
    SetFlag(COST_OVERRIDE, !abValue);
}

// Shared with TESRegionDataGrass::GetID.
// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x007AFE90 XB1.2.1 ? PC1.2 F0x007BEA10 PC1.1 F0x00417FB0 PC1.0 F0x00803500 XB1.0 ?.
MagicSystem::SpellType EnchantmentItem::GetSpellType()
{
    return MagicSystem::ENCHANTMENT;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00419730 XB1.2.1 ? PC1.2 F0x00418E70 PC1.1 F0x00417FC0 PC1.0 F0x00418710 XB1.0 ?.
CHUNK_ID EnchantmentItem::GetChunkID()
{
    return ENIT_ID;
}

#ifdef XENON
// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x8212CEC8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void EnchantmentItem::Endian()
{
    // The data block is three dwords and a flag byte; the flags need no swap.
    UInt32* puiData = (UInt32*)&data.eCastingType;
    NiEndian::Swap32((char*)(puiData + 0), 1);
    NiEndian::Swap32((char*)(puiData + 1), 1);
    NiEndian::Swap32((char*)(puiData + 2), 1);
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00419000 XB1.2.1 ? PC1.2 0x0041D070 PC1.1 0x0041BEB0 PC1.0 0x0041C040 XB1.0 ?.
void* EnchantmentItem::GetData()
{
    return &data.eCastingType;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008C4830 XB1.2.1 ? PC1.2 F0x00418E80 PC1.1 F0x00417FD0 PC1.0 F0x00807960 XB1.0 ?.
size_t EnchantmentItem::GetDataSize()
{
    return 0x10;
}

// FUNCTION PC1.2.1 0x00419570 XB1.2.1 0x8212C470 PC1.2 0x004193F0 PC1.1 0x00418310 PC1.0 0x004184D0 XB1.0 ?.
EnchantmentItem::EnchantmentItem()
{
    SetFormType(ENCH_ID);
    memset(&data, 0, sizeof(data));
    data.iCostOverride = -1;
    data.iChargeOverride = 0xFFFFFFFF;
    data.iFlags = 0;
    data.eCastingType = MagicSystem::WHEN_STRIKES;
    TESForm::InitializeData();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004190A0 XB1.2.1 0x8212C7F8 PC1.2 0x00418F20 PC1.1 0x00417DB0 PC1.0 0x00417FC0 XB1.0 ?.
float EnchantmentItem::GetCost(Actor* apActor)
{
    if (IsFlagSet(COST_OVERRIDE))
        return data.iCostOverride;
    return EffectItemList::GetCost(0);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004194B0 XB1.2.1 ? PC1.2 0x00419330 PC1.1 0x00418260 PC1.0 0x00418420 XB1.0 ?.
bool EnchantmentItem::IsValidEffectForEnchantment(ItemChange* apEnchantableItem, EffectSetting* apEffectSetting, bool abFromMenus)
{
    if (!apEnchantableItem)
        return false;
    ExtraDataList* pExtra = apEnchantableItem->GetExtraDataList() ? apEnchantableItem->pExtraObjectList->m_item : 0;
    TESBoundObject* pItem = (TESBoundObject*)apEnchantableItem->GetContainerObject();
    return IsValidEffectForEnchantment(pItem, pExtra, apEffectSetting, abFromMenus);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00419350 XB1.2.1 0x8212CC28 PC1.2 0x004191D0 PC1.1 0x00418100 PC1.0 0x004182C0 XB1.0 ?.
bool EnchantmentItem::IsValidEffectForEnchantment(TESBoundObject* apEnchantableItem, ExtraDataList* apExtra, EffectSetting* apEffectSetting, bool abFromMenus)
{
    if (!apEnchantableItem || !apEffectSetting)
        return false;
    if (!dynamic_cast<TESEnchantableForm*>(apEnchantableItem))
        return false;
    if (abFromMenus)
    {
        if (!apEffectSetting->IsFlagSet(EffectSetting::CREATE_ENCHANTING))
            return false;
    }
    switch (apEnchantableItem->GetFormType())
    {
    case WEAP_ID:
    case AMMO_ID:
    {
        if (!apEffectSetting->IsFlagSet(EffectSetting::RANGE_TOUCH))
            return false;
        if (apExtra && apExtra->GetLeveledCreature())
            return false;
        UInt32 uiCode = apEffectSetting->GetEffectID();
        if (uiCode != 'KCOL' && uiCode != 'NEPO')
            break;
        return false;
    }
    case ARMO_ID:
    case CLOT_ID:
    {
        if (!apEffectSetting->IsFlagSet(EffectSetting::RANGE_SELF))
            return false;
        if (apEffectSetting->IsFlagSet(EffectSetting::USE_ASSOCIATED_CREATURE))
            return false;
        if (apEffectSetting->IsFlagSet(EffectSetting::NO_DURATION))
            return false;
        if (apEffectSetting->IsFlagSet(EffectSetting::NO_MAGNITUDE))
        {
            UInt32 uiCode = apEffectSetting->GetEffectID();
            if (uiCode != 'RBAW' && uiCode != 'AWAW' && uiCode != 'EYEN' && uiCode != 'CNLS')
                return false;
        }
        if (apExtra && apExtra->GetLeveledCreature())
            return false;
        TESBipedModelForm* pbipedForm = dynamic_cast<TESBipedModelForm*>(apEnchantableItem);
        if (!pbipedForm)
            return false;
        if (!(UInt8)pbipedForm->IsJewelry())
        {
            if (apEffectSetting->IsFlagSet(EffectSetting::USE_ASSOCIATED_ARMOR))
                return false;
        }
        if (apEffectSetting->GetEffectID() == 'IVNI')
            return false;
        break;
    }
    }
    return true;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004190C0 XB1.2.1 0x8212C858 PC1.2 0x00418F40 PC1.1 0x00417DD0 PC1.0 0x00417FE0 XB1.0 ?.
bool EnchantmentItem::IsValidEnchantForObject(TESForm* apOwner)
{
    TESObject* pobject = dynamic_cast<TESObject*>(apOwner);
    if (!pobject)
        return false;
    switch (pobject->GetFormType())
    {
    case AMMO_ID: // AMMO
        return data.eCastingType == MagicSystem::WHEN_STRIKES;
    case WEAP_ID: // WEAP
    {
        TESObjectWEAP* pweapon = dynamic_cast<TESObjectWEAP*>(pobject);
        if (!pweapon)
            break;
        if ((UInt8)pweapon->GetWeaponType() == WEAPON_STAFF)
            return data.eCastingType == MagicSystem::WHEN_USED;
        return data.eCastingType == MagicSystem::WHEN_STRIKES;
    }
    case ARMO_ID: // ARMO
        return !HasEffect(EffectSetting::USE_ASSOCIATED_ARMOR) && data.eCastingType == MagicSystem::CONSTANT_EFFECT;
    case CLOT_ID: // CLOT
    {
        TESBipedModelForm* pbipedForm = dynamic_cast<TESBipedModelForm*>(apOwner);
        if (pbipedForm && ((UInt8)pbipedForm->IsJewelry() || !HasEffect(EffectSetting::USE_ASSOCIATED_ARMOR)))
            return data.eCastingType == MagicSystem::CONSTANT_EFFECT;
        break;
    }
    case BOOK_ID: // BOOK
        if (((TESObjectBOOK*)pobject)->GetScroll())
            return data.eCastingType == MagicSystem::CAST_ONCE;
        break;
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00419220 XB1.2.1 0x8212CA70 PC1.2 0x004190A0 PC1.1 0x00417FE0 PC1.0 0x004181A0 XB1.0 ?.
bool EnchantmentItem::CanAddEffect(EffectSetting* apEffect)
{
    if (!ItemsInList())
        return true;
    if (!apEffect->IsAssociatedItemUsed())
        return true;
    if (apEffect->IsFlagSet(EffectSetting::USE_ASSOCIATED_WEAPON))
        return !HasEffect(EffectSetting::USE_ASSOCIATED_WEAPON);
    if (apEffect->IsFlagSet(EffectSetting::USE_ASSOCIATED_ARMOR))
    {
        if (HasEffect(apEffect->GetEffectID(), ActorValue::ACTOR_VALUE_COUNT))
            return false;
        UInt32 uiItem = apEffect->GetAssociatedItemID();
        TESBipedModelForm* peffectArmor = dynamic_cast<TESBipedModelForm*>(TESForm::GetFormByNumericID(uiItem));
        if (peffectArmor)
        {
            EffectItemList* plist = this;
            while (plist)
            {
                EffectItem* pitem = plist->m_item;
                plist = static_cast<EffectItemList*>(plist->m_pkNext);
                if (!pitem || !(bool)pitem->GetEffectSetting()->IsFlagSet(EffectSetting::USE_ASSOCIATED_ARMOR))
                    continue;
                TESBipedModelForm* pitemArmor = dynamic_cast<TESBipedModelForm*>(TESForm::GetFormByNumericID(pitem->GetAssociatedItemID()));
                if (pitemArmor && pitemArmor->FillsMatchingBipedSlots(peffectArmor))
                    return false;
            }
        }
    }
    return true;
}
