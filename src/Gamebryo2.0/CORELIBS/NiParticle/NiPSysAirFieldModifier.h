// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysAirFieldModifier.h).
#ifndef GAMEBRYO_NIPSYSAIRFIELDMODIFIER_H
#define GAMEBRYO_NIPSYSAIRFIELDMODIFIER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysFieldModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"

class NiPSysData;

class NiStream;

class NiObject;

class NiCloningProcess;

// Type location src: OR PDB.
// CLASS NiPSysAirFieldModifier. Name src: EXE
class NiPSysAirFieldModifier : public NiPSysFieldModifier
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075C2D0 XB1.2.1 0x82658B68 PC1.2 0x00921970 PC1.1 0x007AF8C0 PC1.0 0x007AFA20 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075C250 XB1.2.1 0x82658AC0 PC1.2 0x009218F0 PC1.1 0x007AF840 PC1.0 0x007AF9A0 XB1.0 ?.
    __declspec(nothrow) NiPSysAirFieldModifier();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0075C2C0 XB1.2.1 0x82658AB0 PC1.2 0x00921960 PC1.1 0x007AF8B0 PC1.0 0x007AFA10 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075C7A0 XB1.2.1 0x82658FD8 PC1.2 0x00921E40 PC1.1 0x007AFD10 PC1.0 0x007AFE80 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075CE30 XB1.2.1 0x826595E8 PC1.2 0x009224D0 PC1.1 0x007B02C0 PC1.0 0x007B0430 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x007533F0 XB1.2.1 0x826530B0 PC1.2 F0x0091A5F0 PC1.1 F0x007AAB60 PC1.0 0x007AFA40 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075CF40 XB1.2.1 0x82659740 PC1.2 0x009225E0 PC1.1 0x007B03D0 PC1.0 0x007B0540 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075C7E0 XB1.2.1 0x82659038 PC1.2 0x00921E80 PC1.1 0x007AFD50 PC1.0 0x007AFEC0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0075D050 XB1.2.1 0x82659868 PC1.2 0x009226F0 PC1.1 0x007B04D0 PC1.0 0x007B0640 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name src: EXE. Args src: OR PDB. Body src: Gamebryo 1.2.2.6 (+bool bUseMaxDistance=m_bUseMaxDistance;; m_bUseMaxDistance -> bUseMaxDistance; m_bUseMaxDistance -> bUseMaxDistance).
    // FUNCTION PC1.2.1 0x0075C810 XB1.2.1 0x826590D0 PC1.2 0x00921EB0 PC1.1 0x007AFD80 PC1.0 0x007AFEF0 XB1.0 ?.
    virtual void Update(NiTime fTime, NiPSysData* pkData);
    // FUNCTION PC1.2.1 F0x00752C20 XB1.2.1 ? PC1.2 F0x00918240 PC1.1 F0x007A6AF0 PC1.0 F0x007A6C40 XB1.0 ?.
    virtual ~NiPSysAirFieldModifier();
    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 F0x00753800 XB1.2.1 ? PC1.2 F0x00919740 PC1.1 F0x007A73A0 PC1.0 F0x007A8D00 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00753050 XB1.2.1 ? PC1.2 F0x008E6380 PC1.1 F0x007A8AB0 PC1.0 F0x0075F5C0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);

protected:
    static const NiPoint3 m_ckUninitializePosition;
public:
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0075C1C0 XB1.2.1 0x82658998 PC1.2 0x00921860 PC1.1 0x007AF7B0 PC1.0 0x007AF910 XB1.0 ?.
    void SetDirection(const NiPoint3& kDirection);
protected:
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075C2F0 XB1.2.1 0x82658BB0 PC1.2 0x00921990 PC1.1 0x007AF8E0 PC1.0 0x007AFA50 XB1.0 ?.
    void UpdateNoAttenuationNoInheritNoSpread(NiTime fTime, NiPSysData* pkData);
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075C590 XB1.2.1 0x82658E00 PC1.2 0x00921C30 PC1.1 0x007AFB30 PC1.0 0x007AFCA0 XB1.0 ?.
    void UpdateNoAttenuationNoInheritNoSpreadNoMaxDistance(NiTime fTime, NiPSysData* pkData);

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetLastFieldPosition() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetLastFieldPosition(const NiPoint3& v);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetDirection() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetAirFriction() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAirFriction(float fAirFriction);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetInheritVelocity() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetInheritVelocity(float fInherit);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetInheritRotation() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetInheritRotation(bool v);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetComponentOnly() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetComponentOnly(bool v);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetEnableSpread() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetEnableSpread(bool v);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetSpread() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSpread(float fSpread);
protected:
    NiPoint3 m_kLastFieldPosition;       // 30. Name src: Gamebryo 1.2.2.6
    NiTime m_fLastUpdateTime;            // 3C. Name src: Gamebryo 1.2.2.6
    NiPoint3 m_kDirection;               // 40. Name src: Gamebryo 1.2.2.6
    NiPoint3 m_kUnitDirection;           // 4C. Name src: Gamebryo 1.2.2.6
    float m_fAirFriction;                // 58. Name src: Gamebryo 1.2.2.6
    float m_fInheritVelocity;            // 5C. Name src: Gamebryo 1.2.2.6
    bool m_bInheritRotation;             // 60. Name src: Gamebryo 1.2.2.6
    bool m_bComponentOnly;               // 61. Name src: Gamebryo 1.2.2.6
    bool m_bEnableSpread;                // 62. Name src: Gamebryo 1.2.2.6
    float m_fSpread;                     // 64. Name src: Gamebryo 1.2.2.6
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiPSysAirFieldModifier* dest, NiCloningProcess& cloning);

public:
    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ClearLastFieldPosition();
};

#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysAirFieldModifier.inl"

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysAirFieldModifier::ClearLastFieldPosition()
{
    m_kLastFieldPosition = m_ckUninitializePosition;
    m_fLastUpdateTime = FLT_MAX;
}

#endif
