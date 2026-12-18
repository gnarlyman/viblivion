// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Pathfinding/PathHigh.cpp).
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionFilter.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkConvert.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include <hkcollide/castutil/hkWorldRayCaster.h>
#include <hkcollide/castutil/hkWorldRayCastInput.h>
#include <hkcollide/collector/raycollector/hkAllRayHitCollector.h>
#include <hkcollide/collector/raycollector/hkClosestRayHitCollector.h>
#include <hkdynamics/world/hkWorld.h>
#include <math.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Pathfinding/AStarGrid.h"
#include "Oblivion/Pathfinding/PathAvoider.h"
#include "Oblivion/Pathfinding/PathBuilder.h"
#include "Oblivion/Pathfinding/PathHigh.h"
#include "Oblivion/Pathfinding/WaypointNode.h"
#include <stdio.h>
#include "TESShared/Animation.h"
#include "TESShared/GridCell.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/Package.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TES.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESWaterForm.h"
#include "TESShared/TESWorldSpace.h"
#include <xmmintrin.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "TESShared/GlobalFunc.h"

bool CloseEnoughXY(const NiPoint3* apA, const NiPoint3* apB, float afRange);

// GLOBAL PC1.2.1 0x00B3C08C XB1.2.1 ? PC1.2 0x00B3C08C PC1.1 0x00AFEAD0 PC1.0 0x00AE5250 XB1.0 ?. Name src: OR PDB
BSSimpleList<STRAIGHT_PATH*> PathHigh::CachedStraightPaths;

// GLOBAL PC1.2.1 0x00B3C088 XB1.2.1 ? PC1.2 0x00B3C088 PC1.1 0x00AFEAA8 PC1.0 0x00AE5228 XB1.0 ?. Name src: OR PDB
bool PathHigh::bIgnoreCache;

// GLOBAL PC1.2.1 0x00B3C089 XB1.2.1 0x82AF167B PC1.2 0x00B3C089 PC1.1 0x00AFEAA9 PC1.0 0x00AE5229 XB1.0 ?. Name src: OR PDB
bool PathHigh::bAllPointsReachable;

// GLOBAL PC1.2.1 0x00B3C08A XB1.2.1 0x82AF1682 PC1.2 0x00B3C08A PC1.1 0x00AFEAAA PC1.0 0x00AE522A XB1.0 ?. Name src: OR PDB
bool PathHigh::bDrawPaths;

// GLOBAL PC1.2.1 0x00B3C094 XB1.2.1 ? PC1.2 0x00B3C094 PC1.1 0x00AFEB14 PC1.0 0x00AE5294 XB1.0 ?. Name src: OR PDB
BSSimpleList<STAND_POINT*> PathHigh::CachedStandPoints;

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void PathHigh::SetTurning(bool abSet)
{
    if (abSet) cFlags |= 0x20; else cFlags &= ~0x20;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void PathHigh::InitProgressiveData()
{
    fLastDistance = FLT_MAX; fError = 0.0f; fFailureTime = 0.0f;
}

// Defined in PathFindingDef.cpp.
extern SettingT<GameSettingCollection> fPathPointWalkTime;
extern SettingT<GameSettingCollection> fPathPointReachDistance;
extern SettingT<GameSettingCollection> fPathPointForceAngleSnapDistance;
extern SettingT<GameSettingCollection> fPathPointZDistanceAllowance;
extern SettingT<GameSettingCollection> fPathPointReachDistanceError;
extern SettingT<GameSettingCollection> fPathPointMaxAngleDeltaTurnSpeedScalar;
extern SettingT<GameSettingCollection> fPathPointFailureTimeLimit;
extern SettingT<GameSettingCollection> fPathAvoidanceTimeOut;

// Returns the heading of a direction.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00683CB0 XB1.2.1 0x8243A490 PC1.2 0x00683690 PC1.1 0x0066D740 PC1.0 0x0066DA20 XB1.0 ?.
float PathHigh::GetZAngleFromVector(const NiPoint3& aDirection)
{
    float fretangle;
    if (aDirection.y != 0.0f)
    {
        fretangle = atan(aDirection.x / aDirection.y);
        if (aDirection.y < 0.0f)
            fretangle += 3.1415927f;
    }
    else if (aDirection.x > 0.0f)
        fretangle = 1.5707964f;
    else
        fretangle = 4.712389f;
    if (fretangle < 0.0f)
    {
        fretangle += 6.2831855f;
        fretangle = fmod(fretangle, 6.2831855f);
    }
    else if (fretangle >= 6.2831855f)
        fretangle = fmod(fretangle, 6.2831855f);
    return fretangle;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00684B30 XB1.2.1 0x8243A560 PC1.2 0x00684510 PC1.1 0x0066DE90 PC1.0 0x0066E170 XB1.0 ?.
bool PathHigh::IsActorAtPoint(Actor* apActor, const NiPoint3& aPoint, float afRadius, bool abExpandRadius)
{
    bool bretval = false;
    if (apActor)
    {
        NiPoint3 loc = apActor->GetLocationOnReference();
        NiPoint3 diff;
        diff.x = loc.x - aPoint.x;
        diff.y = loc.y - aPoint.y;
        diff.z = loc.z - aPoint.z;
        bhkCharacterController* pcon = apActor->GetCharController();
        if (pcon && pcon->getState())
        {
            diff.z = 0.0f;
        }
        else
        {
            float fheight = apActor->GetHeight();
            if (fheight == 0.0f)
                fheight = 128.0f;
            float fmin = loc.z - 30.0f;
            if (aPoint.z > fmin)
            {
                float fmax = fheight + loc.z + 30.0f;
                if (aPoint.z < fmax)
                    diff.z = 0.0f;
            }
        }
        float freach = afRadius;
        if (abExpandRadius)
        {
            freach = 32.0f;
            if (pcon)
            {
                freach = pcon->GetRadius();
                freach = freach * 6.999040126800537f;
                if (pcon->iFlags & 1)
                    freach = freach + freach;
                if (freach < 32.0f)
                    freach = 32.0f;
            }
            freach = freach + afRadius;
        }
        if (LengthCheck(&diff, freach) <= 0)
            bretval = true;
    }
    return bretval;
}

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009FE810 XB1.2.1 ? PC1.2 0x009FE530 PC1.1 0x009D2810 PC1.0 0x009C2220 XB1.0 ?.
// DEST PC1.2.1 0x00A25E70 XB1.2.1 ? PC1.2 0x00A25B90 PC1.1 0x009FA0C0 PC1.0 0x009E8A40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B15814 XB1.2.1 ? PC1.2 0x00B15814 PC1.1 0x00AFEAF4 PC1.0 0x00AE5274 XB1.0 ?. Name src: OR PDB
static SettingT<INISettingCollection> bSnapToAngle("bSnapToAngle:Pathfinding", false);
// INIT PC1.2.1 0x009FE870 XB1.2.1 ? PC1.2 0x009FE590 PC1.1 0x009D2830 PC1.0 0x009C2240 XB1.0 ?.
// DEST PC1.2.1 0x00A25EA0 XB1.2.1 ? PC1.2 0x00A25BC0 PC1.1 0x009FA0D0 PC1.0 0x009E8A50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B1581C XB1.2.1 ? PC1.2 0x00B1581C PC1.1 0x00AFEAFC PC1.0 0x00AE527C XB1.0 ?. Name src: OR PDB
static SettingT<INISettingCollection> bDebugSmoothing("bDebugSmoothing:Pathfinding", false);
// INIT PC1.2.1 0x009FE8D0 XB1.2.1 ? PC1.2 0x009FE5F0 PC1.1 0x009D2850 PC1.0 0x009C2260 XB1.0 ?.
// DEST PC1.2.1 0x00A25ED0 XB1.2.1 ? PC1.2 0x00A25BF0 PC1.1 0x009FA0E0 PC1.0 0x009E8A60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B15824 XB1.2.1 ? PC1.2 0x00B15824 PC1.1 0x00AFEB04 PC1.0 0x00AE5284 XB1.0 ?. Name src: OR PDB
static SettingT<INISettingCollection> bDrawSmoothFailures("bDrawSmoothFailures:Pathfinding", false);
// INIT PC1.2.1 0x009FE930 XB1.2.1 ? PC1.2 0x009FE650 PC1.1 0x009D2870 PC1.0 0x009C2280 XB1.0 ?.
// DEST PC1.2.1 0x00A25F00 XB1.2.1 ? PC1.2 0x00A25C20 PC1.1 0x009FA0F0 PC1.0 0x009E8A70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B1582C XB1.2.1 ? PC1.2 0x00B1582C PC1.1 0x00AFEB0C PC1.0 0x00AE528C XB1.0 ?. Name src: OR PDB
static SettingT<INISettingCollection> bPathMovementOnly("bPathMovementOnly:Pathfinding", false);

extern SettingT<GameSettingCollection> fPathPointReachDistance;
struct PathingData;

// FUNCTION PC1.2.1 0x00686040 XB1.2.1 0x8243A0C0 PC1.2 0x00685A20 PC1.1 0x0066FDE0 PC1.0 0x006700C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B15834 XB1.2.1 ? PC1.2 0x00B15834 PC1.1 0x00AFEAAC PC1.0 0x00AE522C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bDrawPathDefault;

// FUNCTION PC1.2.1 0x00685FC0 XB1.2.1 ? PC1.2 0x006859A0 PC1.1 0x0066FD60 PC1.0 0x00670040 XB1.0 ?.
PathHigh::PathHigh()
{
    bDrawPaths = bDrawPathDefault.uValue.b || bDebugSmoothing.uValue.b;
    pAvoider = 0;
    InitHighPathData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00683A30 XB1.2.1 0x8243A178 PC1.2 0x006833C0 PC1.1 0x0066D6D0 PC1.0 0x0066D9B0 XB1.0 ?.
bool PathHigh::GetPathingFailed()
{
    return (cFlags & 8) ? true : false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00683A40 XB1.2.1 0x8243A188 PC1.2 0x006833D0 PC1.1 0x0066D6E0 PC1.0 0x0066D9C0 XB1.0 ?.
void PathHigh::SetPathingFailed(bool abVal)
{
    if (abVal)
        cFlags |= 0x08;
    else
        cFlags &= ~0x08;
}

// Heading helpers.
// Wraps target - current into [-PI, PI]; sign gets the turn direction.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00683AD0 XB1.2.1 ? PC1.2 0x00683460 PC1.1 0x0066D820 PC1.0 0x0066DB00 XB1.0 ?.
float PathHigh::GetAngleDelta(float afCurrent, float afTarget, float& afOutDir)
{
    float diff = afTarget - afCurrent;
    afOutDir = 0.0f;
    if (diff != 0.0f)
    {
        afOutDir = 1.0f;
        if (diff < 0.0f)
        {
            if (diff > -3.1415927410125732f)
                afOutDir = -1.0f;
            else
                diff = diff + 6.2831854820251465f;
        }
        else if (diff > 3.1415927410125732f)
        {
            afOutDir = -1.0f;
            diff = 6.2831854820251465f - diff;
        }
    }
    return diff;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00689300 XB1.2.1 0x8243AA20 PC1.2 0x00688CE0 PC1.1 0x00672AA0 PC1.0 0x00672D80 XB1.0 ?.
void PathHigh::BuildPathToPoint(Actor* apActor, const NiPoint3& aDestPoint, bool abForcePath)
{
    InitHighPathData();
    if (!apActor->GetParentCell())
        return;
    if (pPlayer->IsSleepingorResting())
    {
        PathMiddleHigh::BuildPathToPoint(apActor, aDestPoint, abForcePath);
        return;
    }
    if (CheckForStraightPath(apActor, apActor->GetLocationOnReference(), aDestPoint))
    {
        if (Main::pDebugTextReference == apActor
            && (MenuConsole::Instance(true)->IsVisible() || CombatController::GetShowVerboseMessages()))
        {
            char ptempstring[260];
            sprintf(ptempstring, "Actor '%s' building straight path.", apActor->GetFormEditorID());
            Interface::PrintLine(ptempstring);
        }
        HighPathPoints.ClearList();
        HighPathPoints.AddNode(apActor->GetLocationOnReference());
        HighPathPoints.AddNode(aDestPoint);
        if (bDrawPaths)
            DrawHighPath(apActor);
    }
    else
    {
        if (Main::pDebugTextReference == apActor
            && (MenuConsole::Instance(true)->IsVisible() || CombatController::GetShowVerboseMessages()))
        {
            char ptempstring[260];
            sprintf(ptempstring, "Actor '%s' building full high level path.", apActor->GetFormEditorID());
            Interface::PrintLine(ptempstring);
        }
        AStarGrid astargrid;
        astargrid.SetTempPath(bTempPath);
        bool bgoodpath = astargrid.BuildFullPath(apActor->GetData()->Location, aDestPoint, apActor, abForcePath);
        astargrid.BuildWaypointList(&HighPathPoints, apActor);
        if (!bgoodpath && !apActor->IsAllowedToFall())
        {
            HighPathPoints.RemoveNode(HighPathPoints.ItemsInList());
            SetBadPath(true);
        }
        TryRemoveFirstPoints(apActor);
        QuickSmoothPath(apActor);
        WaypointNode* pfirst = (WaypointNode*)HighPathPoints.GetFirstNode();
        if (pfirst)
        {
            if (pfirst->IsDangerousPoint()
                || (pfirst->IsSwimPoint() && (!apActor->DoesSwim() || !apActor->IsAllowedToSwim()))
                || (!pfirst->IsSwimPoint() && apActor->SwimsOnly()))
            {
                InitHighPathData();
                SetPathingFailed(true);
                apActor->SetMovementComplete(1);
                return;
            }
        }
        if (bDrawPaths)
            DrawHighPath(apActor);
    }
    StartAvoidance();
}

// Heading difference between the actor and afTargetAngle; afOutDir receives the turn direction.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00683D80 XB1.2.1 0x8243CEC8 PC1.2 0x00683760 PC1.1 0x0066E780 PC1.0 0x0066EA60 XB1.0 ?.
float PathHigh::GetActorAngleDelta(Actor* apActor, float afTargetAngle, float& afOutDir)
{
    return GetAngleDelta(apActor->GetHeading(), afTargetAngle, afOutDir);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00685790 XB1.2.1 0x8243D2F8 PC1.2 0x00685170 PC1.1 0x0066E9F0 PC1.0 0x0066ECD0 XB1.0 ?.
bool PathHigh::IsActorAtCurrentLowTarget(Actor* apActor)
{
    bool bcloseenough = true;
    PathLowTarget* ptarg = GetTargetList()->m_item;
    if (ptarg && apActor)
    {
        NiPoint3 target = ptarg->GetTargetCoord();
        float freachdist = 0.0f;
        bool bexact = false;
        if (!GetTargetList()->m_pkNext)
        {
            freachdist = GetDestRadius();
            bexact = true;
        }
        else
        {
            switch (ptarg->GetTargetType())
            {
            case PATHLOWTARGET_REFERENCE:
                freachdist = 50.0f;
                break;
            case PATHLOWTARGET_COORD:
                freachdist = 0.0f;
                bexact = true;
                break;
            }
            if (IsHighPathTargetListEmpty())
                target.z = apActor->GetData()->Location.z;
        }
        bcloseenough = false;
        if (PathHigh::IsActorAtPoint(apActor, target, freachdist, !bexact))
            bcloseenough = true;
    }
    return bcloseenough;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00683B50 XB1.2.1 0x8243D7B0 PC1.2 0x006834E0 PC1.1 0x0066D890 PC1.0 0x0066DB70 XB1.0 ?.
float PathHigh::CalcCurrentLowPathStepLength(Actor* apActor)
{
    float fdist = HighPathPoints.CalcLength(apActor);
    if (fdist <= 0.0f)
        fdist = PathLow::CalcCurrentLowPathStepLength(apActor);
    return fdist;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006862C0 XB1.2.1 0x8243D870 PC1.2 0x00685CA0 PC1.1 0x0066FE00 PC1.0 0x006700E0 XB1.0 ?.
void PathHigh::ForceOnePointPath(const NiPoint3& aPoint)
{
    ClearLowPathTargets();
    InitHighPathData();
    AddLowPathFinalTarget(aPoint);
    HighPathPoints.AddNode(aPoint);
    if (bDrawPaths)
        DrawHighPath(0);
}

// Type location src: inferred.
// CLASS BAD_CONNECTION. Name src: OR PDB
struct BAD_CONNECTION
{
    TESPathGridPoint* pPoint1;      // 00. Name src: OR PDB
    TESPathGridPoint* pPoint2;      // 04. Name src: OR PDB
};

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006849F0 XB1.2.1 0x8243A1B8 PC1.2 0x006843D0 PC1.1 0x0066F3F0 PC1.0 0x0066F6D0 XB1.0 ?.
bool PathHigh::AddBadConnection(const NiPoint3& aCoord, Actor* apActor)
{
    bool bretval = false;
    if (apActor && LastWaypoint.x != FLT_MAX)
    {
        TESPathGrid* plastgrid = 0;
        TESPathGrid* pnextgrid = 0;
        TESObjectCELL* pcell = apActor->GetParentCell();
        TESWorldSpace* pworld = apActor->GetWorldSpace();
        if (pcell && pcell->GetInterior())
        {
            plastgrid = apActor->GetParentCell()->GetPathGrid();
            pnextgrid = apActor->GetParentCell()->GetPathGrid();
        }
        else if (pworld)
        {
            TESObjectCELL* pFromCell = pworld->GetCellFromWorldCoord(LastWaypoint);
            if (pFromCell)
                plastgrid = pFromCell->GetPathGrid();
            TESObjectCELL* pToCell = pworld->GetCellFromWorldCoord(aCoord);
            if (pToCell)
                pnextgrid = pToCell->GetPathGrid();
        }
        if (plastgrid && pnextgrid)
        {
            TESPathGridPoint* plast = plastgrid->GetPointFromCoord(LastWaypoint);
            if (plast)
            {
                TESPathGridPoint* pnext = pnextgrid->GetPointFromCoord(aCoord);
                if (pnext && pnext->GetConnections()->IsInList(plast) && !IsBadConnection(plast, pnext))
                {
                    BAD_CONNECTION* pbad = new BAD_CONNECTION;
                    pbad->pPoint1 = plast;
                    pbad->pPoint2 = pnext;
                    BadConnections.AddHead(pbad);
                    bretval = true;
                }
            }
        }
    }
    return bretval;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00683A60 XB1.2.1 ? PC1.2 0x006833F0 PC1.1 0x0066D700 PC1.0 0x0066D9E0 XB1.0 ?.
bool PathHigh::GetTurning()
{
    return (cFlags & 0x20) ? true : false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00683C70 XB1.2.1 0x8243A420 PC1.2 0x00683650 PC1.1 0x0066DE50 PC1.0 0x0066E130 XB1.0 ?.
bool PathHigh::IsBadConnection(TESPathGridPoint* apPoint1, TESPathGridPoint* apPoint2)
{
    bool bResult = false;
    for (BSSimpleList<BAD_CONNECTION*>* plist = &BadConnections; plist && !plist->IsEmpty(); plist = plist->m_pkNext)
    {
        BAD_CONNECTION* pbad = plist->m_item;
        if (pbad->pPoint1 == apPoint1 && pbad->pPoint2 == apPoint2)
        {
            bResult = true;
            break;
        }
    }
    return bResult;
}

// Cached result of a straight path test between two points.
// Type location src: inferred.
// CLASS STRAIGHT_PATH. Name src: OR PDB
struct STRAIGHT_PATH
{
    Actor* pActor;       // 00. Name src: OR PDB
    NiPoint3 StartCoord; // 04. Name src: OR PDB
    NiPoint3 EndCoord;   // 10. Name src: OR PDB
    NiTime fTime;        // 1C. Name src: OR PDB
    bool bSuccess;       // 20. Name src: OR PDB
    UInt8 pad21[3];      // 21. Name src: inferred
};

#include "TESShared/BSTimer.h"
// Defined in GlobalFunc.cpp.
bool CloseEnough(const NiPoint3* apA, const NiPoint3* apB, float afDistance);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00685140 XB1.2.1 0x8243C920 PC1.2 0x00684B20 PC1.1 0x0066E3D0 PC1.0 0x0066E6B0 XB1.0 ?.
float PathHigh::MoveActorTimeDelta(Actor* apActor, float afTimeDelta)
{
    if (apActor && !(afTimeDelta <= 0.0f) && apActor->CanMove() && (!apActor->GetHorse() || apActor->GetHorse()->CanMove()))
    {
        if (!apActor->GetParentCell())
            return PathLow::MoveActorTimeDelta(apActor, afTimeDelta);
        float factorspeed = apActor->GetCurrentSpeed();
        float ftimeleft = afTimeDelta;
        NiPoint3 currloc = apActor->GetLocationOnReference();
        WaypointNode* pnextnode = (WaypointNode*)HighPathPoints.GetFirstNode();
        do
        {
            if (!pnextnode)
                break;
            const NiPoint3* point = &pnextnode->GetCoord();
            NiPoint3 movedir(currloc.x - point->x, currloc.y - point->y, currloc.z - point->z);

            float fdist = movedir.Length();
            float ftime = fdist / factorspeed;
            if (!(ftimeleft > ftime))
            {
                float delta = ftimeleft;
                ftimeleft = 0.0f;
                point = &pnextnode->GetCoord();
                movedir.x = point->x - currloc.x;
                movedir.y = point->y - currloc.y;
                movedir.z = point->z - currloc.z;
                movedir.Unitize();
                NiPoint3 velocity( movedir.x * factorspeed, movedir.y * factorspeed, movedir.z * factorspeed );
                NiPoint3 ptdelta( velocity.x * delta, velocity.y * delta, velocity.z * delta );
                currloc = NiPoint3(ptdelta.x + currloc.x, ptdelta.y + currloc.y, ptdelta.z + currloc.z);
                if (apActor->GetData()->Angle.x != 3.402823466e+38F)
                    apActor->SetHeading(PathHigh::GetZAngleFromVector(movedir));
                fLastDistance = 3.402823466e+38f;
                fError = 0.0f;
                break;
            }
            currloc = pnextnode->GetCoord();
            HighPathPoints.RemoveNode((WaypointNode*)pnextnode);
            pnextnode = (WaypointNode*)HighPathPoints.GetFirstNode();
            ftimeleft = ftimeleft - ftime;
            if (!pnextnode)
            {
                AdvanceRoadPath(apActor);
                pnextnode = (WaypointNode*)HighPathPoints.GetFirstNode();
                if (!pnextnode && IsCurrentLowTargetFinalTarget())
                {
                    float frad = GetDestRadius();
                    if (frad > 0.0f)
                    {
                        if (frad > fdist)
                            frad = fdist;
                        movedir.Unitize();
                        (movedir *= frad);
                        currloc.x = movedir.x + currloc.x;
                        currloc.y = movedir.y + currloc.y;
                        currloc.z = movedir.z + currloc.z;
                    }
                }
            }
        }
        while (ftimeleft != 0.0f);
        apActor->SetLocationOnReference(currloc);
        Actor* phorse = apActor->GetHorse();
        if (phorse)
        {
            phorse->SetLocationOnReference(currloc);
            bhkCharacterController* pcon = phorse->GetCharController();
            if (pcon)
                pcon->SetPosition(currloc);
        }
        bhkCharacterController* pcon = apActor->GetCharController();
        if (pcon)
            pcon->SetPosition(currloc);
        if (!pnextnode)
        {
            apActor->SetMovementComplete(1);
            if (GetBadPath())
                SetPathingFailed(true);
        }
        return ftimeleft;
    }
    return 0.0f;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00683DF0 XB1.2.1 0x8243D570 PC1.2 0x006837D0 PC1.1 0x0066EB20 PC1.0 0x0066EE00 XB1.0 ?.
void PathHigh::AdvanceFailState(Actor* apActor)
{
    SInt32 etemp = eFailState + 1;
    if (apActor && HighPathPoints.GetFirstNode())
    {
        switch (etemp)
        {
        case 1:
            if (pAvoider)
            {
                float* pPos = ((float*)&apActor->GetLocationOnReference());
                const NiPoint3* pPoint = &((WaypointNode*)HighPathPoints.GetFirstNode())->GetCoord();
                NiPoint3 movedir( pPoint->x - pPos[0], pPoint->y - pPos[1], pPoint->z - pPos[2] );
                float favoidangle = PathHigh::GetZAngleFromVector(movedir);
                favoidangle -= 1.0471976f;
                float fangletime = 1.0f;
                if (apActor->IsSwimming())
                    fangletime = 2.0f;
                if (apActor->IsRunning())
                    fangletime = fangletime * 0.75f;
                pAvoider->SetTargetAngle(favoidangle);
                pAvoider->SetLastAvoidAngle(favoidangle);
                pAvoider->SetAvoidState(AVOIDING_LEFTANGLE);
                pAvoider->SetWaitTime(0.0f);
                pAvoider->SetAngleTime(fangletime);
                pAvoider->SetAvoidTime(0.0f);
                InitProgressiveData();
            }
            break;
        case 2:
            if (pAvoider)
            {
                float* pPos = ((float*)&apActor->GetLocationOnReference());
                const NiPoint3* pPoint = &((WaypointNode*)HighPathPoints.GetFirstNode())->GetCoord();
                NiPoint3 movedir( pPoint->x - pPos[0], pPoint->y - pPos[1], pPoint->z - pPos[2] );
                float favoidangle = PathHigh::GetZAngleFromVector(movedir);
                favoidangle += 1.0471976f;
                float fangletime = 1.0f;
                if (apActor->IsSwimming())
                    fangletime = 2.0f;
                if (apActor->IsRunning())
                    fangletime = fangletime * 0.75f;
                pAvoider->SetTargetAngle(favoidangle);
                pAvoider->SetLastAvoidAngle(favoidangle);
                pAvoider->SetAvoidState(AVOIDING_RIGHTANGLE);
                pAvoider->SetWaitTime(0.0f);
                pAvoider->SetAngleTime(fangletime);
                pAvoider->SetAvoidTime(0.0f);
                InitProgressiveData();
            }
            break;
        }
    }
    eFailState = (PATHFAIL_STATE)etemp;
    if (etemp >= 3)
        SetPathingFailed(true);
}

// Looks up a cached path test result, dropping the stale entries.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006843C0 XB1.2.1 0x82440240 PC1.2 0x00683DA0 PC1.1 0x0066ED00 PC1.0 0x0066EFE0 XB1.0 ?.
bool PathHigh::FindCachedStraightPath(Actor* apActor, const NiPoint3& aStart, const NiPoint3& aEnd, bool& abOutSuccess)
{
    if (PathHigh::bIgnoreCache)
        return false;
    bool bfound = false;
    abOutSuccess = 0;
    NiTime ftime = appTimer.GetPreciseTimeMs();
    BSSimpleList<STRAIGHT_PATH*>* plist = &PathHigh::CachedStraightPaths;
    BSSimpleList<STRAIGHT_PATH*>* plastlist = 0;
    do
    {
        if (bfound)
            break;
        STRAIGHT_PATH* ppath = plist->m_item;
        if (ppath)
        {
            if (ftime - ppath->fTime < 1000.0f)
            {
                if (ppath->pActor == apActor && CloseEnough(&ppath->StartCoord, &aStart, 20.0f)
                    && CloseEnough(&ppath->EndCoord, &aEnd, 20.0f))
                {
                    bfound = true;
                    abOutSuccess = ppath->bSuccess;
                }
            }
            else
            {
                if (plastlist)
                {
                    plastlist->Remove(ppath);
                    delete ppath;
                    plist = plastlist->m_pkNext;
                }
                else
                {
                    plist->RemoveHead();
                    delete ppath;
                }
                continue;
            }
        }
        plastlist = plist;
        plist = plist->m_pkNext;
    } while (plist);
    return bfound;
}

// Stores a path test result in the cache, dropping the stale entries.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00685BE0 XB1.2.1 0x824403F0 PC1.2 0x006855C0 PC1.1 0x0066EE10 PC1.0 0x0066F0F0 XB1.0 ?.
void PathHigh::AddCachedStraightPath(Actor* apActor, const NiPoint3& aStart, const NiPoint3& aEnd, bool abSuccess)
{
    NiTime fcurrenttime = appTimer.GetPreciseTimeMs();
    STRAIGHT_PATH* pactorpath = 0;
    BSSimpleList<STRAIGHT_PATH*>* plist = &PathHigh::CachedStraightPaths;
    BSSimpleList<STRAIGHT_PATH*>* plastlist = 0;
    do
    {
        STRAIGHT_PATH* ppath = plist->m_item;
        if (ppath)
        {
            if (fcurrenttime - ppath->fTime < 1000.0f)
            {
                if (ppath->pActor == apActor && CloseEnough(&ppath->StartCoord, &aStart, 20.0f)
                    && CloseEnough(&ppath->EndCoord, &aEnd, 20.0f))
                    pactorpath = ppath;
            }
            else
            {
                if (plastlist)
                {
                    plastlist->Remove(ppath);
                    delete ppath;
                    plist = plastlist->m_pkNext;
                }
                else
                {
                    plist->RemoveHead();
                    delete ppath;
                }
                continue;
            }
        }
        plastlist = plist;
        plist = plist->m_pkNext;
    } while (plist);
    if (!pactorpath)
    {
        STRAIGHT_PATH* ppath = new STRAIGHT_PATH;
        ppath->pActor = apActor;
        ppath->StartCoord = aStart;
        ppath->EndCoord = aEnd;
        ppath->fTime = fcurrenttime;
        ppath->bSuccess = abSuccess;
        PathHigh::CachedStraightPaths.AddHead(ppath);
        return;
    }
    pactorpath->fTime = fcurrenttime;
    pactorpath->bSuccess = abSuccess;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00684780 XB1.2.1 ? PC1.2 0x00684160 PC1.1 0x0066F210 PC1.0 0x0066F4F0 XB1.0 ?.
bool PathHigh::GetAvoiding()
{
    bool bResult = false;
    if (pAvoider)
    {
        bResult = true;
        SInt32 iState = pAvoider->GetAvoidState();
        if (!iState || iState == 7)
            bResult = false;
    }
    return bResult;
}

// Frees the cached path test results.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006844D0 XB1.2.1 ? PC1.2 0x00683EB0 PC1.1 0x0066EF80 PC1.0 0x0066F260 XB1.0 ?.
void PathHigh::ClearCachedStraightPaths()
{
    BSSimpleList<STRAIGHT_PATH*>* pNext = PathHigh::CachedStraightPaths.m_pkNext;
    STRAIGHT_PATH* pItem = PathHigh::CachedStraightPaths.m_item;
    while (pNext || pItem)
    {
        delete pItem;
        pNext = PathHigh::CachedStraightPaths.m_pkNext;
        if (pNext)
        {
            PathHigh::CachedStraightPaths.m_pkNext = pNext->m_pkNext;
            PathHigh::CachedStraightPaths.m_item = pNext->m_item;
            delete pNext;
            pItem = PathHigh::CachedStraightPaths.m_item;
            pNext = PathHigh::CachedStraightPaths.m_pkNext;
        }
        else
        {
            pItem = 0;
            PathHigh::CachedStraightPaths.m_item = pItem;
        }
    }
}

// Path region helpers.
// Which side of a boundary a point lies on.
// Whether a point is visible from another one.

// GLOBAL PC1.2.1 0x00A562BC XB1.2.1 0x82094FBC PC1.2 0x00A5649C PC1.1 0x00A23154 PC1.0 0x00A123BC XB1.0 ?. Name src: inferred
extern const void* const g_hkClosestRayHitCollectorVtbl;

// GLOBAL PC1.2.1 0x00A39088 XB1.2.1 0x820BD604 PC1.2 0x00A39110 PC1.1 0x00A05934 PC1.0 0x009F4C34 XB1.0 ?. Name src: inferred
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON) // the Xbox constant is a float (lfs)
static const float hkFactor = 0.142876729f;
#else
extern const double hkFactor;
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006859A0 XB1.2.1 0x8243DF48 PC1.2 0x00685380 PC1.1 0x0066F8F0 PC1.0 0x0066FBD0 XB1.0 ?.
bool PathHigh::CheckPointVisible(const NiPoint3& aStartPoint, const NiPoint3& aDestPoint)
{
    if (PathHigh::bAllPointsReachable)
        return true;
    if (pModelLoader && !tes->GetInterior() && tes->GetWorldSpace())
    {
        TESObjectCELL* pstartcell = tes->GetWorldSpace()->GetCellFromWorldCoord(aStartPoint);
        if (!pstartcell || pModelLoader->IsFileQueuedForCell(pstartcell))
            return false;
        TESObjectCELL* pendcell = tes->GetWorldSpace()->GetCellFromWorldCoord(aDestPoint);
        if (pendcell != pstartcell && (!pendcell || pModelLoader->IsFileQueuedForCell(pendcell)))
            return false;
    }
    bool bvisible = false;
    hkClosestRayHitCollector collector;
    bhkPickData pd;
    NiPoint3 kDelta(aDestPoint.x - aStartPoint.x, aDestPoint.y - aStartPoint.y, aDestPoint.z - aStartPoint.z);
    pd.m_filterInfo = 0xFFFF001B;
    pd.SetClosestCollector(&collector);
    hkVector4 from;
    from(0) = aStartPoint.x * hkFactor;
    from(1) = aStartPoint.y * hkFactor;
    from(2) = aStartPoint.z * hkFactor;
    pd.m_from = from;
    from(0) = kDelta.x * hkFactor;
    from(1) = kDelta.y * hkFactor;
    from(2) = kDelta.z * hkFactor;
    pd.SetLength(from);
    tes->Pick(pd);
    if (!pd.hasHit())
        bvisible = true;
    else
    {
        float length = kDelta.Length();
        float fpicklen = pd.m_hitFraction * length;
        if (length - fpicklen < 10.0f)
            bvisible = true;
    }
    return bvisible;
}

// Stores the result of a jump check.
NiLines* MakeLine(const NiPoint3& aStart, const NiColorA& aStartColor, const NiPoint3& aEnd, const NiColorA& aEndColor);
extern SettingT<GameSettingCollection> fPathPointForceAngleSnapDistance;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00686150 XB1.2.1 0x8243CCF0 PC1.2 0x00685B30 PC1.1 0x0066F6B0 PC1.0 0x0066F990 XB1.0 ?.
void PathHigh::MoveActorRotate(Actor* apActor)
{
    WaypointNode* pnextnode = (WaypointNode*)HighPathPoints.GetFirstNode();
    if (!apActor || !pnextnode)
        return;
    if (apActor->IsHorse())
    {
        bhkCharacterController* pcon = apActor->GetCharController();
        if (pcon && pcon->getState() == 2)
            return;
    }
    const NiPoint3* pPos = &apActor->GetLocationOnReference();
    const NiPoint3* pTarget = &pnextnode->GetCoord();
    NiPoint3 movedir = *pTarget - *pPos;
    float ftargetangle = PathHigh::GetZAngleFromVector(movedir);
    ftargetangle = GetAvoidanceAngle(apActor, ftargetangle);
    if (apActor->GetCurrentAIProcess()->GetMoveMode() & 2)
    {
        ftargetangle += 3.1415927410125732f;
        if (ftargetangle > 6.2831854820251465f)
            ftargetangle -= 6.2831854820251465f;
    }
    bool banglesnap = bSnapToAngle.uValue.b;
    if (LengthCheck(&movedir, fPathPointForceAngleSnapDistance.uValue.f) < 0)
        banglesnap = true;
    SetTurning(false);
    if (banglesnap)
        apActor->SetHeading(ftargetangle);
    else
    {
        PathHigh::RotateActor(apActor, ftargetangle, 0);
        if (apActor->GetCurrentAIProcess()->GetMoveMode() & 0x30)
            cFlags |= 0x20;
    }
}

NiTriShape* MakeTriPoint(float afDrawSize, const NiColorA& aColor);

// Cached result of a stand point search.
// Type location src: inferred.
// CLASS STAND_POINT. Name src: OR PDB
struct STAND_POINT
{
    Actor* pActor;          // 00. Name src: OR PDB
    WaypointNode StandNode; // 04. Name src: OR PDB
    NiTime fTime;           // 18. Name src: OR PDB
    bool bSuccess;          // 1C. Name src: OR PDB
};

// Disables the jump check cache.
#include "TESShared/BSTimer.h"
#include <hkmath/impl/hkSimdRealOperators.inl>
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006895D0 XB1.2.1 0x8243B1A8 PC1.2 0x00688FB0 PC1.1 0x00672D60 PC1.0 0x00673040 XB1.0 ?.
void PathHigh::ExtendPathToNewTarget(Actor* apActor, const NiPoint3& aDestPoint)
{
    if (!apActor)
        return;
    if (!(GetCurrentLowTargetCoord() != aDestPoint) && !IsHighPathTargetListEmpty())
        return;
    PathLow::ExtendPathToNewTarget(apActor, aDestPoint);
    if (pPathBuilder->ActorHasPathQueued(apActor))
        return;
    if (CheckForStraightPath(apActor, apActor->GetLocationOnReference(), aDestPoint))
    {
        HighPathPoints.ClearList();
        HighPathPoints.AddNode(apActor->GetLocationOnReference());
        HighPathPoints.AddNode(aDestPoint);
    }
    else
    {
        if (GetBadPath())
            return;
        if (IsHighPathTargetListEmpty() || LengthCheck((NiPoint3*)&apActor->GetLocationOnReference(), aDestPoint, 4096.0f) < 0)
        {
            WaypointNode* pfirstnode = (WaypointNode*)HighPathPoints.GetFirstNode();
            NiPoint3 startpt;
            startpt.x = 3.402823466e+38f;
            startpt.y = 0.0f;
            startpt.z = 0.0f;
            if (pfirstnode)
                startpt = pfirstnode->GetCoord();
            bool btryshortpath = false;
            if ((!pfirstnode && LengthCheck((NiPoint3*)&apActor->GetLocationOnReference(), aDestPoint, 500.0f) < 0)
                || (pfirstnode && !pfirstnode->GetNext() && LengthCheck(&startpt, aDestPoint, 500.0f) < 0))
                btryshortpath = true;
            BuildPathToPoint(apActor, aDestPoint, false);
            bool bbuilt = false;
            if (btryshortpath && HighPathPoints.CheckNodeCount(4))
            {
                WaypointNode testnode;
                if (PathHigh::CheckActorStandpoint(apActor, aDestPoint, testnode, 0, 0))
                {
                    NiPoint3 scratch = apActor->GetLocationOnReference();
                    scratch.z = apActor->GetHeight() + scratch.z;
                    if (PathHigh::CheckPointVisible(scratch, testnode.GetCoord()))
                    {
                        InitHighPathData();
                        WaypointNode* pnext = (WaypointNode*)HighPathPoints.AddNode(testnode.GetCoord());
                        pnext->SetPathPoint(false);
                        pnext->SetWadePoint(testnode.IsWadePoint());
                        pnext->SetSwimPoint(testnode.IsSwimPoint());
                        pnext->SetDangerousPoint(testnode.IsDangerousPoint());
                        bbuilt = true;
                    }
                }
            }
            if (!bbuilt)
            {
                bool bcleaned = false;
                if (startpt.x != 3.402823466e+38F)
                    bcleaned = HighPathPoints.RemoveBeforeNode(startpt, 5);
                if (!bcleaned)
                {
                    WaypointNode* pnext = (WaypointNode*)HighPathPoints.GetFirstNode();
                    if (pnext && pnext->GetCoord() == apActor->GetLocationOnReference())
                        HighPathPoints.RemoveNode(pnext, 0);
                }
            }
            if (bDrawPaths)
                DrawHighPath(apActor);
            StartAvoidance();
            return;
        }
        else
        {
            NiPoint3 scratch;
            WaypointNode* ptailnode = HighPathPoints.ItemsInList();
            if (ptailnode)
                scratch = ptailnode->GetCoord();
            else
            {
                scratch = apActor->GetLocationOnReference();
                HighPathPoints.AddNode(scratch);
            }
            AStarGrid astargrid;
            astargrid.SetTempPath(bTempPath);
            astargrid.BuildFullPath(scratch, aDestPoint, apActor, false);
            astargrid.ExtendWaypointList(&HighPathPoints);
            HighPathPoints.RemoveRedundantNodes();
            QuickSmoothPath(apActor);
        }
    }
    if (bDrawPaths)
        DrawHighPath(apActor);
    StartAvoidance();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00686450 XB1.2.1 0x8243E6E8 PC1.2 0x00685E30 PC1.1 0x0066FF80 PC1.0 0x00670260 XB1.0 ?.
bool PathHigh::CheckActorStandpoint(Actor* apActor, const NiPoint3& aCoord, WaypointNode& aOutNode, bool abCheckStandObject, bool abDraw)
{
    aOutNode.SetCoord(aCoord);
    if (PathHigh::bAllPointsReachable)
        return true;
    if (!tes->GetInterior() && !tes->IsCoordInLoadedArea(aCoord))
        return true;
    if (!apActor || !apActor->GetCharController() || !apActor->GetCurrentAIProcess())
        return false;
    if (apActor->GetCurrentAIProcess()->GetProcessLevel())
        return true;
    bool bsuccess = false;
    if (PathHigh::FindCachedStandPoint(apActor, aCoord, aOutNode, bsuccess))
        return bsuccess;
    bool debug = false;
    if (abDraw)
        debug = true;
    float fheight = apActor->GetHeight();
    if (fheight == 0.0f)
        fheight = 128.0f;
    float range = fheight;
    if (range < 256.0f)
        range = 256.0f;
    float fwaterheight = -3.402823466e+38F;
    TESObjectCELL* pcell = tes->GetInterior();
    bool bdangerouswater = false;
    if (pcell || (tes->GetWorldSpace()
        && (pcell = pDataHandler->GetCellFromWorldCoord(aCoord.x, aCoord.y, tes->GetWorldSpace(), 0)) != 0))
    {
        if (pcell->HasWater())
        {
            fwaterheight = pcell->GetWaterHeight();
            TESWaterForm* pwatertype = pcell->GetWaterType();
            if (pwatertype && pwatertype->GetDangerous())
                bdangerouswater = true;
        }
    }
    bhkPickData pd;
    hkClosestRayHitCollector collector;
    pd.m_filterInfo = (apActor->GetCharController()->GetCollisionGroup() << 16) | 0x1B;
    NiPoint3 startpoint = aCoord;
    startpoint.z += fheight;
    NiPoint3 standpoint = startpoint;
    pd.SetClosestCollector(&collector);
    pd.SetFrom(startpoint);
    double drop = range + fheight;
    NiPoint3 ray;
    float fDrop = (float)drop;
    ray.x = (float)(fDrop * 0.0f);
    ray.y = ray.x;
    ray.z = (float)(fDrop * -1.0f);
    pd.SetLength(ray);
    NiAVObject* pstand3D = tes->Pick(pd);
    if (pd.m_rootCollidable)
        standpoint.z = standpoint.z - pd.m_hitFraction * drop;
    else
        standpoint.z = standpoint.z - drop;
    if ((apActor->GetActorFloatValue(ActorValue::WATER_WALKING) > 0.0f || apActor->DoesFly()) && pcell)
    {
        if (fwaterheight > standpoint.z)
            standpoint.z = fwaterheight;
    }
    if (debug)
    {
        NiColorA color(1.0f, 1.0f, 1.0f, 1.0f);
        NiLines* pline = MakeLine(startpoint, color, standpoint, color);
        pline->AttachProperty(TESPathGrid::GetVertexColorProperty());
        tes->AddTempDebugObject(pline, 50.0f);
    }
    aOutNode.SetCoord(standpoint);
    aOutNode.CalculateAndSetData(apActor);
    if (aOutNode.IsSwimPoint())
    {
        if (!bdangerouswater && apActor->DoesSwim() && apActor->IsAllowedToSwim())
        {
            PathHigh::AddCachedStandPoint(apActor, &aOutNode, true);
            return true;
        }
        PathHigh::AddCachedStandPoint(apActor, &aOutNode, false);
        return false;
    }
    if (apActor->SwimsOnly())
    {
        PathHigh::AddCachedStandPoint(apActor, &aOutNode, false);
        return false;
    }
    if (aOutNode.IsWadePoint())
    {
        if (!(!bdangerouswater && ((apActor->DoesSwim() && apActor->IsAllowedToSwim()) || (apActor->IsCreature() && fwaterheight - standpoint.z < fheight * 0.3f))))
        {
            if (debug)
            {
                NiColorA color(0.0f, 0.0f, 1.0f, 0.0f);
                NiTriShape* ppoint = MakeTriPoint(5.0f, color);
                ppoint->AttachProperty(TESPathGrid::GetVertexColorProperty());
                ppoint->SetTranslate(standpoint);
                tes->AddTempDebugObject(ppoint, 50.0f);
            }
            PathHigh::AddCachedStandPoint(apActor, &aOutNode, false);
            return false;
        }
    }
    else if (!pd.m_rootCollidable)
    {
        if (debug)
        {
            NiColorA color(1.0f, 1.0f, 1.0f, 0.0f);
            NiTriShape* ppoint = MakeTriPoint(5.0f, color);
            ppoint->AttachProperty(TESPathGrid::GetVertexColorProperty());
            ppoint->SetTranslate(standpoint);
            tes->AddTempDebugObject(ppoint, 50.0f);
        }
        PathHigh::AddCachedStandPoint(apActor, &aOutNode, false);
        return false;
    }
    if (abCheckStandObject && pstand3D)
    {
        TESObjectREFR* pstandref = TESObjectREFR::FindReferenceFor3D(pstand3D);
        if (pstandref)
        {
            UInt32 type = pstandref->GetObjectReference()->GetFormType();
            switch (type)
            {
            case 0x12:
                if (!pstandref->GetObjectReference()->GetDangerous())
                {
                    PathHigh::AddCachedStandPoint(apActor, &aOutNode, true);
                    return true;
                }
                break;
            case 0x18:
                PathHigh::AddCachedStandPoint(apActor, &aOutNode, true);
                return true;
            case 0x1C:
                PathHigh::AddCachedStandPoint(apActor, &aOutNode, true);
                return true;
            }
            if (debug)
            {
                NiColorA color(1.0f, 0.0f, 0.0f, 0.0f);
                NiTriShape* ppoint = MakeTriPoint(g_fTriPointDrawSize, color);
            ppoint->AttachProperty(TESPathGrid::GetVertexColorProperty());
            ppoint->SetTranslate(standpoint);
            tes->AddTempDebugObject(ppoint, 50.0f);
            }
            PathHigh::AddCachedStandPoint(apActor, &aOutNode, false);
            return false;
        }
    }
    PathHigh::AddCachedStandPoint(apActor, &aOutNode, true);
    return true;
    PathHigh::AddCachedStandPoint(apActor, &aOutNode, false);
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00685D60 XB1.2.1 0x82440690 PC1.2 0x00685740 PC1.1 0x0066FB30 PC1.0 0x0066FE10 XB1.0 ?.
bool PathHigh::FindCachedStandPoint(Actor* apActor, const NiPoint3& aPoint, WaypointNode& aOutNode, bool& abOutSuccess)
{
    if (PathHigh::bIgnoreCache)
        return false;
    bool bfound = false;
    abOutSuccess = false;
    NiTime ftime = appTimer.GetPreciseTimeMs();
    BSSimpleList<STAND_POINT*>* plist = &PathHigh::CachedStandPoints;
    BSSimpleList<STAND_POINT*>* plastlist = 0;
    while (plist)
    {
        if (bfound)
            break;
        STAND_POINT* ppoint = plist->m_item;
        if (ppoint)
        {
            if (3000.0f > ftime - ppoint->fTime)
            {
                if (ppoint->pActor == apActor && CloseEnoughXY(&ppoint->StandNode.GetCoord(), &aPoint, 20.0f))
                {
                    abOutSuccess = ppoint->bSuccess;
                    bfound = true;
                    aOutNode = ppoint->StandNode;
                }
            }
            else
            {
                if (plastlist)
                {
                    plastlist->Remove(ppoint);
                    delete ppoint;
                    plist = plastlist->m_pkNext;
                }
                else
                {
                    plist->RemoveHead();
                    delete ppoint;
                }
                continue;
            }
        }
        plastlist = plist;
        plist = plist->m_pkNext;
    }
    return bfound;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00684530 XB1.2.1 0x82440878 PC1.2 0x00683F10 PC1.1 0x0066EFE0 PC1.0 0x0066F2C0 XB1.0 ?.
void PathHigh::AddCachedStandPoint(Actor* apActor, WaypointNode* apStandNode, bool abSuccess)
{
    NiTime fcurrenttime = appTimer.GetPreciseTimeMs();
    STAND_POINT* pactorpoint = 0;
    BSSimpleList<STAND_POINT*>* plist = &PathHigh::CachedStandPoints;
    BSSimpleList<STAND_POINT*>* plastlist = 0;
    do
    {
        STAND_POINT* ppoint = plist->m_item;
        if (ppoint)
        {
            if (fcurrenttime - ppoint->fTime < 3000.0f)
            {
                if (ppoint->pActor == apActor && CloseEnough(&ppoint->StandNode.GetCoord(), &apStandNode->GetCoord(), 20.0f))
                    pactorpoint = ppoint;
            }
            else
            {
                if (plastlist)
                {
                    plastlist->Remove(ppoint);
                    delete ppoint;
                    plist = plastlist->m_pkNext;
                }
                else
                {
                    plist->RemoveHead();
                    delete ppoint;
                }
                continue;
            }
        }
        plastlist = plist;
        plist = plist->m_pkNext;
    } while (plist);
    if (!pactorpoint)
    {
        STAND_POINT* ppoint = new STAND_POINT;
        ppoint->pActor = apActor;
        ppoint->StandNode = *apStandNode;
        ppoint->fTime = fcurrenttime;
        ppoint->bSuccess = abSuccess;
        PathHigh::CachedStandPoints.AddHead(ppoint);
        return;
    }
    pactorpoint->fTime = fcurrenttime;
    pactorpoint->StandNode = *apStandNode;
    pactorpoint->bSuccess = abSuccess;
}

// Finds a valid point near a waypoint.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00686F50 XB1.2.1 0x8243E558 PC1.2 0x00686930 PC1.1 0x00670970 PC1.0 0x00670C50 XB1.0 ?.
bool PathHigh::CheckActorWaypoint(Actor* apActor, WaypointNode* apWaypoint, WaypointNode& apOut, bool abCheckStandObject, bool abDraw)
{
    if (!apWaypoint)
        return false;
    apOut.SetCoord(apWaypoint->GetCoord());
    if (PathHigh::bAllPointsReachable)
        return true;
    if (!apActor || !apActor->GetCharController())
        return false;
    if (!apActor->GetCurrentAIProcess())
        return false;
    if (apActor->GetCurrentAIProcess()->GetProcessLevel())
        return true;
    bool result = false;
    if (apWaypoint->IsPathPoint())
    {
        if (!apWaypoint->IsWadePoint())
        {
            if (!apActor->SwimsOnly())
                result = true;
        }
        else if (apActor->IsAllowedToSwim())
            result = true;
        else if (!apWaypoint->IsSwimPoint() && apActor->IsCreature()
            && !apActor->IsPointDeepUnderwater(apWaypoint->GetCoord(), apActor->GetParentCell(), 0.3f))
            result = true;
    }
    else
        result = PathHigh::CheckActorStandpoint(apActor, apWaypoint->GetCoord(), apOut, abCheckStandObject, abDraw);
    return result;
}
NiAVObject* GetAVObjectForCollidable(hkCollidable* apCollidable);
NiLines* MakeLine(const NiPoint3& aStart, const NiColorA& aStartColor, const NiPoint3& aEnd, const NiColorA& aEndColor);

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00687AA0 XB1.2.1 0x8243E188 PC1.2 0x00687480 PC1.1 0x00671330 PC1.0 0x00671610 XB1.0 ?.
bool PathHigh::CheckPointReachableFast(Actor* apActor, const NiPoint3& aStartPoint, const NiPoint3& aDestPoint)
{
    if (PathHigh::bAllPointsReachable)
        return true;
    if (pModelLoader && !tes->GetInterior() && tes->GetWorldSpace())
    {
        TESObjectCELL* pstartcell = tes->GetWorldSpace()->GetCellFromWorldCoord(aStartPoint);
        if (!pstartcell || pModelLoader->IsFileQueuedForCell(pstartcell))
            return false;
        TESObjectCELL* pendcell = tes->GetWorldSpace()->GetCellFromWorldCoord(aDestPoint);
        if (pendcell != pstartcell && (!pendcell || pModelLoader->IsFileQueuedForCell(pendcell)))
            return false;
    }
    if (!apActor)
        return false;
    bool bretval = false;
    WaypointNode startnode;
    WaypointNode destnode;
    if (PathHigh::CheckActorStandpoint(apActor, aStartPoint, startnode, 1, 0)
        && PathHigh::CheckActorStandpoint(apActor, aDestPoint, destnode, 1, 0))
        bretval = PathHigh::CastSmoothingPicks(apActor, startnode.GetCoord(), destnode.GetCoord(), 0) == 0;
    return bretval;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00687C30 XB1.2.1 0x8243E2F8 PC1.2 0x00687610 PC1.1 0x006714B0 PC1.0 0x00671790 XB1.0 ?.
bool PathHigh::CheckPathPointReachableFast(Actor* apActor, const NiPoint3& aStartPoint, const NiPoint3& aPathPoint)
{
    if (PathHigh::bAllPointsReachable)
        return true;
    if (pModelLoader && !tes->GetInterior() && tes->GetWorldSpace())
    {
        TESObjectCELL* pstartcell = tes->GetWorldSpace()->GetCellFromWorldCoord(aStartPoint);
        if (!pstartcell || pModelLoader->IsFileQueuedForCell(pstartcell))
            return false;
        TESObjectCELL* pendcell = tes->GetWorldSpace()->GetCellFromWorldCoord(aPathPoint);
        if (pendcell != pstartcell && (!pendcell || pModelLoader->IsFileQueuedForCell(pendcell)))
            return false;
    }
    if (!apActor)
        return false;
    bool bretval = false;
    WaypointNode startnode;
    WaypointNode destnode;
    if (PathHigh::CheckActorStandpoint(apActor, aStartPoint, startnode, 1, 0))
        bretval = PathHigh::CastSmoothingPicks(apActor, startnode.GetCoord(), aPathPoint, 0) == 0;
    return bretval;
}

// Validates a move target and snaps it to the ground waypoint.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00687DA0 XB1.2.1 0x8243F6A8 PC1.2 0x00687780 PC1.1 0x00671610 PC1.0 0x006718F0 XB1.0 ?.
bool PathHigh::CanActorMoveBetweenPointsClose(Actor* apActor, const NiPoint3& aStartPoint, NiPoint3& aDestPoint, bool abDraw)
{
    if (!PathHigh::bAllPointsReachable)
    {
    NiPoint3 diff = aStartPoint - aDestPoint;
    float dist = diff.Length();
    if (!(dist < 1.0f))
    {
            if (dist > 64.0f && diff.XYLength() < 6.4f)
                return false;
            if (!apActor || !apActor->GetCharController())
                return true;
            if (!tes->GetInterior() && !tes->IsCoordInLoadedArea(aDestPoint))
                return false;
            WaypointNode testdestnode;
            if (!PathHigh::CheckActorStandpoint(apActor, aDestPoint, testdestnode, 1, abDraw || bDrawSmoothFailures.uValue.b))
                return false;
            NiPoint3 startpt = aStartPoint;
            NiPoint3 destpt = testdestnode.GetCoord();
            float fdx = destpt.x - startpt.x;
            float fdy = destpt.y - startpt.y;
            NiPoint3 delta(fdx, fdy, 0.0f);
            if (!(delta.Length() <= fabs(destpt.z - startpt.z)))
            {
                aDestPoint = destpt;
                if (PathHigh::CastSmoothingPicks(apActor, startpt, destpt, abDraw))
                    return false;
                if (abDraw)
                {
                    NiColorA c1;
                    NiColorA c2;
                    c1.r = c1.g = 1.0f; c1.b = c1.a = 0.0f;
                    c2.g = 1.0f; c2.r = c2.b = c2.a = 0.0f;
                    NiAVObject* pline = MakeLine(startpt, c2, destpt, c1);
                    pline->AttachProperty(TESPathGrid::GetVertexColorProperty());
                    tes->AddTempDebugObject(pline, 50.0f);
                }
                return true;
            }
            if (startpt.z > destpt.z && apActor->IsAllowedToFall())
            {
                aDestPoint = destpt;
                return true;
            }
            if (bDrawSmoothFailures.uValue.b)
            {
                NiColorA c1;
                NiColorA c2;
                c1.r = 1.0f; c1.g = c1.b = c1.a = 0.0f;
                c2.g = 1.0f; c2.r = c2.b = c2.a = 0.0f;
                NiAVObject* pline = MakeLine(startpt, c2, destpt, c1);
                pline->AttachProperty(TESPathGrid::GetVertexColorProperty());
                tes->AddTempDebugObject(pline, 50.0f);
            }
            return false;
    }
    }
    return true;
}

// Whether something blocks the actor's capsule moving between two points: casts rays from the feet, middle and
// top of the capsule (the side rays offset by a third of its width) and reports the first hit that collides with
// the actor or is a blocking reference. Draws the rays and the hit shape for the debug target.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00687060 XB1.2.1 0x8243F9D0 PC1.2 0x00686A40 PC1.1 0x00670A80 PC1.0 0x00670D60 XB1.0 ?.
bool PathHigh::CastSmoothingPicks(Actor* apActor, const NiPoint3& aOrigin, const NiPoint3& aDest, bool abDrawFailure)
{
    if (PathHigh::bAllPointsReachable)
        return false;
    abDrawFailure = abDrawFailure || bDrawSmoothFailures.uValue.b;
    bhkCharacterController* pcon = apActor ? apActor->GetCharController() : 0;
    if (!pcon)
        return false;
    bhkWorld* pw = pcon->GetWorld();
    bhkAvoidBox* pab = pcon->spAvoidBox;
    if (!pw || !pab)
        return false;
    float fniheight = HK2NI(pab->Max.getSimdAt(2) - pab->Min.getSimdAt(2)) + HK2NI(pcon->QBSStepHeight());
    float fnihalfwidth = HK2NI(pab->Max.getSimdAt(1) - pab->Min.getSimdAt(1)) * 0.333f;
    CFilter fltr;
    fltr = pcon->GetCollisionFilter();
    fltr.SetLayer(L_PATHINGPICK);
    NiPoint3 nidir = aDest - aOrigin;
    hkVector4 hkdir;
    hkdir(0) = NI2HK(nidir.x);
    hkdir(1) = NI2HK(nidir.y);
    hkdir(2) = NI2HK(nidir.z);
    NiPoint3 niperp1(nidir.y, -nidir.x, 0.0f);
    NiPoint3 niperp2(-nidir.y, nidir.x, 0.0f);
    niperp1.Unitize();
    niperp2.Unitize();
    hkWorldRayCastInput inputA[6];
    for (int ip = 0; ip < 6; ip++)
    {
        NiPoint3 nistart = aOrigin;
        switch (ip)
        {
        case 0:
            nistart.z += HK2NI(pcon->QBSStepHeight());
            break;
        case 1:
            nistart.z += fniheight * 0.5f;
            break;
        case 2:
            nistart.z += HK2NI(pcon->QBSStepHeight());
            nistart = nistart + niperp1 * fnihalfwidth;
            break;
        case 3:
            nistart.z += HK2NI(pcon->QBSStepHeight());
            nistart = nistart + niperp2 * fnihalfwidth;
            break;
        case 4:
            nistart.z += fniheight;
            nistart = nistart + niperp1 * fnihalfwidth;
            break;
        case 5:
            nistart.z += fniheight;
            nistart = nistart + niperp2 * fnihalfwidth;
            break;
        }
        inputA[ip].m_filterInfo = fltr.iFilter;
        hkVector4 hkstart;
        hkstart(0) = NI2HK(nistart.x);
        hkstart(1) = NI2HK(nistart.y);
        hkstart(2) = NI2HK(nistart.z);
        inputA[ip].m_from = hkstart;
        inputA[ip].m_to.setAdd4(hkstart, hkdir);
        if (Main::pDebugTextReference == apActor && abDrawFailure)
        {
            NiColorA kGreen(0.0f, 1.0f, 0.0f, 0.0f);
            NiColorA kRed(1.0f, 0.0f, 0.0f, 0.0f);
            NiPoint3 kTo = nistart + nidir;
            NiAVObject* p3D = MakeLine(nistart, kRed, kTo, kGreen);
            tes->AddTempDebugObject(p3D, 50.0f);
            p3D->AttachProperty(TESPathGrid::GetVertexColorProperty());
        }
    }
    hkWorldRayCaster rayCaster;
    hkAllRayHitCollector collector;
    pw->MarkForWrite();
    const hkCollisionFilter* pFilter = pw->GethkWorld()->m_collisionFilter;
    hkBroadPhase* pBroadPhase = pw->GethkWorld()->m_broadPhase;
    rayCaster.castRayGroup(*pBroadPhase, inputA, 5, pFilter, &collector, 0);
    pw->UnMarkForWrite();
    const hkArray<hkWorldRayCastOutput>& kHits = collector.getHits();
    if (kHits.getSize())
    {
        hkShapePhantom* pOwner = pcon->GetShapePhantom() ? **pcon->GetShapePhantom() : 0;
        const hkCollidable* pOwnerCollidable = pOwner ? pOwner->getCollidable() : 0;
        UInt32 uiGroupFilter = (((pOwnerCollidable ? pOwnerCollidable->getCollisionFilterInfo() : 0) >> 16) << 16) | 0x1B;

        for (int ip = 0; ip < kHits.getSize(); ip++)
        {
            hkCollidable* pcol = (hkCollidable*)kHits[ip].m_rootCollidable;
            if (!pcol)
                continue;
            UInt32 uiInfo = pcol->getCollisionFilterInfo();
            bool bHit;
            switch (uiInfo & 0x3F)
            {
            case 0xC:
            case 0xE:
            case 0x10:
            {
                TESObjectREFR* pcolref = TESObjectREFR::FindReferenceFor3D(GetAVObjectForCollidable(pcol));
                if (!pcolref)
                    continue;
                bHit = pcolref->GetDangerous();
                break;
            }
            default:
                bHit = bhkCollisionFilter::IsCollisionEnabled(CFilter(uiInfo), CFilter(uiGroupFilter));
                break;
            }
            if (!bHit)
                continue;
            if (abDrawFailure)
            {
                NiColorA kRed(1.0f, 0.0f, 0.0f, 0.0f);
                NiColorA kGreen(0.0f, 1.0f, 0.0f, 0.0f);
                NiAVObject* p3D = MakeLine(aOrigin, kGreen, aDest, kRed);
                p3D->AttachProperty(TESPathGrid::GetVertexColorProperty());
                tes->AddTempDebugObject(p3D, 50.0f);
                const hkShape* pShape = pcol->getShape();
                bhkShape* pshape = pShape ? (bhkShape*)const_cast<hkShape*>(pShape)->getUserData() : 0;
                if (pshape)
                {
                    NiNode* pnode = new NiNode(0);
                    pshape->BuildDisplayGeometry(pnode);
                    NiPointer<NiWireframeProperty> spwire = new NiWireframeProperty;
                    spwire->SetWireframe(true);
                    const hkTransform& kTransform = *(const hkTransform*)pcol->getMotionState();
                    NiMatrix3 rot;
                    HK2NI(&rot, &kTransform);
                    pnode->SetRotate(rot);
                    NiPoint3 kTranslate;
                    pnode->SetTranslate(*HK2NI(&kTranslate, &kTransform.getTranslation()));
                    pnode->AttachProperty(TESPathGrid::GetVertexColorProperty());
                    pnode->AttachProperty(spwire);
                    tes->AddTempDebugObject(pnode, 50.0f);
                }
            }
            return true;
        }
    }
    return false;
}

// GLOBAL PC1.2.1 0x00B06A2C XB1.2.1 0x82A704CC PC1.2 0x00B06A2C PC1.1 0x00AEF1F0 PC1.0 0x00AD84C0 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> uGridsToLoad;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00683C20 XB1.2.1 0x8243A388 PC1.2 0x00683600 PC1.1 0x0066DE00 PC1.0 0x0066E0E0 XB1.0 ?.
void PathHigh::ClearBadConnections()
{
    while (!BadConnections.IsEmpty())
    {
        delete BadConnections.m_item;
        BadConnections.RemoveHead();
    }
}

// FUNCTION PC1.2.1 0x00684930 XB1.2.1 ? PC1.2 0x00684310 PC1.1 0x0066F340 PC1.0 0x0066F620 XB1.0 ?.
PathHigh::~PathHigh()
{
    HighPathPoints.ClearList();
    ClearBadConnections();
    StopAvoidance();
    ClearDrawnHighPath();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00688120 XB1.2.1 0x8243B810 PC1.2 0x00687B00 PC1.1 0x00671980 PC1.0 0x00671C60 XB1.0 ?.
void PathHigh::MoveActor(Actor* apActor)
{
    char ptempstring[260];
    Actor* pmoveactor = apActor->GetHorse();
    if (!pmoveactor || !apActor->ParentIsHorse())
        pmoveactor = apActor;
    if (!pmoveactor->CanMove())
        return;
    pmoveactor->ClearMoveMode(0x30);
    AdvanceRoadPath(apActor);
    if (bDrawPaths && !spDrawNode)
        DrawHighPath(pmoveactor);
    WaypointNode* waypoint = (WaypointNode*)HighPathPoints.GetFirstNode();
    if (waypoint)
    {
    bool bdownhill = false;
    const NiPoint3* point = &waypoint->GetCoord();
    NiPoint3* pos = (NiPoint3*)&apActor->GetLocationOnReference();
    NiPoint3 ptdelta = *pos - *point;
    float zDistance = ptdelta.z;
    if (zDistance > 0.0f)
        bdownhill = true;
    zDistance = fabs(zDistance);
    NiPoint3 flat( ptdelta.x, ptdelta.y, 0.0f );
    float length = flat.SqrLength();
    float fdistance = (float)sqrt(length);
    bool bsetlastdistance = true;
    if (fdistance > fLastDistance)
    {
        if (fdistance < 100.0f || fLastDistance < 100.0f)
            fError = fdistance - fLastDistance;
        bsetlastdistance = false;
    }
    else
        fError = 0.0f;
    bool batpathpoint = false;
    if (!bSnapToAngle.uValue.b && !bPathMovementOnly.uValue.b && waypoint->GetNext())
    {
        float freachdistance = 20.0f;
        if (pmoveactor->GetCharController() && pmoveactor->GetCharController()->QQuadruped())
            freachdistance = 0.0f;
        if (pmoveactor->IsRunning())
            freachdistance += 20.0f;
        if (pmoveactor->IsHorse())
            freachdistance += 20.0f;
        if (PathHigh::IsActorAtPoint(pmoveactor, waypoint->GetCoord(), freachdistance, true))
            batpathpoint = true;
    }
    if (pmoveactor->IsRunning())
    {
        float ffinalDist = apActor->GetDistanceFromPoint(GetCurrentLowTargetCoord());
        float fwalkdist = pmoveactor->GetRunSpeed() * fPathPointWalkTime.uValue.f;
        if (ffinalDist - fDestRadius < fwalkdist)
        {
            pmoveactor->ClearMoveMode(0x200);
            pmoveactor->SetMoveMode(0x100);
        }
    }
    float fpathreachdist = fPathPointReachDistance.uValue.f;
    if (!waypoint->GetNext() && IsCurrentLowTargetFinalTarget())
        fpathreachdist = GetDestRadius();
    else if (waypoint->IsPreferred() && pmoveactor->IsSwimming())
        fpathreachdist = pmoveactor->GetHeight() * 0.75f;
    bool bcloseZ = false;
    bool advance = true;
    if (!apActor->IsSwimming())
    {
        if (!waypoint->IsPathPoint() && waypoint->GetNext())
            bcloseZ = true;
        else if (zDistance < fPathPointZDistanceAllowance.uValue.f)
            bcloseZ = true;
    }
    else if (!waypoint->IsPreferred() && waypoint->GetNext())
        bcloseZ = true;
    else if (zDistance < fpathreachdist)
        bcloseZ = true;
    else if (fpathreachdist > fdistance)
        advance = false;
    if (fdistance < fpathreachdist || fError > fPathPointReachDistanceError.uValue.f || batpathpoint)
    {
        if (!bcloseZ)
        {
            if (!pmoveactor->IsSwimming() && (!pmoveactor->IsAllowedToFall() || !bdownhill) && fdistance < 50.0f)
            {
                bhkCharacterController* pcon = pmoveactor->GetCharController();
                if (pcon && !pcon->getState())
                {
                    eFailState = FAIL_TRYRIGHT;
                    fFailureTime = 1000.0f;
                }
            }
        }
        else
        {
            bool grounded = false;
            if (waypoint->IsPathPoint())
            {
                grounded = true;
                LastWaypoint = waypoint->GetCoord();
            }
            HighPathPoints.RemoveNode((WaypointNode*)waypoint);
            waypoint = (WaypointNode*)HighPathPoints.GetFirstNode();
            bool skipped = false;
            if (waypoint)
            {
                WaypointNode* pnextnode = waypoint->GetNext();
                if (pnextnode && !pnextnode->GetNext())
                {
                    NiPoint3 finalloc = pmoveactor->GetLocationOnReference();
                    NiPoint3 nextdist = pnextnode->GetCoord();
                    if (LengthCheck(&finalloc, nextdist, 500.0f) < 0 && nextdist.z - finalloc.z < 100.0f)
                    {
                        bool breachable;
                        if (grounded)
                            breachable = PathHigh::CheckPathPointReachableFast(pmoveactor, nextdist, finalloc);
                        else
                            breachable = PathHigh::CheckPointReachableFast(pmoveactor, nextdist, finalloc);
                        if (breachable)
                        {
                            HighPathPoints.RemoveNode((WaypointNode*)waypoint);
                            waypoint = (WaypointNode*)HighPathPoints.GetFirstNode();
                            skipped = true;
                        }
                    }
                }
            }
            if (waypoint)
            {
                if (!skipped)
                {
                    NiPoint3 movedir = (*((NiPoint3*)&pmoveactor->GetLocationOnReference()) - waypoint->GetCoord());
                    WaypointNode testnode;
                    if (LengthCheck(&movedir, 1000.0f) < 0 && !PathHigh::CheckActorWaypoint(pmoveactor, waypoint, testnode, 0, 0))
                    {
                        InitHighPathData();
                        SetPathingFailed(true);
                        apActor->SetMovementComplete(1);
                        pmoveactor->SetMovementComplete(1);
                        if (Main::pDebugTextReference == apActor
                            && (MenuConsole::Instance(true)->IsVisible() || CombatController::GetShowVerboseMessages()))
                        {
                            sprintf(ptempstring, "Actor '%s' stopping path at invalid point.", pmoveactor->GetFormEditorID());
                            Interface::PrintLine(ptempstring);
                        }
                        return;
                    }
                }
            }
            else
            {
                if (GetBadPath())
                    SetPathingFailed(true);
                pmoveactor->SetMovementComplete(1);
                apActor->SetMovementComplete(1);
                ClearBadConnections();
                if (pAvoider)
                    pAvoider->InitAvoidData();
                if (Main::pDebugTextReference == apActor
                    && (MenuConsole::Instance(true)->IsVisible() || CombatController::GetShowVerboseMessages()))
                {
                    sprintf(ptempstring, "Actor '%s' indicating pathing completed succesfully.", apActor->GetFormEditorID());
                    Interface::PrintLine(ptempstring);
                }
            }
            InitProgressiveData();
            bsetlastdistance = false;
            if (!waypoint)
            {
                CheckForCellExpansion(pmoveactor);
                return;
            }
            NiPoint3 offset;
            offset = pmoveactor->GetLocationOnReference() - waypoint->GetCoord();
            offset.z = 0.0f;
            fdistance = offset.Length();
        }
    }
    if (tes->IsCoordInLoadedArea(waypoint->GetCoord()) && pAvoider)
    {
        AVOID_STATE oldstate = pAvoider->GetAvoidState();
        pAvoider->UpdateAvoidance(pmoveactor, waypoint);
        if (pAvoider->GetAvoidState() == AVOIDING_FORCENEWPATH)
        {
            BuildPathToPoint(apActor, GetCurrentLowTargetCoord(), false);
            return;
        }
        if (!pAvoider->GetAvoidState() && oldstate)
        {
            InitProgressiveData();
        }
    }
    if (advance)
        MoveActorRotate(pmoveactor);
    bool bFailPath = pAvoider && pAvoider->GetAvoidState() == AVOIDING_FAILED;
    if (!bFailPath)
    {
        if (!IsHandlingFail())
        {
            Animation* panim = pmoveactor->GetAnimation();
            if (!bPathMovementOnly.uValue.b && (!panim || !panim->ShouldBeMoving()))
            {
                bsetlastdistance = false;
                InitProgressiveData();
            }
            else if ((cFlags & 0x20) || (pAvoider && pAvoider->GetAvoidState() == AVOIDING_WAITING))
            {
                InitProgressiveData();
            }
            else if (!CheckProgress(fdistance))
            {
                AdvanceFailState(pmoveactor);
                if (GetPathingFailed())
                {
                    bool bSnap = false;
                    if (!(LastWaypoint.x != 3.402823466e+38F || apActor->IsInCombat(true) || apActor->IsSwimming()))
                    {
                        double climb = waypoint->GetCoord().z - (double)apActor->GetLocationOnReference().z;
                        const double& rClimb = climb;
                        if (apActor->GetHeight() < rClimb)
                        {
                            NiPoint3 offset = (waypoint->GetCoord() - apActor->GetLocationOnReference());
                            offset.z = 0.0f;
                            if (offset.Length() < 2048.0f)
                                bSnap = true;
                        }
                    }
                    bool bFailed = false;
                    if (!bSnap)
                    {
                        bhkCharacterController* pcon = pmoveactor->GetCharController();
                        if (!pcon || (!pcon->CheckInsideOfObject() && pcon->CheckGoodPos(pmoveactor->GetLocationOnReference(), 0, 0, 0)))
                            bFailed = true;
                    }
                    if (!bFailed)
                    {
                        WaypointNode* target = waypoint;
                        if (!waypoint->IsPathPoint())
                        {
                            TESConnectedPoint* pgoalpoint = (TESConnectedPoint*)AStarGrid::GetLowestCostLoadedPoint(waypoint->GetCoord(), pmoveactor, 0, 0);
                            if (pgoalpoint)
                            {
                                TESConnectedPoint* pstartpoint = (TESConnectedPoint*)AStarGrid::GetLowestCostLoadedPoint(pmoveactor->GetLocationOnReference(), pmoveactor, 0, 0);
                                if (!pstartpoint || pstartpoint == pgoalpoint)
                                    target = (WaypointNode*)HighPathPoints.InsertNodeAfter(pgoalpoint->GetCoord(), 0);
                            }
                        }
                        if (target)
                        {
                            apActor->SetPosition(target->GetCoord());
                            InitProgressiveData();
                            return;
                        }
                    }
                    bFailPath = true;
                }
            }
            if (!bFailPath && bsetlastdistance)
                fLastDistance = fdistance;
        }
        if (!bFailPath && bPathMovementOnly.uValue.b && pmoveactor->IsMoving())
        {
            pmoveactor->ClearMoveModeAll();
            pmoveactor->SetNoCollision(true);
            NiPoint3 movedir = (waypoint->GetCoord() - pmoveactor->GetLocationOnReference());
            movedir.Unitize();
            float fFrameTime = appTimer.GetSeconds();
            movedir *= fFrameTime * apActor->GetCurrentSpeed();
            NiPoint3* moverPos = (NiPoint3*)&pmoveactor->GetLocationOnReference();
            NiPoint3 target( moverPos->x + movedir.x, moverPos->y + movedir.y, moverPos->z + movedir.z );
            pmoveactor->SetLocationOnReference(target);
        }
        }
        if (bFailPath)
        {
            if (waypoint->IsPathPoint() && AddBadConnection(waypoint->GetCoord(), apActor))
            {
                BuildPathToPoint(apActor, GetCurrentLowTargetCoord(), true);
                if (Main::pDebugTextReference == apActor
                    && (MenuConsole::Instance(true)->IsVisible() || CombatController::GetShowVerboseMessages()))
                {
                    sprintf(ptempstring, "Actor '%s' added bad connection for failure. Trying again.", pmoveactor->GetFormEditorID());
                    Interface::PrintLine(ptempstring);
                }
                return;
            }
            InitHighPathData();
            SetPathingFailed(true);
            apActor->SetMovementComplete(1);
            pmoveactor->SetMovementComplete(1);
            if (Main::pDebugTextReference == apActor
                && (MenuConsole::Instance(true)->IsVisible() || CombatController::GetShowVerboseMessages()))
            {
                sprintf(ptempstring, "Actor '%s' indicating pathfinding has failed.", pmoveactor->GetFormEditorID());
                Interface::PrintLine(ptempstring);
            }
            return;
        }
    }
    else
    {
        apActor->SetMovementComplete(1);
        pmoveactor->SetMovementComplete(1);
        if (cFlags & 0x80)
            SetPathingFailed(true);
    }
    CheckForCellExpansion(pmoveactor);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00684F40 XB1.2.1 0x8243AF80 PC1.2 0x00684920 PC1.1 0x0066E1E0 PC1.0 0x0066E4C0 XB1.0 ?.
void PathHigh::ExpandHighPathForNewCells(Actor* apActor)
{
    WaypointNode* pFirst;
    WaypointNode* pNext;
    if (!HighPathPoints.FindNextToLastSegment(pNext, pFirst))
        return;
    NiPoint3 kStart;
    NiPoint3 kEnd;
    if (pNext)
    {
        pNext->SetNext(pFirst->GetNext());
        delete pFirst;
        pFirst = 0;
        kStart = pNext->GetCoord();
        kEnd = HighPathPoints.ItemsInList()->GetCoord();
    }
    else
    {
        HighPathPoints.RemoveNode((WaypointNode*)pFirst);
        kStart = apActor->GetLocationOnReference();
        HighPathPoints.InsertNodeAfter(kStart, 0);
        kEnd = HighPathPoints.ItemsInList()->GetCoord();
    }
    if (Main::pDebugTextReference == apActor
        && (MenuConsole::Instance(true)->IsVisible() || CombatController::GetShowVerboseMessages()))
    {
        char buffer[260];
        sprintf(buffer, "Actor '%s' expanding high level path for new cells.", apActor->GetFormEditorID());
        Interface::PrintLine(buffer);
    }
    AStarGrid request;
    request.SetTempPath(bTempPath);
    request.BuildFullPath(kStart, kEnd, apActor, false);
    request.ExpandWaypointList(&HighPathPoints);
    QuickSmoothPath(apActor);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00683DB0 XB1.2.1 ? PC1.2 0x00683790 PC1.1 0x0066EAE0 PC1.0 0x0066EDC0 XB1.0 ?.
bool PathHigh::IsHandlingFail()
{
    bool result = false;
    switch (eFailState)
    {
    case FAIL_TRYLEFT:
        if (pAvoider && pAvoider->GetAvoidState() == AVOIDING_LEFTANGLE)
            result = true;
        break;
    case FAIL_TRYRIGHT:
        if (pAvoider && pAvoider->GetAvoidState() == AVOIDING_RIGHTANGLE)
            result = true;
        break;
    }
    return result;
}

// FUNCTION PC1.2.1 0x00682530 XB1.2.1 ? PC1.2 0x00681EC0 PC1.1 0x0066CE50 PC1.0 0x0066D130 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int>,Actor *,PathingData *>;

// FUNCTION PC1.2.1 0x00682550 XB1.2.1 0x82439F90 PC1.2 0x00681EE0 PC1.1 0x0066CEE0 PC1.0 0x0066D1C0 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, Actor *, PathingData * >;

// FUNCTION PC1.2.1 0x00682ED0 XB1.2.1 0x82439FF8 PC1.2 0x00682860 PC1.1 0x0066D430 PC1.0 0x0066D710 XB1.0 ?.
template class NiTPointerMap<Actor *, PathingData * >;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00686A40 XB1.2.1 0x8243EDC0 PC1.2 0x00686420 PC1.1 0x00670510 PC1.0 0x006707F0 XB1.0 ?.
NiPoint3 PathHigh::GetNextBestPointForStraightTestBetweenNodes(Actor* apActor, const NiPoint3& aStartPoint, const NiPoint3& aDestPoint)
{
    NiPoint3 increment = aDestPoint - aStartPoint;
    NiPoint3 xy = increment;
    xy.z = 0.0f;
    float fxyLength = xy.Length();
    if (fxyLength <= 64.0f)
        return aDestPoint;
    increment.Unitize();
    increment.x = increment.x * 64.0f;
    increment.y = increment.y * 64.0f;
    increment.z = increment.z * 64.0f;
    if (increment.XYLength() <= 25.0f)
        return aDestPoint;
    float fnistep = 64.0f;
    if (apActor)
    {
        bhkCharacterController* pcon = apActor->GetCharController();
        if (pcon)
            fnistep = pcon->fStepHeight * 6.999040126800537f;
    }
    NiPoint3 standPoints[64];
    NiPoint3 checkPoints[64];
    standPoints[0] = aStartPoint;
    checkPoints[0] = aStartPoint;
    checkPoints[1] = aStartPoint + increment;
    WaypointNode tempNode;
    if (!PathHigh::CheckActorStandpoint(apActor, checkPoints[1], tempNode, 1, 0))
        return checkPoints[1];
    standPoints[1] = tempNode.GetCoord();
    SInt32 icurrentPoint = 2;
    bool bStop = false;
    while (!bStop && icurrentPoint < 64)
    {
        NiPoint3 lastDelta = standPoints[icurrentPoint - 1] - standPoints[icurrentPoint - 2];
        lastDelta.Unitize();
        checkPoints[icurrentPoint] = standPoints[icurrentPoint - 1] + lastDelta * 64.0f;
        if (!PathHigh::CheckActorStandpoint(apActor, checkPoints[icurrentPoint], tempNode, 1, 0))
            break;
        standPoints[icurrentPoint] = tempNode.GetCoord();
        NiPoint3 thisXYDistVect = standPoints[icurrentPoint] - standPoints[0];
        float fXYDistCurrentPoint = NiPoint3(thisXYDistVect.x, thisXYDistVect.y, 0.0f).Length();
        if (fXYDistCurrentPoint > fxyLength)
            return aDestPoint;
        float fdeltaZ = standPoints[icurrentPoint].z - standPoints[0].z;
        for (SInt32 i = 1; i < icurrentPoint; i++)
        {
            NiPoint3 xyDistVect = standPoints[i] - standPoints[0];
            float fthisZCoord = NiPoint3(xyDistVect.x, xyDistVect.y, 0.0f).Length() / fXYDistCurrentPoint * fdeltaZ + standPoints[0].z;
            if (fabs(fthisZCoord - standPoints[i].z) >= fnistep)
            {
                bStop = true;
                break;
            }
        }
        if (!bStop)
            icurrentPoint++;
    }
    return standPoints[icurrentPoint - 1];
}

// Game settings defined in this file.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00683A70 XB1.2.1 ? PC1.2 0x00683400 PC1.1 0x0066D710 PC1.0 0x0066D9F0 XB1.0 ?.
bool PathHigh::GetBadPath()
{
    return (cFlags & 0x80) ? true : false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00683A80 XB1.2.1 ? PC1.2 0x00683410 PC1.1 0x0066D720 PC1.0 0x0066DA00 XB1.0 ?.
void PathHigh::SetBadPath(bool abVal)
{
    if (abVal)
        cFlags |= 0x80;
    else
        cFlags &= 0x7F;
}

// Checks whether a horse has room to turn 45 degrees to either side.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00684CB0 XB1.2.1 0x8243A708 PC1.2 0x00684690 PC1.1 0x0066DFE0 PC1.0 0x0066E2C0 XB1.0 ?.
bool PathHigh::CheckCanRotate(Actor* apActor, bool& abOutLeftSafe, bool& abOutRightSafe)
{
    if (!apActor || !apActor->IsHorse())
        return true;
    bhkCharacterController* pcon = apActor->GetCharController();
    if (!pcon || !(pcon->GetFlags() & 1))
        return true;
    NiPoint3 pos = apActor->GetData()->Location;
    float radius = pcon->GetRadius();
    abOutRightSafe = true;
    NiPoint3 checkpos;
    checkpos.x = 0.0f;
    radius = radius * 6.999040126800537f;
    checkpos.y = radius * 2.5f;
    checkpos.z = 0.0f;
    NiMatrix3 rot = NiMatrix3::IDENTITY;
    NiPoint3 offset;
    rot.MakeZRotation(apActor->GetHeading() + 0.7853981852531433f);
    NiMatrix3::TransformVertices(rot, NiPoint3::ZERO, 1, &checkpos, &offset);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    NiPoint3 test(offset.x + pos.x, offset.y + pos.y, offset.z + pos.z);
#else
    NiPoint3 test(offset.x + pos.x, pos.y + offset.y, pos.z + offset.z);
#endif
    offset = test;
    if (!pcon->CheckGoodPos(offset, 1, 0, 0))
        abOutRightSafe = false;
    abOutLeftSafe = true;
    rot.MakeZRotation(apActor->GetHeading() - 0.7853981852531433f);
    NiMatrix3::TransformVertices(rot, NiPoint3::ZERO, 1, &checkpos, &offset);
    {
        NiPoint3 test2(offset.x + pos.x, offset.y + pos.y, offset.z + pos.z);
        offset = test2;
    }
    if (!pcon->CheckGoodPos(offset, 1, 0, 0))
        abOutLeftSafe = false;
    return abOutLeftSafe || abOutRightSafe;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00684EC0 XB1.2.1 0x8243A970 PC1.2 0x006848A0 PC1.1 0x0066F530 PC1.0 0x0066F810 XB1.0 ?.
void PathHigh::InitHighPathData()
{
    ClearDrawnHighPath();
    StopAvoidance();
    HighPathPoints.ClearList();
    InitProgressiveData();
    NiPoint3 kMax( FLT_MAX, FLT_MAX, FLT_MAX );
    LastWaypoint = kMax;
    eFailState = FAIL_NONE;
    cFlags = 0;
}

// Inlined; no PC body.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void PathHigh::StopAvoidance()
{
    if (pAvoider)
    {
        delete pAvoider;
        pAvoider = 0;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00683AA0 XB1.2.1 ? PC1.2 0x00683430 PC1.1 0x0066D7F0 PC1.0 0x0066DAD0 XB1.0 ?.
bool PathHigh::IsHighPathTargetOnly()
{
    if (HighPathPoints.GetFirstNode())
        return ((WaypointNode*)HighPathPoints.GetFirstNode())->GetNext() == 0;
    return false;
}

// Frees the jump check cache.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00684710 XB1.2.1 ? PC1.2 0x006840F0 PC1.1 0x0066F1B0 PC1.0 0x0066F490 XB1.0 ?.
void PathHigh::ClearCachedStandPoints()
{
    while (!CachedStandPoints.IsEmpty())
    {
        delete CachedStandPoints.m_item;
        CachedStandPoints.RemoveHead();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006847B0 XB1.2.1 0x82440B20 PC1.2 0x00684190 PC1.1 0x0066F240 PC1.0 0x0066F520 XB1.0 ?.
void PathHigh::StartAvoidance()
{
    PathAvoider* pCurrent = pAvoider;
    if (!pCurrent)
    {
        pAvoider = new PathAvoider;
        pAvoider->SetDrawNode(spDrawNode);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00683BE0 XB1.2.1 ? PC1.2 0x00683570 PC1.1 0x0066DDA0 PC1.0 0x0066E080 XB1.0 ?.
void PathHigh::ToggleHighPathLines()
{
    PathHigh::bDrawPaths = !PathHigh::bDrawPaths;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00684830 XB1.2.1 0x82440D30 PC1.2 0x00684210 PC1.1 0x0066F2B0 PC1.0 0x0066F590 XB1.0 ?.
void PathHigh::ClearDrawnHighPath()
{
    if (spDrawNode)
    {
        NiNode* pparent = spDrawNode->GetParent();
        if (pparent)
        {
            pparent->DetachChild(spDrawNode);
            pparent->UpdateProperties();
        }
        spDrawNode = 0;
        if (GetPathAvoider())
            GetPathAvoider()->SetDrawNode(0);
    }
}

// Frame of the last straight path test.
// GLOBAL PC1.2.1 0x00B3C084 XB1.2.1 ? PC1.2 0x00B3C084 PC1.1 0x00AFEAA4 PC1.0 0x00AE5224 XB1.0 ?. Name src: OR PDB
UInt32 PathHigh::iLastFrame;
// Straight path tests run this frame.
// GLOBAL PC1.2.1 0x00B3C080 XB1.2.1 ? PC1.2 0x00B3C080 PC1.1 0x00AFEAA0 PC1.0 0x00AE5220 XB1.0 ?. Name src: OR PDB
UInt32 PathHigh::iStraightPathCount;

// Rebuilds the high path when its first waypoint is in a loaded exterior cell.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00686060 XB1.2.1 0x8243ADC0 PC1.2 0x00685A40 PC1.1 0x0066F5B0 PC1.0 0x0066F890 XB1.0 ?.
void PathHigh::CheckForCellExpansion(Actor* apActor)
{
    if (tes->GetLastLoadedExteriors()->IsEmpty())
        return;
    WaypointNode* pprevnode = 0;
    if (!HighPathPoints.FindNode(HighPathPoints.ItemsInList(), pprevnode))
        return;
    NiPoint3 destprevpt;
    if (pprevnode)
        destprevpt = pprevnode->GetCoord();
    else
        destprevpt = HighPathPoints.ItemsInList()->GetCoord();
    SInt32 iptcellx = FastFloatToInt(destprevpt.x) >> 12;
    SInt32 iptcelly = FastFloatToInt(destprevpt.y) >> 12;
    for (BSSimpleList<TESObjectCELL*>* plist = tes->GetLastLoadedExteriors(); plist; plist = plist->m_pkNext)
    {
        if (plist->IsEmpty())
            break;
        TESObjectCELL* pcell = (TESObjectCELL*)plist->m_item;
        SInt32 inewcellx = pcell->GetDataX();
        SInt32 inewcelly = pcell->GetDataY();
        if (inewcellx == iptcellx && inewcelly == iptcelly)
        {
            ExpandHighPathForNewCells(apActor);
            return;
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00689230 XB1.2.1 0x8243E438 PC1.2 0x00688C10 PC1.1 0x006729D0 PC1.0 0x00672CB0 XB1.0 ?.
bool PathHigh::CheckForStraightPath(Actor* apActor, const NiPoint3& aStartPoint, const NiPoint3& aDestPoint)
{
    if (PathHigh::bAllPointsReachable)
        return true;
    if (pModelLoader && !tes->GetInterior() && tes->GetWorldSpace())
    {
        TESObjectCELL* pstartcell = tes->GetWorldSpace()->GetCellFromWorldCoord(aStartPoint);
        if (!pstartcell || pModelLoader->IsFileQueuedForCell(pstartcell))
            return false;
        TESObjectCELL* pendcell = tes->GetWorldSpace()->GetCellFromWorldCoord(aDestPoint);
        if (pendcell != pstartcell && (!pendcell || pModelLoader->IsFileQueuedForCell(pendcell)))
            return false;
    }
    bool bretval = false;
    if (apActor && LengthCheck(&aStartPoint, aDestPoint, 2048.0f) < 0)
        bretval = PathHigh::CanActorMoveBetweenPointsFar(apActor, aStartPoint, aDestPoint, false);
    return bretval;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00686300 XB1.2.1 0x8243DD80 PC1.2 0x00685CE0 PC1.1 0x0066FE40 PC1.0 0x00670120 XB1.0 ?.
void PathHigh::TryRemoveFirstPoints(Actor* apActor)
{
    if (!apActor || !apActor->GetCharController())
        return;
    if (LengthCheck(&apActor->GetLocationOnReference(), pPlayer->GetLocationOnReference(), 2048.0f) >= 0)
        return;
    NiPoint3 kPos = apActor->GetData()->Location;
    kPos.z += apActor->GetHeight() * 0.5f;
    SInt32 i = 0;
    WaypointNode* pPrev = (WaypointNode*)HighPathPoints.GetFirstNode();
    if (!pPrev)
        return;
    WaypointNode* pNext = pPrev->GetNext();
    do
    {
        if (!pNext)
            return;
        NiPoint3 kNext = pNext->GetCoord();
        float fDistance = apActor->GetDistanceFromPoint(kNext);
        if (!(fDistance < 800.0f) || pPrev->IsPreferred())
            return;
        if (!(fDistance < 50.0f) && !PathHigh::CheckPointVisible(kPos, kNext))
            return;
        HighPathPoints.RemoveNode((WaypointNode*)pPrev);
        pPrev = pNext;
        pNext = pNext->GetNext();
        if (++i >= 2)
            return;
    } while (pPrev);
}

// Whether an actor near the player (fighting or following it) can walk the straight line between two points: checks the
// cache, allows one new test per frame, then walks the smoothed waypoints from the start towards the end.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00688DC0 XB1.2.1 0x8243F180 PC1.2 0x006887A0 PC1.1 0x00672590 PC1.0 0x00672870 XB1.0 ?.
bool PathHigh::CanActorMoveBetweenPointsFar(Actor* apActor, const NiPoint3& aStartPoint, const NiPoint3& aDestPoint, bool abDraw)
{
    if (PathHigh::bAllPointsReachable || !apActor)
        return true;
    BaseProcess* pprocess = apActor->GetCurrentAIProcess();
    if (!pprocess || pprocess->GetProcessLevel())
        return true;
    pprocess = apActor->GetCurrentAIProcess();
    if ((PlayerCharacter*)pprocess->GetTarget() != pPlayer)
    {
        TESPackage* ppack = pprocess->GetPackageThatIsRunning();
        if (!ppack || !ppack->GetPackageTarget() || ppack->GetPackageTarget()->GetTargReference() != pPlayer)
            return false;
    }
    if (LengthCheck(&pPlayer->GetLocationOnReference(), apActor->GetLocationOnReference(), 2048.0f) >= 0)
        return false;
    ((float*)&apActor->GetLocationOnReference());
    ((float*)&pPlayer->GetLocationOnReference());
    if (!CloseEnough(&aStartPoint, &apActor->GetLocationOnReference(), 5.0f))
        return false;
    if (!CloseEnough(&aDestPoint, &pPlayer->GetLocationOnReference(), 5.0f))
        return false;
    if (LengthCheck(&aStartPoint, aDestPoint, 5.0f) < 0)
        return true;
    bool bsuccess = false;
    if (PathHigh::FindCachedStraightPath(apActor, aStartPoint, aDestPoint, bsuccess))
        return bsuccess;
    UInt32 iframe = Main::iFrameCounter;
    if (PathHigh::iLastFrame == iframe)
    {
        if (++PathHigh::iStraightPathCount > 1)
            return false;
    }
    else
    {
        PathHigh::iLastFrame = iframe;
        PathHigh::iStraightPathCount = 1;
    }
    NiPoint3 checkpoint = aStartPoint;
    checkpoint.z = apActor->GetHeight() + checkpoint.z;
    NiPoint3 checkdest = aDestPoint;
    checkdest.z = checkdest.z + 30.0f;
    if (!PathHigh::CheckPointVisible(checkpoint, checkdest))
    {
        PathHigh::AddCachedStraightPath(apActor, aStartPoint, aDestPoint, 0);
        return false;
    }
    if (apActor->IsSwimming() && apActor->IsPointDeepUnderwater(*((NiPoint3*)&aStartPoint), apActor->GetParentCell(), 0.875f)
        && apActor->IsPointDeepUnderwater(*((NiPoint3*)&aDestPoint), apActor->GetParentCell(), 0.875f))
        return true;
    {
        WaypointNode startnode;
        PathHigh::CheckActorStandpoint(apActor, aStartPoint, startnode, 0, abDraw || bDrawSmoothFailures.uValue.b);
        NiPoint3 testpoint = startnode.GetCoord();
        bool bdraw = abDraw;
        for (;;)
        {
            bool bcontinue = true;
            for (;;)
            {
                PathHigh::bIgnoreCache = true;
                NiPoint3 testdestpoint = PathHigh::GetNextBestPointForStraightTestBetweenNodes(apActor, testpoint, aDestPoint);
                PathHigh::bIgnoreCache = false;
                if ((testdestpoint - aDestPoint).Length() < 64.0f)
                    bcontinue = false;
                if (!PathHigh::CanActorMoveBetweenPointsClose(apActor, testpoint, testdestpoint, bdraw))
                {
                    PathHigh::AddCachedStraightPath(apActor, aStartPoint, aDestPoint, 0);
                    return false;
                }
                if (!bcontinue)
                    break;
                testpoint = testdestpoint;
            }
            if (bdraw || !bDebugSmoothing.uValue.b || Main::pDebugTextReference != apActor)
                break;
            testpoint = aStartPoint;
            bdraw = true;
        }
    }
    PathHigh::AddCachedStraightPath(apActor, aStartPoint, aDestPoint, 1);
    return true;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00685EA0 XB1.2.1 0x82440BC8 PC1.2 0x00685880 PC1.1 0x0066FC50 PC1.0 0x0066FF30 XB1.0 ?.
void PathHigh::DrawHighPath(Actor* apActor)
{
    if (spDrawNode)
        ClearDrawnHighPath();
    if (apActor)
        HighPathPoints.InsertNodeAfter(apActor->GetLocationOnReference(), 0);
    spDrawNode = HighPathPoints.DrawWaypointList();
    if (spDrawNode)
    {
        NiNode* proadpath3D = DrawCurrentLowPath(apActor);
        if (proadpath3D)
            spDrawNode->AttachChild(proadpath3D, true);
        spDrawNode->AttachProperty(TESPathGrid::GetVertexColorProperty());
        tes->GetRoot()->AttachChild(spDrawNode, true);
        spDrawNode->UpdateProperties();
        spDrawNode->UpdateEffects();
        spDrawNode->Update(0.0f, false);
    }
    if (apActor)
        HighPathPoints.RemoveNode((WaypointNode*)HighPathPoints.GetFirstNode(), 0);
    if (pAvoider)
        pAvoider->SetDrawNode(spDrawNode);
}

extern SettingT<INISettingCollection> fAnimationMult;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00685880 XB1.2.1 ? PC1.2 0x00685260 PC1.1 0x0066F800 PC1.0 0x0066FAE0 XB1.0 ?.
bool PathHigh::CheckProgress(float afDistance)
{
    bool bResult = true;
    afDistance = fLastDistance - afDistance;
    if ((afDistance > 0.0f && fFailureTime == 0.0f) || afDistance / fFailureTime > 1.0f)
    {
        fFailureTime = 0.0f;
        if (pAvoider)
            pAvoider->SetAvoidTime(0.0f);
    }
    else
    {
        float fLimit = fPathPointFailureTimeLimit.uValue.f;
        if (pAvoider)
        {
            SInt32 iState = pAvoider->GetAvoidState();
            if (iState && iState != 7)
                fLimit = fPathAvoidanceTimeOut.uValue.f;
        }
        fLimit = fLimit / fAnimationMult.uValue.f;
        float fStep = fLimit / 5.0f;
        float fDelta = appTimer.GetSeconds();
        fDelta = fDelta > fStep ? fStep : fDelta;
        fFailureTime = fDelta + fFailureTime;
        if (fFailureTime > fLimit)
        {
            if (pAvoider && pAvoider->ClearLastDoor())
                fFailureTime = 0.0f;
            else
                bResult = false;
        }
    }
    return bResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00683B90 XB1.2.1 ? PC1.2 0x00683520 PC1.1 0x0066DD50 PC1.0 0x0066E030 XB1.0 ?.
float PathHigh::GetAvoidanceAngle(Actor* apActor, float afDefault)
{
    float fResult = afDefault;
    void* pFirst = HighPathPoints.GetFirstNode();
    if (apActor && pFirst && GetPathAvoider())
    {
        switch (pAvoider->GetAvoidState())
        {
        case AVOIDING_CHECKINGOBSTACLE:
        case AVOIDING_OBSTACLE:
        case AVOIDING_LEFTANGLE:
        case AVOIDING_RIGHTANGLE:
            fResult = pAvoider->GetTargetAngle();
            break;
        }
    }
    return fResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0068B3D0 XB1.2.1 ? PC1.2 F0x0068ADA0 PC1.1 F0x0066D7E0 PC1.0 F0x0066DAC0 XB1.0 ?.
bool PathHigh::IsHighPathTargetListEmpty()
{
    return !HighPathPoints.GetFirstNode();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0068B3D0 XB1.2.1 0x82443150 PC1.2 0x0068ADA0 PC1.1 0x0066D7E0 PC1.0 0x0066DAC0 XB1.0 ?.
bool PathMiddleHigh::IsHighPathTargetListEmpty()
{
    return !HighPathPoints.GetFirstNode();
}

// Name src: inferred.
// FUNCTION PC1.2.1 F0x00780DE0 XB1.2.1 ? PC1.2 F0x008F64A0 PC1.1 F0x0061B940 PC1.0 F0x0061BBC0 XB1.0 ?.
class PathAvoider* PathHigh::GetAvoider()
{
    return pAvoider;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00629420 XB1.2.1 ? PC1.2 F0x00629200 PC1.1 F0x0061BA90 PC1.0 F0x0061BD10 XB1.0 ?.
PATHFAIL_STATE PathHigh::GetFailState()
{
    return eFailState;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004A9720 XB1.2.1 ? PC1.2 F0x0065A6E0 PC1.1 F0x00646110 PC1.0 F0x004A20D0 XB1.0 ?.
float PathHigh::GetFailureTime()
{
    return fFailureTime;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00685530 XB1.2.1 0x8243CF98 PC1.2 0x00684F10 PC1.1 0x0066E7B0 PC1.0 0x0066EA90 XB1.0 ?.
void PathHigh::RotateActor(Actor* apActor, float afTargetAngle, bool abForceTurn)
{
    if ((!apActor || apActor->GetLifeState()) && apActor->GetLifeState() != ACTOR_LIFE_STATE_REANIMATE)
        return;
    if (apActor->IsKnockedOut())
        return;
    float fsign = 1.0f;
    float fDelta = GetAngleDelta(apActor->GetHeading(), afTargetAngle, fsign);
    if (fDelta == 0.0f)
        return;
    float fTime = appTimer.GetSeconds();
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
    float frotate = apActor->GetTurningSpeed() * fTime * fsign * 0.01745329238474369f;
#else
    float frotate = apActor->GetTurningSpeed() * (fsign * 0.01745329238474369f) * fTime;
#endif
    if (fabs(frotate) > fabs(fDelta))
    {
        apActor->SetHeading(afTargetAngle);
        apActor->SetLastTurn(0);
        return;
    }
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
    if ((UInt8)abForceTurn || fabs(fDelta) > apActor->GetTurningSpeed() * fPathPointMaxAngleDeltaTurnSpeedScalar.uValue.f * 0.01745329238474369f)
#else
    if ((UInt8)abForceTurn || fabs(fDelta) > apActor->GetTurningSpeed() * (fPathPointMaxAngleDeltaTurnSpeedScalar.uValue.f * 0.01745329238474369f))
#endif
    {
        bool bsafeleft = true;
        bool bsaferight = true;
        if (PathHigh::CheckCanRotate(apActor, bsafeleft, bsaferight))
        {
            apActor->ClearMoveMode(0xF);
            if ((fsign < 0.0f && !bsafeleft && apActor->GetLastTurn() >= 0)
                || (fsign > 0.0f && !bsaferight && apActor->GetLastTurn() <= 0))
            {
                fsign *= -1.0f;
                frotate *= -1.0f;
            }
            if (fsign < 0.0f)
                apActor->SetMoveMode(0x10);
            else
                apActor->SetMoveMode(0x20);
        }
        else
        {
            if (apActor->CheckMoveMode(2))
            {
                apActor->ClearMoveMode(0xF);
                apActor->SetMoveMode(1);
            }
            else if (apActor->CheckMoveMode(1))
            {
                apActor->ClearMoveMode(0xF);
                apActor->SetMoveMode(2);
            }
            frotate = 0.0f;
        }
    }
    if (frotate < 0.0f)
        apActor->SetLastTurn(-1);
    else
        apActor->SetLastTurn(1);
    apActor->SetHeading(apActor->GetHeading() + frotate);
}

// Difference of two waypoint positions. Inlined by the game.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline NiPoint3 WaypointDelta(WaypointNode* apTo, WaypointNode* apFrom)
{
    const NiPoint3* pFrom = &apFrom->GetCoord();
    const NiPoint3* pTo = &apTo->GetCoord();
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
    return *pTo - *pFrom;
#else
    NiPoint3 kDelta;
    kDelta.x = pTo->x - pFrom->x;
    kDelta.y = pTo->y - pFrom->y;
    kDelta.z = pTo->z - pFrom->z;
    return kDelta;
#endif
}

// Removes waypoints that barely change the heading.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00684000 XB1.2.1 0x8243D8E8 PC1.2 0x006839E0 PC1.1 0x0066D8C0 PC1.0 0x0066DBA0 XB1.0 ?.
void PathHigh::QuickSmoothPath(Actor* apActor)
{
    if (!apActor)
        return;
    bool bcanswim = apActor->IsAllowedToSwim();
    bool bbreathesair = !apActor->SwimsOnly();
    WaypointNode* plast = (WaypointNode*)HighPathPoints.GetFirstNode();
    WaypointNode* ptest = plast ? plast->GetNext() : 0;
    WaypointNode* pnext = ptest ? ptest->GetNext() : 0;
    bool bbadpoint = false;
    while (plast)
    {
        if (!ptest || !pnext)
            break;
        if ((!bcanswim && pnext->IsWadePoint()) || (!bbreathesair && pnext->IsSwimPoint()))
        {
            bbadpoint = true;
            break;
        }
        if (!tes->GetInterior() && !tes->IsCoordInLoadedArea(ptest->GetCoord()))
            break;
        {
            NiPoint3 kAB = WaypointDelta(ptest, plast);
            float fHeading = PathHigh::GetZAngleFromVector(kAB);
            float fSign;
            NiPoint3 kBC = WaypointDelta(pnext, ptest);
            float fTurnB = fabs(GetAngleDelta(fHeading, PathHigh::GetZAngleFromVector(kBC), fSign));
            NiPoint3 kAC = WaypointDelta(pnext, plast);
            float fTurnC = fabs(GetAngleDelta(fHeading, PathHigh::GetZAngleFromVector(kAC), fSign));
            while (fTurnC < 0.17453292f && fTurnB < 0.17453292f && !bbadpoint && !ptest->IsPreferred())
            {
                HighPathPoints.RemoveNode(ptest, plast);
                ptest = pnext;
                pnext = pnext->GetNext();
                if (!pnext)
                    break;
                if ((!bcanswim && pnext->IsWadePoint()) || (!bbreathesair && pnext->IsSwimPoint()))
                {
                    bbadpoint = true;
                    break;
                }
                if (!tes->GetInterior() && !tes->IsCoordInLoadedArea(ptest->GetCoord()))
                    break;
                kBC = WaypointDelta(pnext, ptest);
                fTurnB = fabs(GetAngleDelta(fHeading, PathHigh::GetZAngleFromVector(kBC), fSign));
                kAC = WaypointDelta(pnext, plast);
                fTurnC = fabs(GetAngleDelta(fHeading, PathHigh::GetZAngleFromVector(kAC), fSign));
            }
        }
        if (pnext && !bbadpoint)
        {
            plast = ptest;
            ptest = pnext;
            pnext = pnext->GetNext();
        }
    }
    if (!bbadpoint)
        return;
    if (pnext)
    {
        HighPathPoints.ClearNodeAndAfter(pnext);
        cFlags |= 0x80;
    }
}

// INIT PC1.2.1 0x009FE990 XB1.2.1 ? PC1.2 0x009FE6B0 PC1.1 0x009D2890 PC1.0 0x009C22A0 XB1.0 ?.
// DEST PC1.2.1 0x00A25F30 XB1.2.1 ? PC1.2 0x00A25C50 PC1.1 0x009FA100 PC1.0 0x009E8A80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B15834 XB1.2.1 ? PC1.2 0x00B15834 PC1.1 0x00AFEAAC PC1.0 0x00AE522C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bDrawPathDefault("bDrawPathsDefault:Pathfinding", false);

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
class PathAvoider* PathHigh::GetPathAvoider()
{
    return pAvoider;
}

// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0066D6B0 PC1.0 0x0066D990 XB1.0 ?.
