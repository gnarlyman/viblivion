// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysResetOnLoopCtlr.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysResetOnLoopCtlr.h"

// INIT PC1.2.1 0x00A0C7C0 XB1.2.1 ? PC1.2 0x00A087E0 PC1.1 0x009E53D0 PC1.0 0x009D3DA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40F30 XB1.2.1 0x82A862B0 PC1.2 0x00BA58B4 PC1.1 0x00B65BE0 PC1.0 0x00B4BF60 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysResetOnLoopCtlr, NiTimeController);

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiPSysResetOnLoopCtlr::NiPSysResetOnLoopCtlr() throw()
    : m_fLastScaledTime(-NI_INFINITY)
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00754EC0 XB1.2.1 0x82650870 PC1.2 0x0091A470 PC1.1 0x007A8930 PC1.0 0x007A89D0 XB1.0 ?.
void NiPSysResetOnLoopCtlr::Update(NiTime fTime)
{
    SetCycleType(LOOP);

    if (!m_pTarget || DontDoUpdate(fTime))
    {
        return;
    }

    if (m_fLastScaledTime == -NI_INFINITY)
    {
        m_fLastScaledTime = m_fScaledTime;
    }

    if (m_fLastScaledTime > m_fScaledTime)
    {
        // Controller has looped, so reset particle system.
        ((NiParticleSystem*) m_pTarget)->ResetParticleSystem();
    }

    m_fLastScaledTime = m_fScaledTime;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x00753D30 XB1.2.1 ? PC1.2 0x0091A4D0 PC1.1 0x007A8990 PC1.0 F0x007A79F0 XB1.0 ?.
bool NiPSysResetOnLoopCtlr::TargetIsRequiredType() const
{
    return NiParticleSystem::IsKindOf(&NiParticleSystem::ms_RTTI, m_pTarget);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00754F20 XB1.2.1 0x82650800 PC1.2 0x0091A500 PC1.1 0x007A89C0 PC1.0 0x007A8A30 XB1.0 ?.
NiObject* NiPSysResetOnLoopCtlr::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysResetOnLoopCtlr* pkClone = new NiPSysResetOnLoopCtlr;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00754E40 XB1.2.1 0x82650718 PC1.2 0x0091A400 PC1.1 0x007A88C0 PC1.0 0x007A8980 XB1.0 ?.
NiObject* NiPSysResetOnLoopCtlr::CreateObject()
{
    return new NiPSysResetOnLoopCtlr;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiPSysResetOnLoopCtlr::CopyMembers(NiPSysResetOnLoopCtlr* pkDest, NiCloningProcess& kCloning)
{
    NiTimeController::CopyMembers(pkDest, kCloning);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00754E80 XB1.2.1 ? PC1.2 0x0091A440 PC1.1 0x007A8900 PC1.0 0x007A89C0 XB1.0 ?.
void NiPSysResetOnLoopCtlr::LoadBinary(NiStream& kStream)
{
    NiTimeController::LoadBinary(kStream);
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00754F80 XB1.2.1 0x82650908 PC1.2 0x0091A560 PC1.1 0x007A8A20 PC1.0 0x007A8A90 XB1.0 ?.
void NiPSysResetOnLoopCtlr::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiTimeController::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysResetOnLoopCtlr::ms_RTTI
        .GetName()));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00754EA0 XB1.2.1 ? PC1.2 F0x0097D400 PC1.1 F0x0072A020 PC1.0 F0x00780D70 XB1.0 ?.
bool NiPSysResetOnLoopCtlr::RegisterStreamables(NiStream& kStream)
{
    return NiTimeController::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00754EB0 XB1.2.1 ? PC1.2 F0x0091A460 PC1.1 F0x007A8910 PC1.0 F0x0072A260 XB1.0 ?.
void NiPSysResetOnLoopCtlr::SaveBinary(NiStream& kStream)
{
    NiTimeController::SaveBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006D0540 XB1.2.1 ? PC1.2 F0x00919150 PC1.1 F0x007A8920 PC1.0 F0x0072A270 XB1.0 ?.
bool NiPSysResetOnLoopCtlr::IsEqual(NiObject* pkObject)
{
    return NiTimeController::IsEqual(pkObject);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00754E90 XB1.2.1 ? PC1.2 F0x0091A450 PC1.1 F0x0072A010 PC1.0 F0x0072A250 XB1.0 ?.
void NiPSysResetOnLoopCtlr::LinkObject(NiStream& kStream)
{
    NiTimeController::LinkObject(kStream);
}
