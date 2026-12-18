// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TempEffects/BSTempEffect.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "TESShared/TempEffects/BSTempEffect.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESSaveLoadGame.h"

// FUNCTION PC1.2.1 0x0056BD40 XB1.2.1 0x822C57D0 PC1.2 0x0056BC60 PC1.1 0x0055F450 PC1.0 0x0055FA40 XB1.0 ?.

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0056BC20 XB1.2.1 0x822C5760 PC1.2 0x0056BB40 PC1.1 0x0055F2C0 PC1.0 0x0055F8C0 XB1.0 ?.
BSTempEffect::BSTempEffect(TESObjectCELL* apCell, float afLifetime)
{
    pCell = apCell;
    fLifetime = afLifetime;
    fAge = 0.0f;
    bInitialized = false;
}

// FUNCTION PC1.2.1 0x0056BC50 XB1.2.1 ? PC1.2 0x0056BB70 PC1.1 0x0055F320 PC1.0 0x0055F910 XB1.0 ?.
BSTempEffect::~BSTempEffect()
{
    pCell = 0;
    fLifetime = 0.0f;
    fAge = 0.0f;
    bInitialized = false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0056BD30 XB1.2.1 0x822C5A30 PC1.2 0x0056BC50 PC1.1 0x0055F300 PC1.0 0x0055F900 XB1.0 ?.
void BSTempEffect::Initialize()
{
    bInitialized = true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0056BC70 XB1.2.1 0x822C5850 PC1.2 0x0056BB90 PC1.1 0x0055F340 PC1.0 0x0055F930 XB1.0 ?.
bool BSTempEffect::Update(float afTimeDelta)
{
    fAge += afTimeDelta;
    return this->fAge > fLifetime ? false : true;
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0055F360 PC1.0 0x0055F950 XB1.0 ?.
UInt16 BSTempEffect::GetSaveSize()
#else
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0073D5D0 XB1.2.1 0x82639448 PC1.2 0x0090AE30 PC1.1 - PC1.0 - XB1.0 -.
UInt32 BSTempEffect::GetSaveSize()
#endif
{
    return 0xC;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0056BD80 XB1.2.1 0x822C5878 PC1.2 0x0056BCA0 PC1.1 0x0055F370 PC1.0 0x0055F960 XB1.0 ?.
void BSTempEffect::SaveGame()
{
    float fLifetimeSave = NiTimeToFloat(fLifetime);
    float fAgeSave = NiTimeToFloat(fAge);
    pSaveLoadGame->SaveGameData(&fLifetimeSave, sizeof(fLifetimeSave));
    pSaveLoadGame->SaveGameData(&fAgeSave, sizeof(fAgeSave));
    UInt32 icellID = 0;
    if ((pCell))
        icellID = (pCell)->GetFormID();
    pSaveLoadGame->SaveNumericID(&icellID, sizeof(icellID));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0056BCA0 XB1.2.1 0x822C5900 PC1.2 0x0056BBC0 PC1.1 0x0055F3D0 PC1.0 0x0055F9C0 XB1.0 ?.
bool BSTempEffect::LoadGame()
{
    bool result = true;
    float fLifetimeLoad = 0.0f;
    float fAgeLoad = 0.0f;
    pSaveLoadGame->LoadGameData(&fLifetimeLoad, sizeof(fLifetimeLoad));
    pSaveLoadGame->LoadGameData(&fAgeLoad, sizeof(fAgeLoad));
    fLifetime = fLifetimeLoad;
    fAge = fAgeLoad;
    UInt32 icellID;
    pSaveLoadGame->LoadNumericID(&icellID, sizeof(icellID));
    pCell = dynamic_cast<TESObjectCELL*>(TESForm::GetFormByNumericID(icellID));
    if (!this->pCell || !this->pCell->Get3D())
        result = false;
    return result;
}

// INIT PC1.2.1 0x009FABE0 XB1.2.1 ? PC1.2 0x009FA900 PC1.1 0x009C82C0 PC1.0 0x009B8A90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A680 XB1.2.1 0x82AF2F80 PC1.2 0x00B3A680 PC1.1 0x00AFA664 PC1.0 0x00AE1208 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRootRTTI(BSTempEffect);
