// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/BaseProcess.h).
#ifndef OBLIVION_BASEPROCESS_H
#define OBLIVION_BASEPROCESS_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTime.h"
#include <stdio.h>
#include <string.h>
#include "TESShared/ActorValue.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/Magic/MagicSystem.h"
#include "Types.h"
// Enum src: OR PDB
// Type location src: inferred.
enum KNOCK_STATE_ENUM
{
    KNOCK_STATE_NORMAL = 0,
    KNOCK_STATE_EXPLODE = 1,
    KNOCK_STATE_EXPLODE_LEAD_IN = 2,
    KNOCK_STATE_OUT = 3,
    KNOCK_STATE_OUT_LEAD_IN = 4,
    KNOCK_STATE_QUEUED = 5,
    KNOCK_STATE_GET_UP = 6,
};

// Enum src: OR PDB
// Type location src: inferred.
enum ACTOR_SOUND_HANDLE
{
    ACTOR_SOUND_HANDLE_VOICE = 0,
    ACTOR_SOUND_HANDLE_TORCH = 1,
    ACTOR_SOUND_HANDLE_COUNT = 2,
};

class BSShaderPPLightingProperty;
class ActiveEffect;
class TESTopic;
class ArrowProjectile;
class MagicItem;
class TESPackage;
class TESGameSoundHandle;
class TESObjectREFR;
class Creature;
class WadingWaterData;
class PathLow;
class PathHigh;
class TESObjectWEAP;

struct ObjectstoAquire;
class LipSynchAnim;
class MagicTarget;
class TESBoundObject;
class FurnitureMark;

class ItemChange;

class Animation;
class BipedAnim;
class NiAVObject;

class BSBound;
class Actor;

// Detection entry of a process.
// Type location src: inferred.
// CLASS DetectionState. Name src: OR PDB
struct DetectionState
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    DetectionState() : pActor(0), eDetectionLevel(DETECTION_LOST), bLineofSight(false), iLevel(0) {}

    Actor* pActor;          // 00. Name src: OR PDB
    DETECTION_LEVEL eDetectionLevel; // 04. Name src: OR PDB
    bool bLineofSight;      // 08. Name src: OR PDB
    UInt8 pad09[3];         // 09. Name src: inferred
    SInt32 iLevel;          // 0C. Name src: OR PDB
};

class BSAnimGroupSequence;

class TESForm;

class Actor;

class NiPoint3;

class NiAVObject;

class NiNode;

class TESObjectREFR;

class TESPackage;

class MagicTarget;
class TESBoundObject;
class FurnitureMark;

class TESWorldSpace;

class Crime;

class bhkCharacterController;

class BSFaceGenAnimationData;

class MobileObject;

class TESObjectCELL;

class MagicCaster;

class SpellItem;

class TESActorBase;

class TESGameSoundHandle;
class TESEffectShader;
class NiProperty;
class MessageHandler;

// Type location src: OR PDB.
// CLASS BaseProcess. Name src: EXE
class BaseProcess
{
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum HEAD_TRACK_TYPE
    {
        HEAD_TRACK_TYPE_DEFAULT = 0,
        HEAD_TRACK_TYPE_ACTION = 1,
        HEAD_TRACK_TYPE_SCRIPT = 2,
        HEAD_TRACK_TYPE_COMBAT = 3,
        HEAD_TRACK_TYPE_DIALOG = 4,
        HEAD_TRACK_TYPE_COUNT = 5,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum FADE_STATE
    {
        FADE_NORMAL = 0,
        FADE_IN = 1,
        FADE_OUT = 2,
        FADE_TELEPORT_IN = 3,
        FADE_TELEPORT_OUT = 4,
        FADE_OUT_DISABLE = 5,
        FADE_OUT_DELETE = 6,
    };
    // FUNCTION PC1.2.1 0x0060CD90 XB1.2.1 ? PC1.2 0x0060CBC0 PC1.1 0x005FC9F0 PC1.0 0x005FCAC0 XB1.0 ?.
    BaseProcess();
    // Defined in Process.cpp.
    // FUNCTION PC1.2.1 0x0060CDA0 XB1.2.1 ? PC1.2 0x0060CBD0 PC1.1 0x005FCAC0 PC1.0 0x005FCB80 XB1.0 ?.
    virtual ~BaseProcess();                                      // 000
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0060CDB0 XB1.2.1 0x8239DCF8 PC1.2 0x0060CBE0 PC1.1 0x005FCAD0 PC1.0 0x005FCB90 XB1.0 ?.
    virtual void Copy(BaseProcess* apProcess);                     // 001
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual PROCESS_TYPE GetProcessLevel(void) { return PROCESS_TYPE_HIGH; } // 002
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void Update(MobileObject* apRef);               // 004
    // Name src: EXE.
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void Update(MobileObject* apRef, float fTimeDelta);                // 003
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void UpdateMissedPackages(MobileObject* apRef, bool abActionflag) // 005
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00725DA0 XB1.2.1 ? PC1.2 F0x00584650 PC1.1 F0x005FCAB0 PC1.0 F0x00577CD0 XB1.0 ?.
    virtual bool CheckforNewPackage(class Actor * apActor,bool abFlag) { return false; } // 006
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetLastTimeProcessed(float afTime) // 007
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void ComputeLastTimeProcessed(void) // 008
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool IsWandering(void) { return false; } // 009
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006BF3D0 XB1.2.1 ? PC1.2 F0x0060CEF0 PC1.1 F0x006EFB20 PC1.0 F0x008155C0 XB1.0 ?.
    virtual float GetLastTimeProcessed(void) { return 0.0f; } // 00A
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual UInt32 GetLastDateProcessed(void) { return 0; } // 00B
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetLastDateProcessed(unsigned int aiDate) // 00C
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual SInt32 GetProcessedDay() { return 0; } // 00D
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual SInt32 GetProcessedMonth() { return 0; } // 00E
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual SInt32 GetProcessedYear() { return 0; } // 00F
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetPackageEvaluateHour(SInt32 iHour) // 010
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual SInt32 GetPackageEvaluateHour() { return 0; } // 011
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetupSpecialIdle(class Actor * apActor) // 012
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void SetLastSeenLocation(void) // 013
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual MagicItem* GetCurrentPackageSpell(void) { return 0; } // 014
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetCurrentPackageSpell(class MagicItem * apSpell) // 015
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void PerformOneRoundofCombat(class Actor * apActor,SInt32 iaRounds) // 016
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void ClearFaceAnimationData(void) // 017
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void UpdateHealthBar(class Actor * apActor) // 018
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool GetDoneOnce(void) { return 0; } // 019
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetDoneOnce(bool abflag) // 01A
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00725DA0 XB1.2.1 ? PC1.2 F0x00584650 PC1.1 F0x005FCAB0 PC1.0 F0x00577CD0 XB1.0 ?.
    virtual bool ProcessActivateOneHour(class Actor * apActor,float fDelta) { return false; } // 01B
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0060CFE0 XB1.2.1 ? PC1.2 0x0060CE00 PC1.1 0x005FCA00 PC1.0 0x005FCAD0 XB1.0 ?.
    virtual NiPoint3 GetCurrentDestinationCoordinate(Actor* apActor, bool abInterrupt);           // 01C
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004943A0 XB1.2.1 ? PC1.2 F0x0060CE30 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
    virtual TESObjectCELL* GetCurrentDestinationCell(class Actor * apActor) { return 0; } // 01D
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004943A0 XB1.2.1 ? PC1.2 F0x0060CE30 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
    virtual TESWorldSpace* GetCurrentDestinationWorldSpace(class Actor * apActor) { return 0; } // 01E
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0060D0B0 XB1.2.1 ? PC1.2 0x006F0930 PC1.1 0x005FCA30 PC1.0 0x00759980 XB1.0 ?.
    virtual float GetCurrentDestinationRadius(Actor* apActor);                          // 01F
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void ProcessRemoveWorn(class Actor * apActor,bool bInterateindex) // 020
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
    virtual void CreateFollowforEscort(class Actor * apActor,class TESPackage * apEscort,bool abCheck) // 021
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool GetDetectAlert(void) { return 0; } // 022
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetDetectAlert(bool abflag) // 023
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void RandomlyPlaySpecialIdles(class Actor * apActor) // 024
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void ResetSearchTimer(void) // 025
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void ModEssentialDownTimer(void) // 026
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006BF3D0 XB1.2.1 ? PC1.2 F0x0060CEF0 PC1.1 F0x006EFB20 PC1.0 F0x008155C0 XB1.0 ?.
    virtual float GetEssentialDownTimer(void) { return 0.0f; } // 027
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetEssentialDownTimer(float afvalue) // 028
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void ResetSearchChatterTimer(void) // 029
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0060D010 XB1.2.1 ? PC1.2 0x008AD3F0 PC1.1 0x006DDD70 PC1.0 0x006DDDB0 XB1.0 ?.
    virtual DetectionState* InsertIntoDetectionList(Actor* apactor, DETECTION_LEVEL aedetect, bool abLineSight, SInt32 aiLevel); // 02A
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool GetPickpocketed(void) { return 0; } // 02B
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetPickpocketed(bool abflag) // 02C
    {
    }
#if OBLIVION_VERSION >= OBLIVION_1_2_0214  // virtual added by 1.2 (HighProcess slot 0x2D; 1.1 slots shift down by one)
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 - PC1.0 - XB1.0 -.
    virtual void RemoveActorFromDeadList(Actor* apActor) // 02D
    {
    }
#endif
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void ClearPathSystem(class Actor * apActor) // 02E
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetCurrentActionComplete(bool) // 02F
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool GetCurrentActionComplete(void) { return true; } // 030
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetCurrentMovementComplete(bool) // 031
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool GetCurrentMovementComplete(void) { return 1; } // 032
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual TESObjectREFR* GetTarget(void) { return 0; } // 033
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetTarget(class TESObjectREFR *) // 034
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual TESObjectREFR* GetDoor() { return NULL; } // 035
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetDoor(class TESObjectREFR * apdoor) // 036
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetAquireObject(ObjectstoAquire* apaquire) // 037
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual ObjectstoAquire* GetSavedAquireObject(void) { return 0; } // 038
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetSavedAquireObject(ObjectstoAquire* apobject) // 039
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004943A0 XB1.2.1 ? PC1.2 F0x0060CE30 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
    virtual BSFaceGenAnimationData* GetFaceAnimationData(class Actor * apActor) { return 0; } // 03A face animation data
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004943A0 XB1.2.1 ? PC1.2 F0x0060CE30 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
    virtual ItemChange* GetCurrentWeapon(bool bworn) { return 0; } // 03B
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004943A0 XB1.2.1 ? PC1.2 F0x0060CE30 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
    virtual ItemChange* GetCurrentTorch(bool bworn) { return 0; } // 03C
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004943A0 XB1.2.1 ? PC1.2 F0x0060CE30 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
    virtual ItemChange* GetCurrentAmmo(bool bworn) { return 0; } // 03D equipped ammo
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004943A0 XB1.2.1 ? PC1.2 F0x0060CE30 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
    virtual ItemChange* GetCurrentShield(bool bworn) { return 0; } // 03E
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual SInt32 GetNumberOfItemsActivated() { return 0; } // 03F
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetNumberOfItemsActivated(int aiNumber) // 040
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00725DA0 XB1.2.1 ? PC1.2 F0x00584650 PC1.1 F0x005FCAB0 PC1.0 F0x00577CD0 XB1.0 ?.
    virtual bool SetCurrentWeapon(ItemChange*, NiNode* ap3D) { return false; } // 041
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006FE080 XB1.2.1 ? PC1.2 F0x00401230 PC1.1 F0x006D2060 PC1.0 F0x00401500 XB1.0 ?.
    virtual bool SetCurrentTorch(class ItemChange *) { return false; } // 042
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006FE080 XB1.2.1 ? PC1.2 F0x00401230 PC1.1 F0x006D2060 PC1.0 F0x00401500 XB1.0 ?.
    virtual bool SetCurrentAmmo(class ItemChange *) { return false; } // 043
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006FE080 XB1.2.1 ? PC1.2 F0x00401230 PC1.1 F0x006D2060 PC1.0 F0x00401500 XB1.0 ?.
    virtual bool SetCurrentShield(class ItemChange *) { return false; } // 044
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006FE080 XB1.2.1 ? PC1.2 F0x00401230 PC1.1 F0x006D2060 PC1.0 F0x00401500 XB1.0 ?.
    virtual bool SetArrowBone(class Animation * apAnim) { return false; } // 045
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004943A0 XB1.2.1 ? PC1.2 F0x0060CE30 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
    virtual NiNode* GetWeaponBone(BipedAnim* apBiped) { return 0; } // 046 weapon node
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004943A0 XB1.2.1 ? PC1.2 F0x0060CE30 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
    virtual NiNode* GetTorchBone(BipedAnim* apBiped) { return 0; } // 047
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004943A0 XB1.2.1 ? PC1.2 F0x0060CE30 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
    virtual NiNode* GetShieldBone(BipedAnim* apBiped) { return 0; } // 048 shield node
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004943A0 XB1.2.1 ? PC1.2 F0x0060CE30 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
    virtual NiNode* GetSheathedWeaponBone(BipedAnim* apBiped) { return 0; } // 049
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004943A0 XB1.2.1 ? PC1.2 F0x0060CE30 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
    virtual NiNode* GetQuiverBone(BipedAnim* apBiped) { return 0; } // 04A quiver
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004943A0 XB1.2.1 ? PC1.2 F0x0060CE30 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
    virtual NiNode* GetArrowBone(BipedAnim* apBiped) { return 0; } // 04B
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004943A0 XB1.2.1 ? PC1.2 F0x0060CE30 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
    virtual NiNode* GetRightWeaponBone(BipedAnim* apBiped) { return 0; } // 04C
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004943A0 XB1.2.1 ? PC1.2 F0x0060CE30 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
    virtual NiNode* GetLeftWeaponBone(BipedAnim* apBiped) { return 0; } // 04D
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool IsCurrentWeaponBow(void) { return 0; } // 04E
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool IsCurrentWeaponStaff(void) { return 0; } // 04F
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool GetLockedLocation(void) { return 0; } // 050
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetLockedLocation(bool bflag) // 051
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool GetIsAggressor(void) { return 0; } // 052
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetIsAggressor(bool abflag) // 053
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x005E1850 XB1.2.1 ? PC1.2 F0x0060CEE0 PC1.1 F0x005D6250 PC1.0 F0x007C8D20 XB1.0 ?.
    virtual void ForceWeaponDrawnSheathed(bool abDrawn,class BipedAnim * apBiped,class Animation * apAnim,class Actor * apActor) // 054
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetItemBeingUsed(class TESBoundObject * apobject) // 055
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void CreateFollownoEscort(class Actor * apActor,bool abflag) // 056
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006BF3D0 XB1.2.1 ? PC1.2 F0x0060CEF0 PC1.1 F0x006EFB20 PC1.0 F0x008155C0 XB1.0 ?.
    virtual float GetAwarePlayerTimer(void) { return 0.0f; } // 057
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void ModAwarePlayerTimer(float aftime) // 058
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetCombatDelayFadeTimer(float afvalue) // 059
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006BF3D0 XB1.2.1 ? PC1.2 F0x0060CEF0 PC1.1 F0x006EFB20 PC1.0 F0x008155C0 XB1.0 ?.
    virtual float GetCombatDelayFadeTimer(void) { return 0.0f; } // 05A
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void AddTalkedtoActor(Actor* apActor) // 05B
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0060D040 XB1.2.1 ? PC1.2 0x0060CE40 PC1.1 0x005FCA40 PC1.0 0x005FCB10 XB1.0 ?.
    virtual float GetPotentialThreatDamage(Actor* apActor, Actor* apTarget);      // 05C
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual TESPackage* GetRunOncePackage(void) { return 0; } // 05D
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetRunOncePackage(class TESPackage * apPack) // 05E
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0060D020 XB1.2.1 0x827DFCC8 PC1.2 F0x006125C0 PC1.1 0x006E0950 PC1.0 0x00668B20 XB1.0 ?.
    virtual void SetProcedureIndexRunning(SInt32 aiNewIndex);                           // 05F
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004B2460 XB1.2.1 ? PC1.2 F0x0046C940 PC1.1 F0x0077DD90 PC1.0 F0x007FF000 XB1.0 ?.
    virtual SInt32 GetProcedureIndexPackingRunning() { return iCurrentProcedureIndex; } // 060
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00452A60 XB1.2.1 ? PC1.2 F0x0053AEB0 PC1.1 F0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.
    virtual TESPackage* GetPackageThatIsRunning() { return pCurrentPackage; } // 061
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0060D030 XB1.2.1 0x8239E7E8 PC1.2 0x0060CE50 PC1.1 0x005FCA50 PC1.0 0x005FCB00 XB1.0 ?.
    virtual void AddToProcedureIndexRunning(Actor* actor, SInt32 aiNumber);              // 062
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0060D860 XB1.2.1 0x82886AE0 PC1.2 0x0060D6A0 PC1.1 0x005FD430 PC1.0 0x005FD500 XB1.0 ?.
    virtual NiPointer<bhkCharacterController> GetCharController(); // 063
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0060D880 XB1.2.1 0x8239E7D0 PC1.2 0x0060D6C0 PC1.1 0x005FD450 PC1.0 0x005FD520 XB1.0 ?.
    virtual void SetCharController(NiPointer<bhkCharacterController> controller); // 064
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void EndMoveMessage(class Actor * apActor) // 065
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x005E1850 XB1.2.1 ? PC1.2 F0x0060CEE0 PC1.1 F0x005D6250 PC1.0 F0x007C8D20 XB1.0 ?.
    virtual void ProcessFollow(class Actor * apActor,bool abflag,SInt32 emovemode,bool abpursuit) // 066
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x005E1850 XB1.2.1 ? PC1.2 F0x0060CEE0 PC1.1 F0x005D6250 PC1.0 F0x007C8D20 XB1.0 ?.
    virtual void ProcessPursue(class Actor * apActor,bool abNewpackage,bool abInterateIndex,int emovemode) // 067
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void ProcessFlee(class Actor * apActor) // 068
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x005E17C0 XB1.2.1 ? PC1.2 F0x0060CEA0 PC1.1 F0x005D61E0 PC1.0 F0x007C8D30 XB1.0 ?.
    virtual void ProcessGreet(class Actor * apActor,class TESTopic * aptopic,bool abForceSub,bool abStop,bool abQue) // 069
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void ProcessObserveCombat(class Actor * apActor) // 06A
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void ProcessGreetDead(class Actor * apActor) // 06B
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void ProcessGetUpOneHour(class Actor * apActor) // 06C
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006FDFF0 XB1.2.1 ? PC1.2 F0x00986350 PC1.1 F0x00905740 PC1.0 F0x00905580 XB1.0 ?.
    virtual bool SitOrSleep(class Actor * apActor) { return true; } // 06D
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual WadingWaterData* GetWadingWaterData(void) { return 0; } // 06E
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void RemoveDetectionActor(class Actor * apActor) // 06F
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetDetectionTimer(float aftimer) // 070
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00725DA0 XB1.2.1 ? PC1.2 F0x00584650 PC1.1 F0x005FCAB0 PC1.0 F0x00577CD0 XB1.0 ?.
    virtual bool GetLineSightonActor(Actor* apActor, Actor* apTarget) { return false; } // 071
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004943A0 XB1.2.1 ? PC1.2 F0x0060CE30 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
    virtual SInt32 GetDetectionActor(class Actor * apActor) { return 0; } // 072
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool GetTalkingtoPC(void) { return 0; } // 073
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetTalkingtoPC(bool abflag) // 074
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void UpdateFollowers(class Actor * apActor,float afDelta) // 075
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D040 XB1.2.1 ? PC1.2 F0x0060CE40 PC1.1 F0x005FCA40 PC1.0 F0x005FCB10 XB1.0 ?.
    virtual float GetEmotionsDispostion(class Actor * apActor,class TESObjectREFR * apRef) { return 0.0f; } // 076
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual DIALOGUE_EMOTION GetLastSpeakingEmotion(void) const { return DE_NEUTRAL; } // 077
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetLastSpeakingEmotion(DIALOGUE_EMOTION aeEmotion) // 078
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void EvaluateDetection(class Actor * apActor,float fnumber) // 079
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006BF3D0 XB1.2.1 ? PC1.2 F0x0060CEF0 PC1.1 F0x006EFB20 PC1.0 F0x008155C0 XB1.0 ?.
    virtual float GetDetectionTimer(void) { return 0.0f; } // 07A
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void ReduceDetectionTimer(void) // 07B
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetBreathTimer(float afTimer) // 07C
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0060CFD0 XB1.2.1 0x8239E7A0 PC1.2 0x0060CDF0 PC1.1 0x005FD420 PC1.0 0x005FD4F0 XB1.0 ?.
    virtual float GetBreathTimer();                                      // 07D
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetSurfacing(bool abVal) // 07E
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool GetSurfacing() { return false; } // 07F
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool GetGreetingFlag(void) { return 0; } // 080
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetGreetingFlag(bool abFlag) // 081
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006BF3D0 XB1.2.1 ? PC1.2 F0x0060CEF0 PC1.1 F0x006EFB20 PC1.0 F0x008155C0 XB1.0 ?.
    virtual float GetSoundDelay(void) { return 0.0f; } // 082
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetSoundDelay(float afDelay) // 083
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool GetAlert(void) { return 0; } // 084
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetAlert(bool abflag) // 085
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0047CFC0 XB1.2.1 ? PC1.2 F0x00987960 PC1.1 F0x007DEE20 PC1.0 F0x00772FD0 XB1.0 ?.
    virtual ItemChange* CreateWeaponAquireList(class Actor * apActor,PACKAGE_OBJECT_TYPE aeType) { return 0; } // 086
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void ClearAquireList(void) // 087
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006BF3D0 XB1.2.1 ? PC1.2 F0x0060CEF0 PC1.1 F0x006EFB20 PC1.0 F0x008155C0 XB1.0 ?.
    virtual float GetIdleTimer(void) { return 0.0f; } // 088
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetIdleTimer(float aftime) // 089
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0060D050 XB1.2.1 ? PC1.2 0x0060CE60 PC1.1 0x005FCA60 PC1.0 0x005FCB20 XB1.0 ?.
    virtual bool EnterCombat(Actor* apActor, Actor* apTarget, bool abSendAlarm, bool abFleeing, bool abForceFlee, bool abAggressor, char acTeam, bool abForceCombat, bool abIgnoreDefensivePackage, bool abCastSpell); // 08A
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void GuardCallforHelp(class Actor * apActor,class Actor * apCriminal) // 08B
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
    virtual void CallforHelp(Actor* apActor, Actor* pCriminal, Crime* pcrime) // 08C
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetNumberGuardsArresting(SInt32 ivalue) // 08D
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void SetActorsAnimation(class Actor * apActor,SInt32 emovemode) // 08E
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void FinishDying(class Actor * apActor) // 08F
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D060 XB1.2.1 ? PC1.2 F0x00986320 PC1.1 F0x006E7C40 PC1.0 F0x006E7DA0 XB1.0 ?.
    virtual bool ProcessStandOff(class Actor * apActor,float afradius,SInt32 emovemode) { return false; } // 090
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool IsRunningRunOnce(void) { return false; } // 091
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool IsAFollower(void) { return 0; } // 092
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetFollower(bool abflag) // 093
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool GetWaitingforLipFile(void) { return 0; } // 094
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetWaitingforLipFile(bool abflag) // 095
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetLipFileFailed(bool abflag) // 096
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool GetLipFileFailed(void) { return 0; } // 097
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual LipSynchAnim* GetLipAnim(void) { return 0; } // 098
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetLipAnim(LipSynchAnim* apAnim) // 099
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x005E17D0 XB1.2.1 ? PC1.2 F0x0060CE70 PC1.1 F0x005D61F0 PC1.0 F0x005FCB30 XB1.0 ?.
    virtual SInt32 GetActorValue(TESActorBase* apActorBase, ActorValue::Index aiWhich, Actor* apActor) { return -1; } // 09A
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0060D070 XB1.2.1 ? PC1.2 0x0060CE80 PC1.1 0x005FCA70 PC1.0 0x005FCB40 XB1.0 ?.
    virtual float GetActorFloatValue(TESActorBase* base, ActorValue::Index avCode, Actor* actor); // 09B
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
    virtual void SetActorValue(TESActorBase* base, ActorValue::Index avCode, SInt32 value); // 09D
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
    virtual void SetActorValue(TESActorBase* base, ActorValue::Index avCode, float value); // 09C
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
    virtual void MagicModActorValue(TESActorBase* apActorBase, ActorValue::Index avCode, SInt32 amount); // 09F
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
    virtual void MagicModActorValue(TESActorBase* actorBase, ActorValue::Index avCode, float amount); // 09E
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
    virtual void ScriptModActorValue(Actor* actor, ActorValue::Index avCode, SInt32 amount); // 0A1
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
    virtual void ScriptModActorValue(Actor* actor, ActorValue::Index avCode, float amount); // 0A0
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
    virtual void GameModActorValue(TESActorBase* apActorBase, ActorValue::Index avCode, SInt32 amount); // 0A3
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
    virtual void GameModActorValue(TESActorBase* actorBase, ActorValue::Index avCode, float amount); // 0A2
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void ResetEncumbrance(void) // 0A4
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void InitializeActiveEffectList(void) // 0A5
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual BSSimpleList<ActiveEffect*>* GetActiveEffectList(void) { return 0; } // 0A6
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void DestroyActiveEffectList(void) // 0A7
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
    virtual void CastAbility(class MagicCaster * apCaster,class SpellItem * apSpell,bool abLoadCast) // 0A8
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x005E1850 XB1.2.1 ? PC1.2 F0x0060CEE0 PC1.1 F0x005D6250 PC1.0 F0x007C8D20 XB1.0 ?.
    virtual void TransferDisease(class MagicCaster * apCaster,class SpellItem * apSpell,class MagicTarget * apDesiredTarget,bool abLoadCast) // 0A9
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual MagicItem* GetCurrentSpell(void) { return 0; } // 0AA
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetCurrentSpell(class MagicItem * apCurrentSpell) // 0AB
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual MagicTarget* GetDesiredTarget(void) { return 0; } // 0AC
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetDesiredTarget(MagicTarget* apDesiredTarget) // 0AD
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool GetShouldCheckMagicNode(void) { return 0; } // 0AE
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetShouldCheckMagicNode(bool abCheck) // 0AF
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0060CF50 XB1.2.1 ? PC1.2 0x0060CD80 PC1.1 0x005FCC60 PC1.0 0x005FCD20 XB1.0 ?.
    virtual UInt16 GetMoveMode();                                     // 0B0
    // Name src: inferred. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetMoveMode(UInt16 aiFlags);                         // 0B2
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void SetMoveMode(UInt16 asFlags, bool abSet);  // 0B1
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x005E1850 XB1.2.1 ? PC1.2 F0x0060CEE0 PC1.1 F0x005D6250 PC1.0 F0x007C8D20 XB1.0 ?.
    virtual void Move(MobileObject* apRef, NiPoint3 apSideVec);             // 0B3
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7030 XB1.2.1 ? PC1.2 F0x007F14D0 PC1.1 F0x00794DA0 PC1.0 0x005FCD30 XB1.0 ?.
    virtual ANIMATION_ACTION GetAnimAction();                                     // 0B4
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual BSAnimGroupSequence* GetAnimActionAnimSeq();                       // 0B5
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void SetAnimAction(ANIMATION_ACTION aeAction, BSAnimGroupSequence* apAnimSeq); // 0B6
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool CanAttack();                                       // 0B7
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006FE080 XB1.2.1 ? PC1.2 F0x00401230 PC1.1 F0x006D2060 PC1.0 F0x00401500 XB1.0 ?.
    virtual bool CanForceGreet(Actor* apActor);                           // 0B8
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual KNOCK_STATE_ENUM GetKnockState();                                     // 0B9
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetKnockState(KNOCK_STATE_ENUM aeKnockState) // 0BA
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void KnockDown(Actor* apActor) // 0BB
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x005E17C0 XB1.2.1 ? PC1.2 F0x0060CEA0 PC1.1 F0x005D61E0 PC1.0 F0x007C8D30 XB1.0 ?.
    virtual void KnockExplosion(Actor* apActor, NiPoint3 aDirection, float afMagnitude) // 0BC
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void UpdateKnockState(class Actor * apActor) // 0BD
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void ClearKnockState(class Actor * apActor) // 0BE
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool GetWantWeaponDrawn();                                      // 0BF
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetWantWeaponDrawn(bool abWantDrawn);                            // 0C0
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool GetWeaponDrawn();                                      // 0C1
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetWeaponDrawn(bool value);                            // 0C2
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
    virtual void SaveWeaponLastPos(NiPoint3 aPos);        // 0C3
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0060CF70 XB1.2.1 0x8239DF50 PC1.2 0x0060CD90 PC1.1 0x005FCC70 PC1.0 0x005FCD40 XB1.0 ?.
    virtual const NiPoint3* GetWeaponLastPos();                                  // 0C4
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void SetHorseClearTimer(void) // 0C5
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void Update3dModel(class Actor * apActor) // 0C6
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void Set3DUpdateFlag(bool aeFlag) // 0C7
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool Get3DUpdateFlag(void) { return 0; } // 0C8
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006BF3D0 XB1.2.1 ? PC1.2 F0x0060CEF0 PC1.1 F0x006EFB20 PC1.0 F0x008155C0 XB1.0 ?.
    virtual float GetWeaponScore(void) { return 0.0f; } // 0C9
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetWeaponScore(float afvalue) // 0CA
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void ClearObjectFromAquireList(UInt32 formID);                          // 0CC
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void ClearObjectFromAquireList(TESObjectREFR* ref);                     // 0CB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual TESObjectREFR* GetLastGreeted(void) { return 0; } // 0CD
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetLastGreeted(class TESObjectREFR * apRef) // 0CE
    {
    }
    // The result is a ProcessUnkCF pointer, used by value elsewhere.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004943A0 XB1.2.1 ? PC1.2 F0x0060CE30 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
    virtual TESGameSoundHandle* GetSoundHandle(ACTOR_SOUND_HANDLE aeType) { return 0; } // 0CF
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void SetSoundHandle(ACTOR_SOUND_HANDLE aeType,class TESGameSoundHandle * apSound) // 0D0
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void StopSoundHandle(ACTOR_SOUND_HANDLE aeType) // 0D1
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void StartTorchSound(class Actor * apActor) // 0D2
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool GetMovementStoped(void) { return 0; } // 0D3
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void ClearMovementStoped(void) // 0D4
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetDetectionModifier(float afvalue) // 0D5
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void SetDetectionModifierTimer(void) // 0D6
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006BF3D0 XB1.2.1 ? PC1.2 F0x0060CEF0 PC1.1 F0x006EFB20 PC1.0 F0x008155C0 XB1.0 ?.
    virtual float GetDetectionModifier(void) { return 0.0f; } // 0D7
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006BF3D0 XB1.2.1 ? PC1.2 F0x0060CEF0 PC1.1 F0x006EFB20 PC1.0 F0x008155C0 XB1.0 ?.
    virtual float GetGreetingTimer(void) { return 0.0f; } // 0D8
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetGreetingTimer(float ftimer) // 0D9
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006FE080 XB1.2.1 ? PC1.2 F0x00401230 PC1.1 F0x006D2060 PC1.0 F0x00401500 XB1.0 ?.
    virtual bool IsTalking(class Actor * apActor) { return false; } // 0DA
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual SIT_SLEEP_STATE GetSitSleepState();                                     // 0DB
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x005E1850 XB1.2.1 ? PC1.2 F0x0060CEE0 PC1.1 F0x005D6250 PC1.0 F0x007C8D20 XB1.0 ?.
    virtual void SetSitSleepState(class Actor * apActor,SIT_SLEEP_STATE aeState,class TESObjectREFR * apFurnitureRef,UInt8 acFurnitureIndex) // 0DC
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual UInt32 GetFurnitureMarkerID(void) { return 0; } // 0DD
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual TESObjectREFR* GetCurrentFurniture(void) { return 0; } // 0DE
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual UInt32 GetCurrentFurnitureIndex(void) { return 0; } // 0DF
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual FurnitureMark* GetFurnitureMarker(void) { return 0; } // 0E0
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006FE080 XB1.2.1 ? PC1.2 F0x00401230 PC1.1 F0x006D2060 PC1.0 F0x00401500 XB1.0 ?.
    virtual bool LoadDynamicIdle(class Actor * apActor) { return false; } // 0E1
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool ContinuingPackageforPC(void) { return 0; } // 0E2
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetContinuingPackage(bool abflag) // 0E3
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool IsTargetActivated(void) { return 0; } // 0E4
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetTargetActivated(bool abflag) // 0E5
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool HasBeenAttacked(void) { return 0; } // 0E6
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetBeenAttacked(bool abFlag) // 0E7
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00725DA0 XB1.2.1 ? PC1.2 F0x00584650 PC1.1 F0x005FCAB0 PC1.0 F0x00577CD0 XB1.0 ?.
    virtual bool ShouldActorRideHorse(class Actor * apActor,bool abIgnoredistance) { return false; } // 0E8
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual BSShaderPPLightingProperty* GetLightingShaderProperty(void) { return 0; } // 0E9
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetLightingShaderProperty(class BSShaderPPLightingProperty * aplight) // 0EA
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0060D080 XB1.2.1 0x8239E7C0 PC1.2 0x0060CEC0 PC1.1 0x005FCA80 PC1.0 0x005FCB50 XB1.0 ?.
    virtual float CalculateLightValue(Actor* apActor, bool LightingValueWithTorch);              // 0EB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004943A0 XB1.2.1 ? PC1.2 F0x0060CE30 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
    virtual DetectionState* GetDetectionState(class Actor *) { return 0; } // 0EC
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0047CFC0 XB1.2.1 ? PC1.2 F0x00987960 PC1.1 F0x007DEE20 PC1.0 F0x00772FD0 XB1.0 ?.
    virtual DetectionState* InsertIntoDetectionArray(Actor* apactor, DETECTION_LEVEL aedetect) { return 0; } // 0ED
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual TESObjectREFR* GetGenericLocation(void) { return 0; } // 0EE
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetGenericLocation(TESObjectREFR* apLoc) // 0EF
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void ClearCurrentDataforProcess(class Actor * apActor) // 0F0
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004943A0 XB1.2.1 ? PC1.2 F0x0060CE30 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
    virtual SInt32 GetCreatureSoul(class Creature * apCreature) { return 0; } // 0F1
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetCreatureSoul(int auiSoul) // 0F2
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetCommandingActor(class Actor * apActor) // 0F3
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual Actor* GetCommandingActor(void) { return 0; } // 0F4
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetLastBoundWeapon(class TESObjectWEAP * apBoundWeapon) // 0F5
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual TESObjectWEAP* GetLastBoundWeapon(void) { return 0; } // 0F6
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0060D090 XB1.2.1 ? PC1.2 0x0060CED0 PC1.1 0x005FCA90 PC1.0 0x005FCB60 XB1.0 ?.
    virtual bool SetupPathFinding(Actor* actor, NiPoint3 pos, TESObjectCELL* cell, TESWorldSpace* world); // 0F7
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetPackageEndTimerValue(float fTime) // 0F8
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006BF3D0 XB1.2.1 ? PC1.2 F0x0060CEF0 PC1.1 F0x006EFB20 PC1.0 F0x008155C0 XB1.0 ?.
    virtual float GetPackageEndTimerValue(void) { return 0.0f; } // 0F9
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
    virtual void SetFurniture(class TESObjectREFR * pref,unsigned char aiindex,class FurnitureMark * apMarker) // 0FA
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void RemoveAndAttachItems(class MobileObject * apMob) // 0FB
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0060D0E0 XB1.2.1 0x8239DF60 PC1.2 0x0060CF20 PC1.1 0x005FCC80 PC1.0 0x005FCD50 XB1.0 ?.
    virtual UInt16 GetSaveSize(UInt32 mask, MobileObject* actor);       // 0FC
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0060D1F0 XB1.2.1 0x8239E088 PC1.2 0x0060D030 PC1.1 0x005FCD60 PC1.0 0x005FCE30 XB1.0 ?.
    virtual void SaveGame(UInt32 mask, MobileObject* ref);      // 0FD
    // Loads the process from a save.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0060D3C0 XB1.2.1 0x8239E258 PC1.2 0x0060D200 PC1.1 0x005FCF30 PC1.0 0x005FD000 XB1.0 ?.
    virtual void LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags, MobileObject* pmob); // 0FE
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0060D780 XB1.2.1 0x8239E5C8 PC1.2 0x0060D5C0 PC1.1 0x005FD2F0 PC1.0 0x005FD3C0 XB1.0 ?.
    virtual void InitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags, MobileObject* actor); // 0FF
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0060CF80 XB1.2.1 0x8239E690 PC1.2 0x0060CDA0 PC1.1 0x005FD380 PC1.0 0x005FD450 XB1.0 ?.
    virtual void FinishInitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags, MobileObject* apObject); // 100
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0060D810 XB1.2.1 0x8239E718 PC1.2 0x0060D650 PC1.1 0x005FD3D0 PC1.0 0x005FD4A0 XB1.0 ?.
    virtual void Revert(UInt32 aiFlags, MobileObject* pmob); // 101
    virtual void CreatePathSystem() = 0;                                      // 102
    virtual PathLow* GetPathSystem() = 0;                                 // 103
    virtual PathHigh* GetPathSystemHigh() = 0;                                  // 104
    virtual bool MoveActorTowardsGoal(Actor* apActor, const NiPoint3& aDestPt, TESObjectCELL* cell, TESWorldSpace* world, float radius) = 0; // 105
    virtual bool MoveActorTowardsGoalTimeDelta(Actor* apActor, const NiPoint3& aDestPt, TESObjectCELL* cell, TESWorldSpace* world, float afDelta, float afRadius) = 0; // 106
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual TESEffectShader* GetWeaponEnchantmentVisuals(void) { return 0; } // 107
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetWeaponEnchantmentVisuals(class TESEffectShader * apEffect) // 108
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool GetShouldRefreshMagicShadersEffects(void) { return false; } // 109
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetShouldRefreshMagicShadersEffects(bool abRefresh) // 10A
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x005E1850 XB1.2.1 ? PC1.2 F0x0060CEE0 PC1.1 F0x005D6250 PC1.0 F0x007C8D20 XB1.0 ?.
    virtual void RefreshMagicShaderEffects(class Actor * apActor,bool,bool,bool) // 10B
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00607990 XB1.2.1 ? PC1.2 F0x006077C0 PC1.1 F0x005FCAA0 PC1.0 F0x005FCB70 XB1.0 ?.
    virtual float GetAlphaMult() { return 1.0f; } // 10C
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetAlphaMult(float afAlpha) // 10D
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006BF3D0 XB1.2.1 ? PC1.2 F0x0060CEF0 PC1.1 F0x006EFB20 PC1.0 F0x008155C0 XB1.0 ?.
    virtual float GetScriptRefractionPower(void) { return 0.0f; } // 10E
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetScriptRefractionPower(float afRefractPower) // 10F
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void UpdateWadingWater(class Actor * apActor) // 110
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual SInt32 GetNumberGuardsArresting() { return 0; } // 111
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void ModNumberGuardsArresting(int ivalue) // 112
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00725DA0 XB1.2.1 ? PC1.2 F0x00584650 PC1.1 F0x005FCAB0 PC1.0 F0x00577CD0 XB1.0 ?.
    virtual bool ShouldCheckFlare(class BSSimpleList<class ActiveEffect *> * apList,MagicSystem::FlareType aeFlareType) { return false; } // 113
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void SetRefreshFlareFlags(void) // 114
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0047CFC0 XB1.2.1 ? PC1.2 F0x00987960 PC1.1 F0x007DEE20 PC1.0 F0x00772FD0 XB1.0 ?.
    virtual BSSimpleList<SpellItem*>* GetLeveledSpells(class Actor * apActor,bool abIncludeDiseases) { return 0; } // 115
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetHasHealingSpells(SInt32 aiHasHealingSpell) // 116
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual SInt32 GetHasHealingSpells() { return 0; } // 117
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetHasHealingPotions(SInt32 aiHasHealingPotion) // 118
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual SInt32 GetHasHealingPotions() { return 0; } // 119
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0B0 XB1.2.1 ? PC1.2 F0x006F0930 PC1.1 F0x005FCA30 PC1.0 F0x00759980 XB1.0 ?.
    virtual float GetMagicModifier(ActorValue::Index aiWhich) { return 0.0f; } // 11A
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual BSBound* GetBSBound(void) { return 0; } // 11B bounding box
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetBSBound(class BSBound * apBound) // 11C
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetForceNextUpdate(bool abForce) // 11D
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool GetForceNextUpdate(void) { return false; } // 11E
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual BaseProcess::FADE_STATE GetFadeState(void) { return BaseProcess::FADE_NORMAL; } // 11F
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetDefaultHeadTrackTarget(class TESObjectREFR * apRef) // 120
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetActionHeadTrackTarget(class TESObjectREFR * apRef) // 121
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetScriptHeadTrackTarget(class TESObjectREFR * apRef) // 122
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetCombatHeadTrackTarget(class TESObjectREFR * apRef) // 123
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetDialogHeadTrackTarget(class TESObjectREFR * apRef) // 124
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void SetHeadTrackTarget(BaseProcess::HEAD_TRACK_TYPE aType,class TESObjectREFR * apRef) // 125
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void ClearDefaultHeadTrackTarget(void) // 126
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void ClearActionHeadTrackTarget(void) // 127
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void ClearScriptHeadTrackTarget(void) // 128
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void ClearCombatHeadTrackTarget(void) // 129
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void ClearDialogHeadTrackTarget(void) // 12A
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void ModDetectionModifierTimer(void) // 12B
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006BF3D0 XB1.2.1 ? PC1.2 F0x0060CEF0 PC1.1 F0x006EFB20 PC1.0 F0x008155C0 XB1.0 ?.
    virtual float GetDetectionModifierTimer(void) { return 0.0f; } // 12C
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void ClearAllHeadTrackTargets(void) // 12D
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void RemoveHeadTrackTarget(class TESObjectREFR * apRef) // 12E
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool CanSetDefaultHeadTrackTarget(void) { return false; } // 12F
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool CanSetActionHeadTrackTarget(void) { return false; } // 130
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool CanSetCombatHeadTrackTarget(void) { return false; } // 131
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual TESObjectREFR* GetCurrentHeadTrackTarget();                            // 133
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004943A0 XB1.2.1 ? PC1.2 0x0060CE30 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
    virtual TESObjectREFR* GetCurrentHeadTrackTarget(BaseProcess::HEAD_TRACK_TYPE arg);                          // 132
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual BaseProcess::HEAD_TRACK_TYPE GetCurrentHeadTrackType(void) { return BaseProcess::HEAD_TRACK_TYPE_DEFAULT; } // 134
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004129A0 XB1.2.1 ? PC1.2 F0x00412960 PC1.1 F0x00412330 PC1.0 F0x00415D60 XB1.0 ?.
    virtual const char* GetCurrentHeadTrackTypeString() { return ""; } // 135
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetForceRotate(bool abForceRotate) // 136
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool GetForceRotate(void) { return 0; } // 137
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual TESObjectREFR* GetLastHeadTrackTarget(void) { return 0; } // 138
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006FE080 XB1.2.1 ? PC1.2 F0x00401230 PC1.1 F0x006D2060 PC1.0 F0x00401500 XB1.0 ?.
    virtual bool IsInLastDefaultTargetArray(TESObjectREFR* apRef) { return false; } // 139
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetIsSummonedCreature(bool abValue) // 13A
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool GetIsSummonedCreature(void) { return false; } // 13B
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006BF3D0 XB1.2.1 ? PC1.2 F0x0060CEF0 PC1.1 F0x006EFB20 PC1.0 F0x008155C0 XB1.0 ?.
    virtual float GetDeathTime(void) { return 0.0f; } // 13C
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetDeathTime(float afDeathTime) // 13D
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void AddAttachedArrow(class ArrowProjectile * apArrow) // 13E
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void RemoveAttachedArrow(class ArrowProjectile * apArrow) // 13F
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void MoveAttachedArrowsToParentCell(class TESObjectREFR * apAttachedRef) // 140
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual BSSimpleList<ArrowProjectile*>* GetAttachedArrowList(void) { return 0; } // 141
    // Slots 142-15A are introduced by LowProcess and 15B by MiddleLowProcess.

    SInt32 iCurrentProcedureIndex;                       // 04. Name src: OR PDB
    TESPackage* pCurrentPackage;                // 08 current package. Name src: OR PDB
    float fPackageStartTime;                        // 0C. Name src: OR PDB
    NiTime fSystemTimeClock;                        // 10. Name src: OR PDB
};

// Enum src: OR PDB
// Type location src: inferred.
enum PROCEDURE
{
    PROCEDURE_NONE = -1,
    PROCEDURE_TRAVEL = 0,
    PROCEDURE_WANDER = 1,
    PROCEDURE_ACTIVATE = 2,
    PROCEDURE_AQUIRE = 3,
    PROCEDURE_SLEEP = 4,
    PROCEDURE_EAT = 5,
    PROCEDURE_FOLLOW = 6,
    PROCEDURE_ESCORT = 7,
    PROCEDURE_ALARM = 8,
    PROCEDURE_COMBAT = 9,
    PROCEDURE_FLEE = 10,
    PROCEDURE_YIELD = 11,
    PROCEDURE_DIALOGUE = 12,
    PROCEDURE_WAIT = 13,
    PROCEDURE_TRAVEL_TARGET = 14,
    PROCEDURE_PURSUE = 15,
    PROCEDURE_GREET = 16,
    PROCEDURE_CREATE_FOLLOW = 17,
    PROCEDURE_OBSERVE_COMBAT = 18,
    PROCEDURE_OBSERVE_DIALOGUE = 19,
    PROCEDURE_GREET_DEAD = 20,
    PROCEDURE_WARN = 21,
    PROCEDURE_GET_UP = 22,
    PROCEDURE_MOUNT_HORSE = 23,
    PROCEDURE_DISMOUNT_HORSE = 24,
    PROCEDURE_DO_NOTHING = 25,
    PROCEDURE_CAST_SPELL = 26,
    PROCEDURE_AIM = 27,
    PROCEDURE_NOTIFY = 28,
    PROCEDURE_ACCOMPANY = 29,
    PROCEDURE_USE_ITEM_AT = 30,
    PROCEDURE_FEED = 31,
    PROCEDURE_WAIT_AMBUSH = 32,
    PROCEDURE_SURFACE = 33,
    PROCEDURE_WAIT_FOR_SPELL = 34,
    PROCEDURE_CHOOSE_CAST = 35,
    PROCEDURE_FLEE_NON_COMBAT = 36,
    PROCEDURE_REMOVE_WORN_ITEMS = 37,
    PROCEDURE_SEARCH = 38,
    PROCEDURE_CLEAR_MOUNT_POSITION = 39,
    PROCEDURE_SUMMON_DEFEND = 40,
    PROCEDURE_MOVEMENT_BLOCKED_WAIT = 41,
    PROCEDURE_UNEQUIP_ARMOR = 42,
    PROCEDURE_TAKE_BACK_ITEM = 43,
    PROCEDURE_DONE = 44,
    PROCEDURE_COUNT = 45,
};

// Procedure tables of the package types, indexed by procedure step.
extern PROCEDURE* Procedure_Action[40];

// Number of procedures of a package type.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0060D030 XB1.2.1 0x8239E7E8 PC1.2 0x0060CE50 PC1.1 0x005FCA50 PC1.0 0x005FCB00 XB1.0 ?.
inline void BaseProcess::AddToProcedureIndexRunning(Actor* apActor, SInt32 ainumb)
{
    iCurrentProcedureIndex += ainumb;
}

#endif
