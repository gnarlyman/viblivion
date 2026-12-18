// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysRotationModifier.h).
#ifndef GAMEBRYO_NIPSYSROTATIONMODIFIER_H
#define GAMEBRYO_NIPSYSROTATIONMODIFIER_H

#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"

// Type location src: OR PDB.
// CLASS NiPSysRotationModifier. Name src: EXE
class NiPSysRotationModifier : public NiPSysModifier
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetInitialAxis() const { return m_kInitialAxis; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetRandomInitialAxis() const { return m_bRandomInitialAxis; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetInitialAxis(const NiPoint3& v) { m_kInitialAxis = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRandomInitialAxis(bool v) { m_bRandomInitialAxis = v; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074E1C0 XB1.2.1 0x826429E8 PC1.2 0x009136A0 PC1.1 0x007635D0 PC1.0 0x00763700 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x826428D8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    __declspec(nothrow) NiPSysRotationModifier();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0074DEA0 XB1.2.1 0x82642A30 PC1.2 0x00913380 PC1.1 0x007632F0 PC1.0 0x00763420 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074E230 XB1.2.1 0x82642C78 PC1.2 0x00913700 PC1.1 0x007635F0 PC1.0 0x00763730 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0074E390 XB1.2.1 0x82642E30 PC1.2 0x00913860 PC1.1 0x00763710 PC1.0 0x00763850 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0074E4A0 XB1.2.1 0x82642F78 PC1.2 0x00913970 PC1.1 0x00763810 PC1.0 0x00763950 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0074E310 XB1.2.1 0x82642D68 PC1.2 0x009137E0 PC1.1 0x00763690 PC1.0 0x007637D0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0074E590 XB1.2.1 0x82643098 PC1.2 0x00913A60 PC1.1 0x00763900 PC1.0 0x00763A40 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0074E2B0 XB1.2.1 0x82642CC8 PC1.2 0x00913780 PC1.1 0x00763640 PC1.0 0x00763780 XB1.0 ?.
    virtual void PostLinkObject(NiStream& kStream);
    // Name src: EXE. Args src: OR PDB. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x0074DEB0 XB1.2.1 0x82642A40 PC1.2 0x00913390 PC1.1 0x00763350 PC1.0 0x00763480 XB1.0 ?.
    virtual void Update(NiTime fTime, NiPSysData* pkData);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x0074DFA0 XB1.2.1 0x82642B28 PC1.2 0x00913480 PC1.1 0x00763420 PC1.0 0x00763550 XB1.0 ?.
    virtual void Initialize(NiPSysData* pkData, UInt16 usNewParticle);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074E220 XB1.2.1 ? PC1.2 F0x0091ACC0 PC1.1 F0x00770810 PC1.0 0x00763720 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EC2C0 XB1.2.1 ? PC1.2 F0x0091C400 PC1.1 F0x00770820 PC1.0 F0x007AF4B0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);

protected:
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0074E160 XB1.2.1 0x82642960 PC1.2 0x00913640 PC1.1 0x00763570 PC1.0 0x007636A0 XB1.0 ?.
    void CopyMembers(NiPSysRotationModifier* dest, NiCloningProcess& cloning);

    float m_fInitialRotSpeed;              // 18. Name src: Gamebryo 2.3.0.1
    float m_fInitialRotSpeedVar;           // 1C. Name src: Gamebryo 2.3.0.1
    float m_fInitialRotAngle;              // 20. Name src: Gamebryo 2.3.0.1
    float m_fInitialRotAngleVar;           // 24. Name src: Gamebryo 2.3.0.1
    NiPoint3 m_kInitialAxis;              // 28. Name src: Gamebryo 1.2.2.6
    bool m_bRandomInitialAxis;            // 34. Name src: Gamebryo 1.2.2.6
    bool m_bRandomRotSpeedSign;              // 35. Name src: Gamebryo 2.3.0.1
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetInitialRotAngle() const { return m_fInitialRotAngle; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetInitialRotAngle(float aInitialRotAngle) { m_fInitialRotAngle = aInitialRotAngle; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetInitialRotAngleVar() const { return m_fInitialRotAngleVar; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetInitialRotAngleVar(float aInitialRotAngleVar) { m_fInitialRotAngleVar = aInitialRotAngleVar; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetInitialRotSpeed() const { return m_fInitialRotSpeed; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetInitialRotSpeed(float aInitialRotSpeed) { m_fInitialRotSpeed = aInitialRotSpeed; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetInitialRotSpeedVar() const { return m_fInitialRotSpeedVar; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetInitialRotSpeedVar(float aInitialRotSpeedVar) { m_fInitialRotSpeedVar = aInitialRotSpeedVar; }

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetRandomRotSpeedSign() const;

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRandomRotSpeedSign(bool bRandomRotSpeedSign);
};

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiPSysRotationModifier::GetRandomRotSpeedSign() const
{
    return m_bRandomRotSpeedSign;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysRotationModifier::SetRandomRotSpeedSign(
    bool bRandomRotSpeedSign)
{
    m_bRandomRotSpeedSign = bRandomRotSpeedSign;
}

#endif
