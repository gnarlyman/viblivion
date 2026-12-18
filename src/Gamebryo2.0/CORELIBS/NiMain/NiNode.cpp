// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiNode.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiKeyframeManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCullingProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffect.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiImageReader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiOldScreenSpace.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTextureEffect.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include "SDK/BSMemory/MemoryHeap.h"

// INIT PC1.2.1 0x00A09C90 XB1.2.1 ? PC1.2 0x00A05CA0 PC1.1 0x009DBC40 PC1.0 0x009CA5F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FAB0 XB1.2.1 0x82A8520C PC1.2 0x00BA49B0 PC1.1 0x00B62098 PC1.0 0x00B48418 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiNode, NiAVObject);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00709F10 XB1.2.1 ? PC1.2 0x008D5660 PC1.1 0x007004D0 PC1.0 0x00700730 XB1.0 ?.
template <>
inline NiTListBase<NiTPointerAllocator<unsigned int >, NiDynamicEffect * >::~NiTListBase()
{
}


// FUNCTION PC1.2.1 0x0070AE70 XB1.2.1 ? PC1.2 0x008D6620 PC1.1 0x00701A60 PC1.0 0x00701CC0 XB1.0 ?.
template <>
NiTPointerListBase<NiTPointerAllocator<UInt32>, NiDynamicEffect * >::~NiTPointerListBase()
{
    this->RemoveAll();
}

// GLOBAL PC1.2.1 0x00B35AD8 XB1.2.1 ? PC1.2 0x00B35AD8 PC1.1 0x00B62094 PC1.0 0x00B48414 XB1.0 ? `NiTArray<NiPointer<NiAVObject> >::SetAt'::`2'::$S1. Name src: inferred
// GLOBAL PC1.2.1 0x00B35AD4 XB1.2.1 ? PC1.2 0x00B35AD4 PC1.1 0x00B62090 PC1.0 0x00B48410 XB1.0 ? `NiTArray<NiPointer<NiAVObject> >::SetAt'::`2'::null. Name src: inferred

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x004B34E0 XB1.2.1 0x821E4B68 PC1.2 0x004B3260 PC1.1 0x00701730 PC1.0 0x00701990 XB1.0 ?.
template <>
inline void NiTArray<NiPointer<NiAVObject> >::SetAt(
    unsigned int uiIndex, const NiPointer<NiAVObject>& element)
{
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00A1B600 XB1.2.1 ? PC1.2 0x00A1B320 PC1.1 0x009FA640 PC1.0 0x009E8FD0 XB1.0 ?.
    static NiPointer<NiAVObject> null;
    if (uiIndex >= m_usSize)
    {
        m_usSize = static_cast<unsigned short>(uiIndex + 1);
        if (element != null)
            ++m_usESize;
    }
    else if (element != null)
    {
        if (m_pBase[uiIndex] == null)
            ++m_usESize;
    }
    else
    {
        if (m_pBase[uiIndex] != null)
            --m_usESize;
    }
    m_pBase[uiIndex] = element;
}

// Name & args & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x006D7F60 XB1.2.1 0x8266DEA8 PC1.2 0x007B73F0 PC1.1 0x007034E0 PC1.0 0x00703740 XB1.0 ?.
template <>
NiPointer<NiAVObject> NiTArray<NiPointer<NiAVObject> >::RemoveAt(
    unsigned int uiIndex)
{
    if (uiIndex >= m_usSize)
        return NiPointer<NiAVObject>();
    NiPointer<NiAVObject> element = m_pBase[uiIndex];
    m_pBase[uiIndex] = NiPointer<NiAVObject>();
    if (element != NiPointer<NiAVObject>(0))
        --m_usESize;
    if (uiIndex == m_usSize - 1)
        --m_usSize;
    return element;
}

// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x00477EF0 XB1.2.1 0x82668428 PC1.2 F0x00532FE0 PC1.1 0x004711C0 PC1.0 0x00471260 XB1.0 ?.
template void NiTArray<NiPointer<NiAVObject> >::RemoveAll();

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00477F90 XB1.2.1 0x821A7710 PC1.2 0x00477E00 PC1.1 0x004713D0 PC1.0 0x00471470 XB1.0 ?.
template void NiTArray<NiPointer<NiAVObject> >::UpdateSize();

// Name & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x004784A0 XB1.2.1 0x821A7798 PC1.2 0x004782C0 PC1.1 0x00471250 PC1.0 0x004712F0 XB1.0 ?.
template <>
void NiTArray<NiPointer<NiAVObject> >::Compact()
{
    if (m_usESize == m_usSize)
        return;

    if (m_usESize)
    {
        for (UInt16 i = 0, j = 0; i < m_usSize; i++)
        {
            if (m_pBase[i] != NiPointer<NiAVObject>(0))
            {
                if (m_pBase[j] != m_pBase[i])
                    m_pBase[j] = m_pBase[i];
                j++;
            }
        }
    }

    NiPointer<NiAVObject>* pSaveBase = m_pBase;
    m_usSize = m_usESize;
    m_usMaxSize = m_usSize;
    if (m_usMaxSize > 0)
    {
        m_pBase = new NiPointer<NiAVObject>[m_usMaxSize];
        for (UInt16 i = 0; i < m_usSize; i++)
            m_pBase[i] = pSaveBase[i];
    }
    else
    {
        m_pBase = 0;
    }
    delete[] pSaveBase;
}

// NiAVObject base. Oblivion retains that ownership model, but its constructor
// also installs the target vtables and clears the scene-graph state fields.
// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0070B780 XB1.2.1 0x825F8100 PC1.2 0x008D6F30 PC1.1 0x007023A0 PC1.0 0x00702600 XB1.0 ?.
NiNode::NiNode(UInt32 uiNumChildren) : m_kChildren(uiNumChildren)
{
}


// FUNCTION PC1.2.1 F0x00741AE0 XB1.2.1 ? PC1.2 F0x004BA100 PC1.1 0x00702830 PC1.0 0x00702A90 XB1.0 ?.

// Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0070B810 XB1.2.1 0x825F8188 PC1.2 0x008D6FC0 PC1.1 0x00702420 PC1.0 0x00702680 XB1.0 ?.
NiNode::~NiNode()
{
    DetachAllEffects();

    for (unsigned int i = 0; i < m_kChildren.GetSize(); i++)
    {
        DetachChildAt(i);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0070AF00 XB1.2.1 0x825F8A48 PC1.2 0x008D66B0 PC1.1 0x00701AD0 PC1.0 0x00701D30 XB1.0 ?.
void NiNode::AttachChild(NiAVObject* pkChild, bool bFirstAvail)
{
    assert(pkChild);   // for debug mode
    if (pkChild == 0)  // for release mode
        return;

    // Need to hold onto child in case AttachParent winds up replacing the
    // old parent and the only reference to the child was that parent.  This
    // avoids AttachParent deleting pkChild due to zero ref count.
    pkChild->IncRefCount();

    pkChild->AttachParent(this);

    if (bFirstAvail)
        m_kChildren.AddFirstEmpty(pkChild);
    else
        m_kChildren.Add(pkChild);

    assert(pkChild->GetRefCount() >= 2);
    pkChild->DecRefCount();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiAVObjectPtr -> NiPointer<NiAVObject>).
// FUNCTION PC1.2.1 0x0070B000 XB1.2.1 0x825F6F38 PC1.2 0x008D67B0 PC1.1 0x00701BD0 PC1.0 0x00701E30 XB1.0 ?.
NiPointer<NiAVObject> NiNode::DetachChildAt(UInt32 i)
{
    if (i < m_kChildren.GetSize())
    {
        NiPointer<NiAVObject> spChild = m_kChildren.GetAt(i);
        if (spChild)
        {
            spChild->DetachParent();
            m_kChildren.RemoveAt(i);
        }
        return spChild;
    }
    else
    {
        return 0;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x0070B120 XB1.2.1 0x825F7040 PC1.2 0x008D68D0 PC1.1 0x00701CE0 PC1.0 0x00701F40 XB1.0 ?.
NiPointer<NiAVObject> NiNode::DetachChild(NiAVObject* pkChild)
{
    for (unsigned int i = 0; i < m_kChildren.GetSize(); i++)
    {
        NiPointer<NiAVObject> spChild(m_kChildren.m_pBase[i]);
        if (spChild && spChild == pkChild)
        {
            spChild->DetachParent();
            m_kChildren.RemoveAt(i);
            return spChild;
        }
    }

    return 0;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiAVObjectPtr -> NiPointer<NiAVObject>).
// FUNCTION PC1.2.1 0x0070B250 XB1.2.1 0x825F8B70 PC1.2 0x008D6A00 PC1.1 0x00701E10 PC1.0 0x00702070 XB1.0 ?.
NiPointer<NiAVObject> NiNode::SetAt(UInt32 i, NiAVObject* pkChild)
{
    if (m_kChildren.GetSize() <= i)
    {
        if (pkChild)
            pkChild->AttachParent(this);
     
        m_kChildren.SetAtGrow(i, pkChild);
        return 0;
    }
    else
    {
        NiPointer<NiAVObject> spFormerChild = m_kChildren.GetAt(i);
        if (spFormerChild)
            spFormerChild->DetachParent();
        
        if (pkChild)
            pkChild->AttachParent(this);

        m_kChildren.SetAt(i, pkChild);
        return spFormerChild;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00709F40 XB1.2.1 0x825F68A0 PC1.2 0x008D5690 PC1.1 0x00700500 PC1.0 0x00700760 XB1.0 ?.
void NiNode::ApplyTransform(const NiMatrix3& kMat, const NiPoint3& kTrn, bool bOnLeft)
{
    // Allows for a general homogeneous transformation to be applied to a
    // scene subtree.  This creates a technical problem in that nodes only
    // store rotation, uniform scale, and translation.  If the general
    // transform has nonuniform scales or shearing, this information must be
    // propagated down to the leaf geometry to let those objects decide what
    // to do with the transform.  In the process, nodes must retain their
    // rotation, uniform scale, and translation information.  The idea is as
    // follows.  Let <M0, T0> be the general transform (my ASCII notation for
    // a homogeneous transformation).  Let <s*R, T> be the transform for
    // the given node.  An application may want to apply <M0, T0> before or
    // after <s*R, T> is applied.  The flag bOnLeft set to true says to
    // multiply <M0, T0>*<s*R, T>.  If false, <M0, T0> may be directly
    // applied to the children of the node.  In the case of left multiply, 
    // we want to determine matrix kM1 and translation kT1 such that
    //
    //     <M0, T0>*<s*R, T> = <s*R, T>*<kM1, kT1>
    //
    // The node retains its same scale, rotation, and translation and the
    // matrix <kM1, kT1> is applied recursively to the children of the node.
    // The matrix equation can be solved as
    //
    //     <kM1, kT1> = <s*R, T>^{-1} <M0, T0> <s*R, T>
    //             = <R^t*M0*R, (1/s)*R^t*(M0*T+T0-T)>

    unsigned int i;
    NiAVObject* pkChild;

    if (bOnLeft)
    {
        NiMatrix3 kM1 = m_kLocal.m_Rotate.TransposeTimes(kMat
            * m_kLocal.m_Rotate);
        NiPoint3 kT1 = ((kMat*m_kLocal.m_Translate+kTrn-m_kLocal.m_Translate) 
            * m_kLocal.m_Rotate)/m_kLocal.m_fScale;

        for (i = 0; i < m_kChildren.GetSize(); i++)
        {
            pkChild = m_kChildren.GetAt(i);
            if (pkChild)
                pkChild->ApplyTransform(kM1, kT1, true);
        }
    }
    else
    {
        for (i = 0; i < m_kChildren.GetSize(); i++)
        {
            pkChild = m_kChildren.GetAt(i);
            if (pkChild)
                pkChild->ApplyTransform(kMat, kTrn, true);
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (-NIMETRICS_MAIN_INCREMENTUPDATES; +(void)0).
// FUNCTION PC1.2.1 0x0070A0D0 XB1.2.1 0x825F71E8 PC1.2 0x008D5820 PC1.1 0x00700660 PC1.0 0x007008C0 XB1.0 ?.
void NiNode::UpdateDownwardPass(NiTime fTime, bool bUpdateControllers)
{
    // NOTE: When changing UpdateDownwardPass, UpdateSelectedDownwardPass,
    // or UpdateRigidDownwardPass, remember to make equivalent changes
    // the all of these functions.

    ((void)0);

    if (bUpdateControllers)
        UpdateObjectControllers(fTime);

    UpdateWorldData();

    m_kWorldBound.SetRadius(0.0f);

    // To avoid having to call UpdateWorldBound and therefore making another
    // iteration through the node's children, the world bound is calculated
    // during this loop.
    for (unsigned int i = 0; i < m_kChildren.GetSize(); i++)
    {
        NiAVObject* pkChild = m_kChildren.GetAt(i);
        if (pkChild)
        {
            pkChild->UpdateDownwardPass(fTime, bUpdateControllers);

            if (pkChild->IsVisualObject())
            {
                if (m_kWorldBound.GetRadius() == 0.0f)
                {
                    m_kWorldBound = pkChild->GetWorldBound();
                }
                else
                {
                    m_kWorldBound.Merge(&pkChild->GetWorldBound());
                }
            }
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0070A190 XB1.2.1 0x825F7308 PC1.2 0x008D58E0 PC1.1 0x00700720 PC1.0 0x00700980 XB1.0 ?.
void NiNode::UpdateSelectedDownwardPass(NiTime fTime)
{
    // NOTE: When changing UpdateDownwardPass, UpdateSelectedDownwardPass,
    // or UpdateRigidDownwardPass, remember to make equivalent changes
    // the all of these functions.

    ((void)0);

    UpdateObjectControllers(fTime, GetSelectiveUpdatePropertyControllers());

    if (GetSelectiveUpdateTransforms())
        UpdateWorldData();

    m_kWorldBound.SetRadius(0.0f);

    // To avoid having to call UpdateWorldBound and therefore making another
    // iteration through the node's children, the world bound is calculated
    // during this loop.
    for (unsigned int i = 0; i < m_kChildren.GetSize(); i++)
    {
        NiAVObject* pkChild = m_kChildren.m_pBase[i];
        if (!pkChild)
            continue;

        UInt16 childFlags = pkChild->m_uFlags;
        bool selected = ((childFlags >> 1) & 1) != 0;
        if (selected)
        {
            bool rigid = ((childFlags >> 4) & 1) != 0;
            if (rigid)
                pkChild->UpdateRigidDownwardPass(fTime);
            else
                pkChild->UpdateSelectedDownwardPass(fTime);
        }
        if (pkChild->GetWorldBound().m_fRadius != 0.0f)
        {
            if (m_kWorldBound.m_fRadius == 0.0f)
                m_kWorldBound = pkChild->GetWorldBound();
            else
                m_kWorldBound.Merge(&pkChild->GetWorldBound());
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (-NIMETRICS_MAIN_INCREMENTUPDATES; +(void)0).
// FUNCTION PC1.2.1 0x0070A280 XB1.2.1 0x825F7458 PC1.2 0x008D59D0 PC1.1 0x00700810 PC1.0 0x00700A70 XB1.0 ?.
void NiNode::UpdateRigidDownwardPass(NiTime fTime)
{
    // NOTE: When changing UpdateDownwardPass, UpdateSelectedDownwardPass,
    // or UpdateRigidDownwardPass, remember to make equivalent changes
    // the all of these functions.

    ((void)0);

    UpdateObjectControllers(fTime, GetSelectiveUpdatePropertyControllers());

    if (GetSelectiveUpdateTransforms())
    {
        UpdateWorldData();
        m_kWorldBound.Update(m_kBound, m_kWorld);
    }

    for (unsigned int i = 0; i < m_kChildren.GetSize(); i++)
    {
        NiAVObject* pkChild = m_kChildren.GetAt(i);
        if (pkChild)
        {
            if (pkChild->GetSelectiveUpdate())
                pkChild->UpdateRigidDownwardPass(fTime);
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0070A310 XB1.2.1 0x825F7528 PC1.2 0x008D5A60 PC1.1 0x007008B0 PC1.0 0x00700B10 XB1.0 ?.
void NiNode::UpdateControllers(NiTime fTime)
{
    UpdateObjectControllers(fTime);

    // Call UpdateControllers on all the children of the node.
    for (unsigned int ui = 0; ui < m_kChildren.GetSize(); ui++)
    {
        NiAVObject* pkChild = m_kChildren.GetAt(ui);
        if (pkChild)
            pkChild->UpdateControllers(fTime);
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Locals src: OR PDB. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00709EC0 XB1.2.1 0x825F6A50 PC1.2 0x008D5610 PC1.1 0x00700480 PC1.0 0x007006E0 XB1.0 ?.
void NiNode::UpdateUpwardPass()
{
    NiNode* pParent = GetParent();

    UpdateWorldBound();
    if (pParent)
        pParent->UpdateUpwardPass();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0070A360 XB1.2.1 0x825F6AA8 PC1.2 0x008D5AB0 PC1.1 0x00700900 PC1.0 0x00700B60 XB1.0 ?.
void NiNode::UpdateWorldBound()
{
    // This function might be called by derived class implementations of 
    // UpdateDownwardPass, but NiNode::UpdateDownwardPass does not call it.

    m_kWorldBound.SetRadius(0.0f);

    for (unsigned int i = 0; i < m_kChildren.GetSize(); i++)
    {
        NiAVObject* pkChild = m_kChildren.GetAt(i);
        if (pkChild && pkChild->IsVisualObject())
        {
            if (m_kWorldBound.GetRadius() == 0.0f)
            {
                m_kWorldBound = pkChild->GetWorldBound();
            }
            else
            {
                m_kWorldBound.Merge(&pkChild->GetWorldBound());
            }
        }
    }
}

// Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiPropertyStatePtr -> NiPointer<NiPropertyState>).
// FUNCTION PC1.2.1 0x0070A3E0 XB1.2.1 0x825F75A0 PC1.2 0x008D5B30 PC1.1 0x007009A0 PC1.0 0x00700C00 XB1.0 ?.
NiPointer<NiPropertyState> NiNode::UpdatePropertiesUpward()
{
    NiPointer<NiPropertyState> spParentState;
    
    // Avoid use of ?: operator here to avoid ee-gcc compile error.
    if (m_pkParent)
        spParentState = m_pkParent->UpdatePropertiesUpward();
    else
        spParentState = new NiPropertyState;

    return PushLocalProperties(spParentState, false);
}

// Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiDynamicEffectStatePtr -> NiPointer<NiDynamicEffectState>).
// FUNCTION PC1.2.1 0x0070B400 XB1.2.1 0x825F8290 PC1.2 0x008D6BB0 PC1.1 0x00701FC0 PC1.0 0x00702220 XB1.0 ?.
NiPointer<NiDynamicEffectState> NiNode::UpdateEffectsUpward()
{
    NiPointer<NiDynamicEffectState> spParentState = NULL;
    if (m_pkParent) 
        spParentState = m_pkParent->UpdateEffectsUpward();

    return PushLocalEffects(spParentState, false);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0070A500 XB1.2.1 0x825F76D0 PC1.2 0x008D5C50 PC1.1 0x00700AB0 PC1.0 0x00700D10 XB1.0 ?.
NiPointer<NiDynamicEffectState> NiNode::PushLocalEffects(NiDynamicEffectState* pkParentState, bool bCopyOnChange)
{
    NiPointer<NiDynamicEffectState> spState = pkParentState;

    bool bCopiedAlready = false;

    if (pkParentState)
    {
        NiDynEffectStateIter kPos = pkParentState->GetLightHeadPos();
        while (kPos)
        {
            NiDynamicEffect* effect = pkParentState->GetNextLight(kPos);
            if (effect && effect->IsUnaffectedNode(this))
            {
                if (!bCopiedAlready)
                {
                    spState = pkParentState->Copy();
                }
                bCopiedAlready = true;
                spState->RemoveEffect(effect);
            }
        }
        kPos = pkParentState->GetProjLightHeadPos();
        while (kPos)
        {
            NiDynamicEffect* effect = pkParentState->GetNextProjLight(kPos);
            if (effect && effect->IsUnaffectedNode(this))
            {
                if(!bCopiedAlready)
                {
                    spState = pkParentState->Copy();
                }
                bCopiedAlready = true;
                spState->RemoveEffect(effect);
            }
        }

        kPos = pkParentState->GetProjShadowHeadPos();
        while (kPos)
        {
            NiDynamicEffect* effect = pkParentState->GetNextProjShadow(kPos);
            if (effect && effect->IsUnaffectedNode(this))
            {
                if(!bCopiedAlready)
                {
                    spState = pkParentState->Copy();
                }
                bCopiedAlready = true;
                spState->RemoveEffect(effect);
            }
        }

        NiDynamicEffect* pkEnvMap = pkParentState->GetEnvironmentMap();
        NiDynamicEffect* pkFogMap = pkParentState->GetFogMap();
    
        if (pkEnvMap && pkEnvMap->IsUnaffectedNode(this))
        {
            if(!bCopiedAlready)
            {
                spState = pkParentState->Copy();
            }
            bCopiedAlready = true;
            spState->RemoveEffect(pkEnvMap);
        }

        if (pkFogMap && pkFogMap->IsUnaffectedNode(this))
        {
            if(!bCopiedAlready)
            {
                spState = pkParentState->Copy();
            }
            bCopiedAlready = true;
            spState->RemoveEffect(pkFogMap);
        }
    }

    if (!m_kEffectList.GetSize())
        return spState;
    if (!pkParentState)
        spState = new NiDynamicEffectState;
    else if (bCopyOnChange)
    {
            // because there are local effects, we must copt the state before
            // pushing the new properties if the "copy on change" flag is set.
            // otherwise, we are free to change the input state
            if(bCopyOnChange && !bCopiedAlready)
            spState = pkParentState->Copy();
            else if (!bCopyOnChange && !bCopiedAlready)
                spState = pkParentState;
    }

        NiTListIterator kPos = m_kEffectList.GetHeadPos();
    while (kPos)
    {
        spState->AddEffect(m_kEffectList.GetNext(kPos));
    }

    return spState;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiPropertyStatePtr -> NiPointer<NiPropertyState>).
// FUNCTION PC1.2.1 0x0070A840 XB1.2.1 0x825F6B70 PC1.2 0x008D5F90 PC1.1 0x00700E10 PC1.0 0x00701070 XB1.0 ?.
void NiNode::UpdatePropertiesDownward(NiPropertyState* pkParentState)
{
    NiPointer<NiPropertyState> spState 
        = PushLocalProperties(pkParentState, true);
    
    for (unsigned int i = 0; i < m_kChildren.GetSize(); i++)
    {
        NiAVObject* pkChild = m_kChildren.GetAt(i);
        if (pkChild)
            pkChild->UpdatePropertiesDownward (spState);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiDynamicEffectStatePtr -> NiPointer<NiDynamicEffectState>).
// FUNCTION PC1.2.1 0x0070A900 XB1.2.1 0x825F7AF8 PC1.2 0x008D6050 PC1.1 0x00700EB0 PC1.0 0x00701110 XB1.0 ?.
void NiNode::UpdateEffectsDownward(NiDynamicEffectState* pkParentState)
{
    NiPointer<NiDynamicEffectState> spState 
        = PushLocalEffects(pkParentState, true);
    
    for (unsigned int i = 0; i < m_kChildren.GetSize(); i++)
    {
        NiAVObject* pkChild = m_kChildren.GetAt(i);
        if (pkChild)
            pkChild->UpdateEffectsDownward (spState);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0070A9C0 XB1.2.1 0x825F6C40 PC1.2 0x008D6110 PC1.1 0x00700F50 PC1.0 0x007011B0 XB1.0 ?.
void NiNode::UpdateNodeBound()
{
    // Recursively sets m_kBound for all nodes in the subtree

    for (unsigned int i = 0; i < m_kChildren.GetSize(); i++)
    {
        NiAVObject* pkChild = m_kChildren.GetAt(i);
        if (pkChild)
        {
            pkChild->UpdateNodeBound();
        }
    }

    NiTransform kWorldInverse;
    m_kWorld.Invert(kWorldInverse);
    m_kBound.Update(m_kWorldBound, kWorldInverse);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0070AA20 XB1.2.1 0x825F7BC0 PC1.2 0x008D6170 PC1.1 0x00700FB0 PC1.0 0x00701210 XB1.0 ?.
void NiNode::SetSelectiveUpdateFlags(bool& bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool& bRigid)
{
    // Sets the SelectiveUpdate flag for each object in the tree
    // by checking to see if the object is animated or has any animated
    // decendents.

    // Sets the SelectiveUpdateTransforms flag if the object has any
    // ancestors with animated transforms.

    // Sets the SelectiveUpdatePropertyControllers flag if the object has
    // any animated property controllers.

    // Sets the SelectiveUpdateRigid flag to false if the object has
    // any decendents with animated transforms or NiSkinInstances;
    // true otherwise.

    // Returns what the SelectiveUpdate flag was set to for pkObject

    // first test for SelectiveUpdateTransforms since this must be 
    // propagated down the tree

    bool bAnimatedTransform = HasTransformController();
    if (!bSelectiveUpdateTransforms)
    {
        // check for transform controllers to set SelectiveUpdateTransforms 
        // flag
        bSelectiveUpdateTransforms = bAnimatedTransform;
    }

    // recurse depth first over children
    bSelectiveUpdate = bSelectiveUpdateTransforms;
    bRigid = true;

    for (unsigned int ui = 0; ui < GetArrayCount(); ui++)
    {
        NiAVObject* pkChild = GetAt(ui);
        if (pkChild)
        {
            bool bSelectiveUpdateTemp = false;
            bool bRigidTemp = true;

            pkChild->SetSelectiveUpdateFlags(bSelectiveUpdateTemp, 
                bSelectiveUpdateTransforms, bRigidTemp);

            if (bSelectiveUpdateTemp)
                bSelectiveUpdate = true;
            if (!bRigidTemp)
                bRigid = false;
        }
    }

    // check for any controllers on the properties
    bool bSelectiveUpdatePropertyControllers = HasPropertyController();
    
    // this node needs updating
    if (bSelectiveUpdatePropertyControllers || GetControllers() != NULL)
        bSelectiveUpdate = true;

    SetSelectiveUpdate(bSelectiveUpdate);
    SetSelectiveUpdateTransforms(bSelectiveUpdateTransforms);
    SetSelectiveUpdatePropertyControllers(
        bSelectiveUpdatePropertyControllers);
    SetSelectiveUpdateRigid(bRigid);
    
    if (bAnimatedTransform)
        bRigid = false;

}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0070AB40 XB1.2.1 0x825F6CD0 PC1.2 0x008D6290 PC1.1 0x007010E0 PC1.0 0x00701340 XB1.0 ?.
void NiNode::OnVisible(NiCullingProcess& kCuller)
{
    // skip the object if it isn't visual
    if (IsVisualObject())
    {
        for (unsigned int i = 0; i < m_kChildren.GetSize(); i++)
        {
            NiAVObject* pkChild = m_kChildren.GetAt(i);
            if (pkChild)
                pkChild->Cull(kCuller);
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0070AB90 XB1.2.1 0x825F6D58 PC1.2 0x008D62E0 PC1.1 0x00701140 PC1.0 0x007013A0 XB1.0 ?.
void NiNode::PurgeRendererData(NiRenderer* pkRenderer)
{
    NiAVObject::PurgeRendererData(pkRenderer);

    NiTListIterator kEffectIter = m_kEffectList.GetHeadPos();
    while (kEffectIter)
    {
        NiDynamicEffect* pkEffect = m_kEffectList.GetNext(kEffectIter);
        pkRenderer->PurgeEffect(pkEffect);
    }

    for (unsigned int i = 0; i < m_kChildren.GetSize(); i++)
    {
        NiAVObject* pkChild = m_kChildren.GetAt(i);
        if (pkChild)
            pkChild->PurgeRendererData(pkRenderer);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00708E40 XB1.2.1 0x825F7D58 PC1.2 F0x008D4560 PC1.1 0x006FE950 PC1.0 0x006FEB50 XB1.0 ?.
void NiNode::AttachEffect(NiDynamicEffect* pkEffect)
{
    // ensure that we don't recurse forever
    if (m_kEffectList.FindPos(pkEffect))
        return;

    m_kEffectList.AddHead(pkEffect);
    pkEffect->AttachAffectedNode(this);
}

// Name src: EXE. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x007AA860 XB1.2.1 0x826EB2D8 PC1.2 0x008D43B0 PC1.1 0x004340B0 PC1.0 0x006D28B0 XB1.0 ?.
template <>
NiDynamicEffect* NiTPointerListBase<NiTPointerAllocator<UInt32>, NiDynamicEffect*>::RemovePos(
    NiTListIterator& pos)
{
    if (pos == m_pkHead)
    {
        pos = pos->m_pkNext;
        return RemoveHead();
    }
    if (pos == m_pkTail)
    {
        pos = 0;
        return RemoveTail();
    }
    NiTListItem<NiDynamicEffect*>* pkNode = pos;
    NiTListItem<NiDynamicEffect*>* pkPrev = pkNode->m_pkPrev;
    NiTListItem<NiDynamicEffect*>* pkNext = pkNode->m_pkNext;
    pos = pkNext;
    if (pkPrev)
        pkPrev->m_pkNext = pkNext;
    if (pkNext)
        pkNext->m_pkPrev = pkPrev;
    NiDynamicEffect* element = pkNode->m_element;
    DeleteItem(pkNode);
    --m_uiCount;
    return element;
}

// Name src: EXE. Args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00776690 XB1.2.1 0x8233D300 PC1.2 0x007FD640 PC1.1 0x006FEBC0 PC1.0 0x005B2CB0 XB1.0 ?.
template <>
NiDynamicEffect* NiTPointerListBase<NiTPointerAllocator<UInt32>, NiDynamicEffect*>::Remove(
    NiDynamicEffect* const& element)
{
    NiTListIterator pos = FindPos(element);
    if (pos)
        return RemovePos(pos);
    return element;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0070B930 XB1.2.1 0x825F8390 PC1.2 0x008D4880 PC1.1 0x00702530 PC1.0 0x00702790 XB1.0 ?.
void NiNode::DetachEffect(NiDynamicEffect* pkEffect)
{
    // ensure that we don't recurse forever
    if (!m_kEffectList.FindPos(pkEffect))
        return;

    m_kEffectList.Remove(pkEffect);
    pkEffect->DetachAffectedNode(this);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00708B80 XB1.2.1 0x825F3410 PC1.2 0x008D6350 PC1.1 0x006FE690 PC1.0 0x006FE890 XB1.0 ?.
void NiNode::DetachAllEffects()
{
    while (!m_kEffectList.IsEmpty())
    {
        NiDynamicEffect *pkEffect = m_kEffectList.GetHead();
        m_kEffectList.RemoveHead();
        pkEffect->DetachAffectedNode(this);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0070AC00 XB1.2.1 0x825F7DE0 PC1.2 0x008D63B0 PC1.1 0x00701220 PC1.0 0x00701480 XB1.0 ?.
NiAVObject* NiNode::GetObjectByName(const char* pcName)
{
    NiAVObject* pkObject = NiAVObject::GetObjectByName(pcName);
    if (pkObject)
        return pkObject;

    for (unsigned int i = 0; i < m_kChildren.GetSize(); i++)
    {
        NiAVObject* pkChild = GetAt(i);
        if (pkChild)
        {
            pkObject = pkChild->GetObjectByName(pcName);
            if (pkObject)
                return pkObject;
        }
    }

    return 0;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0070B980 XB1.2.1 0x825F8418 PC1.2 0x008D70E0 PC1.1 0x00702580 PC1.0 0x007027E0 XB1.0 ?.
NiObject* NiNode::CreateClone(NiCloningProcess& kCloning)
{
    NiNode* pkNode = new NiNode(m_kChildren.GetSize());
    CopyMembers(pkNode, kCloning);
    return pkNode;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0070AC60 XB1.2.1 0x825F6DF8 PC1.2 0x008D6410 PC1.1 0x00701270 PC1.0 0x007014D0 XB1.0 ?.
void NiNode::CopyMembers(NiNode* pkDest, NiCloningProcess& kCloning)
{
    NiAVObject::CopyMembers(pkDest, kCloning);

    for (unsigned int i = 0; i < m_kChildren.GetSize(); i++)
    {
        NiAVObject* pkChild = m_kChildren.GetAt(i);
        if (pkChild)
        {
            NiAVObject* pkClone = (NiAVObject*) pkChild->CreateClone(
                kCloning);
            assert(pkClone);
            pkDest->SetAt(i, pkClone);
        }
    }

    // The effect list m_kEffectList is not processed in this function.  The 
    // functions below (ProcessClone and CopyEffectListClones) have the 
    // responsibility of cloning the light/node relationships.
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0070B4E0 XB1.2.1 0x825F7E68 PC1.2 0x008D6C90 PC1.1 0x00702100 PC1.0 0x00702360 XB1.0 ?.
void NiNode::CopyEffectListClones(
    const EffectList* effects, NiCloningProcess& kCloning)
{
    EffectPos kIter = effects->GetTailPos();
    while (kIter)
    {
        NiDynamicEffect* effect = effects->GetPrev(kIter);

        NiObject* clone;
        if (!kCloning.m_pkCloneMap->GetAt(effect, clone))
            clone = effect;
        AttachEffect(static_cast<NiDynamicEffect*>(clone));
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0070BA00 XB1.2.1 0x825F8470 PC1.2 0x008D7160 PC1.1 0x007025F0 PC1.0 0x00702850 XB1.0 ?.
void NiNode::ProcessClone(NiCloningProcess& kCloning)
{
    NiAVObject::ProcessClone(kCloning);

    NiObject* pkClone;
    kCloning.m_pkCloneMap->GetAt(this, pkClone);
    NiNode* pkNode = static_cast<NiNode*>(pkClone);

    const EffectList* pkList = &m_kEffectList;
    if (!pkList->IsEmpty())
        pkNode->CopyEffectListClones(pkList, kCloning);

    for (unsigned int i = 0; i < m_kChildren.GetSize(); i++)
    {
        NiAVObject *pkChild;
        
        pkChild = m_kChildren.GetAt(i);
        if (pkChild != NULL)
            pkChild->ProcessClone(kCloning);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0070BA70 XB1.2.1 0x825F8510 PC1.2 0x008D71D0 PC1.1 0x00702660 PC1.0 0x007028C0 XB1.0 ?.
NiObject* NiNode::CreateObject()
{
    return new NiNode;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+SetPickOff(false);).
// FUNCTION PC1.2.1 0x00709EE0 XB1.2.1 0x825F6EE0 PC1.2 0x008D5630 PC1.1 0x007004A0 PC1.0 0x00700700 XB1.0 ?.
void NiNode::LoadBinary(NiStream& kStream)
{
    NiAVObject::LoadBinary(kStream);
    kStream.ReadMultipleLinkIDs();

    // read effect pointers
    kStream.ReadMultipleLinkIDs();
    SetPickOff(false);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0070B530 XB1.2.1 0x825F8558 PC1.2 0x008D6CE0 PC1.1 0x00702170 PC1.0 0x007023D0 XB1.0 ?.
void NiNode::LinkObject(NiStream& kStream)
{
    NiAVObject::LinkObject(kStream);

    // link children
    unsigned int uiSize = kStream.GetNumberOfLinkIDs();
    if (uiSize)
    {
        m_kChildren.SetSize(uiSize);
        for (unsigned int i = 0; i < uiSize; i++)
        {
            NiAVObject* pkChild = 
                (NiAVObject*) kStream.GetObjectFromLinkID();

            SetAt(i, pkChild);
        }
    }

    // link lights in reverse order (for IsEqual to work properly)
    uiSize = kStream.GetNumberOfLinkIDs();
    if (kStream.GetFileVersion() < NiStream::GetVersion(4, 1, 0, 8))
    {
        while (uiSize--)
        {
            NiDynamicEffect* pkEffect = 
                (NiDynamicEffect*) kStream.GetObjectFromLinkID();
            if (pkEffect)
            {
                m_kEffectList.AddTail(pkEffect);
                pkEffect->AttachAffectedNode(this);
            }
        }
    }
    else
    {
        while (uiSize--)
        {
            NiDynamicEffect* pkEffect = 
                (NiDynamicEffect*) kStream.GetObjectFromLinkID();
            if (pkEffect)
            {
                m_kEffectList.AddHead(pkEffect);
                pkEffect->AttachAffectedNode(this);
            }
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0070ACF0 XB1.2.1 0x825F7ED0 PC1.2 0x008D64A0 PC1.1 0x007012F0 PC1.0 0x00701550 XB1.0 ?.
bool NiNode::RegisterStreamables(NiStream& kStream)
{
    if (!NiAVObject::RegisterStreamables(kStream))
    {
        return false;
    }

    // register children
    for (unsigned int i = 0; i < m_kChildren.GetSize(); i++)
    {
        NiAVObject* pkChild = GetAt(i);
        if (pkChild)
            pkChild->RegisterStreamables(kStream);
    }

    // register lights
    NiTListIterator kPos = m_kEffectList.GetHeadPos();
    while (kPos)
    {
        NiDynamicEffect* pkEffect = m_kEffectList.GetNext(kPos);
        if (pkEffect)
            pkEffect->RegisterStreamables(kStream);
    }

    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0070B6A0 XB1.2.1 0x825F8770 PC1.2 0x008D6E50 PC1.1 0x007022C0 PC1.0 0x00702520 XB1.0 ?.
void NiNode::SaveBinary(NiStream& kStream)
{
    NiAVObject::SaveBinary(kStream);

    // save children
    unsigned int uiChildrenSize = m_kChildren.GetSize();
    NiStreamSaveBinary(kStream, uiChildrenSize);
    for (unsigned int i = 0; i < uiChildrenSize; i++)
    {
        NiAVObject* pkChild = GetAt(i);
        kStream.SaveLinkID(pkChild);
    }

    // save lights
    int iListSize = m_kEffectList.GetSize();
    NiStreamSaveBinary(kStream, iListSize);
    if (iListSize > 0)
    {
        // save in reverse order because lights will link faster that way
        NiTListIterator kPos = m_kEffectList.GetTailPos();
        while (kPos)
        {
            kStream.SaveLinkID(m_kEffectList.GetPrev(kPos));
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0070AD70 XB1.2.1 0x825F7FA0 PC1.2 0x008D6520 PC1.1 0x00701360 PC1.0 0x007015C0 XB1.0 ?.
bool NiNode::IsEqual(NiObject* pkObject)
{
    if (!NiAVObject::IsEqual(pkObject))
        return false;

    NiNode* pkNode = (NiNode*) pkObject;

    // children
    unsigned int uiCount0 = m_kChildren.GetSize();
    unsigned int uiCount1 = pkNode->m_kChildren.GetSize();
    if (uiCount0 != uiCount1)
        return false;

    for (unsigned int i = 0; i < uiCount0; i++)
    {
        NiAVObject* pkChild0 = GetAt(i);
        NiAVObject* pkChild1 = pkNode->GetAt(i);
        if ((pkChild0 && !pkChild1) || (!pkChild0 && pkChild1))
            return false;

        if (pkChild0 && !pkChild0->IsEqual(pkChild1))
            return false;
    }

    // lights
    uiCount0 = m_kEffectList.GetSize();
    uiCount1 = pkNode->m_kEffectList.GetSize();
    if (uiCount0 != uiCount1)
        return false;

    if (uiCount0 > 0)
    {
        NiTListIterator kPos0 = m_kEffectList.GetHeadPos();
        NiTListIterator kPos1 = pkNode->m_kEffectList.GetHeadPos();
        while (kPos0)
        {
            NiDynamicEffect* pkEffect0 = m_kEffectList.GetNext(kPos0);
            NiDynamicEffect* pkEffect1 = 
                pkNode->m_kEffectList.GetNext(kPos1);
            if ((pkEffect0 && !pkEffect1) || (!pkEffect0 && pkEffect1))
                return false;

            if (pkEffect0 && !pkEffect0->IsEqual(pkEffect1))
                return false;
        }
    }

    return true;
}

// Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0070BAE0 XB1.2.1 0x825F8888 PC1.2 0x008D7240 PC1.1 0x007026C0 PC1.0 0x00702920 XB1.0 ?.
void NiNode::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiAVObject::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiNode::ms_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("m_bVisual", IsVisualObject()));

    if (!m_kEffectList.IsEmpty())
    {
        int i = 0;
        char acPrefix[64];
        NiTListIterator kPos = m_kEffectList.GetHeadPos();
        while (kPos)
        {
            NiDynamicEffect* pkEffect = m_kEffectList.GetNext(kPos);
            NiSprintf(acPrefix, 64, "effect[%d]", i);
            pkStrings->Add(NiGetViewerString(acPrefix, pkEffect));
            i++;
        }
    }
}

// FUNCTION PC1.2.1 0x0070AEE0 XB1.2.1 ? PC1.2 0x008D6690 PC1.1 0x00701AB0 PC1.0 0x00701D10 XB1.0 ?.

// FUNCTION PC1.2.1 0x00708D70 XB1.2.1 ? PC1.2 0x008D4490 PC1.1 F0x006FE830 PC1.0 F0x006FEA30 XB1.0 ?.

// FUNCTION PC1.2.1 0x0070AED0 XB1.2.1 ? PC1.2 0x008D6680 PC1.1 F0x00701A60 PC1.0 F0x00701CC0 XB1.0 ?.

// FUNCTION PC1.2.1 0x006D8070 XB1.2.1 ? PC1.2 0x00974640 PC1.1 0x00778390 PC1.0 0x00778600 XB1.0 ?.
template class NiTArray<NiPointer<NiTransformController> >;

