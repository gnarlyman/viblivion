// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TempEffects/BSTempEffect.h).
#ifndef GAMEBRYO_BSTEMPEFFECT_H
#define GAMEBRYO_BSTEMPEFFECT_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTime.h"
#include "OblivionVersion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"

class TESObjectCELL;

// Enum src: OR PDB
// Type location src: inferred.
enum TEMP_EFFECT_TYPE
{
    TEMP_EFFECT_DECAL = 0,
    TEMP_EFFECT_GEOMETRY_DECAL = 1,
    TEMP_EFFECT_PARTICLE = 2,
    TEMP_EFFECT_DEFAULT = 3,
    MAGIC_HIT_EFFECT_DEFAULT = 4,
    MAGIC_HIT_EFFECT_MODEL = 5,
    MAGIC_HIT_EFFECT_SHADER = 6,
};

// Type location src: OR PDB.
// CLASS BSTempEffect. Name src: EXE
class BSTempEffect : public NiObject
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0056BC20 XB1.2.1 0x822C5760 PC1.2 0x0056BB40 PC1.1 0x0055F2C0 PC1.0 0x0055F8C0 XB1.0 ?.
    BSTempEffect(
        TESObjectCELL* cell = 0, float lifetime = 0.0f);
    // FUNCTION PC1.2.1 0x0056BC50 XB1.2.1 ? PC1.2 0x0056BB70 PC1.1 0x0055F320 PC1.0 0x0055F910 XB1.0 ?.
    virtual ~BSTempEffect();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0056BD20 XB1.2.1 0x822C5A40 PC1.2 0x0056BC40 PC1.1 0x0055F2F0 PC1.0 0x0055F8F0 XB1.0 ?.
    NiDeclareRootRTTI(BSTempEffect);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0056BD30 XB1.2.1 0x822C5A30 PC1.2 0x0056BC50 PC1.1 0x0055F300 PC1.0 0x0055F900 XB1.0 ?.
    virtual void Initialize();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0056BC70 XB1.2.1 0x822C5850 PC1.2 0x0056BB90 PC1.1 0x0055F340 PC1.0 0x0055F930 XB1.0 ?.
    virtual bool Update(float time);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0073FD50 XB1.2.1 ? PC1.2 F0x004A5520 PC1.1 F0x0081E460 PC1.0 F0x00632E30 XB1.0 ?.
    virtual TEMP_EFFECT_TYPE GetType() { return TEMP_EFFECT_DEFAULT; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool CheckShouldSave() { return false; }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    virtual UInt16 GetSaveSize();
#else
    virtual UInt32 GetSaveSize();
#endif
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0056BD80 XB1.2.1 0x822C5878 PC1.2 0x0056BCA0 PC1.1 0x0055F370 PC1.0 0x0055F960 XB1.0 ?.
    virtual void SaveGame();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0056BCA0 XB1.2.1 0x822C5900 PC1.2 0x0056BBC0 PC1.1 0x0055F3D0 PC1.0 0x0055F9C0 XB1.0 ?.
    virtual bool LoadGame();

protected:
    NiTime fLifetime;         // 08. Name src: OR PDB
    TESObjectCELL* pCell;     // 0C. Name src: OR PDB
    NiTime fAge;              // 10. Name src: OR PDB
    bool bInitialized;        // 14. Name src: OR PDB
public:
    UInt8 m_pad15[3];          // 15. Name src: inferred
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetAge() { return NiTimeToFloat(this->fAge); }
    NiTime GetPreciseAge() const { return this->fAge; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetLifetime() { return NiTimeToFloat(this->fLifetime); }
    NiTime GetPreciseLifetime() const { return this->fLifetime; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESObjectCELL* GetCell() { return this->pCell; }
};

#endif
