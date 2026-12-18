// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiFloatExtraDataController.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiExtraDataController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatExtraDataController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <string.h>

// INIT PC1.2.1 0x00A06420 XB1.2.1 ? PC1.2 0x00A134A0 PC1.1 0x009E20A0 PC1.0 0x009D0A70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3E1E8 XB1.2.1 0x82A86D78 PC1.2 0x00BA8FD0 PC1.1 0x00B64D6C PC1.0 0x00B4B0F4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiFloatExtraDataController, NiExtraDataController);

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline float ReadFloatExtra(NiExtraData* extra)
{
    float value = static_cast<NiFloatExtraData*>(extra)->GetValue();
    return value;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E3070 XB1.2.1 0x8268BFB8 PC1.2 0x0097F5F0 PC1.1 0x00782FE0 PC1.0 0x007831F0 XB1.0 ?.
NiInterpolator* NiFloatExtraDataController::CreatePoseInterpolator(UInt16 usIndex)
{
    assert(usIndex == 0);
    return new NiFloatInterpolator(NiSmartPointerCast(NiFloatExtraData,
        m_spExtraData)->GetValue());
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006E3100 XB1.2.1 0x8268C0C0 PC1.2 0x0097F680 PC1.1 0x00783050 PC1.0 0x00783260 XB1.0 ?.
void NiFloatExtraDataController::SynchronizePoseInterpolator(NiInterpolator* pkInterp, UInt16 usIndex)
{
    NiFloatInterpolator* pkFloatInterp;
    if (!pkInterp)
        pkFloatInterp = 0;
    else
    {
        bool isKind = pkInterp->IsKindOf(&NiFloatInterpolator::ms_RTTI);
        pkFloatInterp = isKind ?
            static_cast<NiFloatInterpolator*>(pkInterp) : 0;
    }
    pkFloatInterp->SetPoseValue(
        static_cast<NiFloatExtraData*>(
            static_cast<NiExtraData*>(m_spExtraData))->GetValue());
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x006E2F90 XB1.2.1 ? PC1.2 F0x0097F140 PC1.1 F0x00782EF0 PC1.0 F0x007830E0 XB1.0 ?.
NiBlendInterpolator* NiFloatExtraDataController::CreateBlendInterpolator(
    UInt16, bool bManagerControlled, bool, float fWeightThreshold,
    UInt8 ucArraySize) const
{
    return new NiBlendFloatInterpolator(bManagerControlled, fWeightThreshold,
        ucArraySize);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiFloatExtraData::IsKindOf; +&; +::ms_RTTI).
// FUNCTION PC1.2.1 0x006E3150 XB1.2.1 0x8268C130 PC1.2 0x0097F6D0 PC1.1 0x007830B0 PC1.0 0x007832C0 XB1.0 ?.
void NiFloatExtraDataController::Update(NiTime fTime)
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
        float fValue;
        if (m_spInterpolator->Update(m_fScaledTime, m_pTarget, fValue))
        {
            if (m_spExtraData)
            {
                assert(NiFloatExtraData::IsKindOf(&NiFloatExtraData::ms_RTTI, m_spExtraData));
                NiSmartPointerCast(NiFloatExtraData, m_spExtraData)->SetValue(
                    fValue);
            }
        }
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiFloatExtraDataController::CopyMembers(NiFloatExtraDataController* pkDest, NiCloningProcess& kCloning)
{
    NiExtraDataController::CopyMembers(pkDest, kCloning);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E31D0 XB1.2.1 0x8268C018 PC1.2 0x0097F750 PC1.1 0x00783120 PC1.0 0x00783330 XB1.0 ?.
NiObject* NiFloatExtraDataController::CreateClone(NiCloningProcess& kCloning)
{
    NiFloatExtraDataController* pkClone = new NiFloatExtraDataController;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x006ECC80 XB1.2.1 0x8264D5B8 PC1.2 F0x0051C110 PC1.1 0x007B4860 PC1.0 F0x004A7AF0 XB1.0 ?.
const char* NiFloatExtraDataController::GetCtlrID()
{
    return m_pcExtraDataName;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E3010 XB1.2.1 0x8268BEE8 PC1.2 0x0097F570 PC1.1 0x00782F60 PC1.0 0x00783150 XB1.0 ?.
NiObject* NiFloatExtraDataController::CreateObject()
{
    return new NiFloatExtraDataController;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006E32F0 XB1.2.1 0x8268C200 PC1.2 0x0097F7D0 PC1.1 0x00783260 PC1.0 0x00783470 XB1.0 ?.
void NiFloatExtraDataController::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiExtraDataController::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiFloatExtraDataController::ms_RTTI
        .GetName()));
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006D0680 XB1.2.1 ? PC1.2 F0x0097F1C0 PC1.1 F0x0072E470 PC1.0 F0x00782C80 XB1.0 ?.
bool NiFloatExtraDataController::InterpolatorIsCorrectType(NiInterpolator* pkInterpolator, UInt16 usIndex) const
{
    return pkInterpolator->IsFloatValueSupported();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0075F5B0 XB1.2.1 ? PC1.2 F0x00924B50 PC1.1 0x00782FB0 PC1.0 F0x008121D0 XB1.0 ?.
void NiFloatExtraDataController::LoadBinary(NiStream& kStream)
{
    NiExtraDataController::LoadBinary(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        kStream.ReadLinkID();   // m_spFloatData
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E40F0 XB1.2.1 ? PC1.2 F0x0097ECC0 PC1.1 F0x007825C0 PC1.0 F0x00782800 XB1.0 ?.
bool NiFloatExtraDataController::RegisterStreamables(NiStream& kStream)
{
    return NiExtraDataController::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E4100 XB1.2.1 ? PC1.2 F0x0097F5D0 PC1.1 F0x00812290 PC1.0 F0x007831A0 XB1.0 ?.
void NiFloatExtraDataController::SaveBinary(NiStream& kStream)
{
    NiExtraDataController::SaveBinary(kStream);
}

// FUNCTION PC1.2.1 F0x006ECD50 XB1.2.1 ? PC1.2 F0x009875B0 PC1.1 F0x007DE380 PC1.0 0x007831E0 XB1.0 ?.
NiFloatExtraDataController::~NiFloatExtraDataController()
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E4110 XB1.2.1 ? PC1.2 F0x0097F5E0 PC1.1 F0x00784050 PC1.0 F0x007831B0 XB1.0 ?.
bool NiFloatExtraDataController::IsEqual(NiObject* pkObject)
{
    return NiExtraDataController::IsEqual(pkObject);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E3250 XB1.2.1 ? PC1.2 F0x0096CFA0 PC1.1 F0x007770C0 PC1.0 F0x00777350 XB1.0 ?.
void NiFloatExtraDataController::LinkObject(NiStream& kStream)
{
    NiExtraDataController::LinkObject(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        NiFloatData* pkFloatData = (NiFloatData*)
            kStream.GetObjectFromLinkID();
        m_spInterpolator = new NiFloatInterpolator(pkFloatData);
        m_spInterpolator->Collapse();
    }
}
