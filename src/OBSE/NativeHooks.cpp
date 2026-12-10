#include "OBSE/obse_prefix.h"
// Native hooks for plugins: listener lists behind OBSENativeHooksInterface, fired from the OBSEHooks call sites.
#include "OBSE/Hooks.h"
#include "OBSE/NativePlugins.h"

namespace
{
	template<typename Callback>
	struct ListenerList
	{
		Callback	apCallbacks[OBSENativeHooksInterface::kMaxListeners] = {};

		// The count is raised after the slot is written, so a hook firing meanwhile never sees an empty slot.
		bool Add(Callback apCallback, UInt32& auiCount)
		{
			if (!apCallback || auiCount >= OBSENativeHooksInterface::kMaxListeners)
				return false;
			apCallbacks[auiCount] = apCallback;
			++auiCount;
			return true;
		}
	};

	ListenerList<OBSENativeHooksInterface::ScriptRunCallback>	s_kScriptRun;
	ListenerList<OBSENativeHooksInterface::QuestStageCallback>	s_kQuestStage;

	bool AddScriptRunListener(OBSENativeHooksInterface::ScriptRunCallback apCallback)
	{
		return s_kScriptRun.Add(apCallback, OBSEHooks::g_uiScriptRunListeners);
	}

	bool AddQuestStageListener(OBSENativeHooksInterface::QuestStageCallback apCallback)
	{
		return s_kQuestStage.Add(apCallback, OBSEHooks::g_uiQuestStageListeners);
	}
}

const OBSENativeHooksInterface g_kNativeHooksInterface =
{
	OBSENativeHooksInterface::kVersion,
	AddScriptRunListener,
	AddQuestStageListener,
};

namespace OBSEHooks
{
	UInt32 g_uiScriptRunListeners;
	UInt32 g_uiQuestStageListeners;

	void FireScriptRun(Script* apScript, TESObjectREFR* apOwner, bool abBegin)
	{
		for (UInt32 i = 0; i < g_uiScriptRunListeners; ++i)
			s_kScriptRun.apCallbacks[i](apScript, apOwner, abBegin);
	}

	void FireQuestStage(TESQuest* apQuest, UInt8 aucStage)
	{
		for (UInt32 i = 0; i < g_uiQuestStageListeners; ++i)
			s_kQuestStage.apCallbacks[i](apQuest, aucStage);
	}
}
