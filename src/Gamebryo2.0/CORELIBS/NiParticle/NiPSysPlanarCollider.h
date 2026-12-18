// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysPlanarCollider.h).
#ifndef GAMEBRYO_NIPSYSPLANARCOLLIDER_H
#define GAMEBRYO_NIPSYSPLANARCOLLIDER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPlane.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysCollider.h"

class NiCloningProcess;

class NiObject;

class NiStream;

class NiAVObject;

class NiPSysData;

// Type location src: OR PDB.
// CLASS NiPSysPlanarCollider. Name src: EXE
class NiPSysPlanarCollider : public NiPSysCollider
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiAVObject* GetColliderObj() const { return m_pkColliderObj; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetHeight() const { return m_fHeight; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetWidth() const { return m_fWidth; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetXAxis() const { return m_kXAxis; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetYAxis() const { return m_kYAxis; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetHeight(float v) { m_fHeight = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetWidth(float v) { m_fWidth = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetXAxis(const NiPoint3& v) { m_kXAxis = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetYAxis(const NiPoint3& v) { m_kYAxis = v; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007563E0 XB1.2.1 0x82651EE0 PC1.2 0x0091B9F0 PC1.1 0x007A9C10 PC1.0 0x007A9D60 XB1.0 ?.
    static NiObject* CreateObject();
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007561F0 XB1.2.1 0x82651D18 PC1.2 0x0091B800 PC1.1 0x007A9A60 PC1.0 0x007A9BB0 XB1.0 ?.
    __declspec(nothrow) NiPSysPlanarCollider(float bounce = 1.0f, bool spawnOnCollide = false,
        bool dieOnCollide = false, NiPSysSpawnModifier* spawnModifier = 0,
        NiAVObject* colliderObject = 0, float width = 1.0f,
        float height = 1.0f, NiPoint3 xAxis = NiPoint3::UNIT_X,
        NiPoint3 yAxis = NiPoint3::UNIT_Y);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007562C0 XB1.2.1 ? PC1.2 0x0091B8D0 PC1.1 0x007A9B30 PC1.0 0x007A9C80 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00756320 XB1.2.1 0x82651E40 PC1.2 0x0091B930 PC1.1 0x007A9B40 PC1.0 0x007A9C90 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00756460 XB1.2.1 0x82651AE8 PC1.2 0x0091BA70 PC1.1 0x007A9C90 PC1.0 0x007A9DE0 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x00755EC0 XB1.2.1 ? PC1.2 0x0091B4C0 PC1.1 F0x007A8380 PC1.0 0x007A9820 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00754950 XB1.2.1 0x8264FD18 PC1.2 0x0091B4E0 PC1.1 F0x007A83A0 PC1.0 0x007A9840 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007564E0 XB1.2.1 0x82651B78 PC1.2 0x0091BAF0 PC1.1 0x007A9D00 PC1.0 0x007A9E50 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00756160 XB1.2.1 0x82651C18 PC1.2 0x0091B770 PC1.1 0x007A99D0 PC1.0 0x007A9B20 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00756560 XB1.2.1 0x82651F78 PC1.2 0x0091BB70 PC1.1 0x007A9D80 PC1.0 0x007A9ED0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00754AC0 XB1.2.1 0x826500D0 PC1.2 F0x0091A080 PC1.1 F0x007A8540 PC1.0 0x007A9AC0 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+kDisplacementFromCenter;).
    // FUNCTION PC1.2.1 0x00755790 XB1.2.1 0x826512A0 PC1.2 0x0091AD90 PC1.1 0x007A91C0 PC1.0 0x007A9280 XB1.0 ?.
    virtual NiPSysCollider* Resolve(NiTime fInitialTime, NiTime& fCollisionTime,
        NiPSysData* pkData, UInt16 usCurParticle);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00755D90 XB1.2.1 0x826516B8 PC1.2 0x0091B390 PC1.1 0x007A9660 PC1.0 0x007A9720 XB1.0 ?.
    virtual void Update(NiTime fTime, NiPSysData* pkData, UInt16 usCurParticle);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00755EE0 XB1.2.1 0x82651788 PC1.2 0x0091B4F0 PC1.1 0x007A9760 PC1.0 0x007A9850 XB1.0 ?.
    virtual void SetResolveConstants();

protected:
    // Name src: inferred. Args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82651218 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void CopyMembers(NiPSysPlanarCollider* dest,
        NiCloningProcess& cloning);

    NiAVObject* m_pkColliderObj;        // 2C. Name src: Gamebryo 1.2.2.6
    float m_fWidth;                     // 30. Name src: Gamebryo 1.2.2.6
    float m_fHeight;                    // 34. Name src: Gamebryo 1.2.2.6
    NiPoint3 m_kXAxis;                  // 38. Name src: Gamebryo 1.2.2.6
    NiPoint3 m_kYAxis;                  // 44. Name src: Gamebryo 1.2.2.6
    float m_fHalfSqScaledWidth;         // 50. Name src: Gamebryo 1.2.2.6
    float m_fHalfSqScaledHeight;        // 54. Name src: Gamebryo 1.2.2.6
    NiPlane m_kPlane;                   // 58. Name src: Gamebryo 1.2.2.6
    NiPoint3 m_kPosition;               // 68. Name src: Gamebryo 1.2.2.6
    NiMatrix3 m_kRotation;              // 74. Name src: Gamebryo 1.2.2.6
    NiTransform m_kLastColliderTransform; // 98. Name src: Gamebryo 1.2.2.6
    NiTransform m_kLastPSysTransform;   // CC. Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetColliderObj(NiAVObject* pkColliderObj);
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysPlanarCollider::SetColliderObj(NiAVObject* pkColliderObj)
{
    m_pkColliderObj = pkColliderObj;
}

#endif
