// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiLookAtController.cpp).
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiLookAtController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"

// INIT PC1.2.1 0x00A059A0 XB1.2.1 ? PC1.2 0x00A12A20 PC1.1 0x009E1620 PC1.0 0x009CFFF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3DF34 XB1.2.1 0x82A86D3C PC1.2 0x00BA8D1C PC1.1 0x00B64AC4 PC1.0 0x00B4AE4C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiLookAtController, NiTimeController);

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiLookAtController::NiLookAtController() : m_pkLookAt(0)
{
    m_uFlags = 0;
    m_bComputeScaledTime = false;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DFFE0 XB1.2.1 0x82688918 PC1.2 0x0097C4C0 PC1.1 0x0077FC10 PC1.0 0x0077FDD0 XB1.0 ?.
void NiLookAtController::Update(NiTime fTime)
{
    if (!m_pkLookAt || !GetActive())
        return;

    // m_pkLookAt is assumed to have been updated before the LookAtController
    // is evaluated. If this assumption is violated then the LookAtController
    // will appear to be a frame behind in the animation.
    NiPoint3 kTargetWorldPos = m_pkLookAt->GetWorldTranslate();

    // pkTarget has not yet had its world data updated. We compute what the
    // world translation will be in here so that we can set kUp the rotation
    // correctly.
    NiMatrix3 kParentWorldRot;
    NiPoint3 kMyWorldPos;
    NiAVObject* pkTarget = (NiAVObject*) m_pTarget;
    NiNode* pkParent = pkTarget->GetParent();
    if (pkParent)
    {
        kParentWorldRot = pkParent->GetWorldRotate();
        kMyWorldPos = pkParent->GetWorldTranslate() + pkParent->GetWorldScale()*
            (kParentWorldRot*pkTarget->GetTranslate());
    }
    else
    {
        kParentWorldRot = NiMatrix3::IDENTITY;
        kMyWorldPos = pkTarget->GetTranslate();
    }
    
    NiMatrix3 kRot;
    NiPoint3 kAt = kTargetWorldPos - kMyWorldPos;
    if (kAt.SqrLength() < 0.001f)
    {
        // We have zero vector so don't update the transform
        kRot.MakeIdentity();
    }
    else    
    {
        NiPoint3 kUp, kRight;
        float fDot;

        kAt.Unitize();

        if (kAt.z < 1.001f && kAt.z > 0.999f)
        {
            // kUp & kAt are too close - use the Y axis as an alternate kUp
            kUp = NiPoint3::UNIT_Y;
            fDot = kAt.y;
        }
        else
        {
            kUp = NiPoint3::UNIT_Z;
            fDot = kAt.z;
        }

        // subtract off the component of 'kUp' in the 'kAt' direction
        kUp -= fDot*kAt;
        kUp.Unitize();

        if (!GetFlip())
            kAt = -kAt;

        kRight = kUp.Cross(kAt);

        switch (GetAxis())
        {
        case X:
            kRot.SetCol(0, kAt);
            kRot.SetCol(1, kUp);
            kRot.SetCol(2, -kRight);
            break;
        case Y:
            kRot.SetCol(0, kRight);
            kRot.SetCol(1, kAt);
            kRot.SetCol(2, -kUp);
            break;
        case Z:
            kRot.SetCol(0, kRight);
            kRot.SetCol(1, kUp);
            kRot.SetCol(2, kAt);
            break;
        }

        // kAt this point "kRot" is the desired world rotation. The next
        // line converts it into the model space rotation necessary to
        // result in the desired world space rotation.
        kRot = kParentWorldRot.TransposeTimes(kRot);
    }

    pkTarget->SetRotate(kRot);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiLookAtController::CopyMembers(NiLookAtController* dest,
    NiCloningProcess& kCloning)
{
    NiTimeController::CopyMembers(dest, kCloning);
    UInt16 flags = m_uFlags;
    dest->m_uFlags = flags;
    if (m_uFlags & 1)
        flags |= 1;
    else
        flags &= 0xFFFE;
    dest->m_uFlags = flags;
    UInt32 diff = static_cast<UInt8>(m_uFlags);
    diff ^= flags;
    UInt16* destFlags = &dest->m_uFlags;
    *destFlags ^= static_cast<UInt16>(diff & 6);
    dest->m_pkLookAt = m_pkLookAt;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E0490 XB1.2.1 0x82688C88 PC1.2 0x0097C980 PC1.1 0x007800C0 PC1.0 0x00780280 XB1.0 ?.
NiObject* NiLookAtController::CreateClone(NiCloningProcess& kCloning)
{
    NiLookAtController* pkCtrl = new NiLookAtController;
    CopyMembers(pkCtrl, kCloning);
    return pkCtrl;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (-assert(bCloned);; pkLookAt -> pkDest; -{; }pkLookAt -> pkDest).
// FUNCTION PC1.2.1 0x006E0550 XB1.2.1 0x82688888 PC1.2 0x0097CA40 PC1.1 0x00780170 PC1.0 0x00780330 XB1.0 ?.
void NiLookAtController::ProcessClone(NiCloningProcess& kCloning)
{
    NiTimeController::ProcessClone(kCloning);
    NiObject* pkClone;
    bool bCloned = kCloning.m_pkCloneMap->GetAt(this, pkClone);
    if (m_pkLookAt)
    {
        NiLookAtController* pkDest = (NiLookAtController*) pkClone;
        NiObject* pkClonedLookAt;
        bCloned = kCloning.m_pkCloneMap->GetAt(m_pkLookAt, pkClonedLookAt);
        if (!bCloned)
            pkClonedLookAt = m_pkLookAt;
        pkDest->m_pkLookAt = (NiAVObject*) pkClonedLookAt;
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E05B0 XB1.2.1 0x82688CF8 PC1.2 0x0097CAA0 PC1.1 0x007801D0 PC1.0 0x00780390 XB1.0 ?.
NiObject* NiLookAtController::CreateObject()
{
    return new NiLookAtController;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006E0630 XB1.2.1 0x82688D70 PC1.2 0x0097CB20 PC1.1 0x00780240 PC1.0 0x00780400 XB1.0 ?.
void NiLookAtController::LoadBinary(NiStream& kStream)
{
    NiTimeController::LoadBinary(kStream);
    if (kStream.GetFileVersion() < 0x0A000102)
        m_uFlags = static_cast<UInt16>((kStream.GetLastNiTimeControllerFlags() >> 5)
            & 0x00FF);
    else
        NiStreamLoadBinary(kStream, m_uFlags);

    kStream.ReadLinkID();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E03C0 XB1.2.1 0x82688698 PC1.2 0x0097C8A0 PC1.1 0x0077FFF0 PC1.0 0x007801B0 XB1.0 ?.
void NiLookAtController::LinkObject(NiStream& kStream)
{
    NiTimeController::LinkObject(kStream);

    m_pkLookAt = (NiAVObject*) kStream.GetObjectFromLinkID();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E03E0 XB1.2.1 0x826886E0 PC1.2 0x0097C8C0 PC1.1 0x00780010 PC1.0 0x007801D0 XB1.0 ?.
bool NiLookAtController::RegisterStreamables(NiStream& kStream)
{
    if (!NiTimeController::RegisterStreamables(kStream))
        return false;

    if (m_pkLookAt != NULL)
        m_pkLookAt->RegisterStreamables(kStream);

    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E06A0 XB1.2.1 0x82688E00 PC1.2 0x0097CB90 PC1.1 0x007802B0 PC1.0 0x00780470 XB1.0 ?.
void NiLookAtController::SaveBinary(NiStream& kStream)
{
    NiTimeController::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_uFlags);
    kStream.SaveLinkID(m_pkLookAt);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E0410 XB1.2.1 0x82688758 PC1.2 0x0097C8F0 PC1.1 0x00780040 PC1.0 0x00780200 XB1.0 ?.
bool NiLookAtController::IsEqual(NiObject* pkObject)
{
    if (!NiTimeController::IsEqual(pkObject))
        return false;

    NiLookAtController* pkControl = (NiLookAtController*) pkObject;

    if ((m_pkLookAt && !pkControl->m_pkLookAt) ||
         (!m_pkLookAt && pkControl->m_pkLookAt))
    {
        return false;
    }

    if (m_pkLookAt)
    {
        if (!m_pkLookAt->IsEqual(pkControl->m_pkLookAt))
            return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006E06F0 XB1.2.1 0x82688E78 PC1.2 0x0097CBE0 PC1.1 0x007802F0 PC1.0 0x007804B0 XB1.0 ?.
void NiLookAtController::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiTimeController::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiLookAtController::ms_RTTI.GetName()));
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x008B8350 XB1.2.1 ? PC1.2 0x0097C950 PC1.1 F0x00729940 PC1.0 F0x007796E0 XB1.0 ?.
bool NiLookAtController::TargetIsRequiredType() const
{
    return (m_pTarget && m_pTarget->IsKindOf(&NiAVObject::ms_RTTI));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool NiLookAtController::IsTransformController() const
{
    return true;
}
