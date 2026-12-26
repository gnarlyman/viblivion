// State behind OBSE's gameplay hooks. The game calls in directly (OBSE/Hooks.h) instead of being patched.
#include "OBSE/obse_prefix.h"
#include "OBSE/Hooks_Gameplay.h"
#include "OBSE/Hooks.h"
#include "OBSE/GameAPI.h"
#include "OBSE/ThreadLocal.h"
#include "OBSE/common/ICriticalSection.h"
#include "Oblivion/AI/PlayerCharacter.h"

UInt32 g_LastEnchantedItemID = 0;
UInt32 g_LastCreatedSpellID = 0;
UInt32 g_LastCreatedPotionID = 0;
UInt32 g_LastUniqueCreatedPotionID = 0;

TESForm* GetLastEnchantedItem() { return g_LastEnchantedItemID ? LookupFormByID(g_LastEnchantedItemID) : nullptr; }
TESForm* GetLastCreatedSpell() { return g_LastCreatedSpellID ? LookupFormByID(g_LastCreatedSpellID) : nullptr; }
TESForm* GetLastCreatedPotion() { return g_LastCreatedPotionID ? LookupFormByID(g_LastCreatedPotionID) : nullptr; }
TESForm* GetLastUniqueCreatedPotion() { return g_LastUniqueCreatedPotionID ? LookupFormByID(g_LastUniqueCreatedPotionID) : nullptr; }

void ResetGameplayCaches()
{
	g_LastEnchantedItemID = 0;
	g_LastCreatedSpellID = 0;
	g_LastCreatedPotionID = 0;
	g_LastUniqueCreatedPotionID = 0;
}

// toggle messages on or off in upper left corner of screen
// meant to be toggled off immediately before calling a spam-generating function and toggled back on again
static ICriticalSection s_UICritSection;
static SInt32 s_UIToggleCount = 0;	// how many times have msgs been toggled off

void ToggleUIMessages(bool enableSpam)
{
	ScopedLock lock(s_UICritSection);
	if (!enableSpam) {
		s_UIToggleCount++;
		ASSERT_STR(s_UIToggleCount > 0, "Overflow in ToggleUIMessages");
	}
	else {
		ASSERT_STR(s_UIToggleCount > 0, "Underflow in ToggleUIMessages");
		s_UIToggleCount--;
	}
}

bool OBSEHooks::QUIMessagesSuppressed()
{
	ScopedLock lock(s_UICritSection);
	return s_UIToggleCount > 0;
}

static bool s_bConsoleOutputEnabled = true;

void ToggleConsoleOutput(bool enable)
{
	s_bConsoleOutputEnabled = enable;
}

bool OBSEHooks::QConsoleOutputSuppressed()
{
	return !s_bConsoleOutputEnabled;
}

// Player movement speed and spell effectiveness modifiers (ModPCMovementSpeed, ModPCSpellEffectiveness).
// The co-save keeps the persistent part.
static double s_pcSpeedModifier = 0;
static double s_recordedPCSpeedModifier = 0;
static double s_playerSpellEffectivenessModifier = 0;
static double s_recordedPlayerSpellEffectivenessModifier = 0;

void ModPlayerMovementSpeed(double modBy, bool recordChange)
{
	s_pcSpeedModifier += modBy;
	if (recordChange)
		s_recordedPCSpeedModifier += modBy;
}

double GetPlayerMovementSpeedModifier()
{
	return s_pcSpeedModifier;
}

double GetPersistentPlayerMovementSpeedModifier()
{
	return s_recordedPCSpeedModifier;
}

void ModPlayerSpellEffectiveness(double modBy, bool recordChange)
{
	s_playerSpellEffectivenessModifier += modBy;
	if (recordChange)
		s_recordedPlayerSpellEffectivenessModifier += modBy;
}

double GetPlayerSpellEffectivenessModifier()
{
	return s_playerSpellEffectivenessModifier;
}

double GetPersistentPlayerSpellEffectivenessModifier()
{
	return s_recordedPlayerSpellEffectivenessModifier;
}

SInt32 OBSEHooks::MovementSpeed(Actor* actor, SInt32 speed)
{
	// OBSE hooked the player's GetActorValue for the four movement speed callers
	if (s_pcSpeedModifier == 0 || actor != (Actor*)pPlayer)
		return speed;
	double result = speed + s_pcSpeedModifier;
	return result > 0 ? (SInt32)(UInt32)result : 0;
}

float OBSEHooks::PlayerSpellEffectiveness(float base)
{
	return base + (float)s_playerSpellEffectivenessModifier;
}
