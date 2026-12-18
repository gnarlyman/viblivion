// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifierBoolCtlr.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendBoolInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoolInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoolTimelineInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifierBoolCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifierCtlr.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>

// INIT PC1.2.1 0x00A10670 XB1.2.1 ? PC1.2 0x00A0C690 PC1.1 0x009EB960 PC1.0 0x009DA310 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B41F2C XB1.2.1 0x82A863E0 PC1.2 0x00BA68AC PC1.1 0x00B67684 PC1.0 0x00B4DA04 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysModifierBoolCtlr, NiPSysModifierCtlr);

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool IsBoolInterpolator(NiInterpolator* interpolator)
{
    if (!interpolator)
        return false;
    const NiRTTI* rtti = interpolator->GetRTTI();
    while (rtti)
    {
        if (rtti == &NiBoolInterpolator::ms_RTTI)
            return true;
        rtti = rtti->GetBaseRTTI();
    }
    return false;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline NiBoolInterpolator* DynamicCastBoolInterpolator(
    NiInterpolator* interpolator)
{
    NiBoolInterpolator* result;
    if (!interpolator)
        result = 0;
    else
    {
        bool isKind = interpolator->IsKindOf(&NiBoolInterpolator::ms_RTTI);
        result = isKind ? static_cast<NiBoolInterpolator*>(interpolator) : 0;
    }
    return result;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075F2C0 XB1.2.1 0x8265BD68 PC1.2 0x00924870 PC1.1 0x00811FB0 PC1.0 0x00811F00 XB1.0 ?.
NiPSysModifierBoolCtlr::NiPSysModifierBoolCtlr() throw() {}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075F2E0 XB1.2.1 0x8265BDA8 PC1.2 0x00924890 PC1.1 0x00811FD0 PC1.0 0x00811F20 XB1.0 ?.
NiInterpolator* NiPSysModifierBoolCtlr::CreatePoseInterpolator(
    unsigned short usIndex)
{
    assert(usIndex == 0);
    bool bValue;
    GetTargetBoolValue(bValue);
    return new NiBoolInterpolator(bValue);
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0075F370 XB1.2.1 0x8265BEC0 PC1.2 0x00924910 PC1.1 0x00812050 PC1.0 0x00811FA0 XB1.0 ?.
void NiPSysModifierBoolCtlr::SynchronizePoseInterpolator(NiInterpolator* pkInterp, UInt16 usIndex)
{
    NiBoolInterpolator* pkBoolInterp =
        DynamicCastBoolInterpolator(pkInterp);
    bool bValue;
    GetTargetBoolValue(bValue);
    pkBoolInterp->SetPoseValue(bValue);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075F3D0 XB1.2.1 0x8265BF40 PC1.2 0x00924970 PC1.1 0x008120B0 PC1.0 0x00812000 XB1.0 ?.
void NiPSysModifierBoolCtlr::Update(NiTime fTime)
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
        bool bValue;
        if (m_spInterpolator->Update(m_fScaledTime, m_pTarget, bValue))
        {
            SetTargetBoolValue(bValue);
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075F450 XB1.2.1 0x8265BE38 PC1.2 0x009249F0 PC1.1 0x00812120 PC1.0 0x00812070 XB1.0 ?.
void NiPSysModifierBoolCtlr::LinkObject(NiStream& kStream)
{
    NiPSysModifierCtlr::LinkObject(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        NiBoolData* pkBoolData = (NiBoolData*) kStream.GetObjectFromLinkID();
        m_spInterpolator = new NiBoolTimelineInterpolator(pkBoolData);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075F320 XB1.2.1 0x82695188 PC1.2 0x009248D0 PC1.1 0x00812000 PC1.0 0x00811F50 XB1.0 ?.
NiBlendInterpolator* NiPSysModifierBoolCtlr::CreateBlendInterpolator(
    unsigned short usIndex, bool bManagerControlled, bool bAccumulateAnimations,
    float fWeightThreshold, unsigned char ucArraySize) const
{
    assert(usIndex == 0);
    return new NiBlendBoolInterpolator(bManagerControlled, fWeightThreshold,
        ucArraySize);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075F350 XB1.2.1 ? PC1.2 0x00924900 PC1.1 F0x007DDB70 PC1.0 F0x007DDB40 XB1.0 ?.
bool NiPSysModifierBoolCtlr::InterpolatorIsCorrectType(
    NiInterpolator* pkInterpolator, unsigned short usIndex) const
{
    assert(usIndex == 0);
    return pkInterpolator->IsBoolValueSupported();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E4100 XB1.2.1 ? PC1.2 F0x0097F5D0 PC1.1 0x00812290 PC1.0 F0x007831A0 XB1.0 ?.
void NiPSysModifierBoolCtlr::SaveBinary(NiStream& kStream)
{
    NiPSysModifierCtlr::SaveBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075F360 XB1.2.1 ? PC1.2 F0x00924B90 PC1.1 0x008122A0 PC1.0 0x00811F90 XB1.0 ?.
bool NiPSysModifierBoolCtlr::IsEqual(NiObject* pkObject)
{
    return NiPSysModifierCtlr::IsEqual(pkObject);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0075F5A0 XB1.2.1 0x8265BE20 PC1.2 F0x00924B40 PC1.1 0x00812280 PC1.0 0x00811F80 XB1.0 ?.
void NiPSysModifierBoolCtlr::CopyMembers(NiPSysModifierBoolCtlr* pkDest, NiCloningProcess& kCloning)
{
    NiPSysModifierCtlr::CopyMembers(pkDest, kCloning);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006D2280 XB1.2.1 ? PC1.2 F0x00924B80 PC1.1 F0x00774690 PC1.0 F0x00774960 XB1.0 ?.
bool NiPSysModifierBoolCtlr::RegisterStreamables(NiStream& kStream)
{
    return NiPSysModifierCtlr::RegisterStreamables(kStream);
}

#define DEFINE_NIPSYS_MODIFIER_CTLR_VIEWER(name, base) \
void name::GetViewerStrings(NiViewerStringsArray* strings) \
{ \
    base::GetViewerStrings(strings); \
    strings->Add( \
        NiGetViewerString(ms_RTTI.GetName())); \
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0075F4B0 XB1.2.1 0x8265C018 PC1.2 0x00924A50 PC1.1 0x008121A0 PC1.0 0x008120F0 XB1.0 ?.
DEFINE_NIPSYS_MODIFIER_CTLR_VIEWER(NiPSysModifierBoolCtlr,
    NiPSysModifierCtlr)
#undef DEFINE_NIPSYS_MODIFIER_CTLR_VIEWER

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0075F5B0 XB1.2.1 ? PC1.2 0x00924B50 PC1.1 F0x00782FB0 PC1.0 F0x008121D0 XB1.0 ?.
void NiPSysModifierBoolCtlr::LoadBinary(NiStream& kStream)
{
    NiPSysModifierCtlr::LoadBinary(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        kStream.ReadLinkID();   // m_spModifierData
    }
}

// FUNCTION PC1.2.1 F0x0075E700 XB1.2.1 ? PC1.2 F0x00923CB0 PC1.1 F0x007B4AC0 PC1.0 F0x007B4BE0 XB1.0 ?.
NiPSysModifierBoolCtlr::~NiPSysModifierBoolCtlr()
{
}
