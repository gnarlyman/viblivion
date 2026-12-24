#include "OBSE/obse_prefix.h"
#include "OBSE/Commands_Player.h"
#include "OBSE/ParamInfos.h"
#include "OBSE/Script.h"

#if OBLIVION

#include "OBSE/GameObjects.h"
#include "OBSE/GameExtraData.h"
#include "OBSE/GameAPI.h"
#include "OBSE/GameForms.h"
#include "OBSE/GameMenus.h"
#include "OBSE/Hooks_Gameplay.h"
#include "OBSE/ArrayVar.h"
#include "OBSE/ScriptUtils.h"
#include "OBSE/GameData.h"
#include "OBSE/EventManager.h"
#include "OBSE/Access.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESSkill.h"
#include "TESShared/TESCreature.h"
#include "TESShared/BirthSigns.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "Oblivion/AI/Creature.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"

extern SettingT<GameSettingCollection> fSkillUseMajorMult;
extern SettingT<GameSettingCollection> fSkillUseMinorMult;
extern SettingT<GameSettingCollection> fSkillUseSpecMult;
extern SettingT<GameSettingCollection> fSkillUseFactor;
extern SettingT<GameSettingCollection> fSkillUseExp;
extern SettingT<GameSettingCollection> iLevelUpSkillCount;

static TESClass* GetPlayerClass()
{
	TESNPC* npc = dynamic_cast<TESNPC*>((TESForm*)pPlayer->GetObjectReference());
	return npc ? npc->GetClass() : NULL;
}

static TESSkill* SkillForActorVal(UInt32 valSkill)
{
	return pDataHandler->GetSkill(valSkill - kActorVal_Armorer);
}

// OBSE's PlayerCharacter::ExperienceNeeded
static float ExperienceNeeded(UInt32 skill, UInt32 atLevel)
{
	if (atLevel == 0) atLevel = 1;
	TESClass* pClass = GetPlayerClass();
	TESSkill* pSkill = SkillForActorVal(skill);
	float fSkillUseMult = (pClass->IsMajorSkill((ActorValue::Index)skill)) ? fSkillUseMajorMult.uValue.f : fSkillUseMinorMult.uValue.f;
	float fSkillSpecMult = (pClass->GetSpecialization() == pSkill->GetSpecialization()) ? fSkillUseSpecMult.uValue.f : 1.0;
	return pow(fSkillUseFactor.uValue.f * atLevel, fSkillUseExp.uValue.f) * fSkillUseMult * fSkillSpecMult;
}

static UInt32 ModSkillAdvanceCount(PlayerCharacter* pc, UInt32 valSkill, SInt32 mod)
{
	if (IsSkill(valSkill)) {
		SInt32& adv = pc->fSkillLevels[valSkill - kActorVal_Armorer];
		SInt32 adjusted = (UInt32)adv + mod;
		adv = (adjusted < 0) ? 0 : adjusted;
		return adv;
	}
	return 0;
}

// OBSE's PlayerCharacter::ChangeExperience(skill, amount)
static void ChangeExperience(PlayerCharacter* pc, UInt32 valSkill, float expChange)
{
	float& curExperience = pc->fSkillUsage[valSkill - kActorVal_Armorer];
	float curSkillLevel = pc->GetBaseActorValue((ActorValue::Index)valSkill);
	float skillLevel = curSkillLevel;

	if (expChange > 0) {
		curExperience += expChange;
		float expNeeded = ExperienceNeeded(valSkill, curSkillLevel);
		while (expNeeded < curExperience) {
			curExperience -= expNeeded;
			skillLevel++;
			expNeeded = ExperienceNeeded(valSkill, skillLevel);
		}
	}
	else {
		expChange = -expChange;
		while (curExperience < expChange && skillLevel > 1) {
			// drop a level and credit the experience that level needed
			--skillLevel;
			curExperience += ExperienceNeeded(valSkill, skillLevel);
		}

		if (expChange > curExperience && skillLevel == 1) {
			curExperience = 0;
		} else {
			curExperience -= expChange;
		}
	}
	if (skillLevel != curSkillLevel) {
		pc->SetActorValue((ActorValue::Index)valSkill, (SInt32)skillLevel);
		SInt32 delta = skillLevel - curSkillLevel;
		ModSkillAdvanceCount(pc, valSkill, delta);
		if (GetPlayerClass()->IsMajorSkill((ActorValue::Index)valSkill)) {
			SInt32 adjustedVal = (UInt32)pc->iSkillAdvanceCount + delta;
			pc->iSkillAdvanceCount = (adjustedVal > 0) ? adjustedVal : 0;
		}
	}
}

// OBSE's PlayerCharacter::ChangeExperience(skill, use, times)
static void ChangeExperience(PlayerCharacter* pc, UInt32 valSkill, UInt32 whichUse, float howManyTimes)
{
	if (howManyTimes > 0) {
		pc->UseSkill((ActorValue::Index)valSkill, (SKILL_ACTION)whichUse, howManyTimes);
	} else if (howManyTimes < 0) {
		TESSkill* skill = SkillForActorVal(valSkill);
		if (skill) {
			float expPerUse = skill->GetActionValue((whichUse == 1) ? (SKILL_ACTION)1 : (SKILL_ACTION)0);
			ChangeExperience(pc, valSkill, howManyTimes * expPerUse);
		}
	}
}

// AttributeSkillCounts is the level-up count per attribute (char icounts[8]); OBSE used the first entry
static UInt8* AttributeBonuses(PlayerCharacter* pc)
{
	BSSimpleList<AttributeSkillCounts*>* list = PRIV(pc, PlayerCharacter_pAttributeSkillCounts);
	return list ? (UInt8*)list->m_item : NULL;
}

static UInt8 GetAttributeBonus(PlayerCharacter* pc, UInt32 whichAttribute)
{
	UInt8* bonuses = AttributeBonuses(pc);
	return (whichAttribute < kActorVal_Luck && bonuses) ? bonuses[whichAttribute] : -1;
}

static void SetAttributeBonus(PlayerCharacter* pc, UInt32 whichAttr, UInt8 newVal)
{
	UInt8* bonuses = AttributeBonuses(pc);
	if (whichAttr < kActorVal_Luck && bonuses) bonuses[whichAttr] = newVal;
}

bool PlayerCharacter_SetSkeletonPath(const char* newPath)
{
	PlayerCharacter* pc = pPlayer;
	if (!pc->Is3rdPerson()) {
		// as in OBSE, not in first person
		return false;
	}

	NiAVObject* cur3D = pc->Get3D(false);
	NiNode* niParent = cur3D ? cur3D->GetParent() : NULL;
	if (!niParent)
		return false;

	// as RaceSexMenu does for a beast race change
	pc->TESObjectREFR::Set3D(NULL);
	if (newPath) {
		TESNPC* base = dynamic_cast<TESNPC*>((TESForm*)pc->GetObjectReference());
		base->TESModel::SetModel(newPath);
	}
	bBipedAnimUpdateSkins = true;
	NiNode* newNode = (NiNode*)pc->MobileObject::Load3D();
	niParent->AttachChild(newNode, true);
	bBipedAnimUpdateSkins = false;
	newNode->SetName("Player");
	p3rdPersonCamera = newNode->GetObjectByName("Camera01");
	if (NiAVObject* firstPerson = pc->Get3D(true))
		p1stPersonCamera = (NiNode*)firstPerson->GetObjectByName("Camera01");
	pc->InitHavok();
	OBSEAccess::RaceSexMenu_UpdatePlayerBody<RaceSexMenu>();
	return true;
}

static bool Cmd_GetActiveSpell_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	MagicItem* activeMagicItem = pPlayer->GetSelectedSpell();

	*refResult = 0;

	if (activeMagicItem)
	{
		TESForm* activeMagicItemForm = dynamic_cast<TESForm*>(activeMagicItem);
		if (activeMagicItemForm)
			*refResult = activeMagicItemForm->GetFormID();
	}

	if (IsConsoleMode())
		Console_Print("GetActiveSpell >> %08X", *refResult);

	return true;
}

static bool Cmd_SetActiveSpell_Execute(COMMAND_ARGS)
{
	TESForm* spell = NULL;

	if (!ExtractArgs(PASS_EXTRACT_ARGS, &spell)) return true;

	SpellItem* spellItem = dynamic_cast<SpellItem*>(spell);
	// the game reads the costliest effect's icon: a spell left without effects would crash it
	if (spellItem && spellItem->GetCostliestEffect((MagicSystem::Range)3, false))
		pPlayer->SetSelectedSpell(spellItem);

	return true;
}

static bool Cmd_IsThirdPerson_Execute(COMMAND_ARGS)
{
	result = (pPlayer && pPlayer->Is3rdPerson()) ? 1 : 0;
	return true;
}

// (expValue:float) IncrementPlayerSkillUse skill:actor value whichTrigger
static bool Cmd_IncrementPlayerSkillUse_Execute(COMMAND_ARGS)
{
	result = 0;

	UInt32 valSkill = 0;
	UInt32 whichUse = 0;
	float howManyTimes = 1.0;

	if (!ExtractArgs(PASS_EXTRACT_ARGS, &valSkill, &whichUse, &howManyTimes))
		return true;
	if (!IsSkill(valSkill)) return true;

	pPlayer->UseSkill((ActorValue::Index)valSkill, (SKILL_ACTION)whichUse, howManyTimes);

	result = pPlayer->fSkillUsage[valSkill - kActorVal_Armorer];
	return true;
}

// (expValue:float) TriggerPlayerSkillUse skill:actor value whichTrigger
static bool Cmd_TriggerPlayerSkillUse_Execute(COMMAND_ARGS)
{
	result = 0;

	UInt32 valSkill = 0;
	UInt32 whichUse = 0;
	float howManyTimes = 1.0;

	if (!ExtractArgs(PASS_EXTRACT_ARGS, &valSkill, &whichUse, &howManyTimes))
		return true;
	if (!IsSkill(valSkill)) return true;

	ChangeExperience(pPlayer, valSkill, whichUse, howManyTimes);
	result = pPlayer->fSkillUsage[valSkill - kActorVal_Armorer];

	return true;
}

// (expValue:float) ModPlayerSkillExp skill:actor value amount
static bool Cmd_ModPlayerSkillExp_Execute(COMMAND_ARGS)
{
	result = 0;

	UInt32 valSkill = 0;
	float expChange = 0.0;

	if (!ExtractArgs(PASS_EXTRACT_ARGS, &valSkill, &expChange))
		return true;
	if (!IsSkill(valSkill)) return true;

	ChangeExperience(pPlayer, valSkill, expChange);
	result = pPlayer->fSkillUsage[valSkill - kActorVal_Armorer];

	return true;
}

// (expValue:float) GetPlayerSkillUse skill:actor value
static bool Cmd_GetPlayerSkillUse_Execute(COMMAND_ARGS)
{
	result = 0;
	UInt32 valSkill = 0;

	if (!ExtractArgs(PASS_EXTRACT_ARGS, &valSkill))
		return true;
	if (!IsSkill(valSkill)) return true;

	result = pPlayer->fSkillUsage[valSkill - kActorVal_Armorer];
	return true;
}

static bool Cmd_GetPlayerSkillAdvances_Execute(COMMAND_ARGS)
{
	result = 0;
	UInt32 valSkill = 0;

	if (!ExtractArgs(PASS_EXTRACT_ARGS, &valSkill))
		return true;
	if (!IsSkill(valSkill)) return true;

	result = (UInt32)pPlayer->fSkillLevels[valSkill - kActorVal_Armorer];
	return true;
}

static bool Cmd_SetPlayerSkillAdvances_Execute(COMMAND_ARGS)
{
	result = 0;

	UInt32 valSkill = 0;
	SInt32 advCount = 0;

	if (!ExtractArgs(PASS_EXTRACT_ARGS, &valSkill, &advCount))
		return true;
	if (!IsSkill(valSkill) || advCount < 0) return true;

	pPlayer->fSkillLevels[valSkill - kActorVal_Armorer] = advCount;

	return true;
}

static bool Cmd_SetPCAMurderer_Execute(COMMAND_ARGS)
{
	result = PRIV(pPlayer, PlayerCharacter_cMurder) != 0;

	int value = 0;
	if (!ExtractArgs(PASS_EXTRACT_ARGS, &value)) return true;

	PRIV(pPlayer, PlayerCharacter_cMurder) = value ? 1 : 0;

	return true;
}

static bool Cmd_GetPlayersLastRiddenHorse_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (pPlayer->pLastRiddenHorse)
		*refResult = pPlayer->pLastRiddenHorse->GetFormID();

	return true;
}

static bool Cmd_SetPlayersLastRiddenHorse_Execute(COMMAND_ARGS)
{
	TESObjectREFR* horseRef = NULL;
	result = 0.0;

	// must be a persistent reference since game keeps a pointer to it
	if (ExtractArgs(PASS_EXTRACT_ARGS, &horseRef) && horseRef && (horseRef->GetFormFlags() & TESForm::kFormFlags_QuestItem)) {
		Creature* horse = OBLIVION_CAST(horseRef, TESObjectREFR, Creature);
		// must be a creature
		if (horse && horse->GetObjectReference()) {
			TESCreature* horseBase = dynamic_cast<TESCreature*>((TESForm*)horse->GetObjectReference());
			// base must be a horse-type creature
			if (horseBase && PRIV(horseBase, TESCreature_Data).eType == TESCreature::kType_Horse) {
				pPlayer->pLastRiddenHorse = horse;
				result = 1.0;
			}
		}
	}

	return true;
}

static bool Cmd_ClearPlayersLastRiddenHorse_Execute(COMMAND_ARGS)
{
	// this is fine to use while player is mounted - lastRiddenHorse is not updated when dismounting, only when mounting.
	pPlayer->pLastRiddenHorse = NULL;
	return true;
}

static bool Cmd_GetPlayersLastActivatedLoadDoor_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (pPlayer->pLastDoorActivated)
		*refResult = pPlayer->pLastDoorActivated->GetFormID();

	return true;
}

static bool Cmd_AddSpellNS_Execute(COMMAND_ARGS)
{
	ToggleUIMessages(false);
	Script::AddSpellFunction(PASS_COMMAND_ARGS);
	ToggleUIMessages(true);
	return true;
}

static bool Cmd_RemoveSpellNS_Execute(COMMAND_ARGS)
{
	ToggleUIMessages(false);
	Script::RemoveSpellFunction(PASS_COMMAND_ARGS);
	ToggleUIMessages(true);
	return true;
}

static bool Cmd_GetPCMajorSkillUps_Execute(COMMAND_ARGS)
{
	result = 0;
	if (pPlayer)
		result = (UInt32)pPlayer->iSkillAdvanceCount;

	return true;
}

static bool Cmd_SetPCMajorSkillUps_Execute(COMMAND_ARGS)
{
	UInt32 nuValue = 0;
	result = 0;
	PlayerCharacter* pc = pPlayer;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &nuValue) && pc)
	{
		pc->iSkillAdvanceCount = nuValue;

		// check if advancements allow player to level up
		float advPts = nuValue / iLevelUpSkillCount.uValue.i;
		pc->bReadyToLevelUp = (advPts >= 1.0) ? 1 : 0;

		// HUD LevelUp icon updates automatically

		result = (pc->bReadyToLevelUp) ? 1 : 0;
	}

	return true;
}

static bool Cmd_GetPCAttributeBonus_Execute(COMMAND_ARGS)
{
	UInt32 whichAttribute = 0;
	result = 0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &whichAttribute))
	{
		result = GetAttributeBonus(pPlayer, whichAttribute);
		if (IsConsoleMode())
			Console_Print("GetPCAttributeBonus >> %.0f", result);
	}
	return true;
}

static bool Cmd_SetPCAttributeBonus_Execute(COMMAND_ARGS)
{
	UInt32 whichAttribute = 0;
	UInt32 newValue = 0;
	result = 0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &whichAttribute, &newValue) && pPlayer)
		if (newValue < 0x100)
			SetAttributeBonus(pPlayer, whichAttribute, newValue);

	return true;
}

static bool Cmd_GetTotalPCAttributeBonus_Execute(COMMAND_ARGS)
{
	result = 0;
	for (UInt32 attr = 0; attr < kActorVal_Luck; attr++)
		result += GetAttributeBonus(pPlayer, attr);

	return true;
}

static bool Cmd_GetSpellEffectiveness_Execute(COMMAND_ARGS)
{
	result = 0;
	if (thisObj)
	{
		MagicCaster* caster = dynamic_cast<MagicCaster*>(thisObj);
		if (caster)
			result = OBSEAccess::MagicCaster_GetMagicEffectivenessModifier(caster, false, 0);
	}

	return true;
}

static bool Cmd_ModPCSpellEffectiveness_Execute(COMMAND_ARGS)
{
	float modBy = 0;
	UInt32 bPersist = 0;
	if (ExtractArgs(PASS_EXTRACT_ARGS, &modBy, &bPersist))
		ModPlayerSpellEffectiveness(modBy, bPersist ? true : false);
	return true;
}

static bool Cmd_GetPCSpellEffectivenessModifier_Execute(COMMAND_ARGS)
{
	result = GetPlayerSpellEffectivenessModifier();
	return true;
}

static bool Cmd_ModPCMovementSpeed_Execute(COMMAND_ARGS)
{
	float modBy = 0;
	UInt32 bPersist = 0;
	if (ExtractArgs(PASS_EXTRACT_ARGS, &modBy, &bPersist))
		ModPlayerMovementSpeed(modBy, bPersist ? true : false);
	return true;
}

static bool Cmd_GetPCMovementSpeedModifier_Execute(COMMAND_ARGS)
{
	result = GetPlayerMovementSpeedModifier();
	return true;
}

static bool Cmd_ToggleFirstPerson_Execute(COMMAND_ARGS)
{
	UInt32 bFirstPerson = 0;
	if (ExtractArgs(PASS_EXTRACT_ARGS, &bFirstPerson) && pPlayer)
		pPlayer->SetFirstPerson(bFirstPerson ? true : false);

	return true;
}

static bool Cmd_GetPCTrainingSessionsUsed_Execute(COMMAND_ARGS)
{
	result = (UInt32)PRIV(pPlayer, PlayerCharacter_iNumberTraining);
	return true;
}

static bool Cmd_SetPCTrainingSessionsUsed_Execute(COMMAND_ARGS)
{
	UInt32 numSessions = 0;
	result = 0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &numSessions))
		PRIV(pPlayer, PlayerCharacter_iNumberTraining) = numSessions;

	return true;
}

static bool Cmd_GetPCTrainingSessionsUsed_Eval(COMMAND_ARGS_EVAL)
{
	result = (UInt32)PRIV(pPlayer, PlayerCharacter_iNumberTraining);
	return true;
}

static bool Cmd_GetCurrentRegion_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;
	TESRegion* region = PRIV(pPlayer, PlayerCharacter_pOccupiedRegion);
	if (region)
		*refResult = region->GetFormID();

	if (IsConsoleMode())
		Console_Print("GetCurrentRegion >> %08X", (region ? region->GetFormID() : 0));

	return true;
}

static bool Cmd_GetCurrentRegions_Execute(COMMAND_ARGS)
{
	ArrayID arrID = g_ArrayMap.Create(kDataType_Numeric, true, scriptObj->GetModIndex());
	result = arrID;

	TESObjectCELL* cell = pPlayer->GetParentCell();
	if (cell)
	{
		if (TESRegionList* regionList = cell->GetExtraDataList()->GetRegionList())
		{
			double idx = 0.0;
			for (BSSimpleList<TESRegion*>* cur = regionList; cur && cur->m_item; cur = cur->m_pkNext)
			{
				g_ArrayMap.SetElementFormID(arrID, idx, cur->m_item->GetFormID());
				idx += 1.0;
			}
		}
	}

	return true;
}

static bool Cmd_SetPlayerBirthSign_Execute(COMMAND_ARGS)
{
	BirthSign* birthsign = NULL;
	if (ExtractArgs(PASS_EXTRACT_ARGS, &birthsign))
		pPlayer->SetBirthSign(birthsign);

	return true;
}

// OBSE's dropped item hook (TESObjectREFR::RemoveItem)
static UInt32 s_lastDroppedItemFormID = 0;
static UInt32 s_lastDroppedItemRefID = 0;

void OBSEHooks::ItemDropped(TESObjectREFR* apDropper, TESObjectREFR* apDropped)
{
	if (apDropped)
	{
		TESForm* baseForm = (TESForm*)apDropped->GetObjectReference();
		s_lastDroppedItemFormID = baseForm ? baseForm->GetFormID() : 0;
		s_lastDroppedItemRefID = apDropped->GetFormID();
		EventManager::HandleEvent(EventManager::kEventID_OnActorDrop, (void*)apDropper, (void*)apDropped);
	}
}

static bool Cmd_GetPCLastDroppedItem_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	TESForm* form = s_lastDroppedItemFormID ? LookupFormByID(s_lastDroppedItemFormID) : NULL;
	if (form)
		*refResult = form->GetFormID();

	if (IsConsoleMode())
		Console_Print("GetPCLastDroppedItem >> %08X (%s)", *refResult, GetFullName(form));

	return true;
}

static bool Cmd_GetPCLastDroppedItemRef_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = (s_lastDroppedItemRefID && LookupFormByID(s_lastDroppedItemRefID)) ? s_lastDroppedItemRefID : 0;
	if (IsConsoleMode())
		Console_Print("GetPCLastDroppedItemRef >> %08X", *refResult);

	return true;
}

static bool Cmd_GetPlayerBirthsign_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	BirthSign* sign = pPlayer->GetBirthSign();
	*refResult = sign ? sign->GetFormID() : 0;
	return true;
}

static bool Cmd_SetPlayerSkeletonPath_Execute(COMMAND_ARGS)
{
	result = 0.0;

	char skelliePath[MAX_PATH];
	PlayerCharacter* pc = pPlayer;
	if (pc)
	{
		if (ExtractArgs(PASS_EXTRACT_ARGS, skelliePath)) {
			result = PlayerCharacter_SetSkeletonPath(skelliePath) ? 1.0 : 0.0;
		}
	}

	return true;
}

static bool Cmd_GetTransactionInfo_Execute(COMMAND_ARGS)
{
	char type[0x100] = { 0 };
	ArrayID arrID = 0;
	if (ExtractArgs(PASS_EXTRACT_ARGS, type) && type[0]) {
		const TransactionInfo* info = NULL;
		if (!_stricmp(type, "buy")) {
			info = GetLastTransactionInfo(kPC_Buy, scriptObj->GetFormID());
		}
		else if (!_stricmp(type, "sell")) {
			info = GetLastTransactionInfo(kPC_Sell, scriptObj->GetFormID());
		}

		if (info) {
			arrID = g_ArrayMap.Create(kDataType_String, false, scriptObj->GetModIndex());
			g_ArrayMap.SetElementFormID(arrID, "buyer", info->buyer ? info->buyer->GetFormID() : 0);
			g_ArrayMap.SetElementFormID(arrID, "seller", info->seller ? info->seller->GetFormID() : 0);
			g_ArrayMap.SetElementFormID(arrID, "item", info->item ? info->item->GetFormID() : 0);
			g_ArrayMap.SetElementNumber(arrID, "price", info->price);
			g_ArrayMap.SetElementNumber(arrID, "quantity", info->quantity);
		}
	}

	result = arrID;
	return true;
}

static bool Cmd_GetRequiredSkillExp_Execute(COMMAND_ARGS)
{
	SInt32 av = -1;
	result = -1.0;
	if (ExtractArgs(PASS_EXTRACT_ARGS, &av) && IsSkill(av) && pPlayer) {
		av -= kActorVal_Armorer;
		result = PRIV(pPlayer, PlayerCharacter_fSkillAdvancementUses)[av];
	}

	return true;
}

// SetFlyCameraSpeedMult: OBSE pointed the game's fly camera step at this value
static float s_playerFlyCamSpeed = 10.f;

float OBSEHooks::FlyCamSpeed()
{
	return s_playerFlyCamSpeed;
}

static bool Cmd_SetFlyCameraSpeedMult_Execute(COMMAND_ARGS)
{
	const float kOriginalValue = 10.0f;

	float multiplier = 10.0;
	result = 0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &multiplier)) {
		s_playerFlyCamSpeed = kOriginalValue * multiplier;
	}

	return true;
}

#endif

CommandInfo kCommandInfo_GetActiveSpell =
{
	"GetPlayerSpell",
	"GetActiveSpell",
	0,
	"returns the base spell object for the player's active spell",
	0,
	0,
	NULL,
	HANDLER(Cmd_GetActiveSpell_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetActiveSpell =
{
	"SetActiveSpell",
	"sspl",
	0,
	"sets the active spell to the argument",
	0,
	1,
	kParams_OneSpellItem,
	HANDLER(Cmd_SetActiveSpell_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsThirdPerson =
{
	"IsThirdPerson",
	"",
	0,
	"returns if the player is using a third-person camera",
	0,
	0,
	NULL,
	HANDLER(Cmd_IsThirdPerson_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetPlayerSkillUse =
{
	"GetPlayerSkillUse",
	"",
	0,
	"returns the player's skills",
	0,
	1,
	kParams_OneActorValue,
	HANDLER(Cmd_GetPlayerSkillUse_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetPlayerSkillUseC =
{
	"GetPlayerSkillUseC",
	"",
	0,
	"returns the player's skills",
	0,
	1,
	kParams_OneInt,
	HANDLER(Cmd_GetPlayerSkillUse_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetPlayerSkillAdvances =
{
	"GetPlayerSkillAdvances",
	"",
	0,
	"returns the number of advances for the given skill",
	0,
	1,
	kParams_OneActorValue,
	HANDLER(Cmd_GetPlayerSkillAdvances_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetPlayerSkillAdvancesC =
{
	"GetPlayerSkillAdvancesC",
	"",
	0,
	"returns the number of advances for the given skill",
	0,
	1,
	kParams_OneInt,
	HANDLER(Cmd_SetPlayerSkillAdvances_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_SetPlayerSkillAdvances[2] =
{
	{	"skill", kParamType_ActorValue, 0 },
	{	"advances", kParamType_Integer, 0},
};

CommandInfo kCommandInfo_SetPlayerSkillAdvances =
{
	"SetPlayerSkillAdvances",
	"",
	0,
	"sets the number of advances for the given skill",
	0,
	2,
	kParams_SetPlayerSkillAdvances,
	HANDLER(Cmd_SetPlayerSkillAdvances_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_SetPlayerSkillAdvancesC[2] =
{
	{	"skill", kParamType_Integer, 0 },
	{	"advances", kParamType_Integer, 0},
};

CommandInfo kCommandInfo_SetPlayerSkillAdvancesC =
{
	"SetPlayerSkillAdvancesC",
	"",
	0,
	"setss the number of advances for the given skill",
	0,
	2,
	kParams_SetPlayerSkillAdvancesC,
	HANDLER(Cmd_SetPlayerSkillAdvances_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_IncrementPlayerSkillUse[3] =
{
	{	"skill", kParamType_ActorValue, 0 },
	{	"index", kParamType_Integer, 1 },
	{	"howManyTimes", kParamType_Float, 1},
};

CommandInfo kCommandInfo_IncrementPlayerSkillUse =
{
	"IncrementPlayerSkillUse",
	"",
	0,
	"increments the player's skill as if the appropriate action occured",
	0,
	3,
	kParams_IncrementPlayerSkillUse,
	HANDLER(Cmd_IncrementPlayerSkillUse_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_TriggerPlayerSkillUse =
{
	"TriggerPlayerSkillUse",
	"",
	0,
	"increments the player's skill as if the appropriate action occured",
	0,
	3,
	kParams_IncrementPlayerSkillUse,
	HANDLER(Cmd_TriggerPlayerSkillUse_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_IncrementPlayerSkillUseC[3] =
{
	{	"skill", kParamType_Integer, 0 },
	{	"index", kParamType_Integer, 1 },
	{	"howManyTimes", kParamType_Float, 1},
};

CommandInfo kCommandInfo_IncrementPlayerSkillUseC =
{
	"IncrementPlayerSkillUseC",
	"",
	0,
	"increments the player's skill as if the appropriate action occured",
	0,
	3,
	kParams_IncrementPlayerSkillUseC,
	HANDLER(Cmd_IncrementPlayerSkillUse_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_TriggerPlayerSkillUseC =
{
	"TriggerPlayerSkillUseC",
	"",
	0,
	"increments the player's skill as if the appropriate action occured",
	0,
	3,
	kParams_IncrementPlayerSkillUseC,
	HANDLER(Cmd_TriggerPlayerSkillUse_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_ModPlayerSkillExp[2] =
{
	{	"skill", kParamType_ActorValue, 0 },
	{	"amount", kParamType_Float, 0},
};

CommandInfo kCommandInfo_ModPlayerSkillExp =
{
	"ModPlayerSkillExp",
	"",
	0,
	"adjusts the given skill experience by the specified amount",
	0,
	2,
	kParams_ModPlayerSkillExp,
	HANDLER(Cmd_ModPlayerSkillExp_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_ModPlayerSkillExpC[2] =
{
	{	"skill", kParamType_Integer, 0 },
	{	"amount", kParamType_Float, 0},
};

CommandInfo kCommandInfo_ModPlayerSkillExpC =
{
	"ModPlayerSkillExpC",
	"",
	0,
	"adjusts the given skill experience by the specified amount",
	0,
	2,
	kParams_ModPlayerSkillExpC,
	HANDLER(Cmd_ModPlayerSkillExp_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetPCAMurderer =
{
	"SetPCAMurderer",
	"",
	0,
	"sets whether or not the PC has ever killed an NPC",
	0,
	1,
	kParams_OneInt,
	HANDLER(Cmd_SetPCAMurderer_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetPlayersLastRiddenHorse =
{
	"GetPlayersLastRiddenHorse", "GetPCLastHorse",
	0,
	"returns the last horse ridden by the player",
	0,
	0,
	NULL,
	HANDLER(Cmd_GetPlayersLastRiddenHorse_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetPlayersLastActivatedLoadDoor =
{
	"GetPlayersLastActivatedLoadDoor", "GetPCLastLoadDoor",
	0,
	"returns the last load door activated by the player",
	0,
	0,
	NULL,
	HANDLER(Cmd_GetPlayersLastActivatedLoadDoor_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_OneNPC[1] =
{
	{	"NPC",	kParamType_NPC,	1	},
};

CommandInfo kCommandInfo_AddSpellNS =
{
	"AddSpellNS",
	"",
	0,
	"version of AddSpell which doesn't generate UI messages",
	1,
	1,
	kParams_OneSpellItem,
	HANDLER(Cmd_AddSpellNS_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_RemoveSpellNS =
{
	"RemoveSpellNS",
	"",
	0,
	"version of RemoveSpell which doesn't generate UI messages",
	1,
	1,
	kParams_OneSpellItem,
	HANDLER(Cmd_RemoveSpellNS_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

DEFINE_COMMAND(GetPCMajorSkillUps,
			   returns the total major skill advances for this level,
			   0,
			   0,
			   NULL);

DEFINE_COMMAND(GetPCAttributeBonus,
			   returns the level-up bonus for the specified attribute,
			   0,
			   1,
			   kParams_OneActorValue);

DEFINE_COMMAND(SetPCMajorSkillUps,
			   sets the total number of major skill advances for the current level,
			   0,
			   1,
			   kParams_OneInt);

static ParamInfo kParams_ModActorValue2[2] =
{
	{	"actor value", kParamType_ActorValue, 0 },
	{	"amount", kParamType_Integer, 0 },
};

DEFINE_COMMAND(SetPCAttributeBonus,
			   sets the level up bonus for the specified attribute,
			   0,
			   2,
			   kParams_ModActorValue2);

CommandInfo kCommandInfo_GetPCAttributeBonusC =
{
	"GetPCAttributeBonusC", "", 0,
   "returns the level-up bonus for the specified attribute",
   0, 1, kParams_OneInt,
   HANDLER(Cmd_GetPCAttributeBonus_Execute), Cmd_Default_Parse,
   NULL, 0
};

CommandInfo kCommandInfo_SetPCAttributeBonusC =
{
	"SetPCAttributeBonusC", "", 0,
   "sets the level-up bonus for the specified attribute",
   0, 2, kParams_TwoInts,
   HANDLER(Cmd_SetPCAttributeBonus_Execute), Cmd_Default_Parse,
   NULL, 0
};

DEFINE_COMMAND(GetTotalPCAttributeBonus,
			   returns the total number of attribute bonuses for the current level,
			   0,
			   0,
			   NULL);

DEFINE_COMMAND(GetSpellEffectiveness,
			   returns the player spell effectiveness,
			   1,
			   0,
			   NULL);

static ParamInfo kParams_OneFloat_OneOptionalInt[2] =
{
	{ "float",	kParamType_Float,	0	},
	{ "int",	kParamType_Integer,	1	}
};

DEFINE_COMMAND(ModPCSpellEffectiveness,
			   modifies the player spell effectiveness,
			   0,
			   2,
			   kParams_OneFloat_OneOptionalInt);

DEFINE_COMMAND(GetPCSpellEffectivenessModifier,
			   returns the modifier on player spell effectiveness,
			   0,
			   0,
			   NULL);

DEFINE_COMMAND(ModPCMovementSpeed, modifies the players movement speed, 0, 2, kParams_OneFloat_OneOptionalInt);
DEFINE_COMMAND(GetPCMovementSpeedModifier, returns the modifier on the players movement speed, 0, 0, NULL);

DEFINE_COMMAND(ToggleFirstPerson,
			   toggles the POV,
			   0,
			   1,
			   kParams_OneInt);

/*DEFINE_COMMAND(GetPCTrainingSessionsUsed,
			   returns the number of training sessions used during the players current level,
			   0,
			   0,
			   NULL);
*/

CommandInfo kCommandInfo_GetPCTrainingSessionsUsed =
{
	"GetPCTrainingSessionsUsed",
	"",
	0,
	"returns the number of training sessions used during the players current level",
	0,
	0,
	//(ParamInfo*)0x0092BB8A,
	NULL,
	HANDLER(Cmd_GetPCTrainingSessionsUsed_Execute),
	Cmd_Default_Parse,
	HANDLER_EVAL(Cmd_GetPCTrainingSessionsUsed_Eval),
	1
};

DEFINE_COMMAND(SetPCTrainingSessionsUsed,
			   sets the number of training sessions used during the players current level,
			   0,
			   1,
			   kParams_OneInt);

DEFINE_COMMAND(GetCurrentRegion,
			   returns the region the player is currently in,
			   0,
			   0,
			   NULL);

DEFINE_COMMAND(GetPCLastDroppedItem,
			   returns the base object of the last item dropped by the player,
			   0,
			   0,
			   NULL);

DEFINE_COMMAND(GetPCLastDroppedItemRef,
			   returns a reference to the item most recently dropped by the player,
			   0,
			   0,
			   NULL);

DEFINE_COMMAND(GetPlayerBirthsign, returns the players birthsign, 0, 0, NULL);
DEFINE_COMMAND(GetCurrentRegions, returns an array of regions the player is currently in, 0, 0, NULL);

static ParamInfo kParams_OneBirthSign[1] =
{
	{	"birthsign",	kParamType_Birthsign,	0	},
};

DEFINE_COMMAND(SetPlayerBirthSign, changes the players birthsign, 0, 1, kParams_OneBirthSign);
DEFINE_COMMAND(SetPlayerSkeletonPath, changes the skeleton used by the player, 0, 1, kParams_OneString);

DEFINE_COMMAND(GetTransactionInfo, returns info about the last barter transaction,
			   0, 1, kParams_OneString);

DEFINE_COMMAND(GetRequiredSkillExp, returns the amount of experience needed to increase the skill, 0, 1, kParams_OneActorValue);
CommandInfo kCommandInfo_GetRequiredSkillExpC =
{
	"GetRequiredSkillExpC",
	"",
	0,
	"returns the amount of experience needed to increase the skill",
	0,
	1,
	kParams_OneInt,
	HANDLER(Cmd_GetRequiredSkillExp_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

DEFINE_COMMAND(SetPlayersLastRiddenHorse, sets the horse last ridden by the player, 0, 1, kParams_OneObjectRef);
DEFINE_COMMAND(ClearPlayersLastRiddenHorse, marks the player as having no last ridden horse,
			   0, 0, NULL);

CommandInfo kCommandInfo_SetFlyCameraSpeedMult =
{
	"SetFlyCameraSpeedMult",
	"SFCSM",
	0,
	"changes the speed multiplier of the fly camera",
	0,
	1,
	kParams_OneFloat,
	HANDLER(Cmd_SetFlyCameraSpeedMult_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

