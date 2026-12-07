// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Magic/SpellItem.cpp).
#include "Gamebryo2.0/CORELIBS/NiSystem/NiEndian.h"
#include <string.h>
#include "Oblivion/AI/Actor.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectSettingCollection.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Magic/SpellItem.h"

// Mastery level of a magicka cost.
// GLOBAL PC1.2.1 0x00B37DF8 XB1.2.1 ? PC1.2 0x00B37DF8 PC1.1 0x00AF71A0 PC1.0 0x00ADE5C0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicSpellLevelCostBase;
// GLOBAL PC1.2.1 0x00B37E00 XB1.2.1 ? PC1.2 0x00B37E00 PC1.1 0x00AF757C PC1.0 0x00ADE668 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicSpellLevelCostMult;
// GLOBAL PC1.2.1 0x00B37E08 XB1.2.1 ? PC1.2 0x00B37E08 PC1.1 0x00AF7430 PC1.0 0x00ADE540 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicSpellLevelApprenticeMin;
// GLOBAL PC1.2.1 0x00B37E10 XB1.2.1 ? PC1.2 0x00B37E10 PC1.1 0x00AF763C PC1.0 0x00ADE700 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicSpellLevelJourneymanMin;
// GLOBAL PC1.2.1 0x00B37E18 XB1.2.1 ? PC1.2 0x00B37E18 PC1.1 0x00AF7650 PC1.0 0x00ADE728 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicSpellLevelExpertMin;
// GLOBAL PC1.2.1 0x00B37E20 XB1.2.1 ? PC1.2 0x00B37E20 PC1.1 0x00AF7340 PC1.0 0x00ADE620 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicSpellLevelMasterMin;

// FUNCTION PC1.2.1 0x0041D1D0 XB1.2.1 ? PC1.2 0x0041CFB0 PC1.1 0x0041BE20 PC1.0 0x0041BF90 XB1.0 ?.
SpellItem::~SpellItem()
{
    RemoveAllEffects();
    TESForm::ClearData();
}

// FUNCTION PC1.2.1 0x0041D400 XB1.2.1 0x821315E0 PC1.2 0x0041D220 PC1.1 0x0041BEC0 PC1.0 0x0041C050 XB1.0 ?.

// FUNCTION PC1.2.1 0x00419200 XB1.2.1 0x8212C4F0 PC1.2 0x00419080 PC1.1 0x00418240 PC1.0 0x00418400 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041D1B0 XB1.2.1 0x82131668 PC1.2 0x0041CF70 PC1.1 0x0041BC70 PC1.0 0x0041BDC0 XB1.0 ?.
void SpellItem::InitializeData()
{
    memset(&data, 0, sizeof(data));
    data.iSpellType = MagicSystem::SPELL;
    data.iCostOverride = 0xFFFFFFFF;
    data.eLevelOverride = SkillLevel::NOVICE;
    data.iFlags = 0;
    TESForm::InitializeData();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041D260 XB1.2.1 0x82131688 PC1.2 0x0041D080 PC1.1 0x0041BC90 PC1.0 0x0041BE00 XB1.0 ?.
bool SpellItem::CompareMagicItemData(MagicItem* apCompare)
{
    SpellItem* pspell = dynamic_cast<SpellItem*>(apCompare);
    if (pspell && pspell->GetSpellType() == GetSpellType() && pspell->data.iCostOverride == data.iCostOverride &&
        pspell->data.eLevelOverride == data.eLevelOverride && pspell->data.iFlags == data.iFlags)
        return false;
    return true;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041D2D0 XB1.2.1 0x82131738 PC1.2 0x0041D0F0 PC1.1 0x0041BD00 PC1.0 0x0041BE70 XB1.0 ?.
void SpellItem::CopyMagicItemData(MagicItem* apCopy)
{
    SpellItem* pspell = dynamic_cast<SpellItem*>(apCopy);
    if (pspell) {
        data.iSpellType = (MagicSystem::SpellType)pspell->GetSpellType();
        data.iCostOverride = pspell->data.iCostOverride;
        data.eLevelOverride = pspell->data.eLevelOverride;
        data.iFlags = pspell->data.iFlags;
    }
}

// Shared with TESObjectREFR::GetObjectReference.
// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004D9B40 XB1.2.1 ? PC1.2 F0x004D9B40 PC1.1 F0x00771F00 PC1.0 F0x007FF0E0 XB1.0 ?.
MagicSystem::SpellType SpellItem::GetSpellType()
{
    return (MagicSystem::SpellType)data.iSpellType;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041D3E0 XB1.2.1 0x82131BC0 PC1.2 0x0041D200 PC1.1 0x0041BE00 PC1.0 0x0041BF70 XB1.0 ?.
bool SpellItem::IgnoreResistance()
{
    return IsFlagSet(IGNORE_RESISTANCE);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041D3F0 XB1.2.1 0x82131BD0 PC1.2 0x0041D210 PC1.1 0x0041BE10 PC1.0 0x0041BF80 XB1.0 ?.
bool SpellItem::GetNoAbsorbOrReflect()
{
    return IsFlagSet(NO_ABSORB_REFLECT);
}

#ifdef XENON
// Shared with EnchantmentItem.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x8212CEC8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void SpellItem::Endian()
{
    // The data block is three dwords and a flag byte; the flags need no swap.
    UInt32* puiData = (UInt32*)&data.iSpellType;
    NiEndian::Swap32((char*)(puiData + 0), 1);
    NiEndian::Swap32((char*)(puiData + 1), 1);
    NiEndian::Swap32((char*)(puiData + 2), 1);
}
#endif

// Shared with EnchantmentItem.
// FUNCTION PC1.2.1 - XB1.2.1 0x8212CEC8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00419000 XB1.2.1 ? PC1.2 F0x0041D070 PC1.1 F0x0041BEB0 PC1.0 F0x0041C040 XB1.0 ?.
void* SpellItem::GetData()
{
    return &data.iSpellType;
}

// Shared with EnchantmentItem.
// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008C4830 XB1.2.1 ? PC1.2 F0x00418E80 PC1.1 F0x00417FD0 PC1.0 F0x00807960 XB1.0 ?.
size_t SpellItem::GetDataSize()
{
    return 0x10;
}

// FUNCTION PC1.2.1 0x0041D420 XB1.2.1 0x82131560 PC1.2 0x0041D240 PC1.1 0x0041BEE0 PC1.0 0x0041C070 XB1.0 ?.
SpellItem::SpellItem()
{
    SetFormType(SPEL_ID);
    memset(&data, 0, sizeof(data));
    data.iSpellType = MagicSystem::SPELL;
    data.iCostOverride = 0xFFFFFFFF;
    data.eLevelOverride = SkillLevel::NOVICE;
    data.iFlags = 0;
    TESForm::InitializeData();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041D320 XB1.2.1 0x821317C8 PC1.2 0x0041D140 PC1.1 0x0041BD50 PC1.0 0x0041BEC0 XB1.0 ?.
float SpellItem::GetCost(Actor* apActor)
{
    Actor* puseActor = (GetSpellType() == MagicSystem::POWER || GetSpellType() == MagicSystem::LESSER_POWER) ? 0 : apActor;
    float fcost;
    if (IsFlagSet(COST_OVERRIDE))
    {
        fcost = (float)(SInt32)data.iCostOverride;
        if (puseActor)
            fcost = MagicFormulas::AdjustMagicSpellCost(fcost, puseActor->GetActorValue((ActorValue::Index)GetAssociatedSkill()), puseActor->GetActorValue(ActorValue::LUCK));
    }
    else
    {
        fcost = EffectItemList::GetCost(puseActor);
    }
    return fcost;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041D3C0 XB1.2.1 0x821318F8 PC1.2 0x0041D1E0 PC1.1 0x0041BDE0 PC1.0 0x0041BF50 XB1.0 ?.
SkillLevel::Value SpellItem::GetLevel()
{
    if (IsFlagSet(COST_OVERRIDE))
        return (SkillLevel::Value)data.eLevelOverride;
    return (SkillLevel::Value)(MagicFormulas::GetMagicSpellLevel(GetCost(0)));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041D4A0 XB1.2.1 0x82131950 PC1.2 0x0041D2C0 PC1.1 0x0041BF50 PC1.0 0x0041C0E0 XB1.0 ?.
SpellItem* SpellItem::CreateDefaultPlayerSpell()
{
    SpellItem* pSpell = new SpellItem();
    EffectItem* pEffect = new EffectItem(EffectSettingCollection::GetEffectSetting(MagicSystem::RESTORE_HEALTH));
    pEffect->SetRange((MagicSystem::Range)0);
    pEffect->SetDuration(0);
    pEffect->SetMagnitude(5);
    pEffect->SetArea(0);
    pSpell->AddItem(pEffect);
    pSpell->SetFullName("Default Player Spell");
    pSpell->data.iSpellType = MagicSystem::SPELL;
    return pSpell;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041D590 XB1.2.1 0x82131A78 PC1.2 0x0041D3B0 PC1.1 0x0041C030 PC1.0 0x0041C1C0 XB1.0 ?.
SpellItem* SpellItem::CreateDefaultMarksmanParalyzeSpell()
{
    SpellItem* pSpell = new SpellItem();
    EffectItem* pEffect = new EffectItem(EffectSettingCollection::GetEffectSetting(MagicSystem::PARALYZE));
    pEffect->SetRange((MagicSystem::Range)0);
    pEffect->SetDuration(10);
    pEffect->SetMagnitude(0);
    pEffect->SetArea(0);
    pSpell->AddItem(pEffect);
    pSpell->SetFullName("Master Marksman Paralysis");
    pSpell->data.iSpellType = MagicSystem::SPELL;
    pSpell->data.iCostOverride = 0;
    pSpell->SetAutoCalc(false);
    return pSpell;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00418F10 XB1.2.1 ? PC1.2 0x0041CF90 PC1.1 F0x00417D00 PC1.0 0x0041BDE0 XB1.0 ?.
void SpellItem::ClearData()
{
    RemoveAllEffects();
    TESForm::ClearData();
}
