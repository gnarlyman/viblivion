// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiActorManager.h).
#ifndef GAMEBRYO_NIACTORMANAGER_H
#define GAMEBRYO_NIACTORMANAGER_H

#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoneLODController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiKFMTool.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTextKeyMatch.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTObjectList.h"

typedef NiPointer<NiAVObject> NiAVObjectPtr;
typedef NiPointer<NiControllerManager> NiControllerManagerPtr;
typedef NiPointer<NiBoneLODController> NiBoneLODControllerPtr;
typedef NiPointer<NiControllerSequence> NiControllerSequencePtr;
typedef NiPointer<NiInterpController> NiInterpControllerPtr;

// Type location src: FNV PDB.
class NiActorManager : public NiRefObject
{
public:
    typedef unsigned int SequenceID;

    // Deprecated typedef.
    typedef SequenceID EventCode;

    // Type location src: FNV PDB.
    class CallbackObject
    {
    public:
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        virtual void AnimActivated(NiActorManager* pkManager,
            SequenceID eSequenceID, NiTime fCurrentTime, NiTime fEventTime){}
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        virtual void AnimDeactivated(NiActorManager* pkManager,
            SequenceID eSequenceID, NiTime fCurrentTime, NiTime fEventTime){}
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        virtual void TextKeyEvent(NiActorManager* pkManager,
            SequenceID eSequenceID, const char* pcTextKey, NiTime fCurrentTime,
            NiTime fEventTime){}
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        virtual void EndOfSequence(NiActorManager* pkManager,
            SequenceID eSequenceID, NiTime fCurrentTime, NiTime fEventTime){}

        // This object should never be instantiated directly, so constructor
        // is protected.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        CallbackObject(){}
    };

    // Type location src: OR PDB.
    enum EventType
    {
        ANIM_ACTIVATED,
        ANIM_DEACTIVATED,
        TEXT_KEY_EVENT,
        END_OF_SEQUENCE
    };

    // Type location src: OR PDB.
    enum TransitionState
    {
        NO_TRANSITION,
        BLENDING,
        MORPHING,
        CROSSFADING
    };

    // Static constants.
    static const SequenceID ANY_SEQUENCE_ID;
    static const SequenceID INVALID_SEQUENCE_ID;
    static const float INVALID_TIME;

    // Deprecated static constants.
    static const SequenceID ANY_EVENT_CODE;
    static const SequenceID INVALID_EVENT_CODE;

    // Static creation functions.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static NiActorManager* Create(const char* pcKFMFilename,
        bool bCumulativeAnimations = false, bool bLoadFilesFromDisk = true,
        NiStream* pkStream = NULL);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static NiActorManager* Create(NiKFMTool* pkKFMTool,
        const char* pcKFMFilePath, bool bCumulativeAnimations = false,
        bool bLoadFilesFromDisk = true, NiStream* pkStream = NULL);

    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~NiActorManager();

    // Cloning function. Creates a clone of the NiActorManager and all of
    // its contents.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiActorManager* Clone();

    // Reloads the NIF file using the info in the NiKFMTool class.
    // If bLoadNIFFile is false, the NIF root will be loaded directly from
    // pkStream without loading a NIF file. pkStream cannot be NULL if
    // bLoadNIFFile is false.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool ReloadNIFFile(NiStream* pkStream = NULL, bool bLoadNIFFile = true);

    // Changes the NIF root and actor root that are being used for the
    // NiActorManager. This function does the same thing as ReloadNIFFile but
    // does not require the root objects to reside in an NiStream object or
    // to be loaded from disk.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool ChangeNIFRoot(NiAVObject* pkNIFRoot);

    // Loads the specified sequence using the info in the NiKFMTool class.
    // If bLoadKFFile is false, the sequence will be loaded directly from
    // pkStream without loading a KF file. pkStream cannot be NULL if
    // bLoadKFFile is false.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool LoadSequence(SequenceID eSequenceID, bool bLoadKFFile = true,
        NiStream* pkStream = NULL);

    // Changes the NiControllerSequence that is used for the specified
    // SequenceID. This function does the same thing as LoadSequence but does
    // not require the NiControllerSequence object to reside in an NiStream
    // object or to be loaded from disk.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool ChangeSequence(SequenceID eSequenceID,
        NiControllerSequence* pkSequence);

    // Unloads the specified sequence from the actor manager, removing it
    // from the NiControllerManager in the process. If there is no other
    // smart pointer referencing this sequence, it will be deleted.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void UnloadSequence(SequenceID eSequenceID);

    // Update function. Must be called with the current time periodically to
    // update the state machine.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Update(NiTime fTime);

    // Functions for setting/getting the next target animation.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SequenceID GetTargetAnimation() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool SetTargetAnimation(SequenceID eSequenceID);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Reset();

    // Functions for getting the current state of the actor manager.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SequenceID GetCurAnimation() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TransitionState GetTransitionState() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SequenceID GetNextAnimation() const;

    // Functions for setting/getting the callback object.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCallbackObject(CallbackObject* pkCallbackObject);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    CallbackObject* GetCallbackObject() const;

    // Gets the root of the NIF file that was loaded.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiAVObject* GetNIFRoot() const;

    // Gets the actor root (the target of the NiControllerManager).
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiAVObject* GetActorRoot() const;

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiKFMTool* GetKFMTool() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiControllerManager* GetControllerManager() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBoneLODController* GetBoneLODController() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiControllerSequence* GetSequence(SequenceID eSequenceID) const;

    // Gets the accumulation root of the actor, if there is one.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiAVObject* GetAccumRoot() const;

    // Functions for registering and unregistering callback events to occur
    // within some advance notification time.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RegisterCallback(EventType eEventType, SequenceID eSequenceID,
        const char* pcTextKey = NULL);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void UnregisterCallback(EventType eEventType, SequenceID eSequenceID,
        const char* pcTextKey = NULL);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ClearAllRegisteredCallbacks();

    // Gets the time of the next event. If the next time cannot be predicted,
    // INVALID_TIME is returned.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTime GetNextEventTime(EventType eEventType, SequenceID eSequenceID,
        const char* pcTextKey = NULL);

    // Activate a sequence separately from the internal state machine. This
    // is useful for layering animations on top of a base animation that is
    // controlled by the state machine. Callbacks are available for these
    // animations.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool ActivateSequence(SequenceID eSequenceID, int iPriority = 0,
        bool bStartOver = false, float fWeight = 1.0f,
        float fEaseInTime = 0.0f,
        SequenceID eTimeSyncSeqID = NiKFMTool::SYNC_SEQUENCE_ID_NONE);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool DeactivateSequence(SequenceID eSequenceID,
        float fEaseOutTime = 0.0f);

    // Refreshes the NiActorManager's internal pointer to its
    // NiControllerManager. This function is useful if you have
    // programmatically changed the NiControllerManager that the actor manager
    // is using and need the NiActorManager to reflect that change.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RefreshControllerManager();

    // *** begin NDL internal use only ***
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiKFMTool::KFM_RC ChangeSequenceID(SequenceID eOldID, SequenceID eNewID);

    // Type location src: FNV PDB.
    class ChainCompletionInfo : public NiRefObject
    {
    public:
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        ChainCompletionInfo();
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        ~ChainCompletionInfo();

        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetName(const char* pcName);
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetNextName(const char* pcNextName);

        float m_fSeqStart;  // Name src: Gamebryo 1.2.2.6
        float m_fTransStart;  // Name src: Gamebryo 1.2.2.6
        float m_fTransEnd;  // Name src: Gamebryo 1.2.2.6
        float m_fInSeqBeginFrame;  // Name src: Gamebryo 1.2.2.6
        char* m_pcName;  // Name src: Gamebryo 1.2.2.6
        char* m_pcNextName;  // Name src: Gamebryo 1.2.2.6
        NiKFMTool::Transition* m_pkTransition;  // Name src: Gamebryo 1.2.2.6
        unsigned int m_uiSrcID;  // Name src: Gamebryo 1.2.2.6
        unsigned int m_uiDesID;  // Name src: Gamebryo 1.2.2.6
    };
    typedef NiPointer<ChainCompletionInfo> ChainCompletionInfoPtr;

    // Type location src: inferred.
    class CompletionInfo : public NiRefObject
    {
    public:
        float m_fFrameInDestWhenTransitionCompletes;  // Name src: Gamebryo 1.2.2.6
        float m_fTimeToCompleteTransition;  // Name src: Gamebryo 1.2.2.6
        float m_fFrameTransitionOccursInSrc;  // Name src: Gamebryo 1.2.2.6
        float m_fTimeForChainToComplete;  // Name src: Gamebryo 1.2.2.6
        NiKFMTool::Transition::BlendPair* m_pkBlendPair;  // Name src: Gamebryo 1.2.2.6
        NiTSet<ChainCompletionInfoPtr> m_kChainCompletionInfoSet;  // Name src: Gamebryo 1.2.2.6
    };
    typedef NiPointer<CompletionInfo> CompletionInfoPtr;

    CompletionInfoPtr FindTimeForAnimationToCompleteTransition(
        unsigned int uiTransSrcID, unsigned int uiTransDesID,
        NiKFMTool::Transition* pkTransition, float fBeginSQTime,
        float fDesiredTransitionSQTime);
    
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ChainCompletionInfo* FillChainComplete( unsigned int uiSrcID,
        unsigned int uiDesID, float fDuration, 
        float& fSrcBeginFrame, float& fTotalTime);
    // *** end NDL internal use only ***

    // Type location src: FNV PDB.
    class CallbackData : public NiRefObject
    {
    public:
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        CallbackData(EventType eEventType, SequenceID eSequenceID,
            const char* pcTextKey = NULL);
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        ~CallbackData();

        EventType m_eEventType;  // Name src: Gamebryo 1.2.2.6
        SequenceID m_eSequenceID;  // Name src: Gamebryo 1.2.2.6

        // Name src: Gamebryo 1.2.2.6.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        const char* GetTextKey() const;
        // Name src: Gamebryo 1.2.2.6.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetTextKey(const char* pcTextKey);

    protected:
        char* m_pcTextKey;  // Name src: Gamebryo 1.2.2.6
    };
    typedef NiPointer<CallbackData> CallbackDataPtr;

public:
    // Type location src: FNV PDB.
    class TimelineData
    {
    public:
        // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
        // FUNCTION PC1.2.1 0x004010C0 XB1.2.1 ? PC1.2 0x004010C0 PC1.1 0x004010D0 PC1.0 0x00401560 XB1.0 ?.
        ~TimelineData();
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetValues(NiTime fEventTime, EventType eEventType,
            SequenceID eSequenceID, const char* pcTextKey);

        NiTime m_fEventTime;                    // 00. Name src: Gamebryo 1.2.2.6
        EventType m_eEventType;                 // 04. Name src: Gamebryo 1.2.2.6
        SequenceID m_eSequenceID;               // 08. Name src: Gamebryo 1.2.2.6
        NiPointer<NiTextKeyMatch> m_spMatchObject; // 0C. Name src: Gamebryo 2.3.0.1
        const char* m_pcTextKeyMatched;                // 10. Name src: OR PDB
    };

protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiActorManager(NiKFMTool* pkKFMTool, bool bCumulativeAnimations);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool Initialize(NiStream& kStream);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool LoadNIFFile(NiStream& kStream, bool bLoadNIFFile);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void LoadSequences(NiStream& kStream);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool AddSequence(SequenceID eSequenceID, NiStream& kStream,
        bool bLoadKFFile);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiControllerManager* FindControllerManager(NiAVObject* pkObject);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBoneLODController* FindBoneLODController(NiAVObject* pkObject);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTime GetNextAnimActivatedTime(SequenceID eSequenceID);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTime GetNextAnimDeactivatedTime(SequenceID eSequenceID);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTime GetNextTextKeyEventTime(SequenceID eSequenceID,
        const char* pcTextKey);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTime GetNextEndOfSequenceTime(SequenceID eSequenceID);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void BuildTimeline();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void AddTimelineDataObject(EventType eEventType, SequenceID eSequenceID,
        const char* pcTextKey);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RemoveTimelineDataObjects(EventType eEventType,
        SequenceID eSequenceID, const char* pcTextKey);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ProcessCallbacks();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RemoveCallbacksForSequence(SequenceID eSequenceID);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RaiseAnimActivatedEvents();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RaiseAnimDeactivatedEvents();

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiKFMTool::Transition::BlendPair* GetNextBlendPair(
        unsigned int uiTransSrcID, unsigned int uiTransDesID,
        NiKFMTool::Transition* pkTransition, float fFrameTime,
        float& fActualUnboundedFrame);

    NiKFMToolPtr m_spKFMTool;  // Name src: Gamebryo 1.2.2.6
    NiAVObjectPtr m_spNIFRoot;  // Name src: Gamebryo 1.2.2.6
    NiControllerManagerPtr m_spManager;  // Name src: Gamebryo 1.2.2.6

    NiBoneLODControllerPtr m_spBoneLOD;  // Name src: Gamebryo 1.2.2.6
    CallbackObject* m_pkCallbackObject;  // Name src: Gamebryo 1.2.2.6

    SequenceID m_eTargetID;  // Name src: Gamebryo 1.2.2.6
    NiTime m_fTime;  // Name src: Gamebryo 1.2.2.6
    NiTime m_fTimelineRefreshTime;  // Name src: Gamebryo 1.2.2.6
    bool m_bBuildTimeline;  // Name src: Gamebryo 1.2.2.6
    bool m_bStartTransition;  // Name src: Gamebryo 1.2.2.6
    TransitionState m_eTransitionState;  // Name src: Gamebryo 1.2.2.6
    NiTime m_fTransStartTime;  // Name src: Gamebryo 1.2.2.6
    NiTime m_fTransEndTime;  // Name src: Gamebryo 1.2.2.6
    float m_fTransStartFrameTime;  // Name src: Gamebryo 1.2.2.6
    const char* m_pcTargetKey;  // Name src: Gamebryo 1.2.2.6
    SequenceID m_eCurID;  // Name src: Gamebryo 1.2.2.6
    NiControllerSequence* m_pkCurSequence;  // Name src: Gamebryo 1.2.2.6
    SequenceID m_eNextID;  // Name src: Gamebryo 1.2.2.6
    NiControllerSequence* m_pkNextSequence;  // Name src: Gamebryo 1.2.2.6
    bool m_bChainActive;  // Name src: Gamebryo 1.2.2.6
    NiTime m_fNextChainTime;  // Name src: Gamebryo 1.2.2.6
    NiTPointerList<unsigned int> m_kChainIDs;  // Name src: Gamebryo 1.2.2.6
    NiTPointerList<float> m_kChainDurations;  // Name src: Gamebryo 1.2.2.6

    bool m_bCumulativeAnimations;  // Name src: Gamebryo 1.2.2.6

    NiTPointerMap<SequenceID, NiControllerSequence*> m_kSequenceMap;  // Name src: Gamebryo 1.2.2.6

    NiTArray<CallbackDataPtr> m_kCallbacks;  // Name src: Gamebryo 1.2.2.6
    NiTObjectList<TimelineData> m_kTimeline;  // Name src: Gamebryo 1.2.2.6

    NiTSet<SequenceID> m_kExtraSequences;  // Name src: Gamebryo 1.2.2.6

public:
    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SequenceID FindSequenceID(const char* pcName) const;
};

typedef NiPointer<NiActorManager> NiActorManagerPtr;

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiActorManager.inl"

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiActorManager::SequenceID NiActorManager::FindSequenceID(
    const char* pcName) const
{
    // pcName must be non-null
    assert(pcName);

    NiTMapIterator kItr = m_kSequenceMap.GetFirstPos();
    while (kItr)
    {
        SequenceID eID;
        NiControllerSequence* pkCSeq;
        m_kSequenceMap.GetNext(kItr, eID, pkCSeq);
        if (pkCSeq->GetName() && !strcmp(pcName, pkCSeq->GetName()))
        {
            // found the first one, return it
            return eID;
        }
    }

    // didn't find any with that name
    return INVALID_SEQUENCE_ID;
}

#endif  // #ifndef NIACTORMANAGER_H
