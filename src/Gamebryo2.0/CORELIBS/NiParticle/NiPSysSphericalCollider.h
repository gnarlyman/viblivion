// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysSphericalCollider.h).
#ifndef GAMEBRYO_NIPSYSSPHERICALCOLLIDER_H
#define GAMEBRYO_NIPSYSSPHERICALCOLLIDER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysCollider.h"

class NiAVObject;

// Type location src: OR PDB.
// CLASS NiPSysSphericalCollider. Name src: EXE
class NiPSysSphericalCollider : public NiPSysCollider
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetRadius() const { return m_fRadius; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRadius(float fRadius) { if (fRadius >= 0.0f) { m_fRadius = fRadius; } }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00754C80 XB1.2.1 0x826505B8 PC1.2 0x0091A240 PC1.1 0x007A8710 PC1.0 0x007A87D0 XB1.0 ?.
    static NiObject* CreateObject();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00754B20 XB1.2.1 0x82650410 PC1.2 0x0091A0E0 PC1.1 0x007A85A0 PC1.0 0x007A8660 XB1.0 ?.
    __declspec(nothrow) NiPSysSphericalCollider(float fBounce = 1.0f,
        bool bSpawnOnCollide = false, bool bDieOnCollide = false,
        NiPSysSpawnModifier* pkSpawnModifier = 0,
        NiAVObject* pkColliderObj = 0, float fRadius = 1.0f);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00754C20 XB1.2.1 0x82650530 PC1.2 0x0091A1E0 PC1.1 0x007A8690 PC1.0 0x007A8750 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00754C30 XB1.2.1 0x82650540 PC1.2 0x0091A1F0 PC1.1 0x007A86C0 PC1.0 0x007A8780 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00754CB0 XB1.2.1 0x82650318 PC1.2 0x0091A270 PC1.1 0x007A8740 PC1.0 0x007A8800 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00755EC0 XB1.2.1 0x8264FCD0 PC1.2 F0x0091B4C0 PC1.1 0x007A8380 PC1.0 F0x007A9820 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00754950 XB1.2.1 ? PC1.2 F0x0091B4E0 PC1.1 0x007A83A0 PC1.0 F0x007A9840 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00754D00 XB1.2.1 0x82650398 PC1.2 0x0091A2C0 PC1.1 0x007A8790 PC1.0 0x007A8850 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00754960 XB1.2.1 0x8264FD20 PC1.2 0x00919F20 PC1.1 0x007A83B0 PC1.0 0x007A84D0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00754D50 XB1.2.1 0x82650618 PC1.2 0x0091A310 PC1.1 0x007A87D0 PC1.0 0x007A8890 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00754AC0 XB1.2.1 ? PC1.2 0x0091A080 PC1.1 0x007A8540 PC1.0 F0x007A9AC0 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x007562D0 XB1.2.1 ? PC1.2 F0x0091B8E0 PC1.1 F0x00811C70 PC1.0 F0x00811BC0 XB1.0 ?.
    virtual NiPSysCollider* Resolve(NiTime fInitialTime, NiTime& fCollisionTime,
        NiPSysData* pkData, UInt16 usCurParticle);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00754810 XB1.2.1 ? PC1.2 0x00919DE0 PC1.1 0x007A8290 PC1.0 0x007A83E0 XB1.0 ?.
    virtual void Update(NiTime fTime, NiPSysData* pkData, UInt16 usCurParticle);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007549C0 XB1.2.1 0x826501B8 PC1.2 0x00919F80 PC1.1 0x007A8440 PC1.0 0x007A8560 XB1.0 ?.
    virtual void SetResolveConstants();

protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiPSysSphericalCollider* dest,
        NiCloningProcess& cloning);

    NiAVObject* m_pkColliderObj;      // 2C. Name src: Gamebryo 1.2.2.6
    float m_fRadius;                     // 30. Name src: Gamebryo 1.2.2.6
    float m_fScaledRadius;               // 34. Name src: Gamebryo 1.2.2.6
    float m_fRadiusSq;              // 38. Name src: Gamebryo 1.2.2.6
    NiPoint3 m_kPosition;                // 3C. Name src: Gamebryo 1.2.2.6
    NiTransform m_kLastColliderTransform;// 48. Name src: Gamebryo 1.2.2.6
    NiTransform m_kLastPSysTransform;  // 7C. Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiAVObject* GetColliderObj() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetColliderObj(NiAVObject* pkColliderObj);
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiAVObject* NiPSysSphericalCollider::GetColliderObj() const
{
    return m_pkColliderObj;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysSphericalCollider::SetColliderObj(NiAVObject* pkColliderObj)
{
    m_pkColliderObj = pkColliderObj;
}

#endif
