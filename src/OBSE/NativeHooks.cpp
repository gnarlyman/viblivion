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
	ListenerList<OBSENativeHooksInterface::ConsoleLineCallback>	s_kConsoleLine;
	ListenerList<OBSENativeHooksInterface::DialogueLineCallback>	s_kDialogueLine;
	ListenerList<OBSENativeHooksInterface::MenuCallback>		s_kMenu;

	bool AddScriptRunListener(OBSENativeHooksInterface::ScriptRunCallback apCallback)
	{
		return s_kScriptRun.Add(apCallback, OBSEHooks::g_uiScriptRunListeners);
	}

	bool AddQuestStageListener(OBSENativeHooksInterface::QuestStageCallback apCallback)
	{
		return s_kQuestStage.Add(apCallback, OBSEHooks::g_uiQuestStageListeners);
	}

	bool AddConsoleLineListener(OBSENativeHooksInterface::ConsoleLineCallback apCallback)
	{
		return s_kConsoleLine.Add(apCallback, OBSEHooks::g_uiConsoleLineListeners);
	}

	bool AddDialogueLineListener(OBSENativeHooksInterface::DialogueLineCallback apCallback)
	{
		return s_kDialogueLine.Add(apCallback, OBSEHooks::g_uiDialogueLineListeners);
	}

	bool AddMenuListener(OBSENativeHooksInterface::MenuCallback apCallback)
	{
		return s_kMenu.Add(apCallback, OBSEHooks::g_uiMenuListeners);
	}
}

const OBSENativeHooksInterface g_kNativeHooksInterface =
{
	OBSENativeHooksInterface::kVersion,
	AddScriptRunListener,
	AddQuestStageListener,
	AddConsoleLineListener,
	AddDialogueLineListener,
	AddMenuListener,
};

namespace OBSEHooks
{
	UInt32 g_uiScriptRunListeners;
	UInt32 g_uiQuestStageListeners;
	UInt32 g_uiConsoleLineListeners;
	UInt32 g_uiDialogueLineListeners;
	UInt32 g_uiMenuListeners;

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

	void FireConsoleLine(const char* apLine)
	{
		for (UInt32 i = 0; i < g_uiConsoleLineListeners; ++i)
			s_kConsoleLine.apCallbacks[i](apLine);
	}

	void FireDialogueLine(Actor* apSpeaker, TESQuest* apQuest, TESTopic* apTopic, TESTopicInfo* apInfo,
		const char* apText)
	{
		for (UInt32 i = 0; i < g_uiDialogueLineListeners; ++i)
			s_kDialogueLine.apCallbacks[i](apSpeaker, apQuest, apTopic, apInfo, apText);
	}

	void FireMenu(UInt32 auiMenuClass, bool abOpen)
	{
		for (UInt32 i = 0; i < g_uiMenuListeners; ++i)
			s_kMenu.apCallbacks[i](auiMenuClass, abOpen);
	}
}
