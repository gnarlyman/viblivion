// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiTextureTransformController.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTextureTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"

// INIT PC1.2.1 0x00A04320 XB1.2.1 ? PC1.2 0x00A113A0 PC1.1 0x009DFFA0 PC1.0 0x009CE970 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3D9B4 XB1.2.1 0x82A86CAC PC1.2 0x00BA879C PC1.1 0x00B64518 PC1.0 0x00B4A8A0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiTextureTransformController, NiFloatInterpController);

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiTextureTransformController::NiTextureTransformController()
    : m_uiLastIdx(0), m_pkMap(0), m_bShaderMap(false), m_uiMapIndex(0),
      m_eMember(TT_TRANSLATE_U), m_pcCtlrID(0)
{
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTextureTransformController::ResetCtlrID()
{
    delete[] m_pcCtlrID;
    m_pcCtlrID = 0;
}

// Args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D7120 XB1.2.1 ? PC1.2 0x009737C0 PC1.1 0x00777320 PC1.0 0x007775B0 XB1.0 ?.
NiTextureTransformController::NiTextureTransformController(NiTexturingProperty* pkTarget, NiTexturingProperty::Map* pkMap, TransformMember eMember) : 
    m_eMember(eMember), m_pcCtlrID(NULL)
{
    m_uiLastIdx = 0;
    m_bShaderMap = false;
    m_uiMapIndex = 0;

    SetTarget(pkTarget);

    // Set the Shader Map and Map Index
    m_pkMap = pkMap;
    if (!pkMap)
    {
        ResetCtlrID();
        return;
    }
    if (!m_pTarget)
        return;
    NiTexturingProperty* target = static_cast<NiTexturingProperty*>(m_pTarget);
    for (UInt32 i = 0; i < target->GetMaps().m_usSize; ++i)
    {
        if (target->GetMaps().m_pBase[i] == m_pkMap)
        {
            m_bShaderMap = false;
            m_uiMapIndex = i;
            ResetCtlrID();
            return;
        }
    }
    for (UInt32 i = 0; i < target->GetShaderArrayCount(); ++i)
    {
        if (target->GetShaderMap(i) == m_pkMap)
        {
            m_bShaderMap = true;
            m_uiMapIndex = i;
            ResetCtlrID();
            return;
        }
    }
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00777180 PC1.0 0x00777410 XB1.0 ?.
NiTextureTransformController::~NiTextureTransformController()
{
    ResetCtlrID();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiTextureTransformController::CopyMembers(
    NiTextureTransformController* dest, NiCloningProcess& cloning)
{
    NiFloatInterpController::CopyMembers(dest, cloning);
    dest->m_uiLastIdx = m_uiLastIdx;
    dest->m_bShaderMap = m_bShaderMap;
    dest->m_uiMapIndex = m_uiMapIndex;
    dest->m_eMember = m_eMember;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D6EF0 XB1.2.1 0x8267E6E0 PC1.2 0x00973590 PC1.1 0x00776FE0 PC1.0 0x00777270 XB1.0 ?.
void NiTextureTransformController::GetTargetFloatValue(float& fValue)
{
    if (!SetInternalMap())
    {
        assert(false);  // you should never get here
        return;
    }

    // Get the Transform for this map
    NiTextureTransform* pkTransform = m_pkMap->GetTextureTransform();

    // Automatically create an Identity matrix if one isn't already there
    if (pkTransform == NULL)
    {
        assert(pkTransform != NULL);
        fValue = 0.0f;
        return;
    }

    NiPoint2 kPoint;

    switch(m_eMember)
    {
    case TT_TRANSLATE_U:
        kPoint = pkTransform->GetTranslate();
        fValue = kPoint.x;
        break;
    case TT_TRANSLATE_V:
        kPoint = pkTransform->GetTranslate();
        fValue = kPoint.y;
        break;
    case TT_ROTATE:
        fValue = pkTransform->GetRotate();
        break;
    case TT_SCALE_U:
        kPoint = pkTransform->GetScale();
        fValue = kPoint.x;
        break;
    case TT_SCALE_V:
        kPoint = pkTransform->GetScale();
        fValue = kPoint.y;
        break;
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006D6B20 XB1.2.1 0x8267E338 PC1.2 0x009731E0 PC1.1 0x00776C10 PC1.0 0x00776EA0 XB1.0 ?.
const char* NiTextureTransformController::GetCtlrID()
{
    if (m_pcCtlrID)
        return m_pcCtlrID;

    m_pcCtlrID = NiAlloc(char,50);
    switch(m_eMember)
    {
    case TT_TRANSLATE_U:
        NiSprintf(m_pcCtlrID, 50, "%d-%d-TT_TRANSLATE_U", (int)m_bShaderMap,
            m_uiMapIndex);
        break;
    case TT_TRANSLATE_V:
        NiSprintf(m_pcCtlrID, 50, "%d-%d-TT_TRANSLATE_V", (int)m_bShaderMap,
            m_uiMapIndex);
        break;
    case TT_ROTATE:
        NiSprintf(m_pcCtlrID, 50, "%d-%d-TT_ROTATE", (int)m_bShaderMap,
            m_uiMapIndex);
        break;
    case TT_SCALE_U:
        NiSprintf(m_pcCtlrID, 50, "%d-%d-TT_SCALE_U", (int)m_bShaderMap,
            m_uiMapIndex);
        break;
    case TT_SCALE_V:
        NiSprintf(m_pcCtlrID, 50, "%d-%d-TT_SCALE_V", (int)m_bShaderMap,
            m_uiMapIndex);
        break;
    }    
    return m_pcCtlrID;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D6C00 XB1.2.1 0x8267E1B8 PC1.2 0x009732C0 PC1.1 0x00776CF0 PC1.0 0x00776F80 XB1.0 ?.
void NiTextureTransformController::SetTarget(NiObjectNET* pkTarget)
{
    if (m_pTarget != pkTarget)
    {
        // Clear out cached map pointer
        m_pkMap = NULL;
    }

    NiTimeController::SetTarget(pkTarget);
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D7290 XB1.2.1 0x8267E828 PC1.2 0x00973930 PC1.1 0x00777430 PC1.0 0x007776C0 XB1.0 ?.
NiObject* NiTextureTransformController::CreateClone(NiCloningProcess& kCloning)
{
    NiTextureTransformController* pkCtrl =
        new NiTextureTransformController(0, 0, TT_TRANSLATE_U);
    CopyMembers(pkCtrl, kCloning);
    return pkCtrl;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D6FE0 XB1.2.1 0x8267E988 PC1.2 0x00973680 PC1.1 0x007771F0 PC1.0 0x00777480 XB1.0 ?.
void NiTextureTransformController::LoadBinary(NiStream& kStream)
{
    NiFloatInterpController::LoadBinary(kStream);

    NiBool kTemp;
    NiStreamLoadBinary(kStream, kTemp);
    m_bShaderMap = (kTemp != 0);

    NiStreamLoadBinary(kStream, m_uiMapIndex);
    NiStreamLoadEnum(kStream, m_eMember);

    // This code will replace the streaming code for the float data.
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        kStream.ReadLinkID();   // m_spFloatData
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D7090 XB1.2.1 0x8267EA58 PC1.2 0x00973730 PC1.1 0x007772A0 PC1.0 0x00777530 XB1.0 ?.
void NiTextureTransformController::SaveBinary(NiStream& kStream)
{
    NiFloatInterpController::SaveBinary(kStream);

    NiBool kTemp = m_bShaderMap;

    NiStreamSaveBinary(kStream, kTemp);
    NiStreamSaveBinary(kStream, m_uiMapIndex);
    NiStreamSaveEnum(kStream, m_eMember);

}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D6C40 XB1.2.1 0x8267E1D0 PC1.2 0x009732E0 PC1.1 0x00776D30 PC1.0 0x00776FC0 XB1.0 ?.
bool NiTextureTransformController::IsEqual(NiObject* pkObject)
{
    if (!NiFloatInterpController::IsEqual(pkObject))
        return false;

    NiTextureTransformController* pkCtrl = 
        (NiTextureTransformController*)pkObject;

    if (pkCtrl->m_uiLastIdx != m_uiLastIdx ||
        pkCtrl->m_bShaderMap != m_bShaderMap ||
        pkCtrl->m_uiMapIndex != m_uiMapIndex ||
        pkCtrl->m_eMember != m_eMember)
    {
        return false;
    }

    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E3250 XB1.2.1 0x82677228 PC1.2 F0x0096CFA0 PC1.1 0x007770C0 PC1.0 0x00777350 XB1.0 ?.
void NiTextureTransformController::LinkObject(NiStream& kStream)
{
    NiFloatInterpController::LinkObject(kStream);

    // This code will replace the streaming code for the float data.
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        NiFloatData* pkFloatData = (NiFloatData*) 
            kStream.GetObjectFromLinkID(); 
        m_spInterpolator = new NiFloatInterpolator(pkFloatData);
        m_spInterpolator->Collapse();
    }
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006D1B90 XB1.2.1 ? PC1.2 F0x0096C850 PC1.1 0x007771C0 PC1.0 0x00777450 XB1.0 ?.
bool NiTextureTransformController::InterpTargetIsCorrectType(NiObjectNET* pkTarget) const
{
    return NiTexturingProperty::IsKindOf(&NiTexturingProperty::ms_RTTI, pkTarget);
}

// Type location src: inferred.
struct Point2Temp : public NiPoint2
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Point2Temp(float a, float b)
    {
        x = a;
        y = b;
    }
};

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D6CE0 XB1.2.1 0x8267E4A0 PC1.2 0x00973380 PC1.1 0x00776DE0 PC1.0 0x00777070 XB1.0 ?.
void NiTextureTransformController::Update(NiTime fTime)
{
    if (GetManagerControlled())
    {
        m_fScaledTime = INVALID_TIME;
    }
    else if (DontDoUpdate(fTime) &&
        (!m_spInterpolator || !m_spInterpolator->AlwaysUpdate()))
    {
        return;
    }

    if (m_spInterpolator)
    {
        float fValue;
        if (m_spInterpolator->Update(m_fScaledTime, m_pTarget, fValue))
        {
            if (!SetInternalMap())
            {
                assert(false);  // you should never get here
                return;
            }

            // Get the Transform for this map
            NiTextureTransform* pkTransform = m_pkMap->GetTextureTransform();

            // Automatically create an Identity matrix if one isn't already there
            if (pkTransform == NULL)
            {
                pkTransform = new NiTextureTransform(NiPoint2(0.0f, 0.0f), 0.0f,
                    NiPoint2(1.0f, 1.0f), NiPoint2(0.5f, 0.5f), 
                    NiTextureTransform::MAYA_TRANSFORM);
                m_pkMap->SetTextureTransform(pkTransform);
            }

            NiPoint2 kPoint;

            switch(m_eMember)
            {
            case TT_TRANSLATE_U:
                kPoint = pkTransform->GetTranslate();
                kPoint.x = fValue;
                pkTransform->SetTranslate(kPoint);
                break;
            case TT_TRANSLATE_V:
                kPoint = pkTransform->GetTranslate();
                kPoint.y = fValue;
                pkTransform->SetTranslate(kPoint);
                break;
            case TT_ROTATE:
                pkTransform->SetRotate(fValue);
                break;
            case TT_SCALE_U:
                kPoint = pkTransform->GetScale();
                kPoint.x = fValue;
                pkTransform->SetScale(kPoint);
                break;
            case TT_SCALE_V:
                kPoint = pkTransform->GetScale();
                kPoint.y = fValue;
                pkTransform->SetScale(kPoint);
                break;
            }
        }
    }
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006D7390 XB1.2.1 0x8267EAF8 PC1.2 0x00973A30 PC1.1 0x00777510 PC1.0 0x007777A0 XB1.0 ?.
void NiTextureTransformController::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiFloatInterpController::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(
        NiTextureTransformController::ms_RTTI.GetName()));
}

// FUNCTION PC1.2.1 0x006D7250 XB1.2.1 0x8267E7B8 PC1.2 0x009738F0 PC1.1 0x00777410 PC1.0 0x007776A0 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D7320 XB1.2.1 0x8267E8E8 PC1.2 0x009739C0 PC1.1 0x007774B0 PC1.0 0x00777740 XB1.0 ?.
NiObject* NiTextureTransformController::CreateObject()
{
    return new NiTextureTransformController(0, 0, TT_TRANSLATE_U);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D6C20 XB1.2.1 ? PC1.2 F0x0097CF40 PC1.1 0x00776D10 PC1.0 0x00776FA0 XB1.0 ?.
bool NiTextureTransformController::RegisterStreamables(NiStream& kStream)
{
    if (!NiFloatInterpController::RegisterStreamables(kStream))
        return false;

    return true;
}
