// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiLightDimmerController.cpp).
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatInterpController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiLightDimmerController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A05B20 XB1.2.1 ? PC1.2 0x00A12BA0 PC1.1 0x009E17A0 PC1.0 0x009D0170 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3DFA4 XB1.2.1 0x82A86D44 PC1.2 0x00BA8D8C PC1.1 0x00B64B40 PC1.0 0x00B4AEC8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiLightDimmerController, NiFloatInterpController);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiLightDimmerController::CopyMembers(NiLightDimmerController* pkDest, NiCloningProcess& kCloning)
{
    NiFloatInterpController::CopyMembers(pkDest, kCloning);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006E07A0 XB1.2.1 0x82688F88 PC1.2 0x0097CCC0 PC1.1 0x007803A0 PC1.0 0x00780590 XB1.0 ?.
void NiLightDimmerController::Update(NiTime fTime)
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

            if (m_pTarget)
            {
                NiLight* pLight = (NiLight*)NiLight::DynamicCast(&NiLight::ms_RTTI, m_pTarget);
                pLight->SetDimmer(fValue);
            }
        }
    }
    
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (m_pkTarget -> m_pTarget; m_pkTarget -> m_pTarget).
// FUNCTION PC1.2.1 0x006E0740 XB1.2.1 0x82688F38 PC1.2 0x0097CC30 PC1.1 0x00780340 PC1.0 0x00780500 XB1.0 ?.
void NiLightDimmerController::GetTargetFloatValue(float& fValue)
{
    if (m_pTarget)
    {
        NiLight* pLight = NiSmartPointerCast(NiLight, m_pTarget);
        fValue = pLight->GetDimmer();
    }
        
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006E0870 XB1.2.1 0x826890D0 PC1.2 0x0097CD90 PC1.1 0x00780470 PC1.0 0x00780660 XB1.0 ?.
NiObject* NiLightDimmerController::CreateClone(NiCloningProcess& kCloning)
{
    NiLightDimmerController* pkCtrl = new NiLightDimmerController;
    CopyMembers(pkCtrl, kCloning);
    return pkCtrl;
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006E0760 XB1.2.1 0x82688EF0 PC1.2 0x0097CC50 PC1.1 0x00780360 PC1.0 0x00780520 XB1.0 ?.
void NiLightDimmerController::LoadBinary(NiStream& kStream)
{
    NiFloatInterpController::LoadBinary(kStream);  
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006E0780 XB1.2.1 0x82688F08 PC1.2 0x0097CC70 PC1.1 0x00780380 PC1.0 0x00780540 XB1.0 ?.
bool NiLightDimmerController::IsEqual(NiObject* pkObject)
{
    if (!NiFloatInterpController::IsEqual(pkObject))
        return false;

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006E0950 XB1.2.1 0x82689198 PC1.2 0x0097CE70 PC1.1 F0x00780540 PC1.0 F0x00780730 XB1.0 ?.
void NiLightDimmerController::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiFloatInterpController::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(
        NiLightDimmerController::ms_RTTI.GetName()));
}

// FUNCTION PC1.2.1 0x006E0840 XB1.2.1 0x82689070 PC1.2 0x0097CD60 PC1.1 0x00780450 PC1.0 0x00780640 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006E08F0 XB1.2.1 0x82689130 PC1.2 0x0097CE10 PC1.1 0x007804F0 PC1.0 0x007806E0 XB1.0 ?.
NiObject* NiLightDimmerController::CreateObject()
{
    return new NiLightDimmerController;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x006E0A50 XB1.2.1 ? PC1.2 0x0097CC90 PC1.1 F0x00780630 PC1.0 0x00780560 XB1.0 ?.
bool NiLightDimmerController::InterpTargetIsCorrectType(NiObjectNET* pkTarget) const
{
    return ((pkTarget && pkTarget->IsKindOf(&NiLight::ms_RTTI)));
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x006D6C20 XB1.2.1 ? PC1.2 F0x0097CF40 PC1.1 F0x00776D10 PC1.0 F0x00776FA0 XB1.0 ?.
bool NiLightDimmerController::RegisterStreamables(NiStream& kStream)
{
    if (!NiFloatInterpController::RegisterStreamables(kStream))
        return false;

    return true;
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x006D4450 XB1.2.1 ? PC1.2 0x0097CC60 PC1.1 F0x007746A0 PC1.0 F0x00774970 XB1.0 ?.
void NiLightDimmerController::SaveBinary(NiStream& kStream)
{
    NiFloatInterpController::SaveBinary(kStream);

}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006E0770 XB1.2.1 ? PC1.2 F0x0097ECB0 PC1.1 0x00780370 PC1.0 0x00780530 XB1.0 ?.
void NiLightDimmerController::LinkObject(NiStream& kStream)
{
    NiFloatInterpController::LinkObject(kStream);
}
