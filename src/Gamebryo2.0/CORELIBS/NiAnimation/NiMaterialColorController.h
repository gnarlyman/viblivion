// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiMaterialColorController.h).
#ifndef GAMEBRYO_NIMATERIALCOLORCONTROLLER_H
#define GAMEBRYO_NIMATERIALCOLORCONTROLLER_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPoint3InterpController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiSingleInterpController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFlags.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"

class NiObjectNET;

class NiCloningProcess;

class NiStream;

class NiPoint3;

class NiObject;

// Type location src: OR PDB.
// CLASS NiMaterialColorController. Name src: EXE
class NiMaterialColorController : public NiPoint3InterpController
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DEF40 XB1.2.1 0x826872E0 PC1.2 0x0097B420 PC1.1 0x0077EBD0 PC1.0 0x0077ED90 XB1.0 ?.
    static NiObject* CreateObject();
    // Type location src: OR PDB.
    enum Field { AMB, DIFF, SPEC, SELF_ILLUM };

    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiMaterialColorController() : m_uFlags(0) {}
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006DEDC0 XB1.2.1 ? PC1.2 0x0097B2A0 PC1.1 0x0077EAB0 PC1.0 0x0077EC70 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DEEB0 XB1.2.1 0x82687270 PC1.2 0x0097B390 PC1.1 0x0077EB50 PC1.0 0x0077ED10 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006DEDD0 XB1.2.1 0x82687350 PC1.2 0x0097B2B0 PC1.1 0x0077EAC0 PC1.0 0x0077EC80 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DED20 XB1.2.1 0x82686F18 PC1.2 0x0097B200 PC1.1 0x0077E9E0 PC1.0 0x0077EBA0 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006D6C20 XB1.2.1 0x82686DD8 PC1.2 F0x0097CF40 PC1.1 F0x00776D10 PC1.0 F0x00776FA0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DEE40 XB1.2.1 0x826873F0 PC1.2 0x0097B320 PC1.1 F0x00780A10 PC1.0 F0x00780BD0 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DEB40 XB1.2.1 0x82686FB8 PC1.2 0x0097AFF0 PC1.1 0x0077E820 PC1.0 0x0077E9E0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006DEFC0 XB1.2.1 0x82687450 PC1.2 0x0097B4A0 PC1.1 0x0077EC40 PC1.0 0x0077EE00 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DEB70 XB1.2.1 0x82687058 PC1.2 0x0097B050 PC1.1 0x0077E850 PC1.0 0x0077EA10 XB1.0 ?.
    virtual void Update(NiTime fTime);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DEB00 XB1.2.1 ? PC1.2 0x0097AFB0 PC1.1 0x0077E7E0 PC1.0 0x0077E9A0 XB1.0 ?.
    virtual const char* GetCtlrID();
protected:
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x006D2290 XB1.2.1 ? PC1.2 0x0097B020 PC1.1 0x00743700 PC1.0 F0x00743860 XB1.0 ?.
    virtual bool InterpTargetIsCorrectType(NiObjectNET* pkTarget) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DEA70 XB1.2.1 ? PC1.2 0x0097AF20 PC1.1 0x0077E750 PC1.0 0x0077E910 XB1.0 ?.
    virtual void GetTargetPoint3Value(NiPoint3& kValue);
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0077EAA0 PC1.0 0x0077EC60 XB1.0 ? NiMaterialColorController::~NiMaterialColorController.
    virtual ~NiMaterialColorController() {}

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Field GetType() const
    { return static_cast<Field>(GetField(7, 0)); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetType(Field type)
    { SetField(static_cast<UInt16>(type), 7, 0); }

    // NiSingleInterpController now owns +38..+3F.
    NiDeclareFlags(UInt16); // 40
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiMaterialColorController* dest, NiCloningProcess& cloning);
public:
    enum
    {
        FIELD_MASK = 7,
        FIELD_POS = 0,
    };
public:
    enum
    {
        MAX_POS = 8,
    };
};

#endif
