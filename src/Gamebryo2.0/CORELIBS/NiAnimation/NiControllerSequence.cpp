// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendInterpolator.h"
#ifdef VIBLIVION
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendAccumTransformInterpolator.h"
thread_local float NiBlendAccumTransformInterpolator::ms_fMotionWeightOffset = 0.0f;
#endif
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiMultiTargetTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiStringPalette.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTextKeyExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObjectPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiLog.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <math.h>
#include <string.h>

// FUNCTION PC1.2.1 0x006C7D90 XB1.2.1 0x8266A128 PC1.2 0x00962AE0 PC1.1 0x007133F0 PC1.0 0x007135F0 XB1.0 ?.
template <>
inline NiTArray<NiPointer<NiInterpController> >::NiTArray(
    unsigned int maxSize, unsigned int blockSize)
{
    m_usMaxSize = maxSize;
    m_usGrowBy = blockSize;
    m_usSize = 0;
    m_usESize = 0;
    if (m_usMaxSize > 0)
        m_pBase = new NiPointer<NiInterpController>[m_usMaxSize];
    else
        m_pBase = 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006C7E90 XB1.2.1 0x8266A208 PC1.2 0x00962BE0 PC1.1 0x007134B0 PC1.0 0x007136B0 XB1.0 ?.
template <>
inline void NiTArray<NiPointer<NiInterpController> >::SetAt(
    unsigned int index, const NiPointer<NiInterpController>& element)
{
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00A26800 XB1.2.1 ? PC1.2 0x00A27850 PC1.1 0x009FA6C0 PC1.0 0x009E9050 XB1.0 ?.
    static NiPointer<NiInterpController> null;
    if (index >= m_usSize)
    {
        m_usSize = static_cast<unsigned short>(index + 1);
        if (element != null)
            ++m_usESize;
    }
    else if (element != null)
    {
        if (m_pBase[index] == null)
            ++m_usESize;
    }
    else
    {
        if (m_pBase[index] != null)
            --m_usESize;
    }
    m_pBase[index] = element;
}

// INIT PC1.2.1 0x00A02560 XB1.2.1 ? PC1.2 0x00A0EE60 PC1.1 0x009DC080 PC1.0 0x009CAA30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3CB24 XB1.2.1 0x82A86494 PC1.2 0x00BA772C PC1.1 0x00B62344 PC1.0 0x00B486C4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiControllerSequence, NiObject);

// GLOBAL PC1.2.1 0x00A79928 XB1.2.1 0x8204CF30 PC1.2 0x00AA1F1C PC1.1 0x00A4D374 PC1.0 0x00A3C7D0 XB1.0 ?. Name src: OR PDB
const unsigned short NiControllerSequence::INVALID_INDEX = 0xFFFF;


// FUNCTION PC1.2.1 0x006C64C0 XB1.2.1 ? PC1.2 0x00961210 PC1.1 0x00711BC0 PC1.0 0x00711DC0 XB1.0 ?.
NiControllerSequence::InterpArrayItem::~InterpArrayItem()
{
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006C6870 XB1.2.1 ? PC1.2 0x009615C0 PC1.1 0x00711F80 PC1.0 0x00712180 XB1.0 ?.
NiControllerSequence::InterpArrayItem&
NiControllerSequence::InterpArrayItem::operator=(const InterpArrayItem& other)
{
    m_spInterpolator = other.m_spInterpolator;
    m_spInterpCtlr = other.m_spInterpCtlr;
    m_pkBlendInterp = other.m_pkBlendInterp;
    m_ucBlendIdx = other.m_ucBlendIdx;
    m_ucPriority = other.m_ucPriority;
    return *this;
}

// FUNCTION PC1.2.1 0x006C6550 XB1.2.1 0x82668B58 PC1.2 0x009612A0 PC1.1 0x00711C40 PC1.0 0x00711E40 XB1.0 ?.
NiControllerSequence::NiControllerSequence()
    : m_pcName(0), m_uiArraySize(0), m_uiArrayGrowBy(0), m_pkInterpArray(0), m_pkIDTagArray(0),
      m_fSeqWeight(1.0f), m_spTextKeys(0), m_eCycleType(static_cast<NiTimeController::CycleType>(0)),
      m_fFrequency(1.0f), m_fBeginKeyTime(NI_INFINITY), m_fEndKeyTime(-NI_INFINITY),
      m_fLastTime(-NI_INFINITY), m_fWeightedLastTime(-NI_INFINITY), m_fLastScaledTime(-NI_INFINITY),
      m_pkOwner(0), m_eState(static_cast<AnimState>(0)), m_fOffset(-NI_INFINITY),
      m_fStartTime(-NI_INFINITY), m_fEndTime(-NI_INFINITY), m_fDestFrame(-NI_INFINITY),
      m_pkPartnerSequence(0), m_pcAccumRoot(0), m_pkAccumRoot(0), m_spStringPalette(0)
{
}

// FUNCTION PC1.2.1 0x006CA7C0 XB1.2.1 0x8266C4A8 PC1.2 0x00965510 PC1.1 0x00715D50 PC1.0 0x00715FB0 XB1.0 ?.
NiControllerSequence::~NiControllerSequence()
{
    if (m_eState != INACTIVE)
        Deactivate(0.0f, false);
    delete[] m_pcName;
    delete[] m_pkInterpArray;
    delete[] m_pkIDTagArray;
    delete[] m_pcAccumRoot;
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006C8220 XB1.2.1 0x8266A718 PC1.2 0x00962F70 PC1.1 0x007137F0 PC1.0 0x007139F0 XB1.0 ?.
bool NiControllerSequence::ResolveTransformInterpolators(NiAVObject* pkRoot, NiAVObjectPalette* pkObjectPalette)
{
    bool bAddedController = false;

    NiPointer<NiMultiTargetTransformController> spCtlr = 
        NiGetController(NiMultiTargetTransformController, pkRoot);
    if (spCtlr == NULL)
    {
        unsigned short usTransformInterpCount = 0;

        for (unsigned int ui = 0; ui < m_uiArraySize; ui++)
        {
            IDTag* pkID = &m_pkIDTagArray[ui];

            if (pkID->GetCtlrType() != 0 && pkID->IsTransformController())
            {
                usTransformInterpCount++;
            }
        }

        if (usTransformInterpCount == 0)
        {
            return bAddedController;
        }

        usTransformInterpCount += 10;
        spCtlr = new NiMultiTargetTransformController(
            usTransformInterpCount);
        spCtlr->SetTarget(pkRoot);
        spCtlr->SetManagerControlled(true);
        bAddedController = true;

        if (pkRoot == m_pkOwner->GetTarget())
        {
            // Controller needs to be _after_ current
            // NiControllerManager so that the manager will be
            // deleted and update properly.
            pkRoot->RemoveController(spCtlr);
            spCtlr->SetNext(m_pkOwner->GetNext());
            m_pkOwner->SetNext(spCtlr);
        }
    }

    for (unsigned int ui = 0; ui < m_uiArraySize; ui++)
    {
        InterpArrayItem* pkItem = &m_pkInterpArray[ui];
        IDTag* pkID = &m_pkIDTagArray[ui];

        if (pkID->GetCtlrType() != 0 && pkID->IsTransformController())
        {
            NiAVObject* pkAVObj = pkObjectPalette->GetAVObject(
                pkID->GetAVObjectName());

            if (pkAVObj == NULL || (m_pkAccumRoot == pkAVObj && 
                m_pkOwner->GetCumulativeAnimations()))
            {
                continue;
            }

            NiTimeController* pkTransCtlr = pkAVObj->GetController(
                &NiTransformController::ms_RTTI);

            unsigned short usIndex = spCtlr->GetInterpolatorTargetIndex(
                pkAVObj);

            if (usIndex == NiMultiTargetTransformController::INVALID_INDEX)
            {
                usIndex = spCtlr->AddInterpolatorTarget(pkAVObj);

                // There may be no more room for another interpolator,
                // in that case, we should just resolve the normal
                // NiTransformController instead of trying to
                // resize the NiMultiTargetTransformController
                if(usIndex == NiMultiTargetTransformController::
                    INVALID_INDEX)
                {
                    continue;
                }
            }
            else
            {
                spCtlr->SetInterpolatorTarget(usIndex, pkAVObj);
            }

            if (stricmp(pkAVObj->GetName(), "Bip01") != 0)
                pkAVObj->RemoveController(pkTransCtlr);

            pkItem->m_spInterpCtlr = spCtlr;
            pkItem->m_pkBlendInterp = spCtlr->GetBlendInterpolator(
                usIndex);
            pkItem->m_pkBlendInterp->SetManagerControlled(true);
        }
    }

    return bAddedController;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x006C6910 XB1.2.1 0x82668EC8 PC1.2 0x00961660 PC1.1 0x00712020 PC1.0 0x00712220 XB1.0 ?.
void NiControllerSequence::RebindMultiTargetTransformInterpolators(
    NiAVObject* root)
{
    NiPointer<NiMultiTargetTransformController> spMulti =
        static_cast<NiMultiTargetTransformController*>(
        root->GetController(&NiMultiTargetTransformController::ms_RTTI));
    if (spMulti)
    {
        NiAVObjectPalette* palette = m_pkOwner->GetObjectPalette();
        for (UInt32 i = 0; i < m_uiArraySize; ++i)
        {
            NiAVObject* target = palette->GetAVObject(
                m_pkIDTagArray[i].GetAVObjectName());
            if (!target)
                continue;
            UInt16 usIndex = spMulti->GetInterpolatorTargetIndex(target);
            if (usIndex != NiInterpController::INVALID_INDEX)
            {
                InterpArrayItem* item = &m_pkInterpArray[i];
                item->m_pkBlendInterp = spMulti->GetBlendInterpolator(usIndex);
            }
        }
    }
}

// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006CAC60 XB1.2.1 0x8266D1F8 PC1.2 0x009659B0 PC1.1 0x007161A0 PC1.0 0x00716400 XB1.0 ?.
void NiControllerSequence::ClearTargets()
{
    if (m_eState != INACTIVE)
        Deactivate(0.0f, false);
    for (UInt32 ui = 0; ui < m_uiArraySize; ++ui)
    {
        m_pkInterpArray[ui].m_spInterpCtlr = 0;
        m_pkInterpArray[ui].m_pkBlendInterp = 0;
    }
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006CA160 XB1.2.1 0x8266B220 PC1.2 0x00964EB0 PC1.1 0x007156E0 PC1.0 0x00715940 XB1.0 ?.
bool NiControllerSequence::ConvertOldNameControllerPair(const char* pcObjectName, NiInterpController* pkController)
{
    char acObjectName[260];
    char acTargetType[260];
    char acTargetName[260];
    NiStrcpy(acObjectName, sizeof(acObjectName), pcObjectName);
    acTargetType[0] = 0;
    acTargetName[0] = 0;

    char* pcPtr = strchr(acObjectName, '\n');
    if (pcPtr)
    {
        NiStrcpy(acTargetType, sizeof(acTargetType), pcPtr + 1);
        *pcPtr = 0;
        pcPtr = strchr(acTargetType, '\n');
        NiStrcpy(acTargetName, sizeof(acTargetName), pcPtr + 1);
        *pcPtr = 0;
    }

    for (unsigned short us = 0; us < pkController->GetInterpolatorCount();
        us++)
    {
        IDTag kIDTag(m_spStringPalette);
        kIDTag.SetAVObjectName(acObjectName);
        if (strcmp(acTargetType, "PROP") == 0)
        {
            kIDTag.SetPropertyType(acTargetName);
        }
        kIDTag.SetCtlrType(pkController->GetRTTI()->GetName());
        kIDTag.SetCtlrID(pkController->GetCtlrID());
        kIDTag.SetInterpolatorID(pkController->GetInterpolatorID(us));

        NiInterpolator* pkInterpolator = pkController->GetInterpolator(us);
        assert(pkInterpolator);

        unsigned int uiIndex = AddInterpolator(pkInterpolator, kIDTag);
        if (uiIndex == static_cast<UInt32>(-1))
        {
            return false;
        }

        m_pkInterpArray[uiIndex].m_spInterpCtlr = pkController;
    }

    return true;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x006CA8E0 XB1.2.1 0x8266C600 PC1.2 0x00965630 PC1.1 0x00715E60 PC1.0 0x007160C0 XB1.0 ?.
bool NiControllerSequence::AddNameControllerPair(const char* objectName,
    NiInterpController* controller)
{
    if (!objectName || !controller)
        return false;

    bool isInterp = false;
    for (const NiRTTI* rtti = controller->GetRTTI(); rtti;
        rtti = rtti->GetBaseRTTI())
    {
        if (rtti == &NiInterpController::ms_RTTI)
        {
            isInterp = true;
            break;
        }
    }
    if (!isInterp)
        return false;

    controller->SetCycleType(m_eCycleType);
    controller->SetFrequency(m_fFrequency);
    controller->SetPlayBackwards(false);
    return ConvertOldNameControllerPair(objectName, controller);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006C6A50 XB1.2.1 0x826678D8 PC1.2 0x009617A0 PC1.1 0x00712150 PC1.0 0x00712350 XB1.0 ?.
void NiControllerSequence::AttachInterpolators(char cPriority)
{
    for (UInt32 i = 0; i < m_uiArraySize; ++i)
    {
        InterpArrayItem& item = m_pkInterpArray[i];
        if (item.m_spInterpolator && item.m_pkBlendInterp)
        {
            item.m_ucBlendIdx = item.m_pkBlendInterp->AddInterpInfo(
                item.m_spInterpolator, 0.0f,
                item.m_ucPriority == 0xFF ? cPriority : item.m_ucPriority,
                1.0f);
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C6AC0 XB1.2.1 0x82667998 PC1.2 0x00961810 PC1.1 0x007121C0 PC1.0 0x007123C0 XB1.0 ?.
void NiControllerSequence::DetachInterpolators()
{
    for (unsigned int ui = 0; ui < m_uiArraySize; ui++)
    {
        InterpArrayItem& kItem = m_pkInterpArray[ui];
        if (kItem.m_pkBlendInterp)
        {
            kItem.m_pkBlendInterp->RemoveInterpInfo(kItem.m_ucBlendIdx);
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C8580 XB1.2.1 0x82669450 PC1.2 0x009632D0 PC1.1 0x00713B40 PC1.0 0x00713D40 XB1.0 ?.
bool NiControllerSequence::ReallocateArrays()
{
    if (m_uiArrayGrowBy == 0)
    {
        return false;
    }

    // Allocate new arrays.
    unsigned int uiNewArraySize = m_uiArraySize + m_uiArrayGrowBy;
    InterpArrayItem* pkNewInterpArray = new InterpArrayItem[uiNewArraySize];
    IDTag* pkNewIDTagArray = new IDTag[uiNewArraySize];

    // Copy existing data.
    for (unsigned int ui = 0; ui < uiNewArraySize; ui++)
    {
        if (ui < m_uiArraySize)
        {
            pkNewInterpArray[ui] = m_pkInterpArray[ui];
            pkNewIDTagArray[ui] = m_pkIDTagArray[ui];
        }
        else
        {
            pkNewIDTagArray[ui].SetStringPalette(m_spStringPalette);
        }
    }

    // Delete existing data.
    delete[] m_pkInterpArray;
    delete[] m_pkIDTagArray;

    // Update variables.
    m_uiArraySize = uiNewArraySize;
    m_pkInterpArray = pkNewInterpArray;
    m_pkIDTagArray = pkNewIDTagArray;

    return true;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006C94E0 XB1.2.1 0x8266A640 PC1.2 0x00964230 PC1.1 0x00714A20 PC1.0 0x00714C80 XB1.0 ?.
UInt32 NiControllerSequence::AddInterpolator(NiInterpolator* pkInterpolator, const IDTag& kIDTag)
{
    UInt32 index;
    for (index = 0; index < m_uiArraySize; index++)
    {
        if (m_pkInterpArray[index].m_spInterpolator == NULL)
            break;
    }
    if (index == m_uiArraySize && !ReallocateArrays())
        return static_cast<UInt32>(-1);

    m_pkInterpArray[index].m_spInterpolator = pkInterpolator;
    m_pkIDTagArray[index] = kIDTag;
    return index;
}

// GLOBAL PC1.2.1 0x00A79A88 XB1.2.1 ? PC1.2 0x00AA2070 PC1.1 0x00A4D4C4 PC1.0 0x00A3C924 XB1.0 ?. Name src: inferred
extern const char NiPropertyTagPrefix[];
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x006C66B0 XB1.2.1 0x82668D18 PC1.2 0x00961400 PC1.1 0x00711DD0 PC1.0 0x00711FD0 XB1.0 ?.
void NiControllerSequence::GetObjectNameAt(UInt32 uiIndex, char*& pcObjectName) const
{
    assert(uiIndex < m_uiArraySize);

    // This function has been changed to return a newly-allocated character
    // array. The calling object is responsible for deleting this string.

    if (m_pkInterpArray[uiIndex].m_spInterpolator == NULL)
    {
        pcObjectName = NULL;
        return;
    }

    IDTag& kIDTag = m_pkIDTagArray[uiIndex];
    unsigned int uiStrLen = strlen(kIDTag.GetAVObjectName()) + 1;
    if (kIDTag.GetPropertyType())
    {
        const char* pcPropString = "PROP\n";
        uiStrLen += strlen(pcPropString) + strlen(kIDTag.GetPropertyType()) +
            1;
        pcObjectName = NiAlloc(char, uiStrLen);
        NiSprintf(pcObjectName, uiStrLen, "%s\n%s%s", 
            (const char*) (kIDTag.GetAVObjectName()), 
            pcPropString,
            (const char*) (kIDTag.GetPropertyType()));
    }
    else
    {
        pcObjectName = NiAlloc(char, uiStrLen);
        NiStrcpy(pcObjectName, uiStrLen, kIDTag.GetAVObjectName());
    }
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiControllerSequence::ChangeBlendInterpolator(UInt32 uiIndex, NiInterpController* pkCtlr, NiBlendInterpolator* pkBlend)
{
    pkCtlr->SetManagerControlled(true);
    SetControllerAt(pkCtlr, uiIndex);
    m_pkInterpArray[uiIndex].m_pkBlendInterp = pkBlend;
}

// Name src: inferred. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x0075FA90 XB1.2.1 ? PC1.2 F0x0089CD80 PC1.1 F0x00470EF0 PC1.0 F0x006FF250 XB1.0 ?.
// FUNCTION PC1.2.1 0x006C9590 XB1.2.1 0x8266C990 PC1.2 0x009642E0 PC1.1 0x00714AD0 PC1.0 0x00714D30 XB1.0 ?.
bool NiControllerSequence::StoreTargets(NiAVObject* pkRoot)
{
    NiAVObjectPalette* pkObjectPalette = m_pkOwner->GetObjectPalette();
    if (m_pcAccumRoot)
        m_pkAccumRoot = pkObjectPalette->GetAVObject(m_pcAccumRoot);

    bool bAddedControllers = ResolveTransformInterpolators(pkRoot, pkObjectPalette);
    bool briderFound = false;
    for (UInt32 ui = 0; ui < m_uiArraySize; ++ui)
    {
        NiInterpolator* pkInterpolator = m_pkInterpArray[ui].m_spInterpolator;
        if (!pkInterpolator)
            continue;

        IDTag& kIDTag = m_pkIDTagArray[ui];
        if (!pkInterpolator->ResolveDependencies(pkObjectPalette))
        {
            NiLogger(0,
                "NiControllerSequence::StoreTargets '%s'failed to resolve "
                "dependencies for the interpolator with thefollowing "
                "identifiers:\n\tm_pcAVObjectName\t%s\n\tm_pcPropertyType\t%s\n"
                "m_pcCtlrType\t\t%s\nm_pcCtlrID\t\t\t%s\nm_pcInterpolatorID\t%s\n",
                m_pcName, kIDTag.GetAVObjectName(), kIDTag.GetPropertyType(),
                kIDTag.GetCtlrType(), kIDTag.GetCtlrID(), kIDTag.GetInterpolatorID());
            continue;
        }
        if (m_pkInterpArray[ui].m_pkBlendInterp)
            continue;

        NiAVObject* pkAVObj = pkObjectPalette->GetAVObject(kIDTag.GetAVObjectName());
        NiObjectNET* pkTarget = pkAVObj;
        if (pkAVObj && kIDTag.GetPropertyType())
        {
            NiTListIterator kIter = pkAVObj->GetPropertyList().GetHeadPos();
            while (kIter)
            {
                NiProperty* pkProp = pkAVObj->GetPropertyList().GetNext(
                    kIter);
                if (strcmp(pkProp->GetRTTI()->GetName(),
                    kIDTag.GetPropertyType()) == 0)
                {
                    pkTarget = pkProp;
                    break;
                }
            }
        }

        if (!pkTarget)
        {
            const char* pidName = kIDTag.GetAVObjectName();
            if (briderFound)
                continue;
            if (stricmp(pidName, "Bip01") == 0 && pkObjectPalette->GetAVObject("Bip02"))
            {
                briderFound = true;
                continue;
            }
            if (_strnicmp("Bow", pidName, 3) == 0 ||
                _strnicmp("Arrow", pidName, 5) == 0 ||
                _strnicmp("Bip01 Tail", pidName, 10) == 0 ||
                _strnicmp("Bridle", pidName, 6) == 0)
            {
                continue;
            }
            NiLogger(0,
                "NiControllerSequence::StoreTargets '%s'failed to find target "
                "with the following identifiers:\n\tm_pcAVObjectName\t%s\n"
                "\tm_pcCtlrType\t\t%s\n\tm_pcPropertyType\t%s\n",
                m_pcName, pidName, kIDTag.GetCtlrType(), kIDTag.GetPropertyType());
            continue;
        }

        NiInterpController* pkInterpCtlr = 0;
        for (NiTimeController* pkCtlr = pkTarget->GetControllers();
            pkCtlr; pkCtlr = pkCtlr->GetNext())
        {
            if (strcmp(pkCtlr->GetRTTI()->GetName(),
                kIDTag.GetCtlrType()) != 0)
            {
                continue;
            }
            const char* pcCtlrID =
                static_cast<NiInterpController*>(pkCtlr)->GetCtlrID();
            if (!pcCtlrID)
            {
                if (kIDTag.GetCtlrID())
                    continue;
            }
            else if (!kIDTag.GetCtlrID() ||
                strcmp(pcCtlrID, kIDTag.GetCtlrID()) != 0)
            {
                continue;
            }
            pkInterpCtlr = static_cast<NiInterpController*>(pkCtlr);
            break;
        }

        if (!pkInterpCtlr)
        {
            if (m_pkInterpArray[ui].m_spInterpCtlr)
            {
                pkInterpCtlr = m_pkInterpArray[ui].m_spInterpCtlr;
                pkInterpCtlr->SetTarget(pkTarget);
                bAddedControllers = true;
                if (pkTarget == m_pkOwner->GetTarget())
                {
                    pkTarget->RemoveController(pkInterpCtlr);
                    pkInterpCtlr->SetNext(m_pkOwner->GetNext());
                    m_pkOwner->SetNext(pkInterpCtlr);
                }
            }
            else
            {
                    NiLogger(0,
                        "NiControllerSequence::StoreTargets '%s'failed to find "
                        "target with the following identifiers:\n"
                        "\tm_pcAVObjectName\t%s\n\tm_pcPropertyType\t%s\n"
                        "\tm_pcCtlrType\t\t%s\n\tm_pcCtlrID\t\t\t%s\n",
                        m_pcName, kIDTag.GetAVObjectName(), kIDTag.GetPropertyType(),
                        kIDTag.GetCtlrType(), kIDTag.GetCtlrID());
                    continue;
            }
        }

        UInt16 usInterpIdx = pkInterpCtlr->GetInterpolatorIndex(
            kIDTag.GetInterpolatorID());
        NiBlendInterpolator* pkTempBlendInterp = 0;
        if (usInterpIdx != NiInterpController::INVALID_INDEX)
        {
            pkTempBlendInterp = static_cast<NiBlendInterpolator*>(NiObject::DynamicCast(
                &NiBlendInterpolator::ms_RTTI,
                pkInterpCtlr->GetInterpolator(usInterpIdx)));
            bool bAccumulateAnimations = false;
            if (m_pkAccumRoot == pkTarget && m_pkOwner->GetCumulativeAnimations())
                bAccumulateAnimations = true;
            if (!pkTempBlendInterp)
            {
                pkTempBlendInterp = pkInterpCtlr->CreateBlendInterpolator(usInterpIdx, true,
                    bAccumulateAnimations, 0.0f, 2);
                pkInterpCtlr->SetInterpolator(pkTempBlendInterp, usInterpIdx);
            }
        }
        if (!pkTempBlendInterp)
        {
            NiLogger(0,
                "NiControllerSequence::StoreTargets '%s'failed to find target "
                "with the following identifiers:\n\tm_pcAVObjectName\t%s\n"
                "\tm_pcPropertyType\t%s\n\tm_pcCtlrType\t\t%s\n"
                "\tm_pcCtlrID\t\t\t%s\n\tm_pcInterpolatorID\t%s\n",
                m_pcName, kIDTag.GetAVObjectName(), kIDTag.GetPropertyType(),
                kIDTag.GetCtlrType(), kIDTag.GetCtlrID(), kIDTag.GetInterpolatorID());
            continue;
        }

        ChangeBlendInterpolator(ui, pkInterpCtlr, pkTempBlendInterp);
    }

    if (bAddedControllers)
    {
        assert(NiAVObject::IsKindOf(&NiAVObject::ms_RTTI, m_pkOwner->GetTarget()));
        bool bSelectiveUpdate, bRigid;
        ((NiAVObject*) m_pkOwner->GetTarget())->SetSelectiveUpdateFlags(
            bSelectiveUpdate, true, bRigid);
    }

    if (briderFound || pkObjectPalette->GetAVObject("Bip02"))
    {
        NiAVObject* pav = pkObjectPalette->GetAVObject("Bip01");
        if (pav && pav->GetParent())
            RebindMultiTargetTransformInterpolators(pav->GetParent());
    }
    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C6110 XB1.2.1 ? PC1.2 0x00960EB0 PC1.1 0x00711840 PC1.0 0x00711A90 XB1.0 ?.
bool NiControllerSequence::VerifyDependencies(NiControllerSequence* pkSequence)
{
    NiControllerSequence* pkPartnerSequence = pkSequence->m_pkPartnerSequence;
    if (pkPartnerSequence)
    {
        if (pkPartnerSequence == this)
        {
            return false;
        }
        else
        {
            return VerifyDependencies(pkPartnerSequence);
        }
    }

    return true;
}

// GLOBAL PC1.2.1 0x00B241C4 XB1.2.1 ? PC1.2 0x00B30280 PC1.1 0x00AE6118 PC1.0 0x00AD0B08 XB1.0 ?. Name src: OR PDB
char* NiControllerSequence::pMorphTag = const_cast<char*>("m:");

// GLOBAL PC1.2.1 0x00B241C8 XB1.2.1 ? PC1.2 0x00B30284 PC1.1 0x00AE611C PC1.0 0x00AD0B0C XB1.0 ?. Name src: OR PDB
UInt32 NiControllerSequence::iMorphTagLen = 2;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiControllerSequence::SetState(AnimState eState)
{
    bool wasInactive = m_eState == INACTIVE;
    m_eState = eState;
    if (wasInactive)
        m_pkOwner->NotifySequenceActivate(this);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006CA950 XB1.2.1 0x8266C698 PC1.2 0x009656A0 PC1.1 0x00715ED0 PC1.0 0x00716130 XB1.0 ?.
void NiControllerSequence::Update(float fTime, bool bUpdateInterpolators)
{
    if (m_eState == INACTIVE)
        return;
#ifdef VIBLIVION
    // Animation::Update advances the phase only for fully playing clips.
    // During a fade advance by the same rate, leaving the fade clock and
    // authored frequency untouched. Skip the first sample and synced clips.
    if (NiBlendAccumTransformInterpolator::ms_bContinuousMotion && bUpdateInterpolators
        && (m_eState == EASEIN || m_eState == EASEOUT) && m_fGaitRate != 1.0f
        && !m_pkPartnerSequence && m_fDestFrame == -NI_INFINITY
        && m_fOffset != -NI_INFINITY && m_fLastTime != -NI_INFINITY)
    {
        const float elapsed = (m_fOffset + fTime) - m_fLastTime;
        if (elapsed > 0.0f)
            m_fOffset += elapsed * (m_fGaitRate - 1.0f);
    }
#endif
    if (m_fOffset == -NI_INFINITY)
        m_fOffset = -fTime;
    if (m_fStartTime == -NI_INFINITY)
    {
        m_fStartTime = fTime;
        m_fEndTime = fTime + m_fEndTime;
    }

    float fEaseSpinner = 1.0f;
    float fTransSpinner = 1.0f;
    switch (m_eState)
    {
    case EASEIN:
        if (fTime < m_fEndTime)
        {
            if (fTime < m_fStartTime)
                fTime = m_fStartTime;
            fEaseSpinner = (fTime - m_fStartTime) /
                (m_fEndTime - m_fStartTime);
        }
        else
            m_eState = ANIMATING;
        break;
    case TRANSDEST:
        if (fTime < m_fEndTime)
        {
            if (fTime < m_fStartTime)
                fTime = m_fStartTime;
            fTransSpinner = (fTime - m_fStartTime) /
                (m_fEndTime - m_fStartTime);
        }
        else
        {
            if (m_fDestFrame != -NI_INFINITY)
            {
                    // This case is hit when we were blending in this
                    // sequence. In this case, we need to reset the sequence
                    // offset and clear the destination frame.
                    m_fOffset = -fTime + m_fDestFrame;
                m_fDestFrame = -NI_INFINITY;
            }
            m_eState = ANIMATING;
        }
        break;
    case EASEOUT:
        if (fTime < m_fEndTime)
        {
            if (fTime < m_fStartTime)
                fTime = m_fStartTime;
            fEaseSpinner = (m_fEndTime - fTime) /
                (m_fEndTime - m_fStartTime);
        }
        else
        {
            Deactivate(0.0f, false);
            return;
        }
        break;
    case MORPHSOURCE:
    {
            assert(m_pkPartnerSequence);

            // Compute initial offset for partner sequence, undoing phase
            // and frequency adjustments. This assumes the phase and
            // frequency will not change between now and the end time of
            // the morph.
            float fStartFrame = m_pkPartnerSequence
                ->FindCorrespondingMorphFrame(this, m_fOffset + fTime);
            fStartFrame /= m_pkPartnerSequence->m_fFrequency;
            m_pkPartnerSequence->m_fOffset = fStartFrame - fTime;

            // Change sequence state appropriately.
            {
                bool wasInactive = m_eState == INACTIVE;
                m_eState = TRANSSOURCE;
                if (wasInactive)
                    m_pkOwner->NotifySequenceActivate(this);
            }

            // This case statement intentionally does not break. The code
            // for the TRANSSOURCE case should be subsequently run.
    }
    case TRANSSOURCE:
        if (fTime < m_fEndTime)
        {
            if (fTime < m_fStartTime)
                fTime = m_fStartTime;
                fTransSpinner = (m_fEndTime - fTime) / (m_fEndTime -
                    m_fStartTime);
        }
        else
        {
            Deactivate(0.0f, true);
            return;
        }
        break;
    case ANIMATING:
        m_fStartTime = m_fLastScaledTime;
        break;
    }

    if (!bUpdateInterpolators)
        return;
    float fUpdateTime;
    if (m_fDestFrame != -NI_INFINITY)
        fUpdateTime = m_fDestFrame;
    else if (m_pkPartnerSequence)
    {
            if (m_pkPartnerSequence->GetLastTime() !=
            m_pkPartnerSequence->m_fOffset + fTime)
            m_pkPartnerSequence->Update(fTime, false);
        fUpdateTime = FindCorrespondingMorphFrame(m_pkPartnerSequence,
            m_pkPartnerSequence->m_fOffset + fTime);
        fUpdateTime /= m_fFrequency;
    }
    else
        fUpdateTime = m_fOffset + fTime;
    SetInterpsWeightAndTime(m_fSeqWeight * fTransSpinner, fEaseSpinner,
        ComputeScaledTime(fUpdateTime));
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006C9BA0 XB1.2.1 0x8266AB10 PC1.2 0x009648F0 PC1.1 0x00715130 PC1.0 0x00715390 XB1.0 ?.
bool NiControllerSequence::Activate(char cPriority, bool bStartOver, float fWeight, float fEaseInTime, NiControllerSequence* pkTimeSyncSeq, bool bTransition)
{
    assert(m_pkOwner);

    if (m_eState != INACTIVE)
        return false;

    m_pkPartnerSequence = NULL;
    if (pkTimeSyncSeq)
    {
        if (!VerifyDependencies(pkTimeSyncSeq) ||
            !VerifyMatchingMorphKeys(pkTimeSyncSeq))
        {
            return false;
        }
        m_pkPartnerSequence = pkTimeSyncSeq;
    }

#ifdef VIBLIVION
    m_fGaitRate = 1.0f;
#endif
    AttachInterpolators(cPriority);
    m_fSeqWeight = fWeight;
    if (fEaseInTime > 0.0f)
    {
        if (bTransition)
            {
                bool wasInactive = m_eState == INACTIVE;
                m_eState = TRANSDEST;
                if (wasInactive)
                    m_pkOwner->NotifySequenceActivate(this);
            }
        else
            {
                bool wasInactive = m_eState == INACTIVE;
                m_eState = EASEIN;
                if (wasInactive)
                    m_pkOwner->NotifySequenceActivate(this);
            }
        m_fStartTime = -NI_INFINITY;
        m_fEndTime = fEaseInTime;
    }
    else
    {
        {
            bool wasInactive = m_eState == INACTIVE;
            m_eState = ANIMATING;
            if (wasInactive)
                m_pkOwner->NotifySequenceActivate(this);
        }
    }

    if (bStartOver)
        m_fOffset = -NI_INFINITY;
    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C9CB0 XB1.2.1 0x8266AC80 PC1.2 0x00964A00 PC1.1 0x00715240 PC1.0 0x007154A0 XB1.0 ?.
bool NiControllerSequence::Deactivate(float fEaseOutTime, bool bTransition)
{
    if (m_eState == INACTIVE)
    {
        return false;
    }

    if (fEaseOutTime > 0.0f)
    {
        if (bTransition)
        {
            m_eState = TRANSSOURCE;
        }
        else
        {
            m_eState = EASEOUT;
        }
        m_fStartTime = -NI_INFINITY;
        m_fEndTime = fEaseOutTime;
    }
    else
    {
        // Store the new offset.
        if (m_fLastTime != -NI_INFINITY)
        {
            m_fOffset += (m_fWeightedLastTime / m_fFrequency) - m_fLastTime;
        }

        m_eState = INACTIVE;

        m_pkPartnerSequence = NULL;
        m_fDestFrame = -NI_INFINITY;

        DetachInterpolators();
    }

    return true;
}

// Name src: OR PDB. Args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006C8820 XB1.2.1 0x8266B570 PC1.2 0x00963570 PC1.1 0x00713D90 PC1.0 0x00713F90 XB1.0 ?.
void NiControllerSequence::InterpArrayItem::LoadBinary(NiStream& kStream)
{
    m_spInterpolator = static_cast<NiInterpolator*>(kStream.ResolveLinkID());
    m_spInterpCtlr = static_cast<NiInterpController*>(kStream.ResolveLinkID());
    if (kStream.GetFileVersion() < 0x0A01006F)
    {
        kStream.ResolveLinkID();
        UInt16 unused;
        NiStreamLoadBinary(kStream, unused);
    }
    if (kStream.m_BSStreamHeader.uiVersion > 0)
        NiStreamLoadBinary(kStream, m_ucPriority);
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006C9D30 XB1.2.1 0x8266AD60 PC1.2 0x00964A80 PC1.1 0x007152D0 PC1.0 0x00715530 XB1.0 ?.
bool NiControllerSequence::StartBlend(NiControllerSequence* pkDestSequence, float fDuration, float fDestFrame, int iPriority, float fSourceWeight, float fDestWeight, NiControllerSequence* pkTimeSyncSeq)
{
    // Deactivate source sequence first.
    Deactivate(0.0f, true);

    if (fDuration <= 0.0f)
        fDuration = 0.0001f;

    if (!Activate(static_cast<char>(iPriority), false, fSourceWeight, 0.0f,
        0, true) ||
        !pkDestSequence->Activate(static_cast<char>(iPriority), false,
        fDestWeight, fDuration, pkTimeSyncSeq, true))
    {
        return false;
    }

    // Ease out source sequence.
    Deactivate(fDuration, true);
    m_fDestFrame = m_fLastScaledTime / m_fFrequency;
    pkDestSequence->m_fDestFrame = fDestFrame / pkDestSequence->m_fFrequency;
    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x006C9E00 XB1.2.1 0x8266AE68 PC1.2 0x00964B50 PC1.1 0x007153A0 PC1.0 0x00715600 XB1.0 ?.
bool NiControllerSequence::StartMorph(NiControllerSequence* pkDestSequence, float fDuration, int iPriority, float fSourceWeight, float fDestWeight)
{
    // Deactivate source sequence first.
    Deactivate(0.0f, true);

    // Activate source and destination sequences.
    if (!Activate(iPriority, false, fSourceWeight, fDuration, pkDestSequence,
        true) || !pkDestSequence->Activate(iPriority, true, fDestWeight,
        fDuration, NULL, true))
    {
        return false;
    }

    SetState(MORPHSOURCE);
    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006C6B30 XB1.2.1 0x82669048 PC1.2 0x00961880 PC1.1 0x00712230 PC1.0 0x00712430 XB1.0 ?.
float NiControllerSequence::FindCorrespondingMorphFrame(NiControllerSequence* pkSourceSequence, float fSourceSequenceTime)
{
    // This function uses all existing "morph:" key pairs between this
    // sequence and pkSourceSequence to map the time in pkSourceSequence,
    // fSourceSequenceTime, to a corresponding time in this sequence.
    // fSourceSequenceTime need not be within the range of pkSourceSequence,
    // since ComputeScaledTime will be called on it. The time returned is
    // within the range of this sequence.

    // Compute the scaled source sequence time.
    float fScaledSourceTime = pkSourceSequence->ComputeScaledTime(
        fSourceSequenceTime, false);

    // Find the "morph:" keys in the (first set of text keys of the) source 
    // sequence surrounding fSourceSequenceTime.
    // Assumptions: 
    // - keys are in chronological order
    // - at least one "morph:" key exists
    // - in any "combined sequence" (>1 set of _text keys_), the _first_ set
    //   determines the morph values
    // - MORPHING SEQUENCES ARE PURELY LOOPED (not reversed or clamped)
    //   If they are not looped, the morph will only work if, during

    unsigned int uiNumKeys;
    NiTextKey* pkKeys = pkSourceSequence->GetTextKeys()->GetKeys(uiNumKeys);
    NiTextKey* pkFirstKey = NULL;
    NiTextKey* pkPrevKey = NULL;
    NiTextKey* pkNextKey = NULL;
    NiTextKey* pkLastKey = NULL;
    unsigned int ui;
    for (ui = 0; ui < uiNumKeys; ui++)
    {
        const char* pcKeyText = pkKeys[ui].GetText();
        if (pcKeyText && _strnicmp(pcKeyText, NiControllerSequence::pMorphTag,
            NiControllerSequence::iMorphTagLen) == 0)
        {
            pkLastKey = &(pkKeys[ui]);
            if (!pkFirstKey)
                pkFirstKey = pkLastKey;

            if (pkKeys[ui].GetTime() < fScaledSourceTime)
                pkPrevKey = pkLastKey;
            else if (!pkNextKey)
                pkNextKey = pkLastKey;
        }
    }

    // If this assertion is hit, the base sequence does not have
    // any "morph:" text keys.
    assert(pkNextKey || pkPrevKey);

    bool bCreateNext = false;

    float fSourceRatio;
    if (!pkNextKey || !pkPrevKey)
    {
        // If either prev or next key is not found, supply one based on 
        //   the CycleType attribute of the sequence
        if (!pkNextKey)
        {
            // Assuming LOOP
            float fStartTime = pkPrevKey->GetTime();
            float fEndTime = pkSourceSequence->m_fEndKeyTime -
                pkSourceSequence->m_fBeginKeyTime + pkFirstKey->GetTime();
            fSourceRatio = (fScaledSourceTime - fStartTime) /
                (fEndTime - fStartTime);
            pkNextKey = pkFirstKey;
            bCreateNext = true;
        }
        else
        {
            // Assuming LOOP
            float fStartTime = pkSourceSequence->m_fBeginKeyTime -
                pkSourceSequence->m_fEndKeyTime + pkLastKey->GetTime();
            float fEndTime = pkNextKey->GetTime();
            fSourceRatio = (fScaledSourceTime - fStartTime) /
                (fEndTime - fStartTime);
            pkPrevKey = pkLastKey;
        }
    }
    else
    {
        float fStartTime = pkPrevKey->GetTime();
        float fEndTime = pkNextKey->GetTime();
        fSourceRatio = (fScaledSourceTime - fStartTime) /
            (fEndTime - fStartTime);
    }

    // Find the corresponding keys in the Target sequence
    // Assumptions: 
    // - there is exactly one "morph:" key in the Target sequence with the
    //   same name as each key in the base sequence
    // - the corresponding keys are in the same order in both sequences
    // - if the morph extends beyond the length of a sequence (ie loops or 
    //   reverses), both sequences have the same CycleType value
    pkKeys = m_spTextKeys->GetKeys(uiNumKeys);

    bool bPrevFound = (pkPrevKey == NULL);
    bool bNextFound = (pkNextKey == NULL);
    NiTextKey* pkTargetPrevKey = NULL;
    NiTextKey* pkTargetNextKey = NULL;
    for (ui = 0; ui < uiNumKeys && !(bPrevFound && bNextFound); ui++)
    {
        if (!bPrevFound &&
            stricmp(pkKeys[ui].GetText(), pkPrevKey->GetText()) == 0)
        {
            pkTargetPrevKey = &(pkKeys[ui]);
            bPrevFound = true;
        }
        if (!bNextFound &&
            stricmp(pkKeys[ui].GetText(), pkNextKey->GetText()) == 0)
        {
            pkTargetNextKey = &(pkKeys[ui]);
            bNextFound = true;
        }
    }

    // If this assertion is hit, the target sequence does not contain a
    // corresponding "morph:" text key.
    assert(bPrevFound && bNextFound);

    float fTargetHi = 0.0f, fTargetLo = 0.0f;

    if (pkTargetPrevKey == pkTargetNextKey)
    {
        fTargetLo = pkTargetPrevKey->GetTime();
        fTargetHi = pkTargetNextKey->GetTime();

        if (bCreateNext)
            fTargetHi += m_fEndKeyTime - m_fBeginKeyTime;
        else
            fTargetLo -= (m_fEndKeyTime - m_fBeginKeyTime);
    }
    else
    {
        if (pkTargetNextKey)
            fTargetHi = pkTargetNextKey->GetTime();
        if (pkTargetPrevKey)
            fTargetLo = pkTargetPrevKey->GetTime();

        // Handle case where tags "cross"
        if (fTargetLo > fTargetHi)
            fTargetHi += m_fEndKeyTime - m_fBeginKeyTime;
    }

    float fTargetFrame = fTargetLo + fSourceRatio * (fTargetHi - fTargetLo);

    if (fTargetFrame < m_fBeginKeyTime)
        fTargetFrame += m_fEndKeyTime - m_fBeginKeyTime;
    else if (fTargetFrame > m_fEndKeyTime)
        fTargetFrame -= m_fEndKeyTime - m_fBeginKeyTime;

    return fTargetFrame;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006C5FC0 XB1.2.1 0x82667A60 PC1.2 0x00960D60 PC1.1 0x00711750 PC1.0 0x007119A0 XB1.0 ?.
float NiControllerSequence::ComputeScaledTime(float fTime, bool bStoreLastTime)
{
    // ComputeScaledTime converts the incoming time value to scaled time
    // using the object's frequency and phase values in combination with the
    // cycle type.  The returned scaled time will most often represent the
    // time units found in the animation keys.

    float fScaledTime = 0.0f;

    float fWeightedLastTime = m_fWeightedLastTime;
    float fDeltaTime;
    if (m_fLastTime == -NI_INFINITY)
    {
        fWeightedLastTime = 0.0f;
        fDeltaTime = fTime;
    }
    else
    {
        fDeltaTime = fTime - m_fLastTime;
    }

    fWeightedLastTime += m_fFrequency * fDeltaTime;
    float scaledTime = fWeightedLastTime;
    if (m_eCycleType == NiTimeController::LOOP)
    {
        const float fSpan = m_fEndKeyTime - m_fBeginKeyTime;
        if (fSpan != 0.0f)
        {
            float fdeltaTime = scaledTime - m_fBeginKeyTime;
            if (fdeltaTime == fSpan)
                scaledTime = m_fEndKeyTime;
            else
                scaledTime = static_cast<float>(fmod(fdeltaTime, fSpan)) +
                    m_fBeginKeyTime;
            if (scaledTime < m_fBeginKeyTime)
                scaledTime += fSpan;
        }
        else
            scaledTime = m_fBeginKeyTime;
    }

    if (scaledTime > m_fEndKeyTime)
        scaledTime = m_fEndKeyTime;
    else if (scaledTime < m_fBeginKeyTime)
        scaledTime = m_fBeginKeyTime;

    if (bStoreLastTime)
    {
        m_fWeightedLastTime = fWeightedLastTime;
        m_fLastTime = fTime;
        m_fLastScaledTime = scaledTime;
    }
    return scaledTime;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C6DC0 XB1.2.1 ? PC1.2 0x00961B10 PC1.1 0x00712460 PC1.0 0x00712660 XB1.0 ?.
void NiControllerSequence::SetInterpsWeightAndTime(float fWeight, float fEaseSpinner, float fTime)
{
    assert(m_eState != INACTIVE);
#ifdef VIBLIVION
    float motionEase = fEaseSpinner;
    const float offset = NiBlendAccumTransformInterpolator::ms_fMotionWeightOffset;
    if (offset > 0.0f && (m_eState == EASEIN || m_eState == EASEOUT) && m_fEndTime > m_fStartTime)
    {
        const float change = offset / (m_fEndTime - m_fStartTime);
        motionEase += m_eState == EASEIN ? change : -change;
        if (motionEase < 0.0f) motionEase = 0.0f;
        if (motionEase > 1.0f) motionEase = 1.0f;
    }
#endif

    for (unsigned int ui = 0; ui < m_uiArraySize; ui++)
    {
        InterpArrayItem& kItem = m_pkInterpArray[ui];
        if (kItem.m_pkBlendInterp)
        {
            kItem.m_pkBlendInterp->SetWeight(fWeight, kItem.m_ucBlendIdx);
#ifdef VIBLIVION
            if (motionEase != fEaseSpinner
                && kItem.m_pkBlendInterp->GetRTTI() == &NiBlendAccumTransformInterpolator::ms_RTTI)
                kItem.m_pkBlendInterp->SetEaseSpinner(motionEase, kItem.m_ucBlendIdx);
            else
#endif
            kItem.m_pkBlendInterp->SetEaseSpinner(fEaseSpinner,
                kItem.m_ucBlendIdx);
            kItem.m_pkBlendInterp->SetTime(fTime, kItem.m_ucBlendIdx);
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006C6ED0 XB1.2.1 0x82667B80 PC1.2 0x00961C20 PC1.1 0x00712570 PC1.0 0x00712770 XB1.0 ?.
bool NiControllerSequence::VerifyMatchingMorphKeys(NiControllerSequence* pkTimeSyncSeq)
{
    if (!m_spTextKeys || !pkTimeSyncSeq->m_spTextKeys)
    {
        return false;
    }

    unsigned int uiNumKeys1, uiNumKeys2;
    NiTextKey* pkKeys1 = pkTimeSyncSeq->m_spTextKeys->GetKeys(uiNumKeys1);
    NiTextKey* pkKeys2 = m_spTextKeys->GetKeys(uiNumKeys2);

    // Check that every "morph:" text key in pkTimeSyncSeq has an exact
    // match in this sequence.
    bool bMorphKeysExist1 = false;
    unsigned int ui;
    for (ui = 0; ui < uiNumKeys1; ui++)
    {
        const char* pcText1 = pkKeys1[ui].GetText();
        if (_strnicmp(pcText1, NiControllerSequence::pMorphTag,
            NiControllerSequence::iMorphTagLen) == 0)
        {
            bMorphKeysExist1 = true;
            bool bFound = false;
            for (unsigned int uj = 0; uj < uiNumKeys2; uj++)
            {
                const char* pcText2 = pkKeys2[uj].GetText();
                assert(pcText2);
                if (strcmp(pcText1, pcText2) == 0)
                {
                    bFound = true;
                    break;
                }
            }
            if (!bFound)
            {
                return false;
            }
        }
    }
    if (!bMorphKeysExist1)
    {
        return false;
    }

    // Check that every "morph:" text key in this sequence has an exact match
    // in pkTimeSyncSequence.
    bool bMorphKeysExist2 = false;
    for (ui = 0; ui < uiNumKeys2; ui++)
    {
        const char* pcText2 = pkKeys2[ui].GetText();
        if (_strnicmp(pcText2, NiControllerSequence::pMorphTag,
            NiControllerSequence::iMorphTagLen) == 0)
        {
            bMorphKeysExist2 = true;
            bool bFound = false;
            for (unsigned int uj = 0; uj < uiNumKeys1; uj++)
            {
                const char* pcText1 = pkKeys1[uj].GetText();
                assert(pcText1);
                if (strcmp(pcText2, pcText1) == 0)
                {
                    bFound = true;
                    break;
                }
            }
            if (!bFound)
            {
                return false;
            }
        }
    }
    if (!bMorphKeysExist2)
    {
        return false;
    }

    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C87A0 XB1.2.1 0x8266B520 PC1.2 0x009634F0 PC1.1 0x00713D20 PC1.0 0x00713F20 XB1.0 ?.
NiObject* NiControllerSequence::CreateClone(NiCloningProcess& kCloning)
{
    NiControllerSequence* pkClone = new NiControllerSequence;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006C70A0 XB1.2.1 0x826696C8 PC1.2 0x00961DF0 PC1.1 0x00712760 PC1.0 0x00712960 XB1.0 ?.
void NiControllerSequence::CopyMembers(NiControllerSequence* pkDest, NiCloningProcess& kCloning)
{
    NiObject::CopyMembers(pkDest, kCloning);

    pkDest->SetName(m_pcName);

    pkDest->m_uiArraySize = m_uiArraySize;
    pkDest->m_uiArrayGrowBy = m_uiArrayGrowBy;
    pkDest->m_pkInterpArray = new InterpArrayItem[m_uiArraySize];
    pkDest->m_pkIDTagArray = new IDTag[m_uiArraySize];
    for (unsigned int ui = 0; ui < m_uiArraySize; ui++)
    {
        if (m_pkInterpArray[ui].m_spInterpolator != NULL)
        {
            if (!m_pkOwner)
            {
                pkDest->m_pkInterpArray[ui].m_spInterpolator =
                    (NiInterpolator*) m_pkInterpArray[ui].m_spInterpolator
                    ->CreateClone(kCloning);

                if (m_pkInterpArray[ui].m_spInterpCtlr != NULL)
                {
                    // This case should only happen if this sequence has
                    // been converted from an old sequence and has not been
                    // yet added to a manager. In this case, the interp
                    // controller must have CreateClone called on it, since
                    // it does not yet exist in the scene graph.
                    pkDest->m_pkInterpArray[ui].m_spInterpCtlr =
                        (NiInterpController*) m_pkInterpArray[ui]
                        .m_spInterpCtlr->CreateClone(kCloning);
                }
            }
            else
            {
                pkDest->m_pkInterpArray[ui].m_spInterpolator =
                    (NiInterpolator*) m_pkInterpArray[ui].m_spInterpolator
                    ->CreateSharedClone(kCloning);

                pkDest->m_pkInterpArray[ui].m_ucBlendIdx =
                    m_pkInterpArray[ui].m_ucBlendIdx;
            }
        }

        pkDest->m_pkInterpArray[ui].m_ucPriority =
            m_pkInterpArray[ui].m_ucPriority;
        pkDest->m_pkIDTagArray[ui] = m_pkIDTagArray[ui];
    }

    pkDest->m_fSeqWeight = m_fSeqWeight;

    pkDest->m_spTextKeys = m_spTextKeys;

    pkDest->m_eCycleType = m_eCycleType;
    pkDest->m_fFrequency = m_fFrequency;
#ifdef VIBLIVION
    pkDest->m_fGaitRate = m_fGaitRate;
#endif
    pkDest->m_fBeginKeyTime = m_fBeginKeyTime;
    pkDest->m_fEndKeyTime = m_fEndKeyTime;

    pkDest->SetAccumRootName(m_pcAccumRoot);
    pkDest->m_spStringPalette = m_spStringPalette;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C7470 XB1.2.1 0x82669A50 PC1.2 0x009621C0 PC1.1 0x00712A80 PC1.0 0x00712C80 XB1.0 ?.
void NiControllerSequence::ProcessClone(NiCloningProcess& kCloning)
{
    NiObject::ProcessClone(kCloning);

    NiObject* pkClone;
    bool bCloned = kCloning.m_pkCloneMap->GetAt(this, pkClone);
    assert(bCloned);
    NiControllerSequence* pkDest = (NiControllerSequence*) pkClone;

    for (unsigned int ui = 0; ui < m_uiArraySize; ui++)
    {
        if (m_pkInterpArray[ui].m_spInterpolator != NULL)
        {
            if (!m_pkOwner)
            {
                m_pkInterpArray[ui].m_spInterpolator->ProcessClone(kCloning);

                if (m_pkInterpArray[ui].m_spInterpCtlr)
                {
                    m_pkInterpArray[ui].m_spInterpCtlr->ProcessClone(
                        kCloning);
                }
            }
            else
            {
                if (m_eState == INACTIVE)
                {
                    m_pkInterpArray[ui].m_spInterpolator->ProcessClone(
                        kCloning);
                }
                else
                {
                    bCloned = kCloning.m_pkCloneMap->GetAt(
                        m_pkInterpArray[ui].m_spInterpolator, pkClone);
                    if (bCloned)
                    {
                        pkDest->m_pkInterpArray[ui].m_spInterpolator =
                            (NiInterpolator*) pkClone;
                    }
                    else
                    {
                        pkDest->m_pkInterpArray[ui].m_spInterpolator =
                            m_pkInterpArray[ui].m_spInterpolator;
                    }
                }

                bCloned = kCloning.m_pkCloneMap->GetAt(
                    m_pkInterpArray[ui].m_spInterpCtlr, pkClone);
                if (bCloned)
                {
                    pkDest->m_pkInterpArray[ui].m_spInterpCtlr =
                        (NiInterpController*) pkClone;
                }
                else
                {
                    pkDest->m_pkInterpArray[ui].m_spInterpCtlr =
                        m_pkInterpArray[ui].m_spInterpCtlr;
                }

                bCloned = kCloning.m_pkCloneMap->GetAt(
                    m_pkInterpArray[ui].m_pkBlendInterp, pkClone);
                if (bCloned)
                {
                    pkDest->m_pkInterpArray[ui].m_pkBlendInterp =
                        (NiBlendInterpolator*) pkClone;
                }
                else
                {
                    pkDest->m_pkInterpArray[ui].m_pkBlendInterp =
                        m_pkInterpArray[ui].m_pkBlendInterp;
                }
            }
        }
    }

    bCloned = kCloning.m_pkCloneMap->GetAt(m_pkOwner, pkClone);
    if (bCloned)
    {
        pkDest->m_pkOwner = (NiControllerManager*) pkClone;
    }
    else
    {
        pkDest->m_pkOwner = m_pkOwner;
    }

    bCloned = kCloning.m_pkCloneMap->GetAt(m_pkPartnerSequence, pkClone);
    if (bCloned)
    {
        pkDest->m_pkPartnerSequence = (NiControllerSequence*) pkClone;
    }
    else
    {
        pkDest->m_pkPartnerSequence = m_pkPartnerSequence;
    }

    bCloned = kCloning.m_pkCloneMap->GetAt(m_pkAccumRoot, pkClone);
    if (bCloned)
    {
        pkDest->m_pkAccumRoot = (NiAVObject*) pkClone;
    }
    else
    {
        pkDest->m_pkAccumRoot = m_pkAccumRoot;
    }
}

// Name & locals src: OR PDB. Args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006C8A60 XB1.2.1 0x8266B648 PC1.2 0x009637B0 PC1.1 0x00713FB0 PC1.0 0x007141B0 XB1.0 ?.
void NiControllerSequence::IDTag::LoadBinary(NiStream& kStream)
{
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 113))
    {
        char* pcString = NULL;
        kStream.LoadCString(pcString);
        SetAVObjectName(pcString);
        delete[] pcString;

        pcString = NULL;
        kStream.LoadCString(pcString);
        SetPropertyType(pcString);
        delete[] pcString;

        pcString = NULL;
        kStream.LoadCString(pcString);
        SetCtlrType(pcString);
        delete[] pcString;

        pcString = NULL;
        kStream.LoadCString(pcString);
        SetCtlrID(pcString);
        delete[] pcString;

        pcString = NULL;
        kStream.LoadCString(pcString);
        SetInterpolatorID(pcString);
        delete[] pcString;
    }
    else
    {
        m_spStringPalette = static_cast<NiStringPalette*>(
            kStream.ResolveLinkID());
        UInt32 uiTemp;
        NiStreamLoadBinary(kStream, uiTemp);
        m_usAVObjectName = static_cast<UInt16>(uiTemp);
        NiStreamLoadBinary(kStream, uiTemp);
        m_usPropertyType = static_cast<UInt16>(uiTemp);
        NiStreamLoadBinary(kStream, uiTemp);
        m_usCtlrType = static_cast<UInt16>(uiTemp);
        NiStreamLoadBinary(kStream, uiTemp);
        m_usCtlrID = static_cast<UInt16>(uiTemp);
        NiStreamLoadBinary(kStream, uiTemp);
        m_usInterpolatorID = static_cast<UInt16>(uiTemp);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006C8920 XB1.2.1 0x82669C90 PC1.2 0x00963670 PC1.1 0x00713E80 PC1.0 0x00714080 XB1.0 ?.
void NiControllerSequence::IDTag::SaveBinary(NiStream& stream)
{
    stream.SaveLinkID(m_spStringPalette);
    UInt32 value;
    value = m_usAVObjectName == 0xFFFF ? 0xFFFFFFFF : m_usAVObjectName;
    NiStreamSaveBinary(stream, value);
    value = m_usPropertyType == 0xFFFF ? 0xFFFFFFFF : m_usPropertyType;
    NiStreamSaveBinary(stream, value);
    value = m_usCtlrType == 0xFFFF ? 0xFFFFFFFF : m_usCtlrType;
    NiStreamSaveBinary(stream, value);
    value = m_usCtlrID == 0xFFFF ? 0xFFFFFFFF : m_usCtlrID;
    NiStreamSaveBinary(stream, value);
    value = m_usInterpolatorID == 0xFFFF ? 0xFFFFFFFF : m_usInterpolatorID;
    NiStreamSaveBinary(stream, value);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiControllerSequence::InterpArrayItem::SaveBinary(NiStream& kStream)
{
    kStream.SaveLinkID(m_spInterpolator);
    kStream.SaveLinkID(m_spInterpCtlr);
    NiStreamSaveBinary(kStream, m_ucPriority);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006C77A0 XB1.2.1 0x82667F00 PC1.2 0x009624F0 PC1.1 0x00712D90 PC1.0 0x00712F90 XB1.0 ?.
bool NiControllerSequence::RegisterStreamables(NiStream& kStream)
{
    if (!NiObject::RegisterStreamables(kStream))
        return false;
    for (UInt32 ui = 0; ui < m_uiArraySize; ++ui)
    {
        InterpArrayItem* item = &m_pkInterpArray[ui];
        if (item->m_spInterpolator)
            item->m_spInterpolator->RegisterStreamables(kStream);
        if (item->m_spInterpCtlr)
            item->m_spInterpCtlr->RegisterStreamables(kStream);
        m_pkIDTagArray[ui].m_spStringPalette->RegisterStreamables(kStream);
    }

    if (m_spTextKeys)
        m_spTextKeys->RegisterStreamables(kStream);
    if (m_spStringPalette)
        m_spStringPalette->RegisterStreamables(kStream);
    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006C8C90 XB1.2.1 0x8266B8B8 PC1.2 0x009639E0 PC1.1 0x00714200 PC1.0 0x00714400 XB1.0 ?.
void NiControllerSequence::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);

    kStream.SaveCString(m_pcName);

    NiStreamSaveBinary(kStream, m_uiArraySize);
    NiStreamSaveBinary(kStream, m_uiArrayGrowBy);
    for (UInt32 ui = 0; ui < m_uiArraySize; ++ui)
    {
        m_pkInterpArray[ui].SaveBinary(kStream);
        m_pkIDTagArray[ui].SaveBinary(kStream);
    }

    NiStreamSaveBinary(kStream, m_fSeqWeight);

    kStream.SaveLinkID(m_spTextKeys);

    NiStreamSaveEnum(kStream, m_eCycleType);
    NiStreamSaveBinary(kStream, m_fFrequency);
    NiStreamSaveBinary(kStream, m_fBeginKeyTime);
    NiStreamSaveBinary(kStream, m_fEndKeyTime);

    kStream.SaveLinkID(m_pkOwner);
    kStream.SaveCString(m_pcAccumRoot);
    kStream.SaveLinkID(m_spStringPalette);
}

// Name & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006C76C0 XB1.2.1 0x82667D50 PC1.2 0x00962410 PC1.1 0x00712CC0 PC1.0 0x00712EC0 XB1.0 ?.
bool NiControllerSequence::InterpArrayItem::IsEqual(const InterpArrayItem& dest)
{
    if ((m_spInterpolator && !dest.m_spInterpolator) ||
        (!m_spInterpolator && dest.m_spInterpolator) ||
        (m_spInterpolator && dest.m_spInterpolator &&
        !m_spInterpolator->IsEqual(dest.m_spInterpolator)))
    {
        return false;
    }

    if ((m_spInterpCtlr && !dest.m_spInterpCtlr) ||
        (!m_spInterpCtlr && dest.m_spInterpCtlr) ||
        (m_spInterpCtlr && dest.m_spInterpCtlr &&
        !m_spInterpCtlr->IsEqual(dest.m_spInterpCtlr)))
    {
        return false;
    }

    if (m_ucPriority != dest.m_ucPriority)
        return false;
    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006C7740 XB1.2.1 0x82667E50 PC1.2 0x00962490 PC1.1 0x00712D30 PC1.0 0x00712F30 XB1.0 ?.
bool NiControllerSequence::IDTag::IsEqual(const IDTag& kDest)
{
    assert(m_spStringPalette && kDest.m_spStringPalette);

    if (!m_spStringPalette->IsEqual(kDest.m_spStringPalette) ||
        m_usAVObjectName != kDest.m_usAVObjectName ||
        m_usPropertyType != kDest.m_usPropertyType ||
        m_usCtlrType != kDest.m_usCtlrType ||
        m_usCtlrID != kDest.m_usCtlrID ||
        m_usInterpolatorID != kDest.m_usInterpolatorID)
    {
        return false;
    }

    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006C8E40 XB1.2.1 0x8266BAD8 PC1.2 0x00963B90 PC1.1 0x00714390 PC1.0 0x00714590 XB1.0 ?.
void NiControllerSequence::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);

    // Conversion code.
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        kStream.LoadCString(m_pcName);
        kStream.LoadCString(m_pcAccumRoot);
        kStream.ReadLinkID();   // m_spTextKeys

        NiStreamLoadBinary(kStream, m_uiArraySize);
        m_uiArrayGrowBy = 12;
        m_pkInterpArray = new InterpArrayItem[m_uiArraySize];
        m_pkIDTagArray = new IDTag[m_uiArraySize];
        m_spStringPalette = new NiStringPalette(m_uiArraySize * 320 *
            sizeof(char));

        for (unsigned int ui = 0; ui < m_uiArraySize; ui++)
        {
            m_pkIDTagArray[ui].SetStringPalette(m_spStringPalette);

            char* pcName = 0;
            kStream.LoadCString(pcName);
            m_pkIDTagArray[ui].SetAVObjectName(pcName);
            delete[] pcName;

            kStream.ReadLinkID();   // m_kControllers[ui]
        }

        return;
    }

    kStream.LoadCString(m_pcName);

    NiStreamLoadBinary(kStream, m_uiArraySize);
    NiStreamLoadBinary(kStream, m_uiArrayGrowBy);
    m_pkInterpArray = new InterpArrayItem[m_uiArraySize];
    m_pkIDTagArray = new IDTag[m_uiArraySize];

    if (kStream.GetFileVersion() < 0x0A010071)
    {
        m_spStringPalette = new NiStringPalette(m_uiArraySize * 320 *
            sizeof(char));
    }

    for (unsigned int ui = 0; ui < m_uiArraySize; ui++)
    {
        if (kStream.GetFileVersion() < 0x0A010071)
        {
            m_pkIDTagArray[ui].SetStringPalette(m_spStringPalette);
        }

        m_pkInterpArray[ui].LoadBinary(kStream);
        m_pkIDTagArray[ui].LoadBinary(kStream);
    }

    NiStreamLoadBinary(kStream, m_fSeqWeight);

    kStream.ReadLinkID();   // m_spTextKeys

    NiStreamLoadEnum(kStream, m_eCycleType);
    NiStreamLoadBinary(kStream, m_fFrequency);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 3, 0, 1))
    {
        // Phase is no longer supported and is thrown out.
        float fPhase;
        NiStreamLoadBinary(kStream, fPhase);
    }

    NiStreamLoadBinary(kStream, m_fBeginKeyTime);
    NiStreamLoadBinary(kStream, m_fEndKeyTime);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 107))
    {
        NiBool bPlayBackwards;
        NiStreamLoadBinary(kStream, bPlayBackwards);
    }

    kStream.ReadLinkID();   // m_pkOwner

    kStream.LoadCString(m_pcAccumRoot);

    if (kStream.GetFileVersion() >= 0x0A010071)
    {
        m_spStringPalette = (NiStringPalette*) kStream.ResolveLinkID();
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiInterpController::IsKindOf; +&; +::ms_RTTI).
// FUNCTION PC1.2.1 0x006C7AD0 XB1.2.1 0x82668008 PC1.2 0x00962820 PC1.1 0x007130A0 PC1.0 0x007132A0 XB1.0 ?.
void NiControllerSequence::LinkObject(NiStream& kStream)
{
    NiObject::LinkObject(kStream);

    // Conversion code.
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        m_spTextKeys = (NiTextKeyExtraData*) kStream.GetObjectFromLinkID();

        for (unsigned int ui = 0; ui < m_uiArraySize; ui++)
        {
            NiTimeController* pkCtlr = (NiTimeController*)
                kStream.GetObjectFromLinkID();
            assert(NiInterpController::IsKindOf(&NiInterpController::ms_RTTI, pkCtlr));
            m_pkInterpArray[ui].m_spInterpCtlr = (NiInterpController*) pkCtlr;
        }

        return;
    }

    m_spTextKeys = (NiTextKeyExtraData*) kStream.GetObjectFromLinkID();
    m_pkOwner = (NiControllerManager*) kStream.GetObjectFromLinkID();
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006CACE0 XB1.2.1 0x8266D2C0 PC1.2 0x00965A30 PC1.1 0x00716220 PC1.0 0x00716480 XB1.0 ?.
void NiControllerSequence::PostLinkObject(NiStream& kStream)
{
    NiObject::PostLinkObject(kStream);

    // Conversion code for files older than 10.1.0.104.
    if (kStream.GetFileVersion() < 0x0A010068)
    {
        // Find maximum time range for sequence.
        m_fBeginKeyTime = NI_INFINITY;
        m_fEndKeyTime = -NI_INFINITY;
        UInt32 ui;
        for (ui = 0; ui < m_uiArraySize; ++ui)
        {
            NiTimeController* pkCtlr = m_pkInterpArray[ui].m_spInterpCtlr;
            if (pkCtlr->GetBeginKeyTime() < m_fBeginKeyTime)
                m_fBeginKeyTime = pkCtlr->GetBeginKeyTime();
            if (pkCtlr->GetEndKeyTime() > m_fEndKeyTime)
                m_fEndKeyTime = pkCtlr->GetEndKeyTime();
        }
        if (m_fBeginKeyTime == NI_INFINITY && m_fEndKeyTime == -NI_INFINITY)
            m_fBeginKeyTime = m_fEndKeyTime = 0.0f;

        // Retrieve names and controllers stored earlier.
        NiTArray<char*> kNames(m_uiArraySize, 1);
        NiTArray<NiPointer<NiInterpController> > kCtlrs(m_uiArraySize, 1);
        for (ui = 0; ui < m_uiArraySize; ++ui)
        {
            const char* pcStoredName = m_pkIDTagArray[ui].GetAVObjectName();
            size_t uiLen = strlen(pcStoredName) + 1;
            char* pcName = new char[uiLen];
            NiStrcpy(pcName, uiLen, pcStoredName);
            kNames.SetAt(ui, pcName);
            m_pkIDTagArray[ui].ClearValues();

            NiInterpController* pkCtlr = m_pkInterpArray[ui].m_spInterpCtlr;
            kCtlrs.SetAt(ui, pkCtlr);
            m_pkInterpArray[ui].ClearValues();
        }

        // Add name/controller pairs.
        for (ui = 0; ui < kCtlrs.GetSize(); ++ui)
        {
            NiInterpController* pkCtlr = kCtlrs.GetAt(ui);
            if (ui == 0)
            {
                m_eCycleType = pkCtlr->GetCycleType();
                if (m_eCycleType != NiTimeController::CLAMP &&
                    m_eCycleType != NiTimeController::LOOP)
                {
                    // Only LOOP and CLAMP are supported by sequences. Set
                    // this sequence to LOOP.
                    m_eCycleType = NiTimeController::LOOP;
                }
                m_fFrequency = pkCtlr->GetFrequency();
            }
            AddNameControllerPair(kNames.GetAt(ui), pkCtlr);
        }

        // Delete allocated names.
        for (ui = 0; ui < kNames.GetSize(); ++ui)
            delete[] kNames.GetAt(ui);
    }
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006C7BB0 XB1.2.1 0x826680B8 PC1.2 0x00962900 PC1.1 0x007131F0 PC1.0 0x007133F0 XB1.0 ?.
bool NiControllerSequence::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
    {
        return false;
    }

    NiControllerSequence* dest = static_cast<NiControllerSequence*>(pkObject);

    if ((m_pcName && !dest->m_pcName) ||
        (!m_pcName && dest->m_pcName) ||
        (m_pcName && dest->m_pcName &&
            _stricmp(m_pcName, dest->m_pcName) != 0))
    {
        return false;
    }

    if (m_uiArraySize != dest->m_uiArraySize ||
        m_uiArrayGrowBy != dest->m_uiArrayGrowBy)
    {
        return false;
    }

    for (UInt32 ui = 0; ui < m_uiArraySize; ui++)
    {
        if (!m_pkInterpArray[ui].IsEqual(dest->m_pkInterpArray[ui]) ||
            !m_pkIDTagArray[ui].IsEqual(dest->m_pkIDTagArray[ui]))
        {
            return false;
        }
    }

    if (m_fSeqWeight != dest->m_fSeqWeight)
    {
        return false;
    }

    if ((m_spTextKeys && !dest->m_spTextKeys) ||
        (!m_spTextKeys && dest->m_spTextKeys) ||
        (m_spTextKeys && dest->m_spTextKeys &&
            !m_spTextKeys->IsEqual(dest->m_spTextKeys)))
    {
        return false;
    }

    if (m_eCycleType != dest->m_eCycleType ||
        m_fFrequency != dest->m_fFrequency ||
        m_fBeginKeyTime != dest->m_fBeginKeyTime ||
        m_fEndKeyTime != dest->m_fEndKeyTime)
    {
        return false;
    }

    if ((m_pkOwner && !dest->m_pkOwner) ||
        (!m_pkOwner && dest->m_pkOwner) ||
        (m_pkOwner && dest->m_pkOwner &&
            !m_pkOwner->IsEqual(dest->m_pkOwner)))
    {
        return false;
    }

    if ((m_pcAccumRoot && !dest->m_pcAccumRoot) ||
        (!m_pcAccumRoot && dest->m_pcAccumRoot) ||
        (m_pcAccumRoot && dest->m_pcAccumRoot &&
            strcmp(m_pcAccumRoot, dest->m_pcAccumRoot) != 0))
    {
        return false;
    }

    if (!m_spStringPalette->IsEqual(dest->m_spStringPalette))
    {
        return false;
    }

    return true;
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x006C6140 XB1.2.1 0x826674F0 PC1.2 0x00960EE0 PC1.1 0x00711870 PC1.0 0x00711AC0 XB1.0 ?.
char* NiControllerSequence::GetViewerString(const char* apPrefix, AnimState aeState)
{
    char* result = new char[strlen(apPrefix) + 0x20];
    const char* name;
    switch (aeState)
    {
    case INACTIVE: name = "INACTIVE"; break;
    case ANIMATING: name = "ANIMATING"; break;
    case EASEIN: name = "EASEIN"; break;
    case EASEOUT: name = "EASEOUT"; break;
    case TRANSSOURCE: name = "TRANSSOURCE"; break;
    case TRANSDEST: name = "TRANSDEST"; break;
    case MORPHSOURCE: name = "MORPHSOURCE"; break;
    }
    sprintf(result, "%s = %s", apPrefix, name);
    return result;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006C9420 XB1.2.1 0x8266A020 PC1.2 0x00964170 PC1.1 0x00714960 PC1.0 0x00714B60 XB1.0 ?.
void NiControllerSequence::CopySequenceMembers(NiControllerSequence* pDest,
    NiCloningProcess& kCloning)
{
    for (UInt32 ui = 0; ui < pDest->m_uiArraySize; ui++)
    {
        NiPointer<NiInterpolator> removed = pDest->RemoveInterpolator(ui);
    }
    delete[] pDest->m_pkInterpArray;
    delete[] pDest->m_pkIDTagArray;
    CopyMembers(pDest, kCloning);
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006CA440 XB1.2.1 0x8266C0D0 PC1.2 0x00965190 PC1.1 0x007159F0 PC1.0 0x00715C50 XB1.0 ?.
void NiControllerSequence::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    NiObject::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    apStrings->Add(GetViewerString("State", m_eState));
    apStrings->Add(NiGetViewerString("ArraySize", m_uiArraySize));
    apStrings->Add(NiGetViewerString("Weight", m_fSeqWeight));
    apStrings->Add(NiTimeController::GetViewerString("CycleType", m_eCycleType));
    apStrings->Add(NiGetViewerString("Freq", m_fFrequency));
    apStrings->Add(NiGetViewerString("Begin", m_fBeginKeyTime));
    apStrings->Add(NiGetViewerString("End", m_fEndKeyTime));
    apStrings->Add(NiGetViewerString("Last", m_fLastTime));
    apStrings->Add(NiGetViewerString("Offset", m_fOffset));
    apStrings->Add(NiGetViewerString("Start", m_fStartTime));
    apStrings->Add(NiGetViewerString("End", m_fEndTime));
    apStrings->Add(NiGetViewerString("WeightLast", m_fWeightedLastTime));
    apStrings->Add(NiGetViewerString("LastScaled", m_fLastScaledTime));
}

// FUNCTION PC1.2.1 0x006CB090 XB1.2.1 0x8266D708 PC1.2 0x00965DE0 PC1.1 0x007165B0 PC1.0 0x00716810 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C7840 XB1.2.1 0x82669DE8 PC1.2 0x00962590 PC1.1 0x00712E20 PC1.0 0x00713020 XB1.0 ?.
NiObject* NiControllerSequence::CreateObject()
{
    return new NiControllerSequence;
}

// FUNCTION PC1.2.1 0x006C7F60 XB1.2.1 ? PC1.2 0x00962CB0 PC1.1 0x00713580 PC1.0 0x00713780 XB1.0 ?.
template class NiTArray<NiPointer<NiInterpController> >;

// DEST PC1.2.1 0x00A26830 XB1.2.1 ? PC1.2 0x00A27880 PC1.1 0x009FA6F0 PC1.0 0x009E9080 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3CB30 XB1.2.1 ? PC1.2 0x00BA7738 PC1.1 0x00B62360 PC1.0 0x00B486E0 XB1.0 ?. Name src: OR PDB
NiPointer<NiStringPalette> NiControllerSequence::k_spStringPalette;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006C6400 XB1.2.1 ? PC1.2 0x00961150 PC1.1 0x00711B10 PC1.0 0x00711D10 XB1.0 ?.
NiStringPalette* NiControllerSequence::GetStaticStringPalette()
{
    if (!k_spStringPalette)
        k_spStringPalette = new NiStringPalette(256);
    return k_spStringPalette;
}

// Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006C7FB0 XB1.2.1 0x82668758 PC1.2 0x00962D00 PC1.1 0x007135D0 PC1.0 0x007137D0 XB1.0 ?.
NiControllerSequence::NiControllerSequence(const char* pcName, UInt32 uiArraySize, UInt32 uiArrayGrowBy, NiStringPalette* pkStringPalette)
    : m_pcName(0), m_uiArraySize(uiArraySize), m_uiArrayGrowBy(uiArrayGrowBy), m_pkInterpArray(0), m_pkIDTagArray(0),
      m_fSeqWeight(1.0f), m_spTextKeys(0), m_eCycleType(NiTimeController::LOOP), m_fFrequency(1.0f),
      m_fBeginKeyTime(NI_INFINITY), m_fEndKeyTime(-NI_INFINITY), m_fLastTime(-NI_INFINITY),
      m_fWeightedLastTime(-NI_INFINITY), m_fLastScaledTime(-NI_INFINITY), m_pkOwner(0), m_eState(INACTIVE),
      m_fOffset(-NI_INFINITY), m_fStartTime(-NI_INFINITY), m_fEndTime(-NI_INFINITY), m_fDestFrame(-NI_INFINITY),
      m_pkPartnerSequence(0), m_pcAccumRoot(0), m_pkAccumRoot(0), m_spStringPalette(pkStringPalette)
{
    SetName(pcName);

    if(m_uiArraySize > 0)
    {
        m_pkInterpArray = new InterpArrayItem[m_uiArraySize];
        m_pkIDTagArray = new IDTag[m_uiArraySize];
        for (UInt32 ui = 0; ui < m_uiArraySize; ++ui)
            m_pkIDTagArray[ui].SetStringPalette(GetStaticStringPalette());
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiInterpolatorPtr -> NiPointer<NiInterpolator>).
// FUNCTION PC1.2.1 0x006C6610 XB1.2.1 0x82668C48 PC1.2 0x00961360 PC1.1 0x00711D00 PC1.0 0x00711F00 XB1.0 ?.
NiPointer<NiInterpolator> NiControllerSequence::RemoveInterpolator(UInt32 uiIndex)
{
    assert(uiIndex < m_uiArraySize);

    NiPointer<NiInterpolator> spInterpolator = m_pkInterpArray[uiIndex]
        .m_spInterpolator;
    m_pkInterpArray[uiIndex].ClearValues();
    m_pkIDTagArray[uiIndex].ClearValues();

    return spInterpolator;
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006CB240 XB1.2.1 0x8266D8A8 PC1.2 0x00965F90 PC1.1 0x00716740 PC1.0 0x007169A0 XB1.0 ?.
NiPointer<NiControllerSequence> NiControllerSequence::CreateSequenceFromFile(const NiStream& kStream, unsigned int uiIndex)
{
    if (uiIndex >= kStream.GetObjectCount())
    {
        return NULL;
    }

    NiPointer<NiControllerSequence> spSequence = 0;
    if (kStream.GetFileVersion() < 0x05000000)
    {
        NiPointer<NiSequence> spOldSequence = NiSequence::CreateFromKFFile(
            kStream, uiIndex);
        spSequence = ConvertOldSequence(spOldSequence);
    }
    else
    {
        spSequence = static_cast<NiControllerSequence*>(NiObject::DynamicCast(
            &NiControllerSequence::ms_RTTI, kStream.GetObjectAt(uiIndex)));
    }
    return spSequence;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006CB0B0 XB1.2.1 0x8266D758 PC1.2 0x00965E00 PC1.1 0x007165D0 PC1.0 0x00716830 XB1.0 ?.
NiPointer<NiControllerSequence> NiControllerSequence::ConvertOldSequence(NiSequence* pkOldSequence)
{
    NiPointer<NiControllerSequence> spNewSequence = new NiControllerSequence(
        pkOldSequence->GetName(), pkOldSequence->GetCount(),
        pkOldSequence->GetCount(), 0);

    bool bFirstTime = true;
    for (UInt32 ui = 0; ui < pkOldSequence->GetCount(); ui++)
    {
        const char* pcName = pkOldSequence->GetObjectName(ui);
        NiTransformController* pkController = pkOldSequence->GetController(ui);
        if (pcName && pkController)
        {
            if (bFirstTime)
            {
                NiTimeController::CycleType eCycleType =
                    pkController->GetCycleType();
                if (eCycleType != NiTimeController::CLAMP &&
                    eCycleType != NiTimeController::LOOP)
                {
                    eCycleType = NiTimeController::LOOP;
                }
                spNewSequence->SetCycleType(eCycleType);
                spNewSequence->SetFrequency(pkController->GetFrequency());
                spNewSequence->SetBeginKeyTime(pkController->GetBeginKeyTime());
                spNewSequence->SetEndKeyTime(pkController->GetEndKeyTime());
                bFirstTime = false;
            }
            spNewSequence->AddNameControllerPair(pcName, pkController);
        }
    }

    spNewSequence->SetTextKeys(pkOldSequence->GetTextKeys());
    spNewSequence->SetAccumRootName(0);
    return spNewSequence;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x006C9F10 XB1.2.1 0x8266AF60 PC1.2 0x00964C60 PC1.1 0x007154B0 PC1.0 0x00715710 XB1.0 ?.
void NiControllerSequence::PopulatePoseSequence(NiControllerSequence* pkPoseSequence, unsigned int uiArraySize, NiControllerSequence* pkSequenceToSynchronize)
{
    UInt32 ui;
    for (ui = 0; ui < pkPoseSequence->GetArraySize(); ++ui)
        pkPoseSequence->RemoveInterpolator(ui);

    pkPoseSequence->SetCycleType(m_eCycleType);
    pkPoseSequence->SetFrequency(m_fFrequency);
    pkPoseSequence->SetBeginKeyTime(m_fBeginKeyTime);
    pkPoseSequence->SetEndKeyTime(m_fEndKeyTime);

    IDTag kNullID(m_spStringPalette);
    for (ui = 0; ui < m_uiArraySize; ui++)
    {
        InterpArrayItem& kItem = m_pkInterpArray[ui];
        NiInterpController* pkCtlr = kItem.m_spInterpCtlr;
        if (!kItem.m_spInterpolator || !pkCtlr)
            continue;

        bool add = false;
        if (pkSequenceToSynchronize)
        {
            for (unsigned int uj = 0;
                uj < pkSequenceToSynchronize->GetArraySize(); uj++)
            {
                if (pkCtlr == pkSequenceToSynchronize->GetControllerAt(uj))
                {
                    add = true;
                    break;
                }
            }
        }
        else
            add = true;

        if (add)
        {
            for (UInt32 uj = 0; uj < pkCtlr->GetInterpolatorCount(); ++uj)
            {
                if (pkCtlr->GetInterpolator(uj) == kItem.m_pkBlendInterp)
                {
                    NiInterpolator* pkInterpolator = pkCtlr->CreatePoseInterpolator(uj);
                    UInt32 uiNewIdx = pkPoseSequence->AddInterpolator(pkInterpolator, kNullID);
                    InterpArrayItem& kPoseItem = pkPoseSequence->m_pkInterpArray[uiNewIdx];
                    kPoseItem.m_pkBlendInterp = kItem.m_pkBlendInterp;
                    kPoseItem.m_spInterpCtlr = kItem.m_spInterpCtlr;
                    kPoseItem.m_ucPriority = kItem.m_ucPriority;
                    break;
                }
            }
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006C78B0 XB1.2.1 0x82669E30 PC1.2 0x00962600 PC1.1 0x00712E80 PC1.0 0x00713080 XB1.0 ?.
void NiControllerSequence::SwitchToStaticStringPalette()
{
    NiStringPalette* pkSP = GetStaticStringPalette();
    if (m_spStringPalette.GetPointer() == pkSP)
        return;

    for (UInt32 ui = 0; ui < m_uiArraySize; ++ui)
    {
        NiStringPalette* pstaticPalette = GetStaticStringPalette();
        const char* strAVObjectName = m_pkIDTagArray[ui].GetAVObjectName();
        const char* strPropertyType = m_pkIDTagArray[ui].GetPropertyType();
        const char* strCtlrType = m_pkIDTagArray[ui].GetCtlrType();
        const char* strCtlrID = m_pkIDTagArray[ui].GetCtlrID();
        const char* strInterpolatorID = m_pkIDTagArray[ui].GetInterpolatorID();

        UInt32 uiAVObjectName = strAVObjectName ? pstaticPalette->AddString(strAVObjectName) : 0xFFFFFFFF;
        UInt32 uiPropertyType = strPropertyType ? pstaticPalette->AddString(strPropertyType) : 0xFFFFFFFF;
        UInt32 uiCtlrType = strCtlrType ? pstaticPalette->AddString(strCtlrType) : 0xFFFFFFFF;
        UInt32 uiCtlrID = strCtlrID ? pstaticPalette->AddString(strCtlrID) : 0xFFFFFFFF;
        UInt32 uiInterpolatorID = strInterpolatorID ? pstaticPalette->AddString(strInterpolatorID) : 0xFFFFFFFF;

        m_pkIDTagArray[ui].SetStringPalette(pstaticPalette);
        IDTag& tag = m_pkIDTagArray[ui];
        tag.m_usAVObjectName = (UInt16)uiAVObjectName;
        tag.m_usPropertyType = (UInt16)uiPropertyType;
        tag.m_usCtlrType = (UInt16)uiCtlrType;
        tag.m_usCtlrID = (UInt16)uiCtlrID;
        tag.m_usInterpolatorID = (UInt16)uiInterpolatorID;
    }
    m_spStringPalette = pkSP;
}

// GLOBAL PC1.2.1 0x00B3CB00 XB1.2.1 ? PC1.2 0x00BA7708 PC1.1 0x00B6231C PC1.0 0x00B4869C XB1.0 ? `NiTArray<NiPointer<NiInterpController> >::SetAt'::`2'::$S1. Name src: inferred

// GLOBAL PC1.2.1 0x00B3CAFC XB1.2.1 ? PC1.2 0x00BA7704 PC1.1 0x00B62318 PC1.0 0x00B48698 XB1.0 ? `NiTArray<NiPointer<NiInterpController> >::SetAt'::`2'::null. Name src: inferred

// Name src: Gamebryo 1.2
const float NiControllerSequence::INVALID_TIME = -FLT_MAX;

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
float NiControllerSequence::GetTimeAt(const char* pcTextKey, float fCurrentTime)
{
    // Need to find first occurence of pcTextKey _after_ fCurrentTime.
    float fMatchFrame = m_fBeginKeyTime;
    float fCurrentFrame = ComputeScaledTime(fCurrentTime + m_fOffset, false);

    bool bFirstMatch = (m_eCycleType == NiTimeController::LOOP);
    bool bExactMatch = false;
    bool bFoundMatch = false;

    if (m_spTextKeys)
    {
        unsigned int uiNumKeys;
        NiTextKey* pkKeys = m_spTextKeys->GetKeys(uiNumKeys);
        for (unsigned int i = 0; i < uiNumKeys; i++)
        {
            if (strcmp(pkKeys[i].GetText(), pcTextKey) == 0)
            {
                bFoundMatch = true;

                float fTime = pkKeys[i].GetTime();
                if (fTime >= fCurrentFrame)
                {
                    fMatchFrame = fTime;
                    bExactMatch = true;
                    break;
                }
                if (bFirstMatch)
                {
                    fMatchFrame = fTime;
                    bFirstMatch = false;
                }
            }
        }
    }

    if (!bFoundMatch)
        return INVALID_TIME;

    if (!bExactMatch && m_eCycleType == NiTimeController::LOOP)
        fMatchFrame += m_fEndKeyTime - m_fBeginKeyTime;

    return (fMatchFrame - fCurrentFrame) / m_fFrequency + fCurrentTime;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
float NiControllerSequence::GetKeyTimeAt(const char* pcTextKey) const
{
    if (!pcTextKey || !m_spTextKeys)
        return INVALID_TIME;

    unsigned int uiNumKeys;
    NiTextKey* pkKeys = m_spTextKeys->GetKeys(uiNumKeys);
    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
    {
        if (strcmp(pkKeys[ui].GetText(), pcTextKey) == 0)
            return pkKeys[ui].GetTime();
    }

    return INVALID_TIME;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool NiControllerSequence::StartBlend(NiControllerSequence* pkDestSequence,
    float fDuration, const char* pcDestTextKey, int iPriority,
    float fSourceWeight, float fDestWeight,
    NiControllerSequence* pkTimeSyncSeq)
{
    // Determine the destination frame.
    float fDestFrame = 0.0f;
    if (pcDestTextKey)
    {
        float fKeyTime = pkDestSequence->GetKeyTimeAt(pcDestTextKey);
        if (fKeyTime != INVALID_TIME)
        {
            fDestFrame = fKeyTime;
        }
    }

    return StartBlend(pkDestSequence, fDuration, fDestFrame, iPriority,
        fSourceWeight, fDestWeight, pkTimeSyncSeq);
}
