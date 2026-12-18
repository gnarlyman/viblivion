// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTimeController.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <math.h>
#include <string.h>
#include <windows.h>

// INIT PC1.2.1 0x00A09D90 XB1.2.1 ? PC1.2 0x00A05DA0 PC1.1 0x009DC610 PC1.0 0x009CAFC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FC98 XB1.2.1 0x82A854C8 PC1.2 0x00BA4B98 PC1.1 0x00B62674 PC1.0 0x00B48A0C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiTimeController, NiObject);

// Cached scaled-time tuple shared by every controller, matching the target's
// single-entry optimization.
// GLOBAL PC1.2.1 0x00B27130 XB1.2.1 ? PC1.2 0x00B2DD50 PC1.1 0x00AE61DC PC1.0 0x00AD0BCC XB1.0 ?. Name src: inferred
NiTimeController::CycleType g_lastControllerCycle =
    NiTimeController::MAX_CYCLE_TYPES;
// GLOBAL PC1.2.1 0x00B3FC88 XB1.2.1 ? PC1.2 0x00BA4B88 PC1.1 0x00B62664 PC1.0 0x00B489FC XB1.0 ?. Name src: inferred
float g_lastControllerScaled;
// GLOBAL PC1.2.1 0x00B3FC8C XB1.2.1 ? PC1.2 0x00BA4B8C PC1.1 0x00000008 PC1.0 0x00000008 XB1.0 ?. Name src: inferred
float g_lastControllerTime;
// GLOBAL PC1.2.1 0x00B3FC90 XB1.2.1 ? PC1.2 0x00BA4B90 PC1.1 0x00000014 PC1.0 0x00000014 XB1.0 ?. Name src: inferred
float g_lastControllerLow;
// GLOBAL PC1.2.1 0x00B3FC94 XB1.2.1 ? PC1.2 0x00BA4B94 PC1.1 0x00000018 PC1.0 0x00000018 XB1.0 ?. Name src: inferred
float g_lastControllerHigh;
// DEST PC1.2.1 0x00A26AA0 XB1.2.1 ? PC1.2 0x00A27320 PC1.1 0x009FA820 PC1.0 0x009E91B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FCA0 XB1.2.1 ? PC1.2 0x00BA4BA0 PC1.1 0x00B6267C PC1.0 0x00B48A14 XB1.0 ?. Name src: OR PDB
NiFastCriticalSection NiTimeController::ms_kCachedValuesLock;

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00715990 XB1.2.1 0x826088D8 PC1.2 0x008E0F90 PC1.1 0x00724E50 PC1.0 0x007250B0 XB1.0 ?.
NiTimeController::NiTimeController()
{
    m_uFlags = 0;
    SetAnimType(APP_TIME);
    SetCycleType(CLAMP);
    SetActive(true);
    SetPlayBackwards(false);
    m_fFrequency = 1.0f;
    m_fPhase = 0.0f;
    m_fLoKeyTime = NI_INFINITY;
    m_fHiKeyTime = -NI_INFINITY;
    m_fStartTime = -NI_INFINITY;
    m_fLastTime = -NI_INFINITY;
    m_fWeightedLastTime = 0.0f;
    m_fScaledTime = -NI_INFINITY;
    m_kPreciseScaledTime = -NI_INFINITY;
    m_pTarget = NULL;
    m_spNext = 0;
    m_bComputeScaledTime = true;
    m_bForceUpdate = false;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00715A70 XB1.2.1 0x826089B0 PC1.2 0x008E1070 PC1.1 0x00724F30 PC1.0 0x00725190 XB1.0 ?.
NiTimeController::~NiTimeController()
{
    m_spNext = 0;
}

// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x00715B20 XB1.2.1 0x82608338 PC1.2 0x008E1120 PC1.1 0x00724FD0 PC1.0 0x00725230 XB1.0 ?.
UInt32 NiTimeController::ItemsInList() const
{
    UInt32 uiCount = 0;
    const NiTimeController* pkControl = this;
    while (pkControl)
    {
        ++uiCount;
        pkControl = pkControl->m_spNext;
    }
    return uiCount;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00715540 XB1.2.1 0x82608360 PC1.2 0x008E0B40 PC1.1 0x00724A20 PC1.0 0x00724C80 XB1.0 ?.
void NiTimeController::Start(NiTime fTime)
{
    SetActive(true);
    m_fLastTime = -NI_INFINITY;
    if (GetAnimType() == APP_INIT)
    {
        m_fStartTime = fTime;
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00715570 XB1.2.1 0x82608390 PC1.2 0x008E0B70 PC1.1 0x00724A50 PC1.0 0x00724CB0 XB1.0 ?.
void NiTimeController::Stop()
{
    SetActive(false);
    m_fLastTime = -NI_INFINITY;
    if (GetAnimType() == APP_INIT)
    {
        m_fStartTime = -NI_INFINITY;
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007155A0 XB1.2.1 0x826083C8 PC1.2 0x008E0BA0 PC1.1 0x00724A80 PC1.0 0x00724CE0 XB1.0 ?.
float NiTimeController::ComputeScaledTime(NiTime fTime)
{
    static CycleType seLastCycle = MAX_CYCLE_TYPES;
    static float sfLastHi;
    static float sfLastLo;
    static NiTime skLastTime;
    static bool sbLastBackwards = false;
    static float sfLastScaled;
    static NiTime skLastPreciseScaled;

    // If this is the first time Update is being called then we start
    // the animation at m_fPhase.  If the animation is APP_INIT, reset
    // the delta time to 0.
    if (m_fStartTime == -NI_INFINITY)
    {
        m_fStartTime = fTime;
    }

    if (m_fLastTime == -NI_INFINITY)
    {
        if (GetAnimType() == APP_INIT)
        {
            m_fWeightedLastTime = 0.0f;
        }
        else
        {
            m_fWeightedLastTime = NiTimeMul(fTime, (double)m_fFrequency);
        }
    }
    else
    {
        // Calculate time since last update
        double dDeltaTime = NiTimeDiff(fTime, m_fLastTime);
        m_fWeightedLastTime += dDeltaTime * (double)m_fFrequency;
    }

    // Scale time linearly by frequency and phase values
    // specified by the application.
    //
    // time' = freq * time + phase
    //
    NiTime kUnboundedScaled = m_fWeightedLastTime + m_fPhase;

    m_fLastTime = fTime;
    CycleType eCycle = GetCycleType();
    bool bBackwards = GetPlayBackwards();

    ms_kCachedValuesLock.Lock();
    if (sfLastHi == m_fHiKeyTime && sfLastLo == m_fLoKeyTime &&
        skLastTime == kUnboundedScaled && seLastCycle == eCycle &&
        sbLastBackwards == bBackwards)
    {
        m_kPreciseScaledTime = skLastPreciseScaled;
        float fReturn = sfLastScaled;
        ms_kCachedValuesLock.Unlock();
        return fReturn;
    }

    sfLastHi = m_fHiKeyTime;
    sfLastLo = m_fLoKeyTime;
    skLastTime = kUnboundedScaled;
    seLastCycle = eCycle;
    sbLastBackwards = bBackwards;

    NiTime kPrecise = kUnboundedScaled;
    if (m_fHiKeyTime == -NI_INFINITY || m_fLoKeyTime == NI_INFINITY)
    {
        // Avoiding overflow from span computation -
        // do nothing, conditions below will handle clamping.
    }
    else switch (eCycle) // Switch on m_CycleType
    {
        case LOOP:
        {
            double dSpan = (double)m_fHiKeyTime - (double)m_fLoKeyTime;
            if (dSpan > 0.0)
            {
                double dWrapped = NiTimeWrapPos(kUnboundedScaled - m_fLoKeyTime, dSpan) + (double)m_fLoKeyTime;
                kPrecise = NiTime(dWrapped);
            }
            else if (dSpan < 0.0)
            {
                double dWrapped = fmod(NiTimeToDouble(kUnboundedScaled - m_fLoKeyTime), dSpan) + (double)m_fLoKeyTime;
                if (dWrapped < (double)m_fLoKeyTime)
                    dWrapped += dSpan;
                kPrecise = NiTime(dWrapped);
            }
            else
            {
                kPrecise = NiTime(m_fLoKeyTime);
            }

            break;
        }
        case REVERSE:
        {
            double dSpan = (double)m_fHiKeyTime - (double)m_fLoKeyTime;
            if (dSpan > 0.0)
            {
                double dDoubleSpan = 2.0 * dSpan;
                double dTimeFract = NiTimeWrapPos(kUnboundedScaled, dDoubleSpan);
                if (dTimeFract > dSpan)
                    kPrecise = NiTime(dDoubleSpan - dTimeFract + (double)m_fLoKeyTime);
                else
                    kPrecise = NiTime(dTimeFract + (double)m_fLoKeyTime);
            }
            else
            {
                kPrecise = NiTime(m_fLoKeyTime);
            }

            break;
        }
        case CLAMP:
        {
            // Clamp - do nothing, conditions below will handle clamping.
            break;
        }
        default:
            // perhaps some better error protection, like an assert() here?
            break;
    }

    if (kPrecise > m_fHiKeyTime)
        kPrecise = NiTime(m_fHiKeyTime);
    else if (kPrecise < m_fLoKeyTime)
        kPrecise = NiTime(m_fLoKeyTime);

    if (GetPlayBackwards())
    {
        kPrecise = NiTime((double)m_fHiKeyTime - (NiTimeToDouble(kPrecise) - (double)m_fLoKeyTime));
    }

    float fScaledTime = NiTimeToFloat(kPrecise);
    m_kPreciseScaledTime = kPrecise;
    skLastPreciseScaled = kPrecise;
    sfLastScaled = fScaledTime;
    ms_kCachedValuesLock.Unlock();

    return fScaledTime;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiGeometry::IsKindOf; +&; +::ms_RTTI).
// FUNCTION PC1.2.1 0x00715CE0 XB1.2.1 0x82608C70 PC1.2 0x008E12E0 PC1.1 0x00725150 PC1.0 0x007253B0 XB1.0 ?.
void NiTimeController::SetTarget(NiObjectNET* pkTarget)
{
    if (m_pTarget == pkTarget)
        return;

    // Increment ref count to insure that "this" is not deleted when it is 
    // detached from m_pTarget.
    IncRefCount();

    // remove from old list
    if (m_pTarget)
    {
        if (m_pTarget->GetControllers())
            m_pTarget->RemoveController(this);
    }

    m_pTarget = pkTarget;

    // add to new list
    if (m_pTarget)
    {
        assert(TargetIsRequiredType());

        // add controller to list only if it is not already in list
        NiTimeController* pkControl = m_pTarget->GetControllers();
        while (pkControl)
        {
            if (pkControl == this)
                return;
            pkControl = pkControl->GetNext();
        }

        m_pTarget->PrependController(this);

        // If we are modifying geometry data, we should set its consistency flags
        // flags.
        if (IsVertexController())
        {
            assert(NiGeometry::IsKindOf(&NiGeometry::ms_RTTI, m_pTarget));
            NiGeometry* pkGeometry = (NiGeometry*) m_pTarget;
            pkGeometry->GetModelData()->SetConsistency(
                NiGeometryData::VOLATILE);
        }

    }

    DecRefCount();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00715D80 XB1.2.1 0x826085F0 PC1.2 0x008E1380 PC1.1 0x007251F0 PC1.0 0x00725450 XB1.0 ?.
void NiTimeController::CopyMembers(NiTimeController* pkDest, NiCloningProcess& kCloning)
{
    NiObject::CopyMembers(pkDest, kCloning);

    pkDest->m_uFlags = m_uFlags;
    pkDest->m_fFrequency = m_fFrequency;
    pkDest->m_fPhase = m_fPhase;
    pkDest->m_fLoKeyTime = m_fLoKeyTime;
    pkDest->m_fHiKeyTime = m_fHiKeyTime;
    pkDest->m_fStartTime = m_fStartTime;
    pkDest->m_fLastTime = m_fLastTime;
    pkDest->m_fWeightedLastTime = m_fWeightedLastTime;
    pkDest->m_kPreciseScaledTime = m_kPreciseScaledTime;

    if (m_pTarget)
    {
        NiObject* pkClone;
        bool bCloned = kCloning.m_pkCloneMap->GetAt(m_pTarget, pkClone);
        if (bCloned && m_pTarget->GetRTTI() == pkClone->GetRTTI())
            pkDest->m_pTarget = (NiObjectNET*)pkClone;
        else
            pkDest->m_pTarget = NULL;
    }

    if (m_spNext != NULL)
    {
        pkDest->m_spNext = (NiTimeController*)m_spNext->CreateClone(
            kCloning);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00715E40 XB1.2.1 0x826086F8 PC1.2 0x008E1440 PC1.1 0x007252D0 PC1.0 0x00725530 XB1.0 ?.
void NiTimeController::ProcessClone(NiCloningProcess& kCloning)
{
    NiObject::ProcessClone(kCloning);

    if (m_spNext)
    {
        m_spNext->ProcessClone(kCloning);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00715F40 XB1.2.1 0x82608E30 PC1.2 0x008E1540 PC1.1 0x007253C0 PC1.0 0x00725620 XB1.0 ?.
void NiTimeController::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);

    kStream.ReadLinkID();

    NiStreamLoadBinary(kStream, m_uFlags);
    NiStreamLoadBinary(kStream, m_fFrequency);
    NiStreamLoadBinary(kStream, m_fPhase);
    NiStreamLoadBinary(kStream, m_fLoKeyTime);
    NiStreamLoadBinary(kStream, m_fHiKeyTime);
    kStream.ReadLinkID();

    if (kStream.GetFileVersion() < 0x0A000101)
    {
        unsigned short usFlags = m_uFlags;
        m_uFlags <<= 1;
        m_uFlags &= ~0x001f;
        usFlags &= 0x000f;
        m_uFlags |= usFlags;
    }

    if (kStream.GetFileVersion() < 0x0A000103)
    {
        kStream.SetLastNiTimeControllerFlags(m_uFlags);
        m_uFlags &= 0x001Fu;
    }
    if (kStream.GetFileVersion() < 0x0A01006D)
        m_uFlags &= ~0x0020u;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiGeometry::IsKindOf; +&; +::ms_RTTI).
// FUNCTION PC1.2.1 0x00715E70 XB1.2.1 0x82608D88 PC1.2 0x008E1470 PC1.1 0x007252F0 PC1.0 0x00725550 XB1.0 ?.
void NiTimeController::LinkObject(NiStream& kStream)
{
    m_spNext = (NiTimeController*) kStream.GetObjectFromLinkID();
    
    m_pTarget = (NiObjectNET*) kStream.GetObjectFromLinkID();

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 0, 1, 16))
    {
        // If we are modifying geometry data, we should set its consistency 
        // flags
        if (IsVertexController() && m_pTarget)
        {
            assert(NiGeometry::IsKindOf(&NiGeometry::ms_RTTI, m_pTarget));
            NiGeometry* pkGeometry = (NiGeometry*) m_pTarget;
            pkGeometry->GetModelData()->SetConsistency(
                NiGeometryData::VOLATILE);
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00715F10 XB1.2.1 0x82608750 PC1.2 0x008E1510 PC1.1 0x00725390 PC1.0 0x007255F0 XB1.0 ?.
bool NiTimeController::RegisterStreamables(NiStream& kStream)
{
    if (!NiObject::RegisterStreamables(kStream))
        return false;

    if (m_spNext)
        m_spNext->RegisterStreamables(kStream);

    // The m_pkTarget member must not register itself since that object has
    // already made the call earlier (the reason 'this' is registering
    // itself).

    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00716050 XB1.2.1 0x82608F90 PC1.2 0x008E1650 PC1.1 0x007254D0 PC1.0 0x00725730 XB1.0 ?.
void NiTimeController::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);
    
    // Ensure we save LinkID only for streamable NiTimeControllers
    NiTimeController* pkController = m_spNext;
    while (pkController && !pkController->IsStreamable())
        pkController = pkController->GetNext();
    kStream.SaveLinkID(pkController);
    
    NiStreamSaveBinary(kStream, m_uFlags);
    NiStreamSaveBinary(kStream, m_fFrequency);
    NiStreamSaveBinary(kStream, m_fPhase);
    NiStreamSaveBinary(kStream, m_fLoKeyTime);
    NiStreamSaveBinary(kStream, m_fHiKeyTime);
    kStream.SaveLinkID(m_pTarget);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00715820 XB1.2.1 0x82608268 PC1.2 0x008E0E20 PC1.1 0x00724CF0 PC1.0 0x00724F50 XB1.0 ?.
bool NiTimeController::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
        return false;

    // assert:  pVoid is NiTimeController-derived
    NiTimeController* pkControl = (NiTimeController*) pkObject;

    if (m_uFlags != pkControl->m_uFlags ||
        m_fFrequency != pkControl->m_fFrequency ||
        m_fPhase != pkControl->m_fPhase ||
        m_fLoKeyTime != pkControl->m_fLoKeyTime  ||
        m_fHiKeyTime != pkControl->m_fHiKeyTime)
    {
        return false;
    }

    if ((m_pTarget && !pkControl->m_pTarget) ||
       (!m_pTarget && pkControl->m_pTarget))
    {
        return false;
    }

    // do not call IsEqual on m_pkTarget. Since this routine was called
    // from m_pkTarget's IsEqual routine we'll just cause an infinite
    // recursive loop.

    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C36B0 XB1.2.1 0x826494B0 PC1.2 0x00914EE0 PC1.1 0x006FF090 PC1.0 0x006FF2A0 XB1.0 ?.
bool NiTimeController::DontDoUpdate(NiTime fTime)
{
    if (!GetActive() || (m_fLastTime == fTime && !m_bForceUpdate))
        return true;

    if (m_bComputeScaledTime)
    {
        NiTime kPrevPrecise = m_kPreciseScaledTime;
        float fScaledTime = ComputeScaledTime(fTime);
        if (m_fScaledTime == fScaledTime && m_kPreciseScaledTime == kPrevPrecise && !m_bForceUpdate)
            return true;

        m_fScaledTime = fScaledTime;
    }

    m_bForceUpdate = false;
    return false;
}

// Name src: EXE. Args src: OR PDB. Body src: Gamebryo 1.2.2.6 (m_RTTI -> ms_RTTI).
// FUNCTION PC1.2.1 0x00716140 XB1.2.1 0x826090D8 PC1.2 0x008E1740 PC1.1 0x007255B0 PC1.0 0x00725810 XB1.0 ?.
void NiTimeController::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    pkStrings->Add(NiGetViewerString(NiTimeController::ms_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("m_fFrequency", m_fFrequency));
    pkStrings->Add(NiGetViewerString("m_fPhase", m_fPhase));
    pkStrings->Add(NiGetViewerString("m_fLoKeyTime", m_fLoKeyTime));
    pkStrings->Add(NiGetViewerString("m_fHiKeyTime", m_fHiKeyTime));
    pkStrings->Add(NiGetViewerString("m_fStartTime", m_fStartTime));
    pkStrings->Add(NiGetViewerString("m_fLastTime", m_fLastTime));
    pkStrings->Add(NiGetViewerString("m_pTarget", m_pTarget));
    pkStrings->Add(GetViewerString("anim type", GetAnimType()));
    pkStrings->Add(GetViewerString("cycle type", GetCycleType()));
    pkStrings->Add(NiGetViewerString("Active", GetActive())); 
    pkStrings->Add(NiGetViewerString("Play Backwards", GetPlayBackwards()));
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007158A0 XB1.2.1 0x826087C0 PC1.2 0x008E0EA0 PC1.1 0x00724D70 PC1.0 0x00724FD0 XB1.0 ?.
char* NiTimeController::GetViewerString(const char* pcPrefix, AnimType eType)
{
    UInt32 length = strlen(pcPrefix) + 12;
    char* pcString = new char[length];

    switch (eType)
    {
    case APP_TIME:
        NiSprintf(pcString, length, "%s = APP_TIME", pcPrefix);
        break;
    case APP_INIT:
        NiSprintf(pcString, length, "%s = APP_INIT", pcPrefix);
        break;
    }

    return pcString;
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00715910 XB1.2.1 0x82608840 PC1.2 0x008E0F10 PC1.1 0x00724DD0 PC1.0 0x00725030 XB1.0 ?.
char* NiTimeController::GetViewerString(const char* pcPrefix, CycleType eType)
{
    UInt32 length = strlen(pcPrefix) + 11;
    char* pcString = new char[length];

    switch (eType)
    {
    case LOOP:
        NiSprintf(pcString, length, "%s = LOOP", pcPrefix);
        break;
    case REVERSE:
        NiSprintf(pcString, length, "%s = REVERSE", pcPrefix);
        break;
    case CLAMP:
        NiSprintf(pcString, length, "%s = CLAMP", pcPrefix);
        break;
    }

    return pcString;
}

// FUNCTION PC1.2.1 0x006E0470 XB1.2.1 0x826507B0 PC1.2 0x00919160 PC1.1 0x007800A0 PC1.0 0x00780260 XB1.0 ?.

// Name & args & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00715B40 XB1.2.1 0x82608A58 PC1.2 0x008E1140 PC1.1 0x00724FE0 PC1.0 0x00725240 XB1.0 ?.
void NiTimeController::StartAnimations(NiObjectNET* pkObj)
{
    // Recurse down the scene graph calling start on all NiTimeController
    // derived classes.

    NiTimeController* pkControl = pkObj->GetControllers();
    for (/**/; pkControl; pkControl = pkControl->GetNext())
    {
        pkControl->Start(-NI_INFINITY);
    }

    if (NiAVObject::IsKindOf(&NiAVObject::ms_RTTI, pkObj))
    {
        NiAVObject* pkAVObj = (NiAVObject*) pkObj;

        // recurse on properties
        NiTListIterator kPos = pkAVObj->GetPropertyList().GetHeadPos();
        while (kPos)
        {
            NiProperty* pkProperty = pkAVObj->GetPropertyList().GetNext(kPos);
            if (pkProperty && pkProperty->GetControllers())
                StartAnimations(pkProperty);
        }
    }

    if (pkObj->IsNode())
    {
        NiNode* pkNode = (NiNode*) pkObj;

        // recurse on children
        for (unsigned int i = 0; i < pkNode->GetArrayCount(); i++)
        {
            NiAVObject* pkChild;

            pkChild = pkNode->GetAt(i);
            if (pkChild)
                StartAnimations(pkChild);
        }
    }
}

// Name & args & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00715C10 XB1.2.1 0x82608B60 PC1.2 0x008E1210 PC1.1 0x00725090 PC1.0 0x007252F0 XB1.0 ?.
void NiTimeController::StartAnimations(NiObjectNET* pkObj, NiTime fTime)
{
    // Recurse down the scene graph calling start on all NiTimeController
    // derived classes with the specified time.

    NiTimeController* pkControl = pkObj->GetControllers();
    for (/**/; pkControl; pkControl = pkControl->GetNext())
    {
        pkControl->Start(fTime);
    }

    if (NiAVObject::IsKindOf(&NiAVObject::ms_RTTI, pkObj))
    {
        NiAVObject* pkAVObj = (NiAVObject*) pkObj;

        // recurse on properties
        NiTListIterator kPos = pkAVObj->GetPropertyList().GetHeadPos();
        while (kPos)
        {
            NiProperty* pProperty = pkAVObj->GetPropertyList().GetNext(kPos);
            if (pProperty && pProperty->GetControllers())
                StartAnimations(pProperty, fTime);
        }
    }

    if (pkObj->IsNode())
    {
        NiNode* pkNode;
        unsigned int i;
            
        pkNode = (NiNode*) pkObj;

        // recurse on children
        for (i = 0; i < pkNode->GetArrayCount(); i++)
        {
            NiAVObject* pkChild;

            pkChild = pkNode->GetAt(i);
            if (pkChild)
                StartAnimations(pkChild, fTime);
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void NiTimeController::OnPreDisplay(void)
{
}
