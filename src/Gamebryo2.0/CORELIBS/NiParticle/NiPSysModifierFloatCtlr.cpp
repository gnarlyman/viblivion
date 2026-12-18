// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifierFloatCtlr.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifierCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifierFloatCtlr.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>

// INIT PC1.2.1 0x00A10800 XB1.2.1 ? PC1.2 0x00A0C820 PC1.1 0x009EBAF0 PC1.0 0x009DA4A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B41F8C XB1.2.1 0x82A863E8 PC1.2 0x00BA690C PC1.1 0x00B676E8 PC1.0 0x00B4DA68 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysModifierFloatCtlr, NiPSysModifierCtlr);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075F510 XB1.2.1 0x8265C090 PC1.2 0x00924AB0 PC1.1 0x00812200 PC1.0 0x00812150 XB1.0 ?.
NiPSysModifierFloatCtlr::NiPSysModifierFloatCtlr() throw() {}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075F530 XB1.2.1 0x8265C0D0 PC1.2 0x00924AD0 PC1.1 0x00812220 PC1.0 0x00812170 XB1.0 ?.
NiInterpolator* NiPSysModifierFloatCtlr::CreatePoseInterpolator(
    unsigned short usIndex)
{
    assert(usIndex == 0);
    float fValue;
    GetTargetFloatValue(fValue);
    return new NiFloatInterpolator(fValue);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0075F5E0 XB1.2.1 0x8265C1F0 PC1.2 0x00924BA0 PC1.1 0x008122B0 PC1.0 0x00812200 XB1.0 ?.
void NiPSysModifierFloatCtlr::SynchronizePoseInterpolator(NiInterpolator* pkInterp, unsigned short usIndex)
{
    NiFloatInterpolator* pkFloatInterp =
        static_cast<NiFloatInterpolator*>(pkInterp);
    if (pkInterp)
    {
        bool isKind = pkInterp->IsKindOf(&NiFloatInterpolator::ms_RTTI);
        pkFloatInterp = isKind ?
            static_cast<NiFloatInterpolator*>(pkInterp) : 0;
    }
    float fValue;
    GetTargetFloatValue(fValue);
    pkFloatInterp->SetPoseValue(fValue);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075F650 XB1.2.1 0x8265C270 PC1.2 0x00924C10 PC1.1 0x00812310 PC1.0 0x00812260 XB1.0 ?.
void NiPSysModifierFloatCtlr::Update(NiTime fTime)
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
            SetTargetFloatValue(fValue);
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075F5A0 XB1.2.1 ? PC1.2 0x00924B40 PC1.1 F0x00812280 PC1.0 F0x00811F80 XB1.0 ?.
void NiPSysModifierFloatCtlr::CopyMembers(NiPSysModifierFloatCtlr* pkDest, NiCloningProcess& kCloning)
{
    NiPSysModifierCtlr::CopyMembers(pkDest, kCloning);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075F6D0 XB1.2.1 0x8265C168 PC1.2 0x00924C90 PC1.1 0x00812380 PC1.0 0x008122D0 XB1.0 ?.
void NiPSysModifierFloatCtlr::LinkObject(NiStream& kStream)
{
    NiPSysModifierCtlr::LinkObject(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        NiFloatData* pkFloatData = (NiFloatData*)
            kStream.GetObjectFromLinkID();
        m_spInterpolator = new NiFloatInterpolator(pkFloatData);
    }
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0075F730 XB1.2.1 0x8265C348 PC1.2 0x00924CF0 PC1.1 0x00812400 PC1.0 0x00812350 XB1.0 ?.
void NiPSysModifierFloatCtlr::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysModifierCtlr::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(
        NiPSysModifierFloatCtlr::ms_RTTI.GetName()));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075F570 XB1.2.1 ? PC1.2 0x00924B10 PC1.1 0x00812250 PC1.0 0x008121A0 XB1.0 ?.
NiBlendInterpolator* NiPSysModifierFloatCtlr::CreateBlendInterpolator(
    unsigned short usIndex, bool bManagerControlled, bool bAccumulateAnimations,
    float fWeightThreshold, unsigned char ucArraySize) const
{
    assert(usIndex == 0);
    return new NiBlendFloatInterpolator(bManagerControlled, fWeightThreshold,
        ucArraySize);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006D0680 XB1.2.1 ? PC1.2 F0x0097F1C0 PC1.1 F0x0072E470 PC1.0 F0x00782C80 XB1.0 ?.
bool NiPSysModifierFloatCtlr::InterpolatorIsCorrectType(
    NiInterpolator* pkInterpolator, unsigned short usIndex) const
{
    assert(usIndex == 0);
    return pkInterpolator->IsFloatValueSupported();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075F5B0 XB1.2.1 0x8268C078 PC1.2 F0x00924B50 PC1.1 F0x00782FB0 PC1.0 0x008121D0 XB1.0 ?.
void NiPSysModifierFloatCtlr::LoadBinary(NiStream& kStream)
{
    NiPSysModifierCtlr::LoadBinary(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        kStream.ReadLinkID();   // m_spModifierData
    }
}

// Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E4100 XB1.2.1 ? PC1.2 F0x0097F5D0 PC1.1 F0x00812290 PC1.0 F0x007831A0 XB1.0 ?.
void NiPSysModifierFloatCtlr::SaveBinary(NiStream& kStream)
{
    NiPSysModifierCtlr::SaveBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0075F360 XB1.2.1 ? PC1.2 0x00924B90 PC1.1 F0x008122A0 PC1.0 F0x00811F90 XB1.0 ?.
bool NiPSysModifierFloatCtlr::IsEqual(NiObject* pkObject)
{
    return NiPSysModifierCtlr::IsEqual(pkObject);
}

// Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006D2280 XB1.2.1 ? PC1.2 F0x00924B80 PC1.1 F0x00774690 PC1.0 F0x00774960 XB1.0 ?.
bool NiPSysModifierFloatCtlr::RegisterStreamables(NiStream& kStream)
{
    return NiPSysModifierCtlr::RegisterStreamables(kStream);
}
