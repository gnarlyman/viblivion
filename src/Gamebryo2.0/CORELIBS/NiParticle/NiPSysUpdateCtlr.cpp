// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysUpdateCtlr.cpp).
#include <assert.h>
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitter.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitterCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysUpdateCtlr.h"
#include <new>
#include "SDK/BSMemory/MemoryHeap.h"
#ifdef VIBLIVION
#include <thread>
#include <vector>
#endif

// INIT PC1.2.1 0x00A0C310 XB1.2.1 ? PC1.2 0x00A08330 PC1.1 0x009E4F20 PC1.0 0x009D38F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40DFC XB1.2.1 0x82A86298 PC1.2 0x00BA5780 PC1.1 0x00B65AB4 PC1.0 0x00B4BE34 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysUpdateCtlr, NiTimeController);

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiPSysUpdateCtlr::NiPSysUpdateCtlr()
{
    m_fLoKeyTime = m_fHiKeyTime = 0.0f;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiPSysUpdateCtlr::~NiPSysUpdateCtlr() {}

#ifdef VIBLIVION
namespace
{
struct PSysLeadEntry
{
    NiParticleSystem* pSystem;  // a reference held until the list retires
    float fTickTime;            // the system time the tick updated it to
    float fStep;                // the system time of that tick
};
std::thread::id g_kPSysNoteThread;
bool g_bPSysNoting;
std::vector<PSysLeadEntry> g_kPSysNoted;
std::vector<NiParticleSystem*> g_kPSysRetired;  // released in Lead, while the render thread is idle

void PSysFrameLead_Note(NiParticleSystem* apSystem, float afTime, float afStep)
{
    if (!g_bPSysNoting || !(afStep > 0.0f) || afStep > 0.1f || std::this_thread::get_id() != g_kPSysNoteThread)
        return;
    apSystem->IncRefCount();
    g_kPSysNoted.push_back({apSystem, afTime, afStep});
}
}  // namespace

void PSysFrameLead::BeginTicks()
{
    Reset();
    g_kPSysNoteThread = std::this_thread::get_id();
    g_bPSysNoting = true;
}

void PSysFrameLead::EndTicks() { g_bPSysNoting = false; }

void PSysFrameLead::Reset()
{
    for (const PSysLeadEntry& rEntry : g_kPSysNoted)
        g_kPSysRetired.push_back(rEntry.pSystem);
    g_kPSysNoted.clear();
}

void PSysFrameLead::Lead(float afAlpha)
{
    for (NiParticleSystem* pSystem : g_kPSysRetired)
        pSystem->DecRefCount();
    g_kPSysRetired.clear();
    if (afAlpha > 1.0f)
        afAlpha = 1.0f;
    for (const PSysLeadEntry& rEntry : g_kPSysNoted)
    {
        // Skipped: one only this list holds, and one updated since by anything but the tick and this (a system a
        // frame ticked twice is listed twice: the older entry's time is behind the system's).
        NiParticleSystem* pSystem = rEntry.pSystem;
        const float fLast = pSystem->GetLastUpdateTime();
        const float fTime = rEntry.fTickTime + rEntry.fStep * afAlpha;
        if (pSystem->GetRefCount() > 1 && fLast >= rEntry.fTickTime && fTime > fLast)
            pSystem->Do_UpdateSystem(fTime);
    }
}
#endif

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x00753BE0 XB1.2.1 0x8264F360 PC1.2 0x00919180 PC1.1 0x007A7770 PC1.0 0x007A7890 XB1.0 ?.
void NiPSysUpdateCtlr::Update(float fTime)
{
    m_fLoKeyTime = -NI_INFINITY;
    m_fHiKeyTime = NI_INFINITY;
    SetCycleType(CLAMP);

    // 2.0: when more than an emitter lifespan has passed since the last
    // update, restart the clock at the current time instead of catching up.
    NiObjectNET* pparticleSystem = m_pTarget;
    NiPSysEmitterCtlr* pemitterCtlr = 0;
    NiPSysEmitter* pemitter = 0;
    NiTimeController* ptc = pparticleSystem->GetControllers();
    while (ptc)
    {
        if (NiObject::IsKindOf(&NiPSysEmitterCtlr::ms_RTTI, ptc))
        {
            pemitterCtlr = static_cast<NiPSysEmitterCtlr*>(ptc);
            pemitter = static_cast<NiPSysEmitter*>(pemitterCtlr->GetModifierPointer());
            break;
        }
        ptc = ptc->GetNext();
    }
    if (m_fLastTime != -NI_INFINITY && pemitterCtlr &&
        !(pemitterCtlr->m_uFlags & 6) &&
        fTime - m_fLastTime > pemitter->GetLifeSpan())
    {
        m_fLastTime = fTime;
    }

#ifdef VIBLIVION
    const float fPrevScaledTime = m_fScaledTime;
#endif
    bool bDontDoUpdate = DontDoUpdate(fTime);
    m_fLoKeyTime = m_fHiKeyTime = 0.0f;

    if (!m_pTarget || bDontDoUpdate)
    {
        return;
    }

    ((NiParticleSystem*) pparticleSystem)->UpdateSystem(m_fScaledTime);
#ifdef VIBLIVION
    PSysFrameLead_Note((NiParticleSystem*)pparticleSystem, m_fScaledTime, m_fScaledTime - fPrevScaledTime);
#endif
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00753CC0 XB1.2.1 0x8264F498 PC1.2 0x00919260 PC1.1 0x007A7860 PC1.0 0x007A7980 XB1.0 ?.
void NiPSysUpdateCtlr::SetTarget(NiObjectNET* pkTarget)
{
    NiTimeController::SetTarget(pkTarget);

    if (m_pTarget)
    {
        // Ensure that this controller is the last one in m_pTarget's
        // controller list. NiTimeController::SetTarget ensures that this is
        // the first controller in the list.
        NiTimeController* pkCtlr = m_pTarget->GetControllers();
        assert(pkCtlr);
        while (pkCtlr->GetNext())
        {
            pkCtlr = pkCtlr->GetNext();
        }
        if (pkCtlr != this)
        {
            pkCtlr->SetNext(this);
            m_pTarget->SetControllers(m_spNext);
            m_spNext = NULL;
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00753D60 XB1.2.1 0x8264F2F0 PC1.2 0x009192D0 PC1.1 0x007A78D0 PC1.0 0x007A7A20 XB1.0 ?.
NiObject* NiPSysUpdateCtlr::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysUpdateCtlr* pkClone = new NiPSysUpdateCtlr;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00753BB0 XB1.2.1 0x8264F260 PC1.2 0x00919120 PC1.1 0x007A7710 PC1.0 0x007A7830 XB1.0 ?.
NiObject* NiPSysUpdateCtlr::CreateObject()
{
    return new NiPSysUpdateCtlr;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00753DC0 XB1.2.1 0x8264F548 PC1.2 0x00919330 PC1.1 0x007A7930 PC1.0 0x007A7A80 XB1.0 ?.
void NiPSysUpdateCtlr::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiTimeController::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysUpdateCtlr::ms_RTTI.GetName()));
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00753D30 XB1.2.1 ? PC1.2 F0x0091A4D0 PC1.1 F0x007A8990 PC1.0 0x007A79F0 XB1.0 ?.
bool NiPSysUpdateCtlr::TargetIsRequiredType() const
{
    return NiParticleSystem::IsKindOf(&NiParticleSystem::ms_RTTI, m_pTarget);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiPSysUpdateCtlr::CopyMembers(NiPSysUpdateCtlr* pkDest, NiCloningProcess& kCloning)
{
    NiTimeController::CopyMembers(pkDest, kCloning);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00754E80 XB1.2.1 ? PC1.2 F0x0091A440 PC1.1 F0x007A8900 PC1.0 F0x007A89C0 XB1.0 ?.
void NiPSysUpdateCtlr::LoadBinary(NiStream& kStream)
{
    NiTimeController::LoadBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00754EA0 XB1.2.1 ? PC1.2 F0x0097D400 PC1.1 F0x0072A020 PC1.0 F0x00780D70 XB1.0 ?.
bool NiPSysUpdateCtlr::RegisterStreamables(NiStream& kStream)
{
    return NiTimeController::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00754EB0 XB1.2.1 ? PC1.2 F0x0091A460 PC1.1 F0x007A8910 PC1.0 F0x0072A260 XB1.0 ?.
void NiPSysUpdateCtlr::SaveBinary(NiStream& kStream)
{
    NiTimeController::SaveBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006D0540 XB1.2.1 ? PC1.2 F0x00919150 PC1.1 F0x007A8920 PC1.0 F0x0072A270 XB1.0 ?.
bool NiPSysUpdateCtlr::IsEqual(NiObject* pkObject)
{
    return NiTimeController::IsEqual(pkObject);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x00754E90 XB1.2.1 ? PC1.2 F0x0091A450 PC1.1 F0x0072A010 PC1.0 F0x0072A250 XB1.0 ?.
void NiPSysUpdateCtlr::LinkObject(NiStream& kStream)
{
    NiTimeController::LinkObject(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        return;
    }
}
