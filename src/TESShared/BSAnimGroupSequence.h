// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/BSAnimGroupSequence.h).
#ifndef GAMEBRYO_BSANIMGROUPSEQUENCE_H
#define GAMEBRYO_BSANIMGROUPSEQUENCE_H

#include "OblivionVersion.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "TESShared/TESAnimGroup.h"

// Type location src: OR PDB.
// CLASS BSAnimGroupSequence. Name src: EXE
class BSAnimGroupSequence : public NiControllerSequence
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0049F740 XB1.2.1 0x821CE1F8 PC1.2 0x0049F5C0 PC1.1 0x00497D00 PC1.0 0x00497E00 XB1.0 ?.
    NiDeclareRTTI;
    // Restores the playback state from the save game.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0049F5F0 XB1.2.1 0x821CE030 PC1.2 0x0049F470 PC1.1 0x00497BD0 PC1.0 0x00497CD0 XB1.0 ?.
    void LoadGame(NiTime afTime);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0049F490 XB1.2.1 0x821CD710 PC1.2 0x0049F310 PC1.1 0x00497AB0 PC1.0 0x00497BB0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0049FF20 XB1.2.1 0x821CD718 PC1.2 0x0049FDA0 PC1.1 0x00498430 PC1.0 0x00498530 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // FUNCTION PC1.2.1 0x0049F6C0 XB1.2.1 ? PC1.2 0x0049F540 PC1.1 0x00497C90 PC1.0 0x00497D90 XB1.0 ?.
    virtual ~BSAnimGroupSequence();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0049FD90 XB1.2.1 ? PC1.2 0x0049FC10 PC1.1 0x00498310 PC1.0 0x00498410 XB1.0 ?.
    BSAnimGroupSequence(TESAnimGroup* apAnimGroup, NiControllerSequence* apSeq);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESAnimGroup* GetAnimGroup() { return spAnimGroup; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0049F880 XB1.2.1 0x821CD928 PC1.2 0x0049F700 PC1.1 0x00497E40 PC1.0 0x00497F40 XB1.0 ?.
    void ValidateTargetsFromPalette();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0049F860 XB1.2.1 ? PC1.2 0x0049F6E0 PC1.1 0x00497E20 PC1.0 0x00497F20 XB1.0 ?.
    bool ResolveTransformInterpolators(NiAVObject* apNode);
    // Drops the blend interpolator pointers of every item.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0049F520 XB1.2.1 ? PC1.2 0x0049F3A0 PC1.1 0x00497AF0 PC1.0 0x00497BF0 XB1.0 ?.
    void ClearBlendInterp();
    // Writes the playback state to the save game.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0049F570 XB1.2.1 0x821CDF68 PC1.2 0x0049F3F0 PC1.1 0x00497B40 PC1.0 0x00497C40 XB1.0 ?.
    void SaveGame(NiTime afTime);
    // Bytes SaveGame writes: the extra time field is only written before save version 0x71.
    // Name src: OR PDB
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1 callers add to the full eax (no movzx).
    UInt32 GetSaveSize();
#else
    UInt16 GetSaveSize();
#endif
    // Save size of the sequence record for the version being loaded. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0049F550 XB1.2.1 ? PC1.2 0x0049F3D0 PC1.1 0x00497B20 PC1.0 0x00497C20 XB1.0 ?.
    static UInt16 GetSequenceSaveSize();

    // Scaled time of the sequence while it is animating, else zero. Name src: OR PDB
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0049F4A0 XB1.2.1 ? PC1.2 0x0049F320 PC1.1 0x00497AC0 PC1.0 0x00497BC0 XB1.0 ?.
    float GetScaledTime(NiTime afTime);

    // Priority of the interpolator whose target has a name, or zero. Name src: OR PDB
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0049FD20 XB1.2.1 0x821CDE90 PC1.2 0x0049FBA0 PC1.1 0x00498280 PC1.0 0x00498380 XB1.0 ?.
    UInt8 GetPriority(const char* apBoneName);

protected:
    NiPointer<TESAnimGroup> spAnimGroup; // 68. Name src: OR PDB
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0049F950 XB1.2.1 0x821CDA68 PC1.2 0x0049F7D0 PC1.1 0x00497F10 PC1.0 0x00498010 XB1.0 ?.
    static bool PlaySounds(NiControllerSequence* apSeq, TESObjectREFR* apRef);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0049F750 XB1.2.1 0x821CD7D0 PC1.2 0x0049F5D0 PC1.1 0x00497D10 PC1.0 0x00497E10 XB1.0 ?.
    void ValidateTargets();
};

class NiAVObject;
// Name src: inferred.
// FUNCTION PC1.2.1 0x0049FFC0 XB1.2.1 ? PC1.2 0x0049FE40 PC1.1 0x004984D0 PC1.0 0x004985D0 XB1.0 ?.
bool __fastcall HasWorldBound(NiAVObject* apThis);

#endif
