// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Magic/AlchemyItem.cpp).
#include "Gamebryo2.0/CORELIBS/NiSystem/NiEndian.h"
#include <float.h>
#include <stdlib.h>
#include <string.h>
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESScript.h"
#include <time.h>

// Shared with other classes that only forward slot 24.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004129B0 XB1.2.1 0x8212CF38 PC1.2 0x00412970 PC1.1 0x00412340 PC1.0 0x004124F0 XB1.0 ?.
void AlchemyItem::SetAltered(bool abValue)
{
    TESBoundObject::SetAltered(abValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool AlchemyItem::IsBoundObject()
{
    return true;
}

// FUNCTION PC1.2.1 0x00412880 XB1.2.1 ? PC1.2 0x00412840 PC1.1 0x00412230 PC1.0 0x004123F0 XB1.0 ?.
AlchemyItem::~AlchemyItem()
{
    RemoveAllEffects();
    TESForm::ClearData();
}

// FUNCTION PC1.2.1 0x00412950 XB1.2.1 0x82124DB0 PC1.2 F0x00412910 PC1.1 0x00412380 PC1.0 0x00412530 XB1.0 ?.
// FUNCTION PC1.2.1 0x00412AC0 XB1.2.1 0x82124850 PC1.2 0x00412B50 PC1.1 0x004123A0 PC1.0 0x00412550 XB1.0 ?.

// FUNCTION PC1.2.1 0x00419710 XB1.2.1 0x8212D280 PC1.2 0x004195A0 PC1.1 0x00418620 PC1.0 0x00418750 XB1.0 ?.
// FUNCTION PC1.2.1 0x004198D0 XB1.2.1 0x8212D028 PC1.2 0x00419690 PC1.1 0x00418630 PC1.0 0x00418760 XB1.0 ?.

// Shared with IngredientItem.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004195F0 XB1.2.1 0x82124AA8 PC1.2 0x00412830 PC1.1 0x00412120 PC1.0 0x00418540 XB1.0 ?.
void AlchemyItem::InitializeData()
{
    memset(&data, 0, sizeof(data));
    data.iCostOverride = 0xFFFFFFFF;
    data.iFlags = 0;
    TESForm::InitializeData();
}

// Shared with IngredientItem.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00412860 XB1.2.1 0x82124AC0 PC1.2 0x00419470 PC1.1 0x00412130 PC1.0 0x00412270 XB1.0 ?.
void AlchemyItem::ClearData()
{
    RemoveAllEffects();
    TESForm::ClearData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004129E0 XB1.2.1 0x82124AF8 PC1.2 0x004129B0 PC1.1 0x00412190 PC1.0 0x00418590 XB1.0 ?.
void AlchemyItem::InitItem()
{
    if (!GetInitialized())
        TESScriptableForm::InitItem(this);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00412A00 XB1.2.1 0x82124C60 PC1.2 0x00412AB0 PC1.1 0x004121B0 PC1.0 0x00412370 XB1.0 ?.
bool AlchemyItem::CompareMagicItemData(MagicItem* apCompare)
{
    AlchemyItem* palchemy = dynamic_cast<AlchemyItem*>(apCompare);
    if (palchemy && palchemy->data.iCostOverride == data.iCostOverride && palchemy->data.iFlags == data.iFlags)
        return false;
    return true;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00412A40 XB1.2.1 0x82124CD8 PC1.2 0x00412AF0 PC1.1 0x004121F0 PC1.0 0x004123B0 XB1.0 ?.
void AlchemyItem::CopyMagicItemData(MagicItem* apCopy)
{
    AlchemyItem* palchemy = dynamic_cast<AlchemyItem*>(apCopy);
    if (palchemy) {
        data.iCostOverride = palchemy->data.iCostOverride;
        data.iFlags = palchemy->data.iFlags;
    }
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x00412AA0 XB1.2.1 ? PC1.2 F0x00419680 PC1.1 F0x00412370 PC1.0 F0x00418740 XB1.0 ?.
// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00412AA0 XB1.2.1 0x82124DA8 PC1.2 0x00419680 PC1.1 0x00412370 PC1.0 0x00418740 XB1.0 ?.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004129C0 XB1.2.1 0x82124DE0 PC1.2 0x00412980 PC1.1 0x004185D0 PC1.0 0x00412510 XB1.0 ?.
void AlchemyItem::SetAutoCalc(bool abValue)
{
    if (!abValue)
        data.iFlags |= kFlag_NoAutoCalc;
    else
        data.iFlags &= ~kFlag_NoAutoCalc;
}

// Shared with EnchantmentItem.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00419730 XB1.2.1 0x8212D288 PC1.2 0x00418E70 PC1.1 0x00417FC0 PC1.0 0x00418710 XB1.0 ?.
CHUNK_ID AlchemyItem::GetChunkID()
{
    return ENIT_ID;
}

#ifdef XENON
// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x82124D98 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void AlchemyItem::Endian()
{
    NiEndian::Swap32((char*)&data.iCostOverride, 1);
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00419740 XB1.2.1 ? PC1.2 0x004195C0 PC1.1 0x00418610 PC1.0 0x00418720 XB1.0 ?.
void* AlchemyItem::GetData()
{
    return &data.iCostOverride;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00419750 XB1.2.1 ? PC1.2 F0x004195D0 PC1.1 0x004185F0 PC1.0 0x00802B80 XB1.0 ?.
size_t AlchemyItem::GetDataSize()
{
    return 8;
}

// FUNCTION PC1.2.1 0x00412BE0 XB1.2.1 0x82124768 PC1.2 0x00412C70 PC1.1 0x004124A0 PC1.0 0x00412650 XB1.0 ?.
AlchemyItem::AlchemyItem()
{
    SetFormType(ALCH_ID);
    memset(&data, 0, sizeof(data));
    data.iCostOverride = 0xFFFFFFFF;
    data.iFlags = 0;
    TESForm::InitializeData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00412860 XB1.2.1 ? PC1.2 F0x00419470 PC1.1 F0x00412130 PC1.0 F0x00412270 XB1.0 ?.
void IngredientItem::ClearData()
{
    RemoveAllEffects();
    TESForm::ClearData();
}

// Shared with IngredientItem.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00419600 XB1.2.1 0x8212D108 PC1.2 0x00419490 PC1.1 0x00412150 PC1.0 0x00418550 XB1.0 ?.
void AlchemyItem::SaveMagicItemComponents()
{
    TESModel::Save(MODL_ID, MODB_ID, MODT_ID);
    TESIcon::Save(ICON_ID);
    TESScriptableForm::Save();
    SaveData(0, 0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004129E0 XB1.2.1 ? PC1.2 F0x004129B0 PC1.1 F0x00412190 PC1.0 F0x00418590 XB1.0 ?.
void IngredientItem::InitItem()
{
    if (!GetInitialized())
        TESScriptableForm::InitItem(this);
}

// Shared with IngredientItem.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00419760 XB1.2.1 0x82124B18 PC1.2 0x004129D0 PC1.1 0x00418380 PC1.0 0x00412290 XB1.0 ?.
void AlchemyItem::LoadMagicItemChunk(TESFile* apFile, CHUNK_ID apChunkID)
{
    switch (apChunkID)
    {
    case 'IRCS':
        {
            UInt32 tempint = 0;
            apFile->GetChunkData(tempint);
            pFormScript = (Script*)(uintptr_t)tempint;
            TESScriptableForm::InitItem(this);
        }
        break;
    case 'ATAD':
        LoadData(apFile, 0, 0);
        break;
    case 'LDOM':
    case 'BDOM':
    case 'TDOM':
        TESModel::LoadModelChunk(this, apFile);
        break;
    case 'NOCI':
        TESTexture::LoadTextureChunk(this, apFile);
        break;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00412A80 XB1.2.1 0x82124D38 PC1.2 0x00419660 PC1.1 0x004184E0 PC1.0 0x00418630 XB1.0 ?.
float AlchemyItem::GetCost(Actor* apActor)
{
    if (IsFlagSet(COST_OVERRIDE))
        return (SInt32)data.iCostOverride;
    return EffectItemList::GetCost(0);
}

// Shared with EnchantmentItem.
// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00419730 XB1.2.1 ? PC1.2 F0x00418E70 PC1.1 F0x00417FC0 PC1.0 F0x00418710 XB1.0 ?.
CHUNK_ID IngredientItem::GetChunkID()
{
    return ENIT_ID;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00419740 XB1.2.1 ? PC1.2 F0x004195C0 PC1.1 F0x00418610 PC1.0 F0x00418720 XB1.0 ?.
void* IngredientItem::GetData()
{
    return &data.iCostOverride;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00419750 XB1.2.1 ? PC1.2 F0x004195D0 PC1.1 F0x004185F0 PC1.0 F0x00802B80 XB1.0 ?.
size_t IngredientItem::GetDataSize()
{
    return 8;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004059C0 XB1.2.1 0x827E3938 PC1.2 0x004129A0 PC1.1 0x00412350 PC1.0 F0x0079F2E0 XB1.0 ?.
MagicSystem::SpellType AlchemyItem::GetSpellType()
{
    return MagicSystem::POTION;
}

// Shared with GetDataSize.
// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00419750 XB1.2.1 ? PC1.2 F0x004195D0 PC1.1 F0x004185F0 PC1.0 F0x00802B80 XB1.0 ?.
MagicSystem::SpellType IngredientItem::GetSpellType()
{
    return MagicSystem::WORTCRAFT;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004195F0 XB1.2.1 ? PC1.2 F0x00412830 PC1.1 F0x00412120 PC1.0 F0x00418540 XB1.0 ?.
void IngredientItem::InitializeData()
{
    memset(&data, 0, sizeof(data));
    data.iCostOverride = 0xFFFFFFFF;
    data.iFlags = 0;
    TESForm::InitializeData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00419600 XB1.2.1 ? PC1.2 F0x00419490 PC1.1 F0x00412150 PC1.0 F0x00418550 XB1.0 ?.
void IngredientItem::SaveMagicItemComponents()
{
    reinterpret_cast<AlchemyItem*>(this)->AlchemyItem::SaveMagicItemComponents();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00419760 XB1.2.1 ? PC1.2 F0x004129D0 PC1.1 F0x00418380 PC1.0 F0x00412290 XB1.0 ?.
void IngredientItem::LoadMagicItemChunk(TESFile* apFile, CHUNK_ID apChunkID)
{
    reinterpret_cast<AlchemyItem*>(this)->AlchemyItem::LoadMagicItemChunk(apFile, (CHUNK_ID)apChunkID);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00412A80 XB1.2.1 ? PC1.2 F0x00419660 PC1.1 F0x004184E0 PC1.0 F0x00418630 XB1.0 ?.
float IngredientItem::GetCost(Actor* apActor)
{
    return reinterpret_cast<AlchemyItem*>(this)->AlchemyItem::GetCost(apActor);
}
