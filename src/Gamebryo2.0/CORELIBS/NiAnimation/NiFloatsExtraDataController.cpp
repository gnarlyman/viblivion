// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiFloatsExtraDataController.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiExtraDataController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatsExtraDataController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatsExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <string.h>

// INIT PC1.2.1 0x00A062A0 XB1.2.1 ? PC1.2 0x00A13320 PC1.1 0x009E1F20 PC1.0 0x009D08F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3E1AC XB1.2.1 0x82A86D70 PC1.2 0x00BA8F94 PC1.1 0x00B64D10 PC1.0 0x00B4B098 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiFloatsExtraDataController, NiExtraDataController);

namespace
{
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiFloatInterpolator* DynamicCastFloat(NiInterpolator* object)
{
    if (!object)
        return 0;
    bool isKind = object->IsKindOf(&NiFloatInterpolator::ms_RTTI);
    return isKind ? static_cast<NiFloatInterpolator*>(object) : 0;
}
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x007829C0 PC1.0 0x00782BF0 XB1.0 ?.
NiFloatsExtraDataController::~NiFloatsExtraDataController()
{
    delete[] m_pcCtlrID;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E2CB0 XB1.2.1 0x8268BB38 PC1.2 0x0097F290 PC1.1 0x00782B80 PC1.0 0x00782D30 XB1.0 ?.
NiInterpolator* NiFloatsExtraDataController::CreatePoseInterpolator(UInt16 usIndex)
{
    assert(usIndex == 0);
    return new NiFloatInterpolator(NiSmartPointerCast(NiFloatsExtraData,
        m_spExtraData)->GetValue(m_iFloatsExtraDataIndex));
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006E2D20 XB1.2.1 0x8268BC10 PC1.2 0x0097F300 PC1.1 0x00782BE0 PC1.0 0x00782D90 XB1.0 ?.
void NiFloatsExtraDataController::SynchronizePoseInterpolator(NiInterpolator* pkInterp, UInt16 usIndex)
{
    NiFloatInterpolator* pkFloatInterp;
    if (!pkInterp)
        pkFloatInterp = 0;
    else
    {
        bool bKind = pkInterp->IsKindOf(&NiFloatInterpolator::ms_RTTI);
        pkFloatInterp = bKind ? static_cast<NiFloatInterpolator*>(pkInterp) : 0;
    }

    assert(usIndex == 0);
    assert(pkFloatInterp);
    pkFloatInterp->SetPoseValue(NiSmartPointerCast(NiFloatsExtraData,
        m_spExtraData)->GetValue(m_iFloatsExtraDataIndex));
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiFloatsExtraData::IsKindOf; +&; +::ms_RTTI).
// FUNCTION PC1.2.1 0x006E2D80 XB1.2.1 0x8268BC80 PC1.2 0x0097F360 PC1.1 0x00782C30 PC1.0 0x00782DE0 XB1.0 ?.
void NiFloatsExtraDataController::Update(NiTime fTime)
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
            if (m_spExtraData)
            {
                assert(NiFloatsExtraData::IsKindOf(&NiFloatsExtraData::ms_RTTI, m_spExtraData));
                NiSmartPointerCast(NiFloatsExtraData, m_spExtraData)
                    ->SetValue(m_iFloatsExtraDataIndex, fValue);
            }
        }
    }
    
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiFloatsExtraDataController::CopyMembers(
    NiFloatsExtraDataController* destination, NiCloningProcess& cloning)
{
    NiExtraDataController::CopyMembers(destination, cloning);
    destination->m_iFloatsExtraDataIndex = m_iFloatsExtraDataIndex;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E2E00 XB1.2.1 0x8268BB98 PC1.2 0x0097F3E0 PC1.1 0x00782CB0 PC1.0 0x00782E60 XB1.0 ?.
NiObject* NiFloatsExtraDataController::CreateClone(NiCloningProcess& kCloning)
{
    NiFloatsExtraDataController* pkClone = new NiFloatsExtraDataController;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E2EA0 XB1.2.1 0x8268BD58 PC1.2 0x0097F480 PC1.1 0x00782E00 PC1.0 0x00782FB0 XB1.0 ?.
void NiFloatsExtraDataController::LoadBinary(NiStream& kStream)
{
    NiExtraDataController::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_iFloatsExtraDataIndex);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        kStream.ReadLinkID();   // m_spFloatData
    }
}

// Name src: EXE. Args src: OR PDB. Body src: Gamebryo 2.3.0.1 (restructured).
// FUNCTION PC1.2.1 0x006E2EF0 XB1.2.1 0x8268BDD8 PC1.2 0x0097F4D0 PC1.1 0x00782E50 PC1.0 0x00783040 XB1.0 ?.
void NiFloatsExtraDataController::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiExtraDataController::GetViewerStrings(pkStrings);
    pkStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    pkStrings->Add(NiGetViewerString("m_iFloatsExtraDataIndex", static_cast<SInt32>(m_iFloatsExtraDataIndex)));
}

// FUNCTION PC1.2.1 0x006E2C70 XB1.2.1 0x8268BAD0 PC1.2 0x0097F250 PC1.1 0x00782B60 PC1.0 0x00782D10 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E2BC0 XB1.2.1 0x8268B9E8 PC1.2 0x0097F1D0 PC1.1 0x00782AB0 PC1.0 0x00782C90 XB1.0 ?.
NiObject* NiFloatsExtraDataController::CreateObject()
{
    return new NiFloatsExtraDataController;
}

// Name & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006E2B60 XB1.2.1 0x8268B5C0 PC1.2 F0x0097EBC0 PC1.1 0x00782A50 PC1.0 F0x00782720 XB1.0 ?.
const char* NiFloatsExtraDataController::GetCtlrID()
{
    char* ctlrID = m_pcCtlrID;
    if (ctlrID)
        return ctlrID;

    delete[] ctlrID;
    m_pcCtlrID = 0;
    const char* pcExtraDataName = GetExtraDataName();
    if (pcExtraDataName)
    {
        int iLength = strlen(pcExtraDataName) + 15;
        m_pcCtlrID = new char[iLength];
        NiSprintf(m_pcCtlrID, iLength, "%s[%d]", pcExtraDataName,
            m_iFloatsExtraDataIndex);
    }
    return m_pcCtlrID;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E2A80 XB1.2.1 ? PC1.2 F0x0097F060 PC1.1 F0x007828E0 PC1.0 0x00783000 XB1.0 ?.
void NiFloatsExtraDataController::SaveBinary(NiStream& kStream)
{
    NiExtraDataController::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_iFloatsExtraDataIndex);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E2C40 XB1.2.1 0x8268BA60 PC1.2 0x0097ECD0 PC1.1 0x00782B30 PC1.0 0x00782810 XB1.0 ?.
bool NiFloatsExtraDataController::IsEqual(NiObject* pkObject)
{
    if (!NiExtraDataController::IsEqual(pkObject))
    {
        return false;
    }

    NiFloatsExtraDataController* pkDest = (NiFloatsExtraDataController*)
        pkObject;

    if (m_iFloatsExtraDataIndex != pkDest->m_iFloatsExtraDataIndex)
    {
        return false;
    }

    return true;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x006E2F90 XB1.2.1 ? PC1.2 F0x0097F140 PC1.1 0x007829E0 PC1.0 0x00782C10 XB1.0 ?.
NiBlendInterpolator* NiFloatsExtraDataController::CreateBlendInterpolator(
    UInt16, bool bManagerControlled, bool, float fWeightThreshold,
    UInt8 ucArraySize) const
{
    return new NiBlendFloatInterpolator(bManagerControlled, fWeightThreshold,
        ucArraySize);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006D0680 XB1.2.1 ? PC1.2 F0x0097F1C0 PC1.1 F0x0072E470 PC1.0 F0x00782C80 XB1.0 ?.
bool NiFloatsExtraDataController::InterpolatorIsCorrectType(NiInterpolator* pkInterpolator, UInt16 usIndex) const
{
    return pkInterpolator->IsFloatValueSupported();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E3250 XB1.2.1 ? PC1.2 F0x0096CFA0 PC1.1 F0x007770C0 PC1.0 F0x00777350 XB1.0 ?.
void NiFloatsExtraDataController::LinkObject(NiStream& kStream)
{
    NiExtraDataController::LinkObject(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        NiFloatData* pkFloatData = (NiFloatData*)
            kStream.GetObjectFromLinkID();
        m_spInterpolator = new NiFloatInterpolator(pkFloatData);
        m_spInterpolator->Collapse();
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E40F0 XB1.2.1 ? PC1.2 F0x0097ECC0 PC1.1 F0x007825C0 PC1.0 F0x00782800 XB1.0 ?.
bool NiFloatsExtraDataController::RegisterStreamables(NiStream& kStream)
{
    return NiExtraDataController::RegisterStreamables(kStream);
}
