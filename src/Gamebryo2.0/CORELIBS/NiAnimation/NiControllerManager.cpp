// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiKeyframeManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTransformController.h"
#include "OblivionVersion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObjectPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDefaultAVObjectPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffect.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiImageReader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiOldScreenSpace.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>
#include "Oblivion/AI/BSPlayerDistanceCheckController.h"

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C44C0 XB1.2.1 ? PC1.2 0x008E1D00 PC1.1 0x00703160 PC1.0 0x007033C0 XB1.0 ?.
template <>
inline NiTMapBase<NiTPointerAllocator<unsigned int>, const char *, NiAVObject * >::~NiTMapBase()
{
    RemoveAll();
    delete[] m_ppkHashTable;
}

// Name & args src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x007038D0 PC1.0 0x00703B30 XB1.0 ? NiTMapBase<NiTPointerAllocator<unsigned int>,char const *,NiAVObject *>::`scalar deleting destructor'.

// FUNCTION PC1.2.1 0x006C4870 XB1.2.1 ? PC1.2 0x0095F9B0 PC1.1 0x00703680 PC1.0 0x007038E0 XB1.0 ?.
template NiTMapBase<NiTPointerAllocator<unsigned int>, const char *, NiControllerSequence * >::~NiTMapBase();

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C44E0 XB1.2.1 ? PC1.2 0x0095F580 PC1.1 0x007032A0 PC1.0 0x00703500 XB1.0 ?.
template <>
NiTArray<NiPointer<NiControllerSequence> >::~NiTArray()
{
    delete[] m_pBase;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C7E60 XB1.2.1 ? PC1.2 0x00962BB0 PC1.1 0x00713480 PC1.0 0x00713680 XB1.0 ?.
template NiTArray<NiPointer<NiInterpController> >::~NiTArray();

// FUNCTION PC1.2.1 0x006C4FE0 XB1.2.1 ? PC1.2 0x0095FFD0 PC1.1 0x007036A0 PC1.0 0x00861780 XB1.0 ?.
template <>
NiTPointerMap<char const *,NiControllerSequence *>::~NiTPointerMap()
{
    this->RemoveAll();
}

// FUNCTION PC1.2.1 0x006C5050 XB1.2.1 ? PC1.2 0x00960040 PC1.1 0x00703710 PC1.0 0x00703970 XB1.0 ?.
template <>
NiTStringTemplateMap<NiTPointerMap<char const *, NiControllerSequence *>, NiControllerSequence * >::~NiTStringTemplateMap()
{
    if (m_bCopy)
    {
        for (UInt32 i = 0; i < m_uiHashSize; i++)
        {
            NiTMapItem<const char*, NiControllerSequence * >* pkItem = m_ppkHashTable[i];
            while (pkItem)
            {
                NiTMapItem<const char*, NiControllerSequence * >* save = pkItem;
                pkItem = pkItem->m_pkNext;
                delete[] (char*)save->m_key;
            }
        }
    }
}

// INIT PC1.2.1 0x00A023E0 XB1.2.1 ? PC1.2 0x00A0ECE0 PC1.1 0x009DBDE0 PC1.0 0x009CA790 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3CAC0 XB1.2.1 0x82A864A0 PC1.2 0x00BA76C8 PC1.1 0x00B620E0 PC1.0 0x00B48460 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiControllerManager, NiTimeController);

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006C4510 XB1.2.1 0x825A3AC8 PC1.2 0x0095F5B0 PC1.1 0x007032D0 PC1.0 0x00703530 XB1.0 ?.
template <>
void NiTArray<NiPointer<NiControllerSequence> >::SetSize(unsigned int uiMaxSize)
{
    if (uiMaxSize == m_usMaxSize)
        return;

    unsigned short i;
    if (uiMaxSize < m_usSize)
    {
        for (i = static_cast<unsigned short>(uiMaxSize); i < m_usSize; ++i)
        {
            if (m_pBase[i] != NiPointer<NiControllerSequence>(0))
            {
                m_pBase[i] = NiPointer<NiControllerSequence>(0);
                --m_usESize;
            }
        }
        m_usSize = static_cast<unsigned short>(uiMaxSize);
    }

    NiPointer<NiControllerSequence>* pSaveBase = m_pBase;
    m_usMaxSize = static_cast<unsigned short>(uiMaxSize);
    if (uiMaxSize > 0)
    {
        m_pBase = new NiPointer<NiControllerSequence>[m_usMaxSize];
        for (i = 0; i < m_usSize; ++i)
            m_pBase[i] = pSaveBase[i];
        for (i = m_usSize; i < m_usMaxSize; ++i)
            m_pBase[i] = NiPointer<NiControllerSequence>(0);
    }
    else
        m_pBase = 0;
    delete[] pSaveBase;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006C4940 XB1.2.1 ? PC1.2 0x0095FA50 PC1.1 0x00703A20 PC1.0 0x00703C80 XB1.0 ?.
template <>
void NiTArray<NiPointer<NiControllerSequence> >::SetAt(
    unsigned int index, const NiPointer<NiControllerSequence>& element)
{
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00A267D0 XB1.2.1 ? PC1.2 0x00A27820 PC1.1 0x009FA670 PC1.0 0x009E9000 XB1.0 ?.
    static NiPointer<NiControllerSequence> null;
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

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006C5240 XB1.2.1 ? PC1.2 0x00960200 PC1.1 0x00704110 PC1.0 0x00704370 XB1.0 ?.
template <>
unsigned int NiTArray<NiPointer<NiControllerSequence> >::AddFirstEmpty(
    const NiPointer<NiControllerSequence>& element)
{
    if (element == NiPointer<NiControllerSequence>(0))
        return 0xFFFFFFFF;

    if (m_usESize < m_usSize)
    {
        short first = m_usSize;
        short i = static_cast<short>(m_usSize - 1);
        for (; i >= 0; --i)
        {
            if (m_pBase[i] == NiPointer<NiControllerSequence>(0))
                first = i;
            else if (first != m_usSize)
                break;
        }
        if (first != m_usSize)
        {
            m_pBase[first] = element;
            ++m_usESize;
            return first;
        }
    }

    unsigned int index = m_usSize;
    if (index >= m_usMaxSize)
        SetSize(m_usGrowBy + index);
    SetAt(index, element);
    return index;
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006C40A0 XB1.2.1 0x8266DFE8 PC1.2 0x0095F160 PC1.1 0x00702D50 PC1.0 0x00702FB0 XB1.0 ?.
template <>
void NiTSet<NiPointer<NiControllerSequence> >::Realloc(unsigned int uiNewSize)
{
    if (uiNewSize != m_uiAlloced)
    {
        NiPointer<NiControllerSequence>* pNewBase;
        unsigned int i;
        if (uiNewSize > 0)
        {
            pNewBase = new NiPointer<NiControllerSequence>[uiNewSize];
            for (i = 0; i < m_uiUsed; i++)
                pNewBase[i] = m_pBase[i];
        }
        else
            pNewBase = 0;
        delete[] m_pBase;
        m_pBase = pNewBase;
        m_uiAlloced = uiNewSize;
    }
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006C4790 XB1.2.1 ? PC1.2 0x0095F8D0 PC1.1 0x007037F0 PC1.0 0x00703A50 XB1.0 ?.
template <>
void NiTSet<NiPointer<NiControllerSequence> >::Add(const NiPointer<NiControllerSequence>& element)
{
    if (m_uiUsed == m_uiAlloced)
        Realloc(m_uiAlloced > 0 ? (2 * m_uiAlloced) : 1);
    m_pBase[m_uiUsed++] = element;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006C4810 XB1.2.1 ? PC1.2 0x0095F950 PC1.1 0x00703870 PC1.0 0x00703AD0 XB1.0 ?.
template <>
void NiTSet<NiPointer<NiControllerSequence> >::RemoveAt(unsigned int uiIndex)
{
    m_pBase[uiIndex] = m_pBase[--m_uiUsed];
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x006C5360 XB1.2.1 0x8260A648 PC1.2 0x008E2170 PC1.1 0x00704220 PC1.0 0x00704480 XB1.0 ?.
NiDefaultAVObjectPalette::NiDefaultAVObjectPalette(NiAVObject* pkScene)
    : m_kHash(37, true), m_pkScene(pkScene)
{
    ResetAndFillFromScenegraph();
}

// FUNCTION PC1.2.1 0x006C5520 XB1.2.1 0x8266E628 PC1.2 0x00960300 PC1.1 0x007043C0 PC1.0 0x00704610 XB1.0 ?.
NiControllerManager::NiControllerManager()
    : m_kSequenceArray(0, 10), m_kStringMap(37, false), m_bCumulative(false)
{
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x006C5610 XB1.2.1 0x8266E720 PC1.2 0x009603F0 PC1.1 0x00704480 PC1.0 0x007046D0 XB1.0 ?.
NiControllerManager::NiControllerManager(NiAVObject* pkTarget, bool bCumulativeAnimations)
    : m_kSequenceArray(0, 10), m_kStringMap(37, false), m_bCumulative(bCumulativeAnimations)
{
    assert(pkTarget);

    NiTimeController::SetTarget(pkTarget);
    m_spObjectPalette = new NiDefaultAVObjectPalette(pkTarget);
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C5120 XB1.2.1 0x8266E0E8 PC1.2 0x009600E0 PC1.1 0x00703B10 PC1.0 0x00703D70 XB1.0 ?.
NiControllerManager::~NiControllerManager()
{
    m_kSequenceArray.RemoveAll();
    m_kTempBlendSeqs.RemoveAll();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (-NIVERIFY).
// FUNCTION PC1.2.1 0x006C5A10 XB1.2.1 0x8266F058 PC1.2 0x009607F0 PC1.1 0x00704890 PC1.0 0x00704AE0 XB1.0 ?.
void NiControllerManager::CopyMembers(NiControllerManager* pkDest, NiCloningProcess& kCloning)
{
    NiTimeController::CopyMembers(pkDest, kCloning);

    pkDest->m_bCumulative = m_bCumulative;

    for (unsigned int ui = 0; ui < m_kSequenceArray.GetSize(); ui++)
    {
        NiControllerSequence* pkSequence = m_kSequenceArray.GetAt(ui);
        if (pkSequence)
        {
            NiControllerSequence* pkNewSequence = (NiControllerSequence*)
                pkSequence->CreateClone(kCloning);
            (pkDest->AddSequence(pkNewSequence, NULL, false));
        }
    }

    if (m_spObjectPalette)
    {
        pkDest->m_spObjectPalette = (NiAVObjectPalette*) m_spObjectPalette
            ->CreateClone(kCloning);
    }
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006C4200 XB1.2.1 0x8266DA00 PC1.2 0x0095F2C0 PC1.1 0x00702E90 PC1.0 0x007030F0 XB1.0 ?.
void NiControllerManager::Update(NiTime fTime)
{
    ((void)0);

    unsigned int uiMetricsUpdatedSequences = 0;

    if (!GetActive())
        return;
    for (UInt32 ui = 0; ui < m_kActiveSequences.GetSize(); ++ui)
    {
        NiControllerSequence* pkSequence = m_kActiveSequences.GetAt(ui);
        pkSequence->Update(fTime);
        if (pkSequence->GetState() == NiControllerSequence::INACTIVE)
        {
            m_kActiveSequences.RemoveAt(ui);
            --ui;
        }
    }

    ((void)0);
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006C5760 XB1.2.1 0x8266EC90 PC1.2 0x00960540 PC1.1 0x007045C0 PC1.0 0x00704810 XB1.0 ?.
bool NiControllerManager::AddSequence(NiControllerSequence* pkSequence,
    const char* pcName, bool bStoreTargets)
{
    assert(pkSequence);

    if (!pkSequence->SetOwner(this))
        return false;

    // Set the accum root name if not set (to support loading older
    // KF files).
    if (!pkSequence->GetAccumRootName())
    {
        pkSequence->SetAccumRootName(m_pTarget->GetName());
    }

    if (bStoreTargets)
    {
        assert(m_pTarget && NiAVObject::IsKindOf(&NiAVObject::ms_RTTI, m_pTarget));
        if (!pkSequence->StoreTargets((NiAVObject*) m_pTarget))
        {
            pkSequence->SetOwner(NULL);
            return false;
        }
    }

    if (pcName)
    {
        pkSequence->SetSequenceName(pcName);
    }

    m_kSequenceArray.AddFirstEmpty(pkSequence);
    m_kStringMap.SetAt(pkSequence->GetName(), pkSequence);

    return true;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006C4A10 XB1.2.1 0x8266E1E8 PC1.2 0x0095FB20 PC1.1 0x00703C20 PC1.0 0x00703E80 XB1.0 ?.
NiPointer<NiControllerSequence> NiControllerManager::RemoveSequence(NiControllerSequence* pkSequence)
{
    for (UInt32 index = 0; index < m_kSequenceArray.GetSize(); ++index)
    {
        NiControllerSequence* pkSequenceCheck = m_kSequenceArray.GetAt(index);
        if (pkSequenceCheck == pkSequence)
        {
            NiPointer<NiControllerSequence> spSequence = pkSequenceCheck;
            m_kSequenceArray.RemoveAt(index);
            NiTMapIterator kIter = m_kStringMap.GetFirstPos();
            while (kIter)
            {
                const char* pcName;
                NiControllerSequence* pkSequenceFromStringMap;
                m_kStringMap.GetNext(kIter, pcName, pkSequenceFromStringMap);
                if (pkSequenceFromStringMap == pkSequence)
                {
                    m_kStringMap.RemoveAt(pcName);
                    break;
                }
            }
            for (UInt32 i = 0; i < m_kActiveSequences.GetSize(); ++i)
            {
                if (m_kActiveSequences.GetAt(i) == pkSequence)
                {
                    m_kActiveSequences.RemoveAt(i);
                }
            }
            pkSequenceCheck->ClearTargets();
            pkSequenceCheck->m_pkOwner = 0;
            return spSequence;
        }
    }
        
    return NULL;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C5CC0 XB1.2.1 0x8266F1F0 PC1.2 0x00960AA0 PC1.1 0x00704B10 PC1.0 0x00704D60 XB1.0 ?.
NiObject* NiControllerManager::CreateClone(NiCloningProcess& kCloning)
{
    NiControllerManager* pkManager = new NiControllerManager;
    CopyMembers(pkManager, kCloning);
    return pkManager;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C4C20 XB1.2.1 0x8266E820 PC1.2 0x0095FD30 PC1.1 0x00703E30 PC1.0 0x00704090 XB1.0 ?.
void NiControllerManager::ProcessClone(NiCloningProcess& kCloning)
{
    NiTimeController::ProcessClone(kCloning);

    unsigned int ui;
    for (ui = 0; ui < m_kSequenceArray.GetSize(); ui++)
    {
        NiControllerSequence* pkSequence = m_kSequenceArray.GetAt(ui);
        if (pkSequence)
        {
            pkSequence->ProcessClone(kCloning);
            pkSequence->StoreTargets((NiAVObject*) m_pTarget);
        }
    }

    NiObject* pkClone;
    bool bCloned = kCloning.m_pkCloneMap->GetAt(this, pkClone);
    assert(pkClone);
    NiControllerManager* pkDest = (NiControllerManager*) pkClone;

    for (ui = 0; ui < m_kTempBlendSeqs.GetSize(); ui++)
    {
        bCloned = kCloning.m_pkCloneMap->GetAt(m_kTempBlendSeqs.GetAt(ui),
            pkClone);
        if (bCloned)
        {
            pkDest->m_kTempBlendSeqs.Add((NiControllerSequence*) pkClone);
        }
        else
        {
            pkDest->m_kTempBlendSeqs.Add(m_kTempBlendSeqs.GetAt(ui));
        }
    }

    if (m_spObjectPalette)
    {
        m_spObjectPalette->ProcessClone(kCloning);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006C5AB0 XB1.2.1 0x8266EA38 PC1.2 0x00960890 PC1.1 0x00704930 PC1.0 0x00704B80 XB1.0 ?.
bool NiControllerManager::RegisterStreamables(NiStream& kStream)
{
    if (!NiTimeController::RegisterStreamables(kStream))
        return false;
    for (UInt32 ui = 0; ui < m_kSequenceArray.GetSize(); ++ui)
    {
        NiControllerSequence* pkSequence = m_kSequenceArray.GetAt(ui);
        if (pkSequence)
            pkSequence->RegisterStreamables(kStream);
    }

    if (m_spObjectPalette)
        m_spObjectPalette->RegisterStreamables(kStream);
    else
        m_spObjectPalette = new NiDefaultAVObjectPalette(
            static_cast<NiAVObject*>(GetTarget()));
    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C4DA0 XB1.2.1 0x8266E498 PC1.2 0x0095FEB0 PC1.1 0x00703F90 PC1.0 0x007041F0 XB1.0 ?.
void NiControllerManager::SaveBinary(NiStream& kStream)
{
    NiTimeController::SaveBinary(kStream);

    NiBool bCumulative = m_bCumulative;
    NiStreamSaveBinary(kStream, bCumulative);

    unsigned int uiNumSequences = m_kSequenceArray.GetSize();
    NiStreamSaveBinary(kStream, uiNumSequences);

    for (unsigned int ui = 0; ui < uiNumSequences; ui++)
    {
        NiControllerSequence* pkSequence = m_kSequenceArray.GetAt(ui);
        if (pkSequence)
            kStream.SaveLinkID(pkSequence);
    }

    kStream.SaveLinkID(m_spObjectPalette);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C4E50 XB1.2.1 0x8266E580 PC1.2 0x0095FF60 PC1.1 0x00704030 PC1.0 0x00704290 XB1.0 ?.
void NiControllerManager::LoadBinary(NiStream& kStream)
{
    NiTimeController::LoadBinary(kStream);

    NiBool bCumulative;
    NiStreamLoadBinary(kStream, bCumulative);
    m_bCumulative = (bCumulative != 0);

    kStream.ReadMultipleLinkIDs(); // m_kSequenceArray

    if (kStream.GetFileVersion() >= kStream.GetVersion(10, 1, 0, 104))
    {
        m_spObjectPalette = (NiDefaultAVObjectPalette*)
            kStream.ResolveLinkID();
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (-NIVERIFY).
// FUNCTION PC1.2.1 0x006C5C20 XB1.2.1 0x8266F110 PC1.2 0x00960A00 PC1.1 0x00704A80 PC1.0 0x00704CD0 XB1.0 ?.
void NiControllerManager::LinkObject(NiStream& kStream)
{
    NiTimeController::LinkObject(kStream);
    
    unsigned int uiNumSequences = kStream.GetNumberOfLinkIDs();
    m_kSequenceArray.SetSize(uiNumSequences);
    for (unsigned int ui = 0; ui < uiNumSequences; ui++)
    {
        NiControllerSequence* pkSequence = (NiControllerSequence*)
            kStream.GetObjectFromLinkID();
        (AddSequence(pkSequence, NULL, false));
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiAVObject::IsKindOf; +&; +::ms_RTTI).
// FUNCTION PC1.2.1 0x006C4260 XB1.2.1 0x8266DB48 PC1.2 0x0095F320 PC1.1 0x00702EF0 PC1.0 0x00703150 XB1.0 ?.
void NiControllerManager::PostLinkObject(NiStream& kStream)
{
    NiTimeController::PostLinkObject(kStream);

    assert(m_pTarget && NiAVObject::IsKindOf(&NiAVObject::ms_RTTI, m_pTarget));
    NiAVObject* pkRoot = (NiAVObject*) m_pTarget;
    
    for (unsigned int ui = 0; ui < m_kSequenceArray.GetSize(); ui++)
    {
        NiControllerSequence* pkSequence = m_kSequenceArray.GetAt(ui);
        if (pkSequence)
            pkSequence->StoreTargets(pkRoot);

    }
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006C42B0 XB1.2.1 0x8266DBA8 PC1.2 0x0095F370 PC1.1 0x00702F30 PC1.0 0x00703190 XB1.0 ?.
bool NiControllerManager::IsEqual(NiObject* pkObject)
{
    if (!NiTimeController::IsEqual(pkObject))
        return false;
    NiControllerManager* pkManager = static_cast<NiControllerManager*>(pkObject);
    if (m_kSequenceArray.GetSize() != pkManager->m_kSequenceArray.GetSize())
        return false;
    NiTMapIterator kIter = m_kStringMap.GetFirstPos();
    while (kIter)
    {
        const char* pcName;
        NiControllerSequence* value;
        m_kStringMap.GetNext(kIter, pcName, value);
        NiControllerSequence* otherValue;
        if (!pkManager->m_kStringMap.GetAt(pcName, otherValue))
            return false;
        if (!value->IsEqual(otherValue))
            return false;
    }
    for (UInt32 ui = 0; ui < m_kSequenceArray.GetSize(); ++ui)
    {
        NiControllerSequence* pkSequence0 = m_kSequenceArray.GetAt(ui);
        NiControllerSequence* pkSequence1 = pkManager->m_kSequenceArray.GetAt(ui);
        if (pkSequence0 && pkSequence1)
        {
            if (!pkSequence0->IsEqual(pkSequence1))
                return false;
        }
        else if (pkSequence0 != pkSequence1)
            return false;
    }
    return true;
}

// FUNCTION PC1.2.1 0x006C55F0 XB1.2.1 0x8266E6D0 PC1.2 0x009603D0 PC1.1 0x00727700 PC1.0 0x007439E0 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C5BB0 XB1.2.1 0x8266EB30 PC1.2 0x00960990 PC1.1 0x00704A20 PC1.0 0x00704C70 XB1.0 ?.
NiObject* NiControllerManager::CreateObject()
{
    return new NiControllerManager;
}

template <> NiTPointerMap<char const *, NiAVObject * >::~NiTPointerMap();
template <> NiTPointerMap<char const *, NiPointer<NiSequence > >::~NiTPointerMap();
// FUNCTION PC1.2.1 0x006C50C0 XB1.2.1 ? PC1.2 0x009600B0 PC1.1 0x007040D0 PC1.0 0x00704330 XB1.0 ?.
template class NiTStringTemplateMap<NiTPointerMap<char const *, NiAVObject * >, NiAVObject * >;

template class NiTStringPointerMap<NiAVObject * >;

// Name & args src: EXE.
// FUNCTION PC1.2.1 0x006C50E0 XB1.2.1 ? PC1.2 F0x0045A810 PC1.1 0x007040F0 PC1.0 0x00704350 XB1.0 ?.
template class NiTPointerMap<char const *, NiControllerSequence * >;
// Name & args src: EXE. Locals src: OR PDB.
// FUNCTION PC1.2.1 F0x006C50C0 XB1.2.1 ? PC1.2 F0x009600B0 PC1.1 0x00703A00 PC1.0 F0x00703C60 XB1.0 ?.

// FUNCTION PC1.2.1 0x006C5340 XB1.2.1 ? PC1.2 0x008E2150 PC1.1 0x00704200 PC1.0 0x00704460 XB1.0 ?.

// FUNCTION PC1.2.1 0x006C5110 XB1.2.1 ? PC1.2 0x009600D0 PC1.1 0x00703B00 PC1.0 0x00703D60 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006C4BD0 XB1.2.1 0x8266E428 PC1.2 0x0095FCE0 PC1.1 0x00703DE0 PC1.0 0x00704040 XB1.0 ?.
void NiControllerManager::RemoveAllSequences()
{
    for (UInt32 ui = 0; ui < m_kSequenceArray.GetSize(); ++ui)
    {
        NiControllerSequence* pkSequence = m_kSequenceArray.GetAt(ui);
        if (pkSequence)
        {
            pkSequence->ClearTargets();
            pkSequence->SetOwner(NULL);
        }
    }
    m_kSequenceArray.RemoveAll();
    m_kStringMap.RemoveAll();
}

// Name & locals src: Gamebryo 1.2.2.6. Args src: OR PDB. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; NIASSERT -> assert; true -> false; true -> false).
// FUNCTION PC1.2.1 0x006C4000 XB1.2.1 0x8266DAB0 PC1.2 0x0095F0D0 PC1.1 0x00702CD0 PC1.0 0x00702F30 XB1.0 ?.
bool NiControllerManager::CrossFade(NiControllerSequence* pkSourceSequence, NiControllerSequence* pkDestSequence, float fDuration, int iPriority, bool bStartOver, float fWeight, NiControllerSequence* pkTimeSyncSeq)
{
    assert(pkSourceSequence && pkSourceSequence->GetOwner() == this);
    assert(pkDestSequence && pkDestSequence->GetOwner() == this);

    if (pkSourceSequence->GetState() == NiControllerSequence::INACTIVE ||
        pkDestSequence->GetState() != NiControllerSequence::INACTIVE)
    {
        return false;
    }

    pkSourceSequence->Deactivate(fDuration, false);
    return pkDestSequence->Activate(iPriority, bStartOver, fWeight, fDuration,
        pkTimeSyncSeq, false);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C4060 XB1.2.1 ? PC1.2 0x0095F130 PC1.1 0x00702D20 PC1.0 0x00702F80 XB1.0 ?.
bool NiControllerManager::Morph(NiControllerSequence* pkSourceSequence, NiControllerSequence* pkDestSequence, float fDuration, int iPriority, float fSourceWeight, float fDestWeight)
{
    assert(pkSourceSequence && pkSourceSequence->GetOwner() == this &&
        pkDestSequence && pkDestSequence->GetOwner() == this);

    return pkSourceSequence->StartMorph(pkDestSequence, fDuration, iPriority,
        fSourceWeight, fDestWeight);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C5C70 XB1.2.1 0x8266F178 PC1.2 0x00960A50 PC1.1 0x00704AD0 PC1.0 0x00704D20 XB1.0 ?.
bool NiControllerManager::BlendFromPose(NiControllerSequence* pkSequence, float fDestFrame, float fDuration, int iPriority, NiControllerSequence* pkSequenceToSynchronize)
{
    // This function is constructs a temporary sequence of pose interpolators
    // in order to blend to the specified sequence. Whenever possible,
    // BlendFromSequence should be used instead. This function is usually only
    // needed when the source pose does not correspond to a frame in a
    // currently animating sequence.

    assert(pkSequence && pkSequence->GetOwner() == this &&
        (!pkSequenceToSynchronize || pkSequenceToSynchronize->GetOwner() ==
        this));

    NiControllerSequence* pkTempSequence = CreateTempBlendSequence(pkSequence,
        pkSequenceToSynchronize);
    return pkTempSequence->StartBlend(pkSequence, fDuration, fDestFrame,
        iPriority, 1.0f, 1.0f, NULL);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006C5860 XB1.2.1 0x8266EDD8 PC1.2 0x00960640 PC1.1 0x007046B0 PC1.0 0x00704900 XB1.0 ?.
NiControllerSequence* NiControllerManager::CreateTempBlendSequence(NiControllerSequence* pkSequence, NiControllerSequence* pkSequenceToSynchronize)
{
    UInt32 uiArraySize;
    if (pkSequenceToSynchronize)
        uiArraySize = pkSequenceToSynchronize->GetArraySize();
    else
        uiArraySize = pkSequence->GetArraySize();

    NiControllerSequence* pkTempSequence = 0;
    for (UInt32 ui = 0; ui < m_kTempBlendSeqs.GetSize(); ui++)
    {
        NiControllerSequence* pkSeq = m_kTempBlendSeqs.GetAt(ui);
        if (pkSeq->GetState() == NiControllerSequence::INACTIVE)
        {
            if (pkSeq->GetArraySize() < uiArraySize)
            {
                RemoveSequence(pkSeq);
                m_kTempBlendSeqs.RemoveAt(ui--);
                continue;
            }
            else
            {
                pkTempSequence = pkSeq;
                break;
            }
        }
    }
    if (!pkTempSequence)
    {
        pkTempSequence = new NiControllerSequence("__TempBlendSequence__",
            uiArraySize, 12, 0);
        NiPointer<NiControllerSequence> spTemp = pkTempSequence;
        m_kTempBlendSeqs.Add(spTemp);
    }
    else
    {
        RemoveSequence(pkTempSequence);
    }

    pkSequence->PopulatePoseSequence(pkTempSequence, uiArraySize,
        pkSequenceToSynchronize);
    pkTempSequence->SwitchToStaticStringPalette();
    AddSequence(pkTempSequence, 0, false);
    return pkTempSequence;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006C4390 XB1.2.1 0x8266DD50 PC1.2 0x0095F450 PC1.1 0x00703030 PC1.0 0x00703290 XB1.0 ?.
NiControllerSequence* NiControllerManager::FindControllerSequence(
    NiInterpolator* apInterpolator, bool abActiveOnly)
{
    for (UInt32 i = 0; i < m_kSequenceArray.GetSize(); ++i)
    {
        NiPointer<NiControllerSequence> spseq = m_kSequenceArray.GetAt(i);
        if (spseq && (!abActiveOnly || spseq->GetState() != NiControllerSequence::INACTIVE))
        {
            for (UInt32 n = 0; n < spseq->GetArraySize(); ++n)
            {
                NiInterpolator* pint = spseq->m_pkInterpArray[n].m_spInterpolator;
                if (pint && pint == apInterpolator)
                    return spseq;
            }
        }
    }
    return 0;
}


// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x008B8350 XB1.2.1 ? PC1.2 F0x0097C950 PC1.1 F0x00729940 PC1.0 F0x007796E0 XB1.0 ?.
bool NiControllerManager::TargetIsRequiredType() const
{
// GLOBAL PC1.2.1 0x00B3CA98 XB1.2.1 ? PC1.2 0x00BA76A0 PC1.1 0x00B620B4 PC1.0 0x00B48434 XB1.0 ? `NiTArray<NiPointer<NiControllerSequence> >::SetAt'::`2'::$S1. Name src: inferred
    return m_pTarget && m_pTarget->IsKindOf(&NiAVObject::ms_RTTI);
// GLOBAL PC1.2.1 0x00B3CA94 XB1.2.1 ? PC1.2 0x00BA769C PC1.1 0x00B620B0 PC1.0 0x00B48430 XB1.0 ? `NiTArray<NiPointer<NiControllerSequence> >::SetAt'::`2'::null. Name src: inferred
}
// FUNCTION PC1.2.1 0x006C50A0 XB1.2.1 ? PC1.2 0x00960090 PC1.1 0x00704340 PC1.0 0x007272D0 XB1.0 ?.
// Name & args src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x007040F0 PC1.0 F0x00704350 XB1.0 ?.
template class NiTStringPointerMap<NiAVObject * >;

// FUNCTION PC1.2.1 0x006C4760 XB1.2.1 ? PC1.2 0x0095F8A0 PC1.1 0x007037C0 PC1.0 0x00703A20 XB1.0 ?.
template NiTSet<NiPointer<NiControllerSequence> >::~NiTSet();

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006C4480 XB1.2.1 0x8266DCE0 PC1.2 0x0095F540 PC1.1 0x00703120 PC1.0 0x00703380 XB1.0 ?.
bool NiControllerManager::StopTransSourceSequence(float fEaseOutTime)
{
    for (unsigned int ui = 0; ui < m_kActiveSequences.GetSize(); ui++)
    {
        NiControllerSequence* pkSequence = m_kActiveSequences.GetAt(ui);
        if (pkSequence->GetState() == NiControllerSequence::TRANSSOURCE)
            pkSequence->Deactivate(fEaseOutTime, false);
    }
    return false;
}

// Name & args src: EXE.
// FUNCTION PC1.2.1 0x006C5100 XB1.2.1 ? PC1.2 0x008E1FB0 PC1.1 0x00703AF0 PC1.0 0x00703D50 XB1.0 ?.

// FUNCTION PC1.2.1 0x006C48C0 XB1.2.1 ? PC1.2 0x0095F9D0 PC1.1 0x00703950 PC1.0 0x00703BB0 XB1.0 ?.
template class NiTArray<NiPointer<NiControllerSequence> >;


// ---- moved from NiDefaultAVObjectPalette.cpp: exe layout puts these in this TU ----
// FUNCTION PC1.2.1 0x006C3FC0 XB1.2.1 ? PC1.2 0x008E1A70 PC1.1 0x00702CA0 PC1.0 0x00702F00 XB1.0 ?.

// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C5420 XB1.2.1 0x8260A6F8 PC1.2 F0x004D8990 PC1.1 0x007042D0 PC1.0 0x0066AC90 XB1.0 ?.
void NiDefaultAVObjectPalette::SetScene(NiAVObject* pkScene)
{
    m_pkScene = pkScene;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x008B8350 XB1.2.1 0x82680BB0 PC1.2 F0x0097C950 PC1.1 0x00729940 PC1.0 F0x007796E0 XB1.0 ?.
bool BSPlayerDistanceCheckController::TargetIsRequiredType() const
{
    NiObjectNET* target = m_pTarget;
    if (!target)
        return false;
    const NiRTTI* rtti = target->GetRTTI();
    while (rtti)
    {
        if (rtti == &NiAVObject::ms_RTTI)
            return true;
        rtti = rtti->GetBaseRTTI();
    }
    return false;
}

// FUNCTION PC1.2.1 0x006C5490 XB1.2.1 0x82603BA8 PC1.2 0x008E22B0 PC1.1 0x00704360 PC1.0 0x007045B0 XB1.0 ?.
NiDefaultAVObjectPalette::~NiDefaultAVObjectPalette()
{
}

// FUNCTION PC1.2.1 0x006C5500 XB1.2.1 0x8260A850 PC1.2 0x008E2320 PC1.1 0x00727070 PC1.0 0x00727950 XB1.0 ?.


// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x007036A0 PC1.0 0x00703900 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x007039E0 PC1.0 0x00703C40 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00703910 PC1.0 0x00703B70 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00703930 PC1.0 0x00703B90 XB1.0 ?.
