// File src: OR PDB (W:/Altar/Oblivion/Sources/BSShared/BSWindModifier.h).
#ifndef GAMEBRYO_BSWINDMODIFIER_H
#define GAMEBRYO_BSWINDMODIFIER_H

#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"

// Type location src: OR PDB.
// CLASS BSWindModifier. Name src: EXE
class BSWindModifier : public NiPSysModifier
{
protected:
    // GLOBAL PC1.2.1 0x00B3F494 XB1.2.1 ? PC1.2 0x00B9E714 PC1.1 0x00B6252C PC1.0 0x00B488C4 XB1.0 ?. Name src: OR PDB
    static NiPoint3 WindDir;
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006FAC00 XB1.2.1 0x825A6988 PC1.2 0x007B38A0 PC1.1 0x00721310 PC1.0 0x00721600 XB1.0 ?.
    static NiObject* CreateObject();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 0x00721520 XB1.0 ?.
    BSWindModifier();
    // FUNCTION PC1.2.1 0x007573C0 XB1.2.1 0x8264A8B0 PC1.2 0x00912160 PC1.1 0x007A86A0 PC1.0 0x007AF520 XB1.0 ?.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006FAB70 XB1.2.1 0x825A6A08 PC1.2 0x007B3810 PC1.1 0x00721280 PC1.0 0x00721550 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006FAD00 XB1.2.1 0x825A6AF8 PC1.2 0x007B39A0 PC1.1 0x00721410 PC1.0 0x007216F0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FAD90 XB1.2.1 0x825A6B70 PC1.2 0x007B3A30 PC1.1 0x007214A0 PC1.0 0x00721760 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FADD0 XB1.2.1 0x825A6BD0 PC1.2 0x007B3A70 PC1.1 0x007214E0 PC1.0 0x00721780 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006FAC70 XB1.2.1 0x825A6A98 PC1.2 0x007B3910 PC1.1 0x00721370 PC1.0 0x00721660 XB1.0 ?.
    virtual bool IsEqual(NiObject* apObject);
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006FAB80 XB1.2.1 0x825A6A18 PC1.2 0x007B3820 PC1.1 0x00721290 PC1.0 0x00721560 XB1.0 ?.
    virtual void Update(NiTime afTime, NiPSysData* apData);

    // Sets the global wind vector from a speed and a heading.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006FACA0 XB1.2.1 0x825A6C30 PC1.2 0x007B3940 PC1.1 0x007213A0 PC1.0 0x00721690 XB1.0 ?.
    static void SetWind(float afSpeed, float afAngle);

protected:
    float fStrength; // 18. Name src: OR PDB
public:
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0074E220 XB1.2.1 ? PC1.2 F0x0091ACC0 PC1.1 F0x00770810 PC1.0 F0x00763720 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006EC2C0 XB1.2.1 ? PC1.2 F0x0091C400 PC1.1 F0x00770820 PC1.0 F0x007AF4B0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& arStream);
protected:
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 0x007215E0 XB1.0 ?.
    void CopyMembers(BSWindModifier* apDest, NiCloningProcess& arCloneData);
};

#endif
