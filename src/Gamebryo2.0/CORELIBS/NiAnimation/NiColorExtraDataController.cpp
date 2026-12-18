// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiColorExtraDataController.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendColorInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiColorExtraDataController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiColorInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiExtraDataController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColorExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <string.h>

// INIT PC1.2.1 0x00A068A0 XB1.2.1 ? PC1.2 0x00A137A0 PC1.1 0x009E2520 PC1.0 0x009D0EF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3E314 XB1.2.1 0x82A86D88 PC1.2 0x00BA909C PC1.1 0x00B64EA4 PC1.0 0x00B4B22C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiColorExtraDataController, NiExtraDataController);

namespace
{
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiColorInterpolator* DynamicCastColor(NiInterpolator* object)
{
    NiColorInterpolator* result;
    if (!object)
        result = 0;
    else
    {
        bool isKind = object->IsKindOf(&NiColorInterpolator::ms_RTTI);
        result = isKind ? static_cast<NiColorInterpolator*>(object) : 0;
    }
    return result;
}
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E4140 XB1.2.1 0x8268CE70 PC1.2 0x009800D0 PC1.1 0x00784090 PC1.0 0x00784320 XB1.0 ?.
NiInterpolator* NiColorExtraDataController::CreatePoseInterpolator(UInt16 usIndex)
{
    assert(usIndex == 0);
    return new NiColorInterpolator(NiSmartPointerCast(NiColorExtraData,
        m_spExtraData)->GetValue());
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006E41D0 XB1.2.1 0x8268CFD8 PC1.2 0x00980160 PC1.1 0x00784120 PC1.0 0x007843B0 XB1.0 ?.
void NiColorExtraDataController::SynchronizePoseInterpolator(NiInterpolator* pkInterp, UInt16 usIndex)
{
    NiColorInterpolator* pkColorInterp;
    if (!pkInterp)
        pkColorInterp = 0;
    else
    {
        bool bKind = pkInterp->IsKindOf(&NiColorInterpolator::ms_RTTI);
        pkColorInterp = bKind ? static_cast<NiColorInterpolator*>(pkInterp) : 0;
    }

    assert(usIndex == 0);
    assert(pkColorInterp);
    pkColorInterp->SetPoseValue(NiSmartPointerCast(NiColorExtraData,
        m_spExtraData)->GetValue());
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E4000 XB1.2.1 0x8268CD80 PC1.2 0x0097FFE0 PC1.1 0x00783F80 PC1.0 0x00784250 XB1.0 ?.
NiBlendInterpolator* NiColorExtraDataController::CreateBlendInterpolator(
    unsigned short usIndex, bool bManagerControlled, bool bAccumulateAnimations,
    float fWeightThreshold, unsigned char ucArraySize) const
{
    assert(usIndex == 0);
    return new NiBlendColorInterpolator(bManagerControlled, fWeightThreshold,
        ucArraySize);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiColorExtraData::IsKindOf; +&; +::ms_RTTI).
// FUNCTION PC1.2.1 0x006E4240 XB1.2.1 0x8268D050 PC1.2 0x009801D0 PC1.1 0x00784190 PC1.0 0x00784420 XB1.0 ?.
void NiColorExtraDataController::Update(NiTime fTime)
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
        NiColorA kValue;
        if (m_spInterpolator->Update(m_fScaledTime, m_pTarget, kValue))
        {
            if (m_spExtraData)
            {
                assert(NiColorExtraData::IsKindOf(&NiColorExtraData::ms_RTTI, m_spExtraData));
                NiSmartPointerCast(NiColorExtraData, m_spExtraData)->SetValue(
                    kValue);
            }
        }
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiColorExtraDataController::CopyMembers(
    NiColorExtraDataController* destination, NiCloningProcess& cloning)
{
    NiExtraDataController::CopyMembers(destination, cloning);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E42F0 XB1.2.1 0x8268CED8 PC1.2 0x00980280 PC1.1 0x00784240 PC1.0 0x007844D0 XB1.0 ?.
NiObject* NiColorExtraDataController::CreateClone(NiCloningProcess& kCloning)
{
    NiColorExtraDataController* pkClone = new NiColorExtraDataController;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E4370 XB1.2.1 0x8268CF38 PC1.2 0x00980300 PC1.1 0x007842C0 PC1.0 0x00784550 XB1.0 ?.
void NiColorExtraDataController::LinkObject(NiStream& kStream)
{
    NiExtraDataController::LinkObject(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        NiColorData* pkColorData = (NiColorData*)
            kStream.GetObjectFromLinkID();
        m_spInterpolator = new NiColorInterpolator(pkColorData);
        m_spInterpolator->Collapse();
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E40F0 XB1.2.1 0x8268CE50 PC1.2 0x0097ECC0 PC1.1 F0x007825C0 PC1.0 0x00782800 XB1.0 ?.
bool NiColorExtraDataController::RegisterStreamables(NiStream& kStream)
{
    return NiExtraDataController::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E4100 XB1.2.1 0x8268CE58 PC1.2 0x0097F5D0 PC1.1 F0x00812290 PC1.0 0x007831A0 XB1.0 ?.
void NiColorExtraDataController::SaveBinary(NiStream& kStream)
{
    NiExtraDataController::SaveBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E4110 XB1.2.1 0x8268BF50 PC1.2 0x0097F5E0 PC1.1 0x00784050 PC1.0 0x007831B0 XB1.0 ?.
bool NiColorExtraDataController::IsEqual(NiObject* pkObject)
{
    return NiExtraDataController::IsEqual(pkObject);
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006E4410 XB1.2.1 0x8268D140 PC1.2 0x009803A0 PC1.1 0x00784380 PC1.0 0x00784610 XB1.0 ?.
void NiColorExtraDataController::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiExtraDataController::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiColorExtraDataController::ms_RTTI
        .GetName()));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E4080 XB1.2.1 ? PC1.2 0x00980060 PC1.1 0x00783FF0 PC1.0 0x007842C0 XB1.0 ?.
bool NiColorExtraDataController::InterpolatorIsCorrectType(NiInterpolator* pkInterpolator, UInt16 usIndex) const
{
    assert(usIndex == 0);
    return pkInterpolator->IsColorAValueSupported();
}

// FUNCTION PC1.2.1 0x006E4120 XB1.2.1 0x8268BF68 PC1.2 0x00987860 PC1.1 0x00784060 PC1.0 0x00784E20 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E4090 XB1.2.1 0x8268CDE8 PC1.2 0x00980070 PC1.1 0x00784000 PC1.0 0x007842D0 XB1.0 ?.
NiObject* NiColorExtraDataController::CreateObject()
{
    return new NiColorExtraDataController;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0075F5B0 XB1.2.1 ? PC1.2 F0x00924B50 PC1.1 F0x00782FB0 PC1.0 F0x008121D0 XB1.0 ?.
void NiColorExtraDataController::LoadBinary(NiStream& kStream)
{
    NiExtraDataController::LoadBinary(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        kStream.ReadLinkID();   // m_spColorData
    }
}

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x00784080 PC1.0 ? XB1.0 ?.
