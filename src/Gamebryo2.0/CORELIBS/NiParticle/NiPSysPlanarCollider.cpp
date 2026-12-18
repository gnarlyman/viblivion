// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysPlanarCollider.cpp).
#include <assert.h>
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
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
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysPlanarCollider.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysSpawnModifier.h"
#include <math.h>
#include <new>
#include "SDK/BSMemory/MemoryHeap.h"

// INIT PC1.2.1 0x00A0CC70 XB1.2.1 ? PC1.2 0x00A08C90 PC1.1 0x009E5880 PC1.0 0x009D4250 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B4104C XB1.2.1 ? PC1.2 0x00BA59D0 PC1.1 0x00B65D14 PC1.0 0x00B4C094 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysPlanarCollider, NiPSysCollider);

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static bool PlanarTransformDiffers(const NiTransform& left,
    const NiTransform& right)
{
    for (UInt32 row = 0; row < 3; ++row)
        for (UInt32 col = 0; col < 3; ++col)
            if (left.m_Rotate.GetEntry(row, col) !=
                right.m_Rotate.GetEntry(row, col)) return true;
    return left.m_Translate != right.m_Translate ||
        left.m_fScale != right.m_fScale;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007561F0 XB1.2.1 0x82651D18 PC1.2 0x0091B800 PC1.1 0x007A9A60 PC1.0 0x007A9BB0 XB1.0 ?.
NiPSysPlanarCollider::NiPSysPlanarCollider(float fBounce, bool bSpawnOnCollide, bool bDieOnCollide, NiPSysSpawnModifier* pkSpawnModifier, NiAVObject* pkColliderObj, float fWidth, float fHeight, NiPoint3 kXAxis, NiPoint3 kYAxis) :
    NiPSysCollider(fBounce, bSpawnOnCollide, bDieOnCollide, pkSpawnModifier),
    m_pkColliderObj(pkColliderObj), m_fWidth(fWidth), m_fHeight(fHeight),
    m_kXAxis(kXAxis), m_kYAxis(kYAxis), m_fHalfSqScaledWidth(0.5f),
    m_fHalfSqScaledHeight(0.5f), m_kPlane(NiPlane(NiPoint3::ZERO, 0.0f)),
    m_kPosition(NiPoint3::ZERO), m_kRotation(NiMatrix3::IDENTITY)
{
    m_kLastColliderTransform.MakeIdentity();
    m_kLastPSysTransform.MakeIdentity();
}

static const float gs_fEpsilon = 0.001f;

// FUNCTION PC1.2.1 F0x007562D0 XB1.2.1 ? PC1.2 F0x0091B8E0 PC1.1 F0x00811C70 PC1.0 F0x00811BC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B4101C XB1.2.1 ? PC1.2 0x00BA59A0 PC1.1 0x00B65CC4 PC1.0 0x00B4C044 XB1.0 ? `NiPSysPlanarCollider::Resolve'::`16'::sfCollisionEpsilon. Name src: Gamebryo 1.2.2.6
// GLOBAL PC1.2.1 0x00B41020 XB1.2.1 ? PC1.2 0x00BA59A4 PC1.1 0x00B65CC8 PC1.0 0x00B4C048 XB1.0 ? `NiPSysPlanarCollider::Resolve'::`16'::$S1. Name src: EXE
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+kDisplacementFromCenter;).
// FUNCTION PC1.2.1 0x00755790 XB1.2.1 0x826512A0 PC1.2 0x0091AD90 PC1.1 0x007A91C0 PC1.0 0x007A9280 XB1.0 ?.
NiPSysCollider* NiPSysPlanarCollider::Resolve(NiTime fInitialTime, NiTime& fCollisionTime, NiPSysData* pkData, UInt16 usCurParticle)
{
    bool bCollision = false;

    NiPoint3* pkParticlePos = &pkData->GetVertices()[usCurParticle];
    NiParticleInfo* pkCurParticle = &pkData->GetParticleInfo()
        [usCurParticle];

    float fDistToPlane = m_kPlane.Distance(*pkParticlePos);
    if (fDistToPlane < gs_fEpsilon && -fDistToPlane < gs_fEpsilon)
    {
        // Make sure collision point is inside rectangle
        NiPoint3 kDisplacementFromCenter;
        kDisplacementFromCenter = *pkParticlePos - m_kPosition;
        NiPoint3 kRotatedXAxis = m_kRotation * m_kXAxis;
        NiPoint3 kRotatedYAxis = m_kRotation * m_kYAxis;
        NiPoint3 kXComponent = (kRotatedXAxis * kDisplacementFromCenter) *
            kRotatedXAxis;
        NiPoint3 kYComponent = (kRotatedYAxis * kDisplacementFromCenter) *
            kRotatedYAxis;

        if (kXComponent.SqrLength() < m_fHalfSqScaledWidth &&
            kYComponent.SqrLength() < m_fHalfSqScaledHeight)
        {
            // Initially colliding with plane
            m_fCollisionTime = fCollisionTime = fInitialTime;
            m_kCollisionPoint = *pkParticlePos;

            // No other collisions can occur before this one
            return this;
        }
    }
    else
    {
        float fDeltaTime = fCollisionTime - fInitialTime;
        NiPoint3 kTravelDisplacement = 
            fDeltaTime * pkCurParticle->m_kVelocity;
        float fTravelDistAlongNormal = m_kPlane.GetNormal() * 
            kTravelDisplacement;
        float fSum = fDistToPlane + fTravelDistAlongNormal;
        if (NiAbs(fSum) < gs_fEpsilon)
        {
            fSum = 0.0f;
        }
        if (fDistToPlane * fSum < 0.0f)
        {
            // Collision with plane - test rectangle
            float fTimeToPlane = -fDistToPlane * fDeltaTime / 
                fTravelDistAlongNormal;

            assert (fTimeToPlane > 0.0f && fTimeToPlane < fDeltaTime);

            NiPoint3 kCollisionPoint = *pkParticlePos + 
                fTimeToPlane * pkCurParticle->m_kVelocity;

            // Make sure collision point is on same side of plane.  Since we
            // are on the backside of the plane due to floating point 
            // precision issues, we scale by 2 ^ -21.  This gives us
            // significant precision since IEEE 754 has 23 bits of mantissa
            // but also gives a small amount of error tolerance for
            // non-standard implementations like the PS2.
            static const float sfCollisionEpsilon = NiPow(2.0f, -21.0f);
            if (m_kPlane.Distance(kCollisionPoint) * fDistToPlane < 0.0f)
            {
                float fMaxValue = NiAbs(kCollisionPoint.x);
                if (NiAbs(kCollisionPoint.y) > fMaxValue)
                {
                    fMaxValue = NiAbs(kCollisionPoint.y);
                }
                if (NiAbs(kCollisionPoint.z) > fMaxValue)
                {
                    fMaxValue = NiAbs(kCollisionPoint.z);
                }

                if (fDistToPlane < 0.0f)
                {
                    kCollisionPoint -= fMaxValue * sfCollisionEpsilon *
                        m_kPlane.GetNormal();
                }
                else
                {
                    kCollisionPoint += fMaxValue * sfCollisionEpsilon *
                        m_kPlane.GetNormal();
                }
            }

            // Make sure collision point is inside rectangle
            NiPoint3 kDisplacementFromCenter = kCollisionPoint - m_kPosition;
            NiPoint3 kRotatedXAxis = m_kRotation * m_kXAxis;
            NiPoint3 kRotatedYAxis = m_kRotation * m_kYAxis;
            NiPoint3 kXComponent = (kRotatedXAxis * kDisplacementFromCenter) *
                kRotatedXAxis;
            NiPoint3 kYComponent = (kRotatedYAxis * kDisplacementFromCenter) *
                kRotatedYAxis;
            if (kXComponent.SqrLength() < m_fHalfSqScaledWidth &&
                kYComponent.SqrLength() < m_fHalfSqScaledHeight)
            {
                bCollision = true;

                m_fCollisionTime = fCollisionTime = fInitialTime +
                    fTimeToPlane;
                m_kCollisionPoint = kCollisionPoint;
            }
        }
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
// FUNCTION PC1.2.1 0x00755D90 XB1.2.1 0x826516B8 PC1.2 0x0091B390 PC1.1 0x007A9660 PC1.0 0x007A9720 XB1.0 ?.
void NiPSysPlanarCollider::Update(NiTime fTime, NiPSysData* pkData, UInt16 usCurParticle)
{
    NiParticleInfo* pkCurParticle = &pkData->GetParticleInfo()[usCurParticle];

    // Update velocity.
    float fDot = pkCurParticle->m_kVelocity * m_kPlane.GetNormal();
    NiPoint3 kOffset = fDot * m_kPlane.GetNormal();

    // If initially colliding, check velocity in direction of normal.
    // If it's too low, eliminate the velocity in that direction.
    if (m_fCollisionTime == fTime && fDot < gs_fEpsilon)
    {
        pkCurParticle->m_kVelocity -= kOffset;
    }
    else
    {
        pkCurParticle->m_kVelocity -= kOffset + kOffset;
        pkCurParticle->m_kVelocity *= m_fBounce;
    }

    NiPSysCollider::Update(fTime, pkData, usCurParticle);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00755EE0 XB1.2.1 0x82651788 PC1.2 0x0091B4F0 PC1.1 0x007A9760 PC1.0 0x007A9850 XB1.0 ?.
void NiPSysPlanarCollider::SetResolveConstants()
{
    // Only compute m_kPlane if it has never been computed or the collider
    // object's world transform has changed.
    if (m_kPlane == NiPlane(NiPoint3::ZERO, 0.0f) || (m_pkColliderObj &&
        (m_kLastColliderTransform != m_pkColliderObj->GetWorldTransform() ||
        m_kLastPSysTransform != m_pkManager->GetSystemPointer()
        ->GetWorldTransform())))
    {
        m_kPosition = NiPoint3::ZERO;
        m_kRotation = NiMatrix3::IDENTITY;
        NiPoint3 kNormal = m_kXAxis.Cross(m_kYAxis);
        kNormal.Unitize();
        float fScaledWidth = m_fWidth;
        float fScaledHeight = m_fHeight;

        if (m_pkColliderObj)
        {
            NiTransform kCollider = m_pkColliderObj->GetWorldTransform();
            NiTransform kPSys = m_pkManager->GetSystemPointer()
                ->GetWorldTransform();
            NiTransform kInvPSys;
            kPSys.Invert(kInvPSys);
            NiTransform kColliderToPSys = kInvPSys * kCollider;

            m_kPosition = kColliderToPSys.m_Translate;
            m_kRotation = kColliderToPSys.m_Rotate;
            kNormal = m_kRotation * kNormal;
            kNormal.Unitize();
            fScaledWidth *= kColliderToPSys.m_fScale;
            fScaledHeight *= kColliderToPSys.m_fScale;

            m_kLastColliderTransform = kCollider;
            m_kLastPSysTransform = kPSys;
        }

        // Find the half width and height because we will be useing distance
        // from the plane center not the total width.
        fScaledWidth *= 0.5f;
        fScaledHeight *= 0.5f;

        m_fHalfSqScaledWidth = fScaledWidth * fScaledWidth;
        m_fHalfSqScaledHeight = fScaledHeight * fScaledHeight;
        m_kPlane = NiPlane(kNormal, m_kPosition);
    }

    // Set the Resolve constants on the next collider
    if (m_spNext)
        m_spNext->SetResolveConstants();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00756320 XB1.2.1 0x82651E40 PC1.2 0x0091B930 PC1.1 0x007A9B40 PC1.0 0x007A9C90 XB1.0 ?.
NiObject* NiPSysPlanarCollider::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysPlanarCollider* pkClone = new NiPSysPlanarCollider;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name src: inferred. Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x82651218 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void NiPSysPlanarCollider::CopyMembers(NiPSysPlanarCollider* pkDest,
    NiCloningProcess& kCloning)
{
    NiPSysCollider::CopyMembers(pkDest, kCloning);
    pkDest->m_fWidth = m_fWidth;
    pkDest->m_fHeight = m_fHeight;
    pkDest->m_kXAxis = m_kXAxis;
    pkDest->m_kYAxis = m_kYAxis;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00754AC0 XB1.2.1 0x826500D0 PC1.2 F0x0091A080 PC1.1 F0x007A8540 PC1.0 0x007A9AC0 XB1.0 ?.
void NiPSysPlanarCollider::ProcessClone(NiCloningProcess& kCloning)
{
    NiPSysCollider::ProcessClone(kCloning);

    NiObject* pkClone;
    bool bCloned = kCloning.m_pkCloneMap->GetAt(this, pkClone);
    assert(bCloned);
    NiPSysPlanarCollider* pkDest = (NiPSysPlanarCollider*) pkClone;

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
// FUNCTION PC1.2.1 0x007563E0 XB1.2.1 0x82651EE0 PC1.2 0x0091B9F0 PC1.1 0x007A9C10 PC1.0 0x007A9D60 XB1.0 ?.
NiObject* NiPSysPlanarCollider::CreateObject()
{
    return new NiPSysPlanarCollider;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00756460 XB1.2.1 0x82651AE8 PC1.2 0x0091BA70 PC1.1 0x007A9C90 PC1.0 0x007A9DE0 XB1.0 ?.
void NiPSysPlanarCollider::LoadBinary(NiStream& kStream)
{
    NiPSysCollider::LoadBinary(kStream);

    kStream.ReadLinkID();   // m_pkColliderObj
    NiStreamLoadBinary(kStream, m_fWidth);
    NiStreamLoadBinary(kStream, m_fHeight);
    m_kXAxis.LoadBinary(kStream);
    m_kYAxis.LoadBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x00755EC0 XB1.2.1 ? PC1.2 0x0091B4C0 PC1.1 F0x007A8380 PC1.0 0x007A9820 XB1.0 ?.
void NiPSysPlanarCollider::LinkObject(NiStream& kStream)
{
    NiPSysCollider::LinkObject(kStream);
    m_pkColliderObj = static_cast<NiAVObject*>(kStream.GetObjectFromLinkID());
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00754950 XB1.2.1 0x8264FD18 PC1.2 0x0091B4E0 PC1.1 F0x007A83A0 PC1.0 0x007A9840 XB1.0 ?.
bool NiPSysPlanarCollider::RegisterStreamables(NiStream& kStream)
{
    return NiPSysCollider::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007564E0 XB1.2.1 0x82651B78 PC1.2 0x0091BAF0 PC1.1 0x007A9D00 PC1.0 0x007A9E50 XB1.0 ?.
void NiPSysPlanarCollider::SaveBinary(NiStream& kStream)
{
    NiPSysCollider::SaveBinary(kStream);

    kStream.SaveLinkID(m_pkColliderObj);
    NiStreamSaveBinary(kStream, m_fWidth);
    NiStreamSaveBinary(kStream, m_fHeight);
    m_kXAxis.SaveBinary(kStream);
    m_kYAxis.SaveBinary(kStream);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00756160 XB1.2.1 0x82651C18 PC1.2 0x0091B770 PC1.1 0x007A99D0 PC1.0 0x007A9B20 XB1.0 ?.
bool NiPSysPlanarCollider::IsEqual(NiObject* pkObject)
{
    if (!NiPSysCollider::IsEqual(pkObject))
    {
        return false;
    }

    NiPSysPlanarCollider* pkDest = (NiPSysPlanarCollider*) pkObject;

    if ((m_pkColliderObj && !pkDest->m_pkColliderObj) ||
        (!m_pkColliderObj && pkDest->m_pkColliderObj) ||
        (m_pkColliderObj && pkDest->m_pkColliderObj &&
            !m_pkColliderObj->IsEqual(pkDest->m_pkColliderObj)))
    {
        return false;
    }

    if (m_fWidth != pkDest->m_fWidth ||
        m_fHeight != pkDest->m_fHeight ||
        m_kXAxis != pkDest->m_kXAxis ||
        m_kYAxis != pkDest->m_kYAxis)
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00756560 XB1.2.1 0x82651F78 PC1.2 0x0091BB70 PC1.1 0x007A9D80 PC1.0 0x007A9ED0 XB1.0 ?.
void NiPSysPlanarCollider::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysCollider::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysPlanarCollider::ms_RTTI.GetName()));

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
    pkStrings->Add(NiGetViewerString("Width", m_fWidth));
    pkStrings->Add(NiGetViewerString("Height", m_fHeight));
    pkStrings->Add(m_kXAxis.GetViewerString("X-Axis"));
    pkStrings->Add(m_kYAxis.GetViewerString("Y-Axis"));
}
