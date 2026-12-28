// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TempEffects/BSTempEffectGeometryDecal.cpp).
#include "BSShared/BSAssert.h"
#include "OblivionVersion.h"
#include <algorithm>
#include "BSShader/BSShaderManager.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShader.h"
#include <math.h>
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/MessageHandler.h"
#include <stdio.h>
#include <string.h>
#include "TESShared/TempEffects/BSTempEffectGeometryDecal.h"
#include "TESShared/TES.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/GlobalFunc.h"

// FUNCTION PC1.2.1 0x0056CDE0 XB1.2.1 ? PC1.2 0x0056CD00 PC1.1 0x00560410 PC1.0 0x00560A00 XB1.0 ?.
BSTempEffectGeometryDecal::BSTempEffectGeometryDecal()
{
    bFinished = false;
    pDecalData = 0;
    spDecalGeometry = 0;
    pOldIndex = 0;
    pGeometry = 0;
}

// FUNCTION PC1.2.1 0x0056CE90 XB1.2.1 0x822C67C0 PC1.2 0x0056CDB0 PC1.1 0x005604B0 PC1.0 0x00560AA0 XB1.0 ?.
BSTempEffectGeometryDecal::BSTempEffectGeometryDecal(TESObjectCELL* apCell, float afLifetime, DECAL_DATA* apDecalData, NiTriBasedGeom* apGeometry,
    NiPoint3 apOrigin, NiPoint3 apVector, float afScale, float afRotation)
    : BSTempEffect(apCell, afLifetime)
{
    bFinished = false;
    pDecalData = apDecalData;
    apDecalData->pProjection.MakeIdentity();
    spDecalGeometry = 0;
    pOldIndex = 0;
    spTargetGeom = apGeometry;
    spParent = (NiNode*)apGeometry->GetParent();
    pOrigin = apOrigin;
    pVector = apVector;
    fScale = afScale;
    fRotation = afRotation;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0056FB40 XB1.2.1 0x822C9008 PC1.2 0x0056FA60 PC1.1 0x005637B0 PC1.0 0x00563940 XB1.0 ?.
void BSTempEffectGeometryDecal::Initialize()
{
    NiGeometry* pGeom = (NiGeometry*)(NiObject*)spTargetGeom;
    if (!pGeom->GetSkinInstance())
    {
        BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TempEffects\\BSTempEffectGeometryDecal.cpp", 981);
        return;
    }
    if (!bInitialized && spParent->GetRefCount() > 1 && pGeom->GetRefCount() > 1)
    {
        NiAdditionalGeometryData* pObj = pGeom->GetModelData() ? pGeom->GetModelData()->GetAdditionalGeometryData() : 0;
        if (pObj->GetVBReady())
            InitializeUsingADG();
        else
            InitializeUsingData();
    }
    this->bInitialized = true;
    this->spTargetGeom = 0;
    this->spParent = 0;
}

// FUNCTION PC1.2.1 0x005704A0 XB1.2.1 0x822C90E8 PC1.2 0x005703C0 PC1.1 0x00563870 PC1.0 0x00563A10 XB1.0 ?.
BSTempEffectGeometryDecal::~BSTempEffectGeometryDecal()
{
    if (spDecalGeometry)
    {
        if (((NiAVObject*)(NiObject*)this->spDecalGeometry)->GetParent())
            ((NiAVObject*)(NiObject*)spDecalGeometry)->GetParent()->DetachChild((NiAVObject*)(NiObject*)spDecalGeometry);
        spDecalGeometry = 0;
    }
#ifdef VIBLIVION
    if (pDecalData)
    {
        if (pDecalData->spShaderProp)
            ((BSShaderLightingProperty*)(BSShaderProperty*)pDecalData->spShaderProp)->RemoveDecal(pDecalData);
        pDecalData->spShaderProp = 0;
    }
#else
    if (pDecalData->spShaderProp)
        ((BSShaderLightingProperty*)(BSShaderProperty*)pDecalData->spShaderProp)->RemoveDecal(pDecalData);
    pDecalData->spShaderProp = 0;
#endif
    if (pOldIndex)
        delete this->pOldIndex;
    delete pDecalData;
    spTargetGeom = 0;
    spParent = 0;
}


// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0056CCE0 XB1.2.1 0x822C9268 PC1.2 0x0056CC00 PC1.1 0x005603B0 PC1.0 0x005609A0 XB1.0 ?.
bool BSTempEffectGeometryDecal::Update(float afTimeDelta)
{
    if (bFinished)
        return false;
    bool ret = BSTempEffect::Update(afTimeDelta);
    pDecalData->fTimer = fAge / fLifetime;
    return ret;
}

// INIT PC1.2.1 0x009FAC20 XB1.2.1 ? PC1.2 0x009FA940 PC1.1 0x009C85C0 PC1.0 0x009B8D90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A694 XB1.2.1 0x82AF2F90 PC1.2 0x00B3A694 PC1.1 0x00AFA74C PC1.0 0x00AE12AC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(BSTempEffectGeometryDecal, BSTempEffect);

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0056D480 XB1.2.1 0x822C92A8 PC1.2 0x0056D3A0 PC1.1 0x00560600 PC1.0 0x00560BF0 XB1.0 ?.
bool BSTempEffectGeometryDecal::CheckShouldSave()
{
    if (!pDecalData || !spDecalGeometry)
        return false;
    TESObjectREFR* pref = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(pDecalData->iDestFormID));
    if (pDecalData->iDestFormID && !pref)
        return false;
    if (!pref || !pref->m_spData3D)
        return false;
    return true;
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00560660 PC1.0 0x00560C50 XB1.0 ?.
UInt16 BSTempEffectGeometryDecal::GetSaveSize()
#else
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0056D4E0 XB1.2.1 0x822C9340 PC1.2 0x0056D400 PC1.1 - PC1.0 - XB1.0 -.
UInt32 BSTempEffectGeometryDecal::GetSaveSize()
#endif
{
    UInt32 uiSize = 0;
    if (pSaveLoadGame->UseSaveGameBlocks())
        uiSize = 6;
    uiSize += BSTempEffect::GetSaveSize();
    const char* pFileName;
    if (pDecalData->spDecalTexture)
        pFileName = pDecalData->spDecalTexture->GetFilename();
    else
        pFileName = 0;
    NiGeometry* pShape = (NiGeometry*)(NiObject*)spDecalGeometry;
    uiSize += pSaveLoadGame->GetFileNameSaveSize(pFileName) + 0x35;
    NiTriShapeData* pgeomData = (NiTriShapeData*)(NiGeometryData*)pShape->GetModelData();
    NiSkinData* pSkinData = pShape->GetSkinInstance()->GetSkinData();
    NiSkinData::BoneData* pboneData = pSkinData->GetBoneData();
    UInt16 usBones = (UInt16)pSkinData->GetBoneCount();
    UInt16 usTriListLength = (UInt16)pgeomData->GetTriListLength();
    UInt16 usVertices = pgeomData->GetVertexCount();
    uiSize += (usTriListLength + usVertices * 3 * 4) * 2 + 6;
    SInt32 iBoneCount = usBones;
    for (SInt32 i = 0; i < iBoneCount; i++)
        uiSize += pboneData[i].m_usVerts * 8 + 2;
    LOG_SAVE_SIZE(uiSize, OBLIVION_SRC_LINE(0x51D, 0x51A, 0x51A), "..\\TES Shared\\TempEffects\\BSTempEffectGeometryDecal.cpp");
    return uiSize;
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0056D5F0 XB1.2.1 0x822C94A8 PC1.2 0x0056D510 PC1.1 0x00560770 PC1.0 0x00560D60 XB1.0 ?.
void BSTempEffectGeometryDecal::SaveGame()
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
    TESObjectREFR* pref = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(pDecalData->iDestFormID));
    BS_ASSERT_LINE(pref, "C:\\Projects\\tes4\\TES Shared\\TempEffects\\BSTempEffectGeometryDecal.cpp", 1338);
    NiAVObject*proot = (NiNode*)(NiAVObject*)pref->m_spData3D;
    BS_ASSERT_LINE(proot, "C:\\Projects\\tes4\\TES Shared\\TempEffects\\BSTempEffectGeometryDecal.cpp", 1340);
    NiAVObject* pgeom = pGeometry;
    if (!pgeom)
        Warning("Could not find attached geometry for decal on reference  %08X %s", pref->GetFormID(), pref->GetFormEditorID());
    SInt32 iscenegraphGeometryIndex = GetGeometryIndexInSceneGraph(proot, pgeom, true, false);
    if (iscenegraphGeometryIndex == -1 && pref == (TESObjectREFR*)pPlayer)
    {
        proot = (NiNode*)pPlayer->Get3D(true);
        iscenegraphGeometryIndex = GetGeometryIndexInSceneGraph(proot, pgeom, true, false);
    }
    SInt32 iscenegraphGeometryCount = GetGeometryCountInSceneGraph(proot, true, false);
    if (iscenegraphGeometryIndex == -1)
        Warning("Could not find geometry index for reference %08X %s", pref->GetFormID(), pref->GetFormEditorID());
    pSaveLoadGame->SaveGameData(&iscenegraphGeometryCount, 4);
    pSaveLoadGame->SaveGameData(&iscenegraphGeometryIndex, 4);
    NiGeometry* pShape = (NiGeometry*)(NiObject*)spDecalGeometry;
    NiTriShapeData* pgeomData = (NiTriShapeData*)(NiGeometryData*)pShape->GetModelData();
    NiSkinInstance* pskin = pShape->GetSkinInstance();
    NiSkinData::BoneData* pboneData = pskin->GetSkinData()->GetBoneData();
    UInt16 ivertexCount = pgeomData->GetVertexCount();
    UInt16 iindexCount = (UInt16)pgeomData->GetTriListLength();
    UInt16 iboneCount = (UInt16)pskin->GetSkinData()->GetBoneCount();
    pSaveLoadGame->SaveGameData(&ivertexCount, 2);
    pSaveLoadGame->SaveGameData(&iindexCount, 2);
    pSaveLoadGame->SaveGameData(&iboneCount, 2);
    pSaveLoadGame->SaveGameData(pgeomData->GetVertices(), ivertexCount * 3 * 4);
    pSaveLoadGame->SaveGameData(pgeomData->GetNormals(), ivertexCount * 3 * 4);
    pSaveLoadGame->SaveGameData(pgeomData->GetTriList(), iindexCount * 2);
    for (SInt32 i = 0; i < iboneCount; i++)
    {
        UInt16 iboneVerts = pboneData[i].m_usVerts;
        pSaveLoadGame->SaveGameData(&iboneVerts, 2);
        for (UInt32 iblockHeader = 0; iblockHeader < iboneVerts; iblockHeader++)
            pSaveLoadGame->SaveGameData(&pboneData[i].m_pkBoneVertData[iblockHeader], 8);
    }
    SAVE_BLOCK_END(OBLIVION_SRC_LINE(0x580, 0x57D, 0x57D), "..\\TES Shared\\TempEffects\\BSTempEffectGeometryDecal.cpp");
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0056FC00 XB1.2.1 0x822C9908 PC1.2 0x0056FB20 PC1.1 0x00560FE0 PC1.0 0x00561600 XB1.0 ?.
bool BSTempEffectGeometryDecal::LoadGame()
{
    LOAD_BLOCK_BEGIN_OUTER(OBLIVION_SRC_LINE(0x589, 0x586, 0x586), "..\\TES Shared\\TempEffects\\BSTempEffectGeometryDecal.cpp");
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
    UInt16 ivertexCount;
    UInt16 iindexCount;
    UInt16 iboneCount;
    pSaveLoadGame->LoadGameData(&ivertexCount, 2);
    pSaveLoadGame->LoadGameData(&iindexCount, 2);
    pSaveLoadGame->LoadGameData(&iboneCount, 2);
    NiPoint3* pvertices = new NiPoint3[ivertexCount];
    NiPoint3* ptexCoords = new NiPoint3[ivertexCount];
    UInt16* pindices = new UInt16[iindexCount];
    NiSkinData::BoneData* pboneData = new NiSkinData::BoneData[iboneCount];
    pSaveLoadGame->LoadGameData(pvertices, ivertexCount * 12);
    pSaveLoadGame->LoadGameData(ptexCoords, ivertexCount * 12);
    pSaveLoadGame->LoadGameData(pindices, iindexCount * 2);

    TESObjectREFR* pref;
    NiAVObject* proot;
    if (!pDecalData->iDestFormID
        || !(pref = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(pDecalData->iDestFormID)))
        || !(proot = pref->m_spData3D))
        bvalid = false;
    else
    {
        UInt32 iscenegraphGeometryCount2 = GetGeometryCountInSceneGraph(proot, true, false);
        if (iscenegraphGeometryCount != iscenegraphGeometryCount2 && pref == (TESObjectREFR*)pPlayer)
        {
            // The player's decal may be on the first-person model.
            proot = pPlayer->Get3D(true);
            iscenegraphGeometryCount2 = GetGeometryCountInSceneGraph(proot, true, false);
        }
        if (iscenegraphGeometryCount != iscenegraphGeometryCount2)
        {
            Warning("Geometry count has changed on reference %08X %s.  Original count was %i, current count is %i",
                pref->GetFormID(), pref->GetFormEditorID(), iscenegraphGeometryCount, iscenegraphGeometryCount2);
            bvalid = false;
        }
        if (iscenegraphGeometryCount == iscenegraphGeometryCount2)
        {
            NiAVObject* pobj3D = GetGeometryByIndexInSceneGraph(proot, iscenegraphGeometryIndex, true, false);
            if (!pobj3D)
            {
                Warning("Could not find geometry with index %i on reference %08X %s", iscenegraphGeometryIndex, pref->GetFormID(), pref->GetFormEditorID());
                bvalid = false;
            }
            else
            {
                spTargetGeom = (NiTriBasedGeom*)pobj3D->IsTriBasedGeom();
                if (!this->spTargetGeom)
                {
                    Warning("Found geometry with index %i on reference %08X %s is not a TriShape", iscenegraphGeometryIndex, pref->GetFormID(), pref->GetFormEditorID());
                    bvalid = false;
                }
                else
                {
                    spParent = (NiNode*)((NiAVObject*)(NiTriBasedGeom*)spTargetGeom)->GetParent();
                    if (!this->spParent)
                    {
                        Warning("Found geometry with index %i on reference %08X %s has no parent", iscenegraphGeometryIndex, pref->GetFormID(), pref->GetFormEditorID());
                        bvalid = false;
                    }
                }
            }
        }
    }

    // The saved bone layout must match the current skin.
    NiSkinData::BoneData* ptargetBones = 0;
    if (spTargetGeom && spTargetGeom->GetSkinInstance() && spTargetGeom->GetSkinInstance()->GetSkinData())
    {
        ptargetBones = spTargetGeom->GetSkinInstance()->GetSkinData()->GetBoneData();
        if (spTargetGeom->GetSkinInstance()->GetSkinData()->GetBoneCount() != iboneCount)
            bvalid = false;
    }
    else
        bvalid = false;

    UInt16 iboneVerts;
    for (SInt32 i = 0; i < iboneCount; i++)
    {
        pSaveLoadGame->LoadGameData(&iboneVerts, 2);
        if (bvalid)
        {
            NiSkinData::BoneData* pBone = &pboneData[i];
            pBone->m_usVerts = iboneVerts;
            pBone->m_pkBoneVertData = new NiSkinData::BoneVertData[iboneVerts];
            if (pSaveLoadGame->GetCurrentVersion() >= 0x67)
            {
                for (UInt32 j = 0; j < iboneVerts; j++)
                    pSaveLoadGame->LoadGameData(&pBone->m_pkBoneVertData[j], 8);
            }
            if (pSaveLoadGame->GetCurrentVersion() < 0x67)
                pSaveLoadGame->LoadGameData(pBone->m_pkBoneVertData, iboneVerts * 8);
            // The skin-to-bone transform comes from the live skin.
            memcpy(&pBone->m_kSkinToBone, &ptargetBones[i].m_kSkinToBone, sizeof(NiTransform));
        }
        else
            pSaveLoadGame->AdvanceBuffer(iboneVerts * 8);
    }

    if (bvalid)
        CreateGeometry(spTargetGeom, ivertexCount, iindexCount, pvertices, ptexCoords,
            pindices, pboneData);
    else
    {
        pDecalData->spShaderProp = 0;
        spDecalGeometry = 0;
        for (UInt32 i = 0; i < iboneCount; i++)
        {
            if (pboneData[i].m_pkBoneVertData)
                delete pboneData[i].m_pkBoneVertData;
        }
        delete pboneData;
        delete pvertices;
        delete ptexCoords;
        delete pindices;
    }
    LOAD_BLOCK_END_NORETURN(OBLIVION_SRC_LINE(0x643, 0x643, 0x640), "..\\TES Shared\\TempEffects\\BSTempEffectGeometryDecal.cpp");
    return bvalid;
}

#include "TESShared/BSTimer.h"

// Whether a triangle of the decal-space vertices touches the decal: it straddles the box in x or y while reaching
// above the surface, or one of its corners lies inside.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0056CB70 XB1.2.1 0x822C6988 PC1.2 0x0056CA90 PC1.1 0x00560230 PC1.0 0x00560820 XB1.0 ?.
bool BSTempEffectGeometryDecal::ShouldAddTriangle(UInt32 aiIndex, SInt32 aiBaseVertex, bool abStrip, UInt16* apIB,
    NiPoint3* apTexCoords, UInt16* apusVertexMap)
{
    bool baddTri = false;
    // Low x, high x, low y, high y, above the plane.
    bool bbounds[5] = {};
    for (int i = 0; i < 3; i++)
    {
        UInt16 iindex; if (abStrip) iindex = apIB[aiIndex + i] + aiBaseVertex; else iindex = apIB[i + aiIndex * 3] + aiBaseVertex;
        if (apusVertexMap)
            iindex = apusVertexMap[iindex];
        NiPoint3* pV = &apTexCoords[iindex];
        if (pV->x < 0.0f)
            bbounds[0] = true;
        else if (pV->x > 1.0f)
            bbounds[1] = true;
        if (pV->y < 0.0f)
            bbounds[2] = true;
        else if (pV->y > 1.0f)
            bbounds[3] = true;
        if (pV->z > 0.1f)
            bbounds[4] = true;
        if (pV->x > 0.0f && pV->x < 1.0f && pV->y > 0.0f && pV->y < 1.0f && pV->z > 0.1f)
            baddTri = true;
    }
    if (((bbounds[0] && bbounds[1]) || (bbounds[2] && bbounds[3])) && bbounds[4])
        return true;
    return baddTri;
}

// Builds the decal on a skinned shape: projects the vertices into decal space (x and y over the decal size,
// z fading with the distance from the surface and with normals facing away), keeps the triangles that touch the
// decal, remaps their vertices and rebuilds the bone vertex weights for the kept vertices, then creates the
// decal geometry from the source vertices pushed out along their normals.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0056D9E0 XB1.2.1 0x822C6B00 PC1.2 0x0056D900 PC1.1 0x00561820 PC1.0 0x00561E40 XB1.0 ?.
void BSTempEffectGeometryDecal::InitializeUsingADG()
{
    NiSkinInstance* pskin = ((NiGeometry*)(NiObject*)spTargetGeom)->GetSkinInstance();
    UInt32 ibaseVertex = pskin->GetSkinPartition()->GetPartitionCount();
    NiMatrix3 kobjrot = ((NiGeometry*)(NiObject*)this->spTargetGeom)->GetWorldRotate();
    NiMatrix3 kinvobjrot = kobjrot.Inverse();
    NiPoint3* pDecalNormal = &pVector;
    NiPoint3 knorm;
    NiMatrix3::TransformNormals(kobjrot, 1, pDecalNormal, &knorm);
    NiMatrix3 kzrot;
    kzrot.MakeZRotation(this->fRotation);
    NiMatrix3 kproj;
    kproj = kzrot * BSUtilities::GetRotationZToVector(*pDecalNormal);
    NiTransform ktransf = ((NiGeometry*)(NiObject*)spTargetGeom)->GetWorldTransform();
    ktransf.m_Translate.x -= this->pOrigin.x;
    ktransf.m_Translate.y -= this->pOrigin.y;
    ktransf.m_Translate.z -= this->pOrigin.z;
    NiGeometryDataIteratorNiPoint3 vertexIterator(0, 0, 0, false);
    NiGeometryDataIteratorNiPoint3 normalIterator(0, 0, 0, false);
    NiGeometryDataIteratorNiPoint2 textureIterator(0, 0, 0, false);
    NiGeometryDataIteratorNiBlendWeights weightIterator(0, 0, 0, false);
    NiGeometryDataIteratorNiBlendIndices indicesIterator(0, 0, 0, false);
#if OBLIVION_VERSION < OBLIVION_1_1_425
    NiAdditionalGeometryData* pADG = ((NiGeometry*)(NiObject*)spTargetGeom)->GetAdditionalGeometryData();
    BS_ASSERT_LINE(pADG && pADG->GetVBReady(), "C:\\Projects\\tes4\\TES Shared\\TempEffects\\BSTempEffectGeometryDecal.cpp", 233);
    int ivertex = pADG->GetVertexCount();
#else
    int ivertex = ((NiGeometry*)(NiObject*)spTargetGeom)->GetAdditionalGeometryData()->GetVertexCount();
#endif
    bool blocked = ((NiGeometry*)(NiObject*)spTargetGeom)->GetModelData()->LockPackedVertexData(false);
    ((NiGeometry*)(NiObject*)spTargetGeom)->GetModelData()->GetVerticesIterator(vertexIterator);
    ((NiGeometry*)(NiObject*)spTargetGeom)->GetModelData()->GetNormalsIterator(normalIterator);
    ((NiGeometry*)(NiObject*)spTargetGeom)->GetModelData()->GetTextureSetIterator(0, textureIterator);
    ((NiGeometry*)(NiObject*)spTargetGeom)->GetModelData()->GetBlendWeightsIterator(weightIterator);
    ((NiGeometry*)(NiObject*)spTargetGeom)->GetModelData()->GetBlendIndicesIterator(indicesIterator);
    NiSkinPartition::Partition* pskinPartitions = pskin->GetSkinPartition()->GetPartitions();
    UInt16 itricount = 0;
    UInt16 iindexcount = 0;
    for (int i = 0; i < (int)ibaseVertex; i++)
    {
        itricount += pskinPartitions[i].m_usTriangles;
        bool baddtri = pskinPartitions[i].m_usStrips > 0;
        iindexcount = baddtri ? itricount + 2 : itricount * 3;
    }
    UInt16* pindex = new UInt16[iindexcount * 3];
    UInt32* pindMapping = new UInt32[ivertex];
    memset(pindMapping, -1, ivertex * 4);
    NiPoint3* ptexcoord = new NiPoint3[ivertex];
    NiBlendWeights* pweights = new NiBlendWeights[ivertex];
    NiSkinData* pskinData = pskin->GetSkinData();
    if (!pskinData->GetBoneData())
        return;
    NiPoint3* pskinnedv = new NiPoint3[ivertex];
    NiPoint3* pskinnedn = new NiPoint3[ivertex];
    pskin->DeformWithIterators(&vertexIterator, &weightIterator, &indicesIterator, &normalIterator, ivertex, pskinnedv,
        pskinnedn, 0xC);
    NiSkinData::BoneData* pboneData = pskin->GetSkinData()->GetBoneData();
    int iBones = pskin->GetSkinData()->GetBoneCount();
    NiSkinData::BoneData* pnewBoneData = new NiSkinData::BoneData[iBones];
    for (int i = 0; i < iBones; i++)
    {
        pnewBoneData[i].m_kSkinToBone = pboneData[i].m_kSkinToBone;
        if (i == 0)
            pnewBoneData[i].m_pkBoneVertData = new NiSkinData::BoneVertData[ivertex * 4];
        else
            pnewBoneData[i].m_pkBoneVertData = new NiSkinData::BoneVertData[ivertex];
    }
    double dNormalY = knorm.y;
    double dNormalX = knorm.x;
    double dNormalZ = knorm.z;
    for (int i = 0; i < ivertex; i++)
    {
        NiPoint3 texcoord = NiPoint3::ZERO;
        NiPoint3 kpos = pskinnedv[i];
        NiPoint3 kmodelspaceray = pskinnedn[i];
        float* pWeight = (float*)((UInt8*)weightIterator.m_pvCurrentPosition + weightIterator.m_iStride * i);
        float fRest = 1.0f;
        for (int j = 0; j < 3; j++)
        {
            pweights[i][j] = pWeight[j];
            fRest -= pWeight[j];
        }
        pweights[i][3] = fRest;
        pweights[i][3] = 1.0f - (pweights[i][1] + pweights[i][0] + pweights[i][2]);
        if (pweights[i][3] < 0.0001)
            pweights[i][3] = 0.0f;
        NiPoint3 kworldpos = NiPoint3::ZERO;
        NiMatrix3::TransformVertices(ktransf.m_Rotate, ktransf.m_Translate, 1, &kpos, &kworldpos);
        NiMatrix3::TransformVertices(kproj, NiPoint3::ZERO, 1, &kworldpos, &texcoord);
        ptexcoord[i].x = texcoord.x / this->fScale + 0.5;
        ptexcoord[i].y = texcoord.y / this->fScale + 0.5;
        float projdot = kmodelspaceray.y * dNormalY + kmodelspaceray.x * dNormalX + kmodelspaceray.z * dNormalZ;
        float fFade = pow(1.0f - NiMax(projdot, 0.0f), 10);
        ptexcoord[i].z = (1.0f - fabsf(texcoord.z) * 0.00390625) * fFade;
    }
    UInt16 inewvertex = 0;
    UInt16 usNewTris = 0;
    UInt16 usBase = 0;
    for (int iPartition = 0; iPartition < (int)ibaseVertex; iPartition++)
    {
        NiSkinPartition::Partition& kPartition = pskinPartitions[iPartition];
        int iTriangles = kPartition.m_usTriangles;
        bool bstrip = kPartition.m_usStrips > 0;
        UInt16* pgeomindex = kPartition.m_pusTriList;
        bool bstripflip = false;
        for (int iTri = 0; iTri < iTriangles; iTri++)
        {
            UInt16 usA;
            UInt16 usB;
            UInt16 usC;
            if (bstrip)
            {
                usA = pgeomindex[iTri] + usBase;
                usB = pgeomindex[iTri + 1] + usBase;
                usC = pgeomindex[iTri + 2] + usBase;
            }
            else
            {
                usA = pgeomindex[iTri * 3] + usBase;
                usB = pgeomindex[iTri * 3 + 1] + usBase;
                usC = pgeomindex[iTri * 3 + 2] + usBase;
            }
            if (usA != usB && usA != usC && usB != usC
                && ShouldAddTriangle(iTri, usBase, bstrip, pgeomindex, ptexcoord, 0))
            {
                for (int k = 0; k < 3; k++)
                {
                    UInt16 usIndex; if (bstrip) usIndex = pgeomindex[iTri + k] + usBase; else usIndex = pgeomindex[iTri * 3 + k] + usBase;
                    if (pindMapping[usIndex] == 0xFFFFFFFF)
                    {
                        pindMapping[usIndex] = inewvertex;
                        pindex[usNewTris++] = inewvertex;
                        BS_ASSERT_LINE(usNewTris < (UInt32)(iindexcount * 3), "C:\\Projects\\tes4\\TES Shared\\TempEffects\\BSTempEffectGeometryDecal.cpp", 445);
                        UInt8* pBones = (UInt8*)((UInt8*)indicesIterator.m_pvCurrentPosition + indicesIterator.m_iStride * usIndex);
                        float* pVertexWeights = &pweights[usIndex][0];
                        for (int j = 0; j < 4; j++)
                        {
                            if (pVertexWeights[j] != 0.0f)
                            {
#if OBLIVION_VERSION < OBLIVION_1_1_425
                                UInt16 usBone = kPartition.m_pusBones[pBones[3 - j]];
                                NiSkinData::BoneData& kBone = pnewBoneData[usBone];
                                BS_ASSERT_LINE(kBone.m_usVerts < (usBone ? ivertex : ivertex * 4), "C:\\Projects\\tes4\\TES Shared\\TempEffects\\BSTempEffectGeometryDecal.cpp", 468);
#else
                                NiSkinData::BoneData& kBone = pnewBoneData[kPartition.m_pusBones[pBones[3 - j]]];
#endif
                                kBone.m_pkBoneVertData[kBone.m_usVerts].m_usVert = inewvertex;
                                kBone.m_pkBoneVertData[kBone.m_usVerts].m_fWeight = pVertexWeights[j];
                                kBone.m_usVerts++;
                            }
                        }
                        inewvertex++;
                    }
                    else
                        pindex[usNewTris++] = (UInt16)pindMapping[usIndex];
                }
                if (bstrip && bstripflip)
                {
                    UInt16 usSwap = pindex[usNewTris - 3];
                    pindex[usNewTris - 3] = pindex[usNewTris - 1];
                    pindex[usNewTris - 1] = usSwap;
                }
            }
            if (bstrip)
                bstripflip = !bstripflip;
        }
        usBase += kPartition.m_usVertices;
    }
    delete[] pweights;
    if (inewvertex)
    {
        BS_ASSERT_LINE(usNewTris < (UInt32)(iindexcount * 3), "C:\\Projects\\tes4\\TES Shared\\TempEffects\\BSTempEffectGeometryDecal.cpp", 510);
        UInt16* pnewindex = new UInt16[usNewTris];
        memcpy(pnewindex, pindex, usNewTris * 2);
        NiPoint3* pgeomvertex = new NiPoint3[inewvertex];
        NiPoint3* pgeomtexcoord = new NiPoint3[inewvertex];
        for (int i = 0; i < ivertex; i++)
        {
            if (pindMapping[i] == 0xFFFFFFFF)
                continue;
            BS_ASSERT_LINE((SInt32)pindMapping[i] < inewvertex, "C:\\Projects\\tes4\\TES Shared\\TempEffects\\BSTempEffectGeometryDecal.cpp", 528);
            NiPoint3 kpos2 = *(NiPoint3*)((UInt8*)vertexIterator.m_pvCurrentPosition + vertexIterator.m_iStride * i);
            NiPoint3 knorm2 = *(NiPoint3*)((UInt8*)normalIterator.m_pvCurrentPosition + normalIterator.m_iStride * i);
            pgeomvertex[pindMapping[i]] = kpos2 + knorm2 * 0.05f;
            pgeomtexcoord[pindMapping[i]] = ptexcoord[i];
        }
        for (int i = 0; i < iBones; i++)
        {
            NiSkinData::BoneVertData* poldBoneVerts = pnewBoneData[i].m_pkBoneVertData;
            pnewBoneData[i].m_pkBoneVertData = new NiSkinData::BoneVertData[pnewBoneData[i].m_usVerts];
            memcpy(pnewBoneData[i].m_pkBoneVertData, poldBoneVerts, pnewBoneData[i].m_usVerts * sizeof(NiSkinData::BoneVertData));
            delete[] poldBoneVerts;
        }
        CreateGeometry(spTargetGeom, inewvertex, usNewTris, pgeomvertex, pgeomtexcoord, pnewindex,
            pnewBoneData);
    }
    else
    {
        for (int i = 0; i < iBones; i++)
        {
            delete[] pnewBoneData[i].m_pkBoneVertData;
            pnewBoneData[i].m_pkBoneVertData = 0;
        }
        delete[] pnewBoneData;
    }
    delete[] pskinnedv;
    delete[] pskinnedn;
    delete[] pindex;
    delete[] pindMapping;
    delete[] ptexcoord;
    if (blocked)
        ((NiGeometry*)(NiObject*)spTargetGeom)->GetModelData()->UnlockPackedVertexData();
}

// Builds the decal on a shape with plain vertex arrays: deforms the vertices with the skin, projects them into
// decal space like InitializeUsingADG, keeps the touching triangles through each partition's vertex map, keeps the
// bone weights of the kept vertices, then creates the decal geometry from the vertices pushed out along their
// normals.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0056ECD0 XB1.2.1 0x822C7BE8 PC1.2 0x0056EBF0 PC1.1 0x00562A20 PC1.0 0x00562C10 XB1.0 ?.
void BSTempEffectGeometryDecal::InitializeUsingData()
{
    NiSkinInstance* pskin = ((NiGeometry*)(NiObject*)spTargetGeom)->GetSkinInstance();
    UInt32 uiPartitions = pskin->GetSkinPartition()->GetPartitionCount();
    NiMatrix3 kobjrot = ((NiGeometry*)(NiObject*)this->spTargetGeom)->GetWorldRotate();
    NiMatrix3 kinvobjrot = kobjrot.Inverse();
    NiPoint3 knorm;
    NiMatrix3::TransformNormals(kobjrot, 1, &pVector, &knorm);
    NiMatrix3 kzrot;
    kzrot.MakeZRotation(this->fRotation);
    NiMatrix3 kproj;
    kproj = kzrot * BSUtilities::GetRotationZToVector(pVector);
    NiTransform ktransf = ((NiGeometry*)(NiObject*)spTargetGeom)->GetWorldTransform();
    ktransf.m_Translate -= pOrigin;
    NiSkinData* pskinData = pskin->GetSkinData();
    if (!pskinData->GetBoneData() || !pskinData->GetBoneData()->m_pkBoneVertData)
        return;
    int ivertex = ((NiGeometry*)(NiObject*)spTargetGeom)->GetModelData()->GetVertexCount();
    NiSkinPartition::Partition* pskinPartitions = pskin->GetSkinPartition()->GetPartitions();
    UInt16 iindexcount = 0;
    UInt16 itricount = 0;
    for (int i = 0; i < (int)uiPartitions; i++)
    {
        itricount += pskinPartitions[i].m_usTriangles;
        bool baddtri = pskinPartitions[i].m_usStrips > 0;
        iindexcount = baddtri ? itricount + 2 : itricount * 3;
    }
    UInt16* pindex = new UInt16[iindexcount * 3];
    UInt32* pindMapping = new UInt32[ivertex];
    memset(pindMapping, -1, ivertex * 4);
    NiPoint3* ptexcoord = new NiPoint3[ivertex];
    NiPoint3* pskinnedv = new NiPoint3[ivertex];
    NiPoint3* pskinnedn = new NiPoint3[ivertex];
    NiGeometryData* pModelData = ((NiGeometry*)(NiObject*)spTargetGeom)->GetModelData();
    pskin->Deform(pModelData->GetVertices(), pModelData->GetNormals(), pModelData->GetVertexCount(), pskinnedv, pskinnedn, 0, 0, 0xC);
    NiSkinData::BoneData* pboneData = pskin->GetSkinData()->GetBoneData();
    int iBones = pskin->GetSkinData()->GetBoneCount();
    NiSkinData::BoneData* pnewBoneData = new NiSkinData::BoneData[iBones];
    for (int i = 0; i < iBones; i++)
    {
        pnewBoneData[i].m_kSkinToBone = pboneData[i].m_kSkinToBone;
        if (i == 0)
            pnewBoneData[i].m_pkBoneVertData = new NiSkinData::BoneVertData[ivertex * 4];
        else
            pnewBoneData[i].m_pkBoneVertData = new NiSkinData::BoneVertData[ivertex];
    }
    double dNormalY = knorm.y;
    double dNormalX = knorm.x;
    double dNormalZ = knorm.z;
    for (int i = 0; i < ivertex; i++)
    {
        NiPoint3 texcoord = NiPoint3::ZERO;
        NiPoint3 kpos = pskinnedv[i];
        NiPoint3 kmodelspaceray = pskinnedn[i];
        NiPoint3 kworldpos = NiPoint3::ZERO;
        NiMatrix3::TransformVertices(ktransf.m_Rotate, ktransf.m_Translate, 1, &kpos, &kworldpos);
        NiMatrix3::TransformVertices(kproj, NiPoint3::ZERO, 1, &kworldpos, &texcoord);
        ptexcoord[i].x = texcoord.x / this->fScale + 0.5;
        ptexcoord[i].y = texcoord.y / this->fScale + 0.5;
        float projdot = (std::max)((float)(kmodelspaceray.y * dNormalY + kmodelspaceray.x * dNormalX + kmodelspaceray.z * dNormalZ), 0.0f);
        float fFade = pow(1.0f - projdot, 10);
        float fDepth = fabsf(texcoord.z);
        ptexcoord[i].z = (1.0f - fDepth * 0.00390625) * fFade;
    }
    UInt16 inewvertex = 0;
    UInt16 usNewTris = 0;
    for (int iPartition = 0; iPartition < (int)uiPartitions; iPartition++)
    {
        NiSkinPartition::Partition& kPartition = pskinPartitions[iPartition];
        int iTriangles = kPartition.m_usTriangles;
        UInt16* pMap = kPartition.m_pusVertexMap;
        bool bstrip = kPartition.m_usStrips > 0;
        UInt16* pgeomindex = kPartition.m_pusTriList;
        bool bstripflip = false;
        for (int iTri = 0; iTri < iTriangles; iTri++)
        {
            UInt16 ia;
            UInt16 ib;
            UInt16 ic;
            if (bstrip)
            {
                ia = pMap[pgeomindex[iTri]];
                ib = pMap[pgeomindex[iTri + 1]];
                ic = pMap[pgeomindex[iTri + 2]];
            }
            else
            {
                ia = pMap[pgeomindex[iTri * 3]];
                ib = pMap[pgeomindex[iTri * 3 + 1]];
                ic = pMap[pgeomindex[iTri * 3 + 2]];
            }
            if (ia != ib && ia != ic && ib != ic
                && ShouldAddTriangle(iTri, 0, bstrip, pgeomindex, ptexcoord, pMap))
            {
                for (int k = 0; k < 3; k++)
                {
                    UInt16 usIndex = pMap[pgeomindex[bstrip ? iTri + k : iTri * 3 + k]];
                    if (pindMapping[usIndex] == 0xFFFFFFFF)
                    {
                        pindMapping[usIndex] = inewvertex;
                        pindex[usNewTris++] = inewvertex;
                        BS_ASSERT_LINE(usNewTris < (UInt32)(iindexcount * 3), "C:\\Projects\\tes4\\TES Shared\\TempEffects\\BSTempEffectGeometryDecal.cpp", 804);
                        inewvertex++;
                    }
                    else
                        pindex[usNewTris++] = (UInt16)pindMapping[usIndex];
                }
                if (bstrip && bstripflip)
                {
                    UInt16 usSwap = pindex[usNewTris - 3];
                    pindex[usNewTris - 3] = pindex[usNewTris - 1];
                    pindex[usNewTris - 1] = usSwap;
                }
            }
            if (bstrip)
                bstripflip = !bstripflip;
        }
    }
    if (inewvertex)
    {
        UInt16* pnewindex = new UInt16[usNewTris];
        memcpy(pnewindex, pindex, usNewTris * 2);
        NiPoint3* pvertex = ((NiGeometry*)(NiObject*)spTargetGeom)->GetModelData()->GetVertices();
        NiPoint3* pnormals = ((NiGeometry*)(NiObject*)spTargetGeom)->GetModelData()->GetNormals();
        NiPoint3* pgeomvertex = new NiPoint3[inewvertex];
        NiPoint3* pgeomtexcoord = new NiPoint3[inewvertex];
        for (int i = 0; i < ivertex; i++)
        {
            if (pindMapping[i] == 0xFFFFFFFF)
                continue;
            pgeomvertex[pindMapping[i]] = pvertex[i] + pnormals[i] * 0.05f;
            pgeomtexcoord[pindMapping[i]] = ptexcoord[i];
        }
        for (int i = 0; i < iBones; i++)
        {
            for (int j = 0; j < pboneData[i].m_usVerts; j++)
            {
                UInt16 usVert = pboneData[i].m_pkBoneVertData[j].m_usVert;
                if (pindMapping[usVert] == 0xFFFFFFFF)
                    continue;
                NiSkinData::BoneData& kBone = pnewBoneData[i];
                kBone.m_pkBoneVertData[kBone.m_usVerts].m_usVert = (UInt16)pindMapping[usVert];
                kBone.m_pkBoneVertData[kBone.m_usVerts].m_fWeight = pboneData[i].m_pkBoneVertData[j].m_fWeight;
                kBone.m_usVerts++;
            }
            NiSkinData::BoneVertData* poldBoneVerts = pnewBoneData[i].m_pkBoneVertData;
            pnewBoneData[i].m_pkBoneVertData = new NiSkinData::BoneVertData[pnewBoneData[i].m_usVerts];
            memcpy(pnewBoneData[i].m_pkBoneVertData, poldBoneVerts, pnewBoneData[i].m_usVerts * sizeof(NiSkinData::BoneVertData));
            delete[] poldBoneVerts;
        }
        CreateGeometry(spTargetGeom, inewvertex, usNewTris, pgeomvertex, pgeomtexcoord, pnewindex,
            pnewBoneData);
    }
    else
    {
        for (int i = 0; i < iBones; i++)
        {
            delete[] pnewBoneData[i].m_pkBoneVertData;
            pnewBoneData[i].m_pkBoneVertData = 0;
        }
        delete[] pnewBoneData;
    }
    delete[] pskinnedv;
    delete[] pskinnedn;
    delete[] pindex;
    delete[] pindMapping;
    delete[] ptexcoord;
}

// Creates the skinned decal shape from the clipped triangles of the source geometry and attaches it
// next to it.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0056CFF0 XB1.2.1 0x822C8C10 PC1.2 0x0056CF10 PC1.1 0x00560B60 PC1.0 0x00561180 XB1.0 ?.
void BSTempEffectGeometryDecal::CreateGeometry(NiTriBasedGeom* apGeometry, UInt16 aiNewVertex, UInt16 aiNewIndex,
    NiPoint3* apGeomVertex, NiPoint3* apGeomTexCoord, UInt16* apGeomIndex, NiSkinData::BoneData* apGeomBoneData)
{
    NiTriShape* pnewDecal = new NiTriShape(aiNewVertex, apGeomVertex, apGeomTexCoord, 0, 0, 0, NiGeometryData::NBT_METHOD_NONE, aiNewIndex / 3, apGeomIndex);
    char* pcname = (char*)FormHeap_Allocate(strlen(((NiAVObject*)(NiObject*)spTargetGeom)->GetName()) + 7);
    sprintf(pcname, "%s:%s", "Decal", ((NiAVObject*)(NiObject*)this->spTargetGeom)->GetName());
    pnewDecal->SetName(pcname);
    FormHeap_Free(pcname);
    NiShader* pshader = *(NiPointer<NiShader>*)&BSShaderManager::GetSDInfo(0x10)->spShader;
    pnewDecal->SetShader(pshader);
    pshader->SetupGeometry(pnewDecal);
    BSShaderProperty* pshaderprop = (BSShaderProperty*)pnewDecal->GetProperty(NiProperty::SHADE);
    ((BSShaderLightingProperty*)pshaderprop)->AddDecal((DECAL_DATA*)pDecalData);
    pDecalData->spShaderProp = (BSShaderLightingProperty*)pshaderprop;

    NiSkinInstance* pnewSkinInstance = apGeometry->GetSkinInstance();
    int iboneCount = pnewSkinInstance->GetSkinData()->GetBoneCount();
    NiSkinData* pnewSkinData = new NiSkinData(iboneCount, apGeomBoneData, pnewSkinInstance->GetSkinData()->GetRootParentToSkin(), apGeomVertex);
    NiAVObject* const* ppbones = pnewSkinInstance->GetBones();
    NiAVObject** ppnewBones = new NiAVObject*[iboneCount];
    for (int i = 0; i < iboneCount; i++)
        ppnewBones[i] = ppbones[i];
    NiSkinInstance* pskin = new NiSkinInstance(pnewSkinData, pnewSkinInstance->GetRootParent(), ppnewBones);
    NiSkinPartition* ppartition = new NiSkinPartition;
    if (ppartition->MakePartitions((NiTriBasedGeomData*)pnewDecal->GetModelData(), pnewSkinData, 0x12, 4, true))
    {
        pskin->SetSkinPartition(ppartition);
        pnewDecal->SetSkinInstance(pskin);
    }
    else
    {
        delete ppartition;
        delete pskin;
    }

    NiWireframeProperty* pwireProp = new NiWireframeProperty;
    pwireProp->SetWireframe(false);
    pnewDecal->AttachProperty(pwireProp);
    pnewDecal->SetTranslate(((NiAVObject*)(NiObject*)spTargetGeom)->GetTranslate());
    pnewDecal->SetRotate(((NiAVObject*)(NiObject*)spTargetGeom)->GetRotate());
    pnewDecal->SetScale(((NiAVObject*)(NiObject*)spTargetGeom)->GetScale());
    ((NiNode*)(NiObject*)spParent)->AttachChild(pnewDecal, true);
    pnewDecal->Update((float)appTimer.GetTime() / 1000.0f, false);
    pnewDecal->UpdateProperties();
    spDecalGeometry = pnewDecal;
    pGeometry = spTargetGeom;
}
