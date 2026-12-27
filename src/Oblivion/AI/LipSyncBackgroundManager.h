// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/LipSyncBackgroundManager.h).
#ifndef OBLIVION_LIPSYNCBACKGROUNDMANAGER_H
#define OBLIVION_LIPSYNCBACKGROUNDMANAGER_H

#include "TESShared/ModelLoader.h"
#include "TESShared/ThreadSafeStructures.h"
#include "Types.h"

class LipSynchAnim;
// CLASS LipTask. Name src: EXE
class Actor;

class LipSyncBackgroundManager;

#if OBLIVION_VERSION < OBLIVION_1_2_0214
#include "TESShared/BSString.h"
#include "TESShared/TESTerrainLODQuad.h"

// CLASS LipTask. Name src: EXE
// 1.0/1.1 LipTask: the old background task base (0x14 bytes), the voice file name at 14, the actor at 1C,
// the loaded animation at 20 and a completion callback at 24.
// Type location src: OR PDB.
class LipTask : public BackgroundTask
{
public:
    // Name & args src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0062FAC0 PC1.0 0x0062FD00 XB1.0 ?.
    LipTask(Actor* apActor, const char* apFileName, void (*apCallback)(LipSynchAnim* apAnim));
    // Loads the lip file.
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00642970 XB1.2.1 0x823E4C70 PC1.2 0x00642830 PC1.1 0x0062FA00 PC1.0 0x0062FC30 XB1.0 ?.
    virtual void Run();
    // Hands the lip data to the actor. 1.0 vtable slot 02 (the base's Finish).
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006429E0 XB1.2.1 0x823E4CE0 PC1.2 0x006428A0 PC1.1 0x0062F9A0 PC1.0 0x0062FBD0 XB1.0 ?.
    void Finish();

protected:
    BSStringT<char> kFileName;      // 14. Name src: inferred
    Actor* pActor;                  // 1C. Name src: OR PDB
    LipSynchAnim* pLipSynicAnim;    // 20. Name src: OR PDB
    void (*pCallback)(LipSynchAnim* apAnim); // 24 called with the animation after Finish. Name src: inferred
    friend class LipSyncBackgroundManager;
};
#else
// Type location src: OR PDB.
// CLASS LipTask. Name src: EXE
class LipTask : public QueuedFileEntry
{
public:
    // FUNCTION PC1.2.1 0x006428F0 XB1.2.1 ? PC1.2 0x006427B0 PC1.1 - PC1.0 - XB1.0 -.
    LipTask(LipSyncBackgroundManager* apOwner, Actor* apActor, const char* apFileName);
#ifdef VIBLIVION
    virtual ~LipTask();
    virtual void PostProcess();
#endif
    // Loads the lip file.
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00642970 XB1.2.1 0x823E4C70 PC1.2 0x00642830 PC1.1 0x0062FA00 PC1.0 0x0062FC30 XB1.0 ?.
    virtual void Run();
    // Hands the lip data to the actor.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006429E0 XB1.2.1 0x823E4CE0 PC1.2 0x006428A0 PC1.1 0x0062F9A0 PC1.0 0x0062FBD0 XB1.0 ?.
    virtual void Finish();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00642A40 XB1.2.1 0x823E4D88 PC1.2 0x00642900 PC1.1 - PC1.0 - XB1.0 -.
    virtual void Cancel(bool abFinished);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00642990 XB1.2.1 0x823E4DE8 PC1.2 0x00642850 PC1.1 - PC1.0 - XB1.0 -.
    virtual bool GetDescription(char* apDescription);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006429B0 XB1.2.1 ? PC1.2 0x00642870 PC1.1 - PC1.0 - XB1.0 -.
    virtual UInt8 GetFileIndex();

protected:
    Actor* pActor;                  // 28. Name src: OR PDB
    LipSynchAnim* pLipSynicAnim;                 // 2C. Name src: OR PDB
    LipSyncBackgroundManager* pOwner;           // 30. Name src: OR PDB
public:
    UInt32 pad34;                   // 34. Name src: inferred
};
#endif

// Map of the lip tasks queued for each actor.
// Type location src: OR PDB.
// CLASS LipSyncBackgroundManager. Name src: OR PDB
class LipSyncBackgroundManager
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1 keep the queued tasks in a plain list.
public:
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0062FB60 PC1.0 0x0062FDA0 XB1.0 ?.
    void BuildLipSynicFile(Actor* apActor, const char* apFilename, LipSynchAnim* apLipAnim);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x0062FA70 PC1.0 F0x0062FCB0 XB1.0 ?.
    void CancelLipFile(Actor* apActor);
    // Deletes the finished tasks at the head of the list.
    // Declared so the pre-1.2 callers compile; not linked
    void DeleteFinishedTasks();
    // Deletes every queued task.
    // Name src: inferred.
    // FOLDED: byte-identical to SkyTextureManager::~SkyTextureManager and shares PC1.0 0x0062FC50 (ICF).
    ~LipSyncBackgroundManager();

    BSSimpleList<LipTask*> TaskList; // 00. Name src: inferred
#else
public:
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
    LipSyncBackgroundManager() : LipMap(2, 0x25, 0xC) {}
    // Drops the queued task of an actor.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
    void RemoveTask(Actor* apActor);
    // Cancels every queued lip task.
    // FUNCTION PC1.2.1 0x00643230 XB1.2.1 0x823E4DF8 PC1.2 0x00642E40 PC1.1 - PC1.0 - XB1.0 -.
    ~LipSyncBackgroundManager();
    // Queues the lip task of an actor. Name src: OR PDB
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00642A70 XB1.2.1 0x823E4EE8 PC1.2 0x00642930 PC1.1 - PC1.0 - XB1.0 -.
    void BuildLipSynicFile(Actor* apActor, const char* apFilename);
    // Cancels the lip task of an actor. Name src: OR PDB
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00642B40 XB1.2.1 0x823E5038 PC1.2 0x00642B20 PC1.1 0x0062FA70 PC1.0 0x0062FCB0 XB1.0 -.
    void CancelLipFile(Actor* apActor);
#ifdef VIBLIVION
    void CancelAllLipFiles();
#endif

private:
    friend class LipTask;
    LockFreeMap<Actor*, NiPointer<LipTask> > LipMap; // 00. Name src: OR PDB
#endif
};

#endif
