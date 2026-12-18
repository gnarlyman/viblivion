// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiTextureTransformController.h).
#ifndef GAMEBRYO_NITEXTURETRANSFORMCONTROLLER_H
#define GAMEBRYO_NITEXTURETRANSFORMCONTROLLER_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatInterpController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"

// Type location src: OR PDB.
// CLASS NiTextureTransformController. Name src: EXE
class NiTextureTransformController : public NiFloatInterpController
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTexturingProperty::Map* GetMap();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D7320 XB1.2.1 0x8267E8E8 PC1.2 0x009739C0 PC1.1 0x007774B0 PC1.0 0x00777740 XB1.0 ?.
    static NiObject* CreateObject();
    // Type location src: OR PDB.
    enum TransformMember
    {
        TT_TRANSLATE_U = 0,
        TT_TRANSLATE_V,
        TT_ROTATE,
        TT_SCALE_U,
        TT_SCALE_V
    };

    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTextureTransformController();
    // Args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D7120 XB1.2.1 ? PC1.2 0x009737C0 PC1.1 0x00777320 PC1.0 0x007775B0 XB1.0 ?.
    NiTextureTransformController(NiTexturingProperty* pkTarget,
        NiTexturingProperty::Map* pkMap, TransformMember eMember);
    // Name src: Gamebryo 1.2.2.6

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D6FD0 XB1.2.1 0x8267E490 PC1.2 0x00973670 PC1.1 0x007771B0 PC1.0 0x00777440 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D7290 XB1.2.1 0x8267E828 PC1.2 0x00973930 PC1.1 0x00777430 PC1.0 0x007776C0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D6FE0 XB1.2.1 0x8267E988 PC1.2 0x00973680 PC1.1 0x007771F0 PC1.0 0x00777480 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E3250 XB1.2.1 0x82677228 PC1.2 F0x0096CFA0 PC1.1 0x007770C0 PC1.0 0x00777350 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D7090 XB1.2.1 0x8267EA58 PC1.2 0x00973730 PC1.1 0x007772A0 PC1.0 0x00777530 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D6C40 XB1.2.1 0x8267E1D0 PC1.2 0x009732E0 PC1.1 0x00776D30 PC1.0 0x00776FC0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D6CE0 XB1.2.1 0x8267E4A0 PC1.2 0x00973380 PC1.1 0x00776DE0 PC1.0 0x00777070 XB1.0 ?.
    virtual void Update(NiTime fTime);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D6C00 XB1.2.1 0x8267E1B8 PC1.2 0x009732C0 PC1.1 0x00776CF0 PC1.0 0x00776F80 XB1.0 ?.
    virtual void SetTarget(NiObjectNET* pkTarget);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006D6B20 XB1.2.1 0x8267E338 PC1.2 0x009731E0 PC1.1 0x00776C10 PC1.0 0x00776EA0 XB1.0 ?.
    virtual const char* GetCtlrID();
protected:
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x006D1B90 XB1.2.1 ? PC1.2 F0x0096C850 PC1.1 0x007771C0 PC1.0 0x00777450 XB1.0 ?.
    virtual bool InterpTargetIsCorrectType(NiObjectNET* pkTarget) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D6EF0 XB1.2.1 0x8267E6E0 PC1.2 0x00973590 PC1.1 0x00776FE0 PC1.0 0x00777270 XB1.0 ?.
    virtual void GetTargetFloatValue(float& fValue);
public:
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006D7390 XB1.2.1 0x8267EAF8 PC1.2 0x00973A30 PC1.1 0x00777510 PC1.0 0x007777A0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00777180 PC1.0 0x00777410 XB1.0 ?.
    virtual ~NiTextureTransformController();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D6C20 XB1.2.1 ? PC1.2 F0x0097CF40 PC1.1 0x00776D10 PC1.0 0x00776FA0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);

protected:
    UInt32 m_uiLastIdx;              // 40. Name src: Gamebryo 1.2.2.6
    NiTexturingProperty::Map* m_pkMap; // 44. Name src: Gamebryo 1.2.2.6
    bool m_bShaderMap;               // 48. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiMapIndex;             // 4C. Name src: Gamebryo 1.2.2.6
    TransformMember m_eMember;       // 50. Name src: Gamebryo 1.2.2.6
    char* m_pcCtlrID;                // 54. Name src: Gamebryo 1.2.2.6

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D6C80 XB1.2.1 0x8267E400 PC1.2 0x00973320 PC1.1 0x00776D70 PC1.0 0x00777000 XB1.0 ?.
    bool SetInternalMap();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ResetCtlrID();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiTextureTransformController* dest,
        NiCloningProcess& cloning);

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAffectedMember(TransformMember eMember);
};

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTextureTransformController.inl"

#endif
