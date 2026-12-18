// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiAlphaController.cpp).
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAlphaController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatInterpController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A03480 XB1.2.1 ? PC1.2 0x00A0FD80 PC1.1 0x009DD8C0 PC1.0 0x009CC270 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3CF1C XB1.2.1 0x82A86504 PC1.2 0x00BA7B24 PC1.1 0x00B630A8 PC1.0 0x00B49428 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiAlphaController, NiFloatInterpController);

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D2290 XB1.2.1 ? PC1.2 F0x0097B020 PC1.1 F0x00743700 PC1.0 0x00743860 XB1.0 ?.
bool NiAlphaController::InterpTargetIsCorrectType(NiObjectNET* pkTarget) const
{
    if (pkTarget && pkTarget->IsKindOf(&NiMaterialProperty::ms_RTTI))
        return true;
    return false;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiAlphaController::CopyMembers(NiAlphaController* pkDest, NiCloningProcess& kCloning)
{
    NiFloatInterpController::CopyMembers(pkDest, kCloning);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D2240 XB1.2.1 0x826771D0 PC1.2 0x0096CF00 PC1.1 0x007436B0 PC1.0 0x00743840 XB1.0 ?.
void NiAlphaController::GetTargetFloatValue(float& fValue)
{
    fValue = ((NiMaterialProperty*) m_pTarget)->GetAlpha();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D22C0 XB1.2.1 0x826772C8 PC1.2 0x0096CF20 PC1.1 0x00743730 PC1.0 0x00743890 XB1.0 ?.
void NiAlphaController::Update(NiTime fTime)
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
            ((NiMaterialProperty*)m_pTarget)->SetAlpha(fValue);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D2350 XB1.2.1 0x826773B0 PC1.2 0x0096D050 PC1.1 0x00743880 PC1.0 0x00743A00 XB1.0 ?.
NiObject* NiAlphaController::CreateClone(NiCloningProcess& kCloning)
{
    NiAlphaController* pkClone = new NiAlphaController;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D2280 XB1.2.1 0x8265C148 PC1.2 F0x00924B80 PC1.1 0x00774690 PC1.0 0x00774960 XB1.0 ?.
bool NiAlphaController::RegisterStreamables(NiStream& kStream)
{
    return NiFloatInterpController::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D4450 XB1.2.1 0x82688F00 PC1.2 F0x0097CC60 PC1.1 0x007746A0 PC1.0 0x00774970 XB1.0 ?.
void NiAlphaController::SaveBinary(NiStream& kStream)
{
    NiFloatInterpController::SaveBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D4460 XB1.2.1 0x8267B600 PC1.2 0x0096CF10 PC1.1 0x007746B0 PC1.0 0x00774980 XB1.0 ?.
bool NiAlphaController::IsEqual(NiObject* pkObject)
{
    return NiFloatInterpController::IsEqual(pkObject);
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006D2430 XB1.2.1 0x82677478 PC1.2 0x0096D130 PC1.1 0x00743950 PC1.0 0x00743AD0 XB1.0 ?.
void NiAlphaController::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiFloatInterpController::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiAlphaController::ms_RTTI.GetName()));
}

// FUNCTION PC1.2.1 0x006EC1B0 XB1.2.1 0x8267B7E0 PC1.2 0x00987430 PC1.1 F0x00727700 PC1.0 F0x00727950 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D23D0 XB1.2.1 0x82677410 PC1.2 0x0096D0D0 PC1.1 0x00743900 PC1.0 0x00743A80 XB1.0 ?.
NiObject* NiAlphaController::CreateObject()
{
    return new NiAlphaController;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D2250 XB1.2.1 ? PC1.2 F0x00970B70 PC1.1 F0x007436D0 PC1.0 F0x00774930 XB1.0 ?.
void NiAlphaController::LoadBinary(NiStream& kStream)
{
    NiFloatInterpController::LoadBinary(kStream);
    
    // This code will replace the streaming code for NiFloatController.
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        kStream.ReadLinkID();   // m_spFloatData
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E3250 XB1.2.1 ? PC1.2 0x0096CFA0 PC1.1 F0x007770C0 PC1.0 F0x00777350 XB1.0 ?.
void NiAlphaController::LinkObject(NiStream& kStream)
{
    NiFloatInterpController::LinkObject(kStream);
    
    // This code will replace the streaming code for NiFloatController.
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        NiFloatData* pkFloatData = (NiFloatData*) 
            kStream.GetObjectFromLinkID(); 

        m_spInterpolator = new NiFloatInterpolator(
            pkFloatData);
        m_spInterpolator->Collapse();
    }
}
