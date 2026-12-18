// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiFloatExtraDataController.h).
#ifndef GAMEBRYO_NIFLOATEXTRADATACONTROLLER_H
#define GAMEBRYO_NIFLOATEXTRADATACONTROLLER_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiExtraDataController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiSingleInterpController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"

class NiInterpolator;

class NiCloningProcess;

class NiObject;

// Type location src: OR PDB.
// CLASS NiFloatExtraDataController. Name src: EXE
class NiFloatExtraDataController : public NiExtraDataController
{
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiFloatExtraDataController() {}
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E3010 XB1.2.1 0x8268BEE8 PC1.2 0x0097F570 PC1.1 0x00782F60 PC1.0 0x00783150 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E2F80 XB1.2.1 0x8268BF58 PC1.2 0x0097F560 PC1.1 0x00782EE0 PC1.0 0x007830D0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E31D0 XB1.2.1 0x8268C018 PC1.2 0x0097F750 PC1.1 0x00783120 PC1.0 0x00783330 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiFloatExtraData::IsKindOf; +&; +::ms_RTTI).
    // FUNCTION PC1.2.1 0x006E3150 XB1.2.1 0x8268C130 PC1.2 0x0097F6D0 PC1.1 0x007830B0 PC1.0 0x007832C0 XB1.0 ?.
    virtual void Update(NiTime fTime);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006E2F90 XB1.2.1 ? PC1.2 F0x0097F140 PC1.1 F0x00782EF0 PC1.0 F0x007830E0 XB1.0 ?.
    virtual NiBlendInterpolator* CreateBlendInterpolator(UInt16 usIndex = 0,
        bool bManagerControlled = false, bool bAccumulateAnimations = false,
        float fWeightThreshold = 0.0f, UInt8 ucArraySize = 2) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E3070 XB1.2.1 0x8268BFB8 PC1.2 0x0097F5F0 PC1.1 0x00782FE0 PC1.0 0x007831F0 XB1.0 ?.
    virtual NiInterpolator* CreatePoseInterpolator(UInt16 usIndex = 0);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E3100 XB1.2.1 0x8268C0C0 PC1.2 0x0097F680 PC1.1 0x00783050 PC1.0 0x00783260 XB1.0 ?.
    virtual void SynchronizePoseInterpolator(NiInterpolator* pkInterp,
        UInt16 usIndex = 0);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x006ECC80 XB1.2.1 0x8264D5B8 PC1.2 F0x0051C110 PC1.1 0x007B4860 PC1.0 F0x004A7AF0 XB1.0 ?.
    virtual const char* GetCtlrID();
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006E32F0 XB1.2.1 0x8268C200 PC1.2 0x0097F7D0 PC1.1 0x00783260 PC1.0 0x00783470 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // FUNCTION PC1.2.1 F0x006ECD50 XB1.2.1 ? PC1.2 F0x009875B0 PC1.1 F0x007DE380 PC1.0 0x007831E0 XB1.0 ?.
    virtual ~NiFloatExtraDataController();
protected:
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x006D0680 XB1.2.1 ? PC1.2 F0x0097F1C0 PC1.1 F0x0072E470 PC1.0 F0x00782C80 XB1.0 ?.
    virtual bool InterpolatorIsCorrectType(NiInterpolator* pkInterpolator, UInt16 usIndex) const;
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E4110 XB1.2.1 ? PC1.2 F0x0097F5E0 PC1.1 F0x00784050 PC1.0 F0x007831B0 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E3250 XB1.2.1 ? PC1.2 F0x0096CFA0 PC1.1 F0x007770C0 PC1.0 F0x00777350 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0075F5B0 XB1.2.1 ? PC1.2 F0x00924B50 PC1.1 0x00782FB0 PC1.0 F0x008121D0 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E40F0 XB1.2.1 ? PC1.2 F0x0097ECC0 PC1.1 F0x007825C0 PC1.0 F0x00782800 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E4100 XB1.2.1 ? PC1.2 F0x0097F5D0 PC1.1 F0x00812290 PC1.0 F0x007831A0 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);

protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiFloatExtraDataController* pkDest, NiCloningProcess& kCloning);
};

#endif
