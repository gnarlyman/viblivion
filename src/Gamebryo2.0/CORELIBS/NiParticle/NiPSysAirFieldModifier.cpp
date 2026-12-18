// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysAirFieldModifier.cpp).
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysAirFieldModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysData.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysFieldModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"
#include <math.h>
#include <new>
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>

// INIT PC1.2.1 0x00A0F9C0 XB1.2.1 ? PC1.2 0x00A0B9E0 PC1.1 0x009E85D0 PC1.0 0x009D6FA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B41B38 XB1.2.1 0x82A863B0 PC1.2 0x00BA64BC PC1.1 0x00B66868 PC1.0 0x00B4CBE8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysAirFieldModifier, NiPSysFieldModifier);

// GLOBAL PC1.2.1 0x00B28B54 XB1.2.1 ? PC1.2 0x00B2F660 PC1.1 0x00AE6B4C PC1.0 0x00AD153C XB1.0 ?. Name src: Gamebryo 2.3.0.1
const NiPoint3 NiPSysAirFieldModifier::m_ckUninitializePosition( FLT_MAX, FLT_MAX, FLT_MAX );

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075C250 XB1.2.1 0x82658AC0 PC1.2 0x009218F0 PC1.1 0x007AF840 PC1.0 0x007AF9A0 XB1.0 ?.
NiPSysAirFieldModifier::NiPSysAirFieldModifier() : NiPSysFieldModifier()
{
    SetDirection(-NiPoint3::UNIT_X);
    m_kLastFieldPosition = m_ckUninitializePosition;
    m_fLastUpdateTime = FLT_MAX;
}

// Name src: EXE. Args src: OR PDB. Body src: Gamebryo 1.2.2.6 (+bool bUseMaxDistance=m_bUseMaxDistance;; m_bUseMaxDistance -> bUseMaxDistance; m_bUseMaxDistance -> bUseMaxDistance).
// FUNCTION PC1.2.1 0x0075C810 XB1.2.1 0x826590D0 PC1.2 0x00921EB0 PC1.1 0x007AFD80 PC1.0 0x007AFEF0 XB1.0 ?.
void NiPSysAirFieldModifier::Update(NiTime fTime, NiPSysData* pkData)
{

    // Check for No Particles, or No Air Object
    if ((pkData->GetNumParticles() == 0) || !m_pkFieldObj)
    {
        return;
    }

    // Check for Fast Path Solutions
    if ((m_fAttenuation == 0.0f) && (m_fInheritVelocity == 0.0f) &&
        !m_bEnableSpread)
    {
        if (m_bUseMaxDistance)
            UpdateNoAttenuationNoInheritNoSpread(fTime, pkData);
        else
            UpdateNoAttenuationNoInheritNoSpreadNoMaxDistance(fTime, pkData);
        return;
    }

    // Find the transform from Air Space to Particle Space
    NiTransform kAir = m_pkFieldObj->GetWorldTransform();
    NiTransform kPSys = m_pkTarget->GetWorldTransform();
    NiTransform kInvPSys;
    kPSys.Invert(kInvPSys);
    NiTransform kAirToPSys = kInvPSys * kAir;

    NiPoint3 kPosition = kAirToPSys.m_Translate;

    // Compute the Air direction
    NiPoint3 kDirection;
    if (m_bInheritRotation)
        kDirection = kAirToPSys.m_Rotate * m_kUnitDirection;
    else
        kDirection = m_kUnitDirection;

    // Compute the Delta Air Position
    NiPoint3 kAirFieldVelocity = NiPoint3::ZERO;
    if ((m_kLastFieldPosition != m_ckUninitializePosition) &&
        (m_fLastUpdateTime != FLT_MAX) &&
        (m_fLastUpdateTime != fTime))
    {
        kAirFieldVelocity = (kPosition - m_kLastFieldPosition) *
            m_fInheritVelocity / (fTime - m_fLastUpdateTime);
    }

    // Update the Last Field Position
    m_kLastFieldPosition = kPosition;
    m_fLastUpdateTime = fTime;
        
    // Apply the Magnitude to the Air Velocity
    kAirFieldVelocity += kDirection * m_fMagnitude;

    // Check for No air
    if (kAirFieldVelocity.SqrLength() == 0.0f)
        return;

    NiPoint3 kUnitAirFieldVelocity = kAirFieldVelocity;
    float fAirFieldVelocityLength = kUnitAirFieldVelocity.Unitize();

    // Create the CosSpread if we are using spread
    float fCosSpread;
    if (m_bEnableSpread)
        fCosSpread = NiCos(NI_HALF_PI * m_fSpread);

    for (unsigned short us = 0; us < pkData->GetNumParticles(); us++)
    {
        NiParticleInfo* pkCurrentParticle = &pkData
            ->GetParticleInfo()[us];
        float fDeltaT = (fTime - pkCurrentParticle->m_fLastUpdate);

        if (fDeltaT != 0.0f)
        {
            NiPoint3 kParticlePosition = pkData->GetVertices()[us];
            NiPoint3 kParticleOffset = kParticlePosition - kPosition;
            float fDistanceSqr = kParticleOffset.SqrLength();

            bool bUseMaxDistance = m_bUseMaxDistance;
            if (!bUseMaxDistance || (fDistanceSqr <= m_fMaxDistanceSqr))
            {
                NiPoint3 kAirVelocity = kAirFieldVelocity;

                // Apply Spread
                if (m_bEnableSpread )
                {
                    kAirVelocity = kParticleOffset;
                    kAirVelocity.Unitize();

                    // if outside the cone they don't affect this particle
                    if (kUnitAirFieldVelocity.Dot(kAirVelocity) < fCosSpread)
                        continue;

                    kAirVelocity *= fAirFieldVelocityLength;
                }

                NiPoint3 kPartVel = pkCurrentParticle->m_kVelocity;

                // Don't go faster then the air
                if (kAirVelocity.Dot(kPartVel - kAirVelocity) < 0.0f)
                {
                    float fAttenuationWithTime = fDeltaT;

                    // Apply Attenuation
                    if (bUseMaxDistance && (m_fAttenuation != 0.0f))
                    {
                        fAttenuationWithTime *= NiPow(1.0f -
                            (NiSqrt(fDistanceSqr)/m_fMaxDistance),
                            m_fAttenuation);
                    }

                    // Apply Air to the particle velocity
                    kPartVel += kAirVelocity * m_fAirFriction *
                        fAttenuationWithTime;

                    // Apply the computed velocity
                    pkCurrentParticle->m_kVelocity = kPartVel;
                }
            }
        }
    }
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075C2F0 XB1.2.1 0x82658BB0 PC1.2 0x00921990 PC1.1 0x007AF8E0 PC1.0 0x007AFA50 XB1.0 ?.
void NiPSysAirFieldModifier::UpdateNoAttenuationNoInheritNoSpread(
    NiTime fTime, NiPSysData* pkData)
{
    // Check for no air flow
    if (m_fMagnitude == 0.0f)
        return;

    // Find the transform from Air Space to Particle Space
    NiTransform kAir = m_pkFieldObj->GetWorldTransform();
    NiTransform kPSys = m_pkTarget->GetWorldTransform();
    NiTransform kInvPSys;
    kPSys.Invert(kInvPSys);
    NiTransform kAirToPSys = kInvPSys * kAir;

    NiPoint3 kPosition = kAirToPSys.m_Translate;

    // Update the Last Field Position
    m_kLastFieldPosition = kPosition;
    m_fLastUpdateTime = fTime;

    // Compute the Air direction
    NiPoint3 kDirection;
    if (m_bInheritRotation)
        kDirection = kAirToPSys.m_Rotate * m_kUnitDirection;
    else
        kDirection = m_kUnitDirection;

    NiPoint3 kAirFieldVelocity = kDirection * m_fMagnitude;

    for (unsigned short us = 0; us < pkData->GetNumParticles(); us++)
    {
        NiParticleInfo* pkCurrentParticle = &pkData
            ->GetParticleInfo()[us];
        float fDeltaT = (fTime - pkCurrentParticle->m_fLastUpdate);

        if (fDeltaT != 0.0f)
        {
            NiPoint3 kParticlePosition = pkData->GetVertices()[us];
            NiPoint3 kParticleOffset = kParticlePosition - kPosition;

            // Check for Max Distance
            if (kParticleOffset.SqrLength() <= m_fMaxDistanceSqr)
            {
                // Don't go faster then the air
                if (kAirFieldVelocity.Dot(pkCurrentParticle->m_kVelocity - 
                    kAirFieldVelocity) < 0.0f)
                {
                    // Apply Air to the particle velocity
                    pkCurrentParticle->m_kVelocity += kAirFieldVelocity * 
                        m_fAirFriction * fDeltaT;
                }
            }
        }
    }
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075C590 XB1.2.1 0x82658E00 PC1.2 0x00921C30 PC1.1 0x007AFB30 PC1.0 0x007AFCA0 XB1.0 ?.
void NiPSysAirFieldModifier::UpdateNoAttenuationNoInheritNoSpreadNoMaxDistance(
    NiTime fTime, NiPSysData* pkData)
{
    // Check for no air flow
    if (m_fMagnitude == 0.0f)
        return;

    // Find the transform from Air Space to Particle Space
    NiTransform kAir = m_pkFieldObj->GetWorldTransform();
    NiTransform kPSys = m_pkTarget->GetWorldTransform();
    NiTransform kInvPSys;
    kPSys.Invert(kInvPSys);
    NiTransform kAirToPSys = kInvPSys * kAir;

    NiPoint3 kPosition = kAirToPSys.m_Translate;

    // Update the Last Field Position
    m_kLastFieldPosition = kPosition;
    m_fLastUpdateTime = fTime;

    // Compute the Air direction
    NiPoint3 kDirection;
    if (m_bInheritRotation)
        kDirection = kAirToPSys.m_Rotate * m_kUnitDirection;
    else
        kDirection = m_kUnitDirection;

    NiPoint3 kAirFieldVelocity = kDirection * m_fMagnitude;

    for (unsigned short us = 0; us < pkData->GetNumParticles(); us++)
    {
        NiParticleInfo* pkCurrentParticle = &pkData
            ->GetParticleInfo()[us];
        float fDeltaT = (fTime - pkCurrentParticle->m_fLastUpdate);

        // Don't go faster then the air
        if ((fDeltaT != 0.0f) &&
            (kAirFieldVelocity.Dot(pkCurrentParticle->m_kVelocity - 
             kAirFieldVelocity) < 0.0f))
        {
            // Apply Air to the particle velocity
            pkCurrentParticle->m_kVelocity += kAirFieldVelocity * 
                m_fAirFriction * fDeltaT;
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075C7A0 XB1.2.1 0x82658FD8 PC1.2 0x00921E40 PC1.1 0x007AFD10 PC1.0 0x007AFE80 XB1.0 ?.
NiObject* NiPSysAirFieldModifier::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysAirFieldModifier* pkClone = new NiPSysAirFieldModifier;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiPSysAirFieldModifier::CopyMembers(NiPSysAirFieldModifier* dest,
    NiCloningProcess& cloning)
{
    NiPSysFieldModifier::CopyMembers(dest, cloning);
    dest->SetDirection(m_kDirection);
    
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075C2D0 XB1.2.1 0x82658B68 PC1.2 0x00921970 PC1.1 0x007AF8C0 PC1.0 0x007AFA20 XB1.0 ?.
NiObject* NiPSysAirFieldModifier::CreateObject()
{
    return new NiPSysAirFieldModifier;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075CE30 XB1.2.1 0x826595E8 PC1.2 0x009224D0 PC1.1 0x007B02C0 PC1.0 0x007B0430 XB1.0 ?.
void NiPSysAirFieldModifier::LoadBinary(NiStream& kStream)
{
    NiPSysFieldModifier::LoadBinary(kStream);

    // Load Direction
    m_kDirection.LoadBinary(kStream);

    // Set Internal Variables
    SetDirection(m_kDirection);

    NiStreamLoadBinary(kStream, m_fAirFriction);

    NiStreamLoadBinary(kStream, m_fInheritVelocity);

    NiBool kBool;
    NiStreamLoadBinary(kStream, kBool);
    m_bInheritRotation = kBool ? true : false;

    NiStreamLoadBinary(kStream, kBool);
    m_bComponentOnly = kBool ? true : false;

    NiStreamLoadBinary(kStream, kBool);
    m_bEnableSpread = kBool ? true : false;

    NiStreamLoadBinary(kStream, m_fSpread);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x007533F0 XB1.2.1 0x826530B0 PC1.2 F0x0091A5F0 PC1.1 F0x007AAB60 PC1.0 0x007AFA40 XB1.0 ?.
void NiPSysAirFieldModifier::LinkObject(NiStream& kStream)
{
    NiPSysFieldModifier::LinkObject(kStream);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075CF40 XB1.2.1 0x82659740 PC1.2 0x009225E0 PC1.1 0x007B03D0 PC1.0 0x007B0540 XB1.0 ?.
void NiPSysAirFieldModifier::SaveBinary(NiStream& kStream)
{
    NiPSysFieldModifier::SaveBinary(kStream);

    // Save Direction
    m_kDirection.SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_fAirFriction);

    NiStreamSaveBinary(kStream, m_fInheritVelocity);

    NiBool kBool = m_bInheritRotation;
    NiStreamSaveBinary(kStream, kBool);

    kBool = m_bComponentOnly;
    NiStreamSaveBinary(kStream, kBool);

    kBool = m_bEnableSpread;
    NiStreamSaveBinary(kStream, kBool);

    NiStreamSaveBinary(kStream, m_fSpread);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075C7E0 XB1.2.1 0x82659038 PC1.2 0x00921E80 PC1.1 0x007AFD50 PC1.0 0x007AFEC0 XB1.0 ?.
bool NiPSysAirFieldModifier::IsEqual(NiObject* pkObject)
{
    if (!NiPSysFieldModifier::IsEqual(pkObject))
    {
        return false;
    }

    NiPSysAirFieldModifier* pkDest = (NiPSysAirFieldModifier*) pkObject;

    if (pkDest->m_kDirection != m_kDirection)
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0075D050 XB1.2.1 0x82659868 PC1.2 0x009226F0 PC1.1 0x007B04D0 PC1.0 0x007B0640 XB1.0 ?.
void NiPSysAirFieldModifier::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysFieldModifier::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(
        NiPSysAirFieldModifier::ms_RTTI.GetName()));

    pkStrings->Add(m_kDirection.GetViewerString("Direction"));
    pkStrings->Add(m_kUnitDirection.GetViewerString("Unit Direction"));
    pkStrings->Add(NiGetViewerString("AirFriction", m_fAirFriction));
    pkStrings->Add(NiGetViewerString("Inherit Velocity", m_fInheritVelocity));
    pkStrings->Add(NiGetViewerString("Inherit Rotation", m_bInheritRotation));
    pkStrings->Add(NiGetViewerString("Component Only", m_bComponentOnly));
    pkStrings->Add(NiGetViewerString("Enable Spread", m_bEnableSpread));
    pkStrings->Add(NiGetViewerString("Spread", m_fSpread));
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 F0x00753800 XB1.2.1 ? PC1.2 F0x00919740 PC1.1 F0x007A73A0 PC1.0 F0x007A8D00 XB1.0 ?.
void NiPSysAirFieldModifier::ProcessClone(NiCloningProcess& kCloning)
{
    NiPSysModifier::ProcessClone(kCloning);

    NiObject* pkClone = NULL;
    bool bCloned = kCloning.m_pkCloneMap->GetAt(this, pkClone);
    NiPSysAirFieldModifier* pkDest = (NiPSysAirFieldModifier*) pkClone;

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
// FUNCTION PC1.2.1 F0x00753050 XB1.2.1 ? PC1.2 F0x008E6380 PC1.1 F0x007A8AB0 PC1.0 F0x0075F5C0 XB1.0 ?.
bool NiPSysAirFieldModifier::RegisterStreamables(NiStream& kStream)
{
    return NiPSysFieldModifier::RegisterStreamables(kStream);
}

// FUNCTION PC1.2.1 F0x00752C20 XB1.2.1 ? PC1.2 F0x00918240 PC1.1 F0x007A6AF0 PC1.0 F0x007A6C40 XB1.0 ?.
NiPSysAirFieldModifier::~NiPSysAirFieldModifier()
{
}
