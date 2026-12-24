#include "OBSE/obse_prefix.h"
#pragma once

#include "OBSE/CommandTable.h"

extern CommandInfo kCommandInfo_GetActiveSpell;
extern CommandInfo kCommandInfo_SetActiveSpell;

extern CommandInfo kCommandInfo_IsThirdPerson;
extern CommandInfo kCommandInfo_GetPlayerSkillUse;
extern CommandInfo kCommandInfo_GetPlayerSkillUseC;
extern CommandInfo kCommandInfo_IncrementPlayerSkillUse;
extern CommandInfo kCommandInfo_IncrementPlayerSkillUseC;
extern CommandInfo kCommandInfo_TriggerPlayerSkillUse;
extern CommandInfo kCommandInfo_TriggerPlayerSkillUseC;
extern CommandInfo kCommandInfo_ModPlayerSkillExp;
extern CommandInfo kCommandInfo_ModPlayerSkillExpC;
extern CommandInfo kCommandInfo_GetPlayerSkillAdvances;
extern CommandInfo kCommandInfo_GetPlayerSkillAdvancesC;
extern CommandInfo kCommandInfo_SetPlayerSkillAdvances;
extern CommandInfo kCommandInfo_SetPlayerSkillAdvancesC;

extern CommandInfo kCommandInfo_SetPCAMurderer;

extern CommandInfo kCommandInfo_GetPlayersLastRiddenHorse;
extern CommandInfo kCommandInfo_GetPlayersLastActivatedLoadDoor;

extern CommandInfo kCommandInfo_AddSpellNS;
extern CommandInfo kCommandInfo_RemoveSpellNS;

extern CommandInfo kCommandInfo_GetPCMajorSkillUps;
extern CommandInfo kCommandInfo_GetPCAttributeBonus;
extern CommandInfo kCommandInfo_GetTotalPCAttributeBonus;

extern CommandInfo kCommandInfo_GetSpellEffectiveness;
extern CommandInfo kCommandInfo_ModPCSpellEffectiveness;
extern CommandInfo kCommandInfo_GetPCSpellEffectivenessModifier;

extern CommandInfo kCommandInfo_ToggleFirstPerson;
extern CommandInfo kCommandInfo_SetPCAttributeBonus;
extern CommandInfo kCommandInfo_SetPCMajorSkillUps;

extern CommandInfo kCommandInfo_GetPCTrainingSessionsUsed;
extern CommandInfo kCommandInfo_SetPCTrainingSessionsUsed;

extern CommandInfo kCommandInfo_GetCurrentRegion;

extern CommandInfo kCommandInfo_ModPCMovementSpeed;
extern CommandInfo kCommandInfo_GetPCMovementSpeedModifier;

extern CommandInfo kCommandInfo_GetPCLastDroppedItem;
extern CommandInfo kCommandInfo_GetPCLastDroppedItemRef;

extern CommandInfo kCommandInfo_GetPlayerBirthsign;
extern CommandInfo kCommandInfo_GetCurrentRegions;

extern CommandInfo kCommandInfo_SetPlayerBirthSign;

extern CommandInfo kCommandInfo_SetPlayerSkeletonPath;

extern CommandInfo kCommandInfo_GetPCAttributeBonusC;
extern CommandInfo kCommandInfo_SetPCAttributeBonusC;

extern CommandInfo kCommandInfo_GetTransactionInfo;

extern CommandInfo kCommandInfo_GetRequiredSkillExp;
extern CommandInfo kCommandInfo_GetRequiredSkillExpC;

extern CommandInfo kCommandInfo_SetPlayersLastRiddenHorse;
extern CommandInfo kCommandInfo_ClearPlayersLastRiddenHorse;

extern CommandInfo kCommandInfo_SetFlyCameraSpeedMult;

class TESObjectREFR;

// OBSE's PlayerCharacter::SetSkeletonPath: rebuilds the third person 3D (false in first person)
#ifdef VIBLIVION_OBSE
class PlayerCharacter;
void ChangeExperience(PlayerCharacter* pc, UInt32 valSkill, float expChange);
#endif
bool PlayerCharacter_SetSkeletonPath(const char* newPath);

namespace OBSEHooks
{
	// TESObjectREFR::RemoveItem, after the inventory removal: GetPCLastDroppedItem and OnActorDrop.
	void ItemDropped(TESObjectREFR* apDropper, TESObjectREFR* apDropped);
	// PlayerCharacter::UpdateUFOCamera: step per frame (10 in the game), SetFlyCameraSpeedMult.
	float FlyCamSpeed();
}
