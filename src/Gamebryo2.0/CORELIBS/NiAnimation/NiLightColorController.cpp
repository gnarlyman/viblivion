// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiLightColorController.cpp).
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiLightColorController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPoint3InterpController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPoint3Interpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPosData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A05CA0 XB1.2.1 ? PC1.2 0x00A12D20 PC1.1 0x009E1920 PC1.0 0x009D02F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3E00C XB1.2.1 0x82A86D4C PC1.2 0x00BA8DF4 PC1.1 0x00B64BA0 PC1.0 0x00B4AF28 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiLightColorController, NiPoint3InterpController);

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006E0A50 XB1.2.1 ? PC1.2 F0x0097CC90 PC1.1 0x00780630 PC1.0 F0x00780560 XB1.0 ?.
bool NiLightColorController::InterpTargetIsCorrectType(NiObjectNET* pkTarget) const
{
    return (NiLight::IsKindOf(&NiLight::ms_RTTI, pkTarget));
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (-NiDynamicCast; +*)NiLight::DynamicCast(&NiLight::ms_RTTI).
// FUNCTION PC1.2.1 0x006E0A80 XB1.2.1 0x82689308 PC1.2 0x0097CF90 PC1.1 0x00780660 PC1.0 0x00780820 XB1.0 ?.
void NiLightColorController::Update(NiTime fTime)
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
        NiPoint3 kValue;
        if (m_spInterpolator->Update(m_fScaledTime, m_pTarget, kValue))
        {
            NiColor kColor(kValue.x, kValue.y, kValue.z);

            if (kColor.r < 0.0f)
                kColor.r = 0.0f;
            else if (kColor.r > 1.0f)
                kColor.r = 1.0f;

            if (kColor.g < 0.0f)
                kColor.g = 0.0f;
            else if (kColor.g > 1.0f)
                kColor.g = 1.0f;

            if (kColor.b < 0.0f)
                kColor.b = 0.0f;
            else if (kColor.b > 1.0f)
                kColor.b = 1.0f;

            if (m_pTarget)
            {
                NiLight* pLight = (NiLight*)NiLight::DynamicCast(&NiLight::ms_RTTI, m_pTarget);

                if (GetAmbient())
                {
                    pLight->SetAmbientColor(kColor);
                    pLight->SetDiffuseColor(NiColor::BLACK);
                    pLight->SetSpecularColor(NiColor::BLACK);
                }
                else
                {
                    pLight->SetAmbientColor(NiColor::BLACK);
                    pLight->SetDiffuseColor(kColor);
                    pLight->SetSpecularColor(kColor);
                }
            }
        }
    }
    
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E09A0 XB1.2.1 ? PC1.2 0x0097CEC0 PC1.1 0x00780590 PC1.0 0x00780780 XB1.0 ?.
void NiLightColorController::GetTargetPoint3Value(NiPoint3& kValue)
{
    if (m_pTarget)
    {
        NiLight* pLight = NiSmartPointerCast(NiLight, m_pTarget);

        NiColor kColor;
        if (GetAmbient())
        {
            kColor = pLight->GetAmbientColor();
        }
        else
        {
            kColor = pLight->GetDiffuseColor();
        }
        kValue.x = kColor.r;
        kValue.y = kColor.g;
        kValue.z = kColor.b;
    }
}

// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E0A00 XB1.2.1 0x82689270 PC1.2 0x0097CF20 PC1.1 0x007805E0 PC1.0 0x007807D0 XB1.0 ?.
const char* NiLightColorController::GetCtlrID()
{
    if (GetAmbient())
        return "Ambient";
    else
        return "Diffuse";
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E0D90 XB1.2.1 0x82689698 PC1.2 0x0097D2A0 PC1.1 0x00780A70 PC1.0 0x00780C30 XB1.0 ?.
NiObject* NiLightColorController::CreateClone(NiCloningProcess& kCloning)
{
    NiLightColorController* pkCtrl = new NiLightColorController;
    CopyMembers(pkCtrl, kCloning);
    return pkCtrl;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiLightColorController::CopyMembers(NiLightColorController* dest,
    NiCloningProcess& cloning)
{
    NiPoint3InterpController::CopyMembers(dest, cloning);
    dest->m_uFlags = m_uFlags;
    
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006E0CF0 XB1.2.1 0x82689778 PC1.2 0x0097D200 PC1.1 0x007809A0 PC1.0 0x00780B60 XB1.0 ?.
void NiLightColorController::LoadBinary(NiStream& kStream)
{
    NiPoint3InterpController::LoadBinary(kStream);

    if (kStream.GetFileVersion() < 0x0A000102)
        m_uFlags = static_cast<UInt16>(
            (kStream.GetLastNiTimeControllerFlags() >> 5) & 0x3F);
    else
        NiStreamLoadBinary(kStream, m_uFlags);

    // Pre-Gamebryo 1.2, the streaming data contained pointers to PosData
    // We need to convert this into an interpolator.
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        kStream.ReadLinkID();   // m_spPosData
    }
   
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiPosDataPtr -> NiPointer<NiPosData>).
// FUNCTION PC1.2.1 0x006E0C00 XB1.2.1 0x82689540 PC1.2 0x0097D110 PC1.1 0x00780880 PC1.0 0x00780A40 XB1.0 ?.
void NiLightColorController::LinkObject(NiStream& kStream)
{
    NiPoint3InterpController::LinkObject(kStream);

    // Pre-Gamebryo 1.2, the streaming data contained pointers to PosData
    // We need to convert this into an interpolator.
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        // link the shared data
        NiPointer<NiPosData> spPosData = (NiPosData*) kStream.GetObjectFromLinkID();
        m_spInterpolator = new NiPoint3Interpolator(spPosData);
        m_spInterpolator->Collapse();
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006DEE40 XB1.2.1 ? PC1.2 F0x0097B320 PC1.1 0x00780A10 PC1.0 0x00780BD0 XB1.0 ?.
void NiLightColorController::SaveBinary(NiStream& kStream)
{
    NiPoint3InterpController::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_uFlags);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E0A20 XB1.2.1 0x82689298 PC1.2 0x0097CF60 PC1.1 0x00780600 PC1.0 0x007807F0 XB1.0 ?.
bool NiLightColorController::IsEqual(NiObject* pkObject)
{
    if (!NiPoint3InterpController::IsEqual(pkObject))
        return false;

    NiLightColorController* pkControl = (NiLightColorController*) pkObject;

    if (GetAmbient() != pkControl->GetAmbient())
        return false;

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006E0EA0 XB1.2.1 0x82689818 PC1.2 0x0097D3B0 PC1.1 0x00780B60 PC1.0 0x00780D20 XB1.0 ?.
void NiLightColorController::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPoint3InterpController::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(
        NiLightColorController::ms_RTTI.GetName()));
}

// FUNCTION PC1.2.1 0x006E0D60 XB1.2.1 0x82689638 PC1.2 0x0097D270 PC1.1 0x00780A50 PC1.0 0x00780C10 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E0E20 XB1.2.1 0x82689708 PC1.2 0x0097D330 PC1.1 0x00780AF0 PC1.0 0x00780CB0 XB1.0 ?.
NiObject* NiLightColorController::CreateObject()
{
    return new NiLightColorController;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006D6C20 XB1.2.1 ? PC1.2 0x0097CF40 PC1.1 F0x00776D10 PC1.0 F0x00776FA0 XB1.0 ?.
bool NiLightColorController::RegisterStreamables(NiStream& kStream)
{
    if (!NiPoint3InterpController::RegisterStreamables(kStream))
        return false;

    return true;
}
