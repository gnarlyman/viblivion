// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/ReanimateEffect.h).
#ifndef OBLIVION_REANIMATEEFFECT_H
#define OBLIVION_REANIMATEEFFECT_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Types.h"

class bhkRigidBody;
class bhkWorldObject;

// Type location src: OR PDB.
// CLASS ReanimateEffect. Name src: EXE
class ReanimateEffect : public ActiveEffect
{
public:
    // FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
    virtual ~ReanimateEffect();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006A3680 XB1.2.1 ? PC1.2 F0x00693A30 PC1.1 F0x0068B120 PC1.0 F0x0068CBF0 XB1.0 ?.
    virtual UInt16 GetSaveSize(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A3870 XB1.2.1 0x82461768 PC1.2 0x006A3410 PC1.1 0x0068C090 PC1.0 0x0068C2C0 XB1.0 ?.
    virtual void SaveGame(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A38D0 XB1.2.1 0x824617F0 PC1.2 0x006A3470 PC1.1 0x0068C0F0 PC1.0 0x0068C320 XB1.0 ?.
    virtual void LoadGame(Actor* apActor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A4370 XB1.2.1 0x824618F8 PC1.2 0x006A3F10 PC1.1 0x0068C420 PC1.0 0x0068C650 XB1.0 ?.
    virtual void FinishInitLoadGame(Actor* apActor);
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A3FD0 XB1.2.1 0x824615C8 PC1.2 0x006A3B70 PC1.1 0x0068BF80 PC1.0 0x0068C1E0 XB1.0 ?.
    virtual bool CheckTarget(MagicTarget* apTarget);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A3930 XB1.2.1 0x82461A00 PC1.2 0x006A34D0 PC1.1 0x0068C150 PC1.0 0x0068C380 XB1.0 ?.
    virtual void Revert(Actor* apActor);
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x006A3980 XB1.2.1 0x824609D0 PC1.2 0x006A3520 PC1.1 0x0068BA00 PC1.0 0x0068BC60 XB1.0 ?.
    ReanimateEffect(MagicCaster* caster, MagicItem* item, EffectItem* effectItem);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A4030 XB1.2.1 0x82461678 PC1.2 0x006A3BD0 PC1.1 0x0068BFE0 PC1.0 0x0068C240 XB1.0 ?.
    static ActiveEffect* Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A3A00 XB1.2.1 0x82460A80 PC1.2 0x006A35A0 PC1.1 0x0068BA80 PC1.0 0x0068BCE0 XB1.0 ?.
    virtual ActiveEffect* Copy();
protected:
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A3F40 XB1.2.1 0x824614B0 PC1.2 0x006A3AE0 PC1.1 0x0068BF00 PC1.0 0x0068C160 XB1.0 ?.
    virtual void Finish();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A40B0 XB1.2.1 0x82460B68 PC1.2 0x006A3C50 PC1.1 0x0068C1A0 PC1.0 0x0068C3D0 XB1.0 ?.
    virtual void Start();
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A3AC0 XB1.2.1 0x82460EF0 PC1.2 0x006A3660 PC1.1 0x0068BB30 PC1.0 0x0068BD90 XB1.0 ?.
    virtual void Update(float afSecondsElapsed);

    bhkRigidBody* pBody;          // 38. Name src: OR PDB
    SInt32 iState;                   // 3C. Name src: OR PDB
    float fSaveTime;                    // 40. Name src: OR PDB
#ifdef VIBLIVION
    NiTime kSaveTime;
#endif
    NiPoint3 StartPos;                 // 44. Name src: OR PDB
    NiQuaternion StartRot;             // 50. Name src: OR PDB
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 F0x00691A50 XB1.2.1 ? PC1.2 F0x006929B0 PC1.1 0x0068C050 PC1.0 F0x0067B230 XB1.0 ?.
    virtual bool CheckDeletedCaster(MagicCaster* apCaster);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetState() { return iState; }
};

#endif
