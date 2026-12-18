// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysAgeDeathModifier.h).
#ifndef GAMEBRYO_NIPSYSAGEDEATHMODIFIER_H
#define GAMEBRYO_NIPSYSAGEDEATHMODIFIER_H

#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"

class NiPSysSpawnModifier;

// Type location src: OR PDB.
// CLASS NiPSysAgeDeathModifier. Name src: EXE
class NiPSysAgeDeathModifier : public NiPSysModifier
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPSysSpawnModifier* GetSpawnModifier() const { return m_pkSpawnModifier; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetSpawnOnDeath() const { return m_bSpawnOnDeath; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSpawnOnDeath(bool v) { m_bSpawnOnDeath = v; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075BD90 XB1.2.1 0x82658240 PC1.2 0x009213D0 PC1.1 0x007AF380 PC1.0 0x007AF450 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    __declspec(nothrow) NiPSysAgeDeathModifier();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0075BC40 XB1.2.1 0x826583B8 PC1.2 0x00921280 PC1.1 0x007AF270 PC1.0 0x007AF340 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075BE50 XB1.2.1 0x82658520 PC1.2 0x00921490 PC1.1 0x007AF440 PC1.0 0x007AF540 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075BF00 XB1.2.1 0x826585F8 PC1.2 0x00921540 PC1.1 0x007AF4F0 PC1.0 0x007AF5F0 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075BDD0 XB1.2.1 0x826582B0 PC1.2 0x00921410 PC1.1 0x007AF3C0 PC1.0 0x007AF490 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075BF50 XB1.2.1 0x82658678 PC1.2 0x00921590 PC1.1 0x007AF540 PC1.0 0x007AF640 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075BDF0 XB1.2.1 0x826582F8 PC1.2 0x00921430 PC1.1 0x007AF3E0 PC1.0 0x007AF4C0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0075BFA0 XB1.2.1 0x826586F8 PC1.2 0x009215E0 PC1.1 0x007AF590 PC1.0 0x007AF690 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075BEA0 XB1.2.1 0x82658590 PC1.2 0x009214E0 PC1.1 0x007AF490 PC1.0 0x007AF590 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0075BC50 XB1.2.1 0x826583C8 PC1.2 0x00921290 PC1.1 0x007AF280 PC1.0 0x007AF350 XB1.0 ?.
    virtual void Update(NiTime fTime, NiPSysData* pkData);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EC2C0 XB1.2.1 ? PC1.2 F0x0091C400 PC1.1 F0x00770820 PC1.0 0x007AF4B0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);

protected:
    bool m_bSpawnOnDeath;               // 18. Name src: Gamebryo 1.2.2.6
    NiPSysSpawnModifier* m_pkSpawnModifier; // 1C. Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSpawnModifier(NiPSysSpawnModifier* pkSpawnModifier);
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiPSysAgeDeathModifier* dest, NiCloningProcess& cloning);
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysAgeDeathModifier::SetSpawnModifier(
    NiPSysSpawnModifier* pkSpawnModifier)
{
    m_pkSpawnModifier = pkSpawnModifier;
}

#endif
