// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiTransformController.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendAccumTransformInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendTransformInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTransformData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTransformInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <math.h>

// INIT PC1.2.1 0x00A02260 XB1.2.1 ? PC1.2 0x00A0EB60 PC1.1 0x009DBBD0 PC1.0 0x009CA580 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3CA58 XB1.2.1 0x82A864A8 PC1.2 0x00BA7660 PC1.1 0x00B62010 PC1.0 0x00B48390 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiTransformController, NiSingleInterpController);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C3E50 XB1.2.1 0x8266F8B0 PC1.2 0x0095EF70 PC1.1 0x006FF7D0 PC1.0 0x006FFA10 XB1.0 ?.
NiTransformController::NiTransformController()
{
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiTransformController::CopyMembers(NiTransformController* dest,
    NiCloningProcess& cloning)
{
    NiSingleInterpController::CopyMembers(dest, cloning);
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006C3570 XB1.2.1 0x8266F290 PC1.2 0x0095E7B0 PC1.1 0x006FEF60 PC1.0 0x006FF110 XB1.0 ?.
NiInterpolator* NiTransformController::CreatePoseInterpolator(UInt16 usIndex)
{
    NiAVObject* pkTarget = static_cast<NiAVObject*>(m_pTarget);
    NiQuaternion kRotate;
    kRotate.FromRotation(pkTarget->GetRotate());
    NiQuatTransform kTransform(pkTarget->GetLocalTransform().m_Translate, kRotate,
        pkTarget->GetLocalTransform().m_fScale);
    return new NiTransformInterpolator(kTransform);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006C3AC0 XB1.2.1 0x8266F900 PC1.2 0x0095EC10 PC1.1 0x006FF460 PC1.0 0x006FF670 XB1.0 ?.
void NiTransformController::SynchronizePoseInterpolator(NiInterpolator* pkInterp, UInt16 usIndex)
{
    NiTransformInterpolator* pkTransformInterp;
    if (!pkInterp)
        pkTransformInterp = 0;
    else
    {
        bool isKind = pkInterp->IsKindOf(&NiTransformInterpolator::ms_RTTI);
        pkTransformInterp = isKind ?
            static_cast<NiTransformInterpolator*>(pkInterp) : 0;
    }
    NiAVObject* pkTarget = static_cast<NiAVObject*>(m_pTarget);
    NiQuaternion kRotate;
    kRotate.FromRotation(pkTarget->GetRotate());
    NiQuatTransform kTransform(pkTarget->GetLocalTransform().m_Translate, kRotate,
        pkTarget->GetLocalTransform().m_fScale);
    pkTransformInterp->SetPoseValue(kTransform);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C3B70 XB1.2.1 0x8266F9D0 PC1.2 0x0095ECC0 PC1.1 0x006FF520 PC1.0 0x006FF730 XB1.0 ?.
NiBlendInterpolator* NiTransformController::CreateBlendInterpolator(
    unsigned short usIndex, bool bManagerControlled, bool bAccumulateAnimations,
    float fWeightThreshold, unsigned char ucArraySize) const
{
    assert(usIndex == 0);
    if (bAccumulateAnimations)
    {
        return new NiBlendAccumTransformInterpolator(bManagerControlled, 
            fWeightThreshold, ucArraySize);
    }
    else
    {
        return new NiBlendTransformInterpolator(bManagerControlled, 
            fWeightThreshold, ucArraySize);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006C3C40 XB1.2.1 0x8266FA68 PC1.2 0x0095ED90 PC1.1 0x006FF5D0 PC1.0 0x006FF7E0 XB1.0 ?.
void NiTransformController::Update(NiTime fTime)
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
    NiQuatTransform kTransform;
    if (!m_spInterpolator->Update(m_fScaledTime, m_pTarget, kTransform))
        return;
    NiAVObject* pkTarget = static_cast<NiAVObject*>(m_pTarget);
    if (kTransform.IsTranslateValid())
        pkTarget->SetTranslate(kTransform.GetTranslate());
    if (kTransform.IsRotateValid())
        kTransform.GetRotate().ToRotation(pkTarget->m_kLocal.m_Rotate);
    if (kTransform.IsScaleValid())
        pkTarget->SetScale(kTransform.GetScale());
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006C3D80 XB1.2.1 ? PC1.2 F0x00970BA0 PC1.1 0x007746C0 PC1.0 0x006FF920 XB1.0 ?.
bool NiTransformController::InterpTargetIsCorrectType(NiObjectNET* pkTarget) const
{
    return NiAVObject::IsKindOf(&NiAVObject::ms_RTTI, pkTarget);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C3E80 XB1.2.1 0x8266FC38 PC1.2 0x0095EFA0 PC1.1 0x006FF820 PC1.0 0x006FFA50 XB1.0 ?.
NiObject* NiTransformController::CreateClone(NiCloningProcess& kCloning)
{
    NiTransformController* pkClone = new NiTransformController;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C3F00 XB1.2.1 0x8266FC98 PC1.2 0x0095F020 PC1.1 0x006FF8A0 PC1.0 0x006FFAD0 XB1.0 ?.
NiObject* NiTransformController::CreateObject()
{
    return new NiTransformController;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C3650 XB1.2.1 0x8266F350 PC1.2 0x0095E8A0 PC1.1 0x006FF040 PC1.0 0x006FF1E0 XB1.0 ?.
void NiTransformController::LoadBinary(NiStream& kStream)
{
    NiSingleInterpController::LoadBinary(kStream);

    // This code will replace the streaming code for NiKeyframeController.
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        kStream.ReadLinkID();   // m_spKeyframeData
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C3DB0 XB1.2.1 0x8266F398 PC1.2 0x0095EED0 PC1.1 0x006FF710 PC1.0 0x006FF950 XB1.0 ?.
void NiTransformController::LinkObject(NiStream& kStream)
{
    NiSingleInterpController::LinkObject(kStream);

    // This code will replace the streaming code for NiKeyframeController.
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        // link the shared data
        NiTransformData* pkKeyframeData = 
            (NiTransformData*) kStream.GetObjectFromLinkID();
        m_spInterpolator = new NiTransformInterpolator(pkKeyframeData);
        m_spInterpolator->Collapse();
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C3680 XB1.2.1 ? PC1.2 F0x00924B80 PC1.1 F0x007BBC80 PC1.0 0x006FF210 XB1.0 ?.
bool NiTransformController::RegisterStreamables(NiStream& kStream)
{
    return NiSingleInterpController::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EC5B0 XB1.2.1 ? PC1.2 F0x0097CC60 PC1.1 F0x007DE150 PC1.0 F0x006FF220 XB1.0 ?.
void NiTransformController::SaveBinary(NiStream& kStream)
{
    NiSingleInterpController::SaveBinary(kStream);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C3690 XB1.2.1 0x8266F260 PC1.2 0x0095E8E0 PC1.1 0x006FF070 PC1.0 0x006FF230 XB1.0 ?.
bool NiTransformController::IsEqual(NiObject* pkObject)
{
    if (!NiSingleInterpController::IsEqual(pkObject))
        return false;

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006C3F60 XB1.2.1 0x8266FD00 PC1.2 0x0095F080 PC1.1 0x006FF8F0 PC1.0 0x006FFB20 XB1.0 ?.
void NiTransformController::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiSingleInterpController::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiTransformController::ms_RTTI
        .GetName()));
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006CFE50 XB1.2.1 ? PC1.2 0x0095E890 PC1.1 0x006FF030 PC1.0 F0x007298E0 XB1.0 ?.
bool NiTransformController::InterpolatorIsCorrectType(
    NiInterpolator* pkInterpolator, UInt16 usIndex) const
{
    return pkInterpolator && pkInterpolator->IsTransformValueSupported();
}

// FUNCTION PC1.2.1 0x006C38F0 XB1.2.1 0x8266F698 PC1.2 0x0095EAC0 PC1.1 0x006FF2B0 PC1.0 0x006FF4C0 XB1.0 ?.

// FUNCTION PC1.2.1 ? XB1.2.1 ? PC1.2 F0x0095EF90 PC1.1 0x006FF800 PC1.0 F0x006FFA30 XB1.0 ? NiTransformController::`scalar deleting destructor'.

// FUNCTION PC1.2.1 F0x006C3A40 XB1.2.1 ? PC1.2 F0x006A7010 PC1.1 F0x006FF3F0 PC1.0 F0x006FF600 XB1.0 ?.
NiTransformController::~NiTransformController()
{
}
