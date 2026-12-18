// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysSpawnModifier.h).
#ifndef GAMEBRYO_NIPSYSSPAWNMODIFIER_H
#define GAMEBRYO_NIPSYSSPAWNMODIFIER_H

#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"

class NiParticleSystem;
class NiPSysData;

// Type location src: OR PDB.
// CLASS NiPSysSpawnModifier. Name src: EXE
class NiPSysSpawnModifier : public NiPSysModifier
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00751D10 XB1.2.1 0x8264B900 PC1.2 0x00917330 PC1.1 0x007707C0 PC1.0 0x00770A40 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8264B818 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    __declspec(nothrow) NiPSysSpawnModifier();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00751D00 XB1.2.1 0x8264BA18 PC1.2 0x00917320 PC1.1 0x007707B0 PC1.0 0x00770A30 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00752780 XB1.2.1 0x8264C220 PC1.2 0x00917DA0 PC1.1 0x007711A0 PC1.0 0x00771400 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00752890 XB1.2.1 0x8264C368 PC1.2 0x00917EB0 PC1.1 0x007712A0 PC1.0 0x00771500 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00751D60 XB1.2.1 0x8264B948 PC1.2 0x00917380 PC1.1 0x00770830 PC1.0 0x00770A90 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007529A0 XB1.2.1 0x8264C4B0 PC1.2 0x00917FC0 PC1.1 0x007713A0 PC1.0 0x00771600 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name src: EXE. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void Update(NiTime fTime, NiPSysData* pkData);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00751DF0 XB1.2.1 0x8264BA78 PC1.2 0x00917410 PC1.1 0x007708C0 PC1.0 0x00770B20 XB1.0 ?.
    virtual void SpawnParticles(NiTime fCurrentTime, NiTime fSpawnTime,
        UInt16 usOldIndex, NiParticleSystem* pkOldPSystem);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00751F10 XB1.2.1 0x8264BBA8 PC1.2 0x00917530 PC1.1 0x007709A0 PC1.0 0x00770C00 XB1.0 ?.
    virtual void SpawnParticle(NiTime fCurrentTime, NiTime fSpawnTime,
        UInt16 usOldIndex, NiParticleSystem* pkOldPSystem);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0074E220 XB1.2.1 ? PC1.2 F0x0091ACC0 PC1.1 F0x00770810 PC1.0 F0x00763720 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EC2C0 XB1.2.1 ? PC1.2 F0x0091C400 PC1.1 F0x00770820 PC1.0 F0x007AF4B0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007526E0 XB1.2.1 0x8264BA28 PC1.2 0x00917D00 PC1.1 0x00771100 PC1.0 0x00771360 XB1.0 ?.
    NiObject* CreateClone(NiCloningProcess& kCloning);

protected:
    // Name src: inferred. Args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8264B888 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void CopyMembers(NiPSysSpawnModifier* dest, NiCloningProcess& cloning);

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetNumSpawnGenerations() const { return m_usNumSpawnGenerations; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetNumSpawnGenerations(UInt16 v) { m_usNumSpawnGenerations = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetPercentageSpawned() const { return m_fPercentageSpawned; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPercentageSpawned(float v) { m_fPercentageSpawned = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetMinNumToSpawn() const { return m_usMinNumToSpawn; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMinNumToSpawn(UInt16 v) { m_usMinNumToSpawn = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetMaxNumToSpawn() const { return m_usMaxNumToSpawn; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMaxNumToSpawn(UInt16 v) { m_usMaxNumToSpawn = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetSpawnSpeedChaos() const { return m_fSpawnSpeedChaos; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSpawnSpeedChaos(float v) { m_fSpawnSpeedChaos = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetSpawnDirChaos() const { return m_fSpawnDirChaos; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSpawnDirChaos(float v) { m_fSpawnDirChaos = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetLifeSpan() const { return m_fLifeSpan; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetLifeSpan(float v) { m_fLifeSpan = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetLifeSpanVar() const { return m_fLifeSpanVar; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetLifeSpanVar(float v) { m_fLifeSpanVar = v; }
protected:
    UInt16 m_usNumSpawnGenerations;     // 18. Name src: Gamebryo 1.2.2.6
    float m_fPercentageSpawned;         // 1C. Name src: Gamebryo 1.2.2.6
    UInt16 m_usMinNumToSpawn;           // 20. Name src: Gamebryo 1.2.2.6
    UInt16 m_usMaxNumToSpawn;           // 22. Name src: Gamebryo 1.2.2.6
    float m_fSpawnSpeedChaos;           // 24. Name src: Gamebryo 1.2.2.6
    float m_fSpawnDirChaos;             // 28. Name src: Gamebryo 1.2.2.6
    float m_fLifeSpan;                  // 2C. Name src: Gamebryo 1.2.2.6
    float m_fLifeSpanVar;               // 30. Name src: Gamebryo 1.2.2.6
};

#endif
