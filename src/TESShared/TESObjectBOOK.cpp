// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESObjectBOOK.cpp).
#ifdef VIBLIVION_OBSE
#include "OBSE/Ext_MenuQue.h"
#endif
#include <float.h>
#include <malloc.h>
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menus/BookMenu.h"
#include "Oblivion/Interface/Tile.h"
#include <stdlib.h>
#include <string.h>
#include "TESShared/ActorValue.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include <time.h>

// Whether combat allows reading.
// Opens the book menu.

// Message shown when reading in combat.
// GLOBAL PC1.2.1 0x00B38A68 XB1.2.1 ? PC1.2 0x00B38A68 PC1.1 0x00AF886C PC1.0 0x00ADF8D0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sCanNotReadBook;

// FUNCTION PC1.2.1 0x004B58C0 XB1.2.1 0x821E7338 PC1.2 0x004B5640 PC1.1 0x004ACE60 PC1.0 0x004AD030 XB1.0 ?.
TESObjectBOOK::~TESObjectBOOK()
{
    TESForm::ClearData();
}

// FUNCTION PC1.2.1 0x004B59B0 XB1.2.1 0x821E7DE0 PC1.2 0x004B5750 PC1.1 0x004ACF50 PC1.0 0x004AD120 XB1.0 ?.
// FUNCTION PC1.2.1 0x004B5B10 XB1.2.1 0x821E72D8 PC1.2 0x004B5890 PC1.1 0x004AD0A0 PC1.0 0x004AD270 XB1.0 ?.

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B59D0 XB1.2.1 0x821E7DD8 PC1.2 0x004B5730 PC1.1 0x004ACF60 PC1.0 0x004AD130 XB1.0 ?.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B52F0 XB1.2.1 0x821E7BF0 PC1.2 0x004B5070 PC1.1 0x004ACDB0 PC1.0 0x004ACF80 XB1.0 ?.
UInt16 TESObjectBOOK::GetSaveSize(UInt32 aiFlags)
{
    UInt16 isize = TESForm::GetSaveSize(aiFlags);
    isize += TESValueForm::GetSaveSize(aiFlags);
    if (aiFlags & CHANGE_BOOK_TEACHES_SKILL)
        isize++;
    return isize;
}

// FUNCTION PC1.2.1 0x004B59F0 XB1.2.1 0x821E7168 PC1.2 0x004B5770 PC1.1 0x004ACF90 PC1.0 0x004AD160 XB1.0 ?.
TESObjectBOOK::TESObjectBOOK()
{
    SetFormType(BOOK_ID);
    InitializeData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B53B0 XB1.2.1 0x821E7448 PC1.2 0x004B5130 PC1.1 0x004AC870 PC1.0 0x004ACA40 XB1.0 ?.
void TESObjectBOOK::InitializeData()
{
    memset(&Data, 0, sizeof(Data));
    Data.eTeaches = -1;
    TESForm::InitializeData();
    eCastingType = MagicSystem::CAST_ONCE;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B53E0 XB1.2.1 0x821E7490 PC1.2 0x004B5160 PC1.1 0x004AC8A0 PC1.0 0x004ACA70 XB1.0 ?.
void TESObjectBOOK::InitItem()
{
    if (!GetInitialized())
    {
        TESScriptableForm::InitItem(this);
        TESEnchantableForm::InitItem(this);
#ifdef VIBLIVION_OBSE
        if (Data.eTeaches != -1 && !OBSEHooks::MenuQueStoredSkill((UInt8)Data.eTeaches))
#else
        if (Data.eTeaches != -1)
#endif
        {
            SInt32 eskill = ActorValue::ToActorValue(ActorValue::SKILL, Data.eTeaches);
            if (eskill < 0x0C || eskill > 0x21)
                Data.eTeaches = -1;
        }
        SetInitialized(1);
    }
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B5440 XB1.2.1 0x821E7518 PC1.2 0x004B51C0 PC1.1 0x004AC900 PC1.0 0x004ACAD0 XB1.0 ?.
bool TESObjectBOOK::Load(TESFile* apFile)
{
    if ((UInt8)apFile->GetTESForm() != BOOK_ID)
        return false;
    LoadForm(apFile);
    SetInitialized(0);
    for (SInt32 chunkid = apFile->GetTESChunk(); chunkid; chunkid = apFile->GetTESChunk())
    {
        switch (chunkid)
        {
        case 'ATAD':
            LoadData(apFile, &Data, 2);
            break;
        case 'CSED':
            TESDescription::LoadDescriptionData(this, apFile);
            break;
        case 'DIDE':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0x200);
                SetFormEditorID(pMessage);
            }
            break;
        case 'IRCS':
            {
                UInt32 tempint = 0;
                apFile->GetChunkData(tempint);
                pFormScript = (Script*)(uintptr_t)tempint;
                TESScriptableForm::InitItem(this);
            }
            break;
        case 'LLUF':
            TESFullName::LoadFullNameChunk(this, apFile);
            break;
        case 'MANE':
            {
                UInt32 tempint = 0;
                apFile->GetChunkData(tempint);
                pFormEnchanting = (EnchantmentItem*)(uintptr_t)tempint;
            }
            break;
        case 'MANA':
            {
                UInt16 stempval = 0;
                apFile->GetChunkData(stempval);
                iAmountofEnchantment = stempval;
            }
            break;
        case 'NOCI':
            TESTexture::LoadTextureChunk(this, apFile);
            break;
        case 'LDOM':
        case 'BDOM':
        case 'TDOM':
            TESModel::LoadModelChunk(this, apFile);
            break;
        }
        if (!apFile->NextChunk())
            break;
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESObjectBOOK::SetTeaches(ActorValue::Index aeVal)
{
    Data.eTeaches = aeVal == -1 ? -1 : (char)ActorValue::ToArrayIndex(ActorValue::SKILL, aeVal);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B5260 XB1.2.1 0x821E77A0 PC1.2 0x004B4FE0 PC1.1 0x004ACAE0 PC1.0 0x004ACCB0 XB1.0 ?.
void TESObjectBOOK::Save()
{
    StartForm();
    TESFullName::Save();
    TESModel::Save(MODL_ID, MODB_ID, MODT_ID);
    TESTexture::Save(ICON_ID);
    TESScriptableForm::Save();
    TESEnchantableForm::Save();
    TESDescription::Save();
    SaveData(&Data, sizeof(Data));
    CloseForm();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B5640 XB1.2.1 0x821E7868 PC1.2 0x004B53C0 PC1.1 0x004ACB50 PC1.0 0x004ACD20 XB1.0 ?.
void TESObjectBOOK::Copy(TESForm* apCopy)
{
    TESObjectBOOK* pbook = dynamic_cast<TESObjectBOOK*>(apCopy);
    if (pbook)
    {
        CopyAllComponents(apCopy);
        Data = pbook->Data;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B5690 XB1.2.1 0x821E78D8 PC1.2 0x004B5410 PC1.1 0x004ACBA0 PC1.0 0x004ACD70 XB1.0 ?.
bool TESObjectBOOK::Compare(TESForm* apCompare)
{
    TESObjectBOOK* pcomp = dynamic_cast<TESObjectBOOK*>(apCompare);
    if (!pcomp)
        return true;
    else if (CompareAllComponents(pcomp))
        return true;
    else
        return memcmp(&Data, &pcomp->Data, sizeof(Data)) ? true : false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B5720 XB1.2.1 0x821E7990 PC1.2 0x004B54A0 PC1.1 0x004ACC10 PC1.0 0x004ACDE0 XB1.0 ?.
bool TESObjectBOOK::Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef,
                             bool abIdFlag, TESBoundObject* apObjectToGet, SInt32 aiCount)
{
    Actor* pActor = dynamic_cast<Actor*>(apActionRef);
    bool bJustPickup = false;
    if ((Data.cFlags & 1) && GetFormEnchanting())
        bJustPickup = true;
    if (pActor->IsInCombat(true) || (pActor == pPlayer && pPlayer->IsInCombat(true)))
    {
        if (!Interface::GetMenuMode())
        {
            Interface::ShowText(sCanNotReadBook.uValue.str, 0, 1, -1.0f);
            return true;
        }
    }
    if (apActionRef == pPlayer && !pPlayer->bHasGrabbedObject && !bJustPickup)
    {
        Interface::CreateBookMenu(this, apItemActivated);
        if (pActor == pPlayer)
        {
            pPlayer->IncMiscStat(PlayerCharacter::MSL_BOOKS_READ, 1);
#ifdef VIBLIVION_OBSE
            auto pskill = OBSEHooks::MenuQueStoredSkill((UInt8)Data.eTeaches);
            if (pskill && OBSEHooks::MenuQueSkillLevel(pskill, true) < 100)
            {
                pPlayer->IncMiscStat(PlayerCharacter::MSL_SKILL_BOOKS_READ, 1);
#else
            if (GetTeaches() != ActorValue::SKILL_NONE && pPlayer->GetBaseActorValue(GetTeaches()) < 100)
            {
                pPlayer->IncMiscStat(PlayerCharacter::MSL_SKILL_BOOKS_READ, 1);
                TESSkill* pskill = pDataHandler->GetSkill(ActorValue::ToArrayIndex(ActorValue::SKILL, GetTeaches()));
#endif
                if (pskill)
                    pPlayer->AdvanceSkill(pskill, 1, 1);
                SetTeaches(ActorValue::SKILL_NONE);
                AddChange(CHANGE_BOOK_TEACHES_SKILL);
            }
        }
        return true;
    }
    if (!(Data.cFlags & 2))
    {
        TESBoundObject::Activate(apItemActivated, apActionRef, abIdFlag, apObjectToGet, aiCount);
        pPlayer->bHasGrabbedObject = false;
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B52D0 XB1.2.1 ? PC1.2 0x004B5050 PC1.1 0x004ACBF0 PC1.0 0x004ACDC0 XB1.0 ?.
ActorValue::Index TESObjectBOOK::GetTeaches()
{
    if (Data.eTeaches == -1)
        return ActorValue::SKILL_NONE;
    return ActorValue::ToActorValue(ActorValue::SKILL, Data.eTeaches);
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004B59C0 XB1.2.1 0x821E7DF0 PC1.2 0x004B5760 PC1.1 0x004ACF70 PC1.0 0x004AD140 XB1.0 ?.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B5330 XB1.2.1 0x821E7C48 PC1.2 0x004B50B0 PC1.1 0x004ACDE0 PC1.0 0x004ACFB0 XB1.0 ?.
void TESObjectBOOK::SaveGame(UInt32 aiFlags)
{
    TESForm::SaveGame(aiFlags);
    TESValueForm::SaveGame(aiFlags);
    if (aiFlags & CHANGE_BOOK_TEACHES_SKILL)
        pSaveLoadGame->SaveGameData(&Data.eTeaches, 1);
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004B59E0 XB1.2.1 0x821E7DE8 PC1.2 0x004B5740 PC1.1 0x004ACF80 PC1.0 0x004AD150 XB1.0 ?.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B5370 XB1.2.1 0x821E7D28 PC1.2 0x004B50F0 PC1.1 0x004ACE20 PC1.0 0x004ACFF0 XB1.0 ?.
void TESObjectBOOK::LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags)
{
    TESForm::LoadGame(aiFlags, aiCurrentFlags);
    TESValueForm::LoadGame(aiFlags, aiCurrentFlags);
    if (aiFlags & CHANGE_BOOK_TEACHES_SKILL)
        pSaveLoadGame->LoadGameData(&Data.eTeaches, 1);
}
