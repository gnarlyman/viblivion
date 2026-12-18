// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifierFloatCtlr.h).
#ifndef GAMEBRYO_NIPSYSMODIFIERFLOATCTLR_H
#define GAMEBRYO_NIPSYSMODIFIERFLOATCTLR_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiSingleInterpController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifierCtlr.h"

class NiStream;

class NiInterpolator;

class NiCloningProcess;

class NiBlendInterpolator;

class NiObject;

// Type location src: OR PDB.
// CLASS NiPSysModifierFloatCtlr. Name src: EXE
class NiPSysModifierFloatCtlr : public NiPSysModifierCtlr
{
protected:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075F510 XB1.2.1 0x8265C090 PC1.2 0x00924AB0 PC1.1 0x00812200 PC1.0 0x00812150 XB1.0 ?.
    NiPSysModifierFloatCtlr() throw();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0075F500 XB1.2.1 ? PC1.2 0x00924AA0 PC1.1 0x008121F0 PC1.0 0x00812140 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075F5B0 XB1.2.1 0x8268C078 PC1.2 F0x00924B50 PC1.1 F0x00782FB0 PC1.0 0x008121D0 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075F6D0 XB1.2.1 0x8265C168 PC1.2 0x00924C90 PC1.1 0x00812380 PC1.0 0x008122D0 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006D2280 XB1.2.1 ? PC1.2 F0x00924B80 PC1.1 F0x00774690 PC1.0 F0x00774960 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E4100 XB1.2.1 ? PC1.2 F0x0097F5D0 PC1.1 F0x00812290 PC1.0 F0x007831A0 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0075F360 XB1.2.1 ? PC1.2 0x00924B90 PC1.1 F0x008122A0 PC1.0 F0x00811F90 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075F650 XB1.2.1 0x8265C270 PC1.2 0x00924C10 PC1.1 0x00812310 PC1.0 0x00812260 XB1.0 ?.
    virtual void Update(NiTime fTime);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075F530 XB1.2.1 0x8265C0D0 PC1.2 0x00924AD0 PC1.1 0x00812220 PC1.0 0x00812170 XB1.0 ?.
    virtual NiInterpolator* CreatePoseInterpolator(UInt16 usIndex = 0);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0075F5E0 XB1.2.1 0x8265C1F0 PC1.2 0x00924BA0 PC1.1 0x008122B0 PC1.0 0x00812200 XB1.0 ?.
    virtual void SynchronizePoseInterpolator(NiInterpolator* pkInterp,
        UInt16 usIndex = 0);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075F570 XB1.2.1 ? PC1.2 0x00924B10 PC1.1 0x00812250 PC1.0 0x008121A0 XB1.0 ?.
    virtual NiBlendInterpolator* CreateBlendInterpolator(UInt16 usIndex = 0,
        bool bManagerControlled = false, bool bAccumulateAnimations = false,
        float fWeightThreshold = 0.0f, UInt8 ucArraySize = 2) const;
protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006D0680 XB1.2.1 ? PC1.2 F0x0097F1C0 PC1.1 F0x0072E470 PC1.0 F0x00782C80 XB1.0 ?.
    virtual bool InterpolatorIsCorrectType(NiInterpolator* pkInterpolator,
        UInt16 usIndex) const;
public:
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0075F730 XB1.2.1 0x8265C348 PC1.2 0x00924CF0 PC1.1 0x00812400 PC1.0 0x00812350 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);

protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075F5A0 XB1.2.1 ? PC1.2 0x00924B40 PC1.1 F0x00812280 PC1.0 F0x00811F80 XB1.0 ?.
    void CopyMembers(NiPSysModifierFloatCtlr* dest,
        NiCloningProcess& cloning);
    virtual void GetTargetFloatValue(float& fValue) = 0;
    virtual void SetTargetFloatValue(float fValue) = 0;
};

#endif
