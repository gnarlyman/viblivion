// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysGravityFieldModifier.h).
#ifndef GAMEBRYO_NIPSYSGRAVITYFIELDMODIFIER_H
#define GAMEBRYO_NIPSYSGRAVITYFIELDMODIFIER_H

#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysFieldModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"

// Type location src: OR PDB.
// CLASS NiPSysGravityFieldModifier. Name src: EXE
class NiPSysGravityFieldModifier : public NiPSysFieldModifier
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetDirection() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00757330 XB1.2.1 ? PC1.2 0x0091C940 PC1.1 0x007AAAF0 PC1.0 0x007AAC10 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007572B0 XB1.2.1 0x826531C0 PC1.2 0x0091C8C0 PC1.1 0x007AAA70 PC1.0 0x007AAB90 XB1.0 ?.
    __declspec(nothrow) NiPSysGravityFieldModifier();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00757320 XB1.2.1 ? PC1.2 0x0091C930 PC1.1 0x007AAAE0 PC1.0 0x007AAC00 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00757520 XB1.2.1 ? PC1.2 0x0091CB10 PC1.1 0x007AACB0 PC1.0 0x007AADC0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00757350 XB1.2.1 0x82653280 PC1.2 0x0091C960 PC1.1 0x007AAB10 PC1.0 0x007AAC30 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007573A0 XB1.2.1 0x826530B8 PC1.2 0x0091C9B0 PC1.1 0x007AAB70 PC1.0 0x007AAC80 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00753860 XB1.2.1 0x826534C8 PC1.2 0x0091CB70 PC1.1 0x007AAD20 PC1.0 F0x007A74F0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00757850 XB1.2.1 0x82653810 PC1.2 0x0091CE70 PC1.1 0x007AB000 PC1.0 0x007AB0E0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name src: EXE. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00757580 XB1.2.1 0x82653560 PC1.2 0x0091CBA0 PC1.1 0x007AAD50 PC1.0 0x007AAE30 XB1.0 ?.
    virtual void Update(NiTime fTime, NiPSysData* pkData);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 F0x00753800 XB1.2.1 ? PC1.2 F0x00919740 PC1.1 F0x007A73A0 PC1.0 F0x007A8D00 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x007533F0 XB1.2.1 ? PC1.2 F0x0091A5F0 PC1.1 0x007AAB60 PC1.0 F0x007AFA40 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00753050 XB1.2.1 ? PC1.2 F0x008E6380 PC1.1 F0x007A8AB0 PC1.0 F0x0075F5C0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
protected:
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007573E0 XB1.2.1 0x826532C0 PC1.2 0x0091C9D0 PC1.1 0x007AAB90 PC1.0 0x007AACA0 XB1.0 ?.
    void UpdateNoAttenuationNoDist(NiTime fTime, NiPSysData* pkData);
public:
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetDirection(const NiPoint3& kDirection);

protected:
    NiPoint3 m_kDirection;               // 30. Name src: Gamebryo 1.2.2.6
    NiPoint3 m_kUnitDirection;           // 3C. Name src: Gamebryo 1.2.2.6
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiPSysGravityFieldModifier* dest, NiCloningProcess& cloning);
};

#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysGravityFieldModifier.inl"

#endif
