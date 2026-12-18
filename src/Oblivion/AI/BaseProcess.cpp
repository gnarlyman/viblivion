// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/BaseProcess.cpp).
#include "BSHavok/bhkCharacterController.h"
#include <intrin.h>
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/LowProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MiddleLowProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/AI/Procedure.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/Package.h"
#include "Oblivion/AI/CombatController.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESSaveLoadGame.h"

// GLOBAL PC1.2.1 0x00B150D4 XB1.2.1 ? PC1.2 0x00B150D4 PC1.1 0x00AD580C PC1.0 0x00AC021C XB1.0 ?. Name src: inferred
PROCEDURE Procedure_ExploreTravel[2] = { PROCEDURE_TRAVEL, PROCEDURE_DONE };

// GLOBAL PC1.2.1 0x00B150DC XB1.2.1 ? PC1.2 0x00B150DC PC1.1 0x00AD5814 PC1.0 0x00AC0224 XB1.0 ?. Name src: inferred
PROCEDURE Procedure_ExploreWander[3] = { PROCEDURE_TRAVEL, PROCEDURE_WANDER, PROCEDURE_DONE };

// GLOBAL PC1.2.1 0x00B150E8 XB1.2.1 ? PC1.2 0x00B150E8 PC1.1 0x00AD5820 PC1.0 0x00AC0230 XB1.0 ?. Name src: inferred
PROCEDURE Procedure_ExploreActivate[3] = { PROCEDURE_TRAVEL, PROCEDURE_ACTIVATE, PROCEDURE_DONE };

// GLOBAL PC1.2.1 0x00B150F4 XB1.2.1 ? PC1.2 0x00B150F4 PC1.1 0x00AD582C PC1.0 0x00AC023C XB1.0 ?. Name src: inferred
PROCEDURE Procedure_ExploreNpc[4] = { PROCEDURE_TRAVEL, PROCEDURE_ACTIVATE, PROCEDURE_WAIT, PROCEDURE_DONE };

// GLOBAL PC1.2.1 0x00B15104 XB1.2.1 ? PC1.2 0x00B15104 PC1.1 0x00AD583C PC1.0 0x00AC024C XB1.0 ?. Name src: inferred
PROCEDURE Procedure_ExploreAquire[3] = { PROCEDURE_TRAVEL, PROCEDURE_AQUIRE, PROCEDURE_DONE };

// GLOBAL PC1.2.1 0x00B15110 XB1.2.1 ? PC1.2 0x00B15110 PC1.1 0x00AD5848 PC1.0 0x00AC0258 XB1.0 ?. Name src: inferred
PROCEDURE Procedure_ExploreAquireGeneric[4] = { PROCEDURE_TRAVEL, PROCEDURE_AQUIRE, PROCEDURE_WANDER, PROCEDURE_DONE };

// GLOBAL PC1.2.1 0x00B15120 XB1.2.1 ? PC1.2 0x00B15120 PC1.1 0x00AD5858 PC1.0 0x00AC0268 XB1.0 ?. Name src: inferred
PROCEDURE Procedure_Sleep[4] = { PROCEDURE_TRAVEL, PROCEDURE_SLEEP, PROCEDURE_WANDER, PROCEDURE_DONE };

// GLOBAL PC1.2.1 0x00B15130 XB1.2.1 ? PC1.2 0x00B15130 PC1.1 0x00AD5868 PC1.0 0x00AC0278 XB1.0 ?. Name src: inferred
PROCEDURE Procedure_Eat[4] = { PROCEDURE_TRAVEL, PROCEDURE_EAT, PROCEDURE_WANDER, PROCEDURE_DONE };

// GLOBAL PC1.2.1 0x00B15140 XB1.2.1 ? PC1.2 0x00B15140 PC1.1 0x00AD5878 PC1.0 0x00AC0288 XB1.0 ?. Name src: inferred
PROCEDURE Procedure_FollowWithEscort[3] = { PROCEDURE_WAIT, PROCEDURE_FOLLOW, PROCEDURE_DONE };

// GLOBAL PC1.2.1 0x00B1514C XB1.2.1 ? PC1.2 0x00B1514C PC1.1 0x00AD5884 PC1.0 0x00AC0294 XB1.0 ?. Name src: inferred
PROCEDURE Procedure_FollowWithoutEscort[2] = { PROCEDURE_FOLLOW, PROCEDURE_DONE };

// GLOBAL PC1.2.1 0x00B15154 XB1.2.1 ? PC1.2 0x00B15154 PC1.1 0x00AD588C PC1.0 0x00AC029C XB1.0 ?. Name src: inferred
PROCEDURE Procedure_EscortActor[5] = { PROCEDURE_CREATE_FOLLOW, PROCEDURE_TRAVEL_TARGET, PROCEDURE_WAIT, PROCEDURE_ESCORT, PROCEDURE_DONE };

// GLOBAL PC1.2.1 0x00B15168 XB1.2.1 ? PC1.2 0x00B15168 PC1.1 0x00AD58A0 PC1.0 0x00AC02B0 XB1.0 ?. Name src: inferred
PROCEDURE Procedure_EscortObject[3] = { PROCEDURE_AQUIRE, PROCEDURE_ESCORT, PROCEDURE_DONE };

// GLOBAL PC1.2.1 0x00B15174 XB1.2.1 ? PC1.2 0x00B15174 PC1.1 0x00AD58AC PC1.0 0x00AC02BC XB1.0 ?. Name src: inferred
PROCEDURE Procedure_Dialogue[4] = { PROCEDURE_ACTIVATE, PROCEDURE_WAIT, PROCEDURE_DIALOGUE, PROCEDURE_DONE };

// GLOBAL PC1.2.1 0x00B15184 XB1.2.1 ? PC1.2 0x00B15184 PC1.1 0x00AD58BC PC1.0 0x00AC02CC XB1.0 ?. Name src: inferred
PROCEDURE Procedure_Alarm[5] = { PROCEDURE_ALARM, PROCEDURE_PURSUE, PROCEDURE_FLEE_NON_COMBAT, PROCEDURE_TAKE_BACK_ITEM, PROCEDURE_DONE };

// GLOBAL PC1.2.1 0x00B15198 XB1.2.1 ? PC1.2 0x00B15198 PC1.1 0x00AD58D0 PC1.0 0x00AC02E0 XB1.0 ?. Name src: OR PDB
PROCEDURE CombatInterrupt[2] = { PROCEDURE_COMBAT, PROCEDURE_DONE };

// GLOBAL PC1.2.1 0x00B151A0 XB1.2.1 ? PC1.2 0x00B151A0 PC1.1 0x00AD58D8 PC1.0 0x00AC02E8 XB1.0 ?. Name src: inferred
PROCEDURE Procedure_Activate[3] = { PROCEDURE_TRAVEL_TARGET, PROCEDURE_ACTIVATE, PROCEDURE_DONE };

// GLOBAL PC1.2.1 0x00B151AC XB1.2.1 ? PC1.2 0x00B151AC PC1.1 0x00AD58E4 PC1.0 0x00AC02F4 XB1.0 ?. Name src: inferred
PROCEDURE Procedure_Greet[2] = { PROCEDURE_GREET, PROCEDURE_DONE };

// GLOBAL PC1.2.1 0x00B151B4 XB1.2.1 ? PC1.2 0x00B151B4 PC1.1 0x00AD58EC PC1.0 0x00AC02FC XB1.0 ?. Name src: inferred
PROCEDURE Procedure_ObserveCombat[2] = { PROCEDURE_OBSERVE_COMBAT, PROCEDURE_DONE };

// GLOBAL PC1.2.1 0x00B151BC XB1.2.1 ? PC1.2 0x00B151BC PC1.1 0x00AD58F4 PC1.0 0x00AC0304 XB1.0 ?. Name src: inferred
PROCEDURE Procedure_ObserveDialogue[2] = { PROCEDURE_OBSERVE_DIALOGUE, PROCEDURE_DONE };

// GLOBAL PC1.2.1 0x00B151C4 XB1.2.1 ? PC1.2 0x00B151C4 PC1.1 0x00AD58FC PC1.0 0x00AC030C XB1.0 ?. Name src: inferred
PROCEDURE Procedure_TalkToDead[3] = { PROCEDURE_TRAVEL, PROCEDURE_GREET_DEAD, PROCEDURE_DONE };

// GLOBAL PC1.2.1 0x00B151D0 XB1.2.1 ? PC1.2 0x00B151D0 PC1.1 0x00AD5908 PC1.0 0x00AC0318 XB1.0 ?. Name src: inferred
PROCEDURE Procedure_CombatNotInHigh[3] = { PROCEDURE_PURSUE, PROCEDURE_COMBAT, PROCEDURE_DONE };

// GLOBAL PC1.2.1 0x00B151DC XB1.2.1 ? PC1.2 0x00B151DC PC1.1 0x00AD5914 PC1.0 0x00AC0324 XB1.0 ?. Name src: inferred
PROCEDURE Procedure_Flee[2] = { PROCEDURE_FLEE, PROCEDURE_DONE };

// GLOBAL PC1.2.1 0x00B151E4 XB1.2.1 ? PC1.2 0x00B151E4 PC1.1 0x00AD591C PC1.0 0x00AC032C XB1.0 ?. Name src: inferred
PROCEDURE Procedure_FleeNonCombat[2] = { PROCEDURE_FLEE_NON_COMBAT, PROCEDURE_DONE };

// GLOBAL PC1.2.1 0x00B151EC XB1.2.1 ? PC1.2 0x00B151EC PC1.1 0x00AD5924 PC1.0 0x00AC0334 XB1.0 ?. Name src: inferred
PROCEDURE Procedure_Trespass[3] = { PROCEDURE_PURSUE, PROCEDURE_WARN, PROCEDURE_DONE };

// GLOBAL PC1.2.1 0x00B151F8 XB1.2.1 ? PC1.2 0x00B151F8 PC1.1 0x00AD5930 PC1.0 0x00AC0340 XB1.0 ?. Name src: inferred
PROCEDURE Procedure_Search[2] = { PROCEDURE_SEARCH, PROCEDURE_DONE };

// GLOBAL PC1.2.1 0x00B15200 XB1.2.1 ? PC1.2 0x00B15200 PC1.1 0x00AD5938 PC1.0 0x00AC0348 XB1.0 ?. Name src: inferred
PROCEDURE Procedure_GetUp[2] = { PROCEDURE_GET_UP, PROCEDURE_DONE };

// GLOBAL PC1.2.1 0x00B15208 XB1.2.1 ? PC1.2 0x00B15208 PC1.1 0x00AD5940 PC1.0 0x00AC0350 XB1.0 ?. Name src: inferred
PROCEDURE Procedure_DoNothing[2] = { PROCEDURE_DO_NOTHING, PROCEDURE_DONE };

// GLOBAL PC1.2.1 0x00B15210 XB1.2.1 ? PC1.2 0x00B15210 PC1.1 0x00AD5948 PC1.0 0x00AC0358 XB1.0 ?. Name src: inferred
PROCEDURE Procedure_DismountHorse[2] = { PROCEDURE_DISMOUNT_HORSE, PROCEDURE_DONE };

// GLOBAL PC1.2.1 0x00B15218 XB1.2.1 ? PC1.2 0x00B15218 PC1.1 0x00AD5950 PC1.0 0x00AC0360 XB1.0 ?. Name src: inferred
PROCEDURE Procedure_MountHorse[3] = { PROCEDURE_TRAVEL, PROCEDURE_MOUNT_HORSE, PROCEDURE_DONE };

// GLOBAL PC1.2.1 0x00B15224 XB1.2.1 ? PC1.2 0x00B15224 PC1.1 0x00AD595C PC1.0 0x00AC036C XB1.0 ?. Name src: inferred
PROCEDURE Procedure_CastTargetSpell[5] = { PROCEDURE_TRAVEL, PROCEDURE_NOTIFY, PROCEDURE_AIM, PROCEDURE_CAST_SPELL, PROCEDURE_DONE };

// GLOBAL PC1.2.1 0x00B15238 XB1.2.1 ? PC1.2 0x00B15238 PC1.1 0x00AD5970 PC1.0 0x00AC0380 XB1.0 ?. Name src: inferred
PROCEDURE Procedure_CastTouchSpell[4] = { PROCEDURE_TRAVEL, PROCEDURE_AIM, PROCEDURE_CAST_SPELL, PROCEDURE_DONE };

// GLOBAL PC1.2.1 0x00B15248 XB1.2.1 ? PC1.2 0x00B15248 PC1.1 0x00AD5980 PC1.0 0x00AC0390 XB1.0 ?. Name src: inferred
PROCEDURE Procedure_Accompany[3] = { PROCEDURE_TRAVEL_TARGET, PROCEDURE_ACCOMPANY, PROCEDURE_DONE };

// GLOBAL PC1.2.1 0x00B15254 XB1.2.1 ? PC1.2 0x00B15254 PC1.1 0x00AD598C PC1.0 0x00AC039C XB1.0 ?. Name src: inferred
PROCEDURE Procedure_Useitemat[4] = { PROCEDURE_AQUIRE, PROCEDURE_TRAVEL, PROCEDURE_USE_ITEM_AT, PROCEDURE_DONE };

// GLOBAL PC1.2.1 0x00B15264 XB1.2.1 ? PC1.2 0x00B15264 PC1.1 0x00AD599C PC1.0 0x00AC03AC XB1.0 ?. Name src: inferred
PROCEDURE Procedure_Feed[2] = { PROCEDURE_FEED, PROCEDURE_DONE };

// GLOBAL PC1.2.1 0x00B1526C XB1.2.1 ? PC1.2 0x00B1526C PC1.1 0x00AD59A4 PC1.0 0x00AC03B4 XB1.0 ?. Name src: inferred
PROCEDURE Procedure_Ambush[4] = { PROCEDURE_TRAVEL, PROCEDURE_WAIT_AMBUSH, PROCEDURE_ACTIVATE, PROCEDURE_DONE };

// GLOBAL PC1.2.1 0x00B1527C XB1.2.1 ? PC1.2 0x00B1527C PC1.1 0x00AD59B4 PC1.0 0x00AC03C4 XB1.0 ?. Name src: inferred
PROCEDURE Procedure_Surface[5] = { PROCEDURE_CAST_SPELL, PROCEDURE_WAIT_FOR_SPELL, PROCEDURE_UNEQUIP_ARMOR, PROCEDURE_SURFACE, PROCEDURE_DONE };

// GLOBAL PC1.2.1 0x00B15290 XB1.2.1 ? PC1.2 0x00B15290 PC1.1 0x00AD59C8 PC1.0 0x00AC03D8 XB1.0 ?. Name src: inferred
PROCEDURE Procedure_Casting[2] = { PROCEDURE_CHOOSE_CAST, PROCEDURE_DONE };

// GLOBAL PC1.2.1 0x00B15298 XB1.2.1 ? PC1.2 0x00B15298 PC1.1 0x00AD59D0 PC1.0 0x00AC03E0 XB1.0 ?. Name src: inferred
PROCEDURE Procedure_ClearMountPosition[2] = { PROCEDURE_CLEAR_MOUNT_POSITION, PROCEDURE_DONE };

// GLOBAL PC1.2.1 0x00B152A0 XB1.2.1 ? PC1.2 0x00B152A0 PC1.1 0x00AD59D8 PC1.0 0x00AC03E8 XB1.0 ?. Name src: inferred
PROCEDURE Procedure_SummonCreatureDefend[2] = { PROCEDURE_SUMMON_DEFEND, PROCEDURE_DONE };

// GLOBAL PC1.2.1 0x00B152A8 XB1.2.1 ? PC1.2 0x00B152A8 PC1.1 0x00AD59E0 PC1.0 0x00AC03F0 XB1.0 ?. Name src: inferred
PROCEDURE Procedure_MovementBlocked[2] = { PROCEDURE_MOVEMENT_BLOCKED_WAIT, PROCEDURE_DONE };

// GLOBAL PC1.2.1 0x00B152B0 XB1.2.1 0x82A669D0 PC1.2 0x00B152B0 PC1.1 0x00AD59E8 PC1.0 0x00AC03F8 XB1.0 ?. Name src: OR PDB
PROCEDURE* Procedure_Action[40] = {
    Procedure_ExploreTravel, Procedure_ExploreWander, Procedure_ExploreActivate, Procedure_ExploreAquire, Procedure_Sleep,
    Procedure_Eat, Procedure_FollowWithEscort, Procedure_FollowWithoutEscort, Procedure_EscortActor, Procedure_EscortObject,
    Procedure_Dialogue, Procedure_Alarm, CombatInterrupt, Procedure_Activate, Procedure_Greet,
    Procedure_ObserveCombat, Procedure_ObserveDialogue, Procedure_TalkToDead, Procedure_CombatNotInHigh, Procedure_Flee,
    Procedure_Trespass, Procedure_GetUp, Procedure_ExploreNpc, Procedure_MountHorse, Procedure_DismountHorse,
    Procedure_DoNothing, Procedure_ExploreAquireGeneric, Procedure_CastTargetSpell, Procedure_CastTouchSpell, Procedure_Accompany,
    Procedure_Useitemat, Procedure_Feed, Procedure_Ambush, Procedure_Surface, Procedure_Casting,
    Procedure_FleeNonCombat, Procedure_Search, Procedure_ClearMountPosition, Procedure_SummonCreatureDefend, Procedure_MovementBlocked
};


// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0060D0B0 XB1.2.1 ? PC1.2 0x006F0930 PC1.1 0x005FCA30 PC1.0 0x00759980 XB1.0 ?.
float BaseProcess::GetCurrentDestinationRadius(Actor* apActor)
{
    return 0.0f;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0060D010 XB1.2.1 ? PC1.2 0x008AD3F0 PC1.1 0x006DDD70 PC1.0 0x006DDDB0 XB1.0 ?.
DetectionState* BaseProcess::InsertIntoDetectionList(Actor* apactor, DETECTION_LEVEL aedetect, bool abLineSight, SInt32 aiLevel)
{
    return 0;
}

// FUNCTION PC1.2.1 0x0060CD90 XB1.2.1 ? PC1.2 0x0060CBC0 PC1.1 0x005FC9F0 PC1.0 0x005FCAC0 XB1.0 ?.
BaseProcess::BaseProcess()
{
}

// Copies the state of the process being replaced.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0060CDB0 XB1.2.1 0x8239DCF8 PC1.2 0x0060CBE0 PC1.1 0x005FCAD0 PC1.0 0x005FCB90 XB1.0 ?.
void BaseProcess::Copy(BaseProcess* apProcess)
{
    if (!apProcess)
        return;
    HighProcess* pcopyHigh = dynamic_cast<HighProcess*>(apProcess);
    MiddleHighProcess* pcopyMiddleHigh = dynamic_cast<MiddleHighProcess*>(apProcess);
    MiddleLowProcess* pcopyMiddleLow = dynamic_cast<MiddleLowProcess*>(apProcess);
    LowProcess* pcopyLow = dynamic_cast<LowProcess*>(apProcess);
    HighProcess* phigh = dynamic_cast<HighProcess*>(this);
    MiddleHighProcess* pmiddleHigh = dynamic_cast<MiddleHighProcess*>(this);
    MiddleLowProcess* pmiddleLow = dynamic_cast<MiddleLowProcess*>(this);
    LowProcess* plow = dynamic_cast<LowProcess*>(this);
    if (pcopyHigh && pcopyHigh->GetAwarePlayerTimer() > 0.0f)
    {
        pcopyHigh->SetRunOncePackage(0);
        pcopyHigh->SetTarget(0);
    }
    if (phigh)
    {
        if (phigh->GetAwarePlayerTimer() > 0.0f)
        {
            phigh->SetRunOncePackage(0);
            phigh->SetTarget(0);
        }
        if (pcopyHigh)
            phigh->HighCopy(pcopyHigh);
    }
    if (pmiddleHigh && pcopyMiddleHigh)
        pmiddleHigh->MiddleHighCopy(pcopyMiddleHigh);
    if (pmiddleLow && pcopyMiddleLow)
        pmiddleLow->MiddleLowCopy(pcopyMiddleLow);
    if (plow && pcopyLow)
        plow->LowCopy(pcopyLow);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0060CF70 XB1.2.1 0x8239DF50 PC1.2 0x0060CD90 PC1.1 0x005FCC70 PC1.0 0x005FCD40 XB1.0 ?.
const NiPoint3* BaseProcess::GetWeaponLastPos()
{
    return &NiPoint3::ZERO;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0060D080 XB1.2.1 0x8239E7C0 PC1.2 0x0060CEC0 PC1.1 0x005FCA80 PC1.0 0x005FCB50 XB1.0 ?.
float BaseProcess::CalculateLightValue(Actor* apActor, bool abIgnoreTorch)
{
    return 100.0f;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0060D0E0 XB1.2.1 0x8239DF60 PC1.2 0x0060CF20 PC1.1 0x005FCC80 PC1.0 0x005FCD50 XB1.0 ?.
UInt16 BaseProcess::GetSaveSize(UInt32 aiFlags, MobileObject* pmob)
{
    UInt16 isize = 0;
    if (pSaveLoadGame->UseSaveGameBlocks())
        isize = 6;
    isize += 4;
    if (pCurrentPackage)
    {
        UInt32 formID = this->pCurrentPackage->GetFormID();
        if ((aiFlags & CHANGE_ACTOR_INTERRUPT_PACKAGE) && pDataHandler->IsFormIDCreated(formID))
        {
            isize += 1;
            if (!(aiFlags & CHANGE_ACTOR_NONSAVED_PACKAGE))
                isize += pCurrentPackage->GetSaveSize();
        }
        isize += 4;
    }
    isize += 8;
    LOG_SAVE_SIZE(isize, 0xFE, ".\\AI\\BaseProcess.cpp");
    return isize;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0060D1F0 XB1.2.1 0x8239E088 PC1.2 0x0060D030 PC1.1 0x005FCD60 PC1.0 0x005FCE30 XB1.0 ?.
void BaseProcess::SaveGame(UInt32 aiFlags, MobileObject* pmob)
{
    SAVE_BLOCK_BEGIN_LOG();
    UInt32 ipackageID = 0;
    if (pCurrentPackage)
        ipackageID = this->pCurrentPackage->GetFormID();
    pSaveLoadGame->SaveNumericID(&ipackageID, 4);
    if (ipackageID)
    {
        if ((aiFlags & CHANGE_ACTOR_INTERRUPT_PACKAGE) && pDataHandler->IsFormIDCreated(ipackageID))
        {
            UInt8 cpacktype = pCurrentPackage->GetPackType();
            pSaveLoadGame->SaveGameData(&cpacktype, 1);
            if (!(aiFlags & CHANGE_ACTOR_NONSAVED_PACKAGE))
                pCurrentPackage->SaveGame();
        }
        pSaveLoadGame->SaveGameData(&iCurrentProcedureIndex, 4);
    }
    pSaveLoadGame->SaveGameData(&fPackageStartTime, 4);
    float fSystemTimeClockSave = NiTimeToFloat(fSystemTimeClock);
    pSaveLoadGame->SaveGameData(&fSystemTimeClockSave, 4);
    SAVE_BLOCK_END(0x122, ".\\AI\\BaseProcess.cpp");
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0060D3C0 XB1.2.1 0x8239E258 PC1.2 0x0060D200 PC1.1 0x005FCF30 PC1.0 0x005FD000 XB1.0 ?.
void BaseProcess::LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags, MobileObject* pmob)
{
    UInt32 ipackageID;
    LOAD_BLOCK_BEGIN_OUTER(0x12D, ".\\AI\\BaseProcess.cpp")
    bool bforcedToZero = pSaveLoadGame->LoadNumericID(&ipackageID, 4);
    if (pCurrentPackage && pCurrentPackage->GetIsCreated())
        pSaveLoadGame->DeleteForm(this->pCurrentPackage);
    MobileObject* ref = pmob;
    pCurrentPackage = 0;
    bool bnewPackageNeeded = false;
    if (ipackageID)
    {
        if ((aiFlags & CHANGE_ACTOR_INTERRUPT_PACKAGE) && pDataHandler->IsFormIDCreated(ipackageID))
        {
            UInt8 cpacktype;
            pSaveLoadGame->LoadGameData(&cpacktype, 1);
            if (!(aiFlags & CHANGE_ACTOR_NONSAVED_PACKAGE))
            {
                Actor* pactor = dynamic_cast<Actor*>(ref);
                if (!pactor)
                    MessageHandler::pHandler->Assert("Package being created on non-actor!");
                TESPackage* ppack = pSaveLoadGame->CreatePackage(ipackageID, pactor, cpacktype);
                ppack->LoadGame();
                pCurrentPackage = ppack;
                if (ppack->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_NONE)
                    ppack->CalculateProcedureType();
            }
            else
                pCurrentPackage = (TESPackage*)(uintptr_t)ipackageID;
        }
        else
        {
            pCurrentPackage = dynamic_cast<TESPackage*>(TESForm::GetFormByNumericID(ipackageID));
            if (pCurrentPackage)
                pCurrentPackage->CalculateProcedureType();
            else
                bnewPackageNeeded = true;
        }
        pSaveLoadGame->LoadGameData(&iCurrentProcedureIndex, 4);
    }
    else if (bforcedToZero)
    {
        pSaveLoadGame->AdvanceBuffer(4);
        this->iCurrentProcedureIndex = 0;
        bnewPackageNeeded = true;
    }
    if (bnewPackageNeeded)
    {
        if (ipackageID)
            Warning("%s %08X couldn't find package %08X while loading and will try to choose a new one.", ref->GetFormEditorID(), ref->GetFormID(), ipackageID);
        else
            Warning("%s %08X couldn't find a plugin package while loading and will try to choose a new one.", ref->GetFormEditorID(), ref->GetFormID());
        this->iCurrentProcedureIndex = -1;
    }
    pSaveLoadGame->LoadGameData(&fPackageStartTime, 4);
    float fSystemTimeClockLoad = 0.0f;
    pSaveLoadGame->LoadGameData(&fSystemTimeClockLoad, 4);
    fSystemTimeClock = fSystemTimeClockLoad;
    LOAD_BLOCK_END_NORETURN(0x17B, ".\\AI\\BaseProcess.cpp")
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0060D780 XB1.2.1 0x8239E5C8 PC1.2 0x0060D5C0 PC1.1 0x005FD2F0 PC1.0 0x005FD3C0 XB1.0 ?.
void BaseProcess::InitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags, MobileObject* pmob)
{
    if (pCurrentPackage)
    {
        if (aiFlags & CHANGE_ACTOR_INTERRUPT_PACKAGE)
        {
            if (aiFlags & CHANGE_ACTOR_NONSAVED_PACKAGE)
                this->pCurrentPackage = dynamic_cast<TESPackage*>(TESForm::GetFormByNumericID((UInt32)(uintptr_t)this->pCurrentPackage));
            else
            {
                UInt32 refID = pCurrentPackage->GetFormID();
                if (pDataHandler->IsFormIDCreated(refID))
                    pCurrentPackage->InitLoadGame();
            }
        }
        if (pCurrentPackage)
        {
            PACKAGE_PROCEDURE_TYPE idx = pCurrentPackage->ePROCEDURE_TYPE;
            SInt32 irange = Procedure::GetProcedureCount(idx);
            if ((SInt32)iCurrentProcedureIndex >= irange)
                this->iCurrentProcedureIndex = irange - 1;
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0060CF80 XB1.2.1 0x8239E690 PC1.2 0x0060CDA0 PC1.1 0x005FD380 PC1.0 0x005FD450 XB1.0 ?.
void BaseProcess::FinishInitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags, MobileObject* pmob)
{
    Actor* pactor = dynamic_cast<Actor*>(pmob);
    if (pactor && pactor != pPlayer && !pCurrentPackage && iCurrentProcedureIndex == -1)
    {
        this->iCurrentProcedureIndex = 0;
        static_cast<Character*>(pactor)->EvaluatePackage();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0060CF50 XB1.2.1 ? PC1.2 0x0060CD80 PC1.1 0x005FCC60 PC1.0 0x005FCD20 XB1.0 ?.
UInt16 BaseProcess::GetMoveMode()
{
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0060D040 XB1.2.1 ? PC1.2 0x0060CE40 PC1.1 0x005FCA40 PC1.0 0x005FCB10 XB1.0 ?.
float BaseProcess::GetPotentialThreatDamage(Actor* apActor, Actor* apTarget)
{
    return 0.0f;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0060D810 XB1.2.1 0x8239E718 PC1.2 0x0060D650 PC1.1 0x005FD3D0 PC1.0 0x005FD4A0 XB1.0 ?.
void BaseProcess::Revert(UInt32 aiFlags, MobileObject* pmob)
{
    if ((aiFlags & CHANGE_ACTOR_INTERRUPT_PACKAGE) && pCurrentPackage && pDataHandler->IsFormIDCreated(pCurrentPackage->GetFormID()))
    {
        if (!(aiFlags & CHANGE_ACTOR_NONSAVED_PACKAGE))
            pSaveLoadGame->DeleteForm(this->pCurrentPackage);
        pCurrentPackage = 0;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0060CFD0 XB1.2.1 0x8239E7A0 PC1.2 0x0060CDF0 PC1.1 0x005FD420 PC1.0 0x005FD4F0 XB1.0 ?.
float BaseProcess::GetBreathTimer()
{
    return 20.0f;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0060D050 XB1.2.1 ? PC1.2 0x0060CE60 PC1.1 0x005FCA60 PC1.0 0x005FCB20 XB1.0 ?.
bool BaseProcess::EnterCombat(Actor* apActor, Actor* apTarget, bool absendalarm, bool abfleeing, bool abForceFlee, bool abAggressor, char acTeam, bool bforcecombat, bool bIgnoreDefensivePackage, bool abCastSpell)
{
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0060D070 XB1.2.1 ? PC1.2 0x0060CE80 PC1.1 0x005FCA70 PC1.0 0x005FCB40 XB1.0 ?.
float BaseProcess::GetActorFloatValue(TESActorBase* apActorBase, ActorValue::Index aiWhich, Actor* apActor)
{
    return 0.0f;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0060D090 XB1.2.1 ? PC1.2 0x0060CED0 PC1.1 0x005FCA90 PC1.0 0x005FCB60 XB1.0 ?.
bool BaseProcess::SetupPathFinding(Actor* apActor, NiPoint3 aDestPoint, TESObjectCELL* apDestIntCell, TESWorldSpace* apDestWorld)
{
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0060D880 XB1.2.1 0x8239E7D0 PC1.2 0x0060D6C0 PC1.1 0x005FD450 PC1.0 0x005FD520 XB1.0 ?.
void BaseProcess::SetCharController(NiPointer<bhkCharacterController> apCon)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0060CFE0 XB1.2.1 ? PC1.2 0x0060CE00 PC1.1 0x005FCA00 PC1.0 0x005FCAD0 XB1.0 ?.
NiPoint3 BaseProcess::GetCurrentDestinationCoordinate(Actor* apActor, bool abInterrupt)
{
    return NiPoint3::ZERO;
}

// GLOBAL PC1.2.1 0x00B367B0 XB1.2.1 ? PC1.2 0x00B367B0 PC1.1 0x00AF5CE8 PC1.0 0x00ADCDB8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPlayerTeleportFadeSeconds;
// GLOBAL PC1.2.1 0x00B367A8 XB1.2.1 ? PC1.2 0x00B367A8 PC1.1 0x00AF5A34 PC1.0 0x00ADCEA0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fActorTeleportFadeSeconds;

// FUNCTION PC1.2.1 0x0060CDA0 XB1.2.1 ? PC1.2 0x0060CBD0 PC1.1 0x005FCAC0 PC1.0 0x005FCB80 XB1.0 ?.
BaseProcess::~BaseProcess()
{
}

// FUNCTION PC1.2.1 0x0060D0C0 XB1.2.1 0x8239DCA0 PC1.2 0x0060CF00 PC1.1 0x005FD460 PC1.0 0x005FD530 XB1.0 ?.

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
void BaseProcess::Update(MobileObject* apRef, float fTimeDelta)
{
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void BaseProcess::Update(MobileObject* apRef)
{
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
void BaseProcess::SetActorValue(TESActorBase* apActorBase, ActorValue::Index aiWhich, float afValue)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
void BaseProcess::SetActorValue(TESActorBase* apActorBase, ActorValue::Index aiWhich, int aiValue)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
void BaseProcess::MagicModActorValue(TESActorBase* apActorBase, ActorValue::Index aiWhich, float afValue)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
void BaseProcess::MagicModActorValue(TESActorBase* apActorBase, ActorValue::Index aiWhich, int aiValue)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
void BaseProcess::ScriptModActorValue(Actor* apActor, ActorValue::Index aiWhich, float afValue)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
void BaseProcess::ScriptModActorValue(Actor* apActor, ActorValue::Index aiWhich, int aiValue)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
void BaseProcess::GameModActorValue(TESActorBase* apActorBase, ActorValue::Index aiWhich, float afValue)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
void BaseProcess::GameModActorValue(TESActorBase* apActorBase, ActorValue::Index aiWhich, int aiValue)
{
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
void BaseProcess::SetMoveMode(UInt16 asMoveMode, bool abActivate)
{
}

// Name src: inferred. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void BaseProcess::SetMoveMode(UInt16 asMoveMode)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
class BSAnimGroupSequence * BaseProcess::GetAnimActionAnimSeq(void)
{
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
void BaseProcess::SetAnimAction(ANIMATION_ACTION aeAction,class BSAnimGroupSequence * apAnimSeq)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool BaseProcess::CanAttack(void)
{
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x006FE080 XB1.2.1 ? PC1.2 F0x00401230 PC1.1 F0x006D2060 PC1.0 F0x00401500 XB1.0 ?.
bool BaseProcess::CanForceGreet(class Actor * apActor)
{
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
KNOCK_STATE_ENUM BaseProcess::GetKnockState(void)
{
    return KNOCK_STATE_NORMAL;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
bool BaseProcess::GetWantWeaponDrawn(void)
{
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void BaseProcess::SetWantWeaponDrawn(bool abWantDrawn)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
bool BaseProcess::GetWeaponDrawn(void)
{
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void BaseProcess::SetWeaponDrawn(bool abDrawn)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void BaseProcess::ClearObjectFromAquireList(TESObjectREFR* apRef)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void BaseProcess::ClearObjectFromAquireList(UInt32 aID)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
SIT_SLEEP_STATE BaseProcess::GetSitSleepState(void)
{
    return SIT_SLEEP_NORMAL;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x004943A0 XB1.2.1 ? PC1.2 0x0060CE30 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
TESObjectREFR* BaseProcess::GetCurrentHeadTrackTarget(BaseProcess::HEAD_TRACK_TYPE aType)
{
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
class TESObjectREFR * BaseProcess::GetCurrentHeadTrackTarget(void)
{
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x006F7030 XB1.2.1 ? PC1.2 F0x007F14D0 PC1.1 F0x00794DA0 PC1.0 0x005FCD30 XB1.0 ?.
ANIMATION_ACTION BaseProcess::GetAnimAction()
{
    return ANIM_ACTION_NONE;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x005E1850 XB1.2.1 ? PC1.2 F0x0060CEE0 PC1.1 F0x005D6250 PC1.0 F0x007C8D20 XB1.0 ?.
void BaseProcess::Move(MobileObject* apRef, NiPoint3 apSideVec)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
void BaseProcess::SaveWeaponLastPos(NiPoint3 aPos)
{
}
