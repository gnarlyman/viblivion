// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysResetOnLoopCtlr.h).
#ifndef GAMEBRYO_NIPSYSRESETONLOOPCTLR_H
#define GAMEBRYO_NIPSYSRESETONLOOPCTLR_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"

// Type location src: OR PDB.
// CLASS NiPSysResetOnLoopCtlr. Name src: EXE
class NiPSysResetOnLoopCtlr : public NiTimeController
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPSysResetOnLoopCtlr() throw();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00754E40 XB1.2.1 0x82650718 PC1.2 0x0091A400 PC1.1 0x007A88C0 PC1.0 0x007A8980 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00754E30 XB1.2.1 ? PC1.2 0x0091A3F0 PC1.1 0x007A88B0 PC1.0 0x007A8970 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00754F20 XB1.2.1 0x82650800 PC1.2 0x0091A500 PC1.1 0x007A89C0 PC1.0 0x007A8A30 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00754EC0 XB1.2.1 0x82650870 PC1.2 0x0091A470 PC1.1 0x007A8930 PC1.0 0x007A89D0 XB1.0 ?.
    virtual void Update(NiTime fTime);
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x00753D30 XB1.2.1 ? PC1.2 0x0091A4D0 PC1.1 0x007A8990 PC1.0 F0x007A79F0 XB1.0 ?.
    virtual bool TargetIsRequiredType() const;
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00754E80 XB1.2.1 ? PC1.2 0x0091A440 PC1.1 0x007A8900 PC1.0 0x007A89C0 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00754F80 XB1.2.1 0x82650908 PC1.2 0x0091A560 PC1.1 0x007A8A20 PC1.0 0x007A8A90 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // FUNCTION PC1.2.1 F0x006E0470 XB1.2.1 ? PC1.2 F0x00919160 PC1.1 F0x007800A0 PC1.0 F0x00780260 XB1.0 ?.
    virtual ~NiPSysResetOnLoopCtlr() {}
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006D0540 XB1.2.1 ? PC1.2 F0x00919150 PC1.1 F0x007A8920 PC1.0 F0x0072A270 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00754E90 XB1.2.1 ? PC1.2 F0x0091A450 PC1.1 F0x0072A010 PC1.0 F0x0072A250 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00754EA0 XB1.2.1 ? PC1.2 F0x0097D400 PC1.1 F0x0072A020 PC1.0 F0x00780D70 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00754EB0 XB1.2.1 ? PC1.2 F0x0091A460 PC1.1 F0x007A8910 PC1.0 F0x0072A260 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);

protected:
    float m_fLastScaledTime;           // 3C. Name src: Gamebryo 1.2.2.6
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiPSysResetOnLoopCtlr* pkDest, NiCloningProcess& kCloning);
};

#endif
