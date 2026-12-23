#include "OBSE/obse_prefix.h"
// State OBSE's gameplay hooks kept; the hooks themselves are direct calls from the game.
#pragma once

class TESObjectREFR;
class TESForm;

extern UInt32 g_gameLoaded;		// set by a new game or a load; GetGameLoaded clears it
extern DWORD g_mainThreadID;

extern UInt32 g_LastEnchantedItemID;
extern UInt32 g_LastCreatedSpellID;
extern UInt32 g_LastCreatedPotionID;
extern UInt32 g_LastUniqueCreatedPotionID;

TESForm* GetLastEnchantedItem();
TESForm* GetLastCreatedSpell();
TESForm* GetLastCreatedPotion();
TESForm* GetLastUniqueCreatedPotion();
void ResetGameplayCaches();

void ToggleUIMessages(bool enableSpam);
void ToggleConsoleOutput(bool enable);

void ModPlayerSpellEffectiveness(double modBy, bool recordChange = false);
double GetPlayerSpellEffectivenessModifier();
double GetPersistentPlayerSpellEffectivenessModifier();
void ModPlayerMovementSpeed(double modBy, bool recordChange = false);
double GetPlayerMovementSpeedModifier();
double GetPersistentPlayerMovementSpeedModifier();
