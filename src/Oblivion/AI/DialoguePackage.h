// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/DialoguePackage.h).
#ifndef OBLIVION_DIALOGUEPACKAGE_H
#define OBLIVION_DIALOGUEPACKAGE_H

#include "Oblivion/Dialogue/DialogueItem.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/Package.h"
#include "TESShared/TESCondition.h"
#include "TESShared/TESForm.h"

// Package of an actor in a conversation.
// Dialogue data list of a dialogue package.

class DialogueResponse;
class TESTopic;
#include "Oblivion/Dialogue/Conversation.h"

// Fills a dialogue list from the pre-0x20 save data.

class TESForm;

class TESObjectREFR;
class TESGameSoundHandle;

class Actor;

// Type location src: OR PDB.
// CLASS DialoguePackage. Name src: EXE
class DialoguePackage : public TESPackage
{
public:
    // FUNCTION PC1.2.1 0x00625D00 XB1.2.1 ? PC1.2 0x00625A80 PC1.1 0x00614810 PC1.0 0x006149B0 XB1.0 ?.
    DialoguePackage();
    // Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00625D80 XB1.2.1 0x823BD628 PC1.2 0x00625B10 PC1.1 0x00615110 PC1.0 0x006152B0 XB1.0 ?.
    DialoguePackage(Conversation* apConversation, Actor* apact, Actor* aptarg);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00625D70 XB1.2.1 ? PC1.2 0x00625B00 PC1.1 0x00614890 PC1.0 0x00614A30 XB1.0 ?.
    void DeleteSoundHandle();
    // Advances the conversation.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006267A0 XB1.2.1 0x823BD768 PC1.2 0x00626530 PC1.1 0x00615290 PC1.0 0x00615430 XB1.0 ?.
    void Speak(bool abUseSound);
    // Shares its code with other trivial getters.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00625D30 XB1.2.1 ? PC1.2 F0x00625AB0 PC1.1 F0x00614840 PC1.0 F0x006149E0 XB1.0 ?.
    Actor* GetActorStartedConversation();
    // Shares its code with other trivial getters.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00779480 XB1.2.1 ? PC1.2 F0x00625AC0 PC1.1 F0x00614850 PC1.0 F0x006149F0 XB1.0 ?.
    Actor* GetTargetOfConversation();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00625D40 XB1.2.1 0x823BD718 PC1.2 0x00625AD0 PC1.1 0x00614860 PC1.0 0x00614A00 XB1.0 ?.
    virtual void Copy(TESForm* apCopy);
    // FUNCTION PC1.2.1 0x00625E70 XB1.2.1 ? PC1.2 0x00625C00 PC1.1 0x006151F0 PC1.0 0x00615390 XB1.0 ?.
    virtual ~DialoguePackage();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00625EF0 XB1.2.1 0x823BDE50 PC1.2 0x00625C80 PC1.1 0x006148A0 PC1.0 0x00614A40 XB1.0 ?.
    virtual UInt16 GetSaveSize();                           // 37
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00625FE0 XB1.2.1 0x823BDF40 PC1.2 0x00625D70 PC1.1 0x00614970 PC1.0 0x00614B10 XB1.0 ?.
    virtual void SaveGame();                                // 38
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00626230 XB1.2.1 0x823BE1B8 PC1.2 0x00625FC0 PC1.1 0x00614BC0 PC1.0 0x00614D60 XB1.0 ?.
    virtual void LoadGame();                                // 39
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00626600 XB1.2.1 0x823BE500 PC1.2 0x00626390 PC1.1 0x00614F90 PC1.0 0x00615130 XB1.0 ?.
    virtual void InitLoadGame();                            // 3A

    TESGameSoundHandle* phandle;          // 3C. Name src: OR PDB
    TESTopic* ptopic;                     // 40. Name src: OR PDB
    float flistentimer;                        // 44. Name src: OR PDB
    Actor* pTalkingActor;                     // 48. Name src: OR PDB
    bool bWaitingforLipFile;                        // 4C. Name src: OR PDB
    UInt8 pad4D;                        // 4D. Name src: inferred
    UInt16 pad4E;                       // 4E. Name src: inferred
private:
    Conversation* pConversation;         // 50. Name src: OR PDB
    DialogueItem* pCurrentItem;        // 54. Name src: OR PDB
    DialogueResponse* pCurrentResponse;                        // 58. Name src: OR PDB
    Actor* pActor;               // 5C speaker. Name src: OR PDB
    Actor* pTargetActor;                       // 60 target. Name src: OR PDB
#ifdef VIBLIVION
    bool* pbDeleted;
#endif
};

#endif
