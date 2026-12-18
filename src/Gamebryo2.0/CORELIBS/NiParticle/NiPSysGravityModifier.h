// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysGravityModifier.h).
#ifndef GAMEBRYO_NIPSYSGRAVITYMODIFIER_H
#define GAMEBRYO_NIPSYSGRAVITYMODIFIER_H

#ifdef GENERATED_SKELETONS_H
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#else
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"
#endif

class NiAVObject;
class NiPSysData;

// Type location src: OR PDB.
// CLASS NiPSysGravityModifier. Name src: EXE
class NiPSysGravityModifier : public NiPSysModifier
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00750BA0 XB1.2.1 0x8264A858 PC1.2 0x009161C0 PC1.1 0x0076B180 PC1.0 0x0076B480 XB1.0 ?.
    static NiObject* CreateObject();
    // Type location src: OR PDB.
    enum ForceType
    {
        FORCE_PLANAR,
        FORCE_SPHERICAL
    };

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00750B40 XB1.2.1 0x8264A8A0 PC1.2 0x00916160 PC1.1 0x0076B120 PC1.0 0x0076B420 XB1.0 ?.
    NiDeclareRTTI;
protected:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00750B50 XB1.2.1 0x8264A748 PC1.2 0x00916170 PC1.1 0x0076B130 PC1.0 0x0076B430 XB1.0 ?.
    __declspec(nothrow) NiPSysGravityModifier();
public:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00751800 XB1.2.1 0x8264A900 PC1.2 0x00916E20 PC1.1 0x0076BB70 PC1.0 0x0076BE50 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00751920 XB1.2.1 0x8264B388 PC1.2 0x00916F40 PC1.1 0x0076BC90 PC1.0 0x0076BF70 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x00753800 XB1.2.1 ? PC1.2 F0x00919740 PC1.1 F0x007A73A0 PC1.0 F0x007A8D00 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0075E870 XB1.2.1 ? PC1.2 F0x00923E20 PC1.1 F0x007AC120 PC1.0 F0x00811480 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00751A00 XB1.2.1 0x8264B490 PC1.2 0x00917020 PC1.1 0x0076BD60 PC1.0 0x0076C040 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00751870 XB1.2.1 0x8264B240 PC1.2 0x00916E90 PC1.1 0x0076BBE0 PC1.0 0x0076BEC0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00751AD0 XB1.2.1 0x8264B590 PC1.2 0x009170F0 PC1.1 0x0076BE20 PC1.0 0x0076C100 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name src: EXE. Args src: OR PDB. Locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00750BC0 XB1.2.1 0x8264A950 PC1.2 0x009161E0 PC1.1 0x0076B1C0 PC1.0 0x0076B4A0 XB1.0 ?.
    virtual void Update(NiTime fTime, NiPSysData* pkData);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EC2C0 XB1.2.1 ? PC1.2 F0x0091C400 PC1.1 F0x00770820 PC1.0 F0x007AF4B0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiAVObject* GetGravityObj() const { return m_pkGravityObj; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetGravityObj(NiAVObject* v) { m_pkGravityObj = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetGravityAxis() const { return m_kGravityAxis; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetGravityAxis(const NiPoint3& v) { m_kGravityAxis = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetDecay() const { return m_fDecay; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetDecay(float v) { m_fDecay = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetStrength() const { return m_fStrength; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetStrength(float v) { m_fStrength = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ForceType GetType() const { return m_eType; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetType(ForceType v) { m_eType = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetTurbulence() { return m_fTurbulence; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTurbulence(float v) { m_fTurbulence = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetTurbulenceScale() { return m_fScale; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTurbulenceScale(float v) { m_fScale = v; }
protected:
    NiAVObject* m_pkGravityObj;          // 18. Name src: Gamebryo 1.2.2.6
    NiPoint3 m_kGravityAxis;             // 1C. Name src: Gamebryo 1.2.2.6
    float m_fDecay;                      // 28. Name src: Gamebryo 1.2.2.6
    float m_fStrength;                   // 2C. Name src: Gamebryo 1.2.2.6
    ForceType m_eType;                   // 30. Name src: Gamebryo 1.2.2.6
    float m_fTurbulence;                 // 34. Name src: Gamebryo 1.2.2.6
    float m_fScale;                      // 38. Name src: Gamebryo 1.2.2.6
    // Name src: inferred. Args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8264A7D8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void CopyMembers(NiPSysGravityModifier* dest, NiCloningProcess& cloning);
};

#endif
