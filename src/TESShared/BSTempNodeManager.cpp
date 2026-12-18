// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/BSTempNodeManager.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "TESShared/BSTempNodeManager.h"

// FUNCTION PC1.2.1 0x0047CCD0 XB1.2.1 ? PC1.2 0x0047CB10 PC1.1 0x00475A80 PC1.0 0x00475B10 XB1.0 ?.
BSTempNodeManager::~BSTempNodeManager()
{
}

namespace
{
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline bool IsTempNode(const NiAVObject* object)
    {
        for (const NiRTTI* type = object->GetRTTI(); type;
            type = type->GetBaseRTTI())
        {
            if (type == &BSTempNode::ms_RTTI)
                return true;
        }
        return false;
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0047CE10 XB1.2.1 0x821A8828 PC1.2 0x0047CC50 PC1.1 0x00475BC0 PC1.0 0x00475C50 XB1.0 ?.
void BSTempNodeManager::UpdateDownwardPass(NiTime afTime, bool abUpdateControllers)
{
    RemoveExpired(afTime);
    NiNode::UpdateDownwardPass(afTime, abUpdateControllers);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0047CE40 XB1.2.1 0x821A8880 PC1.2 0x0047CC80 PC1.1 0x00475BE0 PC1.0 0x00475C70 XB1.0 ?.
void BSTempNodeManager::UpdateSelectedDownwardPass(NiTime afTime)
{
    RemoveExpired(afTime);
    NiNode::UpdateSelectedDownwardPass(afTime);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0047CE70 XB1.2.1 0x821A88C8 PC1.2 0x0047CCB0 PC1.1 0x00475C00 PC1.0 0x00475C90 XB1.0 ?.
void BSTempNodeManager::UpdateRigidDownwardPass(NiTime afTime)
{
    RemoveExpired(afTime);
    NiNode::UpdateRigidDownwardPass(afTime);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047CCE0 XB1.2.1 0x821A8910 PC1.2 0x0047CB20 PC1.1 0x00475A90 PC1.0 0x00475B20 XB1.0 ?.
void BSTempNodeManager::RemoveExpired(NiTime afTime)
{
    float fDelta = CalcDelta(afTime);

    UInt32 I = GetArrayCount();
    while (I != 0)
    {
        --I;
        if (GetArrayCount() <= I)
            continue;
        NiAVObject* child = m_kChildren.m_pBase[I];
        if (!child)
            continue;

        BSTempNode* ptn = IsTempNode(child) ?
            static_cast<BSTempNode*>(child) : 0;
        if (!ptn)
            continue;

        if (ptn->UpdateTime(fDelta))
        {
            DetachChildAt(I);
        }
    }
}

// INIT PC1.2.1 0x009DC260 XB1.2.1 0x829DE180 PC1.2 0x009DBF80 PC1.1 0x009A2120 PC1.0 0x0099C640 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33E80 XB1.2.1 0x82AF1C00 PC1.2 0x00B33E80 PC1.1 0x00AEEA00 PC1.0 0x00AD7EC8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(BSTempNodeManager, NiNode);

// INIT PC1.2.1 0x009DC280 XB1.2.1 ? PC1.2 0x009DBFA0 PC1.1 0x009A2140 PC1.0 0x0099C660 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33E88 XB1.2.1 0x82AF1C08 PC1.2 0x00B33E88 PC1.1 0x00AEEA14 PC1.0 0x00AD7EC0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(BSTempNode, NiNode);
