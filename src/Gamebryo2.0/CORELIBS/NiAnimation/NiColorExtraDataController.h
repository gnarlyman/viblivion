// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiColorExtraDataController.h).
#ifndef GAMEBRYO_NICOLOREXTRADATACONTROLLER_H
#define GAMEBRYO_NICOLOREXTRADATACONTROLLER_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiExtraDataController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiSingleInterpController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"

class NiBlendInterpolator;

class NiStream;

class NiInterpolator;

class NiCloningProcess;

class NiObject;

// Type location src: OR PDB.
// CLASS NiColorExtraDataController. Name src: EXE
class NiColorExtraDataController : public NiExtraDataController
{
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColorExtraDataController() {}
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E4090 XB1.2.1 0x8268CDE8 PC1.2 0x00980070 PC1.1 0x00784000 PC1.0 0x007842D0 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E3FF0 XB1.2.1 ? PC1.2 0x0097FFD0 PC1.1 0x00783F70 PC1.0 0x00784240 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E42F0 XB1.2.1 0x8268CED8 PC1.2 0x00980280 PC1.1 0x00784240 PC1.0 0x007844D0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E4370 XB1.2.1 0x8268CF38 PC1.2 0x00980300 PC1.1 0x007842C0 PC1.0 0x00784550 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E40F0 XB1.2.1 0x8268CE50 PC1.2 0x0097ECC0 PC1.1 F0x007825C0 PC1.0 0x00782800 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E4100 XB1.2.1 0x8268CE58 PC1.2 0x0097F5D0 PC1.1 F0x00812290 PC1.0 0x007831A0 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E4110 XB1.2.1 0x8268BF50 PC1.2 0x0097F5E0 PC1.1 0x00784050 PC1.0 0x007831B0 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006E4410 XB1.2.1 0x8268D140 PC1.2 0x009803A0 PC1.1 0x00784380 PC1.0 0x00784610 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E4080 XB1.2.1 ? PC1.2 0x00980060 PC1.1 0x00783FF0 PC1.0 0x007842C0 XB1.0 ?.
    virtual bool InterpolatorIsCorrectType(NiInterpolator* pkInterpolator,
        UInt16 usIndex) const;
public:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiColorExtraData::IsKindOf; +&; +::ms_RTTI).
    // FUNCTION PC1.2.1 0x006E4240 XB1.2.1 0x8268D050 PC1.2 0x009801D0 PC1.1 0x00784190 PC1.0 0x00784420 XB1.0 ?.
    virtual void Update(NiTime fTime);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E4140 XB1.2.1 0x8268CE70 PC1.2 0x009800D0 PC1.1 0x00784090 PC1.0 0x00784320 XB1.0 ?.
    virtual NiInterpolator* CreatePoseInterpolator(UInt16 usIndex = 0);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E41D0 XB1.2.1 0x8268CFD8 PC1.2 0x00980160 PC1.1 0x00784120 PC1.0 0x007843B0 XB1.0 ?.
    virtual void SynchronizePoseInterpolator(NiInterpolator* pkInterp,
        UInt16 usIndex = 0);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E4000 XB1.2.1 0x8268CD80 PC1.2 0x0097FFE0 PC1.1 0x00783F80 PC1.0 0x00784250 XB1.0 ?.
    virtual NiBlendInterpolator* CreateBlendInterpolator(UInt16 usIndex = 0,
        bool bManagerControlled = false, bool bAccumulateAnimations = false,
        float fWeightThreshold = 0.0f, UInt8 ucArraySize = 2) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0075F5B0 XB1.2.1 ? PC1.2 F0x00924B50 PC1.1 F0x00782FB0 PC1.0 F0x008121D0 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);

protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiColorExtraDataController* destination,
        NiCloningProcess& cloning);
};

#endif
