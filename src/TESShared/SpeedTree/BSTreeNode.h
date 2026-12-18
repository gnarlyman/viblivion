// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/SpeedTree/BSTreeNode.h).
#ifndef GAMEBRYO_BSTREENODE_H
#define GAMEBRYO_BSTREENODE_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "TESShared/SpeedTree/BSTreeModel.h"

#ifndef GENERATED_SKELETONS_H
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#endif

class NiBillboardNode;
class NiTriBasedGeom;
class NiProperty;
class bhkSimpleShapePhantom;

// Type location src: OR PDB.
// CLASS BSTreeNode. Name src: EXE
class BSTreeNode : public NiNode
{
protected:
    // GLOBAL PC1.2.1 0x00B3A000 XB1.2.1 ? PC1.2 0x00B3A000 PC1.1 0x00AF9BA4 PC1.0 0x00AE0A80 XB1.0 ?. Name src: OR PDB
    static UInt8 ucNextGroup;
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x005640E0 XB1.2.1 0x822BC098 PC1.2 0x00564060 PC1.1 0x00557F50 PC1.0 0x005585A0 XB1.0 ?.
    BSTreeNode(BSTreeModel* apModel = 0, class bhkRigidBody* apRigid = 0);
    // FUNCTION PC1.2.1 0x00564620 XB1.2.1 0x822BC650 PC1.2 0x00564580 PC1.1 0x00557A40 PC1.0 0x005580D0 XB1.0 ?.
    virtual ~BSTreeNode();

#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition: 1.0/1.1 BSTreeNode reuses NiNode's RTTI
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x005645A0 XB1.2.1 0x822BE0C0 PC1.2 0x00564520 PC1.1 - PC1.0 - XB1.0 ?.
    NiDeclareRTTI;
#endif
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00564D20 XB1.2.1 0x822BDEF0 PC1.2 0x00564C80 PC1.1 0x00558700 PC1.0 0x00558D50 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00563EB0 XB1.2.1 0x822BCF40 PC1.2 0x00563E30 PC1.1 0x00557810 PC1.0 0x00557E90 XB1.0 ?.
    virtual void UpdateDownwardPass(NiTime afTime, bool abUpdateControllers);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00563F20 XB1.2.1 0x822BCFE8 PC1.2 0x00563EA0 PC1.1 0x00557880 PC1.0 0x00557F00 XB1.0 ?.
    virtual void UpdateSelectedDownwardPass(NiTime afTime);
    // Name src: Gamebryo 2.3.0.1. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00563E80 XB1.2.1 0x822BCEF0 PC1.2 0x00563E00 PC1.1 0x005577E0 PC1.0 0x00557E60 XB1.0 ?.
    virtual void OnVisible(NiCullingProcess& arCuller);

    // vtable slots starting at 39 (0x9c)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0055CEF0 XB1.2.1 ? PC1.2 F0x007E6750 PC1.1 F0x00551470 PC1.0 F0x00895BD0 XB1.0 ?.
    virtual BSTreeModel* GetModel() const { return spModel.GetPointer(); }  // 39
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005645B0 XB1.2.1 0x822BE098 PC1.2 0x00405A80 PC1.1 0x00557B50 PC1.0 0x005581E0 XB1.0 ?.
    virtual NiNode* GetBranchNode();  // 40
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005645D0 XB1.2.1 0x822BE078 PC1.2 0x00564530 PC1.1 0x00557B70 PC1.0 0x00558200 XB1.0 ?.
    virtual NiNode* GetLeafNode();  // 41
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005645F0 XB1.2.1 0x822BE058 PC1.2 0x00564550 PC1.1 0x00557B90 PC1.0 0x00558220 XB1.0 ?.
    virtual NiNode* GetBillboardNode();  // 42
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00563C80 XB1.2.1 0x822BC6E8 PC1.2 0x00563C00 PC1.1 0x00557BC0 PC1.0 0x00558250 XB1.0 ?.
    virtual NiTriBasedGeom* GetBranchLevel(UInt16 asLevel);  // 43
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00563CC0 XB1.2.1 0x822BC778 PC1.2 0x00563C40 PC1.1 0x00557C00 PC1.0 0x00558290 XB1.0 ?.
    virtual NiTriBasedGeom* GetLeafLevel(UInt16 asLevel);  // 44
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00564610 XB1.2.1 0x822BE050 PC1.2 0x00564570 PC1.1 0x00557BB0 PC1.0 0x00558240 XB1.0 ?.
    virtual NiTriBasedGeom* GetBillboard();  // 45
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00564730 XB1.2.1 0x822BC808 PC1.2 0x00564690 PC1.1 0x00558480 PC1.0 0x00558AD0 XB1.0 ?.
    virtual bool AddBranchLevel(UInt16 asLevel, NiTriBasedGeom* apGeom);  // 46
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00564860 XB1.2.1 0x822BC938 PC1.2 0x005647C0 PC1.1 0x005585C0 PC1.0 0x00558C10 XB1.0 ?.
    virtual bool AddLeafLevel(UInt16 asLevel, NiTriBasedGeom* apGeom);  // 47
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00564990 XB1.2.1 0x822BCA68 PC1.2 0x005648F0 PC1.1 0x00557C40 PC1.0 0x005582D0 XB1.0 ?.
    virtual void SetBillboard(NiTriBasedGeom* apGeom);  // 48
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00563D00 XB1.2.1 0x822BCB18 PC1.2 0x00563C80 PC1.1 0x00557680 PC1.0 0x00557D00 XB1.0 ?.
    virtual bool SetVisibilityForBranches(bool abVisible);  // 49
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00563D30 XB1.2.1 0x822BCB98 PC1.2 0x00563CB0 PC1.1 0x005576C0 PC1.0 0x00557D40 XB1.0 ?.
    virtual bool SetVisibilityForLeaves(bool abVisible);  // 50
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00563D60 XB1.2.1 0x822BCC18 PC1.2 0x00563CE0 PC1.1 0x00557700 PC1.0 0x00557D80 XB1.0 ?.
    virtual bool SetVisibilityForBillboards(bool abVisible);  // 51
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00563D90 XB1.2.1 0x822BCC98 PC1.2 0x00563D10 PC1.1 0x00557740 PC1.0 0x00557DC0 XB1.0 ?.
    virtual bool SetVisibilityOnBranch(UInt16 asLevel, UInt8 acTest);  // 52
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00563DE0 XB1.2.1 0x822BCD30 PC1.2 0x00563D60 PC1.1 0x00557790 PC1.0 0x00557E10 XB1.0 ?.
    virtual bool SetVisibilityOnLeaf(UInt16 asLevel, UInt8 acTest);  // 53
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00563E30 XB1.2.1 0x822BCDC8 PC1.2 0x00563DB0 PC1.1 0x00557CD0 PC1.0 0x00558360 XB1.0 ?.
    virtual bool SetVisibilityOnBillboard(UInt8 acTest);  // 54
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00564A20 XB1.2.1 0x822BCE58 PC1.2 0x00564980 PC1.1 0x005583E0 PC1.0 0x00558A30 XB1.0 ?.
    virtual bool SetTexturePropOnBillboard(NiTexturingProperty* apProp);  // 55
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00564E30 XB1.2.1 0x822BD080 PC1.2 0x00564D90 PC1.1 0x00558820 PC1.0 0x00558E70 XB1.0 ?.
    virtual void UpdateBSTreeNode(NiTime afTime);  // 56
public:
    // Builds the tree top Havok phantom from the collision objects.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00565510 XB1.2.1 0x822BD8E8 PC1.2 0x00565470 PC1.1 0x00558F70 PC1.0 0x005595C0 XB1.0 ?.
    void MakeHavokLeaves(class CSpeedTreeRT* apST, float afScale);

protected:
    // Staggers the collision update across iUpdateGroups frames; true when it is due.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00563F90 XB1.2.1 ? PC1.2 0x00563F10 PC1.1 0x005578E0 PC1.0 0x00557F60 XB1.0 ?.
    bool CheckForCollision(NiTime afTime);
public:
    // Shape phantom of the leaf node's collision object.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00564A80 XB1.2.1 ? PC1.2 0x005649E0 PC1.1 0x00557D20 PC1.0 0x005583B0 XB1.0 ?.
    bhkSimpleShapePhantom* GetLeafObject();

protected:
    NiPointer<BSTreeModel> spModel;       // DC. Name src: OR PDB
    NiPointer<NiTriBasedGeom>* pspBranches;     // E0. Name src: OR PDB
    NiPointer<NiTriBasedGeom>* pspLeaves;       // E4. Name src: OR PDB
    NiPointer<NiTriBasedGeom> spBillboard;       // E8. Name src: OR PDB
    NiTime fNextCollisionCheck;                   // EC. Name src: OR PDB
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005645B0 XB1.2.1 0x822BE098 PC1.2 0x00405A80 PC1.1 0x00557B50 PC1.0 0x005581E0 XB1.0 ?.
inline NiNode* BSTreeNode::GetBranchNode()
{
    if (m_kChildren.m_usSize <= 0)
        return 0;
    return static_cast<NiNode*>(m_kChildren.m_pBase[0].m_pObject);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00564610 XB1.2.1 0x822BE050 PC1.2 0x00564570 PC1.1 0x00557BB0 PC1.0 0x00558240 XB1.0 ?.
inline NiTriBasedGeom* BSTreeNode::GetBillboard()
{
    return spBillboard;
}

#endif
