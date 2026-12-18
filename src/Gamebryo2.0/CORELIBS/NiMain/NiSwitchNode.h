// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiSwitchNode.h).
#ifndef GAMEBRYO_NISWITCHNODE_H
#define GAMEBRYO_NISWITCHNODE_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiFlags.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"

// Type location src: OR PDB.
// CLASS NiSwitchNode. Name src: EXE
class NiSwitchNode : public NiNode
{
public:
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00723F70 XB1.2.1 0x8261A1D0 PC1.2 0x008EF8C0 PC1.1 0x00742BA0 PC1.0 0x00742D30 XB1.0 ?.
    NiSwitchNode();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00724030 XB1.2.1 0x8261A270 PC1.2 0x008EF980 PC1.1 0x00742C50 PC1.0 0x00742DE0 XB1.0 ?.
    NiDeclareRTTI;

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007245C0 XB1.2.1 0x8261A608 PC1.2 0x008EFF10 PC1.1 0x00743310 PC1.0 0x007434A0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007247D0 XB1.2.1 0x8261AC68 PC1.2 0x008F0120 PC1.1 0x007434F0 PC1.0 0x00743680 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x007416F0 XB1.2.1 ? PC1.2 0x008EF870 PC1.1 F0x007E6E90 PC1.0 F0x007E6CF0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00721A50 XB1.2.1 ? PC1.2 F0x0090B120 PC1.1 F0x007E46A0 PC1.0 F0x007E6D00 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00724860 XB1.2.1 0x8261AD08 PC1.2 0x008F01B0 PC1.1 0x00743570 PC1.0 0x00743700 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00723F30 XB1.2.1 0x8261A6B0 PC1.2 0x008EF880 PC1.1 0x00742B60 PC1.0 0x00742CF0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007248C0 XB1.2.1 0x8261AD90 PC1.2 0x008F0210 PC1.1 0x007435D0 PC1.0 0x00743760 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00724460 XB1.2.1 0x8261ABD0 PC1.2 0x008EFDB0 PC1.1 0x007431A0 PC1.0 0x00743330 XB1.0 ?.
    virtual void UpdateControllers(NiTime fTime);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00724510 XB1.2.1 0x8261A528 PC1.2 0x008EFE60 PC1.1 0x00743260 PC1.0 0x007433F0 XB1.0 ?.
    virtual void UpdateNodeBound();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (-NIMETRICS_MAIN_INCREMENTUPDATES; +(void)0).
    // FUNCTION PC1.2.1 0x00724190 XB1.2.1 0x8261A888 PC1.2 0x008EFAE0 PC1.1 0x00742EA0 PC1.0 0x00743030 XB1.0 ?.
    virtual void UpdateDownwardPass(NiTime fTime, bool bUpdateControllers);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (-NIMETRICS_MAIN_INCREMENTUPDATES; +(void)0).
    // FUNCTION PC1.2.1 0x00724260 XB1.2.1 0x8261A9B8 PC1.2 0x008EFBB0 PC1.1 0x00742F70 PC1.0 0x00743100 XB1.0 ?.
    virtual void UpdateSelectedDownwardPass(NiTime fTime);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (-NIMETRICS_MAIN_INCREMENTUPDATES; +(void)0).
    // FUNCTION PC1.2.1 0x00724320 XB1.2.1 0x8261AAD0 PC1.2 0x008EFC70 PC1.1 0x00743050 PC1.0 0x007431E0 XB1.0 ?.
    virtual void UpdateRigidDownwardPass(NiTime fTime);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007244C0 XB1.2.1 0x8261A4B8 PC1.2 0x008EFE10 PC1.1 0x00743200 PC1.0 0x00743390 XB1.0 ?.
    virtual void UpdateWorldBound();
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007243E0 XB1.2.1 0x8261A428 PC1.2 0x008EFD30 PC1.1 0x00743120 PC1.0 0x007432B0 XB1.0 ?.
    virtual void OnVisible(NiCullingProcess& kCuller);

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00724700 XB1.2.1 0x8261A790 PC1.2 0x008F0050 PC1.1 0x00743420 PC1.0 0x007435B0 XB1.0 ?.
    virtual void AttachChild(NiAVObject* pkChild, bool bFirstAvail);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiAVObjectPtr -> NiPointer<NiAVObject>).
    // FUNCTION PC1.2.1 0x00724040 XB1.2.1 0x8261A280 PC1.2 0x008EF990 PC1.1 0x00742C60 PC1.0 0x00742DF0 XB1.0 ?.
    virtual NiPointer<NiAVObject> DetachChild(NiAVObject* pkChild);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiAVObjectPtr -> NiPointer<NiAVObject>).
    // FUNCTION PC1.2.1 0x00724110 XB1.2.1 0x8261A398 PC1.2 0x008EFA60 PC1.1 0x00742D90 PC1.0 0x00742F20 XB1.0 ?.
    virtual NiPointer<NiAVObject> DetachChildAt(UInt32 i);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00724760 XB1.2.1 0x8261A808 PC1.2 0x008F00B0 PC1.1 0x00743480 PC1.0 0x00743610 XB1.0 ?.
    virtual NiPointer<NiAVObject> SetAt(UInt32 i, NiAVObject* pkChild);

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00724650 XB1.2.1 0x8261A668 PC1.2 0x008EFFA0 PC1.1 0x007433A0 PC1.0 0x00743530 XB1.0 ?.
    static NiObject* CreateObject();

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int GetIndex() const { return m_iIndex; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetIndex(int index) { m_iIndex = index; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetUpdateOnlyActiveChild() const { return GetBit(1); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void UpdateOnlyActiveChild(bool bUpdate) { SetBit(bUpdate, 1); }
protected:
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetUpdateControllers(bool bUpdate) { SetBit(bUpdate, 2); }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetUpdateControllers() const { return GetBit(2); }

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00723EF0 XB1.2.1 0x8261A188 PC1.2 0x008EF830 PC1.1 0x00742B20 PC1.0 0x00742CB0 XB1.0 ?.
    void CopyMembers(NiSwitchNode* dest, NiCloningProcess& cloning);

public:
    NiDeclareFlags(UInt16);                     // DC
protected:
    int m_iIndex;                               // E0. Name src: Gamebryo 1.2.2.6
    NiTime m_fSavedTime;                        // E4. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiRevID;                           // E8. Name src: Gamebryo 1.2.2.6
    NiTArray<unsigned int> m_kChildRevID;       // EC. Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiAVObject* GetActiveChild() const;
public:
    enum
    {
        MAX_POS = 9,
    };
public:
    enum
    {
        UPDATE_ONLY_ACTIVE_CHILD_MASK = 1,
        UPDATECONTROLLERS_MASK = 2,
    };
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiAVObject* NiSwitchNode::GetActiveChild() const
{
    if (0 <= m_iIndex && m_iIndex < int(m_kChildren.GetSize()))
        return m_kChildren.GetAt(m_iIndex);
    else
        return 0;
}

#endif
