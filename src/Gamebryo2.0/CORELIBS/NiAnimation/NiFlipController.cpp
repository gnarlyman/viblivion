// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiFlipController.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFlipController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiStepFloatKey.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include "SDK/BSMemory/MemoryHeap.h"

// INIT PC1.2.1 0x00A03300 XB1.2.1 ? PC1.2 0x00A0FC00 PC1.1 0x009DD620 PC1.0 0x009CBFD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3CE84 XB1.2.1 ? PC1.2 0x00BA7A8C PC1.1 0x00B62FAC PC1.0 0x00B4932C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiFlipController, NiFloatInterpController);

// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x00523B10 XB1.2.1 0x821E4C68 PC1.2 0x00532A20 PC1.1 0x00519CA0 PC1.0 0x0051A2B0 XB1.0 ?.
template <>
inline void NiTArray<NiPointer<NiTexture> >::SetSize(unsigned int maxSize)
{
    if (maxSize == m_usMaxSize)
        return;

    unsigned short i;
    if (maxSize < m_usSize)
    {
        for (i = static_cast<unsigned short>(maxSize); i < m_usSize; ++i)
        {
            if (m_pBase[i] != NiPointer<NiTexture>(0))
            {
                m_pBase[i] = NiPointer<NiTexture>(0);
                --m_usESize;
            }
        }
        m_usSize = static_cast<unsigned short>(maxSize);
    }

    NiPointer<NiTexture>* pSaveBase = m_pBase;
    m_usMaxSize = static_cast<unsigned short>(maxSize);
    if (maxSize > 0)
    {
        m_pBase = new NiPointer<NiTexture>[m_usMaxSize];
        for (i = 0; i < m_usSize; ++i)
            m_pBase[i] = pSaveBase[i];
        for (i = m_usSize; i < m_usMaxSize; ++i)
            m_pBase[i] = NiPointer<NiTexture>(0);
    }
    else
        m_pBase = 0;
    delete[] pSaveBase;
}

// GLOBAL PC1.2.1 0x00B362F8 XB1.2.1 ? PC1.2 0x00B362F8 PC1.1 0x00AF4760 PC1.0 0x00ADBD08 XB1.0 ? `NiTArray<NiPointer<NiTexture> >::SetAt'::`2'::$S1. Name src: inferred
// GLOBAL PC1.2.1 0x00B362F4 XB1.2.1 ? PC1.2 0x00B362F4 PC1.1 0x00AF475C PC1.0 0x00ADBD04 XB1.0 ? `NiTArray<NiPointer<NiTexture> >::SetAt'::`2'::empty. Name src: inferred

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x005254D0 XB1.2.1 0x8227B3D8 PC1.2 0x00525480 PC1.1 0x00519EB0 PC1.0 0x0051A4C0 XB1.0 ?.
template <>
inline void NiTArray<NiPointer<NiTexture> >::SetAt(
    unsigned int uiIndex, const NiPointer<NiTexture>& element)
{
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00A1C190 XB1.2.1 ? PC1.2 0x00A1BEB0 PC1.1 0x009F2180 PC1.0 0x009E0B00 XB1.0 ?.
    static NiPointer<NiTexture> tcmp;
    if (uiIndex >= m_usSize)
    {
        m_usSize = static_cast<unsigned short>(uiIndex + 1);
        if (element != tcmp)
            ++m_usESize;
    }
    else if (element != tcmp)
    {
        if (m_pBase[uiIndex] == tcmp)
            ++m_usESize;
    }
    else if (m_pBase[uiIndex] != tcmp)
        --m_usESize;
    m_pBase[uiIndex] = element;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D20C0 XB1.2.1 0x82676B78 PC1.2 0x0096CD80 PC1.1 0x0073E560 PC1.0 0x0073E710 XB1.0 ?.
NiFlipController::NiFlipController() :
    m_kTextures(1,1),
    m_uiIndex(0),
    m_uiAffectedMap(0),
    m_pcCtlrID(NULL)
{ 
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D1AF0 XB1.2.1 ? PC1.2 0x0096C7B0 PC1.1 0x0073E040 PC1.0 0x0073E1F0 XB1.0 ?.
NiFlipController::~NiFlipController()
{
    ResetCtlrID();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiFlipController::ResetCtlrID()
{
    delete[] m_pcCtlrID;
    m_pcCtlrID = 0;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D1830 XB1.2.1 0x826767A8 PC1.2 0x0096C520 PC1.1 0x0073DDD0 PC1.0 0x0073DF80 XB1.0 ?.
NiBlendInterpolator* NiFlipController::CreateBlendInterpolator(
    unsigned short usIndex, bool bManagerControlled, bool bAccumulateAnimations,
    float fWeightThreshold, unsigned char ucArraySize) const
{
     assert(usIndex == 0);
     NiBlendInterpolator* pkInterp = new NiBlendFloatInterpolator(
        bManagerControlled, fWeightThreshold, ucArraySize);
     pkInterp->SetOnlyUseHighestWeight(true);
     return pkInterp;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D1BC0 XB1.2.1 0x82676C68 PC1.2 0x0096C880 PC1.1 0x0073E0E0 PC1.0 0x0073E290 XB1.0 ?.
void NiFlipController::AttachTexture(NiTexture* pkTexture, UInt32 uiIndex)
{
    if ( m_kTextures.GetSize() <= uiIndex )
        m_kTextures.SetSize(uiIndex+1);
        
    m_kTextures.SetAtGrow(uiIndex, pkTexture);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiPointer<NiTexture> NiFlipController::DetachTexture(UInt32 index)
{
    return m_kTextures.RemoveAt(index);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiTexture* NiFlipController::GetTextureAt(UInt32 uiIndex) const
{
    return uiIndex < m_kTextures.GetSize()
        ? static_cast<NiTexture*>(m_kTextures.GetAt(uiIndex)) : 0;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D18A0 XB1.2.1 ? PC1.2 0x0096C590 PC1.1 0x0073DE30 PC1.0 0x0073DFE0 XB1.0 ?.
void NiFlipController::GetTargetFloatValue(float& fValue)
{
    fValue = (float) m_uiIndex;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D1960 XB1.2.1 0x82676938 PC1.2 0x0096C620 PC1.1 0x0073DEE0 PC1.0 0x0073E090 XB1.0 ?.
void NiFlipController::Update(NiTime fTime)
{
    if (GetManagerControlled())
    {
        m_fScaledTime = INVALID_TIME;
    }
    else if (DontDoUpdate(fTime) &&
        (!m_spInterpolator || !m_spInterpolator->AlwaysUpdate()))
        return;
    if (!m_spInterpolator)
        return;
    float fValue;
    if (!m_spInterpolator->Update(m_fScaledTime, m_pTarget, fValue))
        return;
    UInt32 uiMaxIndex = m_kTextures.GetSize();
    m_uiIndex = (int) (fValue + 0.01f);
    if (m_uiIndex >= uiMaxIndex) m_uiIndex = uiMaxIndex - 1;
    NiTexturingProperty* pkTexProp = static_cast<NiTexturingProperty*>(m_pTarget);
    if (!pkTexProp) return;
    const NiTArray<NiTexturingProperty::Map*>& kMaps = pkTexProp->GetMaps();
    if (m_uiAffectedMap < kMaps.GetSize() && kMaps.GetAt(m_uiAffectedMap))
    {
        kMaps.GetAt(m_uiAffectedMap)->SetTexture(static_cast<NiTexture*>(m_kTextures.m_pBase[m_uiIndex]));
    }
    else
    {
        UInt32 uiAffectedMap = m_uiAffectedMap - 0x400;
        if (uiAffectedMap < pkTexProp->GetShaderArrayCount() &&
            pkTexProp->GetShaderMap(uiAffectedMap))
        {
            pkTexProp->GetShaderMap(uiAffectedMap)->SetTexture(static_cast<NiTexture*>(m_kTextures.m_pBase[m_uiIndex]));
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D1C80 XB1.2.1 0x82676D48 PC1.2 0x0096C940 PC1.1 0x0073E190 PC1.0 0x0073E340 XB1.0 ?.
void NiFlipController::CopyMembers(NiFlipController* pkDest, NiCloningProcess& kCloning)
{
    NiFloatInterpController::CopyMembers(pkDest, kCloning);

    pkDest->m_uiAffectedMap = m_uiAffectedMap;
    
    for (unsigned int uiI = 0; uiI < GetTextureArraySize(); uiI++)
    {
        NiTexture* pkTexture = GetTextureAt(uiI);
        pkDest->AttachTexture(pkTexture,uiI);
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006D18C0 XB1.2.1 0x82676820 PC1.2 0x0096C5B0 PC1.1 0x0073DE50 PC1.0 0x0073E000 XB1.0 ?.
const char* NiFlipController::GetCtlrID()
{
    if (m_pcCtlrID)
        return m_pcCtlrID;

    m_pcCtlrID = NiAlloc(char,15);
    NiSprintf(m_pcCtlrID, 15, "%d", m_uiAffectedMap);
    return m_pcCtlrID;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D2150 XB1.2.1 0x82677150 PC1.2 0x0096CE10 PC1.1 0x0073E5E0 PC1.0 0x0073E790 XB1.0 ?.
NiObject* NiFlipController::CreateClone(NiCloningProcess& kCloning)
{
    NiFlipController* pCtrl = new NiFlipController;
    CopyMembers(pCtrl, kCloning);
    return pCtrl;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D1CD0 XB1.2.1 0x82676E48 PC1.2 0x0096C990 PC1.1 0x0073E1E0 PC1.0 0x0073E390 XB1.0 ?.
void NiFlipController::LoadBinary(NiStream& kStream)
{
    NiFloatInterpController::LoadBinary(kStream);

    NiStreamLoadBinary(kStream,m_uiAffectedMap);
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        float fStartTime;
        float fSecsPerFrame;
        NiStreamLoadBinary(kStream, fStartTime);
        NiStreamLoadBinary(kStream, fSecsPerFrame);
        unsigned int uiNumTextures = 
            kStream.ReadMultipleLinkIDs();  // m_kTextures

        NiFloatData* pkFloatData = new NiFloatData();
        if (uiNumTextures > 0)
        {
            NiStepFloatKey* pkFloatKeys = new NiStepFloatKey[uiNumTextures + 1];
            float fAccumTime = fStartTime;
            for (unsigned int ui = 0; ui < uiNumTextures; ui++)
            {
                pkFloatKeys[ui].SetTime(fAccumTime);
                pkFloatKeys[ui].SetValue((float) ui);
                fAccumTime += fSecsPerFrame;
            }

            // We have to add in one last key that forms our end point,
            // it must be a duplicate of the last texture index to ensure
            // clamping or looping works correctly
            pkFloatKeys[uiNumTextures].SetTime(fAccumTime);
            pkFloatKeys[uiNumTextures].SetValue((float) (uiNumTextures - 1));
            pkFloatData->ReplaceAnim(pkFloatKeys, uiNumTextures + 1, 
                NiFloatKey::STEPKEY);
            m_fLoKeyTime = fStartTime;
            m_fHiKeyTime = fAccumTime;
        }
        m_spInterpolator = new NiFloatInterpolator(pkFloatData);
        m_spInterpolator->Collapse();
        return;
    }

    kStream.ReadMultipleLinkIDs();  // m_kTextures
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D1F60 XB1.2.1 0x82677058 PC1.2 0x0096CC20 PC1.1 0x0073E420 PC1.0 0x0073E5D0 XB1.0 ?.
void NiFlipController::LinkObject(NiStream& kStream)
{
    NiFloatInterpController::LinkObject(kStream);

    if (m_pTarget)
    {
        unsigned int uiSize = kStream.GetNumberOfLinkIDs();
        m_kTextures.SetSize(uiSize);
        for (unsigned int uiI = 0; uiI < uiSize; uiI++)
        {
            m_kTextures.SetAt(uiI,(NiTexture*)kStream.GetObjectFromLinkID());
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D1A90 XB1.2.1 0x82676878 PC1.2 0x0096C750 PC1.1 0x0073DFF0 PC1.0 0x0073E1A0 XB1.0 ?.
bool NiFlipController::RegisterStreamables(NiStream& kStream)
{
    if (!NiFloatInterpController::RegisterStreamables(kStream))
        return false;

    unsigned int uiSize = m_kTextures.GetSize();
    for (unsigned int uiI = 0; uiI < uiSize; uiI++)
    {
        NiTexture* pkTexture = m_kTextures.GetAt(uiI);
        if (pkTexture)
            pkTexture->RegisterStreamables(kStream);
    }

    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D2030 XB1.2.1 0x82676AC0 PC1.2 0x0096CCF0 PC1.1 0x0073E4E0 PC1.0 0x0073E690 XB1.0 ?.
void NiFlipController::SaveBinary(NiStream& kStream)
{
    NiFloatInterpController::SaveBinary(kStream);

    NiStreamSaveBinary(kStream,m_uiAffectedMap);

    unsigned int uiSize = m_kTextures.GetSize();
    NiStreamSaveBinary(kStream,uiSize);
    for (unsigned int uiI = 0; uiI < uiSize; uiI++)
    {
        NiTexture* pkTexture = m_kTextures.GetAt(uiI);
        kStream.SaveLinkID(pkTexture);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D18F0 XB1.2.1 0x82676748 PC1.2 0x0096C5E0 PC1.1 0x0073DE80 PC1.0 0x0073E030 XB1.0 ?.
bool NiFlipController::IsEqual(NiObject* pkObject)
{
    if (!NiFloatInterpController::IsEqual(pkObject))
        return false;

    NiFlipController* pkFlipController = (NiFlipController*) pkObject;

    if (m_uiAffectedMap != pkFlipController->m_uiAffectedMap)
    {
        return false;
    }

    return true;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D1B90 XB1.2.1 ? PC1.2 0x0096C850 PC1.1 F0x007771C0 PC1.0 F0x00777450 XB1.0 ?.
bool NiFlipController::InterpTargetIsCorrectType(NiObjectNET* pkTarget) const
{
    if (pkTarget && pkTarget->IsKindOf(&NiTexturingProperty::ms_RTTI))
        return true;
    return false;
}

// FUNCTION PC1.2.1 0x006D2130 XB1.2.1 0x82676BD8 PC1.2 0x0096CDF0 PC1.1 0x0073E5C0 PC1.0 0x0073E770 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D21D0 XB1.2.1 0x82676DC0 PC1.2 0x0096CE90 PC1.1 0x0073E650 PC1.0 0x0073E800 XB1.0 ?.
NiObject* NiFlipController::CreateObject()
{
    return new NiFlipController;
}

// FUNCTION PC1.2.1 0x00523EB0 XB1.2.1 0x8227B5B0 PC1.2 0x00523E90 PC1.1 0x00519C50 PC1.0 0x0051A260 XB1.0 ?.
template class NiTArray<NiPointer<NiTexture> >;

// FUNCTION PC1.2.1 0x006D1AE0 XB1.2.1 ? PC1.2 0x0096C7A0 PC1.1 0x00774830 PC1.0 0x006FFA40 XB1.0 ?.

// FUNCTION PC1.2.1 0x00523DE0 XB1.2.1 0x8227B908 PC1.2 0x00523DC0 PC1.1 0x00519BC0 PC1.0 0x0051A1D0 XB1.0 ?.
