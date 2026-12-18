// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysCollider.h).
#ifndef GAMEBRYO_NIPSYSCOLLIDER_H
#define GAMEBRYO_NIPSYSCOLLIDER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPlane.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"

class NiAVObject;
class NiPSysData;
class NiPSysSpawnModifier;
class NiPSysColliderManager;

// Type location src: OR PDB.
// CLASS NiPSysCollider. Name src: EXE
class NiPSysCollider : public NiObject
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetBounce() const { return m_fBounce; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetDieOnCollide() const { return m_bDieOnCollide; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPSysColliderManager* GetManager() const { return m_pkManager; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPSysCollider* GetNext() const { return m_spNext; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPSysSpawnModifier* GetSpawnModifier() const { return m_pkSpawnModifier; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetSpawnOnCollide() const { return m_bSpawnOnCollide; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBounce(float v) { m_fBounce = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetDieOnCollide(bool v) { m_bDieOnCollide = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSpawnOnCollide(bool v) { m_bSpawnOnCollide = v; }
protected:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075ECB0 XB1.2.1 0x8265B8C0 PC1.2 0x00924260 PC1.1 0x00811950 PC1.0 0x008118A0 XB1.0 ?.
    NiPSysCollider(float fBounce = 1.0f, bool bSpawnOnCollide = false,
        bool bDieOnCollide = false, NiPSysSpawnModifier* pkSpawnModifier = 0);
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0075ED10 XB1.2.1 0x8265B950 PC1.2 0x009242C0 PC1.1 0x008119B0 PC1.0 0x00811900 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075EFA0 XB1.2.1 0x8265B9B0 PC1.2 0x00924550 PC1.1 0x00811CA0 PC1.0 0x00811BF0 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075EE30 XB1.2.1 0x8265B678 PC1.2 0x009243E0 PC1.1 0x00811B00 PC1.0 0x00811A50 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075EEA0 XB1.2.1 0x8265B6E8 PC1.2 0x00924450 PC1.1 0x00811B70 PC1.0 0x00811AC0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075F050 XB1.2.1 0x8265BA88 PC1.2 0x00924600 PC1.1 0x00811D50 PC1.0 0x00811CA0 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075EED0 XB1.2.1 0x8265B758 PC1.2 0x00924480 PC1.1 0x00811BA0 PC1.0 0x00811AF0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0075F110 XB1.2.1 0x8265BB78 PC1.2 0x009246C0 PC1.1 0x00811E00 PC1.0 0x00811D50 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075EDA0 XB1.2.1 0x8265B5C0 PC1.2 0x00924350 PC1.1 0x00811A70 PC1.0 0x008119C0 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075ED20 XB1.2.1 0x8265B460 PC1.2 0x009242D0 PC1.1 0x008119C0 PC1.0 0x00811910 XB1.0 ?.
    virtual NiPSysCollider* Resolve(NiTime fInitialTime, NiTime& fCollisionTime,
        NiPSysData* pkData, UInt16 usCurParticle) = 0;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075EC40 XB1.2.1 0x8265B4A8 PC1.2 0x009241F0 PC1.1 0x008118E0 PC1.0 0x00811830 XB1.0 ?.
    virtual void Update(NiTime fTime, NiPSysData* pkData, UInt16 usCurParticle);
    virtual void SetResolveConstants() = 0;

protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075ED50 XB1.2.1 0x8265B558 PC1.2 0x00924300 PC1.1 0x008119F0 PC1.0 0x00811940 XB1.0 ?.
    void CopyMembers(NiPSysCollider* dest, NiCloningProcess& cloning);

    float m_fBounce;                    // 08. Name src: Gamebryo 1.2.2.6
    bool m_bSpawnOnCollide;             // 0C. Name src: Gamebryo 1.2.2.6
    bool m_bDieOnCollide;               // 0D. Name src: Gamebryo 1.2.2.6
    NiPSysSpawnModifier* m_pkSpawnModifier; // 10. Name src: Gamebryo 1.2.2.6
    NiPoint3 m_kCollisionPoint;          // 14. Name src: Gamebryo 1.2.2.6
    NiTime m_fCollisionTime;             // 20. Name src: Gamebryo 1.2.2.6
    NiPSysColliderManager* m_pkManager;  // 24. Name src: Gamebryo 1.2.2.6
    NiPointer<NiPSysCollider> m_spNext;  // 28. Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSpawnModifier(NiPSysSpawnModifier* pkSpawnModifier);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetNext(NiPSysCollider* pkNext);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetManager(NiPSysColliderManager* pkManager);
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysCollider::SetSpawnModifier(
    NiPSysSpawnModifier* pkSpawnModifier)
{
    m_pkSpawnModifier = pkSpawnModifier;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysCollider::SetNext(NiPSysCollider* pkNext)
{
    m_spNext = pkNext;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysCollider::SetManager(NiPSysColliderManager* pkManager)
{
    m_pkManager = pkManager;
}

#endif
