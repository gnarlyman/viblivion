// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiUVController.cpp).
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiUVController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiUVData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A04020 XB1.2.1 ? PC1.2 0x00A110A0 PC1.1 0x009DFCA0 PC1.0 0x009CE670 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3D8CC XB1.2.1 0x82A86C9C PC1.2 0x00BA86B4 PC1.1 0x00B64468 PC1.0 0x00B4A7F0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiUVController, NiTimeController);

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiUVController::NiUVController(NiUVData* data)
    : m_spUVData(data)
{
    m_usTextureSet = 0;
    m_uiLastUOffsetIdx = 0;
    m_uiLastVOffsetIdx = 0;
    m_uiLastUTilingIdx = 0;
    m_uiLastVTilingIdx = 0;
    m_bNeedPreDisplay = false;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D5250 XB1.2.1 0x8267C888 PC1.2 0x009719B0 PC1.1 0x007754E0 PC1.0 0x00775760 XB1.0 ?.
NiUVController::~NiUVController()
{
    m_spUVData = 0;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D50B0 XB1.2.1 ? PC1.2 0x00971810 PC1.1 0x00775340 PC1.0 0x007755C0 XB1.0 ?.
NiFloatKey* NiUVController::GetUOffsetData(UInt32& uiNumKeys, NiAnimationKey::KeyType& eType, UInt8& ucSize) const
{
    if (m_spUVData)
        return m_spUVData->GetUOffsetAnim(uiNumKeys,eType,ucSize);
    
    uiNumKeys = 0;
    eType = NiAnimationKey::NOINTERP;;
    ucSize = 0;
    return 0;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D5100 XB1.2.1 ? PC1.2 0x00971860 PC1.1 0x00775390 PC1.0 0x00775610 XB1.0 ?.
NiFloatKey* NiUVController::GetVOffsetData(UInt32& uiNumKeys, NiAnimationKey::KeyType& eType, UInt8& ucSize) const
{
    if (m_spUVData)
        return m_spUVData->GetVOffsetAnim(uiNumKeys,eType,ucSize);
    
    uiNumKeys = 0;
    eType = NiAnimationKey::NOINTERP;
    ucSize = 0;
    return 0;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D5150 XB1.2.1 ? PC1.2 0x009718B0 PC1.1 0x007753E0 PC1.0 0x00775660 XB1.0 ?.
NiFloatKey* NiUVController::GetUTilingData(UInt32& uiNumKeys, NiAnimationKey::KeyType& eType, UInt8& ucSize) const
{
    if (m_spUVData)
        return m_spUVData->GetUTilingAnim(uiNumKeys,eType,ucSize);

    uiNumKeys = 0;
    eType = NiAnimationKey::NOINTERP;;
    ucSize = 0;
    return 0;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D51A0 XB1.2.1 ? PC1.2 0x00971900 PC1.1 0x00775430 PC1.0 0x007756B0 XB1.0 ?.
NiFloatKey* NiUVController::GetVTilingData(UInt32& uiNumKeys, NiAnimationKey::KeyType& eType, UInt8& ucSize) const
{
    if (m_spUVData)
        return m_spUVData->GetVTilingAnim(uiNumKeys,eType,ucSize);

    uiNumKeys = 0;
    eType = NiAnimationKey::NOINTERP;;
    ucSize = 0;
    return 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D5300 XB1.2.1 ? PC1.2 0x00971A60 PC1.1 0x00775580 PC1.0 0x00775800 XB1.0 ?.
void NiUVController::ResetKeyTimeExtrema()
{
    m_fLoKeyTime = FLT_MAX;
    m_fHiKeyTime = -FLT_MAX;

    UInt32 uiNumKeys, uiNumKeysM1;
    NiAnimationKey::KeyType type;
    UInt8 ucSize;

    {
        NiAnimationKey* pkKeys = GetUOffsetData(uiNumKeys, type, ucSize);
        if (pkKeys)
        {
            if (pkKeys->GetKeyAt(0, ucSize)->GetTime() < m_fLoKeyTime)
                m_fLoKeyTime = pkKeys->GetKeyAt(0, ucSize)->GetTime();

            uiNumKeysM1 = uiNumKeys - 1;
            if (pkKeys->GetKeyAt(uiNumKeysM1, ucSize)->GetTime() > m_fHiKeyTime)
                m_fHiKeyTime = pkKeys->GetKeyAt(uiNumKeysM1, ucSize)->GetTime();
        }
    }

    {
        NiAnimationKey* pkKeys = GetVOffsetData(uiNumKeys, type, ucSize);
        if (pkKeys)
        {
            if (pkKeys->GetKeyAt(0, ucSize)->GetTime() < m_fLoKeyTime)
                m_fLoKeyTime = pkKeys->GetKeyAt(0, ucSize)->GetTime();

            uiNumKeysM1 = uiNumKeys - 1;
            if (pkKeys->GetKeyAt(uiNumKeysM1, ucSize)->GetTime() > m_fHiKeyTime)
                m_fHiKeyTime = pkKeys->GetKeyAt(uiNumKeysM1, ucSize)->GetTime();
        }
    }

    {
        NiAnimationKey* pkKeys = GetUTilingData(uiNumKeys, type, ucSize);
        if (pkKeys)
        {
            if (pkKeys->GetKeyAt(0, ucSize)->GetTime() < m_fLoKeyTime)
                m_fLoKeyTime = pkKeys->GetKeyAt(0, ucSize)->GetTime();

            uiNumKeysM1 = uiNumKeys - 1;
            if (pkKeys->GetKeyAt(uiNumKeysM1, ucSize)->GetTime() > m_fHiKeyTime)
                m_fHiKeyTime = pkKeys->GetKeyAt(uiNumKeysM1, ucSize)->GetTime();
        }
    }

    {
        NiAnimationKey* pkKeys = GetVTilingData(uiNumKeys, type, ucSize);
        if (pkKeys)
        {
            if (pkKeys->GetKeyAt(0, ucSize)->GetTime() < m_fLoKeyTime)
                m_fLoKeyTime = pkKeys->GetKeyAt(0, ucSize)->GetTime();

            uiNumKeysM1 = uiNumKeys - 1;
            if (pkKeys->GetKeyAt(uiNumKeysM1, ucSize)->GetTime() > m_fHiKeyTime)
                m_fHiKeyTime = pkKeys->GetKeyAt(uiNumKeysM1, ucSize)->GetTime();
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D5440 XB1.2.1 0x8267CA88 PC1.2 0x00971BA0 PC1.1 0x007756A0 PC1.0 0x00775920 XB1.0 ?.
void NiUVController::Update(NiTime fTime)
{
    if(!DontDoUpdate(fTime))
        m_bNeedPreDisplay = true;
}

// Name & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D5460 XB1.2.1 0x8267CAC8 PC1.2 0x00971BC0 PC1.1 0x007756C0 PC1.0 0x00775940 XB1.0 ?.
void NiUVController::OnPreDisplay()
{
    if (!m_bNeedPreDisplay)
        return;

    NiGeometryData* pkTargetData = ((NiGeometry*)m_pTarget)->GetModelData();
    if (m_usTextureSet >= pkTargetData->GetTextureSets())
        return;

    // Get the U Offset
    float fUOffset = 0.0f;
    unsigned int uiNumKeys;
    NiAnimationKey::KeyType eType;
    unsigned char ucSize;
    NiFloatKey* pkKeys = GetUOffsetData(uiNumKeys, eType, ucSize);
    if (pkKeys)
        fUOffset = NiFloatKey::GenInterp(m_fScaledTime, pkKeys, eType, uiNumKeys, m_uiLastUOffsetIdx, ucSize);

    float fVOffset = 0.0f;
    pkKeys = GetVOffsetData(uiNumKeys, eType, ucSize);
    if (pkKeys)
        fVOffset = NiFloatKey::GenInterp(m_fScaledTime, pkKeys, eType, uiNumKeys, m_uiLastVOffsetIdx, ucSize);

    float fUTiling = 1.0f;
    pkKeys = GetUTilingData(uiNumKeys, eType, ucSize);
    if (pkKeys)
        fUTiling = NiFloatKey::GenInterp(m_fScaledTime, pkKeys, eType, uiNumKeys, m_uiLastUTilingIdx, ucSize);

    float fVTiling = 1.0f;
    pkKeys = GetVTilingData(uiNumKeys, eType, ucSize);
    if (pkKeys)
        fVTiling = NiFloatKey::GenInterp(m_fScaledTime, pkKeys, eType, uiNumKeys, m_uiLastVTilingIdx, ucSize);

    float fUTilingDiff = fUTiling / m_spUVData->GetLastUTiling();
    float fUOffsetDiff = fUOffset - m_spUVData->GetLastUOffset() *
        fUTilingDiff;
    float fVTilingDiff = fVTiling / m_spUVData->GetLastVTiling();
    float fVOffsetDiff = fVOffset - m_spUVData->GetLastVOffset() *
        fVTilingDiff;

    NiPoint2* pkTextureSet = pkTargetData->GetTextureSet(m_usTextureSet);
    unsigned short usNumPoints = pkTargetData->GetVertexCount();

    NiPoint2 kDiff;

    // To match MAX behavior, tiling is centered about 0.5,
    // u offset subtracted, v added.

    kDiff.x = (1.0f - fUTilingDiff) * 0.5f - fUOffsetDiff;
    kDiff.y = (1.0f - fVTilingDiff) * 0.5f + fVOffsetDiff;

    for (unsigned short i = 0; i < usNumPoints; i++)
    {
        pkTextureSet[i].x = kDiff.x + fUTilingDiff * pkTextureSet[i].x;
        pkTextureSet[i].y = kDiff.y + fVTilingDiff * pkTextureSet[i].y;
    }

    m_spUVData->SetLastUVOffsetTiling(fUOffset, fVOffset, fUTiling,
        fVTiling);

    pkTargetData->MarkAsChanged(NiGeometryData::TEXTURE_MASK);

    m_bNeedPreDisplay = false;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D5920 XB1.2.1 0x8267CF90 PC1.2 0x00972080 PC1.1 0x00775B40 PC1.0 0x00775DC0 XB1.0 ?.
NiObject* NiUVController::CreateClone(NiCloningProcess& kCloning)
{
    NiUVController* pkCtrl = new NiUVController;
    CopyMembers(pkCtrl, kCloning);
    return pkCtrl;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D5890 XB1.2.1 0x8267CE38 PC1.2 0x00971FF0 PC1.1 0x00775AC0 PC1.0 0x00775D40 XB1.0 ?.
void NiUVController::LoadBinary(NiStream& kStream)
{
    NiTimeController::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_usTextureSet);
    kStream.ReadLinkID();   // m_spUVData
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D5730 XB1.2.1 0x8267C6B8 PC1.2 0x00971E90 PC1.1 0x00775960 PC1.0 0x00775BE0 XB1.0 ?.
void NiUVController::LinkObject(NiStream& kStream)
{
    NiTimeController::LinkObject(kStream);

    // link the shared data
    m_spUVData = (NiUVData*) kStream.GetObjectFromLinkID();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D5790 XB1.2.1 0x8267C708 PC1.2 0x00971EF0 PC1.1 0x007759C0 PC1.0 0x00775C40 XB1.0 ?.
bool NiUVController::RegisterStreamables(NiStream& kStream)
{
    if (!NiTimeController::RegisterStreamables(kStream))
        return false;

    if (m_spUVData)
        m_spUVData->RegisterStreamables(kStream);
    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D58D0 XB1.2.1 0x8267CEA0 PC1.2 0x00972030 PC1.1 0x00775B00 PC1.0 0x00775D80 XB1.0 ?.
void NiUVController::SaveBinary(NiStream& kStream)
{
    NiTimeController::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_usTextureSet);
    kStream.SaveLinkID(m_spUVData);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D57C0 XB1.2.1 0x8267C778 PC1.2 0x00971F20 PC1.1 0x007759F0 PC1.0 0x00775C70 XB1.0 ?.
bool NiUVController::IsEqual(NiObject* pkObject)
{
    if (!NiTimeController::IsEqual(pkObject))
        return false;

    NiUVController* pkCtrl =(NiUVController*) pkObject;

    if (m_usTextureSet != pkCtrl->m_usTextureSet)
        return false;

    if ((m_spUVData == NULL) != (pkCtrl->m_spUVData == NULL))
        return false;

    if (m_spUVData != NULL && 
        !m_spUVData->IsEqual(pkCtrl->m_spUVData))
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: OR PDB. Body src: Gamebryo 1.2.2.6 (m_RTTI -> ms_RTTI).
// FUNCTION PC1.2.1 0x006D59F0 XB1.2.1 0x8267CF18 PC1.2 0x00972150 PC1.1 0x00775C00 PC1.0 0x00775E80 XB1.0 ?.
void NiUVController::GetViewerStrings(NiViewerStringsArray* pStrings)
{
    NiTimeController::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiUVController::ms_RTTI.GetName()));
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D5220 XB1.2.1 0x8267C868 PC1.2 0x00971980 PC1.1 0x007754B0 PC1.0 0x00775730 XB1.0 ?.
bool NiUVController::TargetIsRequiredType() const
{
    return NiGeometry::IsKindOf(&NiGeometry::ms_RTTI, m_pTarget);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D5810 XB1.2.1 ? PC1.2 0x00971F70 PC1.1 0x00775A40 PC1.0 0x00775CC0 XB1.0 ?.
void NiUVController::SetData(NiUVData* data)
{
    m_spUVData = data;
    m_uiLastUOffsetIdx = 0;
    m_uiLastVOffsetIdx = 0;
    m_uiLastUTilingIdx = 0;
    m_uiLastVTilingIdx = 0;
    ResetKeyTimeExtrema();
}

// Name src: inferred. Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x8267CDA8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void NiUVController::CopyMembers(
    NiUVController* pkDest, NiCloningProcess& kCloning)
{
    NiTimeController::CopyMembers(pkDest, kCloning);
    pkDest->m_uiLastUOffsetIdx = m_uiLastUOffsetIdx;
    pkDest->m_uiLastVOffsetIdx = m_uiLastVOffsetIdx;
    pkDest->m_uiLastUTilingIdx = m_uiLastUTilingIdx;
    pkDest->m_uiLastVTilingIdx = m_uiLastVTilingIdx;
    pkDest->m_usTextureSet = m_usTextureSet;
    if (m_spUVData)
        pkDest->SetData(m_spUVData);
}

// FUNCTION PC1.2.1 0x006D5870 XB1.2.1 0x8267CD58 PC1.2 0x00971FD0 PC1.1 0x00775AA0 PC1.0 0x00775D20 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D56A0 XB1.2.1 0x8267CCD0 PC1.2 0x00971E00 PC1.1 0x007758E0 PC1.0 0x00775B60 XB1.0 ?.
NiObject* NiUVController::CreateObject()
{
    return new NiUVController;
}
