// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiVisController.cpp).
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoolInterpController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoolInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiVisController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A03D20 XB1.2.1 ? PC1.2 0x00A10DA0 PC1.1 0x009DF9A0 PC1.0 0x009CE370 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3D80C XB1.2.1 0x82A86C8C PC1.2 0x00BA85F4 PC1.1 0x00B64370 PC1.0 0x00B4A6F8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiVisController, NiBoolInterpController);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiVisController::CopyMembers(NiVisController* pkDest, NiCloningProcess& kCloning)
{
    NiBoolInterpController::CopyMembers(pkDest, kCloning);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D4430 XB1.2.1 ? PC1.2 0x00970B50 PC1.1 0x00774670 PC1.0 0x00774910 XB1.0 ?.
void NiVisController::GetTargetBoolValue(bool& bValue)
{
    bValue = !((NiAVObject*) m_pTarget)->GetAppCulled();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D4470 XB1.2.1 0x8267B6E8 PC1.2 0x00970BD0 PC1.1 0x007746F0 PC1.0 0x00774990 XB1.0 ?.
void NiVisController::Update(NiTime fTime)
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
            ((NiAVObject*)m_pTarget)->SetAppCulled(!bValue);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D45A0 XB1.2.1 0x8267B830 PC1.2 0x00970D00 PC1.1 0x00774850 PC1.0 0x00774AE0 XB1.0 ?.
NiObject* NiVisController::CreateClone(NiCloningProcess& kCloning)
{
    NiVisController* pkClone = new NiVisController;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D4620 XB1.2.1 0x8267B890 PC1.2 0x00970D80 PC1.1 0x007748D0 PC1.0 0x00774B60 XB1.0 ?.
NiObject* NiVisController::CreateObject()
{
    return new NiVisController;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D44F0 XB1.2.1 0x8267B620 PC1.2 0x00970C50 PC1.1 0x00774770 PC1.0 0x00774A10 XB1.0 ?.
void NiVisController::LinkObject(NiStream& kStream)
{
    NiBoolInterpController::LinkObject(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        NiBoolData* pkBoolData = (NiBoolData*) kStream.GetObjectFromLinkID();
        m_spInterpolator = new NiBoolInterpolator(pkBoolData);
        m_spInterpolator->Collapse();
    }
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006D4680 XB1.2.1 0x8267B8F8 PC1.2 0x00970DE0 PC1.1 0x00774920 PC1.0 0x00774BB0 XB1.0 ?.
void NiVisController::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiBoolInterpController::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiVisController::ms_RTTI.GetName()));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006D2250 XB1.2.1 0x826771E0 PC1.2 0x00970B70 PC1.1 0x007436D0 PC1.0 0x00774930 XB1.0 ?.
void NiVisController::LoadBinary(NiStream& kStream)
{
    NiBoolInterpController::LoadBinary(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        kStream.ReadLinkID();   // m_spVisData
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006D2280 XB1.2.1 ? PC1.2 F0x00924B80 PC1.1 F0x00774690 PC1.0 F0x00774960 XB1.0 ?.
bool NiVisController::RegisterStreamables(NiStream& kStream)
{
    return NiBoolInterpController::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006D4450 XB1.2.1 ? PC1.2 F0x0097CC60 PC1.1 F0x007746A0 PC1.0 F0x00774970 XB1.0 ?.
void NiVisController::SaveBinary(NiStream& kStream)
{
    NiBoolInterpController::SaveBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006D4460 XB1.2.1 ? PC1.2 F0x0096CF10 PC1.1 F0x007746B0 PC1.0 F0x00774980 XB1.0 ?.
bool NiVisController::IsEqual(NiObject* pkObject)
{
    return NiBoolInterpController::IsEqual(pkObject);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006C3D80 XB1.2.1 ? PC1.2 0x00970BA0 PC1.1 F0x007746C0 PC1.0 F0x006FF920 XB1.0 ?.
bool NiVisController::InterpTargetIsCorrectType(NiObjectNET* pkTarget) const
{
    return ((pkTarget && pkTarget->IsKindOf(&NiAVObject::ms_RTTI)));
}

// FUNCTION PC1.2.1 F0x006C3A40 XB1.2.1 ? PC1.2 F0x006A7010 PC1.1 F0x006FF3F0 PC1.0 F0x006FF600 XB1.0 ?.
NiVisController::~NiVisController()
{
}
