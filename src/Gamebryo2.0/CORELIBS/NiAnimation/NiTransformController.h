// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiTransformController.h).
#ifndef GAMEBRYO_NITRANSFORMCONTROLLER_H
#define GAMEBRYO_NITRANSFORMCONTROLLER_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiSingleInterpController.h"

// Type location src: OR PDB.
// CLASS NiTransformController. Name src: EXE
class NiTransformController : public NiSingleInterpController
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006C3F00 XB1.2.1 0x8266FC98 PC1.2 0x0095F020 PC1.1 0x006FF8A0 PC1.0 0x006FFAD0 XB1.0 ?.
    static NiObject* CreateObject();
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006C3E50 XB1.2.1 0x8266F8B0 PC1.2 0x0095EF70 PC1.1 0x006FF7D0 PC1.0 0x006FFA10 XB1.0 ?.
    NiTransformController();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006C3E70 XB1.2.1 0x8266F8F0 PC1.2 0x0095EF90 PC1.1 0x006FF7F0 PC1.0 0x006FFA30 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006C3E80 XB1.2.1 0x8266FC38 PC1.2 0x0095EFA0 PC1.1 0x006FF820 PC1.0 0x006FFA50 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006C3650 XB1.2.1 0x8266F350 PC1.2 0x0095E8A0 PC1.1 0x006FF040 PC1.0 0x006FF1E0 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006C3DB0 XB1.2.1 0x8266F398 PC1.2 0x0095EED0 PC1.1 0x006FF710 PC1.0 0x006FF950 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006C3690 XB1.2.1 0x8266F260 PC1.2 0x0095E8E0 PC1.1 0x006FF070 PC1.0 0x006FF230 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006C3F60 XB1.2.1 0x8266FD00 PC1.2 0x0095F080 PC1.1 0x006FF8F0 PC1.0 0x006FFB20 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006C3C40 XB1.2.1 0x8266FA68 PC1.2 0x0095ED90 PC1.1 0x006FF5D0 PC1.0 0x006FF7E0 XB1.0 ?.
    virtual void Update(NiTime fTime);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsTransformController() const { return true; }
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006C3570 XB1.2.1 0x8266F290 PC1.2 0x0095E7B0 PC1.1 0x006FEF60 PC1.0 0x006FF110 XB1.0 ?.
    virtual NiInterpolator* CreatePoseInterpolator(UInt16 usIndex = 0);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006C3AC0 XB1.2.1 0x8266F900 PC1.2 0x0095EC10 PC1.1 0x006FF460 PC1.0 0x006FF670 XB1.0 ?.
    virtual void SynchronizePoseInterpolator(NiInterpolator* pkInterp,
        UInt16 usIndex = 0);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006C3B70 XB1.2.1 0x8266F9D0 PC1.2 0x0095ECC0 PC1.1 0x006FF520 PC1.0 0x006FF730 XB1.0 ?.
    virtual NiBlendInterpolator* CreateBlendInterpolator(UInt16 usIndex = 0,
        bool bManagerControlled = false, bool bAccumulateAnimations = false,
        float fWeightThreshold = 0.0f, UInt8 ucArraySize = 2) const;
protected:
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x006CFE50 XB1.2.1 ? PC1.2 0x0095E890 PC1.1 0x006FF030 PC1.0 F0x007298E0 XB1.0 ?.
    virtual bool InterpolatorIsCorrectType(NiInterpolator* pkInterpolator,
        UInt16 usIndex) const;
public:
    // FUNCTION PC1.2.1 F0x006C3A40 XB1.2.1 ? PC1.2 F0x006A7010 PC1.1 F0x006FF3F0 PC1.0 F0x006FF600 XB1.0 ?.
    virtual ~NiTransformController();

protected:
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006C3D80 XB1.2.1 ? PC1.2 F0x00970BA0 PC1.1 0x007746C0 PC1.0 0x006FF920 XB1.0 ?.
    virtual bool InterpTargetIsCorrectType(NiObjectNET* pkTarget) const;
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006C3680 XB1.2.1 ? PC1.2 F0x00924B80 PC1.1 F0x007BBC80 PC1.0 0x006FF210 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiTransformController* dest,
        NiCloningProcess& cloning);
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EC5B0 XB1.2.1 ? PC1.2 F0x0097CC60 PC1.1 F0x007DE150 PC1.0 F0x006FF220 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
};

#endif
