// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/IOManager.h).
#ifndef TESSHARED_IOMANAGER_H
#define TESSHARED_IOMANAGER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "TESShared/BSTCaseInsensitiveStringMap.h"
#include "BSShared/BSTPersistentList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/TESForm.h"
#include "TESShared/BSTaskManager.h"
#include "Types.h"

// Enum src: OR PDB
// Type location src: inferred.
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_HIGHEST = 0,
    IO_TASK_PRIORITY_LOWEST = 5,
};

template <class T0> class BSTask;
template <class T0> class BSTaskManager;

// Type location src: OR PDB.
// CLASS IOManager. Name src: EXE
class IOManager : public BSTaskManager<__int64 >
{
    friend class QueuedDistantLOD;
    friend class QueuedReference;
    friend class TESSaveLoadGame;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004341D0 XB1.2.1 0x8214A0C8 PC1.2 0x004340D0 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void CancelAllTasks();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004320A0 XB1.2.1 0x82149AF8 PC1.2 0x00431DA0 PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool AddTask(BSTask<__int64 >* apTask);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00434520 XB1.2.1 0x8214C130 PC1.2 0x00434420 PC1.1 - PC1.0 - XB1.0 ?.
    virtual UInt32 GetBucketForKey(__int64 aiKey);
    // FUNCTION PC1.2.1 0x00434550 XB1.2.1 0x82149898 PC1.2 0x00434450 PC1.1 - PC1.0 - XB1.0 ?.
    virtual ~IOManager();
    // FUNCTION PC1.2.1 0x00434480 XB1.2.1 0x821496C8 PC1.2 0x00434380 PC1.1 - PC1.0 - XB1.0 ?.
    IOManager();

    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00432820 XB1.2.1 ? PC1.2 0x004324B0 PC1.1 - PC1.0 - XB1.0 ?.
    bool RequeueTask(IOTask* apTask, IO_TASK_PRIORITY aeNewPriority);
    // Runs queued task post-processing until the frame budget is spent.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00433590 XB1.2.1 0x82149918 PC1.2 0x00433370 PC1.1 - PC1.0 - XB1.0 ?.
    void UpdateQueue();
#ifdef VIBLIVION
    bool HasPostProcessWork() const;
#endif
    // Moves the queued tasks of the priorities from the new one up to a limit to the new priority.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00433A40 XB1.2.1 0x82149E98 PC1.2 0x00433820 PC1.1 - PC1.0 - XB1.0 ?.
    void RequeuePrioritiesToNewPriority(IO_TASK_PRIORITY aeOldPriority, IO_TASK_PRIORITY aeNewPriority);

    // Raises the IO priority and runs the queue until every task up to it is done, showing the progress on
    // the loading screen.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00434020 XB1.2.1 0x82149BC8 PC1.2 0x00433F20 PC1.1 - PC1.0 - XB1.0 -.
    void LoadQueuedPriority(IO_TASK_PRIORITY aePriority);
    // Pauses the IO and background clone threads. Name src: FNV PDB
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00432860 XB1.2.1 0x82149FD8 PC1.2 0x004324F0 PC1.1 - PC1.0 - XB1.0 ?.
    void Pause();
    // Resumes the IO and background clone threads. Name src: FNV PDB
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00432890 XB1.2.1 0x8214A050 PC1.2 0x00432520 PC1.1 - PC1.0 - XB1.0 ?.
    void Resume();

    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void AddPostProcessTask(IOTask* apTask);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetPostProcessingCount();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void LoadAllQueuedPriorities() { LoadQueuedPriority(IO_TASK_PRIORITY_COUNT); }
    // Pauses the IO threads unless called from the IO manager thread; returns whether it paused.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 0x82159928 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool PauseIfNotInIOManagerThread()
    {
        if (GetCurrentThreadId() != iIOManagerThreadID)
        {
            Pause();
            return true;
        }
        return false;
    }

private:
    UInt32 iIOManagerThreadID;          // 30. Name src: OR PDB
    LockFreeQueue<NiPointer<IOTask> >* pPostProcessQueue; // 34. Name src: OR PDB
    IO_TASK_PRIORITY eLoadingQueuedPriority;      // 38 IO_TASK_PRIORITY. Name src: OR PDB
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsLoadingQueuedPriority() const { return eLoadingQueuedPriority ? true : false; }
};

// Type location src: OR PDB.
// CLASS IOTask. Name src: EXE
class IOTask : public BSTask<__int64 >
{
protected:
    // GLOBAL PC1.2.1 0x00B33A14 XB1.2.1 ? PC1.2 0x00B33A14 PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
    static volatile LONG iStaticCounter;
    // GLOBAL PC1.2.1 0x00B33A18 XB1.2.1 ? PC1.2 0x00B33A18 PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
    static volatile LONG iStaticOffset;
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    IOTask() {}
    // FUNCTION PC1.2.1 F0x00439000 XB1.2.1 ? PC1.2 F0x00438E80 PC1.1 F0x00432680 PC1.0 F0x00432730 XB1.0 ?.
    IOTask(IO_TASK_PRIORITY aePriority) throw();
    // BSTask<__int64>::~BSTask inlined.
    // FUNCTION PC1.2.1 0x00436670 XB1.2.1 ? PC1.2 0x00436400 PC1.1 - PC1.0 - XB1.0 ?.
    ~IOTask() {}
    // Packs the key fields.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00436560 XB1.2.1 ? PC1.2 0x004362F0 PC1.1 - PC1.0 - XB1.0 ?.
    void SetKey(char acFileIndex, UInt32 aiOffset, UInt8 acPriority, UInt16 asCounter);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void PostProcess(void) // 05
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004365F0 XB1.2.1 0x82159F88 PC1.2 0x00436380 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void GenerateKey();                 // 06
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004365D0 XB1.2.1 0x82159A80 PC1.2 0x00436360 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void Requeue(IO_TASK_PRIORITY aeNewPriority);    // 07 IO_TASK_PRIORITY

    // Priority byte of the task key.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt8 GetPriority() { return (UInt8)(Key >> 16); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    IO_TASK_PRIORITY GetIOTaskPriority();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetIOTaskPriority(IO_TASK_PRIORITY aePriority) { SetPriority((UInt8)aePriority); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetNextCounter();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetNextOffset();
    // Bumps the counter field of the key to a fresh value.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void IncrementCounter();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void AddToPostProcessQueue();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static UInt8 GetFileIndexFromKey(__int64& arKey) { return (UInt8)(arKey >> 56); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static UInt32 GetOffsetFromKey(__int64& arKey) { return (UInt32)(arKey >> 24); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static UInt8 GetPriorityFromKey(__int64& arKey) { return (UInt8)(arKey >> 16); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPriority(UInt8 aePriority)
    {
        __int64 iKey = Key;
        Key = (iKey & 0xFFFFFFFFFF00FFFFi64) + (__int64)(SInt32)aePriority * 0x10000;
    }
};

extern IOManager* pIOManager;

// Task key counters.

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt16 IOTask::GetNextCounter() { return (UInt16)InterlockedIncrement(&IOTask::iStaticCounter); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 IOTask::GetNextOffset() { return InterlockedIncrement(&IOTask::iStaticOffset); }
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void IOManager::AddPostProcessTask(IOTask* apTask) { pPostProcessQueue->Push(NiPointer<IOTask>(apTask)); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 IOManager::GetPostProcessingCount() { return pPostProcessQueue->GetCount(); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void IOTask::AddToPostProcessQueue() { pIOManager->AddPostProcessTask(this); }

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004365D0 XB1.2.1 0x82159A80 PC1.2 0x00436360 PC1.1 - PC1.0 - XB1.0 ?.
inline void IOTask::Requeue(IO_TASK_PRIORITY aeNewPriority)
{
    ((IOManager*)pIOManager)->RequeueTask(this, aeNewPriority);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00434520 XB1.2.1 0x8214C130 PC1.2 0x00434420 PC1.1 - PC1.0 - XB1.0 ?.
inline UInt32 IOManager::GetBucketForKey(__int64 aiKey)
{
    return (UInt8)(aiKey >> 16) * 3 + (UInt8)(aiKey >> 56);
}

class ThreadSpecificInterfaceManager;
// Name src: inferred.
// FUNCTION PC1.2.1 0x00433110 XB1.2.1 0x8214C068 PC1.2 0x00432EF0 PC1.1 - PC1.0 - XB1.0 ?.
void __fastcall TaskMap_DestroyInterfaces(ThreadSpecificInterfaceManager* apManager);

#endif
