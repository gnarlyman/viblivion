// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/DialoguePackage.cpp).
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include <malloc.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Dialogue/DialogueItem.h"
#include "Oblivion/Dialogue/DialogueResponse.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdlib.h>
#include "TESShared/Animation.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Package.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESTopic.h"
#include <time.h>

// Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00625D80 XB1.2.1 0x823BD628 PC1.2 0x00625B10 PC1.1 0x00615110 PC1.0 0x006152B0 XB1.0 ?.
DialoguePackage::DialoguePackage(Conversation* apConversation, Actor* apact, Actor* aptarg)
{
    pConversation = apConversation;
    if (apConversation)
        apConversation->FirstItem();
    pCurrentItem = 0;
    pCurrentResponse = 0;
    flistentimer = 0.0f;
    pActor = apact;
    pTargetActor = aptarg;
    apact->SetActionComplete(0);
    phandle = 0;
    ptopic = 0;
    pTalkingActor = 0;
    float fdistance = apact->GetDistanceFromReference(pPlayer, 0);
    if (fdistance < 800.0f && (!pPlayer->pClosesConversation || pPlayer->pClosesConversation->pTargetActor->GetDistanceFromReference(pPlayer, 0) > fdistance))
        pPlayer->pClosesConversation = this;
    bWaitingforLipFile = 0;
#ifdef VIBLIVION
    pbDeleted = 0;
#endif
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00625D40 XB1.2.1 0x823BD718 PC1.2 0x00625AD0 PC1.1 0x00614860 PC1.0 0x00614A00 XB1.0 ?.
void DialoguePackage::Copy(TESForm* apCopy)
{
    TESPackage::Copy(apCopy);
    DialoguePackage* pcopy = dynamic_cast<DialoguePackage*>(apCopy);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00625D70 XB1.2.1 ? PC1.2 0x00625B00 PC1.1 0x00614890 PC1.0 0x00614A30 XB1.0 ?.
void DialoguePackage::DeleteSoundHandle()
{
    Actor* actor = (Actor*)pTalkingActor;
    if (actor)
        actor->StopCurrentDialogue();
}

// FUNCTION PC1.2.1 0x00625D00 XB1.2.1 ? PC1.2 0x00625A80 PC1.1 0x00614810 PC1.0 0x006149B0 XB1.0 ?.
DialoguePackage::DialoguePackage()
{
    pCurrentItem = 0;
    pCurrentResponse = 0;
    pConversation = 0;
    flistentimer = 0.0f;
    phandle = 0;
    ptopic = 0;
    pTalkingActor = 0;
    bWaitingforLipFile = 0;
#ifdef VIBLIVION
    pbDeleted = 0;
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00625EF0 XB1.2.1 0x823BDE50 PC1.2 0x00625C80 PC1.1 0x006148A0 PC1.0 0x00614A40 XB1.0 ?.
UInt16 DialoguePackage::GetSaveSize()
{
    UInt16 isize = TESPackage::GetSaveSize();
    UInt16 base = isize;
    if (pSaveLoadGame->UseSaveGameBlocks())
        isize += 6;
    isize += 4;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x6A)
        isize += 1;
    isize += 0x12;
    if (pConversation)
        isize += pConversation->GetSaveSize() + 4;
    LOG_SAVE_SIZE(isize - base, OBLIVION_SRC_LINE(0x13D, 0x140, 0x140), ".\\AI\\DialoguePackage.cpp");
    return isize;
}

// FUNCTION PC1.2.1 0x00625E70 XB1.2.1 ? PC1.2 0x00625C00 PC1.1 0x006151F0 PC1.0 0x00615390 XB1.0 ?.
DialoguePackage::~DialoguePackage()
{
#ifdef VIBLIVION
    if (pbDeleted)
        *pbDeleted = true;
#endif
    if (this == pPlayer->pClosesConversation)
        pPlayer->pClosesConversation = 0;
    delete pConversation;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0060E4B0 XB1.2.1 ? PC1.2 0x0060E150 PC1.1 0x005FDC80 PC1.0 0x005FDD80 XB1.0 ?.
void TESPackage::SetAllowsSwim(bool abVal)
{
    if (abVal)
        PackData.iPackFlags |= 0x200000;
    else
        PackData.iPackFlags &= ~0x200000;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0060E4D0 XB1.2.1 ? PC1.2 0x0060E170 PC1.1 0x005FDCB0 PC1.0 0x005FDDB0 XB1.0 ?.
void TESPackage::SetForceUnequipArmor(bool set)
{
    if (set)
        PackData.iPackFlags |= 0x100000;
    else
        PackData.iPackFlags &= ~0x100000;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00625FE0 XB1.2.1 0x823BDF40 PC1.2 0x00625D70 PC1.1 0x00614970 PC1.0 0x00614B10 XB1.0 ?.
void DialoguePackage::SaveGame()
{
    TESPackage::SaveGame();
    SAVE_BLOCK_BEGIN_LOG();
    SaveGameData(&flistentimer, 4);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x6A)
        SaveGameData(&bWaitingforLipFile, 1);
    UInt32 italkingActorID = 0;
    if (pTalkingActor)
        italkingActorID = pTalkingActor->GetFormID();
    SaveNumericID(&italkingActorID, 4);
    UInt32 iactorID = 0;
    if (pActor)
        iactorID = pActor->GetFormID();
    SaveNumericID(&iactorID, 4);
    UInt32 itargetActorID = 0;
    if (pTargetActor)
        itargetActorID = pTargetActor->GetFormID();
    SaveNumericID(&itargetActorID, 4);
    UInt32 itopicID = 0;
    if (ptopic)
        itopicID = ptopic->GetFormID();
    SaveNumericID(&itopicID, 4);
    UInt16 isize = 0;
    if (pConversation)
        isize = pConversation->GetSaveSize();
    pSaveLoadGame->SaveGameData(&isize, 2);
    if ((UInt16)isize)
    {
        pConversation->SaveGame();
        SInt16 icurrentItemIndex = -1;
        if (pCurrentItem)
            icurrentItemIndex = pConversation->GetDialogueItemIndex(pCurrentItem);
        SaveGameData(&icurrentItemIndex, 2);
        SInt16 icurrentResponseIndex = -1;
        if (pCurrentItem && pCurrentResponse)
            icurrentResponseIndex = pCurrentItem->GetDialogueResponseIndex(pCurrentResponse);
        SaveGameData(&icurrentResponseIndex, 2);
    }
    SAVE_BLOCK_END(OBLIVION_SRC_LINE(0x17A, 0x17D, 0x17D), ".\\AI\\DialoguePackage.cpp");
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00626230 XB1.2.1 0x823BE1B8 PC1.2 0x00625FC0 PC1.1 0x00614BC0 PC1.0 0x00614D60 XB1.0 ?.
void DialoguePackage::LoadGame()
{
    TESPackage::LoadGame();
    LOAD_BLOCK_BEGIN_OUTER(OBLIVION_SRC_LINE(0x182, 0x185, 0x185), ".\\AI\\DialoguePackage.cpp");
    LoadGameData(&flistentimer, 4);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x6A)
        LoadGameData(&bWaitingforLipFile, 1);
    UInt32 italkingActorID;
    LoadNumericID(&italkingActorID, 4);
    TESForm* pform = (TESForm*)(uintptr_t)italkingActorID;
    pTalkingActor = (Actor*)pform;
    UInt32 iactorID;
    LoadNumericID(&iactorID, 4);
    pActor = (Actor*)(TESObjectREFR*)(uintptr_t)iactorID;
    UInt32 itargetActorID;
    LoadNumericID(&itargetActorID, 4);
    pTargetActor = (Actor*)(uintptr_t)itargetActorID;
    UInt32 itopicID;
    LoadNumericID(&itopicID, 4);
    ptopic = dynamic_cast<TESTopic*>(TESForm::GetFormByNumericID(itopicID));
    UInt8 version = pSaveLoadGame->GetCurrentVersion();
    if (version >= 0x20)
    {
        UInt16 isize;
        LoadGameData(&isize, 2);
        if (isize)
        {
            pConversation = new Conversation;
            pConversation->LoadGame();
            UInt16 icurrentResponseIndex;
            LoadGameData(&icurrentResponseIndex, 2);
            if (icurrentResponseIndex != 0xFFFF)
                pCurrentItem = pConversation->GetDialogueItemByIndex(icurrentResponseIndex);
            else
                pCurrentItem = 0;
            UInt16 icurrentItemIndex;
            LoadGameData(&icurrentItemIndex, 2);
            pCurrentResponse = (DialogueResponse*)(void*)(SInt16)icurrentItemIndex;
            if (pCurrentItem && icurrentItemIndex != 0xFFFF)
                pCurrentResponse = pCurrentItem->GetDialogueResponseByIndex(icurrentItemIndex);
            else
                pCurrentResponse = 0;
        }
    }
    if (pSaveLoadGame->GetCurrentVersion() < 0x20)
    {
        UInt32 list;
        LoadGameData(&list, 4);
        pConversation = (Conversation*)(uintptr_t)list;
        if (list)
        {
            SInt16 icurrentResponseIndex;
            LoadGameData(&icurrentResponseIndex, 2);
            pCurrentItem = (DialogueItem*)icurrentResponseIndex;
            SInt16 icurrentItemIndex;
            LoadGameData(&icurrentItemIndex, 2);
            pCurrentResponse = (DialogueResponse*)(void*)icurrentItemIndex;
        }
        else
        {
            pCurrentItem = 0;
            pCurrentResponse = 0;
        }
    }
    LOAD_BLOCK_END(OBLIVION_SRC_LINE(0x1D1, 0x1D4, 0x1D4), ".\\AI\\DialoguePackage.cpp");
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00626600 XB1.2.1 0x823BE500 PC1.2 0x00626390 PC1.1 0x00614F90 PC1.0 0x00615130 XB1.0 ?.
void DialoguePackage::InitLoadGame()
{
    TESPackage::InitLoadGame();
    UInt32 id1 = (UInt32)(uintptr_t)pTalkingActor;
    pTalkingActor = dynamic_cast<Actor*>(TESForm::GetFormByNumericID(id1));
    UInt32 id2 = (UInt32)(uintptr_t)pActor;
    pActor = dynamic_cast<Actor*>(TESForm::GetFormByNumericID(id2));
    UInt32 id3 = (UInt32)(uintptr_t)pTargetActor;
    pTargetActor = dynamic_cast<Actor*>(TESForm::GetFormByNumericID(id3));
    UInt8 version = pSaveLoadGame->GetCurrentVersion();
    if (version >= 0x20 && pConversation)
        pConversation->InitLoadGame();
    if (pSaveLoadGame->GetCurrentVersion() < 0x20)
    {
        UInt32 oldData = (UInt32)(uintptr_t)pConversation;
        SInt16 icurrentItemIndex = (UInt32)(uintptr_t)pCurrentItem;
        SInt16 icurrentResponseIndex = (UInt32)(uintptr_t)pCurrentResponse;
        if (oldData)
        {
            pConversation = new Conversation(pActor, pTargetActor, ptopic, oldData);
            if (icurrentItemIndex != -1)
                pCurrentItem = pConversation->GetDialogueItemByIndex(icurrentItemIndex);
            else
                pCurrentItem = 0;
            if (pCurrentItem && icurrentResponseIndex != -1)
                pCurrentResponse = pCurrentItem->GetDialogueResponseByIndex(icurrentResponseIndex);
            else
                pCurrentResponse = 0;
            pConversation->SetCurrentItem(pCurrentItem);
            pCurrentItem->SetCurrentResponse(pCurrentResponse);
        }
    }
}

// GLOBAL PC1.2.1 0x00B1490C XB1.2.1 ? PC1.2 0x00B1490C PC1.1 0x00AFD3E4 PC1.0 0x00AE3DE4 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bBackgroundLoadLipFiles;
// GLOBAL PC1.2.1 0x00B13208 XB1.2.1 ? PC1.2 0x00B13208 PC1.1 0x00AFA9D8 PC1.0 0x00AE1488 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bGeneralSubtitles;
// GLOBAL PC1.2.1 0x00B36AF8 XB1.2.1 ? PC1.2 0x00B36AF8 PC1.1 0x00AF5CB8 PC1.0 0x00ADCFE8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAINPCSpeechMult;

// Moves the conversation on to the next response, or the first response of the next item, and when asked has
// the speaker say it: the voice and lip animation, the dialogue idles of both actors and the subtitle. Ends the
// conversation for both actors when it runs out.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006267A0 XB1.2.1 0x823BD768 PC1.2 0x00626530 PC1.1 0x00615290 PC1.0 0x00615430 XB1.0 ?.
void DialoguePackage::Speak(bool abUseSound)
{
    if (!bWaitingforLipFile)
    {
        if (!pCurrentItem)
        {
            if (!pConversation)
            {
                pActor->SetActionComplete(1);
                pTargetActor->SetActionComplete(1);
                return;
            }
            pConversation->FirstItem();
            pCurrentItem = (DialogueItem*)((DialogueItem*)pConversation)->GetCurrentResponse();
            if (pCurrentItem)
            {
                pCurrentItem->FirstResponse();
                pCurrentResponse = pCurrentItem->GetCurrentResponse();
            }
            else
            {
                pActor->SetActionComplete(1);
                pTargetActor->SetActionComplete(1);
            }
        }
        else if (pCurrentResponse)
        {
            pCurrentItem->NextResponse();
            pCurrentResponse = pCurrentItem->GetCurrentResponse();
        }
        if (!pCurrentResponse)
        {
#ifdef VIBLIVION
            if (pCurrentItem)
            {
                bool bDeleted = false;
                bool* pPrevDeleted = pbDeleted;
                pbDeleted = &bDeleted;
                pCurrentItem->RunResult();
                if (bDeleted)
                {
                    if (pPrevDeleted)
                        *pPrevDeleted = true;
                    return;
                }
                pbDeleted = pPrevDeleted;
            }
#else
            if (pCurrentItem)
                pCurrentItem->RunResult();
#endif
            pConversation->NextItem();
            pCurrentItem = (DialogueItem*)((DialogueItem*)pConversation)->GetCurrentResponse();
        }
    }
    if (pCurrentItem)
    {
        if (!pCurrentResponse)
        {
            pCurrentItem->FirstResponse();
            pCurrentResponse = pCurrentItem->GetCurrentResponse();
            if (!pCurrentResponse)
                Warning("No responses found for conversation Topic Info (%08X).", ((TESForm*)pCurrentItem->GetInfo())->GetFormID());
            if (!pCurrentResponse)
                return;
        }
        Actor* pact = dynamic_cast<Actor*>(pCurrentItem->GetSpeaker());
        if (!pact || !abUseSound)
            return;
        BSStringT<char> audioFilePath;
        if (pTalkingActor)
        {
            ((Actor*)pTalkingActor)->StopCurrentDialogue();
            pTalkingActor = 0;
        }
        audioFilePath.Set(pCurrentResponse->GetVoice().String(), 0);
        if (!pact->GetCurrentAIProcess()->GetLipAnim() && !pact->GetCurrentAIProcess()->GetWaitingforLipFile() && bBackgroundLoadLipFiles.uValue.b && !pact->GetCurrentAIProcess()->GetLipFileFailed())
        {
            flistentimer = pact->SpeakSoundFunction(audioFilePath.m_data, phandle, pCurrentResponse->GetEmotion(), pCurrentResponse->GetEmotionValue(),
                                           pCurrentResponse->GetText().GetLength(), 1, 0, true, 1);
            pTalkingActor = pact;
            if (pact->GetCurrentAIProcess()->GetWaitingforLipFile())
                bWaitingforLipFile = 1;
            return;
        }
        if (pact->GetCurrentAIProcess()->GetWaitingforLipFile() && !pact->GetCurrentAIProcess()->GetLipFileFailed())
            return;
        if (!pact->GetCurrentAIProcess()->GetLipAnim() && !pact->GetCurrentAIProcess()->GetLipFileFailed() && bBackgroundLoadLipFiles.uValue.b)
            return;
        flistentimer = pact->SpeakSoundFunction(audioFilePath.m_data, phandle, pCurrentResponse->GetEmotion(), pCurrentResponse->GetEmotionValue(),
                                       pCurrentResponse->GetText().GetLength(), 1, 0, false, 1);
        pTalkingActor = pact;
        pact->GetCurrentAIProcess()->SetLipAnim(0);
        bWaitingforLipFile = 0;
        pact->GetCurrentAIProcess()->SetLipFileFailed(0);
        Animation* panim = ((Actor*)pTalkingActor)->GetAnimation();
        Animation* ptarganim = pTargetActor->GetAnimation();
        if (panim && ptarganim)
        {
            TESIdleForm* pidle = pIdleManager->GetIdleToPlay((Actor*)pTalkingActor, pTargetActor);
            if (pidle)
            {
                panim->SpecialIdleAuto(pidle, (Actor*)pTalkingActor, pidle->GetIdleAnimGroupSection(), AnimIdle::PLAY_TYPE_AUTO);
                ((Actor*)pActor)->GetCurrentAIProcess()->SetDoneOnce(0);
            }
            if (pTargetActor != (Actor*)pTalkingActor)
            {
                pidle = pIdleManager->GetIdleToPlay(pTargetActor, (TESObjectREFR*)pTalkingActor);
                if (pidle)
                {
                    ptarganim->SpecialIdleAuto(pidle, pTargetActor, pidle->GetIdleAnimGroupSection(), AnimIdle::PLAY_TYPE_AUTO);
                    pTargetActor->GetCurrentAIProcess()->SetDoneOnce(0);
                }
            }
        }
        if ((this == pPlayer->pClosesConversation || g_processManager.bShowSubtitle) && ((DialogueItem*)pConversation)->GetCurrentResponse()
            && ((DialogueItem*)((DialogueItem*)pConversation)->GetCurrentResponse())->GetCurrentResponse()
            && ((DialogueItem*)((DialogueItem*)pConversation)->GetCurrentResponse())->GetCurrentResponse()->GetText().String()
            && bGeneralSubtitles.uValue.b)
            Interface::ShowText(((DialogueItem*)((DialogueItem*)pConversation)->GetCurrentResponse())->GetCurrentResponse()->GetText().String(),
                           phandle, 0, -1.0f);
        if (flistentimer <= 0.0f)
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            flistentimer = 10.0f;  // 1.0 waits a flat 10 seconds
#else
            flistentimer = *fAINPCSpeechMult.GetFloatPtr() * (float)pCurrentResponse->GetText().GetLength();
#endif
    }
    else
    {
        pActor->SetActionComplete(1);
        pTargetActor->SetActionComplete(1);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00625D30 XB1.2.1 ? PC1.2 F0x00625AB0 PC1.1 F0x00614840 PC1.0 F0x006149E0 XB1.0 ?.
Actor* DialoguePackage::GetActorStartedConversation()
{
    return pActor;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00779480 XB1.2.1 ? PC1.2 F0x00625AC0 PC1.1 F0x00614850 PC1.0 F0x006149F0 XB1.0 ?.
Actor* DialoguePackage::GetTargetOfConversation()
{
    return pTargetActor;
}
