// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/SpeedTree/BSTreeNode.cpp).
#include "BSHavok/bhkConvert.h"
#include "BSHavok/bhkBoxShape.h"
#include "BSHavok/bhkCapsuleShape.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkMultiSphereShape.h"
#include "BSHavok/bhkShapePhantom.h"
#include "BSHavok/bhkSimpleShapePhantom.h"
#include "BSHavok/bhkSPCollisionObject.h"
#include "BSHavok/bhkSphereShape.h"
#include "BSHavok/bhkTransformShape.h"
#include "BSShared/BSXFlags.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "BSHavok/bhkWorld.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeom.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/collector/bodypaircollector/hkAllCdBodyPairCollector.h>
#include <hkcollide/collector/pointcollector/hkRootCdPoint.h>
#include <hkcollide/shape/hkShape.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkdynamics/Phantom/hkPhantom.h>
#include "Oblivion/AI/MobileObject.h"
#include "Oblivion/Audio/ImpactMixer.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "SpeedTree/SpeedTreeRT.h"
#include <stdio.h>
#include <string.h>
#include "TESShared/BSString.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/SpeedTree/BSTreeManager.h"
#include "TESShared/SpeedTree/BSTreeModel.h"
#include "TESShared/SpeedTree/BSTreeNode.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/GlobalFunc.h"

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009F9530 XB1.2.1 0x82A04C68 PC1.2 0x009F9250 PC1.1 0x009C5AE0 PC1.0 0x009B71D0 XB1.0 ?.
// DEST PC1.2.1 0x00A23820 XB1.2.1 0x82A20148 PC1.2 0x00A23540 PC1.1 0x009F8B50 PC1.0 0x009E74D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B1274C XB1.2.1 ? PC1.2 0x00B1274C PC1.1 0x00AF9BF8 PC1.0 0x00AE0AD4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bTreeTops("bTreeTops:HAVOK", false);

#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
// INIT PC1.2.1 0x009F9640 XB1.2.1 0x82A04DE8 PC1.2 0x009F9360 PC1.1 - PC1.0 - XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A02C XB1.2.1 0x82AF2E80 PC1.2 0x00B3A02C PC1.1 - PC1.0 - XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(BSTreeNode, NiNode);
#endif

// Tree collision settings defined in this file.
// INIT PC1.2.1 0x009F9590 XB1.2.1 0x82A04CA8 PC1.2 0x009F92B0 PC1.1 0x009C5B00 PC1.0 0x009B71F0 XB1.0 ?.
// DEST PC1.2.1 0x00A23850 XB1.2.1 0x82A20158 PC1.2 0x00A23570 PC1.1 0x009F8B60 PC1.0 0x009E74E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A004 XB1.2.1 ? PC1.2 0x00B3A004 PC1.1 0x00AF9C20 PC1.0 0x00AE0AFC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iCollFreq("iCollFreq", 2);
// INIT PC1.2.1 0x009F95B0 XB1.2.1 0x82A04CE8 PC1.2 0x009F92D0 PC1.1 0x009C5B20 PC1.0 0x009B7210 XB1.0 ?.
// DEST PC1.2.1 0x00A23860 XB1.2.1 0x82A20168 PC1.2 0x00A23580 PC1.1 0x009F8B70 PC1.0 0x009E74F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A00C XB1.2.1 ? PC1.2 0x00B3A00C PC1.1 0x00AF9BD8 PC1.0 0x00AE0AB4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iLowDamp("iLowDamp", 50);
// INIT PC1.2.1 0x009F95D0 XB1.2.1 0x82A04D28 PC1.2 0x009F92F0 PC1.1 0x009C5B40 PC1.0 0x009B7230 XB1.0 ?.
// DEST PC1.2.1 0x00A23870 XB1.2.1 0x82A20178 PC1.2 0x00A23590 PC1.1 0x009F8B80 PC1.0 0x009E7500 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A014 XB1.2.1 ? PC1.2 0x00B3A014 PC1.1 0x00AF9C14 PC1.0 0x00AE0AF0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iHighDamp("iHighDamp", 80);
// INIT PC1.2.1 0x009F95F0 XB1.2.1 0x82A04D68 PC1.2 0x009F9310 PC1.1 0x009C5B60 PC1.0 0x009B7250 XB1.0 ?.
// DEST PC1.2.1 0x00A23880 XB1.2.1 0x82A20188 PC1.2 0x00A235A0 PC1.1 0x009F8B90 PC1.0 0x009E7510 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A01C XB1.2.1 ? PC1.2 0x00B3A01C PC1.1 0x00AF9BA8 PC1.0 0x00AE0A84 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iNumGroups("iUpdateGroups", 5);
// INIT PC1.2.1 0x009F9610 XB1.2.1 0x82A04DA8 PC1.2 0x009F9330 PC1.1 0x009C5B80 PC1.0 0x009B7270 XB1.0 ?.
// DEST PC1.2.1 0x00A23890 XB1.2.1 0x82A20198 PC1.2 0x00A235B0 PC1.1 0x009F8BA0 PC1.0 0x009E7520 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A024 XB1.2.1 ? PC1.2 0x00B3A024 PC1.1 0x00AF9BE0 PC1.0 0x00AE0ABC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fUpdateInterval("fUpdateInterval", 0.25f);
// Next update group handed to a tree whose timer starts.
// GLOBAL PC1.2.1 0x00B3A000 XB1.2.1 ? PC1.2 0x00B3A000 PC1.1 0x00AF9BA4 PC1.0 0x00AE0A80 XB1.0 ?. Name src: OR PDB
UInt8 BSTreeNode::ucNextGroup;

namespace
{

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool ToggleObject(NiAVObject* object, bool state)
    {
        if (!object)
            return false;
        if (!state)
            object->SetAppCulled(true);
        else
            object->SetAppCulled(false);
        return true;
    }

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool SetObjectAlpha(NiAVObject* object, UInt8 alpha)
    {
        if (!object)
            return false;
        if (alpha == 0xFF)
        {
            object->SetAppCulled(true);
            return true;
        }

        object->SetAppCulled(false);
        NiAlphaProperty* property = static_cast<NiAlphaProperty*>(
            object->GetProperty(NiProperty::ALPHA));
        if (property)
            property->SetTestRef(alpha);
        return true;
    }
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x005640E0 XB1.2.1 0x822BC098 PC1.2 0x00564060 PC1.1 0x00557F50 PC1.0 0x005585A0 XB1.0 ?.
BSTreeNode::BSTreeNode(BSTreeModel* apModel, bhkRigidBody* apRigid)
    : NiNode(0), spModel(0), spBillboard(0)
{
    spModel = apModel;
    SetSelectiveUpdate(true);

    NiNode* pnode = new NiNode(0);
    pnode->SetName("Branches");
    SetAt(0, pnode);

    pnode = new NiNode(0);
    pnode->SetName("Leaves");
    if (BSTreeManager::GetLeafZBufferProperty())
        pnode->AttachProperty(BSTreeManager::GetLeafZBufferProperty());
    SetAt(1, pnode);

    NiBillboardNode* pnodeBB = new NiBillboardNode;
    pnodeBB->SetName("Billboard");
    pnodeBB->SetMode(NiBillboardNode::ROTATE_ABOUT_UP);
    pnodeBB->m_kLocal.m_Rotate.MakeRotation(-1.5707963267948966f, 1.0f, 0.0f, 0.0f);
    SetAt(2, pnodeBB);

    UInt16 slevels = spModel->GetNumBranchLODLevels();
    if (slevels)
    {
        pspBranches = new NiPointer<NiTriBasedGeom>[slevels];
        for (UInt16 i = 0; i < slevels; i++)
            pspBranches[i] = 0;
    }
    else
    {
        pspBranches = 0;
    }

    slevels = spModel->GetNumLeafLODLevels();
    if (slevels)
    {
        pspLeaves = new NiPointer<NiTriBasedGeom>[slevels];
        for (UInt16 i = 0; i < slevels; i++)
            pspLeaves[i] = 0;
    }
    else
    {
        pspLeaves = 0;
    }

    spBillboard = 0;
    AddExtraData(BSTreeManager::GetHavokFlags());

    if (apRigid ? (void*)apRigid : (void*)spModel->spRigidBody.GetPointer())
    {
        bhkCollisionObject* pcoll = new bhkCollisionObject;
        pcoll->SetWorldObject(
            apRigid ? (bhkWorldObject*)apRigid : (bhkWorldObject*)spModel->spRigidBody.GetPointer());
        pcoll->SetSceneGraphObject(this);
    }
    fNextCollisionCheck = 0.0f;
}

// FUNCTION PC1.2.1 0x00564620 XB1.2.1 0x822BC650 PC1.2 0x00564580 PC1.1 0x00557A40 PC1.0 0x005580D0 XB1.0 ?.
BSTreeNode::~BSTreeNode()
{
    if (pspBranches)
    {
        delete[] pspBranches;
        pspBranches = 0;
    }
    if (pspLeaves)
    {
        delete[] pspLeaves;
        pspLeaves = 0;
    }
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00564D20 XB1.2.1 0x822BDEF0 PC1.2 0x00564C80 PC1.1 0x00558700 PC1.0 0x00558D50 XB1.0 ?.
void BSTreeNode::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiNode::GetViewerStrings(pkStrings);
    pkStrings->Add(NiGetViewerString("BSTreeNode"));
    char* message;
    if (spModel)
    {
        message = (char*)FormHeap_Allocate(0x20);
        if (spModel->IsInstance())
            sprintf(message, "Type = Instance");
        else
            sprintf(message, "Type = Base");
        pkStrings->Add(message);
        message = (char*)FormHeap_Allocate(0x20);
        sprintf(message, "Seed = %d", spModel->iSeed);
        pkStrings->Add(message);
    }
    else
    {
        message = (char*)FormHeap_Allocate(0x20);
        sprintf(message, "-No Model-");
        pkStrings->Add(message);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005645D0 XB1.2.1 0x822BE078 PC1.2 0x00564530 PC1.1 0x00557B70 PC1.0 0x00558200 XB1.0 ?.
NiNode* BSTreeNode::GetLeafNode()
{
    if (m_kChildren.m_usSize <= 1)
        return 0;
    return static_cast<NiNode*>(m_kChildren.m_pBase[1].m_pObject);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005645F0 XB1.2.1 0x822BE058 PC1.2 0x00564550 PC1.1 0x00557B90 PC1.0 0x00558220 XB1.0 ?.
NiNode* BSTreeNode::GetBillboardNode()
{
    if (m_kChildren.m_usSize <= 2)
        return 0;
    return static_cast<NiBillboardNode*>(m_kChildren.m_pBase[2].m_pObject);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00563C80 XB1.2.1 0x822BC6E8 PC1.2 0x00563C00 PC1.1 0x00557BC0 PC1.0 0x00558250 XB1.0 ?.
NiTriBasedGeom* BSTreeNode::GetBranchLevel(UInt16 asLevel)
{
    if (!spModel || !pspBranches || asLevel >= spModel->GetNumBranchLODLevels())
        return 0;
    return pspBranches[asLevel];
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00563CC0 XB1.2.1 0x822BC778 PC1.2 0x00563C40 PC1.1 0x00557C00 PC1.0 0x00558290 XB1.0 ?.
NiTriBasedGeom* BSTreeNode::GetLeafLevel(UInt16 asLevel)
{
    if (!spModel || !pspLeaves || asLevel >= spModel->GetNumLeafLODLevels())
        return 0;
    return pspLeaves[asLevel];
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00564730 XB1.2.1 0x822BC808 PC1.2 0x00564690 PC1.1 0x00558480 PC1.0 0x00558AD0 XB1.0 ?.
bool BSTreeNode::AddBranchLevel(UInt16 asLevel, NiTriBasedGeom* apGeom)
{
    BSStringT<char> strtemp;
    if (!spModel || !pspBranches || !apGeom)
        return false;
    UInt16 slevels = spModel->GetNumBranchLODLevels();
    if (asLevel >= slevels)
        return false;
    NiNode* pnode = GetBranchNode();
    if (!pnode)
        return false;
    if (pspBranches[asLevel])
        pnode->DetachChild(pspBranches[asLevel]);
    pnode->AttachChild(apGeom, true);
    pspBranches[asLevel] = apGeom;
    return true;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00564860 XB1.2.1 0x822BC938 PC1.2 0x005647C0 PC1.1 0x005585C0 PC1.0 0x00558C10 XB1.0 ?.
bool BSTreeNode::AddLeafLevel(UInt16 asLevel, NiTriBasedGeom* apGeom)
{
    BSStringT<char> strtemp;
    if (!spModel || !pspLeaves || !apGeom)
        return false;
    UInt16 slevels = spModel->GetNumLeafLODLevels();
    if (asLevel >= slevels)
        return false;
    NiNode* pnode = GetLeafNode();
    if (!pnode)
        return false;
    if (pspLeaves[asLevel])
        pnode->DetachChild(pspLeaves[asLevel]);
    pnode->AttachChild(apGeom, true);
    pspLeaves[asLevel] = apGeom;
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00564990 XB1.2.1 0x822BCA68 PC1.2 0x005648F0 PC1.1 0x00557C40 PC1.0 0x005582D0 XB1.0 ?.
void BSTreeNode::SetBillboard(NiTriBasedGeom* apGeom)
{
    if (!apGeom)
        return;

    NiNode* pnode = GetBillboardNode();
    if (!pnode)
        return;

    static const char* const billboardName = "Billboard";
    apGeom->SetName(billboardName);
    if (spBillboard)
        pnode->DetachChild(spBillboard);
    pnode->AttachChild(apGeom, true);
    spBillboard = apGeom;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00563D00 XB1.2.1 0x822BCB18 PC1.2 0x00563C80 PC1.1 0x00557680 PC1.0 0x00557D00 XB1.0 ?.
bool BSTreeNode::SetVisibilityForBranches(bool abVisible) { return ToggleObject(GetBranchNode(), abVisible); }

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00563D30 XB1.2.1 0x822BCB98 PC1.2 0x00563CB0 PC1.1 0x005576C0 PC1.0 0x00557D40 XB1.0 ?.
bool BSTreeNode::SetVisibilityForLeaves(bool abVisible) { return ToggleObject(GetLeafNode(), abVisible); }

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00563D60 XB1.2.1 0x822BCC18 PC1.2 0x00563CE0 PC1.1 0x00557700 PC1.0 0x00557D80 XB1.0 ?.
bool BSTreeNode::SetVisibilityForBillboards(bool abVisible)
{
    return ToggleObject(GetBillboardNode(), abVisible);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00563D90 XB1.2.1 0x822BCC98 PC1.2 0x00563D10 PC1.1 0x00557740 PC1.0 0x00557DC0 XB1.0 ?.
bool BSTreeNode::SetVisibilityOnBranch(UInt16 asLevel, UInt8 acTest)
{
    return SetObjectAlpha(GetBranchLevel(asLevel), acTest);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00563DE0 XB1.2.1 0x822BCD30 PC1.2 0x00563D60 PC1.1 0x00557790 PC1.0 0x00557E10 XB1.0 ?.
bool BSTreeNode::SetVisibilityOnLeaf(UInt16 asLevel, UInt8 acTest)
{
    return SetObjectAlpha(GetLeafLevel(asLevel), acTest);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00563E30 XB1.2.1 0x822BCDC8 PC1.2 0x00563DB0 PC1.1 0x00557CD0 PC1.0 0x00558360 XB1.0 ?.
bool BSTreeNode::SetVisibilityOnBillboard(UInt8 acTest)
{
    if (!spBillboard)
        return false;
    NiAVObject* object = spBillboard;
    if (acTest == 0xFF)
    {
        object->SetAppCulled(true);
        return true;
    }

    object->SetAppCulled(false);
    NiAlphaProperty* pprop = static_cast<NiAlphaProperty*>(
        spBillboard->GetProperty(NiProperty::ALPHA));
    if (pprop)
        pprop->SetTestRef(acTest);
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00564A20 XB1.2.1 0x822BCE58 PC1.2 0x00564980 PC1.1 0x005583E0 PC1.0 0x00558A30 XB1.0 ?.
bool BSTreeNode::SetTexturePropOnBillboard(NiTexturingProperty* apProp)
{
    if (!spBillboard || !apProp)
        return false;

    NiProperty* pprop = spBillboard->GetProperty(NiProperty::TEXTURING);
    if (pprop)
    {
        if (pprop == apProp)
            return false;
        NiPointer<NiProperty> spDetached = spBillboard->RemoveProperty(NiProperty::TEXTURING);
    }

    spBillboard->AttachProperty(apProp);
    return true;
}

// Name src: Gamebryo 2.3.0.1. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00563E80 XB1.2.1 0x822BCEF0 PC1.2 0x00563E00 PC1.1 0x005577E0 PC1.0 0x00557E60 XB1.0 ?.
void BSTreeNode::OnVisible(NiCullingProcess& arCuller)
{
    if (!BSTreeManager::AreTreesVisible()) return;
    NiNode::OnVisible(arCuller);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00563EB0 XB1.2.1 0x822BCF40 PC1.2 0x00563E30 PC1.1 0x00557810 PC1.0 0x00557E90 XB1.0 ?.
void BSTreeNode::UpdateDownwardPass(NiTime afTime, bool abUpdateControllers)
{
    if (!BSTreeManager::AreTreesVisible())
        return;
    if (afTime > 0.0f && !NodeInFrustum(this, BSTreeManager::pWorldCamera))
        return;
    UpdateBSTreeNode(afTime);
    NiNode::UpdateDownwardPass(afTime, abUpdateControllers);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00563F20 XB1.2.1 0x822BCFE8 PC1.2 0x00563EA0 PC1.1 0x00557880 PC1.0 0x00557F00 XB1.0 ?.
void BSTreeNode::UpdateSelectedDownwardPass(NiTime afTime)
{
    if (!BSTreeManager::AreTreesVisible()) return;
    if (afTime > 0.0f && !NodeInFrustum(this, BSTreeManager::pWorldCamera)) return;
    UpdateBSTreeNode(afTime);
    NiNode::UpdateSelectedDownwardPass(afTime);
}

// Plays the tree collision effect.

// Random helpers (srand on first use). Names unknown.
SInt32 RandomInt(SInt32 aiMax);
float RandomFloat0To1();   // [0, 1)

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00564E30 XB1.2.1 0x822BD080 PC1.2 0x00564D90 PC1.1 0x00558820 PC1.0 0x00558E70 XB1.0 ?.
void BSTreeNode::UpdateBSTreeNode(NiTime afTime)
{
    if (spModel)
        spModel->Update(this);
    if (!CheckForCollision(afTime))
        return;
    bhkSimpleShapePhantom* pPhantom = GetLeafObject();
    if (!pPhantom || !pPhantom->GethkWorld())
        return;

    // Model files named "...~CF<n>..." carry their own collision frequency.
    const char* pCollisionFreq = strstr(spModel->pSpeedTree->GetUserData(), "~CF");
    int iFreq;
    if (pCollisionFreq)
        iFreq = pCollisionFreq[3] - '0';
    else
        iFreq = iCollFreq.uValue.i;
    float fCollFreq = iFreq * fUpdateInterval.uValue.f * 100.0f;

    hkAllCdBodyPairCollector collector;
    ((bhkShapePhantom*)pPhantom)->GetPenetrations(collector);

    for (int i = 0; i < collector.getHits().getSize(); i++)
    {
        hkPhantom* phkPhantom = hkGetPhantom(collector.getHits()[i].m_rootCollidableB);
        hkRigidBody* pRigidBody = hkGetRigidBody(collector.getHits()[i].m_rootCollidableB);

        if (phkPhantom)
        {
            // A character walked into the leaves: push it with a random contact normal.
            MobileObject* pMobObj = (MobileObject*)bhkCharacterController::FindBSReference(1000, phkPhantom);
            if (pMobObj)
            {
                bhkCharacterController* pc = pMobObj->GetCharController();
                if (pc)
                {
                    hkRootCdPoint point;
                    hkVector4 normal;
                    normal.set(RandomFloat0To1(), RandomFloat0To1(), RandomFloat0To1(), 0.0f);
                    normal.fastNormalize3();
                    hkVector4 vLocation(collector.getHits()[i].m_rootCollidableB->getMotionState()->getTransform().getTranslation());
                    point.m_contact.setPosition(vLocation);
                    point.m_contact.setSeparatingNormal(normal);
                    point.m_contact.setDistance(0.0f);
                    point.m_rootCollidableA = pPhantom->GetCollidable();
                    point.m_rootCollidableB = collector.getHits()[i].m_rootCollidableB;
                    point.m_shapeKeyB = 0;
                    point.m_shapeKeyA = 0;
                    pc->contactPointAddedCallback(point);

                    ImpactMixer::COLLISION_SOUND csdata;
                    NiPoint3 dum;
                    csdata.cMaterialType1 = 4;
                    csdata.cMaterialType2 = 7;
                    csdata.fFriction = 1.0f;
                    if (pc->GethkObject())
                        HK2NI(&dum, &static_cast<ahkCharacterProxy*>(pc->GethkObject())->getLinearVelocity());
                    csdata.fVelocity = dum.Length();
                    csdata.iID = (UInt32)(uintptr_t)phkPhantom + (UInt32)(uintptr_t)pPhantom;
                    csdata.Location = *HK2NI(&dum, &vLocation);
                    csdata.pBody1 = 0;
                    csdata.pBody2 = 0;
                    ImpactMixer::PlayCollisionSound(csdata);
                }
            }
        }
        else if (pRigidBody)
        {
            // A rigid body hit the tree: randomly damp and scatter its velocities.
            if (!(RandomInt(100) <= fCollFreq))
                continue;
            hkVector4 kLinVel = pRigidBody->getLinearVelocity();
            hkVector4 kAngVel = pRigidBody->getAngularVelocity();
            if (kLinVel.lengthSquared3() > 1.0f)
            {
                float fSpeed = kLinVel.length3();
                float fNewMag = (1.0f - RandomRange(iLowDamp.uValue.i, iHighDamp.uValue.i) / 100.0f) * fSpeed;
                float fNewX = RandomFloatNeg1To1();
                float fNewY = RandomFloatNeg1To1();
                float fNewZ = RandomFloatNeg1To1() - 0.25f;
                hkVector4 vNewVel;
                vNewVel(0) = fNewX;
                vNewVel(1) = fNewY;
                vNewVel(2) = fNewZ;
                vNewVel(3) = 0.0f;
                vNewVel.fastNormalize3();
                vNewVel.mul4(fNewMag);
                pRigidBody->setLinearVelocity(vNewVel);
            }
            if (kAngVel.lengthSquared3() > 1.0f)
            {
                float fSpin = kAngVel.length3();
                float fNewMag = (RandomInt(20) / 100.0f + 90.0f) * fSpin;
                float fNewX = RandomFloatNeg1To1();
                float fNewY = RandomFloatNeg1To1();
                float fNewZ = RandomFloatNeg1To1() - 0.25f;
                hkVector4 vNewVel;
                vNewVel(0) = fNewX;
                vNewVel(1) = fNewY;
                vNewVel(2) = fNewZ;
                vNewVel(3) = 0.0f;
                vNewVel.fastNormalize3();
                vNewVel.mul4(fNewMag);
                pRigidBody->setAngularVelocity(vNewVel);
            }

            ImpactMixer::COLLISION_SOUND csdata;
            const hkShape* pShape = collector.getHits()[i].m_rootCollidableB->getShape();
            bhkShape* pBhkShape = pShape ? (bhkShape*)((hkShape*)pShape)->getUserData() : 0;
            csdata.cMaterialType1 = 4;
            csdata.cMaterialType2 = pBhkShape ? (UInt8)pBhkShape->eMaterial : 0;
            csdata.fFriction = 1.0f;
            csdata.fVelocity = (float)kLinVel.length3() * 6.99904f;
            csdata.iID = (UInt32)(uintptr_t)pRigidBody + (UInt32)(uintptr_t)pPhantom;
            NiPoint3 vLocation;
            csdata.Location = *HK2NI(&vLocation, &pRigidBody->getPosition());
            csdata.pBody1 = (bhkRigidBody*)pRigidBody->getUserData();
            csdata.pBody2 = 0;
            ImpactMixer::PlayCollisionSound(csdata);
        }
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00563F90 XB1.2.1 ? PC1.2 0x00563F10 PC1.1 0x005578E0 PC1.0 0x00557F60 XB1.0 ?.
bool BSTreeNode::CheckForCollision(NiTime afTime)
{
    if (afTime == 0.0f)
        return true;
    if (fNextCollisionCheck == 0.0f)
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        float fOffset = (float)ucNextGroup / iNumGroups.uValue.i * fUpdateInterval.uValue.f;
        fNextCollisionCheck = fOffset + fUpdateInterval.uValue.f + afTime;
#else
        fNextCollisionCheck = afTime + fUpdateInterval.uValue.f + fUpdateInterval.uValue.f / iNumGroups.uValue.i * (float)ucNextGroup;
#endif
        ucNextGroup = (UInt8)(ucNextGroup + 1) % iNumGroups.uValue.i;
        return true;
    }
    bool bDue = false;
    if (afTime > fNextCollisionCheck)
    {
        fNextCollisionCheck = afTime + fUpdateInterval.uValue.f;
        bDue = true;
    }
    return bDue;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00564A80 XB1.2.1 ? PC1.2 0x005649E0 PC1.1 0x00557D20 PC1.0 0x005583B0 XB1.0 ?.
bhkSimpleShapePhantom* BSTreeNode::GetLeafObject()
{
    bhkSimpleShapePhantom* pPhantom = 0;
    NiNode* pln = GetLeafNode();
    if (pln)
    {
        NiPointer<NiCollisionObject> spCollision = pln->GetCollisionObject();
        if (spCollision)
            pPhantom = NiDynamicCast(bhkSimpleShapePhantom, ((bhkNiCollisionObject*)(NiCollisionObject*)spCollision)->GetWorldObject());
    }
    return pPhantom;
}

// FUNCTION PC1.2.1 0x00564CC0 XB1.2.1 0x822BC5F0 PC1.2 0x00564C20 PC1.1 0x005583C0 PC1.0 0x00558A10 XB1.0 ?.

// Name & args src: EXE.
// FUNCTION PC1.2.1 0x0055E2F0 XB1.2.1 ? PC1.2 0x0055E760 PC1.1 0x00552D40 PC1.0 0x00578360 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int>,TESObjectTREE *,NiPointer<BSTreeModel> *>;

// FUNCTION PC1.2.1 0x0055E310 XB1.2.1 0x822B8508 PC1.2 0x0055E780 PC1.1 0x00552D60 PC1.0 0x00553350 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, TESObjectTREE *, NiPointer<BSTreeModel > * >;

// Gamebryo to Havok scale of the tree collision.

// Gives the tree top a Havok phantom built from the SpeedTree collision objects: one sphere, capsule or box
// (offset by a transform shape), or a multi sphere shape when there are several (all must be spheres).
// GLOBAL PC1.2.1 0x00A39088 XB1.2.1 0x820BD604 PC1.2 0x00A39110 PC1.1 0x00A05934 PC1.0 0x009F4C34 XB1.0 ?. Name src: EXE
#if OBLIVION_VERSION < OBLIVION_1_2_0214
static const float hkFactor = 0.142876729f;
#else
extern const double hkFactor;
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00565510 XB1.2.1 0x822BD8E8 PC1.2 0x00565470 PC1.1 0x00558F70 PC1.0 0x005595C0 XB1.0 ?.
void BSTreeNode::MakeHavokLeaves(CSpeedTreeRT* apST, float afScale)
{
    if (bTreeTops.uValue.b != 1)
        return;
    UInt32 uiCount = apST->GetCollisionObjectCount();
    if (!uiCount)
        return;
    float fScale = BSTreeManager::GetSizeConversion() * afScale;
    NiNode* pln = GetLeafNode();
    hkSimpleShapePhantomCinfo sspci;
    if (uiCount == 1)
    {
        CSpeedTreeRT::ECollisionObjectType eObjType;
        float fPos[3];
        float fDim[3];
        apST->GetCollisionObject(0, eObjType, fPos, fDim);
        for (SInt32 i = 0; i < 3; ++i)
        {
            float f = fPos[i] * hkFactor;
            fPos[i] = f * fScale;
        }
        for (SInt32 i = 0; i < 3; ++i)
            fDim[i] = (float)(fDim[i] * hkFactor) * fScale;
        switch (eObjType)
        {
        case CSpeedTreeRT::CO_SPHERE:
        {
            hkTransformShapeCinfo tsci;
            hkVector4 vBoxPos;
            vBoxPos(0) = fPos[0];
            vBoxPos(1) = fPos[1];
            vBoxPos(2) = fPos[2];
            vBoxPos(3) = 0.0f;
            tsci.m_transform.Trans.FromHK(&vBoxPos);
            bhkSphereShape* pSphere = new bhkSphereShape(fDim[0], false);
            tsci.m_childShape = pSphere ? (hkShape*)pSphere->phkObject : 0;
            bhkTransformShape* pTS = new bhkTransformShape(&tsci);
            sspci.m_shape = pTS ? static_cast<hkShape*>(pTS->phkObject) : 0;
            break;
        }
        case CSpeedTreeRT::CO_CYLINDER:
        {
            hkCapsuleShapeCinfo csci;
            float fRadius = fDim[0];
            float fBottom = fPos[2] + fRadius;
            csci.m_vertexA.fX = fPos[0];
            csci.m_vertexA.fY = fPos[1];
            csci.m_vertexA.fZ = fBottom;
            csci.m_vertexA.fW = 0.0f;
            float fTop = fPos[2] + fDim[1] - fRadius;
            csci.m_vertexB.fX = fPos[0];
            csci.m_vertexB.fY = fPos[1];
            csci.m_vertexB.fZ = fTop;
            csci.m_vertexB.fW = 0.0f;
            csci.m_radius = fRadius;
            bhkCapsuleShape* pCap = new bhkCapsuleShape(&csci);
            sspci.m_shape = pCap ? static_cast<hkShape*>(pCap->phkObject) : 0;
            break;
        }
        case CSpeedTreeRT::CO_BOX:
        {
            hkTransformShapeCinfo tsci;
            for (SInt32 i = 0; 3 > i; ++i)
                fDim[i] *= 0.5f; // 1.0/1.1 halve with a float 0.5 (fmul dword)
            hkVector4 vBoxPos(fPos[0], fPos[1], fPos[2] + fDim[2], 0.0f);
            hkVector4 vBoxHalfExtents;
            vBoxHalfExtents(0) = fDim[0];
            vBoxHalfExtents(1) = fDim[1];
            vBoxHalfExtents(2) = fDim[2];
            vBoxHalfExtents(3) = 0.0f;
            tsci.m_transform.Trans.FromHK(&vBoxPos);
            bhkBoxShape* pBox = new bhkBoxShape(vBoxHalfExtents);
            tsci.m_childShape = pBox ? (hkShape*)pBox->phkObject : 0;
            bhkTransformShape* pTS = new bhkTransformShape(&tsci);
            sspci.m_shape = pTS ? static_cast<hkShape*>(pTS->phkObject) : 0;
            break;
        }
        }
    }
    else
    {
        hkMultiSphereShapeCinfo mssci;
        for (UInt32 i = 0; i < uiCount; ++i)
        {
            CSpeedTreeRT::ECollisionObjectType eObjType;
            float fPos[3];
            float fDim[3];
            apST->GetCollisionObject(i, eObjType, fPos, fDim);
            if (eObjType == CSpeedTreeRT::CO_SPHERE)
            {
                for (SInt32 j = 0; j < 3; ++j)
                {
                    float f = fPos[j] * hkFactor;
                    fPos[j] = f * fScale;
                }
                fDim[0] = (float)(fDim[0] * hkFactor) * fScale;
                bhkVector4 kSphere;
                kSphere.fX = fPos[0];
                kSphere.fY = fPos[1];
                kSphere.fZ = fPos[2];
                kSphere.fW = fDim[0];
                mssci.m_spheres.pushBack(kSphere.AsHk());
            }
            else
                Warning("Multiple bounding volumes around a tree must all be spheres.");
        }
        bhkMultiSphereShape* pmss = new bhkMultiSphereShape(&mssci);
        sspci.m_shape = pmss ? static_cast<hkShape*>(pmss->phkObject) : 0;
    }
    sspci.m_collisionFilterInfo = 0x40009;
    bhkSimpleShapePhantom* pp = new bhkSimpleShapePhantom(&sspci);
    bhkSPCollisionObject* pcl = new bhkSPCollisionObject(pln);
    pcl->SetWorldObject(pp);
}

// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00552D40 PC1.0 0x00553330 XB1.0 ?.
