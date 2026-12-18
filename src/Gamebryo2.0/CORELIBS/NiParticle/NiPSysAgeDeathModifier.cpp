// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysAgeDeathModifier.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysAgeDeathModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysData.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysSpawnModifier.h"
#include <new>
#include "SDK/BSMemory/MemoryHeap.h"

// INIT PC1.2.1 0x00A0F6A0 XB1.2.1 ? PC1.2 0x00A0B6C0 PC1.1 0x009E82B0 PC1.0 0x009D6C80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B41A58 XB1.2.1 0x82A863A0 PC1.2 0x00BA63DC PC1.1 0x00B667A0 PC1.0 0x00B4CB20 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysAgeDeathModifier, NiPSysModifier);

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiPSysAgeDeathModifier::NiPSysAgeDeathModifier()
    : m_bSpawnOnDeath(false), m_pkSpawnModifier(0) {}

// Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0075BC50 XB1.2.1 0x826583C8 PC1.2 0x00921290 PC1.1 0x007AF280 PC1.0 0x007AF350 XB1.0 ?.
void NiPSysAgeDeathModifier::Update(NiTime fTime, NiPSysData* pkData)
{
    // This code is very similar to that in NiPhysXPSySAgeDeathModifier
    // from the NiPhysXParticles library. Changes here may need to be
    // reflected there.

    // Handle spawning death.
    if (m_bSpawnOnDeath && m_pkSpawnModifier)
    {
        // Iterate over particles backwards to avoid removing already dead
        // particles.
        for (unsigned short us = pkData->GetNumParticles(); us > 0; us--)
        {
            unsigned short usParticleIdx = us - 1;

            // Get particle.
            NiParticleInfo* pkCurrentParticle =
                &pkData->GetParticleInfo()[usParticleIdx];

            // Update age.
            pkCurrentParticle->m_fAge += fTime -
                pkCurrentParticle->m_fLastUpdate;
            
            // Update death.
            if (pkCurrentParticle->m_fAge > pkCurrentParticle->m_fLifeSpan)
            {
                m_pkSpawnModifier->SpawnParticles(fTime,
                    fTime + pkCurrentParticle->m_fLifeSpan -
                    pkCurrentParticle->m_fAge, usParticleIdx, m_pkTarget);
                
                pkData->RemoveParticle(usParticleIdx);
            }
        }
    }
    else    // No Spawning Death
    {
        // Iterate over particles backwards to avoid removing already dead
        // particles.
        for (unsigned short us = pkData->GetNumParticles(); us > 0; us--)
        {
            unsigned short usParticleIdx = us - 1;

            NiParticleInfo* pkCurrentParticle =
                &pkData->GetParticleInfo()[usParticleIdx];

            // Update age.
            pkCurrentParticle->m_fAge += fTime -
                pkCurrentParticle->m_fLastUpdate;
            
            // Update death.
            if (pkCurrentParticle->m_fAge > pkCurrentParticle->m_fLifeSpan)
            {
                pkData->RemoveParticle(usParticleIdx);
            }
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075BE50 XB1.2.1 0x82658520 PC1.2 0x00921490 PC1.1 0x007AF440 PC1.0 0x007AF540 XB1.0 ?.
NiObject* NiPSysAgeDeathModifier::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysAgeDeathModifier* pkClone = new NiPSysAgeDeathModifier;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiPSysAgeDeathModifier::CopyMembers(NiPSysAgeDeathModifier* dest,
    NiCloningProcess& cloning)
{
    NiPSysModifier::CopyMembers(dest, cloning);
    dest->m_bSpawnOnDeath = m_bSpawnOnDeath;
    
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075BEA0 XB1.2.1 0x82658590 PC1.2 0x009214E0 PC1.1 0x007AF490 PC1.0 0x007AF590 XB1.0 ?.
void NiPSysAgeDeathModifier::ProcessClone(NiCloningProcess& kCloning)
{
    NiPSysModifier::ProcessClone(kCloning);

    NiObject* pkClone;
    bool bCloned = kCloning.m_pkCloneMap->GetAt(this, pkClone);
    assert(bCloned);
    NiPSysAgeDeathModifier* pkDest = (NiPSysAgeDeathModifier*) pkClone;

    if (m_pkSpawnModifier)
    {
        bCloned = kCloning.m_pkCloneMap->GetAt(m_pkSpawnModifier, pkClone);
        if (bCloned)
        {
            pkDest->m_pkSpawnModifier = (NiPSysSpawnModifier*) pkClone;
        }
        else
        {
            pkDest->m_pkSpawnModifier = m_pkSpawnModifier;
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075BD90 XB1.2.1 0x82658240 PC1.2 0x009213D0 PC1.1 0x007AF380 PC1.0 0x007AF450 XB1.0 ?.
NiObject* NiPSysAgeDeathModifier::CreateObject()
{
    return new NiPSysAgeDeathModifier;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075BF00 XB1.2.1 0x826585F8 PC1.2 0x00921540 PC1.1 0x007AF4F0 PC1.0 0x007AF5F0 XB1.0 ?.
void NiPSysAgeDeathModifier::LoadBinary(NiStream& kStream)
{
    NiPSysModifier::LoadBinary(kStream);

    NiBool bSpawnOnDeath;
    NiStreamLoadBinary(kStream, bSpawnOnDeath);
    m_bSpawnOnDeath = (bSpawnOnDeath == 0) ? false : true;
    kStream.ReadLinkID();   // m_pkSpawnModifier
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075BDD0 XB1.2.1 0x826582B0 PC1.2 0x00921410 PC1.1 0x007AF3C0 PC1.0 0x007AF490 XB1.0 ?.
void NiPSysAgeDeathModifier::LinkObject(NiStream& kStream)
{
    NiPSysModifier::LinkObject(kStream);

    m_pkSpawnModifier = (NiPSysSpawnModifier*) kStream.GetObjectFromLinkID();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075BF50 XB1.2.1 0x82658678 PC1.2 0x00921590 PC1.1 0x007AF540 PC1.0 0x007AF640 XB1.0 ?.
void NiPSysAgeDeathModifier::SaveBinary(NiStream& kStream)
{
    NiPSysModifier::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, NiBool(m_bSpawnOnDeath));
    kStream.SaveLinkID(m_pkSpawnModifier);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075BDF0 XB1.2.1 0x826582F8 PC1.2 0x00921430 PC1.1 0x007AF3E0 PC1.0 0x007AF4C0 XB1.0 ?.
bool NiPSysAgeDeathModifier::IsEqual(NiObject* pkObject)
{
    if (!NiPSysModifier::IsEqual(pkObject))
    {
        return false;
    }

    NiPSysAgeDeathModifier* pkDest = (NiPSysAgeDeathModifier*) pkObject;

    if (pkDest->m_bSpawnOnDeath != m_bSpawnOnDeath)
    {
        return false;
    }

    if ((pkDest->m_pkSpawnModifier && !m_pkSpawnModifier) ||
        (!pkDest->m_pkSpawnModifier && m_pkSpawnModifier) ||
        (pkDest->m_pkSpawnModifier && m_pkSpawnModifier &&
            !pkDest->m_pkSpawnModifier->IsEqual(m_pkSpawnModifier)))
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0075BFA0 XB1.2.1 0x826586F8 PC1.2 0x009215E0 PC1.1 0x007AF590 PC1.0 0x007AF690 XB1.0 ?.
void NiPSysAgeDeathModifier::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysModifier::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysAgeDeathModifier::ms_RTTI
        .GetName()));

    pkStrings->Add(NiGetViewerString("Spawn on Death", m_bSpawnOnDeath));
    const char* pcSpawnModifierName;
    if (m_pkSpawnModifier)
    {
        pcSpawnModifierName = m_pkSpawnModifier->GetName();
    }
    else
    {
        pcSpawnModifierName = "None";
    }
    pkStrings->Add(NiGetViewerString("Spawn Modifier", pcSpawnModifierName));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EC2C0 XB1.2.1 ? PC1.2 F0x0091C400 PC1.1 F0x00770820 PC1.0 0x007AF4B0 XB1.0 ?.
bool NiPSysAgeDeathModifier::RegisterStreamables(NiStream& kStream)
{
    return NiPSysModifier::RegisterStreamables(kStream);
}
