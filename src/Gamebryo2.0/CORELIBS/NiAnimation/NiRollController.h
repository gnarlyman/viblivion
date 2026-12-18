// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiRollController.h).
#ifndef GAMEBRYO_NIROLLCONTROLLER_H
#define GAMEBRYO_NIROLLCONTROLLER_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"

class NiStream;

class NiObject;

class NiCloningProcess;

// Type location src: OR PDB.
// CLASS NiRollController. Name src: EXE
class NiRollController : public NiFloatController
{
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiRollController() {}
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D9310 XB1.2.1 0x82680D20 PC1.2 0x009758E0 PC1.1 0x007795B0 PC1.0 0x00779850 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D91A0 XB1.2.1 ? PC1.2 0x00975750 PC1.1 0x00779430 PC1.0 0x007796A0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D9280 XB1.2.1 0x82680CB8 PC1.2 0x00975850 PC1.1 0x00779530 PC1.0 0x007797D0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D9120 XB1.2.1 0x82680B18 PC1.2 0x009756F0 PC1.1 0x007793B0 PC1.0 0x00779620 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D9130 XB1.2.1 0x82680B20 PC1.2 0x00975700 PC1.1 0x007793C0 PC1.0 0x00779630 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D9140 XB1.2.1 0x82680B28 PC1.2 0x00975710 PC1.1 0x007793D0 PC1.0 0x00779640 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D9150 XB1.2.1 0x82680B30 PC1.2 0x00975720 PC1.1 0x007793E0 PC1.0 0x00779650 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D9160 XB1.2.1 0x82680B38 PC1.2 0x00975730 PC1.1 0x007793F0 PC1.0 0x00779660 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006D9390 XB1.2.1 0x82680D90 PC1.2 0x00975960 PC1.1 0x00779630 PC1.0 0x007798D0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pStrings);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006D91B0 XB1.2.1 0x82680BD0 PC1.2 0x00975780 PC1.1 0x00779470 PC1.0 0x00779710 XB1.0 ?.
    virtual void Update(NiTime fTime);
    // FUNCTION PC1.2.1 F0x006EC810 XB1.2.1 ? PC1.2 F0x00987020 PC1.1 F0x007DDD80 PC1.0 F0x007DDD50 XB1.0 ?.
    virtual ~NiRollController();
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x008B8350 XB1.2.1 ? PC1.2 F0x0097C950 PC1.1 F0x00729940 PC1.0 0x007796E0 XB1.0 ?.
    virtual bool TargetIsRequiredType() const;

public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsTransformController() const;
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiRollController* pkDest, NiCloningProcess& kCloning);
};

#endif
