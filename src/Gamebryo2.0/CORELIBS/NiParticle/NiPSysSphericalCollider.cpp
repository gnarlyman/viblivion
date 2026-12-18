// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysSphericalCollider.cpp).
#include <assert.h>
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysColliderManager.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysData.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysSphericalCollider.h"
#include <math.h>
#include <new>
#include "SDK/BSMemory/MemoryHeap.h"

// INIT PC1.2.1 0x00A0C630 XB1.2.1 ? PC1.2 0x00A08650 PC1.1 0x009E5240 PC1.0 0x009D3C10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40ED0 XB1.2.1 0x82A862A8 PC1.2 0x00BA5854 PC1.1 0x00B65B7C PC1.0 0x00B4BEFC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysSphericalCollider, NiPSysCollider);

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static bool SphereTransformDiffers(const NiTransform& left,
    const NiTransform& right)
{
    for (UInt32 row = 0; row < 3; ++row)
        for (UInt32 col = 0; col < 3; ++col)
            if (left.m_Rotate.GetEntry(row, col) !=
                right.m_Rotate.GetEntry(row, col)) return true;
    return left.m_Translate.x != right.m_Translate.x ||
        left.m_Translate.y != right.m_Translate.y ||
        left.m_Translate.z != right.m_Translate.z ||
        left.m_fScale != right.m_fScale;
}


// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00754B20 XB1.2.1 0x82650410 PC1.2 0x0091A0E0 PC1.1 0x007A85A0 PC1.0 0x007A8660 XB1.0 ?.
NiPSysSphericalCollider::NiPSysSphericalCollider(
    float fBounce, bool bSpawnOnCollide, bool bDieOnCollide,
    NiPSysSpawnModifier* pkSpawnModifier, NiAVObject* pkColliderObj,
    float fRadius)
    : NiPSysCollider(fBounce, bSpawnOnCollide, bDieOnCollide, pkSpawnModifier),
      m_pkColliderObj(pkColliderObj), m_fRadius(1.0f),
      m_fRadiusSq(1.0f), m_kPosition(NiPoint3::ZERO)
{
    if (fRadius >= 0.0f)
        m_fRadius = fRadius;
    float negativeMax = -NI_INFINITY;
    NiPoint3 invalid;
    invalid.x = negativeMax;
    invalid.y = negativeMax;
    invalid.z = negativeMax;
    m_kLastPSysTransform.m_Translate = invalid;
    m_kLastColliderTransform.m_Translate = invalid;
    m_kLastPSysTransform.m_Rotate = NiMatrix3::ZERO;
    m_kLastColliderTransform.m_Rotate = m_kLastPSysTransform.m_Rotate;
    float invalidScale = -NI_INFINITY;
    m_kLastPSysTransform.m_fScale = invalidScale;
    m_kLastColliderTransform.m_fScale = invalidScale;
}

static const float gs_fEpsilon = 0.001f;

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x007562D0 XB1.2.1 ? PC1.2 F0x0091B8E0 PC1.1 0x007A86A0 PC1.0 0x007A8760 XB1.0 ?.
// FUNCTION PC1.2.1 0x00754540 XB1.2.1 0x8264FDE8 PC1.2 0x00919B10 PC1.1 0x007A8080 PC1.0 0x007A81D0 XB1.0 ?.
NiPSysCollider* NiPSysSphericalCollider::Resolve(NiTime fInitialTime, NiTime& fCollisionTime, NiPSysData* pkData, UInt16 usCurParticle)
{
    bool bCollision = false;

    NiPoint3* pkParticlePos = &pkData->GetVertices()[usCurParticle];
    NiParticleInfo* pkCurParticle = &pkData->GetParticleInfo()[usCurParticle];

    // Check for initial position
    NiPoint3 kCurrentDisplacement = *pkParticlePos - m_kPosition;
    float fCurrentDistSq = kCurrentDisplacement.SqrLength();
    float fDiff = fCurrentDistSq - m_fRadiusSq;
    bool bInsideSphere = -fDiff > gs_fEpsilon;
    if (bInsideSphere || fDiff > gs_fEpsilon)
    {
        // Initially inside or outside sphere
        float fTime = -(pkCurParticle->m_kVelocity * kCurrentDisplacement);

        if (bInsideSphere || fTime > 0)
        {
            float fSpeedSq = pkCurParticle->m_kVelocity.SqrLength();
            fTime /= fSpeedSq;

            NiPoint3 kClosestDisplacement = *pkParticlePos + 
                fTime * pkCurParticle->m_kVelocity - m_kPosition;

            float fClosestDistSq = kClosestDisplacement.SqrLength();
            if (bInsideSphere || fClosestDistSq < m_fRadiusSq)
            {
                float fHalfChordDistSq = m_fRadiusSq - fClosestDistSq;

                if (bInsideSphere)
                    fTime += NiSqrt(fHalfChordDistSq / fSpeedSq);
                else
                    fTime -= NiSqrt(fHalfChordDistSq / fSpeedSq);

                if (fTime < fCollisionTime - fInitialTime)
                {
                    bCollision = true;
                    m_fCollisionTime = fCollisionTime = fInitialTime + fTime;

                    // Calculate collision Point
                    m_kCollisionPoint = *pkParticlePos +
                        fTime * pkCurParticle->m_kVelocity;

                }
            }
        }
    }
    else
    {
        // Do nothing - particle was likely spawned here
    }

    NiPSysCollider* pkResult = NiPSysCollider::Resolve(fInitialTime,
        fCollisionTime, pkData, usCurParticle);
    if (pkResult)
    {
        // Other collision happened first.
        return pkResult;
    }

    return (bCollision ? this : NULL);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00754810 XB1.2.1 ? PC1.2 0x00919DE0 PC1.1 0x007A8290 PC1.0 0x007A83E0 XB1.0 ?.
void NiPSysSphericalCollider::Update(NiTime fTime, NiPSysData* pkData, UInt16 usCurParticle)
{
    NiParticleInfo* pkCurParticle = &pkData->GetParticleInfo()[usCurParticle];

    // Update velocity.
    NiPoint3 kNormal = (m_kCollisionPoint - m_kPosition) / m_fScaledRadius;

    float fDot = pkCurParticle->m_kVelocity * kNormal;
    NiPoint3 kOffset = fDot * kNormal;
    pkCurParticle->m_kVelocity -= kOffset + kOffset;
    pkCurParticle->m_kVelocity *= m_fBounce;

    NiPSysCollider::Update(fTime, pkData, usCurParticle);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007549C0 XB1.2.1 0x826501B8 PC1.2 0x00919F80 PC1.1 0x007A8440 PC1.0 0x007A8560 XB1.0 ?.
void NiPSysSphericalCollider::SetResolveConstants()
{
    // Only compute variables if the collider object's world transform has
    // changed.
    if (m_kLastColliderTransform != m_pkColliderObj->GetWorldTransform() ||
        m_kLastPSysTransform != m_pkManager->GetSystemPointer()
        ->GetWorldTransform())
    {
        NiTransform kCollider;
        if (m_pkColliderObj)
        {
            kCollider = m_pkColliderObj->GetWorldTransform();
        }
        else
        {
            kCollider.MakeIdentity();
        }

        NiTransform kPSys = m_pkManager->GetSystemPointer()
            ->GetWorldTransform();
        NiTransform kInvPSys;
        kPSys.Invert(kInvPSys);
        NiTransform kColliderToPSys = kInvPSys * kCollider;

        m_kPosition = kColliderToPSys.m_Translate;
        m_fScaledRadius = kColliderToPSys.m_fScale * m_fRadius;
        m_fRadiusSq = m_fScaledRadius * m_fScaledRadius;

        m_kLastPSysTransform = kPSys;
        m_kLastColliderTransform = kCollider;
    }

    // Set the Resolve constants on the next collider
    if (m_spNext)
        m_spNext->SetResolveConstants();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00754C30 XB1.2.1 0x82650540 PC1.2 0x0091A1F0 PC1.1 0x007A86C0 PC1.0 0x007A8780 XB1.0 ?.
NiObject* NiPSysSphericalCollider::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysSphericalCollider* pkClone = new NiPSysSphericalCollider;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiPSysSphericalCollider::CopyMembers(NiPSysSphericalCollider* dest,
    NiCloningProcess& cloning)
{
    NiPSysCollider::CopyMembers(dest, cloning);
    dest->m_fRadius = m_fRadius;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00754C80 XB1.2.1 0x826505B8 PC1.2 0x0091A240 PC1.1 0x007A8710 PC1.0 0x007A87D0 XB1.0 ?.
NiObject* NiPSysSphericalCollider::CreateObject()
{
    return new NiPSysSphericalCollider;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00754CB0 XB1.2.1 0x82650318 PC1.2 0x0091A270 PC1.1 0x007A8740 PC1.0 0x007A8800 XB1.0 ?.
void NiPSysSphericalCollider::LoadBinary(NiStream& kStream)
{
    NiPSysCollider::LoadBinary(kStream);

    kStream.ReadLinkID();   // m_pkColliderObj
    if (kStream.GetFileVersion() >= NiStream::GetVersion(10, 0, 1, 19))
    {
        NiStreamLoadBinary(kStream, m_fRadius);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00754D00 XB1.2.1 0x82650398 PC1.2 0x0091A2C0 PC1.1 0x007A8790 PC1.0 0x007A8850 XB1.0 ?.
void NiPSysSphericalCollider::SaveBinary(NiStream& kStream)
{
    NiPSysCollider::SaveBinary(kStream);

    kStream.SaveLinkID(m_pkColliderObj);
    NiStreamSaveBinary(kStream, m_fRadius);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00754960 XB1.2.1 0x8264FD20 PC1.2 0x00919F20 PC1.1 0x007A83B0 PC1.0 0x007A84D0 XB1.0 ?.
bool NiPSysSphericalCollider::IsEqual(NiObject* pkObject)
{
    if (!NiPSysCollider::IsEqual(pkObject))
    {
        return false;
    }

    NiPSysSphericalCollider* pkDest = (NiPSysSphericalCollider*) pkObject;

    if ((m_pkColliderObj && !pkDest->m_pkColliderObj) ||
        (!m_pkColliderObj && pkDest->m_pkColliderObj) ||
        (m_pkColliderObj && pkDest->m_pkColliderObj &&
            !m_pkColliderObj->IsEqual(pkDest->m_pkColliderObj)))
    {
        return false;
    }

    if (m_fRadius != pkDest->m_fRadius)
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00754D50 XB1.2.1 0x82650618 PC1.2 0x0091A310 PC1.1 0x007A87D0 PC1.0 0x007A8890 XB1.0 ?.
void NiPSysSphericalCollider::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysCollider::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysSphericalCollider::ms_RTTI
        .GetName()));

    const char* pcColliderObj;
    if (m_pkColliderObj)
    {
        pcColliderObj = m_pkColliderObj->GetName();
    }
    else
    {
        pcColliderObj = "None";
    }
    pkStrings->Add(NiGetViewerString("Collider Object", pcColliderObj));
    pkStrings->Add(NiGetViewerString("Radius", m_fRadius));
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00754AC0 XB1.2.1 ? PC1.2 0x0091A080 PC1.1 0x007A8540 PC1.0 F0x007A9AC0 XB1.0 ?.
void NiPSysSphericalCollider::ProcessClone(NiCloningProcess& kCloning)
{
    NiPSysCollider::ProcessClone(kCloning);

    NiObject* pkClone;
    bool bCloned = kCloning.m_pkCloneMap->GetAt(this, pkClone);
    assert(bCloned);
    NiPSysSphericalCollider* pkDest = (NiPSysSphericalCollider*) pkClone;

    if (m_pkColliderObj)
    {
        bCloned = kCloning.m_pkCloneMap->GetAt(m_pkColliderObj, pkClone);
        if (bCloned)
        {
            pkDest->m_pkColliderObj = (NiAVObject*) pkClone;
        }
        else
        {
            pkDest->m_pkColliderObj = m_pkColliderObj;
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00755EC0 XB1.2.1 0x8264FCD0 PC1.2 F0x0091B4C0 PC1.1 0x007A8380 PC1.0 F0x007A9820 XB1.0 ?.
void NiPSysSphericalCollider::LinkObject(NiStream& kStream)
{
    NiPSysCollider::LinkObject(kStream);

    m_pkColliderObj = (NiAVObject*) kStream.GetObjectFromLinkID();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00754950 XB1.2.1 ? PC1.2 F0x0091B4E0 PC1.1 0x007A83A0 PC1.0 F0x007A9840 XB1.0 ?.
bool NiPSysSphericalCollider::RegisterStreamables(NiStream& kStream)
{
    return NiPSysCollider::RegisterStreamables(kStream);
}
