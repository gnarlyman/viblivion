// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/HighProcess.h).
#ifndef OBLIVION_HIGHPROCESS_H
#define OBLIVION_HIGHPROCESS_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "TESShared/ActorValue.h"
#include "TESShared/BSSimpleList.h"
#include "Types.h"

class NiBillboardNode;
class DialogueItem;

class LipSynchAnim;

class Actor;

class TESGameSoundHandle;

// The water wake of an actor wading in water.

class BSAnimGroupSequence;

class BSBound;

// Type location src: OR PDB.
// CLASS HighProcess. Name src: EXE
class HighProcess : public MiddleHighProcess
{
    friend class Actor;
    friend class ProcessLists;
    friend class WadingWaterData;
public:
    // Activates the dead target, or starts combat with a living one.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00628400 XB1.2.1 ? PC1.2 0x006281E0 PC1.1 0x006192B0 PC1.0 0x006193E0 XB1.0 ?.
    void ProcessKill(Actor* actor);
    SInt32 GetLastBoneLODIndex();
    // GLOBAL PC1.2.1 0x00B3B935 XB1.2.1 ? PC1.2 0x00B3B935 PC1.1 0x00AFDA44 PC1.0 0x00AE4318 XB1.0 ?. Name src: OR PDB
    static bool bWanderStarted;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0062E790 XB1.2.1 0x823C95D0 PC1.2 0x0062E5F0 PC1.1 0x00618DD0 PC1.0 0x00618F00 XB1.0 ?.
    static NiPoint3 ComputeRandomPoint(NiPoint3 aStartPoint, float afMaxRadius, float afMinRadius);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00635D60 XB1.2.1 0x823C9768 PC1.2 0x00635C20 PC1.1 0x0061F6B0 PC1.0 0x0061F8E0 XB1.0 ?.
    static bool ComputeRandomPointOnPath(Actor* apActor, NiPoint3 aStartPoint, float afRadius, NiPoint3& aOutCoord);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0062EAA0 XB1.2.1 0x823C9C58 PC1.2 0x0062E900 PC1.1 0x0061F8C0 PC1.0 0x0061FAF0 XB1.0 ?.
    static bool EvaluateReferenceforWander(TESObjectREFR* apRef, intptr_t aiFilterData);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00634CB0 XB1.2.1 0x823C09D8 PC1.2 0x00634B70 PC1.1 0x0061C270 PC1.0 0x0061C500 XB1.0 ?.
    void InitBoneLOD(Actor* apActor);
    // Starts the fade back in once the actor is no longer invisible.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00628630 XB1.2.1 0x823DF928 PC1.2 0x006283C0 PC1.1 0x0061A2B0 PC1.0 0x0061A4A0 XB1.0 ?.
    void FadeIn(Actor* apActor, bool abTeleport);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00633250 XB1.2.1 0x823DFBA8 PC1.2 0x00633110 PC1.1 0x00629B20 PC1.0 0x00629D50 XB1.0 ?.
    bool FadeUpdate(Actor* actor);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool DoesFadeProhibitAction();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00633080 XB1.2.1 ? PC1.2 0x00632F40 PC1.1 0x0061A320 PC1.0 0x0061A510 XB1.0 ?.
    void FadeOut(Actor* actor, TESObjectREFR* door, bool abTeleport);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006331C0 XB1.2.1 0x823DFAE0 PC1.2 0x00633080 PC1.1 0x0061A460 PC1.0 0x0061A650 XB1.0 ?.
    void FadeAndDisable(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00628A80 XB1.2.1 0x823E3690 PC1.2 0x00628810 PC1.1 0x0061B0E0 PC1.0 0x0061B2D0 XB1.0 ?.
    virtual void SetActorValue(TESActorBase* base, ActorValue::Index avCode, SInt32 value);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0063CDC0 XB1.2.1 0x823DA948 PC1.2 0x0063CC80 PC1.1 0x00626430 PC1.0 0x00626660 XB1.0 ?.
    virtual void Update3dModel(Actor* actor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006324F0 XB1.2.1 0x823DDE20 PC1.2 0x006323B0 PC1.1 0x00628580 PC1.0 0x006287B0 XB1.0 ?.
    virtual void SaveGame(UInt32 aiFlags, MobileObject* pmob);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0063C730 XB1.2.1 0x823D9E50 PC1.2 0x0063C5F0 PC1.1 0x00625D60 PC1.0 0x00625F90 XB1.0 ?.
    virtual void Move(MobileObject* apRef, NiPoint3 aSideVec);
#ifdef VIBLIVION
    void MoveThroughTurn(MobileObject* apRef, NiPoint3 aSideVec, float yawDelta);
#endif
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0063ED20 XB1.2.1 0x823DE5A8 PC1.2 0x0063EBE0 PC1.1 0x00628CD0 PC1.0 0x00628F00 XB1.0 ?.
    virtual void LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags, MobileObject* pmob);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00629B70 XB1.2.1 0x823C0CA0 PC1.2 0x00629950 PC1.1 0x00616DA0 PC1.0 0x00616F20 XB1.0 ?.
    virtual bool CheckforNewPackage(Actor* apActor, bool abFlag);
public:
    // Processes the actor's followers.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00633F10 XB1.2.1 0x823E3A78 PC1.2 0x00633DD0 PC1.1 0x0062A540 PC1.0 0x0062A770 XB1.0 ?.
    virtual void UpdateFollowers(Actor* apActor, float afDelta);
protected:
    // Moves the actor away when it is stuck.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00633910 XB1.2.1 0x823E2D08 PC1.2 0x006337D0 PC1.1 0x0061AA30 PC1.0 0x0061AC20 XB1.0 ?.
    virtual void ProcessClearMountPosition(Actor* apActor);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00632C30 XB1.2.1 0x823DF3B0 PC1.2 0x00632AF0 PC1.1 0x006296E0 PC1.0 0x00629910 XB1.0 ?.
    virtual void InitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags, MobileObject* pmob);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00632E40 XB1.2.1 0x823DF6E8 PC1.2 0x00632D00 PC1.1 0x006298F0 PC1.0 0x00629B20 XB1.0 ?.
    virtual void Revert(UInt32 aiFlags, MobileObject* apObject);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00628C00 XB1.2.1 0x823E3910 PC1.2 0x00628990 PC1.1 0x0061B260 PC1.0 0x0061B450 XB1.0 ?.
    virtual void MagicModActorValue(TESActorBase* actorBase, ActorValue::Index avCode, float amount);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00628CA0 XB1.2.1 0x823E3A00 PC1.2 0x00628A30 PC1.1 0x0061B300 PC1.0 0x0061B4F0 XB1.0 ?.
    virtual void GameModActorValue(TESActorBase* actorBase, ActorValue::Index avCode, float amount);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00628C50 XB1.2.1 0x823E3980 PC1.2 0x006289E0 PC1.1 0x0061B2B0 PC1.0 0x0061B4A0 XB1.0 ?.
    virtual void GameModActorValue(TESActorBase* apActorBase, ActorValue::Index avCode, SInt32 amount);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00633EF0 XB1.2.1 ? PC1.2 F0x00633DB0 PC1.1 F0x0061B350 PC1.0 F0x0061B540 XB1.0 ?.
    virtual void ScriptModActorValue(Actor* actor, ActorValue::Index avCode, SInt32 amount);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00633EF0 XB1.2.1 0x823E3A70 PC1.2 0x00633DB0 PC1.1 0x0061B350 PC1.0 0x0061B540 XB1.0 ?.
    virtual void ScriptModActorValue(Actor* actor, ActorValue::Index avCode, float amount);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00628B20 XB1.2.1 ? PC1.2 0x006288B0 PC1.1 0x0061B180 PC1.0 0x0061B370 XB1.0 ?.
    void CheckModCachedActorValue(Actor* apActor, ActorValue::Index aiWhich);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006297A0 XB1.2.1 0x823E4B50 PC1.2 0x00629580 PC1.1 0x0061BE00 PC1.0 0x0061C0A0 XB1.0 ?.
    virtual bool GetDetectAlert();
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0062A010 XB1.2.1 0x823C13A8 PC1.2 0x00629D90 PC1.1 0x00617200 PC1.0 0x00617330 XB1.0 ?.
    virtual void SetupSpecialIdle(Actor* apActor);
    // Runs the eat and acquire procedures and starts conversations.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0062DA10 XB1.2.1 0x823C8080 PC1.2 0x0062D870 PC1.1 0x0061EA10 PC1.0 0x0061EC40 XB1.0 ?.
    virtual void ProcessEat(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00634F60 XB1.2.1 0x823C3AD0 PC1.2 0x00634E20 PC1.1 0x0061D2A0 PC1.0 0x0061D530 XB1.0 ?.
    virtual void ProcessFlee(Actor* apActor);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00634DB0 XB1.2.1 0x823C1600 PC1.2 0x00634C70 PC1.1 0x0061C390 PC1.0 0x0061C620 XB1.0 ?.
    virtual void RandomlyPlaySpecialIdles(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00640020 XB1.2.1 0x823E03C8 PC1.2 0x0063FEE0 PC1.1 0x0062EFF0 PC1.0 0x0062F220 XB1.0 ?.
    virtual void UpdateHealthBar(Actor* apActor);
    // Starts the summon fade out.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00633130 XB1.2.1 0x823DF9E8 PC1.2 0x00632FF0 PC1.1 0x0061A3D0 PC1.0 0x0061A5C0 XB1.0 ?.
    void FadeAndDelete(Actor* apActor);
    // Counts down the turn animation timer.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00633460 XB1.2.1 ? PC1.2 0x00633320 PC1.1 0x0061A520 PC1.0 0x0061A710 XB1.0 ?.
protected:
    void MoveWithTurn(MobileObject* apRef, NiPoint3 aSideVec, float yawDelta);
public:
#ifdef VIBLIVION
    void UpdateTurnTimer(bool playerInput = false);
#else
    void UpdateTurnTimer();
#endif
    // Makes the combat target of an actor raise an attack alarm against it.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00633C50 XB1.2.1 0x823E30D8 PC1.2 0x00633B10 PC1.1 0x0061AD10 PC1.0 0x0061AF00 XB1.0 ?.
    void AlertGuardsToCombatCrime(Actor* apCriminal);
    // Lets a spectator react to a fight.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0063F950 XB1.2.1 0x823E19F0 PC1.2 0x0063F810 PC1.1 0x00629D60 PC1.0 0x00629F90 XB1.0 ?.
    bool ReactToCombatSituation(Actor* apActor, Actor* pactor, bool bcombat, bool& bspectatorstart);
protected:
    // Detection of another actor and the reaction to it.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00640900 XB1.2.1 0x823E0D08 PC1.2 0x006407C0 PC1.1 0x0062D320 PC1.0 0x0062D550 XB1.0 ?.
    void DetectActor(TESObjectREFR* pref, Actor* apActor, bool& bspectatorstart);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0062E8E0 XB1.2.1 0x823C98E8 PC1.2 0x0062E740 PC1.1 0x0061F7B0 PC1.0 0x0061F9E0 XB1.0 ?.
    virtual void GuardCallforHelp(Actor* apActor, Actor* apCriminal);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0062F810 XB1.2.1 0x823CE650 PC1.2 0x0062F670 PC1.1 0x00622230 PC1.0 0x00622460 XB1.0 ?.
    virtual void CallforHelp(Actor* apActor, Actor* pCriminal, Crime* pcrime);
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006282B0 XB1.2.1 0x823C1500 PC1.2 0x00628040 PC1.1 0x006172C0 PC1.0 0x006173F0 XB1.0 ?.
    virtual void FreeUpSpecialIdle(Actor* actor);
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00631D70 XB1.2.1 0x823DAE18 PC1.2 0x00631C90 PC1.1 0x0061A020 PC1.0 0x0061A210 XB1.0 ?.
    virtual bool IsTalking(Actor* actor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00632370 XB1.2.1 0x823DDC68 PC1.2 0x00632230 PC1.1 0x00628440 PC1.0 0x00628670 XB1.0 ?.
    virtual UInt16 GetSaveSize(UInt32 mask, MobileObject* actor);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00633CB0 XB1.2.1 0x823E3180 PC1.2 0x00633B70 PC1.1 0x0061AD70 PC1.0 0x0061AF60 XB1.0 ?.
    virtual bool EnterCombat(Actor* apActor, Actor* apTarget, bool abSendAlarm, bool abFleeing, bool abForceFlee, bool abAggressor, char acTeam, bool abForceCombat, bool abIgnoreDefensivePackage, bool abCastSpell);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00639EF0 XB1.2.1 0x823D1700 PC1.2 0x00639DB0 PC1.1 0x0062B770 PC1.0 0x0062B9A0 XB1.0 ?.
    virtual ItemChange* CreateWeaponAquireList(Actor* apActor, PACKAGE_OBJECT_TYPE aeType);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00642880 XB1.2.1 0x823C9E50 PC1.2 0x00642740 PC1.1 0x0062F930 PC1.0 0x0062FB60 XB1.0 ?.
    virtual void EvaluateDetection(Actor* apActor, float fnumber);
    // Updates the detection data of an actor.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006411E0 XB1.2.1 0x823D7AE0 PC1.2 0x006410A0 PC1.1 F0x0062DB60 PC1.0 F0x0062DD90 XB1.0 ?.
    bool RunDetection(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0062A350 XB1.2.1 0x823C1C28 PC1.2 0x0062A0D0 PC1.1 0x00617330 PC1.0 0x00617460 XB1.0 ?.
    virtual void ProcessObserveCombat(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0062A660 XB1.2.1 0x823C2028 PC1.2 0x0062A3E0 PC1.1 0x0061C780 PC1.0 0x0061CA10 XB1.0 ?.
    virtual void ProcessGreetDead(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0063F700 XB1.2.1 0x823DFFD0 PC1.2 0x0063F5C0 PC1.1 0x0062D0C0 PC1.0 0x0062D2F0 XB1.0 ?.
    virtual void UpdateWadingWater(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0062B7A0 XB1.2.1 0x823C36C0 PC1.2 0x0062B520 PC1.1 0x00617B20 PC1.0 0x00617C50 XB1.0 ?.
    virtual void ProcessFleeNonCombat(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0062D750 XB1.2.1 0x823C7360 PC1.2 0x0062D4D0 PC1.1 0x0061E700 PC1.0 0x0061E990 XB1.0 ?.
    virtual void ProcessSleep(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00639C10 XB1.2.1 0x823D12D0 PC1.2 0x00639AD0 PC1.1 0x00623C70 PC1.0 0x00623EA0 XB1.0 ?.
    virtual void ProcessAmbushWait(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0062F4E0 XB1.2.1 0x823CE1C0 PC1.2 0x0062F340 PC1.1 0x00619350 PC1.0 0x00619480 XB1.0 ?.
    virtual void ProcessDialogue(Actor* apActor);
public:
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0063A210 XB1.2.1 0x823D1C30 PC1.2 0x0063A0D0 PC1.1 0x0062BA80 PC1.0 0x0062BCB0 XB1.0 ?.
    virtual void Update(MobileObject* apRef);
protected:
    // Package procedure helpers.
    // Picks the bone LOD from the distance to the scene camera.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00635E20 XB1.2.1 0x823C9F38 PC1.2 0x00635CE0 PC1.1 0x0061F9E0 PC1.0 0x0061FC10 XB1.0 ?.
    void EvaluateBoneLod(MobileObject* apRef);
    // Queues up to three nearby dead actors for a dead reaction.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0063A020 XB1.2.1 0x823D18C8 PC1.2 0x00639EE0 PC1.1 0x0062B890 PC1.0 0x0062BAC0 XB1.0 ?.
    void CheckForDeadBodies(Actor* apActor);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x006347E0 XB1.2.1 0x823E45B8 PC1.2 0x006346A0 PC1.1 0x0061B4C0 PC1.0 0x0061B6B0 XB1.0 ?.
    void SayGoodBye(Actor* actor);
    // Sends a swimming actor to the water surface.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00628330 XB1.2.1 0x823C4808 PC1.2 0x006280C0 PC1.1 0x00617D70 PC1.0 0x00617EA0 XB1.0 ?.
    void ProcessSurface(Actor* actor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00630100 XB1.2.1 0x823D3F40 PC1.2 0x00630020 PC1.1 0x00623F30 PC1.0 0x00624160 XB1.0 ?.
    void ProcessTakeBackItem(Actor* apActor);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0062A0E0 XB1.2.1 0x823C1918 PC1.2 0x00629E60 PC1.1 0x0061C520 PC1.0 0x0061C7B0 XB1.0 ?.
    void ProcessWarning(Actor* actor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006384B0 XB1.2.1 0x823CF470 PC1.2 0x00638370 PC1.1 0x00622A40 PC1.0 0x00622C70 XB1.0 ?.
    void ProcessWander(Actor* apActor);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00633DF0 XB1.2.1 0x823E3388 PC1.2 0x00633CB0 PC1.1 0x0061AEA0 PC1.0 0x0061B090 XB1.0 ?.
    void ProcessUnequipArmor(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0063D0C0 XB1.2.1 0x823DB710 PC1.2 0x0063CF80 PC1.1 0x006269A0 PC1.0 0x00626BD0 XB1.0 ?.
    virtual bool ProcessUseItemAt(Actor* apActor);
public:
    // Use-item procedure helpers. Names unknown.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00631DC0 XB1.2.1 0x823DAEA8 PC1.2 0x00631CE0 PC1.1 0x00626600 PC1.0 0x00626830 XB1.0 ?.
    void CreateTravelToTarget(Actor* apActor, TESObjectREFR* apTarget);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00632090 XB1.2.1 0x823DB458 PC1.2 0x00631FB0 PC1.1 0x0061A070 PC1.0 0x0061A260 XB1.0 ?.
    void AimArrowAtTarget(Actor* apActor, TESObjectREFR* pHeadRef);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0062A9C0 XB1.2.1 0x823C24C0 PC1.2 0x0062A740 PC1.1 0x0061CAA0 PC1.0 0x0061CD30 XB1.0 ?.
    virtual void ProcessGreet(Actor* apActor, TESTopic* apGreetTopic, bool abForceSub, bool abStop, bool abQue);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00629E20 XB1.2.1 0x823C10A8 PC1.2 0x00629C00 PC1.1 0x00617040 PC1.0 0x006171C0 XB1.0 ?.
    virtual void SetActorsAnimation(Actor* apActor, SInt32 emovemode);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006297B0 XB1.2.1 0x823E4B48 PC1.2 0x00629590 PC1.1 0x0061BE10 PC1.0 0x0061C0B0 XB1.0 ?.
    virtual void SetDetectAlert(bool abflag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00629290 XB1.2.1 0x8287AF68 PC1.2 F0x008BA720 PC1.1 F0x0061B8F0 PC1.0 F0x006DFDA0 XB1.0 ?.
    virtual float GetEssentialDownTimer();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00631EC0 XB1.2.1 0x823DB010 PC1.2 0x00631DE0 PC1.1 0x006266F0 PC1.0 0x00626920 XB1.0 ?.
    virtual void CreateFollownoEscort(Actor* apActor, bool abflag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00629800 XB1.2.1 0x823E4AB0 PC1.2 0x006295E0 PC1.1 0x0061BE60 PC1.0 0x0061C100 XB1.0 ?.
    virtual float GetAwarePlayerTimer();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006298A0 XB1.2.1 0x823E4A10 PC1.2 0x00629680 PC1.1 0x0061BF00 PC1.0 0x00895B60 XB1.0 ?.
    virtual WadingWaterData* GetWadingWaterData();
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00629950 XB1.2.1 0x823E4A08 PC1.2 0x00629730 PC1.1 0x0061BFB0 PC1.0 0x0061C240 XB1.0 ?.
    virtual void SetDetectionTimer(float aftime);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00629960 XB1.2.1 0x823E4A00 PC1.2 0x00629740 PC1.1 0x0061BFC0 PC1.0 0x0061C250 XB1.0 ?.
    virtual bool GetTalkingtoPC();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00629970 XB1.2.1 0x823E49F8 PC1.2 0x00629750 PC1.1 0x0061BFD0 PC1.0 0x0061C260 XB1.0 ?.
    virtual void SetTalkingtoPC(bool abflag);
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00631CC0 XB1.2.1 0x823DACD8 PC1.2 0x00631BE0 PC1.1 0x00619F80 PC1.0 0x0061A170 XB1.0 ?.
    virtual float GetEmotionsDispostion(Actor* apActor, TESObjectREFR* pRef);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006296D0 XB1.2.1 0x823E49F0 PC1.2 0x006294B0 PC1.1 0x0061BD30 PC1.0 0x0061BFD0 XB1.0 ?.
    virtual DIALOGUE_EMOTION GetLastSpeakingEmotion() const;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006296E0 XB1.2.1 0x823E49E8 PC1.2 0x006294C0 PC1.1 0x0061BD40 PC1.0 0x0061BFE0 XB1.0 ?.
    virtual void SetLastSpeakingEmotion(DIALOGUE_EMOTION aeEmotion);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00629940 XB1.2.1 0x823E49E0 PC1.2 0x00629720 PC1.1 0x0061BFA0 PC1.0 0x0061C230 XB1.0 ?.
    virtual float GetDetectionTimer();
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00629830 XB1.2.1 0x823E49D8 PC1.2 0x00629610 PC1.1 0x0061BE90 PC1.0 0x0061C130 XB1.0 ?.
    virtual void SetBreathTimer(float afTimer);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00629840 XB1.2.1 0x823E49D0 PC1.2 0x00629620 PC1.1 0x0061BEA0 PC1.0 0x0061C140 XB1.0 ?.
    virtual float GetBreathTimer();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00629740 XB1.2.1 0x823E49C8 PC1.2 0x00629520 PC1.1 0x0061BDA0 PC1.0 0x0061C040 XB1.0 ?.
    virtual bool GetGreetingFlag();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00629750 XB1.2.1 0x823E49C0 PC1.2 0x00629530 PC1.1 0x0061BDB0 PC1.0 0x0061C050 XB1.0 ?.
    virtual void SetGreetingFlag(bool abFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00629760 XB1.2.1 0x823E49B8 PC1.2 0x00629540 PC1.1 0x0061BDC0 PC1.0 0x0061C060 XB1.0 ?.
    virtual float GetSoundDelay();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00629770 XB1.2.1 0x823E49B0 PC1.2 0x00629550 PC1.1 0x0061BDD0 PC1.0 0x0061C070 XB1.0 ?.
    virtual void SetSoundDelay(float afDelay);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00628600 XB1.2.1 0x823DAC78 PC1.2 0x00628390 PC1.1 0x00619F50 PC1.0 0x0061A140 XB1.0 ?.
    virtual void SetLastSeenLocation();
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00634D80 XB1.2.1 0x823C0C28 PC1.2 0x00634C40 PC1.1 0x0061C360 PC1.0 0x0061C5F0 XB1.0 ?.
    virtual void ClearAquireList();
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00628220 XB1.2.1 0x823C0AA0 PC1.2 0x00627FB0 PC1.1 0x00616D20 PC1.0 0x00616EA0 XB1.0 ?.
    virtual void SetAnimAction(ANIMATION_ACTION aeAction, BSAnimGroupSequence* apAnimSeq);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00629680 XB1.2.1 0x823E48B8 PC1.2 0x00629460 PC1.1 0x0061BCF0 PC1.0 0x0061BF90 XB1.0 ?.
    virtual void SaveWeaponLastPos(NiPoint3 aPos);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006297C0 XB1.2.1 0x823E4998 PC1.2 0x006295A0 PC1.1 0x0061BE20 PC1.0 0x0061C0C0 XB1.0 ?.
    virtual float GetIdleTimer();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006297D0 XB1.2.1 0x823E4990 PC1.2 0x006295B0 PC1.1 0x0061BE30 PC1.0 0x0061C0D0 XB1.0 ?.
    virtual void SetIdleTimer(float aftime);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00629670 XB1.2.1 0x823E4988 PC1.2 0x00629450 PC1.1 0x0061BCE0 PC1.0 0x0061BF80 XB1.0 ?.
    virtual void SetNumberGuardsArresting(SInt32 ivalue);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006298D0 XB1.2.1 0x823E4958 PC1.2 0x006296B0 PC1.1 0x0061BF30 PC1.0 0x0061C1C0 XB1.0 ?.
    virtual bool GetWaitingforLipFile();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006298E0 XB1.2.1 0x823E4950 PC1.2 0x006296C0 PC1.1 0x0061BF40 PC1.0 0x0061C1D0 XB1.0 ?.
    virtual void SetWaitingforLipFile(bool abflag);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00629910 XB1.2.1 0x823E4948 PC1.2 0x006296F0 PC1.1 0x0061BF70 PC1.0 0x0061C200 XB1.0 ?.
    virtual void SetLipFileFailed(bool abflag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00629920 XB1.2.1 0x823E4940 PC1.2 0x00629700 PC1.1 0x0061BF80 PC1.0 0x0061C210 XB1.0 ?.
    virtual bool GetLipFileFailed();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006298F0 XB1.2.1 0x823E4938 PC1.2 0x006296D0 PC1.1 0x0061BF50 PC1.0 0x0061C1E0 XB1.0 ?.
    virtual LipSynchAnim* GetLipAnim();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00629900 XB1.2.1 0x823E4930 PC1.2 0x006296E0 PC1.1 0x0061BF60 PC1.0 0x0061C1F0 XB1.0 ?.
    virtual void SetLipAnim(LipSynchAnim* apAnim);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006285A0 XB1.2.1 0x823D9D70 PC1.2 0x00628330 PC1.1 0x00619E60 PC1.0 0x0061A050 XB1.0 ?.
    virtual UInt16 GetMoveMode();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00628210 XB1.2.1 0x823C0A98 PC1.2 0x00627FA0 PC1.1 0x00616D10 PC1.0 0x00616E90 XB1.0 ?.
    virtual BSAnimGroupSequence* GetAnimActionAnimSeq();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006296B0 XB1.2.1 0x823E48B0 PC1.2 0x00629490 PC1.1 0x0061BD10 PC1.0 0x0061BFB0 XB1.0 ?.
    virtual const NiPoint3* GetWeaponLastPos();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006296F0 XB1.2.1 0x823E4878 PC1.2 0x006294D0 PC1.1 0x0061BD50 PC1.0 0x0061BFF0 XB1.0 ?.
    virtual TESObjectREFR* GetLastGreeted();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00629700 XB1.2.1 0x823E4870 PC1.2 0x006294E0 PC1.1 0x0061BD60 PC1.0 0x0061C000 XB1.0 ?.
    virtual void SetLastGreeted(TESObjectREFR* apRef);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00629880 XB1.2.1 0x823E4848 PC1.2 0x00629660 PC1.1 0x0061BEE0 PC1.0 0x0061C180 XB1.0 ?.
    virtual bool GetMovementStoped();
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00629990 XB1.2.1 0x823E4820 PC1.2 0x00629770 PC1.1 0x0061BFF0 PC1.0 0x0061C280 XB1.0 ?.
    virtual float GetDetectionModifier();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00629780 XB1.2.1 0x823E4818 PC1.2 0x00629560 PC1.1 0x0061BDE0 PC1.0 0x0061C080 XB1.0 ?.
    virtual float GetGreetingTimer();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00629790 XB1.2.1 0x823E4810 PC1.2 0x00629570 PC1.1 0x0061BDF0 PC1.0 0x0061C090 XB1.0 ?.
    virtual void SetGreetingTimer(float ftime);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006297E0 XB1.2.1 0x823E47F8 PC1.2 0x006295C0 PC1.1 0x0061BE40 PC1.0 0x0061C0E0 XB1.0 ?.
    virtual bool ContinuingPackageforPC();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006297F0 XB1.2.1 0x823E47F0 PC1.2 0x006295D0 PC1.1 0x0061BE50 PC1.0 0x0061C0F0 XB1.0 ?.
    virtual void SetContinuingPackage(bool abflag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x007790B0 XB1.2.1 ? PC1.2 F0x007BDA20 PC1.1 F0x0061B920 PC1.0 F0x0061BBA0 XB1.0 ?.
    virtual bool IsTargetActivated();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00629850 XB1.2.1 0x823E47B0 PC1.2 0x00629630 PC1.1 0x0061BEB0 PC1.0 0x0061C150 XB1.0 ?.
    virtual void SetPackageEndTimerValue(float value);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00629860 XB1.2.1 0x823E47A8 PC1.2 0x00629640 PC1.1 0x0061BEC0 PC1.0 0x0061C160 XB1.0 ?.
    virtual float GetPackageEndTimerValue();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00629650 XB1.2.1 0x823E4760 PC1.2 0x00629430 PC1.1 0x0061BCB0 PC1.0 0x0061BF50 XB1.0 ?.
    virtual SInt32 GetNumberGuardsArresting();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00634270 XB1.2.1 0x823E3F60 PC1.2 0x00634130 PC1.1 0x0062A8A0 PC1.0 0x0062AAD0 XB1.0 ?.
    virtual BSSimpleList<SpellItem*>* GetLeveledSpells(Actor* apActor, bool abIncludeDiseases);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00628CF0 XB1.2.1 0x823E4128 PC1.2 0x00628A80 PC1.1 0x0061B370 PC1.0 0x0061B560 XB1.0 ?.
    virtual void SetHasHealingSpells(SInt32 aiHasHealingSpell);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00628D00 XB1.2.1 0x823E4130 PC1.2 0x00628A90 PC1.1 0x0061B380 PC1.0 0x0061B570 XB1.0 ?.
    virtual SInt32 GetHasHealingSpells();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00628D10 XB1.2.1 0x823E4138 PC1.2 0x00628AA0 PC1.1 0x0061B390 PC1.0 0x0061B580 XB1.0 ?.
    virtual void SetHasHealingPotions(SInt32 aiHasHealingPotion);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00628D20 XB1.2.1 0x823E4140 PC1.2 0x00628AB0 PC1.1 0x0061B3A0 PC1.0 0x0061B590 XB1.0 ?.
    virtual SInt32 GetHasHealingPotions();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00629580 XB1.2.1 0x823E4738 PC1.2 0x00629360 PC1.1 0x0061BBE0 PC1.0 0x0061BE80 XB1.0 ?.
    virtual BSBound* GetBSBound();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00629590 XB1.2.1 0x823E4730 PC1.2 0x00629370 PC1.1 0x0061BBF0 PC1.0 0x0061BE90 XB1.0 ?.
    virtual void SetBSBound(BSBound* bound);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006299B0 XB1.2.1 0x823E4718 PC1.2 0x00629790 PC1.1 0x0061C010 PC1.0 0x0061C2A0 XB1.0 ?.
    virtual BaseProcess::FADE_STATE GetFadeState();
    // Ends a running fade-in of the actor.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006286B0 XB1.2.1 ? PC1.2 0x00628440 PC1.1 0x0061A4F0 PC1.0 0x0061A6E0 XB1.0 ?.
    void SkipFadeIn(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006343B0 XB1.2.1 0x823E4148 PC1.2 0x00634270 PC1.1 0x0062A9E0 PC1.0 0x0062AC10 XB1.0 ?.
    virtual void SetDefaultHeadTrackTarget(TESObjectREFR* apRef);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00634400 XB1.2.1 0x823E4158 PC1.2 0x006342C0 PC1.1 0x0062AA20 PC1.0 0x0062AC50 XB1.0 ?.
    virtual void SetActionHeadTrackTarget(TESObjectREFR* apRef);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00634450 XB1.2.1 0x823E4168 PC1.2 0x00634310 PC1.1 0x0062AA60 PC1.0 0x0062AC90 XB1.0 ?.
    virtual void SetScriptHeadTrackTarget(TESObjectREFR* apRef);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006344A0 XB1.2.1 0x823E4178 PC1.2 0x00634360 PC1.1 0x0062AAA0 PC1.0 0x0062ACD0 XB1.0 ?.
    virtual void SetCombatHeadTrackTarget(TESObjectREFR* apRef);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00634540 XB1.2.1 0x823E41A8 PC1.2 0x00634400 PC1.1 0x0062AB30 PC1.0 0x0062AD60 XB1.0 ?.
    virtual void SetDialogHeadTrackTarget(TESObjectREFR* apRef);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006344F0 XB1.2.1 0x823E4188 PC1.2 0x006343B0 PC1.1 0x0062AAE0 PC1.0 0x0062AD10 XB1.0 ?.
    virtual void SetHeadTrackTarget(BaseProcess::HEAD_TRACK_TYPE aType, TESObjectREFR* apRef);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00634590 XB1.2.1 0x823E41B8 PC1.2 0x00634450 PC1.1 0x0062AB70 PC1.0 0x0062ADA0 XB1.0 ?.
    virtual void ClearDefaultHeadTrackTarget();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006345E0 XB1.2.1 0x823E41C8 PC1.2 0x006344A0 PC1.1 0x0062ABB0 PC1.0 0x0062ADE0 XB1.0 ?.
    virtual void ClearActionHeadTrackTarget();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00634630 XB1.2.1 0x823E41D8 PC1.2 0x006344F0 PC1.1 0x0062ABF0 PC1.0 0x0062AE20 XB1.0 ?.
    virtual void ClearScriptHeadTrackTarget();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00634680 XB1.2.1 0x823E41E8 PC1.2 0x00634540 PC1.1 0x0062AC30 PC1.0 0x0062AE60 XB1.0 ?.
    virtual void ClearCombatHeadTrackTarget();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006346D0 XB1.2.1 0x823E41F8 PC1.2 0x00634590 PC1.1 0x0062AC70 PC1.0 0x0062AEA0 XB1.0 ?.
    virtual void ClearDialogHeadTrackTarget();
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006299A0 XB1.2.1 0x823E4710 PC1.2 0x00629780 PC1.1 0x0061C000 PC1.0 0x0061C290 XB1.0 ?.
    virtual float GetDetectionModifierTimer();
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006299C0 XB1.2.1 0x823E4708 PC1.2 0x006297A0 PC1.1 0x0061C020 PC1.0 0x0061C2B0 XB1.0 ?.
    virtual void SetForceRotate(bool value);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00628DB0 XB1.2.1 0x823E4460 PC1.2 0x00628B40 PC1.1 0x0061B430 PC1.0 0x0061B620 XB1.0 ?.
    virtual BaseProcess::HEAD_TRACK_TYPE GetCurrentHeadTrackType();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00628DD0 XB1.2.1 0x823E4490 PC1.2 0x00628B60 PC1.1 0x0061B450 PC1.0 0x0061B640 XB1.0 ?.
    virtual const char* GetCurrentHeadTrackTypeString();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00628940 XB1.2.1 0x823E3508 PC1.2 0x006286D0 PC1.1 0x0061AFA0 PC1.0 0x0061B190 XB1.0 ?.
    virtual SInt32 GetActorValue(TESActorBase* apActorBase, ActorValue::Index aiWhich, Actor* apActor);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00628D30 XB1.2.1 0x823E4340 PC1.2 0x00628AC0 PC1.1 0x0061B3B0 PC1.0 0x0061B5A0 XB1.0 ?.
    virtual bool CanSetDefaultHeadTrackTarget();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00628D50 XB1.2.1 0x823E4370 PC1.2 0x00628AE0 PC1.1 0x0061B3D0 PC1.0 0x0061B5C0 XB1.0 ?.
    virtual bool CanSetActionHeadTrackTarget();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00628D80 XB1.2.1 0x823E4418 PC1.2 0x00628B10 PC1.1 0x0061B400 PC1.0 0x0061B5F0 XB1.0 ?.
    virtual TESObjectREFR* GetCurrentHeadTrackTarget();
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00628E20 XB1.2.1 0x823E4570 PC1.2 0x00628BB0 PC1.1 0x0061B4A0 PC1.0 0x0061B690 XB1.0 ?.
    virtual void SetDetectionModifier(float afvalue);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006299D0 XB1.2.1 0x823E4700 PC1.2 0x006297B0 PC1.1 0x0061C030 PC1.0 0x0061C2C0 XB1.0 ?.
    virtual bool GetForceRotate();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006299E0 XB1.2.1 0x823E46F8 PC1.2 0x006297C0 PC1.1 0x0061C040 PC1.0 0x0061C2D0 XB1.0 ?.
    virtual TESObjectREFR* GetLastHeadTrackTarget();
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00633790 XB1.2.1 0x823E2AC0 PC1.2 0x00633650 PC1.1 0x0062A3C0 PC1.0 0x0062A5F0 XB1.0 ?.
    virtual void ProcessSummonCreatureDefend(Actor* apActor);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00629870 XB1.2.1 0x823E46D0 PC1.2 0x00629650 PC1.1 0x0061BED0 PC1.0 0x0061C170 XB1.0 ?.
    virtual void SetAnimationActiveFlag(bool value);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00628460 XB1.2.1 ? PC1.2 F0x00628190 PC1.1 F0x00619310 PC1.0 F0x00619440 XB1.0 ?.
    virtual void ProcessSteal(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00628460 XB1.2.1 0x823CD8C8 PC1.2 0x00628190 PC1.1 0x00619310 PC1.0 0x00619440 XB1.0 ?.
    virtual void ProcessPickPocket(Actor* apActor);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00628200 XB1.2.1 0x823C0A88 PC1.2 0x00627F90 PC1.1 0x00616D00 PC1.0 0x00616E80 XB1.0 ?.
    virtual ANIMATION_ACTION GetAnimAction();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00629890 XB1.2.1 0x823E4838 PC1.2 0x00629670 PC1.1 0x0061BEF0 PC1.0 0x0061C190 XB1.0 ?.
    virtual void ClearMovementStoped();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006296C0 XB1.2.1 0x823E4B20 PC1.2 0x006294A0 PC1.1 0x0061BD20 PC1.0 0x0061BFC0 XB1.0 ?.
    virtual void ResetSearchChatterTimer();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006298B0 XB1.2.1 0x823E48A0 PC1.2 0x00629690 PC1.1 0x0061BF10 PC1.0 0x0061C1A0 XB1.0 ?.
    virtual void SetHorseClearTimer();
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00629930 XB1.2.1 0x823E4B38 PC1.2 0x00629710 PC1.1 0x0061BF90 PC1.0 0x0061C220 XB1.0 ?.
    virtual void ResetSearchTimer();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00628D70 XB1.2.1 0x823E43A0 PC1.2 0x00628B00 PC1.1 0x0061B3F0 PC1.0 0x0061B5E0 XB1.0 ?.
    virtual bool CanSetCombatHeadTrackTarget();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00629660 XB1.2.1 0x823E4750 PC1.2 0x00629440 PC1.1 0x0061BCC0 PC1.0 0x0061BF60 XB1.0 ?.
    virtual void ModNumberGuardsArresting(SInt32 ivalue);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00628DA0 XB1.2.1 0x823E4450 PC1.2 0x00628B30 PC1.1 0x0061B420 PC1.0 0x0061B610 XB1.0 ?.
    virtual TESObjectREFR* GetCurrentHeadTrackTarget(BaseProcess::HEAD_TRACK_TYPE arg);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00629710 XB1.2.1 0x823E4860 PC1.2 0x006294F0 PC1.1 0x0061BD70 PC1.0 0x0061C010 XB1.0 ?.
    virtual TESGameSoundHandle* GetSoundHandle(ACTOR_SOUND_HANDLE arg);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00629720 XB1.2.1 0x823E4850 PC1.2 0x00629500 PC1.1 0x0061BD80 PC1.0 0x0061C020 XB1.0 ?.
    virtual void SetSoundHandle(ACTOR_SOUND_HANDLE arg, TESGameSoundHandle* sound);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00629810 XB1.2.1 0x823E4AA0 PC1.2 0x006295F0 PC1.1 0x0061BE70 PC1.0 0x0061C110 XB1.0 ?.
    virtual void ModAwarePlayerTimer(float aftime);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0062EBF0 XB1.2.1 0x823C9E30 PC1.2 0x0062EA50 PC1.1 0x00618F10 PC1.0 0x00619040 XB1.0 ?.
    virtual void ReduceDetectionTimer();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006300E0 XB1.2.1 0x823D1C10 PC1.2 0x00630000 PC1.1 0x00619620 PC1.0 0x00619810 XB1.0 ?.
    virtual void ModDetectionModifierTimer();
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00629B50 XB1.2.1 0x823C0C10 PC1.2 0x00629930 PC1.1 0x0061C340 PC1.0 0x0061C5D0 XB1.0 ?.
    virtual void SetCurrentMovementComplete(bool value);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006298C0 XB1.2.1 0x823E4920 PC1.2 0x006296A0 PC1.1 0x0061BF20 PC1.0 0x0061C1B0 XB1.0 ?.
    virtual void ResetEncumbrance();
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00629980 XB1.2.1 0x823E4828 PC1.2 0x00629760 PC1.1 0x0061BFE0 PC1.0 0x0061C270 XB1.0 ?.
    virtual void SetDetectionModifierTimer();
public:
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0063BA30 XB1.2.1 0x823D6540 PC1.2 0x0063B8F0 PC1.1 0x00625140 PC1.0 0x00625370 XB1.0 ?.
    virtual void Update(MobileObject* apRef, float afTimeDelta);
protected:
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x006284B0 XB1.2.1 ? PC1.2 0x00628240 PC1.1 0x00619920 PC1.0 0x00619B10 XB1.0 ?.
    bool ProcessSleepOneHour(Actor* actor, float delta);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00628520 XB1.2.1 ? PC1.2 0x006282B0 PC1.1 0x00619980 PC1.0 0x00619B70 XB1.0 ?.
    bool ProcessEatOneHour(Actor* actor, float delta);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool ProcessAquireOneHour(Actor* apActor, float afTimeDelta);
public:
    // Clears the path flags 0x100 and 0x200.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00628590 XB1.2.1 ? PC1.2 0x00628320 PC1.1 0x00619E50 PC1.0 0x0061A040 XB1.0 ?.
    void ClearMoveTurning();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ClearMoveDirection();
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00630400 XB1.2.1 0x823D43F8 PC1.2 0x00630320 PC1.1 0x006241F0 PC1.0 0x00624420 XB1.0 ?.
    bool ProcessEscortOneHour(Actor* apActor, float afTimeDelta);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00630D40 XB1.2.1 0x823D5138 PC1.2 0x00630C60 PC1.1 0x00619640 PC1.0 0x00619830 XB1.0 ?.
    bool ProcessFollowOneHour(Actor* apActor, float afTimeDelta, bool abInterateIndex);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00631050 XB1.2.1 0x823D5598 PC1.2 0x00630F70 PC1.1 0x00624AE0 PC1.0 0x00624D10 XB1.0 ?.
    bool ProcessWanderOneHour(Actor* apActor, float afTimeDelta);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006358E0 XB1.2.1 ? PC1.2 0x006357A0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ProcessAccompanyOneHour(Actor* apActor, float fTimeDelta);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0062BA20 XB1.2.1 0x823C4998 PC1.2 0x0062B7A0 PC1.1 0x0061DBB0 PC1.0 0x0061DE40 XB1.0 ?.
    virtual void ProcessEscort(Actor* apActor);
    // Starts the animation for handing over an item.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006286E0 XB1.2.1 0x823DFDC0 PC1.2 0x00628470 PC1.1 0x0061A590 PC1.0 0x0061A780 XB1.0 ?.
    void FindSpecialIdletoPlay(Actor* apActor, TESBoundObject* apObject, TESObjectREFR* apRef);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00635F10 XB1.2.1 0x823CA5B0 PC1.2 0x00635DD0 PC1.1 0x0061FAA0 PC1.0 0x0061FCD0 XB1.0 ?.
    virtual void ProcessTravel(Actor* apActor, bool abNewpackage, bool abInterateindex, SInt32 aemovemode);
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0063CFB0 XB1.2.1 0x823DB2E8 PC1.2 0x0063CE70 PC1.1 0x006268A0 PC1.0 0x00626AD0 XB1.0 ?.
    virtual void FinishDying(Actor* actor);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00636FD0 XB1.2.1 0x823CBD58 PC1.2 0x00636E90 PC1.1 0x006209D0 PC1.0 0x00620C00 XB1.0 ?.
    virtual bool ProcessActivate(Actor* apActor, bool abInterateindex);
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00629EE0 XB1.2.1 0x823C11B8 PC1.2 F0x0064F360 PC1.1 0x006170F0 PC1.0 F0x00638CE0 XB1.0 ?.
    virtual void EndMoveMessage(Actor* apActor);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0062CA80 XB1.2.1 0x823C6088 PC1.2 0x0062C800 PC1.1 0x00618240 PC1.0 0x00618370 XB1.0 ?.
    virtual void ProcessFollow(Actor* apActor, bool abflag, SInt32 aemovemode, bool abpursuit);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0062FBD0 XB1.2.1 0x823CED20 PC1.2 0x0062FA30 PC1.1 0x006225A0 PC1.0 0x006227D0 XB1.0 ?.
    virtual void ProcessAlarm(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0062EF80 XB1.2.1 0x823CD958 PC1.2 0x0062EDE0 PC1.1 0x00621CE0 PC1.0 0x00621F10 XB1.0 ?.
    virtual void ProcessAquire(Actor* apActor);
public:
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00634D10 XB1.2.1 0x823C0AB0 PC1.2 0x00634BD0 PC1.1 0x0061C2D0 PC1.0 0x0061C560 XB1.0 ?.
    virtual bool CanAttack();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0062EA30 XB1.2.1 0x823C9B70 PC1.2 0x0062E890 PC1.1 0x00618EB0 PC1.0 0x00618FE0 XB1.0 ?.
    virtual void CreatePathSystem();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00628BB0 XB1.2.1 0x823E3890 PC1.2 0x00628940 PC1.1 0x0061B210 PC1.0 0x0061B400 XB1.0 ?.
    virtual void MagicModActorValue(TESActorBase* apActorBase, ActorValue::Index avCode, SInt32 amount);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006285B0 XB1.2.1 0x823DA8B0 PC1.2 0x00628340 PC1.1 0x00619F10 PC1.0 0x0061A100 XB1.0 ?.
    virtual bool GetLineSightonActor(Actor* apActor, Actor* apTarget);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006285D0 XB1.2.1 0x823DA8F8 PC1.2 0x00628360 PC1.1 0x00619F30 PC1.0 0x0061A120 XB1.0 ?.
    virtual SInt32 GetDetectionActor(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006334D0 XB1.2.1 0x823DFEA0 PC1.2 0x00633390 PC1.1 0x00629CF0 PC1.0 0x00629F20 XB1.0 ?.
    virtual void StopSoundHandle(ACTOR_SOUND_HANDLE arg);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00634720 XB1.2.1 0x823E4208 PC1.2 0x006345E0 PC1.1 0x0062ACB0 PC1.0 0x0062AEE0 XB1.0 ?.
    virtual void ClearAllHeadTrackTargets();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00634780 XB1.2.1 0x823E42A0 PC1.2 0x00634640 PC1.1 0x0062AD10 PC1.0 0x0062AF40 XB1.0 ?.
    virtual void RemoveHeadTrackTarget(TESObjectREFR* apRef);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00630090 XB1.2.1 0x823CF468 PC1.2 0x0062FEF0 PC1.1 0x00622A30 PC1.0 0x00622C60 XB1.0 ?.
    virtual void AddTalkedtoActor(Actor* ref);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00628240 XB1.2.1 0x823C0B78 PC1.2 0x00627FD0 PC1.1 0x00616D40 PC1.0 0x00616EC0 XB1.0 ?.
    virtual bool CanForceGreet(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006289F0 XB1.2.1 0x823E35D8 PC1.2 0x00628780 PC1.1 0x0061B050 PC1.0 0x0061B240 XB1.0 ?.
    virtual float GetActorFloatValue(TESActorBase* base, ActorValue::Index avCode, Actor* actor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00628AC0 XB1.2.1 0x823E3700 PC1.2 0x00628850 PC1.1 0x0061B120 PC1.0 0x0061B310 XB1.0 ?.
    virtual void SetActorValue(TESActorBase* base, ActorValue::Index avCode, float value);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00631BE0 XB1.2.1 0x823DA740 PC1.2 0x00631B00 PC1.1 0x00626350 PC1.0 0x00626580 XB1.0 ?.
    virtual DetectionState* InsertIntoDetectionList(Actor* apActor, DETECTION_LEVEL aedetect, bool abLineSight, SInt32 aiLevel);
    // FUNCTION PC1.2.1 0x00628EE0 XB1.2.1 0x823C0388 PC1.2 0x00628CA0 PC1.1 0x0061B560 PC1.0 0x0061B7B0 XB1.0 ?.
    HighProcess();
    // FUNCTION PC1.2.1 0x00634A30 XB1.2.1 0x823C06B0 PC1.2 0x006348F0 PC1.1 0x0062ADB0 PC1.0 0x0062AFE0 XB1.0 ?.
    virtual ~HighProcess();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00631C80 XB1.2.1 0x823DA828 PC1.2 0x00631BA0 PC1.1 0x006263F0 PC1.0 0x00626620 XB1.0 ?.
    virtual void RemoveDetectionActor(Actor* apActor);
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0062B420 XB1.2.1 0x823C3150 PC1.2 0x0062B1A0 PC1.1 0x00617930 PC1.0 0x00617A60 XB1.0 ?.
    virtual void ProcessCast(Actor* apActor);
public:
    // Copies the state of another process.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006299F0 XB1.2.1 0x823C0890 PC1.2 0x006297D0 PC1.1 0x0061C160 PC1.0 0x0061C3F0 XB1.0 ?.
    void HighCopy(HighProcess* apProcess);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00631C50 XB1.2.1 0x823DA7E0 PC1.2 0x00631B70 PC1.1 0x006263C0 PC1.0 0x006265F0 XB1.0 ?.
    virtual DetectionState* GetDetectionState(Actor* apActor);
    // Name src: inferred. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00631B90 XB1.2.1 0x823D9DC8 PC1.2 0x00631AB0 PC1.1 0x00619EB0 PC1.0 0x0061A0A0 XB1.0 ?.
    virtual void SetMoveMode(UInt16 asMoveMode, bool abActivate);
    // Name src: inferred. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00631B50 XB1.2.1 0x823D9D78 PC1.2 0x00631A70 PC1.1 0x00619E70 PC1.0 0x0061A060 XB1.0 ?.
    virtual void SetMoveMode(UInt16 asMoveMode);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00633540 XB1.2.1 0x823DFF20 PC1.2 0x00633400 PC1.1 0x0061A630 PC1.0 0x0061A820 XB1.0 ?.
    virtual void StartTorchSound(Actor* apActor);
    // Moves the actor towards its combat target.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00633590 XB1.2.1 0x823E2788 PC1.2 0x00633450 PC1.1 0x0061A840 PC1.0 0x0061AA30 XB1.0 ?.
    virtual bool ProcessStandOff(Actor* apActor, float afradius, SInt32 emovemode);
protected:
    // Aims at the package target and casts the package spell.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0062B070 XB1.2.1 0x823C2D08 PC1.2 0x0062ADF0 PC1.1 0x00617610 PC1.0 0x00617740 XB1.0 ?.
    virtual void ProcessAim(Actor* apActor);
    // Follow procedure.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0062C610 XB1.2.1 0x823C5A00 PC1.2 0x0062C390 PC1.1 0x00617E30 PC1.0 0x00617F60 XB1.0 ?.
    virtual void ProcessAccompany(Actor* apActor);
    // Movement flags for a follow distance.
    // Feed procedure.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006397D0 XB1.2.1 0x823D0D20 PC1.2 0x00639690 PC1.1 0x0062B3F0 PC1.0 0x0062B620 XB1.0 ?.
    virtual void ProcessVampireFeed(Actor* apActor);
    // Activate procedure.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00631700 XB1.2.1 0x823D5DF0 PC1.2 0x00631620 PC1.1 0x006199E0 PC1.0 0x00619BD0 XB1.0 ?.
    virtual bool ProcessActivateOneHour(Actor* apActor, float afTimeDelta);
    // Steal procedure.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0062EC10 XB1.2.1 0x823CA058 PC1.2 0x0062EA70 PC1.1 0x00618F30 PC1.0 0x00619060 XB1.0 ?.
    virtual void ProcessBuyObject(Actor* apActor);
public:
    // Rates the owned objects the actor has noticed.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00635900 XB1.2.1 0x823C7840 PC1.2 0x006357C0 PC1.1 0x0062B010 PC1.0 0x0062B240 XB1.0 ?.
    virtual void EvaluateOrderAquireList(Actor* apActor);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0062E3F0 XB1.2.1 0x823C8FF0 PC1.2 0x0062E250 PC1.1 0x0061F340 PC1.0 0x0061F570 XB1.0 ?.
    virtual void SetTargetForPackage(Actor* apActor);

public:
    BSSimpleList<DetectionState*>* pDetectedActorList; // 18C. Name src: OR PDB
    BSSimpleList<TESObjectREFR*> TempDetectList; // 190. Name src: OR PDB
    float fDetectListTimer;                       // 198. Name src: OR PDB
    float fIdleChatterTimer;                       // 19C. Name src: OR PDB
    bool bSayGoodByePlayer;                       // 1A0. Name src: OR PDB
    UInt8 pad1A1[0x3];                  // 1A1. Name src: inferred
    TESObjectREFR* plastDetected;                      // 1A4. Name src: OR PDB
    float fTalkTimer;                       // 1A8. Name src: OR PDB
protected:
    float fPackageEvalTimer;                // 1AC. Name src: OR PDB
    float fUseItemTimer;                    // 1B0. Name src: OR PDB
    float fHoldAttackTimer;                 // 1B4. Name src: OR PDB
    float fInCombatNoDetectionTimer;        // 1B8. Name src: OR PDB
    TESObjectREFR* pArraylastFourObjects[4]; // 1BC. Name src: OR PDB
    SInt32 iArrowsFired;                    // 1CC. Name src: OR PDB
    bool bCheckDeadTalk;                       // 1D0. Name src: OR PDB
    bool bSkippedUpdate;                       // 1D1 move to a safe point. Name src: OR PDB
public:
    UInt8 pad1D2[0x2];                  // 1D2. Name src: inferred
protected:
    NiNode* pNode;                      // 1D4. Name src: OR PDB
    float fDelayTimer;                       // 1D8. Name src: OR PDB
    float fDistanceMoved;                       // 1DC. Name src: OR PDB
    float fTurnTime;               // 1E0. Name src: OR PDB
    char cLastTurnDir;                   // 1E4. Name src: OR PDB
public:
    UInt8 pad1E5[0x3];                  // 1E5. Name src: inferred
protected:
    float fEvaluateAquireTimer;                       // 1E8. Name src: OR PDB
    class NiBSBoneLODController* pBoneLOD; // 1EC. Name src: OR PDB
    SInt32 iLastBoneLOD;                      // 1F0 current bone LOD. Name src: OR PDB
    SInt16 sAnimAction;                      // 1F4. Name src: OR PDB
public:
    UInt8 pad1F6[0x2];                  // 1F6. Name src: inferred
protected:
    BSAnimGroupSequence* pAnimSeq;        // 1F8. Name src: OR PDB
    UInt16 sMoveMode;                      // 1FC. Name src: OR PDB
public:
    UInt8 pad1FE[0x2];                  // 1FE. Name src: inferred
protected:
    SInt32 iLast;                       // 200. Name src: OR PDB
    float fDetectionTimer;                       // 204. Name src: OR PDB
    SInt16 iLastDetection;                      // 208. Name src: OR PDB
public:
    UInt8 pad20A[0x2];                  // 20A. Name src: inferred
protected:
    NiPoint3 WeaponLastPos;                    // 20C. Name src: OR PDB
    TESObjectREFR* pGreetActor;                      // 218. Name src: OR PDB
    float fSoundDelay;                       // 21C. Name src: OR PDB
    TESGameSoundHandle* pSoundHandle[2]; // 220 ([1] is the torch sound). Name src: OR PDB
    bool bGreetingFlag;                       // 228. Name src: OR PDB
public:
    UInt8 pad229[0x3];                  // 229. Name src: inferred
protected:
    float fGreetingTimer;                       // 22C. Name src: OR PDB
    float fIdleTimer;                       // 230. Name src: OR PDB
    float fDetectGreetTimer;                       // 234. Name src: OR PDB
    float fBreathTimer;                       // 238. Name src: OR PDB
    bool bHeadTrack;                       // 23C. Name src: OR PDB
public:
    UInt8 pad23D[0x3];                  // 23D. Name src: inferred
protected:
    float fVoiceTimer;                       // 240. Name src: OR PDB
    bool bWeaponAlertDrawn;                       // 244. Name src: OR PDB
public:
    UInt8 pad245[0x3];                  // 245. Name src: inferred
protected:
    float fAwarePlayerTimer;                       // 248. Name src: OR PDB
    bool bDialoguewithPlayer;                       // 24C. Name src: OR PDB
public:
    UInt8 pad24D[0x3];                  // 24D. Name src: inferred
protected:
    DialogueItem* pgreettopic;                      // 250. Name src: OR PDB
    DIALOGUE_EMOTION eLastSpeakingEmotion;                      // 254. Name src: OR PDB
    Actor* pDialogTarget;                      // 258. Name src: OR PDB
    bool bContinuingPackageforPC;                       // 25C. Name src: OR PDB
    bool bactivateAnim;                       // 25D. Name src: OR PDB
public:
    UInt8 pad25E[0x2];                  // 25E. Name src: inferred
protected:
    float fScriptPackageEndTime;                       // 260. Name src: OR PDB
    float fHealthBarAlphaValue;                       // 264. Name src: OR PDB
    NiPointer<NiBillboardNode> spHealthBarNode;       // 268. Name src: OR PDB
    float fActorHealthPercentage;                       // 26C. Name src: OR PDB
    float fHealthBarEmittanceValue;                       // 270. Name src: OR PDB
    SInt32 iNumberGuardsPersuing;                      // 274. Name src: OR PDB
    bool bStop;                       // 278. Name src: OR PDB
public:
    UInt8 pad279[0x3];                  // 279. Name src: inferred
protected:
    NiPoint3 pHorsePoint;                    // 27C. Name src: OR PDB
    class WadingWaterData* pWadingWater;     // 288. Name src: OR PDB
    float fReEquipArmorTimer;                       // 28C. Name src: OR PDB
    bool bUnequippedArmorToSwim;                       // 290. Name src: OR PDB
public:
    UInt8 pad291[0x3];                  // 291. Name src: inferred
protected:
    float fCurrentEncumbrance;                       // 294. Name src: OR PDB
    SInt32 iParalysis;                      // 298. Name src: OR PDB
    SInt32 iHasHealingSpell;                      // 29C. Name src: OR PDB
    SInt32 iHasHealingPotion;                      // 2A0. Name src: OR PDB
    BSSimpleList<SpellItem*>* pLeveledSpellList;   // 2A4. Name src: OR PDB
    char cLastTurn;                     // 2A8. Name src: OR PDB
    bool bCurrentlyReanimating;                       // 2A9. Name src: OR PDB
public:
    UInt8 pad2AA[2];                    // 2AA. Name src: inferred
protected:
    float fDetectionModifer;                       // 2AC. Name src: OR PDB
    float fDetectionModifierTimer;                       // 2B0. Name src: OR PDB
    LipSynchAnim* pLipSynicAnim;               // 2B4. Name src: OR PDB
    bool bWaitingForLipFile;                       // 2B8. Name src: OR PDB
    bool bLipFileFailed;                       // 2B9. Name src: OR PDB
public:
    UInt8 pad2BA[0x2];                  // 2BA. Name src: inferred
private:
    BaseProcess::FADE_STATE eFadeState;                      // 2BC. Name src: OR PDB
    float fFadeAlpha;                       // 2C0 fade timer. Name src: OR PDB
    TESObjectREFR* pTeleportFadeRef;                      // 2C4. Name src: OR PDB
    TESObjectREFR* HeadTrackingTargets[5]; // 2C8. Name src: OR PDB
    bool HeadTrackingTargetFlags[5];    // 2DC. Name src: OR PDB
public:
    UInt8 pad2E1[0x3];                  // 2E1. Name src: inferred
private:
public:
    // Re-arms the head-track rotation when the current target changed.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 0x823E43B0 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void OnNewHeadTrackTarget()
    {
        if (pLastTarget != GetCurrentHeadTrackTarget())
        {
            bForceRotate = 0;
            pLastTarget = GetCurrentHeadTrackTarget();
        }
    }
private:
    TESObjectREFR* pLastTarget;                      // 2E4. Name src: OR PDB
    bool bForceRotate;                       // 2E8. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual PROCESS_TYPE GetProcessLevel() { return PROCESS_TYPE_HIGH; }
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00629F40 XB1.2.1 0x823C1260 PC1.2 0x00629CC0 PC1.1 0x00617140 PC1.0 0x00617270 XB1.0 ?.
    SInt32 CalculateMoveMode(Actor* apActor, float afdistance, float afshortdist, float aflongdist, bool balarmcombat, bool abpuretravel);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0062B5C0 XB1.2.1 0x823C3340 PC1.2 0x0062B340 PC1.1 0x0061D0D0 PC1.0 0x0061D360 XB1.0 ?.
    void ProcessSearchforTarget(Actor* apActor);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBSBoneLODController* GetBoneLOD() { return pBoneLOD; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    char GetLastTurn() { return cLastTurn; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetCurrentlyReanimating() { return bCurrentlyReanimating ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetVoiceTimer();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetFadeAlpha() { return fFadeAlpha; }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0062E890 XB1.2.1 0x823C9858 PC1.2 0x0062E6F0 PC1.1 0x0061F760 PC1.0 0x0061F990 XB1.0 ?.
    static bool FindDoorsToSendYellAlarm(TESObjectREFR* apRef, intptr_t aiFilterData);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCurrentlyReanimating(bool aCurrentlyReanimating);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Actor* GetDialogTarget();
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetSkippedLastUpdate() { return bSkippedUpdate; }
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool HighProcess::DoesFadeProhibitAction()
{
    switch (eFadeState)
    {
    case FADE_TELEPORT_IN:
    case FADE_TELEPORT_OUT:
    case FADE_OUT_DISABLE:
    case FADE_OUT_DELETE:
        return true;
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006297B0 XB1.2.1 0x823E4B48 PC1.2 0x00629590 PC1.1 0x0061BE10 PC1.0 0x0061C0B0 XB1.0 ?.
inline void HighProcess::SetDetectAlert(bool abflag)
{
    bWeaponAlertDrawn = abflag;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00629670 XB1.2.1 0x823E4988 PC1.2 0x00629450 PC1.1 0x0061BCE0 PC1.0 0x0061BF80 XB1.0 ?.
inline void HighProcess::SetNumberGuardsArresting(SInt32 ivalue)
{
    iNumberGuardsPersuing = ivalue;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00629680 XB1.2.1 0x823E48B8 PC1.2 0x00629460 PC1.1 0x0061BCF0 PC1.0 0x0061BF90 XB1.0 ?.
inline void HighProcess::SaveWeaponLastPos(NiPoint3 aPos)
{
    WeaponLastPos = aPos;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006296B0 XB1.2.1 0x823E48B0 PC1.2 0x00629490 PC1.1 0x0061BD10 PC1.0 0x0061BFB0 XB1.0 ?.
inline const NiPoint3* HighProcess::GetWeaponLastPos()
{
    return &WeaponLastPos;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006296E0 XB1.2.1 0x823E49E8 PC1.2 0x006294C0 PC1.1 0x0061BD40 PC1.0 0x0061BFE0 XB1.0 ?.
inline void HighProcess::SetLastSpeakingEmotion(DIALOGUE_EMOTION aeEmotion)
{
    eLastSpeakingEmotion = aeEmotion;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006296F0 XB1.2.1 0x823E4878 PC1.2 0x006294D0 PC1.1 0x0061BD50 PC1.0 0x0061BFF0 XB1.0 ?.
inline TESObjectREFR* HighProcess::GetLastGreeted()
{
    return (TESObjectREFR*)pGreetActor;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00629740 XB1.2.1 0x823E49C8 PC1.2 0x00629520 PC1.1 0x0061BDA0 PC1.0 0x0061C040 XB1.0 ?.
inline bool HighProcess::GetGreetingFlag()
{
    return bGreetingFlag;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00629750 XB1.2.1 0x823E49C0 PC1.2 0x00629530 PC1.1 0x0061BDB0 PC1.0 0x0061C050 XB1.0 ?.
inline void HighProcess::SetGreetingFlag(bool abFlag)
{
    bGreetingFlag = abFlag;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00629770 XB1.2.1 0x823E49B0 PC1.2 0x00629550 PC1.1 0x0061BDD0 PC1.0 0x0061C070 XB1.0 ?.
inline void HighProcess::SetSoundDelay(float afDelay)
{
    fSoundDelay = afDelay;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00629780 XB1.2.1 0x823E4818 PC1.2 0x00629560 PC1.1 0x0061BDE0 PC1.0 0x0061C080 XB1.0 ?.
inline float HighProcess::GetGreetingTimer()
{
    return fGreetingTimer;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00629790 XB1.2.1 0x823E4810 PC1.2 0x00629570 PC1.1 0x0061BDF0 PC1.0 0x0061C090 XB1.0 ?.
inline void HighProcess::SetGreetingTimer(float ftime)
{
    fGreetingTimer = ftime;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006297C0 XB1.2.1 0x823E4998 PC1.2 0x006295A0 PC1.1 0x0061BE20 PC1.0 0x0061C0C0 XB1.0 ?.
inline float HighProcess::GetIdleTimer()
{
    return fIdleTimer;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006297D0 XB1.2.1 0x823E4990 PC1.2 0x006295B0 PC1.1 0x0061BE30 PC1.0 0x0061C0D0 XB1.0 ?.
inline void HighProcess::SetIdleTimer(float aftime)
{
    fIdleTimer = aftime;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006297E0 XB1.2.1 0x823E47F8 PC1.2 0x006295C0 PC1.1 0x0061BE40 PC1.0 0x0061C0E0 XB1.0 ?.
inline bool HighProcess::ContinuingPackageforPC()
{
    return bContinuingPackageforPC;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006297F0 XB1.2.1 0x823E47F0 PC1.2 0x006295D0 PC1.1 0x0061BE50 PC1.0 0x0061C0F0 XB1.0 ?.
inline void HighProcess::SetContinuingPackage(bool abflag)
{
    bContinuingPackageforPC = abflag;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00629800 XB1.2.1 0x823E4AB0 PC1.2 0x006295E0 PC1.1 0x0061BE60 PC1.0 0x0061C100 XB1.0 ?.
inline float HighProcess::GetAwarePlayerTimer()
{
    return fAwarePlayerTimer;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00629830 XB1.2.1 0x823E49D8 PC1.2 0x00629610 PC1.1 0x0061BE90 PC1.0 0x0061C130 XB1.0 ?.
inline void HighProcess::SetBreathTimer(float afTimer)
{
    fBreathTimer = afTimer;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00629840 XB1.2.1 0x823E49D0 PC1.2 0x00629620 PC1.1 0x0061BEA0 PC1.0 0x0061C140 XB1.0 ?.
inline float HighProcess::GetBreathTimer()
{
    return fBreathTimer;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00629850 XB1.2.1 0x823E47B0 PC1.2 0x00629630 PC1.1 0x0061BEB0 PC1.0 0x0061C150 XB1.0 ?.
inline void HighProcess::SetPackageEndTimerValue(float fTime)
{
    fScriptPackageEndTime = fTime;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00629860 XB1.2.1 0x823E47A8 PC1.2 0x00629640 PC1.1 0x0061BEC0 PC1.0 0x0061C160 XB1.0 ?.
inline float HighProcess::GetPackageEndTimerValue()
{
    return fScriptPackageEndTime;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00629880 XB1.2.1 0x823E4848 PC1.2 0x00629660 PC1.1 0x0061BEE0 PC1.0 0x0061C180 XB1.0 ?.
inline bool HighProcess::GetMovementStoped()
{
    return bStop;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006298A0 XB1.2.1 0x823E4A10 PC1.2 0x00629680 PC1.1 0x0061BF00 PC1.0 0x00895B60 XB1.0 ?.
inline WadingWaterData* HighProcess::GetWadingWaterData()
{
    return pWadingWater;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006298D0 XB1.2.1 0x823E4958 PC1.2 0x006296B0 PC1.1 0x0061BF30 PC1.0 0x0061C1C0 XB1.0 ?.
inline bool HighProcess::GetWaitingforLipFile()
{
    return bWaitingForLipFile;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006298E0 XB1.2.1 0x823E4950 PC1.2 0x006296C0 PC1.1 0x0061BF40 PC1.0 0x0061C1D0 XB1.0 ?.
inline void HighProcess::SetWaitingforLipFile(bool abflag)
{
    bWaitingForLipFile = abflag;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006298F0 XB1.2.1 0x823E4938 PC1.2 0x006296D0 PC1.1 0x0061BF50 PC1.0 0x0061C1E0 XB1.0 ?.
inline LipSynchAnim* HighProcess::GetLipAnim()
{
    return pLipSynicAnim;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00629900 XB1.2.1 0x823E4930 PC1.2 0x006296E0 PC1.1 0x0061BF60 PC1.0 0x0061C1F0 XB1.0 ?.
inline void HighProcess::SetLipAnim(LipSynchAnim* apAnim)
{
    pLipSynicAnim = apAnim;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00629910 XB1.2.1 0x823E4948 PC1.2 0x006296F0 PC1.1 0x0061BF70 PC1.0 0x0061C200 XB1.0 ?.
inline void HighProcess::SetLipFileFailed(bool abflag)
{
    bLipFileFailed = abflag;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00629920 XB1.2.1 0x823E4940 PC1.2 0x00629700 PC1.1 0x0061BF80 PC1.0 0x0061C210 XB1.0 ?.
inline bool HighProcess::GetLipFileFailed()
{
    return bLipFileFailed;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00629950 XB1.2.1 0x823E4A08 PC1.2 0x00629730 PC1.1 0x0061BFB0 PC1.0 0x0061C240 XB1.0 ?.
inline void HighProcess::SetDetectionTimer(float aftime)
{
    fDetectionTimer = aftime;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00629990 XB1.2.1 0x823E4820 PC1.2 0x00629770 PC1.1 0x0061BFF0 PC1.0 0x0061C280 XB1.0 ?.
inline float HighProcess::GetDetectionModifier()
{
    return fDetectionModifer;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006299A0 XB1.2.1 0x823E4710 PC1.2 0x00629780 PC1.1 0x0061C000 PC1.0 0x0061C290 XB1.0 ?.
inline float HighProcess::GetDetectionModifierTimer()
{
    return fDetectionModifierTimer;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006299B0 XB1.2.1 0x823E4718 PC1.2 0x00629790 PC1.1 0x0061C010 PC1.0 0x0061C2A0 XB1.0 ?.
inline BaseProcess::FADE_STATE HighProcess::GetFadeState()
{
    return (BaseProcess::FADE_STATE)eFadeState;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006299C0 XB1.2.1 0x823E4708 PC1.2 0x006297A0 PC1.1 0x0061C020 PC1.0 0x0061C2B0 XB1.0 ?.
inline void HighProcess::SetForceRotate(bool abForceRotate)
{
    bForceRotate = abForceRotate;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006299E0 XB1.2.1 0x823E46F8 PC1.2 0x006297C0 PC1.1 0x0061C040 PC1.0 0x0061C2D0 XB1.0 ?.
inline TESObjectREFR* HighProcess::GetLastHeadTrackTarget()
{
    return (TESObjectREFR*)pLastTarget;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00629660 XB1.2.1 0x823E4750 PC1.2 0x00629440 PC1.1 0x0061BCC0 PC1.0 0x0061BF60 XB1.0 ?.
inline void HighProcess::ModNumberGuardsArresting(SInt32 ivalue)
{
    iNumberGuardsPersuing += ivalue;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006296C0 XB1.2.1 0x823E4B20 PC1.2 0x006294A0 PC1.1 0x0061BD20 PC1.0 0x0061BFC0 XB1.0 ?.
inline void HighProcess::ResetSearchChatterTimer()
{
    fIdleChatterTimer = 0.0f;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00629710 XB1.2.1 0x823E4860 PC1.2 0x006294F0 PC1.1 0x0061BD70 PC1.0 0x0061C010 XB1.0 ?.
inline TESGameSoundHandle* HighProcess::GetSoundHandle(ACTOR_SOUND_HANDLE aeType)
{
    return pSoundHandle[aeType];
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00629720 XB1.2.1 0x823E4850 PC1.2 0x00629500 PC1.1 0x0061BD80 PC1.0 0x0061C020 XB1.0 ?.
inline void HighProcess::SetSoundHandle(ACTOR_SOUND_HANDLE aeType, TESGameSoundHandle* apSound)
{
    pSoundHandle[aeType] = apSound;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00629810 XB1.2.1 0x823E4AA0 PC1.2 0x006295F0 PC1.1 0x0061BE70 PC1.0 0x0061C110 XB1.0 ?.
inline void HighProcess::ModAwarePlayerTimer(float aftime)
{
    fAwarePlayerTimer += aftime;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00629890 XB1.2.1 0x823E4838 PC1.2 0x00629670 PC1.1 0x0061BEF0 PC1.0 0x0061C190 XB1.0 ?.
inline void HighProcess::ClearMovementStoped()
{
    bStop = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006298B0 XB1.2.1 0x823E48A0 PC1.2 0x00629690 PC1.1 0x0061BF10 PC1.0 0x0061C1A0 XB1.0 ?.
inline void HighProcess::SetHorseClearTimer()
{
    fTalkTimer = 0.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00629930 XB1.2.1 0x823E4B38 PC1.2 0x00629710 PC1.1 0x0061BF90 PC1.0 0x0061C220 XB1.0 ?.
inline void HighProcess::ResetSearchTimer()
{
    fEvaluateAquireTimer = 0.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006298C0 XB1.2.1 0x823E4920 PC1.2 0x006296A0 PC1.1 0x0061BF20 PC1.0 0x0061C1B0 XB1.0 ?.
inline void HighProcess::ResetEncumbrance()
{
    fCurrentEncumbrance = -1.0f;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00629870 XB1.2.1 0x823E46D0 PC1.2 0x00629650 PC1.1 0x0061BED0 PC1.0 0x0061C170 XB1.0 ?.
inline void HighProcess::SetAnimationActiveFlag(bool abflag)
{
    bactivateAnim = abflag;
}

extern SettingT<GameSettingCollection> fDetectionActionTimer;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00629980 XB1.2.1 0x823E4828 PC1.2 0x00629760 PC1.1 0x0061BFE0 PC1.0 0x0061C270 XB1.0 ?.
inline void HighProcess::SetDetectionModifierTimer()
{
    fDetectionModifierTimer = fDetectionActionTimer.uValue.f;
}

#endif
