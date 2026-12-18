// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysBombModifier.h).
#ifndef GAMEBRYO_NIPSYSBOMBMODIFIER_H
#define GAMEBRYO_NIPSYSBOMBMODIFIER_H

#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"

class NiAVObject;
class NiPSysData;

// Type location src: OR PDB.
// CLASS NiPSysBombModifier. Name src: EXE
class NiPSysBombModifier : public NiPSysModifier
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075B260 XB1.2.1 0x826577B0 PC1.2 0x009208A0 PC1.1 0x007AE930 PC1.0 0x007AEA00 XB1.0 ?.
    static NiObject* CreateObject();
    // Type location src: OR PDB.
    enum DecayType
    {
        NONE,
        LINEAR,
        EXPONENTIAL
    };

    // Type location src: OR PDB.
    enum SymmType
    {
        SPHERICAL,
        CYLINDRICAL,
        PLANAR
    };

protected:
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x826576B8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    __declspec(nothrow) NiPSysBombModifier();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0075B250 XB1.2.1 0x826577F8 PC1.2 0x00920890 PC1.1 0x007AE920 PC1.0 0x007AE9F0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075B740 XB1.2.1 0x82657808 PC1.2 0x00920D80 PC1.1 0x007AED90 PC1.0 0x007AEE60 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075B8C0 XB1.2.1 0x82657E00 PC1.2 0x00920F00 PC1.1 0x007AEF10 PC1.0 0x007AEFE0 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 F0x0075E870 XB1.2.1 ? PC1.2 F0x00923E20 PC1.1 F0x007AC120 PC1.0 F0x00811480 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EC2C0 XB1.2.1 ? PC1.2 F0x0091C400 PC1.1 F0x00770820 PC1.0 F0x007AF4B0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075B970 XB1.2.1 0x82657ED8 PC1.2 0x00920FB0 PC1.1 0x007AEFC0 PC1.0 0x007AF090 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075B830 XB1.2.1 0x82657CC8 PC1.2 0x00920E70 PC1.1 0x007AEE80 PC1.0 0x007AEF50 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0075BA20 XB1.2.1 0x82657FB0 PC1.2 0x00921060 PC1.1 0x007AF060 PC1.0 0x007AF130 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075B7E0 XB1.2.1 0x82657858 PC1.2 0x00920E20 PC1.1 0x007AEE30 PC1.0 0x007AEF00 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name src: EXE. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075B2C0 XB1.2.1 0x826578D0 PC1.2 0x00920900 PC1.1 0x007AE990 PC1.0 0x007AEA60 XB1.0 ?.
    virtual void Update(NiTime fTime, NiPSysData* pkData);

protected:
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82657738 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void CopyMembers(NiPSysBombModifier* dest, NiCloningProcess& cloning);

    NiAVObject* m_pkBombObj;          // 18. Name src: Gamebryo 1.2.2.6
    NiPoint3 m_kBombAxis;                // 1C. Name src: Gamebryo 1.2.2.6
    float m_fDecay;                      // 28. Name src: Gamebryo 1.2.2.6
    float m_fDeltaV;              // 2C. Name src: Gamebryo 1.2.2.6
    DecayType m_eDecayType;              // 30. Name src: Gamebryo 1.2.2.6
    SymmType m_eSymmType;        // 34. Name src: Gamebryo 1.2.2.6
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetBombAxis() const { return m_kBombAxis; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetDecay() const { return m_fDecay; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    DecayType GetDecayType() const { return m_eDecayType; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBombAxis(const NiPoint3& v) { m_kBombAxis = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetDecay(float v) { m_fDecay = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetDecayType(DecayType v) { m_eDecayType = v; }

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiAVObject* GetBombObj() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBombObj(NiAVObject* pkBombObj);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetDeltaV() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetDeltaV(float fDeltaV);

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SymmType GetSymmType() const;

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSymmType(SymmType eSymmType);
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiAVObject* NiPSysBombModifier::GetBombObj() const
{
    return m_pkBombObj;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysBombModifier::SetBombObj(NiAVObject* pkBombObj)
{
    m_pkBombObj = pkBombObj;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiPSysBombModifier::GetDeltaV() const
{
    return m_fDeltaV;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysBombModifier::SetDeltaV(float fDeltaV)
{
    m_fDeltaV = fDeltaV;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPSysBombModifier::SymmType NiPSysBombModifier::GetSymmType() const
{
    return m_eSymmType;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysBombModifier::SetSymmType(SymmType eSymmType)
{
    m_eSymmType = eSymmType;
}

#endif
