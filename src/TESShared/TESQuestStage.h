// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESQuestStage.h).
#ifndef TESSHARED_TESQUESTSTAGE_H
#define TESSHARED_TESQUESTSTAGE_H

#include "TESShared/TESCondition.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESScriptableForm.h"

class TESForm;

class TESFile;

// INDX data of a quest stage.
// Type location src: FNV PDB.
// CLASS QUEST_STAGE_DATA. Name src: OR PDB
struct QUEST_STAGE_DATA
{
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    QUEST_STAGE_DATA() { ucIndex = 0; bIsDone = 0; }
    UInt8 ucIndex;                  // 00 Name src: OR PDB. Name src: OR PDB
    bool bIsDone;                   // 01 Name src: OR PDB. Name src: OR PDB
};

// A quest stage.
// Type location src: OR PDB.
// CLASS TESQuestStage. Name src: OR PDB
class TESQuestStage
{
    friend class PlayerCharacter;
    friend class TESQuest;
public:
    // FUNCTION PC1.2.1 0x0052AC20 XB1.2.1 ? PC1.2 0x0052A950 PC1.1 0x0051F960 PC1.0 0x0051FD80 XB1.0 ?.
    TESQuestStage();
    // FUNCTION PC1.2.1 0x0052B300 XB1.2.1 ? PC1.2 0x0052B030 PC1.1 0x0051FE20 PC1.0 0x00520280 XB1.0 ?.
    ~TESQuestStage();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0052B190 XB1.2.1 0x8227BD90 PC1.2 0x0052AEC0 PC1.1 0x0051FDC0 PC1.0 0x00520220 XB1.0 ?.
    void ClearStageItemList();
    // Reads the INDX subrecord.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0052AC60 XB1.2.1 ? PC1.2 0x0052A990 PC1.1 0x0051F730 PC1.0 0x0051FB50 XB1.0 ?.
    void Load(TESFile* file);
    // Writes the stage subrecords; empty in the game.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    void Save();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0052B160 XB1.2.1 ? PC1.2 0x0052AE90 PC1.1 0x0051FA80 PC1.0 0x0051FEA0 XB1.0 ?.
    void InitItem(TESForm* apOwner);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0052AC30 XB1.2.1 ? PC1.2 0x0052A960 PC1.1 0x0051F970 PC1.0 0x0051FD90 XB1.0 ?.
    TESQuestStageItem* GetStageItem(UInt8 acIndex);
    // Marks the stage done and resolves its log entries.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0052B080 XB1.2.1 0x8227D580 PC1.2 0x0052ADB0 PC1.1 0x0051F9A0 PC1.0 0x0051FDC0 XB1.0 ?.
    void SetDone(TESQuest* apQuest);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetDone(bool abDone) { m_Data.bIsDone = abDone; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetDone() { return m_Data.bIsDone; }

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt8 GetIndex() { return m_Data.ucIndex; }
private:
    QUEST_STAGE_DATA m_Data;        // 00 Name src: OR PDB. Name src: OR PDB
public:
    UInt8 pad02[2];                 // 02. Name src: inferred
private:
    BSSimpleList<TESQuestStageItem*> listStageItems; // 04 Name src: OR PDB. Name src: OR PDB
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<TESQuestStageItem*>* GetStageItemList() { return &listStageItems; }
};

// QSDT subrecord of a log entry.
// Type location src: inferred.
// CLASS QUEST_STAGE_ITEM_DATA. Name src: OR PDB
struct QUEST_STAGE_ITEM_DATA
{
    UInt8 iFlags;   // 00 bit 0: completes the quest. Name src: OR PDB
};

// A log entry of a quest stage.
// Type location src: OR PDB.
// CLASS TESQuestStageItem. Name src: OR PDB
class TESQuestStageItem
{
    friend class TESQuest;
public:
    // FUNCTION PC1.2.1 0x0052ACC0 XB1.2.1 ? PC1.2 0x0052A9F0 PC1.1 0x0051F790 PC1.0 0x0051FBB0 XB1.0 ?.
    TESQuestStageItem();
    // FUNCTION PC1.2.1 0x0052AD40 XB1.2.1 0x8227D4F0 PC1.2 0x0052AA70 PC1.1 0x0051FAB0 PC1.0 0x0051FED0 XB1.0 ?.
    ~TESQuestStageItem();
    // Reads one subrecord of the log entry.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0052B1F0 XB1.2.1 0x8227D5F8 PC1.2 0x0052AF20 PC1.1 0x0051FC80 PC1.0 0x005200E0 XB1.0 ?.
    bool Load(TESFile* file);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0052B0C0 XB1.2.1 ? PC1.2 0x0052ADF0 PC1.1 0x0051F9E0 PC1.0 0x0051FE00 XB1.0 ?.
    void InitItem(TESForm* apOwner, TESQuestStage* apItem);
    // Text of the log entry for its quest.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0052AF40 XB1.2.1 0x8227D9D8 PC1.2 0x0052AC70 PC1.1 0x0051FB50 PC1.0 0x0051FF70 XB1.0 ?.
    char* GetLogEntry(TESForm* apOwner);
    // Logs the entry and runs its result script.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0052ADF0 XB1.2.1 0x8227D7B0 PC1.2 0x0052AB20 PC1.1 0x0051F810 PC1.0 0x0051FC30 XB1.0 ?.
    void Resolve();

protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    QUEST_STAGE_ITEM_DATA* GetData() { return &m_Data; }
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetEndQuest() { return (m_Data.iFlags & 1) != 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESQuest* GetOwner() { return m_pOwner; }

private:
    QUEST_STAGE_ITEM_DATA m_Data;    // 00. Name src: OR PDB
public:
    UInt8 pad01[3];                 // 01. Name src: inferred
private:
    TESCondition objConditions;        // 04. Name src: OR PDB
    Script cResultScript;                  // 0C result script. Name src: OR PDB
    UInt32 m_fileOffset;            // 5C. Name src: OR PDB
    UInt8 ucIndex;                  // 60 index of the entry in its stage. Name src: OR PDB
    bool m_bHasLogEntry;                    // 61 set by CNAM. Name src: OR PDB
public:
#ifdef VIBLIVION_OBSE
    bool HasLogEntry() const { return m_bHasLogEntry; }
#endif
    UInt8 pad62[2];                 // 62. Name src: inferred
private:
    Date* m_pLogDate;       // 64. Name src: OR PDB
    TESQuest* m_pOwner;               // 68. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESCondition* GetConditions() { return &this->objConditions; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Date* GetLogDate() { return m_pLogDate; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetLogDate(Date* aLogDate);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const UInt8 GetIndex() { return ucIndex; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetIndex(UInt8 aIndex) { ucIndex = aIndex; }
};

#endif
