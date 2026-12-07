// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Magic/IngredientItem.cpp).
#include "Gamebryo2.0/CORELIBS/NiSystem/NiEndian.h"
#include <float.h>
#include <stdlib.h>
#include <string.h>
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESScript.h"
#include <time.h>

// FUNCTION PC1.2.1 0x004198F0 XB1.2.1 0x8212CF40 PC1.2 0x004196B0 PC1.1 0x00418650 PC1.0 0x00418780 XB1.0 ?.
IngredientItem::IngredientItem()
{
    SetFormType(INGR_ID);
    memset(&data, 0, sizeof(data));
    data.iCostOverride = 0xFFFFFFFF;
    data.iFlags = 0;
    TESForm::InitializeData();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00419840 XB1.2.1 0x8212D1A8 PC1.2 0x004195E0 PC1.1 0x00418460 PC1.0 0x004185B0 XB1.0 ?.
bool IngredientItem::CompareMagicItemData(MagicItem* apCompare)
{
    IngredientItem* palchemy = dynamic_cast<IngredientItem*>(apCompare);
    if (palchemy && palchemy->data.iCostOverride == data.iCostOverride && palchemy->data.iFlags == data.iFlags)
        return false;
    return true;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00419880 XB1.2.1 0x8212D220 PC1.2 0x00419620 PC1.1 0x004184A0 PC1.0 0x004185F0 XB1.0 ?.
void IngredientItem::CopyMagicItemData(MagicItem* apCopy)
{
    IngredientItem* palchemy = dynamic_cast<IngredientItem*>(apCopy);
    if (palchemy) {
        data.iCostOverride = palchemy->data.iCostOverride;
        data.iFlags = palchemy->data.iFlags;
    }
}

// FUNCTION PC1.2.1 0x00419640 XB1.2.1 ? PC1.2 0x004194D0 PC1.1 0x00418500 PC1.0 0x00418650 XB1.0 ?.
IngredientItem::~IngredientItem()
{
    RemoveAllEffects();
    TESForm::ClearData();
}

#ifdef XENON
// Shared with AlchemyItem.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x82124D98 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void IngredientItem::Endian()
{
    NiEndian::Swap32((char*)&data.iCostOverride, 1);
}
#endif

// Shared with IngredientItem.
// FUNCTION PC1.2.1 - XB1.2.1 0x82124D98 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
// Name src: EXE.
// FUNCTION PC1.2.1 F0x004198C0 XB1.2.1 ? PC1.2 F0x00412B30 PC1.1 F0x00412360 PC1.0 F0x00418730 XB1.0 ?.
// FUNCTION PC1.2.1 0x004198C0 XB1.2.1 0x82124DB8 PC1.2 0x00412B30 PC1.1 0x00412360 PC1.0 0x00418730 XB1.0 ?.
// FUNCTION PC1.2.1 0x00419720 XB1.2.1 0x8212D298 PC1.2 0x004195B0 PC1.1 0x004185C0 PC1.0 0x00412500 XB1.0 ?.
bool AlchemyItem::IsAutoCalc()
{
    return !IsFlagSet(COST_OVERRIDE);
}
