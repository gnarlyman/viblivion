// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysDragFieldModifier.h).
#ifndef GAMEBRYO_NIPSYSDRAGFIELDMODIFIER_H
#define GAMEBRYO_NIPSYSDRAGFIELDMODIFIER_H

#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysFieldModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"

// Type location src: OR PDB.
// CLASS NiPSysDragFieldModifier. Name src: EXE
class NiPSysDragFieldModifier : public NiPSysFieldModifier
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetDirection() const { return m_kDirection; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const bool GetUseDirection() const { return m_bUseDirection; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetDirection(const NiPoint3& v) { m_kDirection = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetUseDirection(bool v) { m_bUseDirection = v; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007590D0 XB1.2.1 0x82655950 PC1.2 0x0091E710 PC1.1 0x007AC800 PC1.0 0x007AC8B0 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x826558E8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    __declspec(nothrow) NiPSysDragFieldModifier();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00759020 XB1.2.1 0x82655998 PC1.2 0x0091E660 PC1.1 0x007AC770 PC1.0 0x007AC820 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007592B0 XB1.2.1 0x82655A50 PC1.2 0x0091E8F0 PC1.1 0x007AC9D0 PC1.0 0x007ACA80 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00759680 XB1.2.1 0x82656018 PC1.2 0x0091ECC0 PC1.1 0x007ACD60 PC1.0 0x007ACE10 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007596D0 XB1.2.1 0x82656098 PC1.2 0x0091ED10 PC1.1 0x007ACDB0 PC1.0 0x007ACE60 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00759330 XB1.2.1 0x82655C78 PC1.2 0x0091E970 PC1.1 0x007ACA50 PC1.0 0x007ACB00 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00759720 XB1.2.1 0x82656110 PC1.2 0x0091ED60 PC1.1 0x007ACE00 PC1.0 0x007ACEB0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name src: EXE. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00759370 XB1.2.1 0x82655D20 PC1.2 0x0091E9B0 PC1.1 0x007ACA90 PC1.0 0x007ACB40 XB1.0 ?.
    virtual void Update(NiTime fTime, NiPSysData* pkData);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 F0x00753800 XB1.2.1 ? PC1.2 F0x00919740 PC1.1 F0x007A73A0 PC1.0 F0x007A8D00 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x007533F0 XB1.2.1 ? PC1.2 F0x0091A5F0 PC1.1 F0x007AAB60 PC1.0 F0x007AFA40 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00753050 XB1.2.1 ? PC1.2 F0x008E6380 PC1.1 F0x007A8AB0 PC1.0 F0x0075F5C0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
protected:
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00759030 XB1.2.1 ? PC1.2 0x0091E670 PC1.1 0x007AC780 PC1.0 0x007AC830 XB1.0 ?.
    void UpdateNoAttenuationNoDirNoDist(NiTime fTime, NiPSysData* pkData);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00759120 XB1.2.1 0x82655AC8 PC1.2 0x0091E760 PC1.1 0x007AC850 PC1.0 0x007AC900 XB1.0 ?.
    void UpdateNoAttenuationNoDir(NiTime fTime, NiPSysData* pkData);

    bool m_bUseDirection;                // 30. Name src: Gamebryo 1.2.2.6
    NiPoint3 m_kDirection;               // 34. Name src: Gamebryo 1.2.2.6
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiPSysDragFieldModifier* dest, NiCloningProcess& cloning);
};

#endif
