// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/FaceGen/BSFaceGenMorphData.cpp).
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeom.h"
#include <intrin.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include <stdio.h>
#include <string.h>
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenMorph.h"
#include "TESShared/FaceGen/BSFaceGenMorphData.h"
#include "TESShared/FaceGen/BSFaceGenNiNode.h"
#include "SDK/FaceGen/FanControls.hpp"
#include "TESShared/Settings/Setting.h"

// INIT PC1.2.1 0x009F8E70 XB1.2.1 ? PC1.2 0x009F8B90 PC1.1 0x009C51D0 PC1.0 0x009B6A50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39D98 XB1.2.1 ? PC1.2 0x00B39D98 PC1.1 0x00AF9730 PC1.0 0x00AE06D8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRootRTTI(BSFaceGenMorphData);
// INIT PC1.2.1 0x009F8EB0 XB1.2.1 ? PC1.2 0x009F8BD0 PC1.1 0x009C5210 PC1.0 0x009B6A90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39DA8 XB1.2.1 0x82AF2D68 PC1.2 0x00B39DA8 PC1.1 0x00AF9740 PC1.0 0x00AE06E8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(BSFaceGenMorphDataHair, BSFaceGenMorphData);
// INIT PC1.2.1 0x009F8E90 XB1.2.1 ? PC1.2 0x009F8BB0 PC1.1 0x009C51F0 PC1.0 0x009B6A70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39DA0 XB1.2.1 0x82011570 PC1.2 0x00B39DA0 PC1.1 0x00AF9704 PC1.0 0x00AE06AC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(BSFaceGenMorphDataHead, BSFaceGenMorphData);

namespace
{
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void MorphApplyPacked(BSFaceGenMorph* morph, NiPoint3* destination,
        UInt32 count, BSFaceGenBaseMorphExtraData* source, float weight)
    {
        if (morph) morph->ApplyMorph(
            destination, count,
            source, weight);
    }

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void MorphApplyStrided(BSFaceGenMorph* morph, NiGeometryDataIteratorNiPoint3& destination,
        UInt32 count, BSFaceGenBaseMorphExtraData* source, float weight)
    {
        if (morph) morph->ApplyMorph(
            destination, count, source, weight);
    }
}

// FUNCTION PC1.2.1 0x0055AEF0 XB1.2.1 0x822B4840 PC1.2 0x0055B410 PC1.1 0x0054F820 PC1.0 0x0054FE00 XB1.0 ?.
BSFaceGenMorphDataHair::~BSFaceGenMorphDataHair()
{
    delete pHairMorph;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0055AF70 XB1.2.1 0x822B4910 PC1.2 0x0055B490 PC1.1 0x0054F990 PC1.0 0x0054FF70 XB1.0 ?.
void BSFaceGenMorphDataHair::ApplyMorph(NiGeometryDataIteratorNiPoint3& arIterator,
    UInt32 aiMeshVertsCount, float afModifierValue)
{
    if (pHairMorph && arIterator.GetCurrentPosition() && aiMeshVertsCount && !(afModifierValue < 0.0f))
        this->pHairMorph->ApplyMorph(arIterator, aiMeshVertsCount, 0,
            afModifierValue);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0055AC90 XB1.2.1 0x822B48C8 PC1.2 0x0055B1C0 PC1.1 0x0054F890 PC1.0 0x0054FE70 XB1.0 ?.
void BSFaceGenMorphDataHair::ApplyMorph(NiPoint3* apMeshVerts, UInt32 aiMeshVertsCount,
    float afModifierValue)
{
    if (pHairMorph && apMeshVerts && aiMeshVertsCount && !(afModifierValue < 0.0f))
        this->pHairMorph->ApplyMorph(apMeshVerts,
            aiMeshVertsCount, 0, afModifierValue);
}

// FUNCTION PC1.2.1 0x0055AD30 XB1.2.1 0x822B3EF0 PC1.2 0x0055B250 PC1.1 0x0054F3B0 PC1.0 0x0054F990 XB1.0 ?.
BSFaceGenMorphDataHead::~BSFaceGenMorphDataHead()
{
    if (ppExpressionMorphs)
    {
        for (UInt32 i = 0; i < SET0_COUNT; i++)
        {
            if (this->ppExpressionMorphs[i])
                delete ppExpressionMorphs[i];
        }
        delete ppExpressionMorphs;
    }
    if (ppModifierMorphs)
    {
        for (UInt32 i = 0; i < SET1_COUNT; i++)
        {
            if (this->ppModifierMorphs[i])
                delete ppModifierMorphs[i];
        }
        delete ppModifierMorphs;
    }
    if (ppPhonemeMorphs)
    {
        for (UInt32 i = 0; i < SET2_COUNT; i++)
        {
            if (this->ppPhonemeMorphs[i])
                delete ppPhonemeMorphs[i];
        }
        delete ppPhonemeMorphs;
    }
    if (ppCustomMorphs)
    {
        if (*this->ppCustomMorphs) delete *this->ppCustomMorphs;
        delete ppCustomMorphs;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0055AAF0 XB1.2.1 0x822B42D8 PC1.2 0x0055B020 PC1.1 0x0054F6B0 PC1.0 0x0054FC90 XB1.0 ?.
void BSFaceGenMorphDataHead::ApplyMorph(NiGeometryDataIteratorNiPoint3& arIterator, UInt32 aiMeshVertsCount, BSFaceGenBaseMorphExtraData* apBaseMorph, float afModifierValue, BS_FACEGEN_MORPH_TYPE aeType, SInt32 aiIndex)
{
    switch (aeType) { case BS_FG_MORPH_EXPRESSION: ApplyExpressionMorph(arIterator,aiMeshVertsCount,apBaseMorph,afModifierValue,(BS_FACEGEN_EXPRESSION)aiIndex); break; case BS_FG_MORPH_MODIFIER: ApplyModifierMorph(arIterator,aiMeshVertsCount,apBaseMorph,afModifierValue,(BS_FACEGEN_MODIFIER)aiIndex); break; case BS_FG_MORPH_PHONEME: ApplyPhonemeMorph(arIterator,aiMeshVertsCount,apBaseMorph,afModifierValue,(BS_FACEGEN_PHONEME)aiIndex); break; case BS_FG_MORPH_CUSTOM: ApplyCustomMorph(arIterator,aiMeshVertsCount,apBaseMorph,afModifierValue,(BS_FACEGEN_CUSTOM_MORPH)aiIndex); break; }
}
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0055A950 XB1.2.1 0x822B40B8 PC1.2 0x0055AE80 PC1.1 0x0054F540 PC1.0 0x0054FB20 XB1.0 ?.
void BSFaceGenMorphDataHead::ApplyMorph(NiPoint3* apMeshVerts, UInt32 aiMeshVertsCount, BSFaceGenBaseMorphExtraData* apBaseMorph, float afModifierValue, BS_FACEGEN_MORPH_TYPE aeType, SInt32 aiIndex)
{
    switch (aeType) { case BS_FG_MORPH_EXPRESSION: ApplyExpressionMorph(apMeshVerts,aiMeshVertsCount,apBaseMorph,afModifierValue,(BS_FACEGEN_EXPRESSION)aiIndex); break; case BS_FG_MORPH_MODIFIER: ApplyModifierMorph(apMeshVerts,aiMeshVertsCount,apBaseMorph,afModifierValue,(BS_FACEGEN_MODIFIER)aiIndex); break; case BS_FG_MORPH_PHONEME: ApplyPhonemeMorph(apMeshVerts,aiMeshVertsCount,apBaseMorph,afModifierValue,(BS_FACEGEN_PHONEME)aiIndex); break; case BS_FG_MORPH_CUSTOM: ApplyCustomMorph(apMeshVerts,aiMeshVertsCount,apBaseMorph,afModifierValue,(BS_FACEGEN_CUSTOM_MORPH)aiIndex); break; }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0055AB90 XB1.2.1 0x822B4358 PC1.2 0x0055B0C0 PC1.1 0x0054F760 PC1.0 0x0054FD40 XB1.0 ?.
void BSFaceGenMorphDataHead::ApplyExpressionMorph(NiGeometryDataIteratorNiPoint3& arIterator, UInt32 aiMeshVertsCount, BSFaceGenBaseMorphExtraData* apBaseMorph, float afModifierValue, BS_FACEGEN_EXPRESSION aeIndex) { MorphApplyStrided(GetExpressionMorph(aeIndex), arIterator, aiMeshVertsCount, apBaseMorph, afModifierValue); }
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0055A9F0 XB1.2.1 0x822B4138 PC1.2 0x0055AF20 PC1.1 0x0054F5F0 PC1.0 0x0054FBD0 XB1.0 ?.
void BSFaceGenMorphDataHead::ApplyExpressionMorph(NiPoint3* apMeshVerts, UInt32 aiMeshVertsCount, BSFaceGenBaseMorphExtraData* apBaseMorph, float afModifierValue, BS_FACEGEN_EXPRESSION aeIndex) { MorphApplyPacked(GetExpressionMorph(aeIndex), apMeshVerts, aiMeshVertsCount, apBaseMorph, afModifierValue); }
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0055ABD0 XB1.2.1 0x822B43C0 PC1.2 0x0055B100 PC1.1 0x0054F790 PC1.0 0x0054FD70 XB1.0 ?.
void BSFaceGenMorphDataHead::ApplyModifierMorph(NiGeometryDataIteratorNiPoint3& arIterator, UInt32 aiMeshVertsCount, BSFaceGenBaseMorphExtraData* apBaseMorph, float afModifierValue, BS_FACEGEN_MODIFIER aeIndex) { MorphApplyStrided(GetModifierMorph(aeIndex), arIterator, aiMeshVertsCount, apBaseMorph, afModifierValue); }
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0055AA30 XB1.2.1 0x822B41A0 PC1.2 0x0055AF60 PC1.1 0x0054F620 PC1.0 0x0054FC00 XB1.0 ?.
void BSFaceGenMorphDataHead::ApplyModifierMorph(NiPoint3* apMeshVerts, UInt32 aiMeshVertsCount, BSFaceGenBaseMorphExtraData* apBaseMorph, float afModifierValue, BS_FACEGEN_MODIFIER aeIndex) { MorphApplyPacked(GetModifierMorph(aeIndex), apMeshVerts, aiMeshVertsCount, apBaseMorph, afModifierValue); }
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0055AC10 XB1.2.1 0x822B4428 PC1.2 0x0055B140 PC1.1 0x0054F7C0 PC1.0 0x0054FDA0 XB1.0 ?.
void BSFaceGenMorphDataHead::ApplyPhonemeMorph(NiGeometryDataIteratorNiPoint3& arIterator, UInt32 aiMeshVertsCount, BSFaceGenBaseMorphExtraData* apBaseMorph, float afModifierValue, BS_FACEGEN_PHONEME aeIndex) { MorphApplyStrided(GetPhonemeMorph(aeIndex), arIterator, aiMeshVertsCount, apBaseMorph, afModifierValue); }
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0055AA70 XB1.2.1 0x822B4208 PC1.2 0x0055AFA0 PC1.1 0x0054F650 PC1.0 0x0054FC30 XB1.0 ?.
void BSFaceGenMorphDataHead::ApplyPhonemeMorph(NiPoint3* apMeshVerts, UInt32 aiMeshVertsCount, BSFaceGenBaseMorphExtraData* apBaseMorph, float afModifierValue, BS_FACEGEN_PHONEME aeIndex) { MorphApplyPacked(GetPhonemeMorph(aeIndex), apMeshVerts, aiMeshVertsCount, apBaseMorph, afModifierValue); }
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0055AC50 XB1.2.1 0x822B4490 PC1.2 0x0055B180 PC1.1 0x0054F7F0 PC1.0 0x0054FDD0 XB1.0 ?.
void BSFaceGenMorphDataHead::ApplyCustomMorph(NiGeometryDataIteratorNiPoint3& arIterator, UInt32 aiMeshVertsCount, BSFaceGenBaseMorphExtraData* apBaseMorph, float afModifierValue, BS_FACEGEN_CUSTOM_MORPH aeIndex) { MorphApplyStrided(GetCustomMorph(aeIndex), arIterator, aiMeshVertsCount, apBaseMorph, afModifierValue); }
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0055AAB0 XB1.2.1 0x822B4270 PC1.2 0x0055AFE0 PC1.1 0x0054F680 PC1.0 0x0054FC60 XB1.0 ?.
void BSFaceGenMorphDataHead::ApplyCustomMorph(NiPoint3* apMeshVerts, UInt32 aiMeshVertsCount, BSFaceGenBaseMorphExtraData* apBaseMorph, float afModifierValue, BS_FACEGEN_CUSTOM_MORPH aeIndex) { MorphApplyPacked(GetCustomMorph(aeIndex), apMeshVerts, aiMeshVertsCount, apBaseMorph, afModifierValue); }

// FUNCTION PC1.2.1 0x0055AFC0 XB1.2.1 0x822B4B90 PC1.2 0x0055B4E0 PC1.1 0x0054FB60 PC1.0 0x00550140 XB1.0 ?.

BSFaceGenBaseMorphExtraData::~BSFaceGenBaseMorphExtraData()
{
    if (pVerts)
        delete pVerts;
}

// FUNCTION PC1.2.1 0x0055C6C0 XB1.2.1 0x822B47E0 PC1.2 0x0055CBE0 PC1.1 0x0054F970 PC1.0 0x0054FF50 XB1.0 ?.

// FUNCTION PC1.2.1 0x0055C3D0 XB1.2.1 0x822B3E90 PC1.2 0x0055C8F0 PC1.1 0x0054F950 PC1.0 0x0054FF30 XB1.0 ?.

// INIT PC1.2.1 0x009F8E50 XB1.2.1 ? PC1.2 0x009F8B70 PC1.1 0x009C51B0 PC1.0 0x009B6A30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39D90 XB1.2.1 0x82AF2D50 PC1.2 0x00B39D90 PC1.1 0x00AF970C PC1.0 0x00AE06B4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(BSFaceGenBaseMorphExtraData, NiExtraData);

// Morph name tables of the head sets. Names unknown.

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0055C3F0 XB1.2.1 0x822B44F8 PC1.2 0x0055C910 PC1.1 0x00550C00 PC1.0 0x005511E0 XB1.0 ?.
BSFaceGenMorphDataHair::BSFaceGenMorphDataHair(FffTriFileDataS* apFaceGenTri)
{
    pHairMorph = 0;
    if (!apFaceGenTri || _stricmp("HairMorph", apFaceGenTri->diffMorphList[0].label.c_str()))
        return;
    UInt32 uiCount = apFaceGenTri->diffMorphList[0].vtxDelta.size();
    BSFaceGenMorphDifferential* pMorph = new BSFaceGenMorphDifferential(uiCount);
    this->pHairMorph = pMorph;
    NiPoint3* pverts = pMorph->GetVertices();
    for (UInt32 i = 0; i < uiCount; i++)
    {
        pverts[i] = NiPoint3(apFaceGenTri->diffMorphList[0].vtxDelta[i].x1, apFaceGenTri->diffMorphList[0].vtxDelta[i].x2,
            apFaceGenTri->diffMorphList[0].vtxDelta[i].x3);
    }
}

// Searches one name table for a differential morph and stores the morph in that set.
#define BSFACEGEN_DIFF_SET(TABLE, ENUM, COUNT, SET)                                                                     \
    if (!bDone) for (j = 0; j < COUNT; j++)                                                                 \
    {                                                                                                       \
        if (!_stricmp(TABLE((ENUM)j), apFaceGenTri->diffMorphList[i].label.c_str()))                                    \
        {                                                                                                   \
            if (!SET)                                                                                       \
            {                                                                                               \
                SET = (BSFaceGenMorph**)operator new(COUNT * sizeof(BSFaceGenMorph*));                      \
                memset(SET, 0, COUNT * sizeof(BSFaceGenMorph*));                                            \
            }                                                                                               \
            uiCount = apFaceGenTri->diffMorphList[i].vtxDelta.size();                                                 \
            SET[j] = new BSFaceGenMorphDifferential(uiCount);                                               \
            BSFaceGenMorphDifferential* pmorphDiff = (BSFaceGenMorphDifferential*)SET[j];                   \
            pverts = pmorphDiff->pVerts;                                                                    \
            for (k = 0; k < uiCount; k++)                                                                   \
            {                                                                                               \
                pverts[k] = NiPoint3(apFaceGenTri->diffMorphList[i].vtxDelta[k].x1, apFaceGenTri->diffMorphList[i].vtxDelta[k].x2, apFaceGenTri->diffMorphList[i].vtxDelta[k].x3); \
            }                                                                                               \
            bDone = true;                                                                                   \
            break;                                                                                          \
        }                                                                                                   \
    }

// Searches one name table for a statistical morph and stores the morph in that set, replacing a
// differential morph of the same name.
#define BSFACEGEN_STAT_SET(TABLE, ENUM, COUNT, SET, WARNING)                                                            \
    if (!bDone) for (j = 0; j < COUNT; j++)                                                                 \
    {                                                                                                       \
        if (!_stricmp(TABLE((ENUM)j), apFaceGenTri->statMorphList[i].label.c_str()))                                        \
        {                                                                                                   \
            if (!SET)                                                                                       \
            {                                                                                               \
                SET = (BSFaceGenMorph**)operator new(COUNT * sizeof(BSFaceGenMorph*));                      \
                memset(SET, 0, COUNT * sizeof(BSFaceGenMorph*));                                            \
            }                                                                                               \
            if (SET[j])                                                                                     \
            {                                                                                               \
                Warning(WARNING, apFaceGenTri->statMorphList[i].label.c_str());                                         \
                delete SET[j];                                                                              \
            }                                                                                               \
            const FffTriStatMorphS& kMorph = apFaceGenTri->statMorphList[i];                                     \
            uiCount = kMorph.vtxIdxList.size();                                                               \
            SET[j] = new BSFaceGenMorphStatistical(uiCount, kMorph.firstVtxOffset);                          \
            BSFaceGenMorphStatistical* pmorphStat = (BSFaceGenMorphStatistical*)SET[j];                     \
            puiIndices = pmorphStat->pWhichMeshVerts;                                                       \
            for (k = 0; k < uiCount; k++)                                                                   \
                puiIndices[k] = kMorph.vtxIdxList[k];                                                         \
            bDone = true;                                                                                   \
            break;                                                                                          \
        }                                                                                                   \
    }

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0055B000 XB1.2.1 0x822B29D8 PC1.2 0x0055B520 PC1.1 0x0054FB80 PC1.0 0x00550160 XB1.0 ?.
BSFaceGenMorphDataHead::BSFaceGenMorphDataHead(FffTriFileDataS* apFaceGenTri)
{
    ppExpressionMorphs = 0;
    ppModifierMorphs = 0;
    ppPhonemeMorphs = 0;
    ppCustomMorphs = 0;
    if (!apFaceGenTri)
        return;
    UInt32 i;
    UInt32 j;
    UInt32 k;
    UInt32 uiCount;
    NiPoint3* pverts;
    UInt32* puiIndices;
    for (i = 0; i < apFaceGenTri->diffMorphList.size(); i++)
    {
        bool bDone = false;
        BSFACEGEN_DIFF_SET(BSFaceGenManager::GetFaceGenExpressionText, BS_FACEGEN_EXPRESSION, SET0_COUNT, this->ppExpressionMorphs)
        BSFACEGEN_DIFF_SET(BSFaceGenManager::GetFaceGenModifierText, BS_FACEGEN_MODIFIER, SET1_COUNT, this->ppModifierMorphs)
        BSFACEGEN_DIFF_SET(BSFaceGenManager::GetFaceGenPhonemeText, BS_FACEGEN_PHONEME, SET2_COUNT, this->ppPhonemeMorphs)
        BSFACEGEN_DIFF_SET(BSFaceGenManager::GetFaceGenCustomMorphText, BS_FACEGEN_CUSTOM_MORPH, SET3_COUNT, this->ppCustomMorphs)
    }
    for (i = 0; i < apFaceGenTri->statMorphList.size(); i++)
    {
        bool bDone = false;
        BSFACEGEN_STAT_SET(BSFaceGenManager::GetFaceGenExpressionText, BS_FACEGEN_EXPRESSION, SET0_COUNT, ppExpressionMorphs,
            "Statistical and Differential FaceGen morphs found for expression \"%s\".  Only statistical will be used.")
        BSFACEGEN_STAT_SET(BSFaceGenManager::GetFaceGenModifierText, BS_FACEGEN_MODIFIER, SET1_COUNT, ppModifierMorphs,
            "Statistical and Differential FaceGen morphs found for modifier \"%s\".  Only statistical will be used.")
        BSFACEGEN_STAT_SET(BSFaceGenManager::GetFaceGenPhonemeText, BS_FACEGEN_PHONEME, SET2_COUNT, ppPhonemeMorphs,
            "Statistical and Differential FaceGen morphs found for phoneme \"%s\".  Only statistical will be used.")
        BSFACEGEN_STAT_SET(BSFaceGenManager::GetFaceGenCustomMorphText, BS_FACEGEN_CUSTOM_MORPH, SET3_COUNT, ppCustomMorphs,
            "Statistical and Differential FaceGen morphs found for Custom Morph \"%s\".  Only statistical will be used.")
    }
}

// Copies the geometry's model vertices, plus optional extra vertices.
// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0055C6E0 XB1.2.1 0x822B4960 PC1.2 0x0055CC00 PC1.1 0x0054F9E0 PC1.0 0x0054FFC0 XB1.0 ?.
BSFaceGenBaseMorphExtraData::BSFaceGenBaseMorphExtraData(NiGeometry* apMesh, NiPoint3* apAdditionalVertices, UInt32 aiAdditionalVerticesCount)
{
    NiGeometryDataIteratorNiPoint3 iter(0, 0, 0, false);
    if (apMesh && apMesh->GetModelData())
    {
        NiGeometryData* pData = apMesh->GetModelData();
        bool bLocked = pData->LockPackedVertexData(true);
        if (bLocked)
            pData->GetVerticesIterator(iter);
        if (iter.m_pvCurrentPosition)
        {
            iVertsCount = iVertsModelCount = pData->GetVertexCount();
            if (apAdditionalVertices && aiAdditionalVerticesCount)
                iVertsCount += aiAdditionalVerticesCount;
            pVerts = new NiPoint3[iVertsCount];
            NiPoint3* pdest = pVerts;
            for (UInt32 i = 0; i < iVertsModelCount; i++)
            {
                NiPoint3* pSrc = (NiPoint3*)((char*)iter.m_pvCurrentPosition + iter.m_iStride * i);
                *pdest++ = *pSrc;
            }
            if (apAdditionalVertices && aiAdditionalVerticesCount)
                memcpy(&pVerts[iVertsModelCount], apAdditionalVertices, aiAdditionalVerticesCount * sizeof(NiPoint3));
            if (bLocked)
                pData->UnlockPackedVertexData();
            return;
        }
        if (bLocked)
            pData->UnlockPackedVertexData();
    }
    pVerts = 0;
    iVertsModelCount = 0;
    iVertsCount = 0;
}
