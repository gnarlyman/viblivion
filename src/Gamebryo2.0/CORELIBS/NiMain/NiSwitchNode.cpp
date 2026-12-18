// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiSwitchNode.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSwitchNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A0A060 XB1.2.1 ? PC1.2 0x00A06070 PC1.1 0x009DD740 PC1.0 0x009CC0F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FD70 XB1.2.1 0x82A855A0 PC1.2 0x00BA4C70 PC1.1 0x00B63054 PC1.0 0x00B493D4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiSwitchNode, NiNode);

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x007416F0 XB1.2.1 ? PC1.2 0x008EF870 PC1.1 F0x007E6E90 PC1.0 F0x007E6CF0 XB1.0 ?.
void NiSwitchNode::LinkObject(NiStream& kStream)
{
    NiNode::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00721A50 XB1.2.1 ? PC1.2 F0x0090B120 PC1.1 F0x007E46A0 PC1.0 F0x007E6D00 XB1.0 ?.
bool NiSwitchNode::RegisterStreamables(NiStream& kStream)
{
    return NiNode::RegisterStreamables(kStream);
}

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00723F70 XB1.2.1 0x8261A1D0 PC1.2 0x008EF8C0 PC1.1 0x00742BA0 PC1.0 0x00742D30 XB1.0 ?.
NiSwitchNode::NiSwitchNode() :
    m_uFlags(0),
    m_iIndex(-1),
    m_fSavedTime(0.0f),
    m_uiRevID(1),
    m_kChildRevID(1)
{
    UpdateOnlyActiveChild(true);
    SetUpdateControllers(true);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00724700 XB1.2.1 0x8261A790 PC1.2 0x008F0050 PC1.1 0x00743420 PC1.0 0x007435B0 XB1.0 ?.
void NiSwitchNode::AttachChild(NiAVObject* pkChild, bool bFirstAvail)
{
    NiNode::AttachChild(pkChild, bFirstAvail);

    m_uiRevID = 1;
    m_kChildRevID.Add(0);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiAVObjectPtr -> NiPointer<NiAVObject>).
// FUNCTION PC1.2.1 0x00724040 XB1.2.1 0x8261A280 PC1.2 0x008EF990 PC1.1 0x00742C60 PC1.0 0x00742DF0 XB1.0 ?.
NiPointer<NiAVObject> NiSwitchNode::DetachChild(NiAVObject* pkChild)
{
    m_uiRevID = 1;

    for (unsigned int i = 0; i < m_kChildren.GetSize(); i++)
    {
        if (pkChild == m_kChildren.GetAt(i))
        {
            m_kChildRevID.RemoveAt(i);
            break;
        }
    }

    NiPointer<NiAVObject> spObject = NiNode::DetachChild(pkChild);

    // Set the Index to -1 if we removed the current child
    if ((m_iIndex > -1) && ((m_iIndex >= (int)m_kChildren.GetSize()) ||
        (m_kChildren.GetAt(m_iIndex) == NULL)))
    {
        m_iIndex = -1;
    }

    return spObject;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiAVObjectPtr -> NiPointer<NiAVObject>).
// FUNCTION PC1.2.1 0x00724110 XB1.2.1 0x8261A398 PC1.2 0x008EFA60 PC1.1 0x00742D90 PC1.0 0x00742F20 XB1.0 ?.
NiPointer<NiAVObject> NiSwitchNode::DetachChildAt(UInt32 i)
{
    m_uiRevID = 1;

    if (i < m_kChildren.GetSize())
        m_kChildRevID.RemoveAt(i);

    NiPointer<NiAVObject> spObject = NiNode::DetachChildAt(i);

    // Set the Index to -1 if we removed the current child
    if ((m_iIndex > -1) && ((m_iIndex >= (int)m_kChildren.GetSize()) ||
        (m_kChildren.GetAt(m_iIndex) == NULL)))
    {
        m_iIndex = -1;
    }

    return spObject;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00724760 XB1.2.1 0x8261A808 PC1.2 0x008F00B0 PC1.1 0x00743480 PC1.0 0x00743610 XB1.0 ?.
NiPointer<NiAVObject> NiSwitchNode::SetAt(UInt32 i, NiAVObject* pkChild)
{
    m_uiRevID = 1;
    m_kChildRevID.SetAtGrow(i, 0);

    return NiNode::SetAt(i, pkChild);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (-NIMETRICS_MAIN_INCREMENTUPDATES; +(void)0).
// FUNCTION PC1.2.1 0x00724190 XB1.2.1 0x8261A888 PC1.2 0x008EFAE0 PC1.1 0x00742EA0 PC1.0 0x00743030 XB1.0 ?.
void NiSwitchNode::UpdateDownwardPass(NiTime fTime, bool bUpdateControllers)
{
    // NOTE: When changing UpdateDownwardPass, UpdateSelectedDownwardPass,
    // or UpdateRigidDownwardPass, remember to make equivalent changes
    // the all of these functions.

    SetUpdateControllers(bUpdateControllers);

    // Store the update time. This might be needed in Display().
    // Additionally any derived class can use it.
    m_fSavedTime = fTime;

    if (GetUpdateOnlyActiveChild())
    {
        ((void)0);

        // Used in the Display() routine to check if the active child needs
        // to be updated.
        m_uiRevID++;

        if (bUpdateControllers)
            UpdateObjectControllers(fTime);
        
        UpdateWorldData();
        
        if (m_iIndex < 0)
            return;

        NiAVObject* pkChild = m_kChildren.GetAt(m_iIndex);
        if (pkChild != NULL)
        {
            pkChild->UpdateDownwardPass(fTime, bUpdateControllers);
            m_kChildRevID.SetAt(m_iIndex, m_uiRevID);
            m_kWorldBound = pkChild->GetWorldBound();
        }        
    }
    else
    {
        NiNode::UpdateDownwardPass(fTime, bUpdateControllers);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (-NIMETRICS_MAIN_INCREMENTUPDATES; +(void)0).
// FUNCTION PC1.2.1 0x00724260 XB1.2.1 0x8261A9B8 PC1.2 0x008EFBB0 PC1.1 0x00742F70 PC1.0 0x00743100 XB1.0 ?.
void NiSwitchNode::UpdateSelectedDownwardPass(NiTime fTime)
{
    // NOTE: When changing UpdateDownwardPass, UpdateSelectedDownwardPass,
    // or UpdateRigidDownwardPass, remember to make equivalent changes
    // the all of these functions.

    // Store the update time. This might be needed in Display().
    // Additionally any derived class can use it.
    m_fSavedTime = fTime;

    if (GetUpdateOnlyActiveChild())
    {
        ((void)0);

        // Used in the Display() routine to check if the active child needs
        // to be updated.
        m_uiRevID++;

        UpdateObjectControllers(fTime,
            GetSelectiveUpdatePropertyControllers());
        
        UpdateWorldData();

        if (m_iIndex < 0)
            return;
        
        NiAVObject* pkChild = m_kChildren.GetAt(m_iIndex);
        if (pkChild != NULL)
        {
            pkChild->DoSelectedUpdate(fTime);
            m_kChildRevID.SetAt(m_iIndex, m_uiRevID);
            m_kWorldBound = pkChild->GetWorldBound();
        }        
    }
    else
    {
        NiNode::UpdateSelectedDownwardPass(fTime);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (-NIMETRICS_MAIN_INCREMENTUPDATES; +(void)0).
// FUNCTION PC1.2.1 0x00724320 XB1.2.1 0x8261AAD0 PC1.2 0x008EFC70 PC1.1 0x00743050 PC1.0 0x007431E0 XB1.0 ?.
void NiSwitchNode::UpdateRigidDownwardPass(NiTime fTime)
{
    // NOTE: When changing UpdateDownwardPass, UpdateSelectedDownwardPass,
    // or UpdateRigidDownwardPass, remember to make equivalent changes
    // the all of these functions.

    // Store the update time. This might be needed in Display().
    // Additionally any derived class can use it.
    m_fSavedTime = fTime;

    if (GetUpdateOnlyActiveChild())
    {
        ((void)0);

        // Used in the Display() routine to check if the active child needs
        // to be updated.
        m_uiRevID++;

        UpdateObjectControllers(fTime, 
            GetSelectiveUpdatePropertyControllers());
        
        UpdateWorldData();
        
        if (m_iIndex < 0)
            return;

        NiAVObject* pkChild = m_kChildren.GetAt(m_iIndex);
        if (pkChild != NULL)
        {
            if (pkChild->GetSelectiveUpdate())
                pkChild->UpdateRigidDownwardPass(fTime);

            m_kChildRevID.SetAt(m_iIndex, m_uiRevID);
            m_kWorldBound = pkChild->GetWorldBound();
        }        
    }
    else
    {
        NiNode::UpdateRigidDownwardPass(fTime);
    }
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007243E0 XB1.2.1 0x8261A428 PC1.2 0x008EFD30 PC1.1 0x00743120 PC1.0 0x007432B0 XB1.0 ?.
void NiSwitchNode::OnVisible(NiCullingProcess& kCuller)
{
    if (m_iIndex >= 0)
    {
        // If the active child was not updated by the Update pass that
        // visited the switch node, it needs to be updated now. To avoid
        // unnecessary updating, a revision ID is checked to insure we only
        // update when necessary.
        NiAVObject* pkChild = m_kChildren.GetAt(m_iIndex);
        if (pkChild)
        {
            if (m_kChildRevID.GetAt(m_iIndex) != m_uiRevID)
            {
                m_kChildRevID.SetAt(m_iIndex, m_uiRevID);
                pkChild->UpdateDownwardPass(m_fSavedTime,
                    GetUpdateControllers());
            }
            
            pkChild->Cull(kCuller);
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00724460 XB1.2.1 0x8261ABD0 PC1.2 0x008EFDB0 PC1.1 0x007431A0 PC1.0 0x00743330 XB1.0 ?.
void NiSwitchNode::UpdateControllers(NiTime fTime)
{
    if (GetUpdateOnlyActiveChild())
    {
        if (m_iIndex < 0)
            return;

        UpdateObjectControllers(fTime);

        NiAVObject* pkChild = m_kChildren.GetAt(m_iIndex);
        if (pkChild)
            pkChild->UpdateControllers(fTime);
    }
    else
    {
        NiNode::UpdateControllers(fTime);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007244C0 XB1.2.1 0x8261A4B8 PC1.2 0x008EFE10 PC1.1 0x00743200 PC1.0 0x00743390 XB1.0 ?.
void NiSwitchNode::UpdateWorldBound()
{
    if (GetUpdateOnlyActiveChild())
    {
        NiAVObject* pkChild;

        if (m_iIndex >= 0 && (pkChild = m_kChildren.GetAt(m_iIndex)))
        {
            m_kWorldBound = pkChild->GetWorldBound();
        }
        else
        {
            m_kWorldBound.SetRadius(0.0f);
        }
    }
    else
    {
        NiNode::UpdateWorldBound();
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00724510 XB1.2.1 0x8261A528 PC1.2 0x008EFE60 PC1.1 0x00743260 PC1.0 0x007433F0 XB1.0 ?.
void NiSwitchNode::UpdateNodeBound()
{
    // Recursively sets m_kBound for all nodes in the subtree

    for (unsigned int i = 0; i < m_kChildren.GetSize(); i++)
    {
        NiAVObject* pkChild = m_kChildren.GetAt(i);
        if (pkChild)
        {
            // Update the child if it hasn't been updated
            if (m_kChildRevID.GetAt(i) != m_uiRevID)
            {
                m_kChildRevID.SetAt(i, m_uiRevID);
                pkChild->UpdateDownwardPass(m_fSavedTime,
                    GetUpdateControllers());
            }
            pkChild->UpdateNodeBound();
        }
    }

    NiTransform kWorldInverse;
    m_kWorld.Invert(kWorldInverse);
    m_kBound.Update(m_kWorldBound, kWorldInverse);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007245C0 XB1.2.1 0x8261A608 PC1.2 0x008EFF10 PC1.1 0x00743310 PC1.0 0x007434A0 XB1.0 ?.
NiObject* NiSwitchNode::CreateClone(NiCloningProcess& kCloning)
{
    NiSwitchNode* pkNode = new NiSwitchNode;
    assert(pkNode);
    CopyMembers(pkNode, kCloning);
    return pkNode;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00723EF0 XB1.2.1 0x8261A188 PC1.2 0x008EF830 PC1.1 0x00742B20 PC1.0 0x00742CB0 XB1.0 ?.
void NiSwitchNode::CopyMembers(NiSwitchNode* pkDest, NiCloningProcess& kCloning)
{
    NiNode::CopyMembers(pkDest, kCloning);

    pkDest->m_uFlags = m_uFlags;

    pkDest->m_iIndex = m_iIndex;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00724650 XB1.2.1 0x8261A668 PC1.2 0x008EFFA0 PC1.1 0x007433A0 PC1.0 0x00743530 XB1.0 ?.
NiObject* NiSwitchNode::CreateObject()
{
    return new NiSwitchNode;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007247D0 XB1.2.1 0x8261AC68 PC1.2 0x008F0120 PC1.1 0x007434F0 PC1.0 0x00743680 XB1.0 ?.
void NiSwitchNode::LoadBinary(NiStream& kStream)
{
    NiNode::LoadBinary(kStream);

    if (kStream.GetFileVersion() < 0xA000102)
    {
        m_uFlags = kStream.GetOldSwitchNodeFlags() & 0x1FF;
    }
    else
    {
        NiStreamLoadBinary(kStream, m_uFlags);
    }

    NiStreamLoadBinary(kStream, m_iIndex);
    SetUpdateControllers(true);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00724860 XB1.2.1 0x8261AD08 PC1.2 0x008F01B0 PC1.1 0x00743570 PC1.0 0x00743700 XB1.0 ?.
void NiSwitchNode::SaveBinary(NiStream& kStream)
{
    NiNode::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_uFlags);
    NiStreamSaveBinary(kStream, m_iIndex);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00723F30 XB1.2.1 0x8261A6B0 PC1.2 0x008EF880 PC1.1 0x00742B60 PC1.0 0x00742CF0 XB1.0 ?.
bool NiSwitchNode::IsEqual(NiObject* pkObject)
{
    if (!NiNode::IsEqual(pkObject))
        return false;

    NiSwitchNode* pkSwitch = (NiSwitchNode*) pkObject;

    if (m_iIndex != pkSwitch->m_iIndex ||
        GetUpdateOnlyActiveChild() != pkSwitch->GetUpdateOnlyActiveChild())
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007248C0 XB1.2.1 0x8261AD90 PC1.2 0x008F0210 PC1.1 0x007435D0 PC1.0 0x00743760 XB1.0 ?.
void NiSwitchNode::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiNode::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiSwitchNode::ms_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("m_iIndex", m_iIndex));
    pkStrings->Add(NiGetViewerString("m_bUpdateOnlyActive",
        GetUpdateOnlyActiveChild()));
}

// FUNCTION PC1.2.1 0x007246C0 XB1.2.1 0x8261A728 PC1.2 0x008F0010 PC1.1 0x00743400 PC1.0 0x00743590 XB1.0 ?.

