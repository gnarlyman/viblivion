// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiVisController.h).
#ifndef GAMEBRYO_NIVISCONTROLLER_H
#define GAMEBRYO_NIVISCONTROLLER_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoolInterpController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatInterpController.h"

// Type location src: OR PDB.
// CLASS NiVisController. Name src: EXE
class NiVisController : public NiBoolInterpController
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D4620 XB1.2.1 0x8267B890 PC1.2 0x00970D80 PC1.1 0x007748D0 PC1.0 0x00774B60 XB1.0 ?.
    static NiObject* CreateObject();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiVisController() {}
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D4590 XB1.2.1 ? PC1.2 0x00970CF0 PC1.1 0x00774840 PC1.0 0x00774AD0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D45A0 XB1.2.1 0x8267B830 PC1.2 0x00970D00 PC1.1 0x00774850 PC1.0 0x00774AE0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006D2250 XB1.2.1 0x826771E0 PC1.2 0x00970B70 PC1.1 0x007436D0 PC1.0 0x00774930 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D44F0 XB1.2.1 0x8267B620 PC1.2 0x00970C50 PC1.1 0x00774770 PC1.0 0x00774A10 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D4470 XB1.2.1 0x8267B6E8 PC1.2 0x00970BD0 PC1.1 0x007746F0 PC1.0 0x00774990 XB1.0 ?.
    virtual void Update(NiTime fTime);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006D4680 XB1.2.1 0x8267B8F8 PC1.2 0x00970DE0 PC1.1 0x00774920 PC1.0 0x00774BB0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
protected:
    // Raw name retained pending recovery of the boolean-controller slot.
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D4430 XB1.2.1 ? PC1.2 0x00970B50 PC1.1 0x00774670 PC1.0 0x00774910 XB1.0 ?.
    void GetTargetBoolValue(bool& bValue);
public:
    // FUNCTION PC1.2.1 F0x006C3A40 XB1.2.1 ? PC1.2 F0x006A7010 PC1.1 F0x006FF3F0 PC1.0 F0x006FF600 XB1.0 ?.
    virtual ~NiVisController();
protected:
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x006C3D80 XB1.2.1 ? PC1.2 0x00970BA0 PC1.1 F0x007746C0 PC1.0 F0x006FF920 XB1.0 ?.
    virtual bool InterpTargetIsCorrectType(NiObjectNET* pkTarget) const;
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006D2280 XB1.2.1 ? PC1.2 F0x00924B80 PC1.1 F0x00774690 PC1.0 F0x00774960 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006D4450 XB1.2.1 ? PC1.2 F0x0097CC60 PC1.1 F0x007746A0 PC1.0 F0x00774970 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006D4460 XB1.2.1 ? PC1.2 F0x0096CF10 PC1.1 F0x007746B0 PC1.0 F0x00774980 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiVisController* pkDest, NiCloningProcess& kCloning);
};

#endif
