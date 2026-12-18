// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/BSDoorHavokController.h).
#ifndef OBLIVION_BSDOORHAVOKCONTROLLER_H
#define OBLIVION_BSDOORHAVOKCONTROLLER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "TESShared/BSSimpleList.h"
#include "Types.h"
class TESObjectREFR;

// Type location src: OR PDB.
// CLASS BSDoorHavokController. Name src: EXE
class BSDoorHavokController : public NiTimeController
{
protected:
    // GLOBAL PC1.2.1 0x00B3B880 XB1.2.1 ? PC1.2 0x00B3B880 PC1.1 0x00AFD680 PC1.0 0x00AE4000 XB1.0 ?. Name src: OR PDB
    static BSCriticalSection ListCritSection;
    // GLOBAL PC1.2.1 0x00B3B800 XB1.2.1 ? PC1.2 0x00B3B800 PC1.1 0x00AFD724 PC1.0 0x00AE4080 XB1.0 ?. Name src: OR PDB
    static BSSimpleList<TESObjectREFR*> DoorsToReenable;
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0060DD80 XB1.2.1 0x8239EFF8 PC1.2 0x0060DA20 PC1.1 0x005FD770 PC1.0 0x005FD880 XB1.0 ?.
    NiDeclareRTTI;
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline BSDoorHavokController() : bFirst(0) {}
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0060E010 XB1.2.1 0x8239EF78 PC1.2 0x0060DCB0 PC1.1 0x005FD9F0 PC1.0 0x005FDB00 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0060DF20 XB1.2.1 0x8239EDB8 PC1.2 0x0060DBC0 PC1.1 0x005FD890 PC1.0 0x005FD9A0 XB1.0 ?.
    virtual void Update(NiTime afTime);
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0060DD60 XB1.2.1 0x8239EF28 PC1.2 0x0060DA00 PC1.1 0x005FD850 PC1.0 0x005FD960 XB1.0 ?.
    virtual bool TargetIsRequiredType() const;
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x005FD780 PC1.0 0x005FD890 XB1.0 ?.
    virtual ~BSDoorHavokController() {}

protected:
    bool bFirst;                        // 3C. Name src: OR PDB
public:
    UInt8 pad3D[0x3];                   // 3D. Name src: inferred
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(BSDoorHavokController* pkDest, NiCloningProcess& kCloning);
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0060DDC0 XB1.2.1 0x8239ECB8 PC1.2 0x0060DA60 PC1.1 0x005FD790 PC1.0 0x005FD8A0 XB1.0 ?.
    static void AttachController(TESObjectREFR* apDoor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0060DF00 XB1.2.1 ? PC1.2 0x0060DBA0 PC1.1 0x005FD9D0 PC1.0 0x005FDAE0 XB1.0 ?.
    static void ReleaseDoor(TESObjectREFR* apDoor);
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0060DEA0 XB1.2.1 ? PC1.2 0x0060DB40 PC1.1 0x005FD980 PC1.0 0x005FDA90 XB1.0 ?.
    static void ReenableDoors();
};

#endif
