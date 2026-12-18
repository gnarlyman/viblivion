// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiRollController.cpp).
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiRollController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A04C20 XB1.2.1 ? PC1.2 0x00A11CA0 PC1.1 0x009E08A0 PC1.0 0x009CF270 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3DBDC XB1.2.1 0x82A86CE4 PC1.2 0x00BA89C4 PC1.1 0x00B64770 PC1.0 0x00B4AAF8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiRollController, NiFloatController);

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006D91B0 XB1.2.1 0x82680BD0 PC1.2 0x00975780 PC1.1 0x00779470 PC1.0 0x00779710 XB1.0 ?.
void NiRollController::Update(NiTime fTime)
{
    if ( !m_pTarget || DontDoUpdate(fTime) )
        return;

    UInt32 uiNumKeys;
    NiAnimationKey::KeyType eType;
    UInt8 ucSize;
    void* pkKeys = GetAnim(uiNumKeys, eType, ucSize);
    float fRoll = NiFloatKey::GenInterp(m_fScaledTime, (NiFloatKey*)pkKeys, (NiFloatKey::KeyType)eType, uiNumKeys, m_uiLastIdx, ucSize);

    NiMatrix3 rot =
        static_cast<NiAVObject*>(m_pTarget)->GetLocalTransform().m_Rotate;
    NiMatrix3 roll;
    roll.MakeZRotation(-fRoll);
    rot = rot * roll;
    static_cast<NiAVObject*>(m_pTarget)->SetRotate(rot);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D9280 XB1.2.1 0x82680CB8 PC1.2 0x00975850 PC1.1 0x00779530 PC1.0 0x007797D0 XB1.0 ?.
NiObject* NiRollController::CreateClone(NiCloningProcess& kCloning)
{
    NiRollController* pCtrl = new NiRollController;
    CopyMembers(pCtrl, kCloning);
    return pCtrl;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D9310 XB1.2.1 0x82680D20 PC1.2 0x009758E0 PC1.1 0x007795B0 PC1.0 0x00779850 XB1.0 ?.
NiObject* NiRollController::CreateObject()
{
    return new NiRollController;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiRollController::CopyMembers(NiRollController* pkDest, NiCloningProcess& kCloning)
{
    NiFloatController::CopyMembers(pkDest, kCloning);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D9120 XB1.2.1 0x82680B18 PC1.2 0x009756F0 PC1.1 0x007793B0 PC1.0 0x00779620 XB1.0 ?.
void NiRollController::LoadBinary(NiStream& stream)
{
    NiFloatController::LoadBinary(stream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D9130 XB1.2.1 0x82680B20 PC1.2 0x00975700 PC1.1 0x007793C0 PC1.0 0x00779630 XB1.0 ?.
void NiRollController::LinkObject(NiStream& stream)
{
    NiFloatController::LinkObject(stream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D9140 XB1.2.1 0x82680B28 PC1.2 0x00975710 PC1.1 0x007793D0 PC1.0 0x00779640 XB1.0 ?.
bool NiRollController::RegisterStreamables(NiStream& stream)
{
    return NiFloatController::RegisterStreamables(stream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D9150 XB1.2.1 0x82680B30 PC1.2 0x00975720 PC1.1 0x007793E0 PC1.0 0x00779650 XB1.0 ?.
void NiRollController::SaveBinary(NiStream& stream)
{
    NiFloatController::SaveBinary(stream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D9160 XB1.2.1 0x82680B38 PC1.2 0x00975730 PC1.1 0x007793F0 PC1.0 0x00779660 XB1.0 ?.
bool NiRollController::IsEqual(NiObject* pObject)
{
    return NiFloatController::IsEqual(pObject);
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006D9390 XB1.2.1 0x82680D90 PC1.2 0x00975960 PC1.1 0x00779630 PC1.0 0x007798D0 XB1.0 ?.
void NiRollController::GetViewerStrings(NiViewerStringsArray* pStrings)
{
    NiTimeController::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiRollController::ms_RTTI.GetName()));
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x008B8350 XB1.2.1 ? PC1.2 F0x0097C950 PC1.1 F0x00729940 PC1.0 0x007796E0 XB1.0 ?.
bool NiRollController::TargetIsRequiredType() const
{
    return (m_pTarget && m_pTarget->IsKindOf(&NiAVObject::ms_RTTI));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool NiRollController::IsTransformController() const
{
    return true;
}

// Name src: EXE.
// FUNCTION PC1.2.1 F0x006D9180 XB1.2.1 ? PC1.2 F0x00975760 PC1.1 F0x00779440 PC1.0 F0x007796B0 XB1.0 ?.
// FUNCTION PC1.2.1 F0x006EC810 XB1.2.1 ? PC1.2 F0x00987020 PC1.1 0x00779460 PC1.0 0x007796D0 XB1.0 ?.
NiRollController::~NiRollController()
{
}
