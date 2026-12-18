// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiLightColorController.h).
#ifndef GAMEBRYO_NILIGHTCOLORCONTROLLER_H
#define GAMEBRYO_NILIGHTCOLORCONTROLLER_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPoint3InterpController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPosData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiSingleInterpController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFlags.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"

class NiObjectNET;

class NiCloningProcess;

class NiStream;

class NiPoint3;

class NiObject;

// Type location src: OR PDB.
// CLASS NiLightColorController. Name src: EXE
class NiLightColorController : public NiPoint3InterpController
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E0E20 XB1.2.1 0x82689708 PC1.2 0x0097D330 PC1.1 0x00780AF0 PC1.0 0x00780CB0 XB1.0 ?.
    static NiObject* CreateObject();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiLightColorController() : m_uFlags(0) {}
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E0CE0 XB1.2.1 ? PC1.2 0x0097D1F0 PC1.1 0x00780990 PC1.0 0x00780B50 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E0D90 XB1.2.1 0x82689698 PC1.2 0x0097D2A0 PC1.1 0x00780A70 PC1.0 0x00780C30 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E0CF0 XB1.2.1 0x82689778 PC1.2 0x0097D200 PC1.1 0x007809A0 PC1.0 0x00780B60 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiPosDataPtr -> NiPointer<NiPosData>).
    // FUNCTION PC1.2.1 0x006E0C00 XB1.2.1 0x82689540 PC1.2 0x0097D110 PC1.1 0x00780880 PC1.0 0x00780A40 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006DEE40 XB1.2.1 ? PC1.2 F0x0097B320 PC1.1 0x00780A10 PC1.0 0x00780BD0 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E0A20 XB1.2.1 0x82689298 PC1.2 0x0097CF60 PC1.1 0x00780600 PC1.0 0x007807F0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E0A00 XB1.2.1 0x82689270 PC1.2 0x0097CF20 PC1.1 0x007805E0 PC1.0 0x007807D0 XB1.0 ?.
    virtual const char* GetCtlrID();
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006E0EA0 XB1.2.1 0x82689818 PC1.2 0x0097D3B0 PC1.1 0x00780B60 PC1.0 0x00780D20 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (-NiDynamicCast; +*)NiLight::DynamicCast(&NiLight::ms_RTTI).
    // FUNCTION PC1.2.1 0x006E0A80 XB1.2.1 0x82689308 PC1.2 0x0097CF90 PC1.1 0x00780660 PC1.0 0x00780820 XB1.0 ?.
    virtual void Update(NiTime fTime);
protected:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E09A0 XB1.2.1 ? PC1.2 0x0097CEC0 PC1.1 0x00780590 PC1.0 0x00780780 XB1.0 ?.
    virtual void GetTargetPoint3Value(NiPoint3& kValue);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E0A50 XB1.2.1 ? PC1.2 F0x0097CC90 PC1.1 0x00780630 PC1.0 F0x00780560 XB1.0 ?.
    virtual bool InterpTargetIsCorrectType(NiObjectNET* pkTarget) const;
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00780980 PC1.0 0x00780B40 XB1.0 ? NiLightColorController::~NiLightColorController.
    virtual ~NiLightColorController() {}

    // NiSingleInterpController now owns +38..+3F.
    NiDeclareFlags(UInt16);
    enum { AMBIENT_MASK = 0x0001 };
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAmbient(bool bAmbient) { SetBit(bAmbient, AMBIENT_MASK); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetAmbient() const { return GetBit(AMBIENT_MASK); }
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006D6C20 XB1.2.1 ? PC1.2 0x0097CF40 PC1.1 F0x00776D10 PC1.0 F0x00776FA0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);  // 40
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiLightColorController* dest, NiCloningProcess& cloning);
public:
    enum
    {
        ISAMBIENT_MASK = 1,
    };
public:
    enum
    {
        MAX_POS = 6,
    };
};

#endif
