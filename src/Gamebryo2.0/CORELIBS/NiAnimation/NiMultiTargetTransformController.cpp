// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiMultiTargetTransformController.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendTransformInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiMultiTargetTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTransformInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <math.h>
#include <string.h>

// INIT PC1.2.1 0x00A02E80 XB1.2.1 ? PC1.2 0x00A0F780 PC1.1 0x009DCC50 PC1.0 0x009CB600 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3CD7C XB1.2.1 0x82A864EC PC1.2 0x00BA7984 PC1.1 0x00B627FC PC1.0 0x00B48B94 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiMultiTargetTransformController, NiInterpController);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C5EE0 XB1.2.1 ? PC1.2 0x00960C80 PC1.1 0x00711680 PC1.0 0x007118D0 XB1.0 ?.
NiMultiTargetTransformController::NiMultiTargetTransformController(UInt16 usCount) : m_pkBlendInterps(NULL), m_ppkTargets(NULL),
    m_usNumInterps(0)
{
    AllocateStorage(usCount);
}

// Locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006CF940 XB1.2.1 0x82675968 PC1.2 0x0096A680 PC1.1 0x007291C0 PC1.0 0x00729420 XB1.0 ?.
NiMultiTargetTransformController::~NiMultiTargetTransformController()
{
#ifdef _DEBUG
    for (unsigned short us = 0; us < m_usNumInterps; us++)
    {
        // Ensure that we are the only object referencing each blend
        // interpolator before deleting the array.
        assert(m_pkBlendInterps[us].GetRefCount() == 1);
    }
#endif // _DEBUG

   delete[] m_pkBlendInterps;
   delete[] m_ppkTargets;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006CF9D0 XB1.2.1 0x826759E8 PC1.2 0x0096A710 PC1.1 0x00729240 PC1.0 0x007294A0 XB1.0 ?.
void NiMultiTargetTransformController::Update(NiTime fTime)
{
    if (!GetActive())
        return;
    float fInterpTime = GetManagerControlled() ? 0.0f : ComputeScaledTime(fTime);
    NiQuatTransform kTransform;
    for (int us = 0; us < m_usNumInterps; ++us)
    {
        if (!m_ppkTargets[us] || !m_ppkTargets[us]->GetSelectiveUpdate())
            continue;
        if (!m_pkBlendInterps[us].Update(fInterpTime, m_ppkTargets[us], kTransform))
            continue;
        if (kTransform.IsTranslateValid())
            m_ppkTargets[us]->SetTranslate(kTransform.GetTranslate());
        if (kTransform.IsRotateValid())
            kTransform.GetRotate().ToRotation(m_ppkTargets[us]->m_kLocal.m_Rotate);
        if (kTransform.IsScaleValid())
            m_ppkTargets[us]->SetScale(kTransform.GetScale());
        else if (GetForceScale())
            m_ppkTargets[us]->SetScale(1.0f);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CFB60 XB1.2.1 0x82675BF0 PC1.2 0x0096A8A0 PC1.1 0x007293C0 PC1.0 0x00729620 XB1.0 ?.
const char* NiMultiTargetTransformController::GetInterpolatorID(UInt16 usIndex)
{
    assert(usIndex < m_usNumInterps);
    return m_ppkTargets[usIndex]->GetName();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CFB80 XB1.2.1 0x82675C08 PC1.2 0x0096A8C0 PC1.1 0x007293E0 PC1.0 0x00729640 XB1.0 ?.
UInt16 NiMultiTargetTransformController::GetInterpolatorIndex(const char* pcID) const
{
    if (pcID == NULL)
    {
        return INVALID_INDEX;
    }

    for (unsigned short us = 0; us < m_usNumInterps; us++)
    {
        if (m_ppkTargets[us] != NULL && 
            strcmp(m_ppkTargets[us]->GetName(), pcID) == 0)
        {
            return us;
        }
    }

    return INVALID_INDEX;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006CFC20 XB1.2.1 0x82675C98 PC1.2 0x0096A960 PC1.1 0x00729480 PC1.0 0x007296E0 XB1.0 ?.
void NiMultiTargetTransformController::ResetTimeExtrema()
{
    if (GetManagerControlled())
    {
        // Do nothing if this controller is being controlled by a manager.
        return;
    }

    m_fLoKeyTime = NI_INFINITY;
    m_fHiKeyTime = -NI_INFINITY;

    for (unsigned short us = 0; us < m_usNumInterps; us++)
    {
        float fHi = -NI_INFINITY;
        float fLo = NI_INFINITY;
        m_pkBlendInterps[us].GetActiveTimeRange(fLo, fHi);

        if (fLo < m_fLoKeyTime)
        {
            m_fLoKeyTime = fLo;
        }
        if (fHi > m_fHiKeyTime)
        {
            m_fHiKeyTime = fHi;
        }
    }

    if (m_fLoKeyTime == NI_INFINITY && m_fHiKeyTime == -NI_INFINITY)
    {
        NiInterpController::ResetTimeExtrema();
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D0010 XB1.2.1 0x82675D90 PC1.2 0x0096AD50 PC1.1 0x00729810 PC1.0 0x00729A80 XB1.0 ?.
void NiMultiTargetTransformController::AllocateStorage(UInt16 usCount)
{
   m_usNumInterps = usCount;
   if (usCount == 0)
   {
       return;
   }

   m_pkBlendInterps = new NiBlendTransformInterpolator[usCount];
   for (unsigned short us = 0; us < usCount; us++)
   {
       // Increment the ref count here to prevent premature deletion.
        m_pkBlendInterps[us].IncRefCount();
   }

   m_ppkTargets = new NiAVObject*[usCount];
   memset(m_ppkTargets, 0, usCount * sizeof(NiAVObject*));
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006CFD00 XB1.2.1 0x82675F48 PC1.2 0x0096AA40 PC1.1 0x00729550 PC1.0 0x007297B0 XB1.0 ?.
NiInterpolator* NiMultiTargetTransformController::CreatePoseInterpolator(unsigned short usIndex)
{
    NiAVObject* pkTarget = m_ppkTargets[usIndex];
    NiQuaternion kRotate;
    kRotate.FromRotation(pkTarget->GetRotate());
    NiQuatTransform kTransform(pkTarget->GetLocalTransform().m_Translate, kRotate,
        pkTarget->GetLocalTransform().m_fScale);
    return new NiTransformInterpolator(kTransform);
}

// Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
void NiMultiTargetTransformController::SynchronizePoseInterpolator(
    NiInterpolator*, UInt16) {}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CFC00 XB1.2.1 0x826757C8 PC1.2 0x0096A940 PC1.1 0x00729460 PC1.0 0x007296C0 XB1.0 ?.
NiInterpolator* NiMultiTargetTransformController::GetInterpolator(UInt16 usIndex) const
{
    return &m_pkBlendInterps[usIndex];
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CFDE0 XB1.2.1 ? PC1.2 0x0096AB20 PC1.1 0x00729620 PC1.0 0x00729880 XB1.0 ?.
NiBlendInterpolator* NiMultiTargetTransformController::CreateBlendInterpolator(
    UInt16 usIndex, bool, bool, float, UInt8) const
{
    return &m_pkBlendInterps[usIndex];
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CFE00 XB1.2.1 0x826757E8 PC1.2 0x0096AB40 PC1.1 0x00729640 PC1.0 0x007298A0 XB1.0 ?.
void NiMultiTargetTransformController::GuaranteeTimeRange(float fStartTime, float fEndTime)
{
    for (unsigned short us = 0; us < m_usNumInterps; us++)
    {
        m_pkBlendInterps[us].GuaranteeTimeRange(fStartTime, fEndTime);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CFE50 XB1.2.1 0x8266F240 PC1.2 F0x0095E890 PC1.1 F0x006FF030 PC1.0 0x007298E0 XB1.0 ?.
bool NiMultiTargetTransformController::InterpolatorIsCorrectType(
    NiInterpolator* pkInterpolator, unsigned short usIndex) const
{
    return pkInterpolator->IsTransformValueSupported();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D02E0 XB1.2.1 0x82676290 PC1.2 0x0096B020 PC1.1 0x00729AC0 PC1.0 0x00729D00 XB1.0 ?.
NiObject* NiMultiTargetTransformController::CreateClone(NiCloningProcess& kCloning)
{
    NiMultiTargetTransformController* pkClone = new 
        NiMultiTargetTransformController;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D0170 XB1.2.1 0x82676010 PC1.2 0x0096AEB0 PC1.1 0x00729970 PC1.0 0x00729BB0 XB1.0 ?.
void NiMultiTargetTransformController::CopyMembers(NiMultiTargetTransformController* pkDest, NiCloningProcess& kCloning)
{
    NiInterpController::CopyMembers(pkDest, kCloning);

    pkDest->AllocateStorage(m_usNumInterps);
    for (UInt16 i = 0; i < m_usNumInterps; ++i)
        m_pkBlendInterps[i].CreateCloneInPlace(&pkDest->m_pkBlendInterps[i], kCloning);
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006D01D0 XB1.2.1 0x82676088 PC1.2 0x0096AF10 PC1.1 0x007299D0 PC1.0 0x00729C10 XB1.0 ?.
void NiMultiTargetTransformController::ProcessClone(NiCloningProcess& kCloning)
{
    NiTimeController::ProcessClone(kCloning);
    NiObject* pkClone;
    kCloning.m_pkCloneMap->GetAt(this, pkClone);
    NiMultiTargetTransformController* pkDest =
        static_cast<NiMultiTargetTransformController*>(pkClone);
    for (UInt16 us = 0; us < m_usNumInterps; ++us)
    {
        m_pkBlendInterps[us].ProcessClone(kCloning);
        if (m_ppkTargets[us])
        {
            pkDest->m_ppkTargets[us] = kCloning.m_pkCloneMap->GetAt(
                m_ppkTargets[us], pkClone) ?
                static_cast<NiAVObject*>(pkClone) : 0;
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D0370 XB1.2.1 0x82676378 PC1.2 0x0096B0B0 PC1.1 0x00729B40 PC1.0 0x00729D80 XB1.0 ?.
void NiMultiTargetTransformController::LoadBinary(NiStream& kStream)
{
    NiInterpController::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_usNumInterps);
    AllocateStorage(m_usNumInterps);
    
    for (unsigned short us = 0; us < m_usNumInterps; us++)
    {
        m_ppkTargets[us] = (NiAVObject*) kStream.ResolveLinkID();
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006CE1C0 XB1.2.1 0x82675880 PC1.2 0x0096AB90 PC1.1 F0x00727490 PC1.0 F0x007276E0 XB1.0 ?.
void NiMultiTargetTransformController::LinkObject(NiStream& kStream)
{
    NiInterpController::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CFE60 XB1.2.1 0x82675888 PC1.2 0x0096ABA0 PC1.1 0x00729680 PC1.0 0x007298F0 XB1.0 ?.
bool NiMultiTargetTransformController::RegisterStreamables(NiStream& kStream)
{
    return NiInterpController::RegisterStreamables(kStream);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D03E0 XB1.2.1 0x82676408 PC1.2 0x0096B120 PC1.1 0x00729BB0 PC1.0 0x00729DF0 XB1.0 ?.
void NiMultiTargetTransformController::SaveBinary(NiStream& kStream)
{
    NiInterpController::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_usNumInterps);
    
    for (unsigned short us = 0; us < m_usNumInterps; us++)
    {
        kStream.SaveLinkID(m_ppkTargets[us]);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CFE70 XB1.2.1 0x82675890 PC1.2 0x0096ABB0 PC1.1 0x00729690 PC1.0 0x00729900 XB1.0 ?.
bool NiMultiTargetTransformController::IsEqual(NiObject* pkObject)
{
    if (!NiInterpController::IsEqual(pkObject))
    {
        return false;
    }

    NiMultiTargetTransformController* pkDest =
        (NiMultiTargetTransformController*) pkObject;

    if (pkDest->m_usNumInterps != m_usNumInterps)
    {
        return false;
    }

    for (unsigned short us = 0; us < m_usNumInterps; us++)
    {
        if ((m_ppkTargets[us] && !pkDest->m_ppkTargets[us]) ||
            (!m_ppkTargets[us] && pkDest->m_ppkTargets[us]) ||
            (m_ppkTargets[us] && !pkDest->m_ppkTargets[us]->IsEqual(
                m_ppkTargets[us])))
        {
            return false;
        }
    }

    return true;
}

// Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
void NiMultiTargetTransformController::SetInterpolator(NiInterpolator*,
    UInt16) {}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006D0450 XB1.2.1 0x82676498 PC1.2 0x0096B190 PC1.1 0x00729C10 PC1.0 0x00729E50 XB1.0 ?.
void NiMultiTargetTransformController::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiInterpController::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiMultiTargetTransformController::ms_RTTI
        .GetName()));
    
    pkStrings->Add(NiGetViewerString("m_usNumInterps", m_usNumInterps));
}

// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006CFF00 XB1.2.1 0x82676148 PC1.2 0x0096AC40 PC1.1 0x00729720 PC1.0 0x00729990 XB1.0 ?.
void NiMultiTargetTransformController::ClearInterpolators()
{
    if (m_usNumInterps && m_pkBlendInterps)
    {
        delete[] m_pkBlendInterps;
        m_pkBlendInterps = new NiBlendTransformInterpolator[m_usNumInterps];
        for (UInt16 us = 0; us < m_usNumInterps; ++us)
            m_pkBlendInterps[us].IncRefCount();
        memset(m_ppkTargets, 0, m_usNumInterps * sizeof(NiAVObject*));
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CFB50 XB1.2.1 0x826757C0 PC1.2 0x0096A890 PC1.1 0x007293B0 PC1.0 0x00729610 XB1.0 ?.
UInt16 NiMultiTargetTransformController::GetInterpolatorCount() const
{
    return m_usNumInterps;
}

// Address not recovered.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x008B8350 XB1.2.1 ? PC1.2 F0x0097C950 PC1.1 F0x00729940 PC1.0 F0x007796E0 XB1.0 ?.
bool NiMultiTargetTransformController::TargetIsRequiredType() const
{
    return NiRTTI::IsKindOf(&NiAVObject::ms_RTTI, m_pTarget);
}

// FUNCTION PC1.2.1 0x006C5F60 XB1.2.1 0x82667780 PC1.2 0x00960D00 PC1.1 0x007116F0 PC1.0 0x00711940 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D0260 XB1.2.1 0x82676300 PC1.2 0x0096AFA0 PC1.1 0x00729A50 PC1.0 0x00729C90 XB1.0 ?.
NiObject* NiMultiTargetTransformController::CreateObject()
{
    return new NiMultiTargetTransformController;
}

// GetInterpolatorTargetIndex is defined and annotated in the header.
