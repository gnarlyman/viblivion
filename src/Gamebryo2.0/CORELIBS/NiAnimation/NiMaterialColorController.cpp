// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiMaterialColorController.cpp).
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiMaterialColorController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPoint3InterpController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPoint3Interpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPosData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A056A0 XB1.2.1 ? PC1.2 0x00A12720 PC1.1 0x009E1320 PC1.0 0x009CFCF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3DE94 XB1.2.1 0x82A86D2C PC1.2 0x00BA8C7C PC1.1 0x00B649E8 PC1.0 0x00B4AD70 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiMaterialColorController, NiPoint3InterpController);

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DEA70 XB1.2.1 ? PC1.2 0x0097AF20 PC1.1 0x0077E750 PC1.0 0x0077E910 XB1.0 ?.
void NiMaterialColorController::GetTargetPoint3Value(NiPoint3& kValue)
{
    NiMaterialProperty* pkMaterial = (NiMaterialProperty*) m_pTarget;
    NiColor kColor;

    switch (GetType())
    {
        case AMB:
            kColor = pkMaterial->GetAmbientColor();
            break;
        case DIFF:
            kColor = pkMaterial->GetDiffuseColor();
            break;
        case SPEC:
            kColor = pkMaterial->GetSpecularColor();
            break;
        case SELF_ILLUM:
            kColor = pkMaterial->GetEmittance();
            break;
    }
    kValue.x = kColor.r;
    kValue.y = kColor.g;
    kValue.z = kColor.b;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DEB70 XB1.2.1 0x82687058 PC1.2 0x0097B050 PC1.1 0x0077E850 PC1.0 0x0077EA10 XB1.0 ?.
void NiMaterialColorController::Update(NiTime fTime)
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
            NiMaterialProperty* pkMaterial = (NiMaterialProperty*) m_pTarget;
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

            switch (GetType())
            {
                case AMB:
                    pkMaterial->SetAmbientColor(kColor);
                    break;
                case DIFF:
                    pkMaterial->SetDiffuseColor(kColor);
                    break;
                case SPEC:
                    pkMaterial->SetSpecularColor(kColor);
                    break;
                case SELF_ILLUM:
                    pkMaterial->SetEmittance(kColor);
                    break;
            }
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DEB00 XB1.2.1 ? PC1.2 0x0097AFB0 PC1.1 0x0077E7E0 PC1.0 0x0077E9A0 XB1.0 ?.
const char* NiMaterialColorController::GetCtlrID()
{
    switch(GetType())
    {
        case AMB:
            return "AMB";
        case DIFF:
            return "DIFF";
        case SPEC:
            return "SPEC";
        case SELF_ILLUM:
            return "SELF_ILLUM";
        default:
            return NULL;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DEEB0 XB1.2.1 0x82687270 PC1.2 0x0097B390 PC1.1 0x0077EB50 PC1.0 0x0077ED10 XB1.0 ?.
NiObject* NiMaterialColorController::CreateClone(NiCloningProcess& kCloning)
{
    NiMaterialColorController* pkCtrl = new NiMaterialColorController;
    CopyMembers(pkCtrl, kCloning);
    return pkCtrl;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiMaterialColorController::CopyMembers(NiMaterialColorController* dest,
    NiCloningProcess& cloning)
{
    NiPoint3InterpController::CopyMembers(dest, cloning);
    dest->m_uFlags = m_uFlags;
    
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006DEDD0 XB1.2.1 0x82687350 PC1.2 0x0097B2B0 PC1.1 0x0077EAC0 PC1.0 0x0077EC80 XB1.0 ?.
void NiMaterialColorController::LoadBinary(NiStream& kStream)
{
    NiPoint3InterpController::LoadBinary(kStream);

    if (kStream.GetFileVersion() < 0x0A000102)
        m_uFlags = static_cast<UInt16>(
            (kStream.GetLastNiTimeControllerFlags() >> 5) & 0xFF);
    else
        NiStreamLoadBinary(kStream, m_uFlags);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        kStream.ReadLinkID();   // m_spPosData
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DED20 XB1.2.1 0x82686F18 PC1.2 0x0097B200 PC1.1 0x0077E9E0 PC1.0 0x0077EBA0 XB1.0 ?.
void NiMaterialColorController::LinkObject(NiStream& kStream)
{
    NiPoint3InterpController::LinkObject(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        NiPosData* pkPosData = (NiPosData*) 
            kStream.GetObjectFromLinkID(); 
        m_spInterpolator = new NiPoint3Interpolator(pkPosData);
        m_spInterpolator->Collapse();
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DEB40 XB1.2.1 0x82686FB8 PC1.2 0x0097AFF0 PC1.1 0x0077E820 PC1.0 0x0077E9E0 XB1.0 ?.
bool NiMaterialColorController::IsEqual(NiObject* pkObject)
{
    if (!NiPoint3InterpController::IsEqual(pkObject))
        return false;

    NiMaterialColorController* pkCtrl = (NiMaterialColorController*) pkObject;

    if (GetType() != pkCtrl->GetType())
        return false;

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006DEFC0 XB1.2.1 0x82687450 PC1.2 0x0097B4A0 PC1.1 0x0077EC40 PC1.0 0x0077EE00 XB1.0 ?.
void NiMaterialColorController::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPoint3InterpController::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(
        NiMaterialColorController::ms_RTTI.GetName()));
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006D2290 XB1.2.1 ? PC1.2 0x0097B020 PC1.1 0x00743700 PC1.0 F0x00743860 XB1.0 ?.
bool NiMaterialColorController::InterpTargetIsCorrectType(NiObjectNET* pkTarget) const
{
    return (NiMaterialProperty::IsKindOf(&NiMaterialProperty::ms_RTTI, pkTarget));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DEE40 XB1.2.1 0x826873F0 PC1.2 0x0097B320 PC1.1 F0x00780A10 PC1.0 F0x00780BD0 XB1.0 ?.
void NiMaterialColorController::SaveBinary(NiStream& kStream)
{
    NiPoint3InterpController::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_uFlags);
}

// FUNCTION PC1.2.1 0x006DEE80 XB1.2.1 0x82687210 PC1.2 0x0097B360 PC1.1 0x0077EB30 PC1.0 0x0077ECF0 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DEF40 XB1.2.1 0x826872E0 PC1.2 0x0097B420 PC1.1 0x0077EBD0 PC1.0 0x0077ED90 XB1.0 ?.
NiObject* NiMaterialColorController::CreateObject()
{
    return new NiMaterialColorController;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006D6C20 XB1.2.1 0x82686DD8 PC1.2 F0x0097CF40 PC1.1 F0x00776D10 PC1.0 F0x00776FA0 XB1.0 ?.
bool NiMaterialColorController::RegisterStreamables(NiStream& kStream)
{
    if (!NiPoint3InterpController::RegisterStreamables(kStream))
        return false;
    return true;
}
