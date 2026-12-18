// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysGravityFieldModifier.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysData.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysFieldModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysGravityFieldModifier.h"
#include <math.h>
#include <new>
#include "SDK/BSMemory/MemoryHeap.h"

// INIT PC1.2.1 0x00A0D8F0 XB1.2.1 ? PC1.2 0x00A09910 PC1.1 0x009E6500 PC1.0 0x009D4ED0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B41334 XB1.2.1 ? PC1.2 0x00BA5CB8 PC1.1 0x00B66034 PC1.0 0x00B4C3B4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysGravityFieldModifier, NiPSysFieldModifier);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007572B0 XB1.2.1 0x826531C0 PC1.2 0x0091C8C0 PC1.1 0x007AAA70 PC1.0 0x007AAB90 XB1.0 ?.
NiPSysGravityFieldModifier::NiPSysGravityFieldModifier() : NiPSysFieldModifier()
{
    SetDirection(-NiPoint3::UNIT_Y);
}

// Name src: EXE. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00757580 XB1.2.1 0x82653560 PC1.2 0x0091CBA0 PC1.1 0x007AAD50 PC1.0 0x007AAE30 XB1.0 ?.
void NiPSysGravityFieldModifier::Update(NiTime fTime, NiPSysData* pkData)
{

    // Check for a zero Magnitude, No Particles, or No Gravity Object
    if ((m_fMagnitude == 0.0f) || (pkData->GetNumParticles() == 0) ||
        !m_pkFieldObj)
    {
        return;
    }

    // Check for optimized update path
    if (!m_bUseMaxDistance && (m_fAttenuation == 0.0f) )
    {
        UpdateNoAttenuationNoDist(fTime, pkData);
        return;
    }

    // Find the transform from Gravity Space to Particle Space
    NiTransform kGravity = m_pkFieldObj->GetWorldTransform();
    NiTransform kPSys = m_pkTarget->GetWorldTransform();
    NiTransform kInvPSys;
    kPSys.Invert(kInvPSys);
    NiTransform kGravityToPSys = kInvPSys * kGravity;

    NiPoint3 kPosition = kGravityToPSys.m_Translate;
    float fHalfAttenuation = m_fAttenuation * 0.5f;

    // Compute the Gravity direction
    // If we are using direction kDirection will be constant 
    NiPoint3 kDirection = kGravityToPSys.m_Rotate * m_kUnitDirection;

    //
    //  kDirection * (m_fMagnitude * fDeltaT / NiPow(fDistance, m_fAttenuation));
    //

    for (unsigned short us = 0; us < pkData->GetNumParticles(); us++)
    {
        NiParticleInfo* pkCurrentParticle = &pkData
            ->GetParticleInfo()[us];
        float fDeltaT = (fTime - pkCurrentParticle->m_fLastUpdate);

        if (fDeltaT != 0.0f)
        {
            NiPoint3 kParticlePosition = pkData->GetVertices()[us];
            float fDistanceSqr = (kParticlePosition - kPosition).SqrLength();

            if (!m_bUseMaxDistance || (fDistanceSqr <= m_fMaxDistanceSqr))
            {
                NiPoint3 kDeltaV;

                if ((m_fAttenuation == 0.0f) || (fDistanceSqr == 0.0f))
                {
                    kDeltaV = kDirection * (m_fMagnitude * fDeltaT);
                }
                else
                {
                    kDeltaV = kDirection * (m_fMagnitude * fDeltaT / 
                        NiMax(1.0f, NiPow(fDistanceSqr, fHalfAttenuation)));
                }

                pkCurrentParticle->m_kVelocity += kDeltaV;
            }
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00757520 XB1.2.1 ? PC1.2 0x0091CB10 PC1.1 0x007AACB0 PC1.0 0x007AADC0 XB1.0 ?.
NiObject* NiPSysGravityFieldModifier::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysGravityFieldModifier* pkClone = new NiPSysGravityFieldModifier;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiPSysGravityFieldModifier::CopyMembers(NiPSysGravityFieldModifier* dest,
    NiCloningProcess& kCloning)
{
    NiPSysFieldModifier::CopyMembers(dest, kCloning);
    dest->SetDirection(m_kDirection);
    
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007573E0 XB1.2.1 0x826532C0 PC1.2 0x0091C9D0 PC1.1 0x007AAB90 PC1.0 0x007AACA0 XB1.0 ?.
void NiPSysGravityFieldModifier::UpdateNoAttenuationNoDist(NiTime fTime, NiPSysData* pkData)
{
    // Find the transform from Gravity Space to Particle Space
    NiTransform kGravity = m_pkFieldObj->GetWorldTransform();
    NiTransform kPSys = m_pkTarget->GetWorldTransform();
    NiTransform kInvPSys;
    kPSys.Invert(kInvPSys);
    NiTransform kGravityToPSys = kInvPSys * kGravity;

    NiPoint3 kDirection = kGravityToPSys.m_Rotate * m_kDirection;
    kDirection.Unitize();

    // This is the general algorithm but because we know some values
    // The algorithm will simplify greatly.
    //
    //  kDirection * (m_fMagnitude * fDeltaT / NiPow(fDistance, m_fAttenuation));
    //

    // Premultipy the direction by the magnitude because it is 
    // constant for all particles
    kDirection *= m_fMagnitude;

    for (unsigned short us = 0; us < pkData->GetNumParticles(); us++)
    {
        NiParticleInfo* pkCurrentParticle = &pkData
            ->GetParticleInfo()[us];
        float fDeltaT = (fTime - pkCurrentParticle->m_fLastUpdate);

        if (fDeltaT != 0.0f)
        {
            pkCurrentParticle->m_kVelocity += kDirection * fDeltaT;
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00757330 XB1.2.1 ? PC1.2 0x0091C940 PC1.1 0x007AAAF0 PC1.0 0x007AAC10 XB1.0 ?.
NiObject* NiPSysGravityFieldModifier::CreateObject()
{
    return new NiPSysGravityFieldModifier;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00757350 XB1.2.1 0x82653280 PC1.2 0x0091C960 PC1.1 0x007AAB10 PC1.0 0x007AAC30 XB1.0 ?.
void NiPSysGravityFieldModifier::LoadBinary(NiStream& kStream)
{
    NiPSysFieldModifier::LoadBinary(kStream);

    // Load Direction
    m_kDirection.LoadBinary(kStream);

    // Set Internal Variables
    SetDirection(m_kDirection);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007573A0 XB1.2.1 0x826530B8 PC1.2 0x0091C9B0 PC1.1 0x007AAB70 PC1.0 0x007AAC80 XB1.0 ?.
void NiPSysGravityFieldModifier::SaveBinary(NiStream& kStream)
{
    NiPSysFieldModifier::SaveBinary(kStream);

    // Save Direction
    m_kDirection.SaveBinary(kStream);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00753860 XB1.2.1 0x826534C8 PC1.2 0x0091CB70 PC1.1 0x007AAD20 PC1.0 F0x007A74F0 XB1.0 ?.
bool NiPSysGravityFieldModifier::IsEqual(NiObject* pkObject)
{
    if (!NiPSysFieldModifier::IsEqual(pkObject))
    {
        return false;
    }

    NiPSysGravityFieldModifier* pkDest = (NiPSysGravityFieldModifier*) pkObject;

    if (pkDest->m_kDirection != m_kDirection)
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00757850 XB1.2.1 0x82653810 PC1.2 0x0091CE70 PC1.1 0x007AB000 PC1.0 0x007AB0E0 XB1.0 ?.
void NiPSysGravityFieldModifier::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysFieldModifier::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysGravityFieldModifier::ms_RTTI.GetName()));

    pkStrings->Add(m_kDirection.GetViewerString("Direction"));
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 F0x00753800 XB1.2.1 ? PC1.2 F0x00919740 PC1.1 F0x007A73A0 PC1.0 F0x007A8D00 XB1.0 ?.
void NiPSysGravityFieldModifier::ProcessClone(NiCloningProcess& kCloning)
{
    NiPSysModifier::ProcessClone(kCloning);

    NiObject* pkClone = NULL;
    bool bCloned = kCloning.m_pkCloneMap->GetAt(this, pkClone);
    NiPSysGravityFieldModifier* pkDest =
        (NiPSysGravityFieldModifier*) pkClone;

    if (m_pkFieldObj)
    {
        bCloned = kCloning.m_pkCloneMap->GetAt(m_pkFieldObj, pkClone);
        if (bCloned)
        {
            pkDest->m_pkFieldObj = (NiAVObject*) pkClone;
        }
        else
        {
            pkDest->m_pkFieldObj = m_pkFieldObj;
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x007533F0 XB1.2.1 ? PC1.2 F0x0091A5F0 PC1.1 0x007AAB60 PC1.0 F0x007AFA40 XB1.0 ?.
void NiPSysGravityFieldModifier::LinkObject(NiStream& kStream)
{
    NiPSysFieldModifier::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00753050 XB1.2.1 ? PC1.2 F0x008E6380 PC1.1 F0x007A8AB0 PC1.0 F0x0075F5C0 XB1.0 ?.
bool NiPSysGravityFieldModifier::RegisterStreamables(NiStream& kStream)
{
    return NiPSysFieldModifier::RegisterStreamables(kStream);
}
