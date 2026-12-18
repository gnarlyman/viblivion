// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/BSTempNodeManager.h).
#ifndef GAMEBRYO_BSTEMPNODEMANAGER_H
#define GAMEBRYO_BSTEMPNODEMANAGER_H

#ifndef GENERATED_SKELETONS_H
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#endif

// Type location src: OR PDB.
// CLASS BSTempNodeManager. Name src: EXE
class BSTempNodeManager : public NiNode
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0043F4F0 XB1.2.1 0x82164210 PC1.2 0x0043F790 PC1.1 0x0043A470 PC1.0 0x0043A4C0 XB1.0 ?.
    NiDeclareRTTI;
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSTempNodeManager() : NiNode(0) {}
    // FUNCTION PC1.2.1 0x0047CCD0 XB1.2.1 ? PC1.2 0x0047CB10 PC1.1 0x00475A80 PC1.0 0x00475B10 XB1.0 ?.
    virtual ~BSTempNodeManager();
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0047CE10 XB1.2.1 0x821A8828 PC1.2 0x0047CC50 PC1.1 0x00475BC0 PC1.0 0x00475C50 XB1.0 ?.
    virtual void UpdateDownwardPass(NiTime afTime, bool abUpdateControllers);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0047CE40 XB1.2.1 0x821A8880 PC1.2 0x0047CC80 PC1.1 0x00475BE0 PC1.0 0x00475C70 XB1.0 ?.
    virtual void UpdateSelectedDownwardPass(NiTime afTime);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0047CE70 XB1.2.1 0x821A88C8 PC1.2 0x0047CCB0 PC1.1 0x00475C00 PC1.0 0x00475C90 XB1.0 ?.
    virtual void UpdateRigidDownwardPass(NiTime afTime);

protected:
    NiTime fPrevTime;                 // DC. Name src: OR PDB

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float CalcDelta(NiTime afTime)
    {
#ifdef VIBLIVION
        double dDelta = fPrevTime != 0.0f ? NiTimeDiff(afTime, fPrevTime) : 0.0;
        fPrevTime = afTime;
        return dDelta > 0.0 ? (float)dDelta : 0.0f;
#else
        float fDelta = fPrevTime != 0.0f ? afTime - fPrevTime : fPrevTime;
        fPrevTime = afTime;
        return fDelta;
#endif
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0047CCE0 XB1.2.1 0x821A8910 PC1.2 0x0047CB20 PC1.1 0x00475A90 PC1.0 0x00475B20 XB1.0 ?.
    void RemoveExpired(NiTime afTime);
};

// Bethesda temporary scene-graph node. BSTempNodeManager's target body proves
// that the derived float is remaining lifetime in seconds.
// Type location src: OR PDB.
// CLASS BSTempNode. Name src: EXE
class BSTempNode : public NiNode
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0043F520 XB1.2.1 0x82163EB8 PC1.2 0x0043F7C0 PC1.1 0x0043A4A0 PC1.0 0x0043A4F0 XB1.0 ?.
    NiDeclareRTTI;
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0043A4D0 PC1.0 0x0043A520 XB1.0 ? BSTempNode::~BSTempNode.
    virtual ~BSTempNode() {}
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSTempNode(float afTime) : NiNode(0)
    {
        fTime = afTime;
    }

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTime(float afTime) { this->fTime = afTime; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool UpdateTime(float afDelta)
    {
        fTime -= afDelta;
        if (fTime < 0.0f)
            fTime = 0.0f;
        return fTime == 0.0f;
    }

protected:
    float fTime;             // DC. Name src: OR PDB
};

#endif
