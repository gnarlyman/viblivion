// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiFloatsExtraDataPoint3Controller.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendPoint3Interpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiExtraDataController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatsExtraDataPoint3Controller.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPoint3InterpController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPoint3Interpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatsExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <string.h>

// INIT PC1.2.1 0x00A06120 XB1.2.1 ? PC1.2 0x00A131A0 PC1.1 0x009E1DA0 PC1.0 0x009D0770 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3E128 XB1.2.1 0x82A86D68 PC1.2 0x00BA8F10 PC1.1 0x00B64CC4 PC1.0 0x00B4B04C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiFloatsExtraDataPoint3Controller, NiExtraDataController);

namespace
{
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPoint3Interpolator* DynamicCastPoint3(NiInterpolator* object)
{
    if (!object)
        return 0;
    bool isKind = object->IsKindOf(&NiPoint3Interpolator::ms_RTTI);
    return isKind ? static_cast<NiPoint3Interpolator*>(object) : 0;
}
}

// FUNCTION PC1.2.1 0x006E2720 XB1.2.1 0x8268B4A8 PC1.2 0x0097ED00 PC1.1 0x007825D0 PC1.0 0x00782840 XB1.0 ?.
NiFloatsExtraDataPoint3Controller::~NiFloatsExtraDataPoint3Controller()
{
    delete m_pcCtlrID;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; NiNew -> new).
// FUNCTION PC1.2.1 0x006E2760 XB1.2.1 0x8268B510 PC1.2 0x0097ED40 PC1.1 0x007825F0 PC1.0 0x00782860 XB1.0 ?.
NiInterpolator* NiFloatsExtraDataPoint3Controller::CreatePoseInterpolator(UInt16 usIndex)
{
    assert(usIndex == 0);
    NiFloatsExtraData* pkFloatsED = NiSmartPointerCast(NiFloatsExtraData,
        m_spExtraData);
    NiPoint3 kPt (pkFloatsED->GetValue(m_iFloatsExtraDataIndex),
        pkFloatsED->GetValue(m_iFloatsExtraDataIndex + 1),
        pkFloatsED->GetValue(m_iFloatsExtraDataIndex + 2));
    return new NiPoint3Interpolator(kPt);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006E2840 XB1.2.1 0x8268B6C8 PC1.2 0x0097EE20 PC1.1 0x007826C0 PC1.0 0x00782930 XB1.0 ?.
void NiFloatsExtraDataPoint3Controller::SynchronizePoseInterpolator(NiInterpolator* pkInterp, UInt16 usIndex)
{
    NiPoint3Interpolator* pkFloatInterp;
    if (!pkInterp)
        pkFloatInterp = 0;
    else
    {
        bool bKind = pkInterp->IsKindOf(&NiPoint3Interpolator::ms_RTTI);
        pkFloatInterp = bKind ? static_cast<NiPoint3Interpolator*>(pkInterp) : 0;
    }

    assert(usIndex == 0);
    assert(pkFloatInterp);
    NiFloatsExtraData* pkFloatsED = NiSmartPointerCast(NiFloatsExtraData,
        m_spExtraData);
    NiPoint3 kPt (pkFloatsED->GetValue(m_iFloatsExtraDataIndex),
        pkFloatsED->GetValue(m_iFloatsExtraDataIndex + 1),
        pkFloatsED->GetValue(m_iFloatsExtraDataIndex + 2));
    pkFloatInterp->SetPoseValue(kPt);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x006E2620 XB1.2.1 ? PC1.2 F0x0097EB40 PC1.1 F0x007824D0 PC1.0 F0x007826B0 XB1.0 ?.
NiBlendInterpolator* NiFloatsExtraDataPoint3Controller::CreateBlendInterpolator(
    UInt16, bool bManagerControlled, bool, float fWeightThreshold,
    UInt8 ucArraySize) const
{
    return new NiBlendPoint3Interpolator(bManagerControlled, fWeightThreshold,
        ucArraySize);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E2620 XB1.2.1 0x8268B3B8 PC1.2 0x0097EB40 PC1.1 0x007824D0 PC1.0 0x007826B0 XB1.0 ?.
NiBlendInterpolator* NiPoint3InterpController::CreateBlendInterpolator(
    unsigned short usIndex, bool bManagerControlled, bool bAccumulateAnimations,
    float fWeightThreshold, unsigned char ucArraySize) const
{
    assert(usIndex == 0);
    return new NiBlendPoint3Interpolator(bManagerControlled, fWeightThreshold,
        ucArraySize);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB. Body src: Gamebryo 2.3.0.1 (restructured).
// FUNCTION PC1.2.1 0x006E28E0 XB1.2.1 0x8268B778 PC1.2 0x0097EEC0 PC1.1 0x00782770 PC1.0 0x007829E0 XB1.0 ?.
void NiFloatsExtraDataPoint3Controller::Update(NiTime fTime)
{
    if (GetManagerControlled())
    {
        m_fScaledTime = INVALID_TIME;
    }
    else if (DontDoUpdate(fTime) &&
        (!m_spInterpolator || !m_spInterpolator->AlwaysUpdate()))
    {
        return;
    }

    if (m_spInterpolator)
    {
        NiPoint3 kValue;
            
        if (m_spInterpolator->Update(m_fScaledTime, m_pTarget, kValue))
        {
            if (m_spExtraData)
            {
                assert(NiFloatsExtraData::IsKindOf(&NiFloatsExtraData::ms_RTTI, m_spExtraData));
                NiFloatsExtraData* pkFloatsED =
                    NiSmartPointerCast(NiFloatsExtraData, m_spExtraData);
                pkFloatsED->SetValue(m_iFloatsExtraDataIndex, kValue.x);
                pkFloatsED->SetValue(m_iFloatsExtraDataIndex + 1, kValue.y);
                pkFloatsED->SetValue(m_iFloatsExtraDataIndex + 2, kValue.z);
            }
        }
    }
    
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006E29A0 XB1.2.1 0x8268B650 PC1.2 0x0097EF80 PC1.1 0x00782810 PC1.0 0x00782A80 XB1.0 ?.
NiObject* NiFloatsExtraDataPoint3Controller::CreateClone(
    NiCloningProcess& kCloning)
{
    NiFloatsExtraDataPoint3Controller* pkClone =
        new NiFloatsExtraDataPoint3Controller;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006E26A0 XB1.2.1 0x8268B420 PC1.2 0x0097EC30 PC1.1 0x00782540 PC1.0 0x00782780 XB1.0 ?.
NiObject* NiFloatsExtraDataPoint3Controller::CreateObject()
{
    return new NiFloatsExtraDataPoint3Controller;
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006E2A40 XB1.2.1 0x8268B880 PC1.2 0x0097F020 PC1.1 0x007828A0 PC1.0 0x00782B10 XB1.0 ?.
void NiFloatsExtraDataPoint3Controller::LoadBinary(NiStream& kStream)
{
    NiExtraDataController::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_iFloatsExtraDataIndex);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x006E0770 XB1.2.1 0x82688EF8 PC1.2 0x0097ECB0 PC1.1 F0x00780370 PC1.0 F0x00780530 XB1.0 ?.
void NiFloatsExtraDataPoint3Controller::LinkObject(NiStream& kStream)
{
    NiExtraDataController::LinkObject(kStream);
}

// Name src: EXE. Args src: OR PDB. Body src: Gamebryo 2.3.0.1 (restructured).
// FUNCTION PC1.2.1 0x006E2AC0 XB1.2.1 0x8268B940 PC1.2 0x0097F0A0 PC1.1 0x00782920 PC1.0 0x00782B50 XB1.0 ?.
void NiFloatsExtraDataPoint3Controller::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiExtraDataController::GetViewerStrings(pkStrings);
    pkStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    pkStrings->Add(NiGetViewerString("m_iFloatsExtraDataIndex", static_cast<SInt32>(m_iFloatsExtraDataIndex)));
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x006ECB50 XB1.2.1 0x82695870 PC1.2 0x0097EC20 PC1.1 0x007DE120 PC1.0 0x007DE0F0 XB1.0 ?.
bool NiFloatsExtraDataPoint3Controller::InterpolatorIsCorrectType(
    NiInterpolator* pkInterpolator, unsigned short usIndex) const
{
    assert(usIndex == 0);
    return pkInterpolator->IsPoint3ValueSupported();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiFloatsExtraDataPoint3Controller::CopyMembers(
    NiFloatsExtraDataPoint3Controller* destination,
    NiCloningProcess& cloning)
{
    NiExtraDataController::CopyMembers(destination, cloning);
    destination->m_iFloatsExtraDataIndex = m_iFloatsExtraDataIndex;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006E2B60 XB1.2.1 ? PC1.2 0x0097EBC0 PC1.1 F0x00782A50 PC1.0 0x00782720 XB1.0 ?.
const char* NiFloatsExtraDataPoint3Controller::GetCtlrID()
{
    char* ctlrID = m_pcCtlrID;
    if (ctlrID)
        return ctlrID;

    delete[] ctlrID;
    m_pcCtlrID = 0;
    const char* pcExtraDataName = GetExtraDataName();
    if (pcExtraDataName)
    {
        size_t iLength = strlen(pcExtraDataName) + 15;
        m_pcCtlrID = new char[iLength];
        NiSprintf(m_pcCtlrID, iLength, "%s[%d]", pcExtraDataName,
            m_iFloatsExtraDataIndex);
    }
    return m_pcCtlrID;
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006E2A80 XB1.2.1 0x8268B8E0 PC1.2 0x0097F060 PC1.1 0x007828E0 PC1.0 F0x00783000 XB1.0 ?.
void NiFloatsExtraDataPoint3Controller::SaveBinary(NiStream& kStream)
{
    NiExtraDataController::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_iFloatsExtraDataIndex);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB. Locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 F0x006E2C40 XB1.2.1 ? PC1.2 F0x0097ECD0 PC1.1 F0x00782B30 PC1.0 F0x00782810 XB1.0 ?.
bool NiFloatsExtraDataPoint3Controller::IsEqual(NiObject* pkObject)
{
    if (!NiExtraDataController::IsEqual(pkObject))
        return false;

    NiFloatsExtraDataPoint3Controller* pkDest = static_cast<NiFloatsExtraDataPoint3Controller*>(pkObject);
    if (m_iFloatsExtraDataIndex != pkDest->m_iFloatsExtraDataIndex)
        return false;
    return true;
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x006E40F0 XB1.2.1 ? PC1.2 F0x0097ECC0 PC1.1 0x007825C0 PC1.0 F0x00782800 XB1.0 ?.
bool NiFloatsExtraDataPoint3Controller::RegisterStreamables(NiStream& kStream)
{
    return NiExtraDataController::RegisterStreamables(kStream);
}
