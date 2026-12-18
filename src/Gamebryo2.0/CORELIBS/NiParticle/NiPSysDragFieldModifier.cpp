// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysDragFieldModifier.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysData.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysDragFieldModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysFieldModifier.h"
#include <math.h>
#include <new>
#include "SDK/BSMemory/MemoryHeap.h"

// INIT PC1.2.1 0x00A0ED40 XB1.2.1 ? PC1.2 0x00A0AD60 PC1.1 0x009E7950 PC1.0 0x009D6320 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B4182C XB1.2.1 0x82A86378 PC1.2 0x00BA61B0 PC1.1 0x00B66548 PC1.0 0x00B4C8C8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysDragFieldModifier, NiPSysFieldModifier);

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x826558E8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
NiPSysDragFieldModifier::NiPSysDragFieldModifier()
    : m_bUseDirection(false)
{
    m_kDirection = NiPoint3::ZERO;
}

// Name src: EXE. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00759370 XB1.2.1 0x82655D20 PC1.2 0x0091E9B0 PC1.1 0x007ACA90 PC1.0 0x007ACB40 XB1.0 ?.
void NiPSysDragFieldModifier::Update(NiTime fTime, NiPSysData* pkData)
{

    // Check for a zero Magnitude, No Particles, or No Drag Object
    if ((m_fMagnitude == 0.0f) || (pkData->GetNumParticles() == 0) ||
        !m_pkFieldObj)
    {
        return;
    }

    // Check for optimized update path
    if (!m_bUseDirection && (m_fAttenuation == 0.0f))
    {
        if (m_bUseMaxDistance)
        {
            UpdateNoAttenuationNoDir(fTime, pkData);
        }
        else
        {
            UpdateNoAttenuationNoDirNoDist(fTime, pkData);
        }
        return;
    }

    // Find the transform from Drag Space to Particle Space
    NiTransform kDrag = m_pkFieldObj->GetWorldTransform();
    NiTransform kPSys = m_pkTarget->GetWorldTransform();
    NiTransform kInvPSys;
    kPSys.Invert(kInvPSys);
    NiTransform kDragToPSys = kInvPSys * kDrag;

    NiPoint3 kPosition = kDragToPSys.m_Translate;
    NiPoint3 kDragAxis;

    // Compute the drag direction
    if (m_bUseDirection && (m_kDirection != NiPoint3::ZERO))
    {
        kDragAxis = kDragToPSys.m_Rotate * m_kDirection;
        kDragAxis.Unitize();
    }

    //
    //  (Magnitude * Delta Time) / (1.0 + (Distance * Attenuation))
    //

    for (unsigned short us = 0; us < pkData->GetNumParticles(); us++)
    {
        NiParticleInfo* pkCurrentParticle = &pkData
            ->GetParticleInfo()[us];
        float fDeltaT = (fTime - pkCurrentParticle->m_fLastUpdate);

        if (fDeltaT != 0.0f)
        {
            NiPoint3 kParticlePosition = pkData->GetVertices()[us];
            float fDistance = (kParticlePosition - kPosition).Length();
        
            if (!m_bUseMaxDistance || (fDistance <= m_fMaxDistance))
            {
        
                // Project the drag axis onto the velocity vector
                float fProj = 1.0f;
                
                if (m_bUseDirection)
                {
                    NiPoint3 kParticleDirection = pkCurrentParticle->m_kVelocity;
                    kParticleDirection.Unitize();

                    fProj = kParticleDirection.Dot(kDragAxis);
                }

                float fReduction = (m_fMagnitude * fDeltaT * fProj / (1.0f + 
                    fDistance * m_fAttenuation));

                // Ensure we never decelerate so much we go backwards
                if (fReduction < 1.0f)
                {
                    pkCurrentParticle->m_kVelocity -= fReduction * 
                        pkCurrentParticle->m_kVelocity;
                }
                else
                {
                    pkCurrentParticle->m_kVelocity = NiPoint3::ZERO;
                }
            }
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007592B0 XB1.2.1 0x82655A50 PC1.2 0x0091E8F0 PC1.1 0x007AC9D0 PC1.0 0x007ACA80 XB1.0 ?.
NiObject* NiPSysDragFieldModifier::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysDragFieldModifier* pkClone = new NiPSysDragFieldModifier;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiPSysDragFieldModifier::CopyMembers(NiPSysDragFieldModifier* dest,
    NiCloningProcess& cloning)
{
    NiPSysFieldModifier::CopyMembers(dest, cloning);
    dest->m_bUseDirection = m_bUseDirection;
    dest->m_kDirection = m_kDirection;
    
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007590D0 XB1.2.1 0x82655950 PC1.2 0x0091E710 PC1.1 0x007AC800 PC1.0 0x007AC8B0 XB1.0 ?.
NiObject* NiPSysDragFieldModifier::CreateObject()
{
    return new NiPSysDragFieldModifier;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00759680 XB1.2.1 0x82656018 PC1.2 0x0091ECC0 PC1.1 0x007ACD60 PC1.0 0x007ACE10 XB1.0 ?.
void NiPSysDragFieldModifier::LoadBinary(NiStream& kStream)
{
    NiPSysFieldModifier::LoadBinary(kStream);

    // Load Use Direction
    NiBool bBool;
    NiStreamLoadBinary(kStream, bBool);
    m_bUseDirection = (bBool != 0);
    
    // Load Direction
    m_kDirection.LoadBinary(kStream);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007596D0 XB1.2.1 0x82656098 PC1.2 0x0091ED10 PC1.1 0x007ACDB0 PC1.0 0x007ACE60 XB1.0 ?.
void NiPSysDragFieldModifier::SaveBinary(NiStream& kStream)
{
    NiPSysFieldModifier::SaveBinary(kStream);

    // Save Use Direction
    NiBool bBool = m_bUseDirection;
    NiStreamSaveBinary(kStream, bBool);

    // Save Direction
    m_kDirection.SaveBinary(kStream);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00759330 XB1.2.1 0x82655C78 PC1.2 0x0091E970 PC1.1 0x007ACA50 PC1.0 0x007ACB00 XB1.0 ?.
bool NiPSysDragFieldModifier::IsEqual(NiObject* pkObject)
{
    if (!NiPSysFieldModifier::IsEqual(pkObject))
    {
        return false;
    }

    NiPSysDragFieldModifier* pkDest = (NiPSysDragFieldModifier*) pkObject;

    if (pkDest->m_bUseDirection != m_bUseDirection ||
        pkDest->m_kDirection != m_kDirection)
    {
        return false;
    }

    return true;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static void ClearVelocity(NiParticleInfo& particle)
{
    particle.m_kVelocity.x = particle.m_kVelocity.y =
        particle.m_kVelocity.z = 0.0f;
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00759030 XB1.2.1 ? PC1.2 0x0091E670 PC1.1 0x007AC780 PC1.0 0x007AC830 XB1.0 ?.
void NiPSysDragFieldModifier::UpdateNoAttenuationNoDirNoDist(NiTime fTime, NiPSysData* pkData)
{
    float fReduction;
    NiParticleInfo* pkCurrentParticle;

    for (unsigned short us = 0; us < pkData->GetNumParticles(); us++)
    {
        // Get the Current Particle
        pkCurrentParticle = &pkData->GetParticleInfo()[us];

        fReduction = m_fMagnitude * (fTime - 
            pkCurrentParticle->m_fLastUpdate);

        // Ensure we never decelerate so much we go backwards
        if (fReduction < 1.0f)
        {
            // Compute the change in particle velocity
            pkCurrentParticle->m_kVelocity *= 1.0f - fReduction;
        }
        else
        {
            pkCurrentParticle->m_kVelocity = NiPoint3::ZERO;
        }
    }
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00759120 XB1.2.1 0x82655AC8 PC1.2 0x0091E760 PC1.1 0x007AC850 PC1.0 0x007AC900 XB1.0 ?.
void NiPSysDragFieldModifier::UpdateNoAttenuationNoDir(NiTime fTime, NiPSysData* pkData)
{

    // Find the transform from Drag Space to Particle Space
    NiTransform kDrag = m_pkFieldObj->GetWorldTransform();
    NiTransform kPSys = m_pkTarget->GetWorldTransform();
    NiTransform kInvPSys;
    kPSys.Invert(kInvPSys);
    NiTransform kDragToPSys = kInvPSys * kDrag;
    const NiPoint3& kPosition = kDragToPSys.m_Translate;
    for (UInt16 i = 0; i < pkData->GetNumParticles(); ++i)
    {
        NiParticleInfo* pkCurrentParticle = &pkData->GetParticleInfo()[i];
        float fReduction = m_fMagnitude * (fTime - pkCurrentParticle->m_fLastUpdate);
        if (fReduction != 0.0f)
        {
            NiPoint3 vertex = pkData->GetVertices()[i];
            NiPoint3 delta = vertex - kPosition;
            if (delta * delta <= m_fMaxDistanceSqr)
            {

                // Ensure we never decelerate so much we go backwards
                if (fReduction < 1.0f)
                {
                    // Compute the change in particle velocity
                    pkCurrentParticle->m_kVelocity *= 1.0f - fReduction;
                }
                else
                    pkCurrentParticle->m_kVelocity = NiPoint3::ZERO;
            }
        }
    }
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00759720 XB1.2.1 0x82656110 PC1.2 0x0091ED60 PC1.1 0x007ACE00 PC1.0 0x007ACEB0 XB1.0 ?.
void NiPSysDragFieldModifier::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysFieldModifier::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(
        NiPSysDragFieldModifier::ms_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("Use Direction", m_bUseDirection));
    pkStrings->Add(m_kDirection.GetViewerString("Direction"));
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 F0x00753800 XB1.2.1 ? PC1.2 F0x00919740 PC1.1 F0x007A73A0 PC1.0 F0x007A8D00 XB1.0 ?.
void NiPSysDragFieldModifier::ProcessClone(NiCloningProcess& kCloning)
{
    NiPSysModifier::ProcessClone(kCloning);

    NiObject* pkClone = NULL;
    bool bCloned = kCloning.m_pkCloneMap->GetAt(this, pkClone);
    NiPSysDragFieldModifier* pkDest = (NiPSysDragFieldModifier*) pkClone;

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
// FUNCTION PC1.2.1 F0x007533F0 XB1.2.1 ? PC1.2 F0x0091A5F0 PC1.1 F0x007AAB60 PC1.0 F0x007AFA40 XB1.0 ?.
void NiPSysDragFieldModifier::LinkObject(NiStream& kStream)
{
    NiPSysFieldModifier::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00753050 XB1.2.1 ? PC1.2 F0x008E6380 PC1.1 F0x007A8AB0 PC1.0 F0x0075F5C0 XB1.0 ?.
bool NiPSysDragFieldModifier::RegisterStreamables(NiStream& kStream)
{
    return NiPSysFieldModifier::RegisterStreamables(kStream);
}
