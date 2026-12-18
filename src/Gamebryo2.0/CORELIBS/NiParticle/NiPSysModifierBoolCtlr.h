// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifierBoolCtlr.h).
#ifndef GAMEBRYO_NIPSYSMODIFIERBOOLCTLR_H
#define GAMEBRYO_NIPSYSMODIFIERBOOLCTLR_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiSingleInterpController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifierCtlr.h"

class NiStream;

class NiInterpolator;

class NiCloningProcess;

class NiBlendInterpolator;

class NiObject;

// Type location src: OR PDB.
// CLASS NiPSysModifierBoolCtlr. Name src: EXE
class NiPSysModifierBoolCtlr : public NiPSysModifierCtlr
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0075F5B0 XB1.2.1 ? PC1.2 0x00924B50 PC1.1 F0x00782FB0 PC1.0 F0x008121D0 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
protected:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075F2C0 XB1.2.1 0x8265BD68 PC1.2 0x00924870 PC1.1 0x00811FB0 PC1.0 0x00811F00 XB1.0 ?.
    NiPSysModifierBoolCtlr() throw();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0075F2B0 XB1.2.1 ? PC1.2 0x00924860 PC1.1 0x00811FA0 PC1.0 0x00811EF0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075F450 XB1.2.1 0x8265BE38 PC1.2 0x009249F0 PC1.1 0x00812120 PC1.0 0x00812070 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075F360 XB1.2.1 ? PC1.2 F0x00924B90 PC1.1 0x008122A0 PC1.0 0x00811F90 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075F3D0 XB1.2.1 0x8265BF40 PC1.2 0x00924970 PC1.1 0x008120B0 PC1.0 0x00812000 XB1.0 ?.
    virtual void Update(NiTime fTime);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075F2E0 XB1.2.1 0x8265BDA8 PC1.2 0x00924890 PC1.1 0x00811FD0 PC1.0 0x00811F20 XB1.0 ?.
    virtual NiInterpolator* CreatePoseInterpolator(UInt16 usIndex = 0);
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0075F370 XB1.2.1 0x8265BEC0 PC1.2 0x00924910 PC1.1 0x00812050 PC1.0 0x00811FA0 XB1.0 ?.
    virtual void SynchronizePoseInterpolator(NiInterpolator* pkInterp,
        UInt16 usIndex = 0);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075F320 XB1.2.1 0x82695188 PC1.2 0x009248D0 PC1.1 0x00812000 PC1.0 0x00811F50 XB1.0 ?.
    virtual NiBlendInterpolator* CreateBlendInterpolator(UInt16 usIndex = 0,
        bool bManagerControlled = false, bool bAccumulateAnimations = false,
        float fWeightThreshold = 0.0f, UInt8 ucArraySize = 2) const;
protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075F350 XB1.2.1 ? PC1.2 0x00924900 PC1.1 F0x007DDB70 PC1.0 F0x007DDB40 XB1.0 ?.
    virtual bool InterpolatorIsCorrectType(NiInterpolator* pkInterpolator,
        UInt16 usIndex) const;
public:
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // FUNCTION PC1.2.1 F0x0075E700 XB1.2.1 ? PC1.2 F0x00923CB0 PC1.1 F0x007B4AC0 PC1.0 F0x007B4BE0 XB1.0 ?.
    virtual ~NiPSysModifierBoolCtlr();

protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0075F5A0 XB1.2.1 0x8265BE20 PC1.2 F0x00924B40 PC1.1 0x00812280 PC1.0 0x00811F80 XB1.0 ?.
    void CopyMembers(NiPSysModifierBoolCtlr* dest,
        NiCloningProcess& cloning);
    virtual void GetTargetBoolValue(bool& bValue) = 0;
    virtual void SetTargetBoolValue(bool bValue) = 0;
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006D2280 XB1.2.1 ? PC1.2 F0x00924B80 PC1.1 F0x00774690 PC1.0 F0x00774960 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E4100 XB1.2.1 ? PC1.2 F0x0097F5D0 PC1.1 0x00812290 PC1.0 F0x007831A0 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
};

#endif
