// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/BSBipNode.h).
#ifndef TESSHARED_BSBIPNODE_H
#define TESSHARED_BSBIPNODE_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiMultiTargetTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"

// Transform controller view used by the biped node updates; never instantiated.
// Type location src: OR PDB.
// CLASS BSTransCon. Name src: OR PDB
class BSTransCon : public NiMultiTargetTransformController
{
public:
    // Updates every target, holding a reference to each while it is updated. apTarget is not used.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0047C740 XB1.2.1 0x821A7F70 PC1.2 0x0047C580 PC1.1 0x00475750 PC1.0 0x004757E0 XB1.0 ?.
    void UpdateAllButTarget(NiTime afTime, NiAVObject* abSkipSelectiveUpdateTest);
    // Clears a node and all its descendants out of the target list.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0047CBD0 XB1.2.1 0x821A81E8 PC1.2 0x0047CA10 PC1.1 0x00475920 PC1.0 0x004759B0 XB1.0 ?.
    void RemoveControlledItems(NiAVObject* apObject);
};

// Biped skeleton node.
// Type location src: OR PDB.
// CLASS BSBipNode. Name src: OR PDB
class BSBipNode : public NiNode
{
public:
    // Spreads a turn over this bone and its two parents through their blend collision objects.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0047CAF0 XB1.2.1 0x821A7E58 PC1.2 0x0047C930 PC1.1 0x00475690 PC1.0 0x00475720 XB1.0 ?.
    void ApplyRotationToWholeSpine(float afAngle);
    // Updates the non-transform controllers, then the world data of this node and the accum root.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0047C990 XB1.2.1 0x821A7D70 PC1.2 0x0047C7D0 PC1.1 0x00475550 PC1.0 0x004755E0 XB1.0 ?.
    void UpdateBipOnly(NiTime afTime, NiAVObject* apAccumRoot);
    // Name src: OR PDB
    static void UpdateBipOnly(NiNode*, float, NiAVObject*);
    // Updates the multi-target transform controllers only.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0047CA30 XB1.2.1 ? PC1.2 0x0047C870 PC1.1 0x004759D0 PC1.0 0x00475A60 XB1.0 ?.
    void UpdateAllButBip(NiTime afTime, NiAVObject* apAccumRoot);
    // Updates every child except one.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0047CA90 XB1.2.1 ? PC1.2 0x0047C8D0 PC1.1 0x00475630 PC1.0 0x004756C0 XB1.0 ?.
    void UpdateNodeButSkip(NiTime afTime, bool abUpdateController, NiNode* skipNode);
    // Removes an object from the first multi-target transform controller of the node.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0047CC80 XB1.2.1 0x821A1E90 PC1.2 0x0047CAC0 PC1.1 0x00475A30 PC1.0 0x00475AC0 XB1.0 ?.
    void RemoveObject(NiAVObject* apObject);
private:
    // Name src: OR PDB
    BSBipNode();
};

#endif
