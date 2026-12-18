// File src: OR PDB (W:/Altar/Oblivion/Sources/BSShared/BSParentVelocityModifier.h).
#ifndef GAMEBRYO_BSPARENTVELOCITYMODIFIER_H
#define GAMEBRYO_BSPARENTVELOCITYMODIFIER_H

#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"

// Type location src: OR PDB.
// CLASS BSParentVelocityModifier. Name src: EXE
class BSParentVelocityModifier : public NiPSysModifier
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006FF000 XB1.2.1 0x825AB758 PC1.2 0x007B7DA0 PC1.1 0x007A0580 PC1.0 0x007A0770 XB1.0 ?.
    static NiObject* CreateObject();
    // FUNCTION PC1.2.1 0x006FEEE0 XB1.2.1 0x825AB5C0 PC1.2 0x007B7C80 PC1.1 0x007A0470 PC1.0 0x007A0640 XB1.0 ?.
    BSParentVelocityModifier();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006FEF40 XB1.2.1 0x825AB658 PC1.2 0x007B7CE0 PC1.1 0x007A04D0 PC1.0 0x007A06A0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006FF290 XB1.2.1 0x825AB700 PC1.2 0x007B8030 PC1.1 0x007A0800 PC1.0 0x007A09F0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FF310 XB1.2.1 0x825AB9D8 PC1.2 0x007B80B0 PC1.1 0x007A0870 PC1.0 0x007A0A60 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0074E220 XB1.2.1 0x825AB558 PC1.2 F0x0091ACC0 PC1.1 0x00770810 PC1.0 F0x00763720 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FF350 XB1.2.1 0x825ABA38 PC1.2 0x007B80F0 PC1.1 0x007A08B0 PC1.0 0x007A0A80 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006FF070 XB1.2.1 0x825AB560 PC1.2 0x007B7E10 PC1.1 0x007A05E0 PC1.0 0x007A07D0 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FF390 XB1.2.1 0x825ABA98 PC1.2 0x007B8130 PC1.1 0x007A08F0 PC1.0 0x007A0AA0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* strings);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FF0A0 XB1.2.1 0x825AB7A0 PC1.2 0x007B7E40 PC1.1 0x007A0630 PC1.0 0x007A0820 XB1.0 ?.
    virtual void Update(NiTime afTime, NiPSysData* apData);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006FEF50 XB1.2.1 0x825AB668 PC1.2 0x007B7CF0 PC1.1 0x007A04E0 PC1.0 0x007A06B0 XB1.0 ?.
    virtual void Initialize(NiPSysData* apData, UInt16 aiNewParticle);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006FEFE0 XB1.2.1 0x825AB530 PC1.2 0x007B7D80 PC1.1 0x007A0560 PC1.0 0x007A0730 XB1.0 ?.
    virtual void HandleReset();
    // FUNCTION PC1.2.1 F0x007573C0 XB1.2.1 ? PC1.2 F0x00912160 PC1.1 F0x007A86A0 PC1.0 F0x007AF520 XB1.0 ?.

    float fLastTimeDelta;              // 18. Name src: OR PDB
    NiTime fTimeLast;           // 1C. Name src: OR PDB
    float fDamping;             // 20. Name src: OR PDB
    NiPoint3 pntLast;      // 24. Name src: OR PDB
    NiPoint3 velLast;          // 30. Name src: OR PDB
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006EC2C0 XB1.2.1 ? PC1.2 F0x0091C400 PC1.1 F0x00770820 PC1.0 F0x007AF4B0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& arStream);
protected:
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 0x007A0750 XB1.0 ?.
    void CopyMembers(BSParentVelocityModifier* apDest, NiCloningProcess& arCloneData);
};

#endif
