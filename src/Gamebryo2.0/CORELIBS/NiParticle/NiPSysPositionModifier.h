// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysPositionModifier.h).
#ifndef GAMEBRYO_NIPSYSPOSITIONMODIFIER_H
#define GAMEBRYO_NIPSYSPOSITIONMODIFIER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"

class NiPSysData;

class NiStream;

class NiObject;

class NiCloningProcess;

// Type location src: OR PDB.
// CLASS NiPSysPositionModifier. Name src: EXE
class NiPSysPositionModifier : public NiPSysModifier
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00755690 XB1.2.1 0x82650FD8 PC1.2 0x0091AC80 PC1.1 0x007A90C0 PC1.0 0x007A9180 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPSysPositionModifier() throw();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007555E0 XB1.2.1 0x82651058 PC1.2 0x0091ABD0 PC1.1 0x007A9030 PC1.0 0x007A90F0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007556F0 XB1.2.1 0x82651140 PC1.2 0x0091ACF0 PC1.1 0x007A9120 PC1.0 0x007A91E0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007556C0 XB1.2.1 0x82651040 PC1.2 0x0091ACB0 PC1.1 0x007A90F0 PC1.0 0x007A91B0 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007556D0 XB1.2.1 0x82651048 PC1.2 0x0091ACD0 PC1.1 0x007A9100 PC1.0 0x007A91C0 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007556E0 XB1.2.1 0x82651050 PC1.2 0x0091ACE0 PC1.1 0x007A9110 PC1.0 0x007A91D0 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007555F0 XB1.2.1 0x82651068 PC1.2 0x0091ABE0 PC1.1 0x007A9040 PC1.0 0x007A9100 XB1.0 ?.
    virtual void Update(NiTime fTime, NiPSysData* pkData);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00755740 XB1.2.1 0x826511A0 PC1.2 0x0091AD40 PC1.1 0x007A9170 PC1.0 0x007A9230 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // FUNCTION PC1.2.1 F0x00752C20 XB1.2.1 ? PC1.2 F0x00918240 PC1.1 F0x007A6AF0 PC1.0 F0x007A6C40 XB1.0 ?.
    virtual ~NiPSysPositionModifier();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0074E220 XB1.2.1 ? PC1.2 0x0091ACC0 PC1.1 F0x00770810 PC1.0 F0x00763720 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EC2C0 XB1.2.1 ? PC1.2 F0x0091C400 PC1.1 F0x00770820 PC1.0 F0x007AF4B0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiPSysPositionModifier* pkDest, NiCloningProcess& kCloning);
};

#endif
