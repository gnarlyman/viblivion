// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiLightDimmerController.h).
#ifndef GAMEBRYO_NILIGHTDIMMERCONTROLLER_H
#define GAMEBRYO_NILIGHTDIMMERCONTROLLER_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatInterpController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiSingleInterpController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"

class NiCloningProcess;

class NiObject;

class NiStream;

// Type location src: OR PDB.
// CLASS NiLightDimmerController. Name src: EXE
class NiLightDimmerController : public NiFloatInterpController
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiLightDimmerController() {}
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E08F0 XB1.2.1 0x82689130 PC1.2 0x0097CE10 PC1.1 0x007804F0 PC1.0 0x007806E0 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E0830 XB1.2.1 0x82688F50 PC1.2 0x0097CD50 PC1.1 0x00780440 PC1.0 0x00780630 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006E0870 XB1.2.1 0x826890D0 PC1.2 0x0097CD90 PC1.1 0x00780470 PC1.0 0x00780660 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006E0760 XB1.2.1 0x82688EF0 PC1.2 0x0097CC50 PC1.1 0x00780360 PC1.0 0x00780520 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006E0780 XB1.2.1 0x82688F08 PC1.2 0x0097CC70 PC1.1 0x00780380 PC1.0 0x00780540 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006E0950 XB1.2.1 0x82689198 PC1.2 0x0097CE70 PC1.1 F0x00780540 PC1.0 F0x00780730 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006E07A0 XB1.2.1 0x82688F88 PC1.2 0x0097CCC0 PC1.1 0x007803A0 PC1.0 0x00780590 XB1.0 ?.
    virtual void Update(NiTime fTime);
protected:
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (m_pkTarget -> m_pTarget; m_pkTarget -> m_pTarget).
    // FUNCTION PC1.2.1 0x006E0740 XB1.2.1 0x82688F38 PC1.2 0x0097CC30 PC1.1 0x00780340 PC1.0 0x00780500 XB1.0 ?.
    virtual void GetTargetFloatValue(float& fValue);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006E0A50 XB1.2.1 ? PC1.2 0x0097CC90 PC1.1 F0x00780630 PC1.0 0x00780560 XB1.0 ?.
    virtual bool InterpTargetIsCorrectType(NiObjectNET* pkTarget) const;
public:
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x006D6C20 XB1.2.1 ? PC1.2 F0x0097CF40 PC1.1 F0x00776D10 PC1.0 F0x00776FA0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x006D4450 XB1.2.1 ? PC1.2 0x0097CC60 PC1.1 F0x007746A0 PC1.0 F0x00774970 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00780430 PC1.0 0x00780620 XB1.0 ? NiLightDimmerController::~NiLightDimmerController.
    virtual ~NiLightDimmerController() {}
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006E0770 XB1.2.1 ? PC1.2 F0x0097ECB0 PC1.1 0x00780370 PC1.0 0x00780530 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiLightDimmerController* pkDest, NiCloningProcess& kCloning);
};

#endif
