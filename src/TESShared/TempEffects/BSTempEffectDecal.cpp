// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TempEffects/BSTempEffectDecal.cpp).
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeom.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/TempEffects/BSTempEffectDecal.h"
#include "TESShared/TES.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESSaveLoadGame.h"

// FUNCTION PC1.2.1 0x0056C0F0 XB1.2.1 0x822C5CD0 PC1.2 0x0056C010 PC1.1 0x0055F690 PC1.0 0x0055FC80 XB1.0 ?.
DECAL_DATA::~DECAL_DATA()
{
}

// FUNCTION PC1.2.1 0x0056BDE0 XB1.2.1 ? PC1.2 0x0056BD00 PC1.1 0x0055F470 PC1.0 0x0055FA60 XB1.0 ?.
BSTempEffectDecal::BSTempEffectDecal() :
    pDecalData(0)
{
}

namespace BSUtilities { NiMatrix3 GetRotationZToVector(NiPoint3 apVector); }

// FUNCTION PC1.2.1 0x0056BE50 XB1.2.1 0x822C5B30 PC1.2 0x0056BD70 PC1.1 0x0055F4C0 PC1.0 0x0055FAB0 XB1.0 ?.
BSTempEffectDecal::BSTempEffectDecal(TESObjectCELL* apCell, float afLifetime, DECAL_DATA* apData, NiTriBasedGeom* apObject,
    NiPoint3 akPos, NiPoint3 akNormal, float afUnused, float afRotation) :
    BSTempEffect(apCell, afLifetime)
{
    pDecalData = apData;
    pDecalData->pProjection.MakeIdentity();
    NiMatrix3 kWorldRot = apObject->GetWorldRotate();
    NiMatrix3 kInverse = kWorldRot.Inverse();
    NiPoint3 kNormal;
    NiMatrix3::TransformNormals(kInverse, 1, &akNormal, &kNormal);
    NiPoint3 kDelta = akPos - apObject->GetWorldTranslate();
    NiPoint3 kLocalPos;
    NiMatrix3::TransformVertices(kInverse, NiPoint3::ZERO, 1, &kDelta, &kLocalPos);
    NiMatrix3 kAlign;
    kAlign = BSUtilities::GetRotationZToVector(kNormal);
    NiMatrix3 kSpin;
    kSpin.MakeZRotation(afRotation);
    pDecalData->pProjection.m_Rotate = kSpin * kAlign;
    pDecalData->pProjection.m_Translate = -kLocalPos;
    pDecalData->spShaderProp->AddDecal(pDecalData);
}

// FUNCTION PC1.2.1 0x0056CAA0 XB1.2.1 ? PC1.2 0x0056C9C0 PC1.1 0x005600D0 PC1.0 0x005606C0 XB1.0 ?.
BSTempEffectDecal::~BSTempEffectDecal()
{
#ifdef VIBLIVION
    if (!pDecalData)
        return;
#endif
    if (pDecalData->spShaderProp)
        pDecalData->spShaderProp->RemoveDecal(pDecalData);
    pDecalData->spShaderProp = 0;
    delete pDecalData;
}


// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0056BE10 XB1.2.1 0x822C5D18 PC1.2 0x0056BD30 PC1.1 0x0055F4A0 PC1.0 0x0055FA90 XB1.0 ?.
bool BSTempEffectDecal::Update(float afTimeDelta)
{
    bool ret = BSTempEffect::Update(afTimeDelta);
    pDecalData->fTimer = fAge / fLifetime;
    return ret;
}

// INIT PC1.2.1 0x009FAC00 XB1.2.1 ? PC1.2 0x009FA920 PC1.1 0x009C8440 PC1.0 0x009B8C10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A688 XB1.2.1 0x82AF2F88 PC1.2 0x00B3A688 PC1.1 0x00AFA6D8 PC1.0 0x00AE1238 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(BSTempEffectDecal, BSTempEffect);

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0056C180 XB1.2.1 0x822C5D50 PC1.2 0x0056C0A0 PC1.1 0x0055F710 PC1.0 0x0055FD00 XB1.0 ?.
bool BSTempEffectDecal::CheckShouldSave()
{
    if (!pDecalData)
        return false;
    TESObjectREFR* pref = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(pDecalData->iDestFormID));
    if (pDecalData->iDestFormID && !pref)
        return false;
    if (pref && !pref->m_spData3D)
        return false;
    return true;
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0055F760 PC1.0 0x0055FD50 XB1.0 ?.
UInt16 BSTempEffectDecal::GetSaveSize()
#else
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0056C030 XB1.2.1 0x822C5DE0 PC1.2 0x0056BF50 PC1.1 - PC1.0 - XB1.0 -.
UInt32 BSTempEffectDecal::GetSaveSize()
#endif
{
    UInt32 isize = 0;
    if (pSaveLoadGame->UseSaveGameBlocks())
        isize = 6;
    isize += BSTempEffect::GetSaveSize();
    // The platform file name of the decal texture.
    NiSourceTexture* pTexture = pDecalData->spDecalTexture;
    const char* pFileName;
    if (pDecalData->spDecalTexture)
        pFileName = pTexture->GetFilename();
    else
        pFileName = 0;
    isize += pSaveLoadGame->GetFileNameSaveSize(pFileName) + 0x35;
    LOG_SAVE_SIZE(isize, 0x90, "..\\TES Shared\\TempEffects\\BSTempEffectDecal.cpp");
    return isize;
}

SInt32 GetShaderGeometryIndex(NiAVObject* apObject, BSShaderProperty* apTarget, bool abSkipDecals, bool abBlocksOnly);
UInt32 GetGeometryCountInSceneGraph(NiAVObject* apObject, bool abSkipDecals, bool abBlocksOnly);

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0056C1D0 XB1.2.1 0x822C5EC8 PC1.2 0x0056C0F0 PC1.1 0x0055F820 PC1.0 0x0055FE10 XB1.0 ?.
void BSTempEffectDecal::SaveGame()
{
    SAVE_BLOCK_BEGIN_LOG();
    BSTempEffect::SaveGame();
    NiSourceTexture* pTexture = pDecalData->spDecalTexture;
    const char* pFileName;
    if (pTexture)
        pFileName = pTexture->GetFilename();
    else
        pFileName = 0;
    pSaveLoadGame->SaveFileName(pFileName);
    pSaveLoadGame->SaveGameData(&pDecalData->iGeometryIndex, 4);
    NiQuaternion quat;
    quat.FromRotation(pDecalData->pProjection.m_Rotate);
    pSaveLoadGame->SaveGameData(&quat, 0x10);
    pSaveLoadGame->SaveGameData(&pDecalData->pProjection.m_Translate, 0xC);
    pSaveLoadGame->SaveGameData(&pDecalData->pProjection.m_fScale, 4);
    pSaveLoadGame->SaveNumericID(&pDecalData->iDestFormID, 4);
    pSaveLoadGame->SaveGameData(&pDecalData->fTimer, 4);
    pSaveLoadGame->SaveGameData(&pDecalData->cSubTexture, 1);
    TESObjectREFR* pref = 0;
    if (pDecalData->iDestFormID)
        pref = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(pDecalData->iDestFormID));
    NiAVObject*proot;
    bool brestrictToBlocks = false;
    if (pref)
        proot = (NiNode*)(NiAVObject*)pref->m_spData3D;
    else
    {
        proot = pCell->Get3D();
        brestrictToBlocks = true;
    }
    SInt32 iscenegraphGeometryIndex = GetShaderGeometryIndex(proot, pDecalData->spShaderProp, true, brestrictToBlocks);
    if (iscenegraphGeometryIndex == -1 && pref == (TESObjectREFR*)pPlayer)
    {
        proot = (NiNode*)pPlayer->Get3D(true);
        iscenegraphGeometryIndex = GetShaderGeometryIndex(proot, pDecalData->spShaderProp, true, brestrictToBlocks);
    }
    SInt32 iscenegraphGeometryCount = GetGeometryCountInSceneGraph(proot, true, brestrictToBlocks);
    if (iscenegraphGeometryIndex == -1)
    {
        if (pref)
            Warning("Could not find geometry index for reference %08X %s", pref->GetFormID(), pref->GetFormEditorID());
        else
            Warning("Could not find geometry index for UNKNOWN reference");
    }
    pSaveLoadGame->SaveGameData(&iscenegraphGeometryCount, 4);
    pSaveLoadGame->SaveGameData(&iscenegraphGeometryIndex, 4);
    SAVE_BLOCK_END(0xD2, "..\\TES Shared\\TempEffects\\BSTempEffectDecal.cpp");
}

NiAVObject* GetGeometryByIndexInSceneGraph(NiAVObject* apRoot, SInt32 aiIndex, bool abIgnoreDecals, bool abRestrictToBlocks);

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0056C4C0 XB1.2.1 0x822C61C0 PC1.2 0x0056C3E0 PC1.1 0x0055FB10 PC1.0 0x00560100 XB1.0 ?.
bool BSTempEffectDecal::LoadGame()
{
    LOAD_BLOCK_BEGIN_OUTER(0xDB, "..\\TES Shared\\TempEffects\\BSTempEffectDecal.cpp");
    bool bvalid = BSTempEffect::LoadGame();
    pDecalData = new DECAL_DATA();
    char ptextureFileName[0x104];
    if (pSaveLoadGame->LoadFileName(ptextureFileName))
        pDecalData->spDecalTexture = tes->CreateTextureImage(ptextureFileName, 0, 0);
    if (!pDecalData->spDecalTexture)
        bvalid = false;
    pSaveLoadGame->LoadGameData(&pDecalData->iGeometryIndex, 4);
    NiQuaternion quat;
    pSaveLoadGame->LoadGameData(&quat, 0x10);
    quat.ToRotation(pDecalData->pProjection.m_Rotate);
    pSaveLoadGame->LoadGameData(&pDecalData->pProjection.m_Translate, 0xC);
    pSaveLoadGame->LoadGameData(&pDecalData->pProjection.m_fScale, 4);
    pSaveLoadGame->LoadNumericID(&pDecalData->iDestFormID, 4);
    pSaveLoadGame->LoadGameData(&pDecalData->fTimer, 4);
    pSaveLoadGame->LoadGameData(&pDecalData->cSubTexture, 1);
    SInt32 iscenegraphGeometryCount;
    SInt32 iscenegraphGeometryIndex;
    pSaveLoadGame->LoadGameData(&iscenegraphGeometryCount, 4);
    pSaveLoadGame->LoadGameData(&iscenegraphGeometryIndex, 4);
    TESObjectREFR* pref = 0;
    if (pDecalData->iDestFormID)
        pref = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(pDecalData->iDestFormID));
    // Cell decals count only block geometry.
    bool brestrictToBlocks = false;
    NiAVObject* proot = 0;
    if (pref)
        proot = pref->m_spData3D;
    else if (GetCell())
    {
        proot = this->pCell->Get3D();
        brestrictToBlocks = true;
    }
    if (!proot || !bvalid)
        bvalid = false;
    else
    {
        SInt32 iscenegraphGeometryCount2 = GetGeometryCountInSceneGraph(proot, true, brestrictToBlocks);
        if (iscenegraphGeometryCount != iscenegraphGeometryCount2 && pref == pPlayer)
        {
            // The player's decal may be on the first-person model.
            proot = pPlayer->Get3D(true);
            iscenegraphGeometryCount2 = GetGeometryCountInSceneGraph(proot, true, brestrictToBlocks);
        }
        if (iscenegraphGeometryCount != iscenegraphGeometryCount2)
        {
            if (pref)
                Warning("Geometry count has changed on reference %08X %s.  Original count was %i, current count is %i",
                    pref->GetFormID(), pref->GetFormEditorID(), iscenegraphGeometryCount, iscenegraphGeometryCount2);
            else if (GetCell())
                Warning("Geometry count has changed on cell %08X %s's 3D.  Original count was %i, current count is %i",
                    pCell->GetFormID(), pCell->GetFormEditorID(), iscenegraphGeometryCount, iscenegraphGeometryCount2);
            bvalid = false;
        }
        if (iscenegraphGeometryCount == iscenegraphGeometryCount2)
        {
            NiAVObject* pobj3D = GetGeometryByIndexInSceneGraph(proot, iscenegraphGeometryIndex, true, brestrictToBlocks);
            if (!pobj3D)
            {
                if (pref)
                    Warning("Could not find geometry with index %i on reference %08X %s", iscenegraphGeometryIndex, pref->GetFormID(), pref->GetFormEditorID());
                else if (GetCell())
                    Warning("Could not find geometry with index %i on cell %08X %s", iscenegraphGeometryIndex, pCell->GetFormID(), pCell->GetFormEditorID());
                bvalid = false;
            }
            else
            {
                NiAVObject* pTriGeometry = (NiAVObject*)pobj3D->IsTriBasedGeom();
                pDecalData->spShaderProp = (pTriGeometry->GetProperty(NiProperty::SHADE) && (SInt32)((BSShaderProperty*)pTriGeometry->GetProperty(NiProperty::SHADE))->GetShaderPropertyType() >= 1
                    && (SInt32)((BSShaderProperty*)pTriGeometry->GetProperty(NiProperty::SHADE))->GetShaderPropertyType() <= 10)
                    ? (BSShaderLightingProperty*)pTriGeometry->GetProperty(NiProperty::SHADE) : 0;
                if (!pDecalData->spShaderProp)
                {
                    Warning("There is no shader property on geometry with index %i on reference %08X %s", iscenegraphGeometryIndex, pref->GetFormID(), pref->GetFormEditorID());
                    bvalid = false;
                }
            }
        }
    }
    LOAD_BLOCK_END_NORETURN(0x141, "..\\TES Shared\\TempEffects\\BSTempEffectDecal.cpp");
    // A restored decal is added to the lighting property's decal list.
    if (bvalid)
        pDecalData->spShaderProp->AddDecal((DECAL_DATA*)pDecalData);
    else
        pDecalData->spShaderProp = 0;
    return bvalid;
}
