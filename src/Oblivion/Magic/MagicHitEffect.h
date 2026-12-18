// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/MagicHitEffect.h).
#ifndef GAME_MAGICHITEFFECT_H
#define GAME_MAGICHITEFFECT_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiTime.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/TempEffects/BSTempEffect.h"

class TESObjectREFR;
class TESEffectShader;
class ActiveEffect;
class NiAVObject;

// Type location src: OR PDB.
// CLASS MagicHitEffect. Name src: EXE
class MagicHitEffect : public BSTempEffect
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetActiveEffect(ActiveEffect* a) { pEffect = a; }
    // Name src: OR PDB. Inline per the Xbox signed null test (cmpwi) in MagicModelHitEffect::Init.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ActiveEffect* GetActiveEffect();
    // FUNCTION PC1.2.1 0x0069D880 XB1.2.1 0x82459140 PC1.2 0x0069D470 PC1.1 0x00685EF0 PC1.0 0x00686200 XB1.0 ?.
    MagicHitEffect();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0069DD00 XB1.2.1 0x824591B8 PC1.2 0x0069D8E0 PC1.1 0x00686350 PC1.0 0x00686660 XB1.0 ?.
    MagicHitEffect(TESObjectREFR* apTarget, ActiveEffect* apEffect);
    // FUNCTION PC1.2.1 0x0069DC50 XB1.2.1 0x82459298 PC1.2 0x0069D830 PC1.1 0x00686310 PC1.0 0x00686620 XB1.0 ?.
    virtual ~MagicHitEffect();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0069D980 XB1.2.1 0x824598F0 PC1.2 0x0069D570 PC1.1 0x00685F20 PC1.0 0x00686230 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0069D9A0 XB1.2.1 0x824593C8 PC1.2 0x0069D580 PC1.1 0x00685FB0 PC1.0 0x006862C0 XB1.0 ?.
    virtual bool Update(float time);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0073DAA0 XB1.2.1 0x82632A98 PC1.2 0x00909940 PC1.1 0x00418600 PC1.0 F0x008A6780 XB1.0 ?.
    virtual TEMP_EFFECT_TYPE GetType();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool Init(void) { return false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0069D950 XB1.2.1 0x824596D8 PC1.2 0x0069D540 PC1.1 0x00686000 PC1.0 0x00686310 XB1.0 ?.
    virtual void ClearTarget();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void UpdatePosition(void)
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0069DB90 XB1.2.1 0x82459798 PC1.2 0x0069D770 PC1.1 0x00686010 PC1.0 0x00686320 XB1.0 ?.
    virtual UInt16 GetSaveSize(ActiveEffect* apEffect, TESObjectREFR* apTarget);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0069DBB0 XB1.2.1 0x824597B8 PC1.2 0x0069D790 PC1.1 0x00686030 PC1.0 0x00686340 XB1.0 ?.
    virtual void SaveGame(ActiveEffect* apEffect, TESObjectREFR* apTarget);
    // Reads the hit effect from the save.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0069DBF0 XB1.2.1 0x82459830 PC1.2 0x0069D7D0 PC1.1 0x00686080 PC1.0 0x00686390 XB1.0 ?.
    virtual void LoadGame(ActiveEffect* apEffect, TESObjectREFR* apTarget);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0069D960 XB1.2.1 ? PC1.2 0x0069D550 PC1.1 0x006860F0 PC1.0 0x00686400 XB1.0 ?.
    virtual void InitLoadGame(ActiveEffect* apEffect, TESObjectREFR* apTarget);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
    virtual void FinishInitLoadGame(ActiveEffect* apEffect, TESObjectREFR* apTarget, void* apData);

    // Attaches a node to the quad of the target's cell.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0069DC90 XB1.2.1 0x824596E8 PC1.2 0x0069D870 PC1.1 0x00686290 PC1.0 0x006865A0 XB1.0 ?.
    void UpdateParentCell(NiAVObject* object);

protected:
    ActiveEffect* pEffect;            // 18. Name src: OR PDB
    TESObjectREFR* pTarget;                   // 1C. Name src: OR PDB
    NiTime fAge;                   // 20. Name src: OR PDB
    bool bFinished;                    // 24. Name src: OR PDB
public:
    UInt8 pad25[3];                 // 25. Name src: inferred
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0069D9F0 XB1.2.1 0x82459468 PC1.2 0x0069D5D0 PC1.1 0x00686110 PC1.0 0x00686420 XB1.0 ?.
    static BSSimpleList<MagicHitEffect*>* InstantiateHitEffects(ActiveEffect* apEffect);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetFinished() { return bFinished ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFinished(bool aFinished) { bFinished = aFinished; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESObjectREFR* GetTarget() { return pTarget; }
};

#endif
