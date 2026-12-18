// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysColliderManager.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysCollider.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysColliderManager.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysData.h"
#include <new>
#include "SDK/BSMemory/MemoryHeap.h"

// INIT PC1.2.1 0x00A0F1F0 XB1.2.1 ? PC1.2 0x00A0B210 PC1.1 0x009E7E00 PC1.0 0x009D67D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B41944 XB1.2.1 0x82A86388 PC1.2 0x00BA62C8 PC1.1 0x00B66674 PC1.0 0x00B4C9F4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysColliderManager, NiPSysModifier);

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiPSysColliderManager::NiPSysColliderManager() : m_spColliders(0) {}

// Name src: EXE. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075A570 XB1.2.1 0x82656700 PC1.2 0x0091FB90 PC1.1 0x007ADCB0 PC1.0 0x007ADD60 XB1.0 ?.
void NiPSysColliderManager::Update(NiTime fTime, NiPSysData* pkData)
{
    // Set the resolve constants for all of the colliders
    if (m_spColliders && (pkData->GetNumParticles() > 0))
        m_spColliders->SetResolveConstants();

    for (unsigned short us = 0; us < pkData->GetNumParticles(); us++)
    {
        // Determine first collider, if it exists.
        NiPSysCollider* pkFirstCollider = NULL;
        NiTime fTimeStepStart = m_pkTarget->GetLastTime();
        NiTime fCollisionTime = fTime;
        if (m_spColliders)
        {
            pkFirstCollider = m_spColliders->Resolve(fTimeStepStart,
                fCollisionTime, pkData, us);
        }

        // Update first collider.
        if (pkFirstCollider)
        {
            pkFirstCollider->Update(fTime, pkData, us);
        }
        else
        {
            fCollisionTime = fTimeStepStart;
        }

        // Set the last update time of the particle to the collision time.
        pkData->GetParticleInfo()[us].m_fLastUpdate = fCollisionTime;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075A7B0 XB1.2.1 0x826569E8 PC1.2 0x0091FDF0 PC1.1 0x007ADEE0 PC1.0 0x007ADFB0 XB1.0 ?.
NiObject* NiPSysColliderManager::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysColliderManager* pkClone = new NiPSysColliderManager;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x007ADD50 PC1.0 0x007ADE00 XB1.0 ?.
void NiPSysColliderManager::CopyMembers(NiPSysColliderManager* dest,
    NiCloningProcess& cloning)
{
    NiPSysModifier::CopyMembers(dest, cloning);
    if (m_spColliders)
        dest->m_spColliders = static_cast<NiPSysCollider*>(
            m_spColliders->CreateClone(cloning));
    
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075A620 XB1.2.1 0x82656800 PC1.2 0x0091FC40 PC1.1 0x007ADDB0 PC1.0 0x007ADE60 XB1.0 ?.
void NiPSysColliderManager::ProcessClone(NiCloningProcess& kCloning)
{
    NiPSysModifier::ProcessClone(kCloning);

    if (m_spColliders)
    {
        m_spColliders->ProcessClone(kCloning);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075A650 XB1.2.1 0x82656A78 PC1.2 0x0091FC70 PC1.1 0x007ADDD0 PC1.0 0x007ADE80 XB1.0 ?.
NiObject* NiPSysColliderManager::CreateObject()
{
    return new NiPSysColliderManager;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075A220 XB1.2.1 0x826561F8 PC1.2 0x0091F860 PC1.1 0x007ADC80 PC1.0 0x007ADD30 XB1.0 ?.
void NiPSysColliderManager::LoadBinary(NiStream& kStream)
{
    NiPSysModifier::LoadBinary(kStream);

    kStream.ReadLinkID();   // m_spColliders
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075A680 XB1.2.1 0x82656858 PC1.2 0x0091FCA0 PC1.1 0x007ADE00 PC1.0 0x007ADEB0 XB1.0 ?.
void NiPSysColliderManager::LinkObject(NiStream& kStream)
{
    NiPSysModifier::LinkObject(kStream);

    m_spColliders = (NiPSysCollider*) kStream.GetObjectFromLinkID();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (-{; -}; -{; -}).
// FUNCTION PC1.2.1 0x0075A6E0 XB1.2.1 ? PC1.2 F0x0091FD00 PC1.1 0x007ADE60 PC1.0 F0x007ADF10 XB1.0 ?.
bool NiPSysColliderManager::RegisterStreamables(NiStream& kStream)
{
    if (!NiPSysModifier::RegisterStreamables(kStream)) return false;
    if (m_spColliders) m_spColliders->RegisterStreamables(kStream);
    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0075A3A0 XB1.2.1 ? PC1.2 F0x0091FD30 PC1.1 F0x007ADA90 PC1.0 F0x007ADF40 XB1.0 ?.
void NiPSysColliderManager::SaveBinary(NiStream& kStream)
{
    NiPSysModifier::SaveBinary(kStream);
    kStream.SaveLinkID(m_spColliders);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075A710 XB1.2.1 0x826568A8 PC1.2 0x0091FD50 PC1.1 0x007ADE90 PC1.0 0x007ADF60 XB1.0 ?.
bool NiPSysColliderManager::IsEqual(NiObject* pkObject)
{
    if (!NiPSysModifier::IsEqual(pkObject))
    {
        return false;
    }

    NiPSysColliderManager* pkDest = (NiPSysColliderManager*) pkObject;

    if ((m_spColliders && !pkDest->m_spColliders) ||
        (!m_spColliders && pkDest->m_spColliders) ||
        (m_spColliders && pkDest->m_spColliders &&
            !m_spColliders->IsEqual(pkDest->m_spColliders)))
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0075A810 XB1.2.1 0x82656AE8 PC1.2 0x0091FE50 PC1.1 0x007ADF40 PC1.0 0x007AE010 XB1.0 ?.
void NiPSysColliderManager::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysModifier::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysColliderManager::ms_RTTI
        .GetName()));

    m_spColliders->GetViewerStrings(pkStrings);
}

// FUNCTION PC1.2.1 0x0075A760 XB1.2.1 ? PC1.2 0x0091FDA0 PC1.1 0x007ADB60 PC1.0 0x007ADC10 XB1.0 ?.
