// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysCollider.cpp).
#include <assert.h>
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
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysSpawnModifier.h"

// INIT PC1.2.1 0x00A104E0 XB1.2.1 ? PC1.2 0x00A0C500 PC1.1 0x009EB7D0 PC1.0 0x009DA180 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B41ECC XB1.2.1 0x82A863D8 PC1.2 0x00BA684C PC1.1 0x00B67620 PC1.0 0x00B4D9A0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysCollider, NiObject);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075ECB0 XB1.2.1 0x8265B8C0 PC1.2 0x00924260 PC1.1 0x00811950 PC1.0 0x008118A0 XB1.0 ?.
NiPSysCollider::NiPSysCollider(float fBounce, bool bSpawnOnCollide, bool bDieOnCollide, NiPSysSpawnModifier* pkSpawnModifier) :
    m_fBounce(fBounce), m_bSpawnOnCollide(bSpawnOnCollide),
    m_bDieOnCollide(bDieOnCollide), m_pkSpawnModifier(pkSpawnModifier),
    m_kCollisionPoint(NiPoint3::ZERO), m_fCollisionTime(0.0f),
    m_pkManager(NULL), m_spNext(NULL)
{
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075ED20 XB1.2.1 0x8265B460 PC1.2 0x009242D0 PC1.1 0x008119C0 PC1.0 0x00811910 XB1.0 ?.
NiPSysCollider* NiPSysCollider::Resolve(NiTime fInitialTime, NiTime& fCollisionTime, NiPSysData* pkData, UInt16 usCurParticle)
{
    // Check other colliders.
    if (m_spNext)
    {
        // Test other collisions
        NiPSysCollider* pkResult = m_spNext->Resolve(fInitialTime,
            fCollisionTime, pkData, usCurParticle);
        if (pkResult)
        {
            // Other collision happened first
            return pkResult;
        }
    }

    return NULL;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075EC40 XB1.2.1 0x8265B4A8 PC1.2 0x009241F0 PC1.1 0x008118E0 PC1.0 0x00811830 XB1.0 ?.
void NiPSysCollider::Update(NiTime fTime, NiPSysData* pkData, UInt16 usCurParticle)
{
    // Update particle position.
    pkData->GetVertices()[usCurParticle] = m_kCollisionPoint;

    if (m_bSpawnOnCollide && m_pkSpawnModifier)
    {
        m_pkSpawnModifier->SpawnParticles(fTime, m_fCollisionTime,
            usCurParticle, m_pkManager->GetSystemPointer());
    }

    if (m_bDieOnCollide)
    {
        pkData->RemoveParticle(usCurParticle);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075ED50 XB1.2.1 0x8265B558 PC1.2 0x00924300 PC1.1 0x008119F0 PC1.0 0x00811940 XB1.0 ?.
void NiPSysCollider::CopyMembers(NiPSysCollider* pkDest, NiCloningProcess& kCloning)
{
    NiObject::CopyMembers(pkDest, kCloning);

    pkDest->m_fBounce = m_fBounce;
    pkDest->m_bSpawnOnCollide = m_bSpawnOnCollide;
    pkDest->m_bDieOnCollide = m_bDieOnCollide;

    if (m_spNext)
    {
        pkDest->m_spNext = (NiPSysCollider*) m_spNext->CreateClone(kCloning);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075EDA0 XB1.2.1 0x8265B5C0 PC1.2 0x00924350 PC1.1 0x00811A70 PC1.0 0x008119C0 XB1.0 ?.
void NiPSysCollider::ProcessClone(NiCloningProcess& kCloning)
{
    NiObject::ProcessClone(kCloning);

    NiObject* pkClone;
    bool bCloned = kCloning.m_pkCloneMap->GetAt(this, pkClone);
    assert(bCloned);
    NiPSysCollider* pkDest = (NiPSysCollider*) pkClone;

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

    if (m_pkManager)
    {
        bCloned = kCloning.m_pkCloneMap->GetAt(m_pkManager, pkClone);
        if (bCloned)
        {
            pkDest->m_pkManager = (NiPSysColliderManager*) pkClone;
        }
        else
        {
            pkDest->m_pkManager = m_pkManager;
        }
    }

    if (m_spNext)
    {
        m_spNext->ProcessClone(kCloning);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075EFA0 XB1.2.1 0x8265B9B0 PC1.2 0x00924550 PC1.1 0x00811CA0 PC1.0 0x00811BF0 XB1.0 ?.
void NiPSysCollider::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_fBounce);
    NiBool bSpawnOnCollide;
    NiStreamLoadBinary(kStream, bSpawnOnCollide);
    m_bSpawnOnCollide = (bSpawnOnCollide == 0) ? false : true;
    NiBool bDieOnCollide;
    NiStreamLoadBinary(kStream, bDieOnCollide);
    m_bDieOnCollide = (bDieOnCollide == 0) ? false : true;
    kStream.ReadLinkID();   // m_pkSpawnModifier

    kStream.ReadLinkID();   // m_pkManager
    kStream.ReadLinkID();   // m_spNext
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075EE30 XB1.2.1 0x8265B678 PC1.2 0x009243E0 PC1.1 0x00811B00 PC1.0 0x00811A50 XB1.0 ?.
void NiPSysCollider::LinkObject(NiStream& kStream)
{
    NiObject::LinkObject(kStream);

    m_pkSpawnModifier = (NiPSysSpawnModifier*) kStream.GetObjectFromLinkID();

    m_pkManager = (NiPSysColliderManager*) kStream.GetObjectFromLinkID();
    m_spNext = (NiPSysCollider*) kStream.GetObjectFromLinkID();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075EEA0 XB1.2.1 0x8265B6E8 PC1.2 0x00924450 PC1.1 0x00811B70 PC1.0 0x00811AC0 XB1.0 ?.
bool NiPSysCollider::RegisterStreamables(NiStream& kStream)
{
    if (!NiObject::RegisterStreamables(kStream))
    {
        return false;
    }

    if (m_spNext)
    {
        m_spNext->RegisterStreamables(kStream);
    }

    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075F050 XB1.2.1 0x8265BA88 PC1.2 0x00924600 PC1.1 0x00811D50 PC1.0 0x00811CA0 XB1.0 ?.
void NiPSysCollider::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_fBounce);
    NiStreamSaveBinary(kStream, NiBool(m_bSpawnOnCollide));
    NiStreamSaveBinary(kStream, NiBool(m_bDieOnCollide));
    kStream.SaveLinkID(m_pkSpawnModifier);

    kStream.SaveLinkID(m_pkManager);
    kStream.SaveLinkID(m_spNext);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075EED0 XB1.2.1 0x8265B758 PC1.2 0x00924480 PC1.1 0x00811BA0 PC1.0 0x00811AF0 XB1.0 ?.
bool NiPSysCollider::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
    {
        return false;
    }

    NiPSysCollider* pkDest = (NiPSysCollider*) pkObject;

    if (m_fBounce != pkDest->m_fBounce ||
        m_bSpawnOnCollide != pkDest->m_bSpawnOnCollide ||
        m_bDieOnCollide != pkDest->m_bDieOnCollide)
    {
        return false;
    }

    if ((m_pkSpawnModifier && !pkDest->m_pkSpawnModifier) ||
        (!m_pkSpawnModifier && pkDest->m_pkSpawnModifier) ||
        (m_pkSpawnModifier && pkDest->m_pkSpawnModifier &&
            !m_pkSpawnModifier->IsEqual(pkDest->m_pkSpawnModifier)))
    {
        return false;
    }

    if ((m_pkManager && !pkDest->m_pkManager) ||
        (!m_pkManager && pkDest->m_pkManager))
    {
        return false;
    }

    if ((m_spNext && !pkDest->m_spNext) ||
        (!m_spNext && pkDest->m_spNext) ||
        (m_spNext && pkDest->m_spNext &&
            !m_spNext->IsEqual(pkDest->m_spNext)))
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0075F110 XB1.2.1 0x8265BB78 PC1.2 0x009246C0 PC1.1 0x00811E00 PC1.0 0x00811D50 XB1.0 ?.
void NiPSysCollider::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiObject::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysCollider::ms_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("Bounce", m_fBounce));
    pkStrings->Add(NiGetViewerString("Spawn on Collide", m_bSpawnOnCollide));
    pkStrings->Add(NiGetViewerString("Die on Collide", m_bDieOnCollide));
    const char* pcSpawnModifier;
    if (m_pkSpawnModifier)
    {
        pcSpawnModifier = m_pkSpawnModifier->GetName();
    }
    else
    {
        pcSpawnModifier = "None";
    }
    pkStrings->Add(NiGetViewerString("Spawn Modifier", pcSpawnModifier));

    pkStrings->Add(NiGetViewerString("Manager", m_pkManager));

    if (m_spNext)
    {
        m_spNext->GetViewerStrings(pkStrings);
    }
}

// FUNCTION PC1.2.1 0x007562D0 XB1.2.1 0x8265B960 PC1.2 0x0091B8E0 PC1.1 0x00811C70 PC1.0 0x00811BC0 XB1.0 ?.
