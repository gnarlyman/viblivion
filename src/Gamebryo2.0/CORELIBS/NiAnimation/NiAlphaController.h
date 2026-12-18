// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiAlphaController.h).
#ifndef GAMEBRYO_NIALPHACONTROLLER_H
#define GAMEBRYO_NIALPHACONTROLLER_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatInterpController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiSingleInterpController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"

class NiCloningProcess;

class NiObject;

class NiStream;

// Type location src: OR PDB.
// CLASS NiAlphaController. Name src: EXE
class NiAlphaController : public NiFloatInterpController
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D23D0 XB1.2.1 0x82677410 PC1.2 0x0096D0D0 PC1.1 0x00743900 PC1.0 0x00743A80 XB1.0 ?.
    static NiObject* CreateObject();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiAlphaController() {}
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D2340 XB1.2.1 0x826773A0 PC1.2 0x0096D040 PC1.1 0x00743870 PC1.0 0x007439D0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D2350 XB1.2.1 0x826773B0 PC1.2 0x0096D050 PC1.1 0x00743880 PC1.0 0x00743A00 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D2280 XB1.2.1 0x8265C148 PC1.2 F0x00924B80 PC1.1 0x00774690 PC1.0 0x00774960 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D4450 XB1.2.1 0x82688F00 PC1.2 F0x0097CC60 PC1.1 0x007746A0 PC1.0 0x00774970 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D4460 XB1.2.1 0x8267B600 PC1.2 0x0096CF10 PC1.1 0x007746B0 PC1.0 0x00774980 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
protected:
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D2290 XB1.2.1 ? PC1.2 F0x0097B020 PC1.1 F0x00743700 PC1.0 0x00743860 XB1.0 ?.
    virtual bool InterpTargetIsCorrectType(NiObjectNET* pkTarget) const;
public:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D22C0 XB1.2.1 0x826772C8 PC1.2 0x0096CF20 PC1.1 0x00743730 PC1.0 0x00743890 XB1.0 ?.
    virtual void Update(NiTime fTime);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006D2430 XB1.2.1 0x82677478 PC1.2 0x0096D130 PC1.1 0x00743950 PC1.0 0x00743AD0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D2240 XB1.2.1 0x826771D0 PC1.2 0x0096CF00 PC1.1 0x007436B0 PC1.0 0x00743840 XB1.0 ?.
    void GetTargetFloatValue(float& fValue);
public:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E3250 XB1.2.1 ? PC1.2 0x0096CFA0 PC1.1 F0x007770C0 PC1.0 F0x00777350 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D2250 XB1.2.1 ? PC1.2 F0x00970B70 PC1.1 F0x007436D0 PC1.0 F0x00774930 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiAlphaController* pkDest, NiCloningProcess& kCloning);
};

#endif
