// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Pathfinding/PathAvoider.h).
#ifndef OBLIVION_PATHAVOIDER_H
#define OBLIVION_PATHAVOIDER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "TESShared/Settings/Setting.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTime.h"
#include "Types.h"

// Enum src: OR PDB
// Type location src: inferred.
enum AVOID_STATE
{
    AVOIDING_NONE = 0,
    AVOIDING_CHECKINGOBSTACLE = 1,
    AVOIDING_OBSTACLE = 2,
    AVOIDING_LEFTANGLE = 3,
    AVOIDING_RIGHTANGLE = 4,
    AVOIDING_WAITING = 5,
    AVOIDING_FORCENEWPATH = 6,
    AVOIDING_FAILED = 7,
    AVOID_STATE_COUNT = 8,
};

class Actor;

class NiNode;
class TESObjectREFR;
class MobileObject;
class hkAabbPhantom;
struct AVOID_BOX_DATA;

// Type location src: inferred.
// CLASS AVOID_HIT_DATA. Name src: OR PDB
struct AVOID_HIT_DATA
{
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Clear() { memset(this, 0, sizeof(*this)); }

    TESObjectREFR* pAvoidDoor;                   // 00. Name src: OR PDB
    Actor* pAvoidActor;                   // 04. Name src: OR PDB
    bool bDanger;                     // 08. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS PathAvoider. Name src: OR PDB
class PathAvoider
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00680F30 XB1.2.1 0x82437110 PC1.2 0x006808C0 PC1.1 0x0066ABD0 PC1.0 0x0066AF60 XB1.0 ?.
    static class hkAvoidBox* GetActorAvoidBox(class Actor* apMobile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00680EE0 XB1.2.1 0x82437360 PC1.2 0x00680870 PC1.1 0x0066AA40 PC1.0 0x0066ADD0 XB1.0 ?.
    static bool GetActorUsesSmartAvoidance(Actor* actor);
    // GLOBAL PC1.2.1 0x00B15748 XB1.2.1 ? PC1.2 0x00B15748 PC1.1 0x00AFE8EC PC1.0 0x00AE50B0 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bDisableAvoidance;
    // GLOBAL PC1.2.1 0x00B15750 XB1.2.1 ? PC1.2 0x00B15750 PC1.1 0x00AFE8D4 PC1.0 0x00AE5098 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bDebugAvoidance;
    // FUNCTION PC1.2.1 F0x00538B60 XB1.2.1 ? PC1.2 F0x00538B70 PC1.1 0x0066AAF0 PC1.0 0x0066AE80 XB1.0 ?.
    ~PathAvoider();
    // FUNCTION PC1.2.1 0x00680DC0 XB1.2.1 ? PC1.2 0x00680750 PC1.1 0x0066AA90 PC1.0 0x0066AE20 XB1.0 ?.
    PathAvoider();
    // Sets the debug draw node, keeping a reference.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00680E20 XB1.2.1 ? PC1.2 0x006807B0 PC1.1 0x0066AB80 PC1.0 0x0066AF10 XB1.0 ?.
    void SetDrawNode(NiNode* apNode);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00680C90 XB1.2.1 ? PC1.2 0x00680620 PC1.1 0x0066A900 PC1.0 0x0066AC50 XB1.0 ?.
    void InitAvoidData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00680CB0 XB1.2.1 ? PC1.2 0x00680640 PC1.1 0x0066A920 PC1.0 0x0066AC70 XB1.0 ?.
    AVOID_STATE GetAvoidState();
    // Folded member getters (used by Main::DisplayDebugText). Names inferred from the members.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00680CC0 XB1.2.1 ? PC1.2 0x00680650 PC1.1 F0x004A1F90 PC1.0 F0x004A20C0 XB1.0 ?.
    float GetWaitTime();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004A9720 XB1.2.1 ? PC1.2 F0x0065A6E0 PC1.1 F0x00646110 PC1.0 F0x004A20D0 XB1.0 ?.
    float GetAngleTime();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00680CF0 XB1.2.1 ? PC1.2 0x00680680 PC1.1 F0x004A1FA0 PC1.0 F0x004A20E0 XB1.0 ?.
    float GetAvoidTime();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00680D10 XB1.2.1 ? PC1.2 0x006806A0 PC1.1 0x0066A940 PC1.0 0x0066ACC0 XB1.0 ?.
    float GetTargetAngle();
    // Setters. Names src: inferred.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0046CAF0 XB1.2.1 ? PC1.2 F0x0046C9F0 PC1.1 F0x004665B0 PC1.0 F0x0066AC80 XB1.0 ?.
    void SetAvoidState(AVOID_STATE aeState);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00680D20 XB1.2.1 ? PC1.2 0x006806B0 PC1.1 F0x0068B360 PC1.0 0x0066AD30 XB1.0 ?.
    void SetLastAvoidAngle(float afAngle);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00680CD0 XB1.2.1 ? PC1.2 0x00680660 PC1.1 F0x007042D0 PC1.0 F0x0066AC90 XB1.0 ?.
    void SetWaitTime(float afTime);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00680CE0 XB1.2.1 ? PC1.2 0x00680670 PC1.1 F0x0068B340 PC1.0 0x0066ACA0 XB1.0 ?.
    void SetAngleTime(float afTime);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00680D00 XB1.2.1 ? PC1.2 0x00680690 PC1.1 0x0066A930 PC1.0 0x0066ACB0 XB1.0 ?.
    void SetAvoidTime(float afTime);
    // Wraps the angle into [0, 2pi).
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00680E70 XB1.2.1 0x82437040 PC1.2 0x00680800 PC1.1 0x0066A950 PC1.0 0x0066ACD0 XB1.0 ?.
    void SetTargetAngle(float afAngle);
    // Stores the heading of an actor, or zero.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00680D30 XB1.2.1 0x824370A8 PC1.2 0x006806C0 PC1.1 0x0066A9B0 PC1.0 0x0066AD40 XB1.0 ?.
    void SetLastActorAngle(class Actor* apMobile);
    // Fills the hit data for a mobile object.
    // Clears and recalculates the hit data.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00681D90 XB1.2.1 ? PC1.2 0x00681720 PC1.1 0x0066B960 PC1.0 0x0066BCF0 XB1.0 ?.
    bool CollectAvoidanceData(class Actor* apMobile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00681DF0 XB1.2.1 0x82437410 PC1.2 0x00681780 PC1.1 0x0066B9C0 PC1.0 0x0066BD50 XB1.0 ?.
    void UpdateAvoidance(class Actor* apActor, class WaypointNode* apGoalNode);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00680D60 XB1.2.1 0x8243D3F8 PC1.2 0x006806F0 PC1.1 0x0066A9E0 PC1.0 0x0066AD70 XB1.0 ?.
    bool ClearLastDoor();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00681050 XB1.2.1 0x82437B18 PC1.2 0x006809E0 PC1.1 0x0066AD00 PC1.0 0x0066B090 XB1.0 ?.
    bool HandleRefAvoidance(class Actor* apActor);

protected:
    NiPointer<NiNode> spDrawNode;   // 00. Name src: OR PDB
    TESObjectREFR* pLastDoor;       // 04. Name src: OR PDB
    NiTime fDoorTime;               // 08. Name src: OR PDB
    char cState;                   // 0C. Name src: OR PDB
    char cLastState;               // 0D. Name src: OR PDB
public:
    UInt8 pad0E[2];                 // 0E. Name src: inferred
protected:
    float fLastAvoidAngle;          // 10. Name src: OR PDB
    float fLastActorAngle;          // 14. Name src: OR PDB
    float fTargetAngle;             // 18. Name src: OR PDB
    float fWaitTime;                // 1C. Name src: OR PDB
    float fAngleTime;               // 20. Name src: OR PDB
    float fAvoidTime;               // 24. Name src: OR PDB
    AVOID_HIT_DATA HitData;         // 28. Name src: OR PDB
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006814B0 XB1.2.1 0x82438608 PC1.2 0x00680E40 PC1.1 0x0066B280 PC1.0 0x0066B610 XB1.0 ?.
    static bool IsRefInTheWay(class Actor* apActor, TESObjectREFR* apRef, float afHeightPercent);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00681A60 XB1.2.1 0x82438190 PC1.2 0x006813F0 PC1.1 0x0066B640 PC1.0 0x0066B9D0 XB1.0 ?.
    static bool CalcHitData(class Actor* apActor, AVOID_HIT_DATA& aData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00680F60 XB1.2.1 0x82437168 PC1.2 0x006808F0 PC1.1 0x0066AC00 PC1.0 0x0066AF90 XB1.0 ?.
    static void CalcAvoidBoxData(class Actor* apActor, AVOID_BOX_DATA& aData);
};

#endif
