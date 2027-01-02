// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/ModelLoader.h).

#ifndef GAME_MODELLOADER_H
#define GAME_MODELLOADER_H

#include "OblivionVersion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "TESShared/BSTaskManager.h"
#include "TESShared/FaceGen/BSFaceGenNiNode.h"
#include "TESShared/IOManager.h"
#include "TESShared/TESModelList.h"
#include "TESShared/TESObject.h"
#include "Types.h"
#if OBLIVION_VERSION < OBLIVION_1_2_0214
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "TESShared/BSTCaseInsensitiveStringMap.h"
#endif

class Model;
class TESNPC;
class QueuedFile;
class TESModel;
template <class T> class BSSimpleList;

// Background loader of models ("ModelLoader" in xOBSE). Only the members used so
// far are declared.
class TESObjectREFR;
class TESObjectCELL;

// Type location src: OR PDB.
// CLASS ModelLoader. Name src: OR PDB
class ModelLoader
{
    friend class IOManager;
    friend class QueuedKF;
    friend class QueuedReference;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    friend class TESBoundObject; // 1.0/1.1 Clone3D takes pLock directly (PDBs record no friends)
#endif
public:
    // Draws the queued IO, reference and task counts as debug text. Name src: OR PDB
    void DisplayBackgroundLoadDebugText(SInt32 aiFontHeight, SInt32* aiLeftHeight, SInt32* aiRightHeight, bool abShowList);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00434850 XB1.2.1 ? PC1.2 0x00434750 PC1.1 0x00432880 PC1.0 0x00432930 XB1.0 ?.
    BSSimpleList<const char*>* BuildFileList(const char* apSearchName, const char* apBaseFilename,
        BSSimpleList<const char*>* apFileList);
    // Name src: OR PDB
    void QueueAttachDistant3DTask(class AttachDistant3DTask* apTask);
    // Replaces blend collision objects on the three spine bones.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00438730 XB1.2.1 0x82155858 PC1.2 0x004384D0 PC1.1 0x00433ED0 PC1.0 0x00433FA0 XB1.0 ?.
    void ReplaceCollisionObjects(NiAVObject* apSkeleton);
    // Called after a save is loaded.
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // Also frees unreferenced idle animations (groups 0x16-0x1A) when asked.
    // Name & locals src: OR PDB. Args src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00434DF0 PC1.0 0x00434F90 XB1.0 ?.
    void ClearUnusedModels(bool abClearIdles = false);
#else
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0043BEB0 XB1.2.1 0x821556A0 PC1.2 0x0043BDB0 PC1.1 - PC1.0 - XB1.0 -.
    void ClearUnusedModels();
#endif
    // Queues a model for loading.
    // Queues a task to run when a model is loaded.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00438670 XB1.2.1 ? PC1.2 0x00438410 PC1.1 - PC1.0 - XB1.0 ?.
    void QueueTreeBillboard(const char* apFilename, struct TREE_BILLBOARD_DATA* apBillboardData);
    // Queues a model instance placement.
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1 take no texture list.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00438B60 PC1.0 0x00438BE0 XB1.0 ?.
    void QueueDistantLOD(const char* apFilename, struct DISTANT_3D_LOC_DATA* apDistantData);
#else
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004385B0 XB1.2.1 0x82155310 PC1.2 0x00438350 PC1.1 - PC1.0 - XB1.0 -.
    void QueueDistantLOD(const char* apFilename, struct DISTANT_3D_LOC_DATA* apDistantData, class TESTextureList* apTextureList);
#endif
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0043B0D0 XB1.2.1 0x82152550 PC1.2 0x0043AFD0 PC1.1 - PC1.0 - XB1.0 ?.
    bool QueueTexture(const char* apTextureFileName, IO_TASK_PRIORITY aePriority, QueuedFile* apParent);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821526F8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool QueueTexture(BSFileEntry* apEntry, IO_TASK_PRIORITY aePriority, QueuedFile* apParent);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1 release takes only the path. Declared so the pre-1.2 callers compile; not linked.
    // Name src: inferred
    bool ReleaseModel(const char* apModelFileName);
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ReleaseModel(const char* apModelFileName, bool abDeleteIfUnreferenced, UInt32 aiNumDecrements)
    {
        if (abDeleteIfUnreferenced)
            ReleaseModel(apModelFileName);
        else
            DecRefModel(apModelFileName);
    }
#else
    void ReleaseModel(const char* apModelFileName, bool abDeleteIfUnreferenced, UInt32 aiNumDecrements);
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ReleaseFile(const char* apFileName) { ReleaseModel(apFileName, true, 1); }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1 release takes only the path. Declared so the pre-1.2 callers compile; not linked. Name src: inferred
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00434CC0 PC1.0 0x00434E60 XB1.0 ?.
    bool ReleaseKF(const char* apKFFileName);
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ReleaseKF(const char* apKFFileName, bool abDeleteIfUnreferenced)
    {
        if (abDeleteIfUnreferenced)
            ReleaseKF(apKFFileName);
        else
            DecRefKF(apKFFileName);
    }
    // Drops one reference of a loaded model / KF without deleting it.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004337C0 PC1.0 0x00433890 XB1.0 ?.
    bool DecRefModel(const char* apModelFileName);
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00433800 PC1.0 0x004338D0 XB1.0 ?.
    bool DecRefKF(const char* apKFFileName);
    // Releases asCount references of a model under the loader lock, deleting it when
    // unreferenced. Name src: inferred
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004352C0 PC1.0 0x00434DD0 XB1.0 ?.
    bool ReleaseModelCount(const char* apModelFileName, SInt16 asCount);
#else
    // Releases a reference on a loaded animation, deleting it when abDelete is set.
    void ReleaseKF(const char* apKFFileName, bool abDeleteIfUnreferenced);
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ReleaseKFFile(const char* apKFFileName);
    // Removes the queued task of an idle from the IO manager.
    void CancelAnimIdle(AnimIdle* apAnimIdle);
private:
    // Deletes a model that is no longer referenced.
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 || OBLIVION_VERSION < OBLIVION_1_1_425
    void TryAndRemoveModel(Model* apModel, const char* apPath);
#else
    bool TryAndRemoveModel(Model* apModel, const char* apPath);
#endif
public:
    // Returns the loaded model of a path.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00434820 XB1.2.1 0x82155018 PC1.2 0x00434720 PC1.1 0x00433CA0 PC1.0 0x00433D70 XB1.0 ?.
    Model* FindModel(const char* apFilename);
    // Registers a loaded model under a path.
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    bool AddModel(const char* apModelFileName, Model* apModel);
#ifdef VIBLIVION
    bool AcquireModel(const char* apFilename, NiPointer<Model>& arOutModel, bool abAddRefCount);
    NiPointer<NiAVObject> AcquireModel3D(const char* apFilename);
    bool AddOrAcquireScaledModel(const char* apScaledFilename, NiNode* apScaledPrototype, NiPointer<NiAVObject>& arOut3D);
    bool ReleaseModelAndCheckRemoved(const char* apModelFileName, bool abDeleteIfUnreferenced, UInt32 aiNumDecrements);
    static void LockClonedNodes();
    static void UnlockClonedNodes();
#endif
#else
    void AddModel(const char* apModelFileName, Model* apModel);
#endif
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00435830 XB1.2.1 0x82155078 PC1.2 0x00435700 PC1.1 0x00433AF0 PC1.0 0x00433BC0 XB1.0 ?.
    BSSimpleList<const char*>* BuildKFFileList(const char* apBaseFilename, bool abUnused);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // Runs the queue until every queued file up to a priority is finished.
    // Name & args src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00438020 PC1.0 0x004380B0 XB1.0 ?.
    void LoadQueuedPriority(UInt8 aucPriority, bool abWait);
#endif
    // Loads a model and returns its root node.
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1 take an optional open stream; without one the model is loaded through the background loader.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004370A0 PC1.0 0x00437130 XB1.0 ?.
    NiNode* LoadFile(const char* apFilename, bool abMarker, NiBSLODNode::ENUM_LOD_MULT aeLODFadeMult, bool abPrepareObject, class BSStream* apStream = 0);
#else
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00439EB0 XB1.2.1 0x82154E38 PC1.2 0x00439D30 PC1.1 - PC1.0 - XB1.0 -.
    NiNode* LoadFile(const char* apFilename, bool abMarker, NiBSLODNode::ENUM_LOD_MULT aeLODFadeMult, bool abPrepareObject);
#endif
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    struct QUEUED_FILE;
    // 1.0/1.1 model precache queue: queues a model file entry by priority and returns it. 1.2 uses QueueModel.
    // Name & args src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004385D0 PC1.0 0x00438650 XB1.0 ?.
    QUEUED_FILE* PrecacheModel(const char* apModelFileName, bool abPrepareObject, UInt8 aucPriority);
    // 1.0/1.1 precache that also adds a reference to the loaded model.
    // Name & args src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004386C0 PC1.0 0x00438740 XB1.0 ?.
    void PrecacheModelFlagged(const char* apModelFileName, bool abPrepareObject, UInt8 aucPriority);
    // 1.0/1.1 queue pump: guarded by a re-entry flag, sleeps the loader budget, retires the finished loads
    // and runs the queue processor. Name src: inferred
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00437F60 PC1.0 0x00437FF0 XB1.0 ?.
    void PumpQueue();
    // 1.0/1.1 flag: pump the queue right after a distant LOD is queued. Name src: inferred
    static bool bPumpAfterDistantLOD;
#endif
    // Whether a reference has a queued model load.
    bool IsReferenceQueued(TESObjectREFR* ref);
    // Creates and queues the head load of an NPC.
    // Name src: OR PDB. Args & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x0043BA30 XB1.2.1 0x82153930 PC1.2 0x0043B930 PC1.1 - PC1.0 - XB1.0 ?.
    NiPointer<class QueuedHead> QueueHead(TESNPC* apNPC, IO_TASK_PRIORITY aePriority, QueuedFile* apParent);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0043B420 XB1.2.1 0x82152B08 PC1.2 0x0043B320 PC1.1 - PC1.0 - XB1.0 ?.
    NiPointer<class QueuedModel> QueueModel(const char* apModelFileName, IO_TASK_PRIORITY aePriority, QueuedFile* apParent,
        NiBSLODNode::ENUM_LOD_MULT aeLODFadeMult, bool abConvertToFadeNode, bool abPrepareAfterLoad, bool abAddRefCount);
    // Queues every model of a list, optionally under a path prefix.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0043BC20 XB1.2.1 0x821549A8 PC1.2 0x0043BB20 PC1.1 - PC1.0 - XB1.0 ?.
    void QueueModelList(BSSimpleList<const char*>* apModelList, TESTextureListArray* apTextureListArray,
        IO_TASK_PRIORITY aePriority, QueuedFile* apParent, const char* apBasePath);
    // Queues the load of a model file with a texture list.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0043B5E0 XB1.2.1 0x82152D08 PC1.2 0x0043B4E0 PC1.1 - PC1.0 - XB1.0 ?.
    NiPointer<class QueuedModel> QueueModel(const char* apModelFileName, TESTextureList* apTextureList, IO_TASK_PRIORITY aePriority,
        QueuedFile* apParent, NiBSLODNode::ENUM_LOD_MULT aeLODFadeMult, bool abConvertToFadeNode, bool abPrepareAfterLoad, bool abAddRefCount);
    // Queues a model load with the given fade settings.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0043B280 XB1.2.1 0x821528F8 PC1.2 0x0043B180 PC1.1 - PC1.0 - XB1.0 ?.
    NiPointer<class QueuedModel> QueueModel(TESModel* apModel, IO_TASK_PRIORITY aePriority, QueuedFile* apParent,
        NiBSLODNode::ENUM_LOD_MULT aeLODFadeMult, UInt8 abConvertToFadeNode, bool abPrepareAfterLoad, bool abAddRefCount);
    // Model path of a bound object, or of the reference's override.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00435580 XB1.2.1 0x82154C60 PC1.2 0x00435450 PC1.1 - PC1.0 - XB1.0 -.
    TESModel* GetModelForBoundObject(class TESBoundObject* apBoundObject, TESObjectREFR* apQueuedForRef);
    // Creates and queues the helmet load of a biped.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0043BAF0 XB1.2.1 0x82153A68 PC1.2 0x0043B9F0 PC1.1 - PC1.0 - XB1.0 -.
    NiPointer<class QueuedHelmet> QueueHelmet(class BipedAnim* apBipedAnim, IO_TASK_PRIORITY aePriority, QueuedFile* apParent);
#ifdef VIBLIVION
    void CancelHelmet(TESObjectREFR* apRef, class BipedAnim* apBipedAnim = 0);
#endif
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0043B990 XB1.2.1 0x82153768 PC1.2 0x0043B890 PC1.1 - PC1.0 - XB1.0 ?.
    NiPointer<class QueuedModel> QueueBoundObject(class TESBoundObject* apBoundObject, IO_TASK_PRIORITY aePriority,
        QueuedFile* apParent, TESObjectREFR* apQueuedForRef);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1 take the priority as a byte.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00439960 PC1.0 0x004399E0 XB1.0 ?.
    void QueueReference(TESObjectREFR* apRef, UInt8 aePriority);
#else
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00438060 XB1.2.1 0x821531B0 PC1.2 0x00437E00 PC1.1 - PC1.0 - XB1.0 -.
    void QueueReference(TESObjectREFR* apRef, IO_TASK_PRIORITY aePriority);
#endif
    // Cancels every queued reference, idle and helmet load.
    // Name src: OR PDB.
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // Drops the queued files and can also free the unreferenced models.
    // Name src: OR PDB. Args src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00435A20 PC1.0 0x00435A20 XB1.0 ?.
    void CancelAllFiles(bool abClearUnused = false);
#else
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0043E0F0 XB1.2.1 0x82155440 PC1.2 0x0043E230 PC1.1 - PC1.0 - XB1.0 -.
    void CancelAllFiles();
#endif
    void UpdateQueuedReferencePriorities();
    // Hands a finished reference to the main-thread attach list.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0043C530 XB1.2.1 ? PC1.2 0x0043C520 PC1.1 - PC1.0 - XB1.0 -.
    void AddBackgroundCloneReference(QueuedReference* apQueuedReference);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0043B780 XB1.2.1 0x82152EE0 PC1.2 0x0043B680 PC1.1 - PC1.0 - XB1.0 ?.
    NiPointer<class QueuedModel> QueueTreeModel(TESObjectREFR* apRef, class TESObjectTREE* apTree, IO_TASK_PRIORITY aePriority,
        QueuedFile* apParent, NiBSLODNode::ENUM_LOD_MULT aeLODFadeMult);
    // Queues the load of a KF file, or hands a loaded one to its parent.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0043B840 XB1.2.1 0x82152FE8 PC1.2 0x0043B740 PC1.1 - PC1.0 - XB1.0 ?.
    bool QueueKF(const char* apPath, IO_TASK_PRIORITY aePriority, QueuedFile* apParent);
    // Queues the animations of a list of KF paths.
    // Queues the attachments of a creature.
    // Queues a list of KF files.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0043BDA0 XB1.2.1 0x82154B58 PC1.2 0x0043BCA0 PC1.1 - PC1.0 - XB1.0 ?.
    void QueueKFList(BSSimpleList<const char*>* apKFList, IO_TASK_PRIORITY aePriority, QueuedFile* apParent, const char* apBasePath);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0043D000 XB1.2.1 0x821544F0 PC1.2 0x0043D1C0 PC1.1 - PC1.0 - XB1.0 ?.
    void QueueAnimations(TESModel* apModel, IO_TASK_PRIORITY aePriority, QueuedFile* apParent, TESObjectREFR* apQueuedForRef,
        bool abCreature, bool abForceAnimationLoad);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0043CDE0 XB1.2.1 0x82154290 PC1.2 0x0043CFA0 PC1.1 - PC1.0 - XB1.0 ?.
    void QueueCreatureParts(TESModel* apModel, IO_TASK_PRIORITY aePriority, QueuedFile* apParent, TESObjectREFR* apQueuedForRef);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0043D3F0 XB1.2.1 0x82155B38 PC1.2 0x0043D5B0 PC1.1 - PC1.0 - XB1.0 -.
    void UpdateAttachDistant3DQueue();
    // Name src: inferred.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    void DoNothing();
    // Whether a cell still has queued loads.
    bool IsFileQueuedForCell(TESObjectCELL* apCell);
    void CancelReferencesForCell(TESObjectCELL* apCell);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1 take two more arguments; callers pass 0, 0. Declared so the pre-1.2 callers compile; not linked. Name
    // src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00436280 PC1.0 0x00436280 XB1.0 ?.
    void CancelReference(TESObjectREFR* apRef, bool abForce = false, UInt32 auiFlags = 0);
#else
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00439DC0 XB1.2.1 0x82153F50 PC1.2 0x00439C40 PC1.1 - PC1.0 - XB1.0 -.
    void CancelReference(TESObjectREFR* apRef);
#endif
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00434710 XB1.2.1 0x82154148 PC1.2 0x00434610 PC1.1 - PC1.0 - XB1.0 ?.
    void StandardizeModelPath(const char* apFileName, char* apStandardizedFileName);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1 take the priority as a byte.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004392E0 PC1.0 0x00439360 XB1.0 ?.
    class KFModel* QueueAnimIdle(const char* apFilename, class AnimIdle* apAnimIdle, UInt8 aePriority,
        TESObjectREFR* apQueuedForRef);
#else
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004383B0 XB1.2.1 0x82153C18 PC1.2 0x00438150 PC1.1 - PC1.0 - XB1.0 -.
    class KFModel* QueueAnimIdle(const char* apFilename, class AnimIdle* apAnimIdle, IO_TASK_PRIORITY aePriority,
        TESObjectREFR* apQueuedForRef);
#endif
    // Returns a referenced KF model, loading it synchronously if needed.
    class KFModel* LoadKF(const char* apFilename);
    // Adds a loaded KF to the map; returns the model already there when another thread won the race.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
    bool AddKF(const char* apKFFileName, class KFModel* apKFModel);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1 take the priority as a byte.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00439490 PC1.0 0x00439510 XB1.0 ?.
    void QueueMagicItem(class MagicItem* apMagicItem, class EffectSetting* apAVEffectSetting, UInt8 aucPriority);
#else
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00438300 XB1.2.1 0x82153848 PC1.2 0x004380A0 PC1.1 - PC1.0 - XB1.0 -.
    void QueueMagicItem(class MagicItem* apMagicItem, class EffectSetting* apAVEffectSetting, IO_TASK_PRIORITY aePriority);
#endif
    // Looks up a loaded KF model.
    class KFModel* FindKFModel(char* apFilename);
    // Looks up the loaded KF model of an object whose path is at +8.
    class KFModel* FindKFModel(class NiControllerSequence* apSequence);
    // Loads the flame models of FlameNode children.
    // Attaches the loaded model of a reference.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0043A8F0 XB1.2.1 ? PC1.2 0x0043A940 PC1.1 - PC1.0 - XB1.0 ?.
    void LoadFlameNodes(TESObjectREFR* apRef, NiNode* apNode);
    ModelLoader();
    ~ModelLoader();

#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1 layout: NiTMap-based maps and pointer lists, no lock-free maps.
public:
    // 1.0/1.1 queued file record (element of kQueuedFiles). Name src: EXE
    // Type location src: inferred.
    struct QUEUED_FILE
    {
        // Name src: inferred.
        // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00432B40 PC1.0 0x00432BD0 XB1.0 ?.
        QUEUED_FILE();
        // Name src: inferred.
        // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00432BA0 PC1.0 0x00432C30 XB1.0 ?.
        ~QUEUED_FILE();

        bool bKF;                        // 00. Name src: inferred
        TESObjectREFR* pRef;                // 04. Name src: inferred
        TESObjectREFR* pOwnerRef;           // 08. Name src: inferred
        bool bIgnoreMarker;                        // 0C. Name src: inferred
        class AnimIdle* pAnimIdle;          // 10 (KF entries). Name src: inferred
        class MagicItem* pMagicItem;        // 14 (FinishedLoading once the model is attached). Name src: inferred
        struct DISTANT_3D_LOC_DATA* pDistantData; // 18 (distant LOD entries). Name src: inferred
        char acFileName[0x100];             // 1C. Name src: inferred
        UInt8 ucPriority;                   // 11C (init 0xFF). Name src: inferred
        void* pLODList;                      // 120 (heap buffer freed with the entry). Name src: inferred
        float fQueuedTime;                      // 124 (printed by the debug text as %.0f). Name src: inferred
        UInt32 uiLODFadeMult;                    // 128. Name src: inferred
        bool bIncRef;                       // 12C. Name src: inferred
        bool bPrepareObject;                       // 12D (init 1). Name src: inferred
        bool bCancelled;                    // 12E. Name src: inferred
        NiPointer<NiAVObject> sp3D;     // 130 (attached in place of the model clone). Name src: inferred
        class BackgroundTask* pTask; // 134 (its state set to 2 on remove). Name src: inferred
        UInt32 uiMapKey;                    // 138 (kQueuedReferencesMap key). Name src: inferred
    };
    // 1.0/1.1 background clone task. Name src: EXE
    typedef class ModelLoaderCloneTask CLONE_TASK_DATA;
    UInt32 GetQueuedReferenceCount();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
    void RemoveReferenceFromMap(TESObjectREFR* apRef);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
    void RemoveAnimIdleFromMap(AnimIdle* apAnimIdle);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
    void RemoveHelmetFromMap(TESObjectREFR* apRef);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
    inline void PauseBackgroundCloning();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
    inline void ResumeBackgroundCloning();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
    inline UInt32 GetBackgroundCloningCount();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0043A100 XB1.2.1 0x82155948 PC1.2 0x00439F80 PC1.1 0x00437250 PC1.0 0x004372E0 XB1.0 ?.
    void LoadFlames(NiNode* apNode);
    // Unlinks a queued file (at apPos when given), stopping its task when it is the current one, and drops its
    // reference map entry. Name src: inferred
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00435380 PC1.0 0x00435380 XB1.0 ?.
    void RemoveQueuedFile(QUEUED_FILE* apFile, NiTListIterator apPos);
    // Marks an NPC reference's FaceGen nodes for deletion. Name src: inferred
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00432840 PC1.0 0x004328F0 XB1.0 ?.
    void MarkFaceGenForDeletion(TESObjectREFR* apRef);
    // Returns the queued file of a reference and its list position, 0 when not queued.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00433A90 PC1.0 0x00433B60 XB1.0 ?.
    QUEUED_FILE* FindQueuedReference(TESObjectREFR* apRef, NiTListIterator& arPos);
    // Finishes the completed background clone tasks, waiting on each when abWait.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00435000 PC1.0 0x004351A0 XB1.0 ?.
    void FinishCloneTasks(bool abWait);
    // Whether a live queued file or clone task loads the path. Name src: inferred
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00433950 PC1.0 0x00433A20 XB1.0 ?.
    bool IsFileQueued(const char* apFileName);
    // Whether a live queued file loads the reference's base at no lower priority, or the model path. Name src: inferred
    // Name & args src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00433840 PC1.0 0x00433910 XB1.0 ?.
    bool IsModelQueued(TESObjectREFR* apRef, UInt8 aucPriority, TESModel* apModel);
    // Starts a background clone task for a loaded queued file. Name src: inferred
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00434F50 PC1.0 0x004350F0 XB1.0 ?.
    bool StartCloneTask(QUEUED_FILE* apFile, bool abAttachOnly, Model* apModel, KFModel* apKFModel);
    // Stops and deletes every background clone task. Name src: inferred
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004350B0 PC1.0 0x00435250 XB1.0 ?.
    void DeleteCloneTasks();
    // Frees a queued file's buffer at 120 and its distant placement. Name src: inferred
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00435100 PC1.0 0x004352A0 XB1.0 ?.
    void FreeQueuedFileData(QUEUED_FILE* apFile);
    // Retires the finished current model task / stream load and its queued file. Name src: inferred
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00435670 PC1.0 0x00435670 XB1.0 ?.
    void RetireCurrentTask();
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00435710 PC1.0 0x00435710 XB1.0 ?.
    void FinishCurrentLoad();
    // Milliseconds the background loader sleeps this frame: scaled up by the queue size and the frame
    // rate. Name src: inferred
    // Name src: inferred
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00433D30 PC1.0 0x00433E00 XB1.0 ?.
    UInt32 GetLoaderSleepTime();
    // Requeues the queued references outside apCell at or below aucPriority one step lower, dropping cancelled
    // files. Name src: inferred
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00439EC0 PC1.0 0x00439F20 XB1.0 ?.
    void LowerQueuedPriorities(TESObjectCELL* apCell, UInt8 aucPriority);
    // Places a clone of a loaded distant LOD model under its distant node and frees the placement
    // record. 1.2 uses QueuedDistantLOD::BuildDistantLOD. Name src: inferred
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00435AF0 PC1.0 0x00435AF0 XB1.0 ?.
    void PlaceDistantLOD(Model* apModel, struct DISTANT_3D_LOC_DATA*& arpData);
    // Finishes a loaded model: builds its NiBSLODNode over the listed LOD levels, or converts it to a fade node
    // with its fade range, or places its distant LOD; then the collision objects.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00436720 PC1.0 0x00436720 XB1.0 ?.
    void FinishModel(Model* apModel, const char* apPath, bool abMarker, NiBSLODNode::ENUM_LOD_MULT aeLODFadeMult,
        BSSimpleList<const char*>** appLODList, bool abIgnoreMarker, bool abIncRef, TESObjectREFR* apRef,
        struct DISTANT_3D_LOC_DATA*& arpData);
    // Finishes a cloned queued file: attaches the reference, finishes its magic item or distant placement, frees
    // its path list and hands the KF to its idle. Name src: inferred
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004374C0 PC1.0 0x00437550 XB1.0 ?.
    void FinishQueuedFile(QUEUED_FILE* apFile, bool abAttachOnly, Model* apModel, KFModel* apKFModel);
    // 1.0/1.1 LoadFlameNodes takes the queued file. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00437470 PC1.0 0x00437500 XB1.0 ?.
    void LoadFlameNodes(QUEUED_FILE* apFile, NiNode* apNode);
    // 1.0/1.1 QueueModelList: queues one file per list path before apPos; KF lists (abKF) delete the paths as
    // they are queued. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004386F0 PC1.0 0x00438770 XB1.0 ?.
    void QueueModelList(BSSimpleList<char*>* apModelList, NiTListIterator apPos, UInt8 aucPriority,
        TESObjectREFR* apQueuedForRef, bool abKF, const char* apBasePath);
    // Whether the tree manager is loading the reference of a live queued file. Name src: inferred
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004328A0 PC1.0 0x00432950 XB1.0 ?.
    inline bool IsTreeLoading(QUEUED_FILE* apFile);
    // Queue processor: finishes the loaded queued files up to the per-loop budget, then starts the stream task
    // or tree load of the next one. Name src: inferred
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004376E0 PC1.0 0x00437770 XB1.0 ?.
    void ProcessQueue();
    // Finishes the first loaded queued file of a non-actor reference found in the queue, once per change of the
    // current file. Name src: inferred
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00437D30 PC1.0 0x00437DC0 XB1.0 ?.
    void FinishFirstNonActorFile();
    // Requests the archive entries of the queued files up to a priority from the file loader.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00435800 PC1.0 0x00435800 XB1.0 ?.
    void RequestArchiveEntries(UInt8 aucPriority);
    // Magic item form of QueueModelList: the first file queued takes the magic item and lowers the shared
    // priority by 10. Name src: inferred
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00438920 PC1.0 0x004389A0 XB1.0 ?.
    void QueueMagicItemModelList(BSSimpleList<char*>* apModelList, NiTListIterator apPos, UInt8* apucPriority,
        class MagicItem* apMagicItem, bool* apbQueued, bool abKF, const char* apBasePath);
    // Queues the model of a form: reuses apFile when given and returns the queued record.
    // Name & args src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00438BB0 PC1.0 0x00438C30 XB1.0 ?.
    QUEUED_FILE* QueueModelRecord(TESModel* apModel, NiBSLODNode::ENUM_LOD_MULT aeLODFadeMult, UInt8 aucPriority,
        QUEUED_FILE* apFile, bool abSplitPath, TESObjectREFR* apQueuedForRef, bool abForceQueue);
    // 1.0/1.1 QueueBoundObject: queues the model of a bound object for a reference, preloading a tree's leaf
    // texture from the archive first. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00439770 PC1.0 0x004397F0 XB1.0 ?.
    QUEUED_FILE* QueueBoundObject(class TESBoundObject* apBoundObject, UInt8 aucPriority, QUEUED_FILE* apFile,
        bool abSplitPath, TESObjectREFR* apQueuedForRef);
private:
    BSTCaseInsensitiveStringMap<Model*>* pModelMap;             // 00. Name src: OR PDB
    BSTCaseInsensitiveStringMap<KFModel*>* pKFModelMap;         // 04. Name src: OR PDB
    NiTPointerList<QUEUED_FILE*> kQueuedFiles;                  // 08. Name src: inferred
    NiTPointerMap<UInt32, TESObjectREFR*> kQueuedReferencesMap; // 18 (form ID -> queued reference). Name src: inferred
    // 1.0/1.1 load in flight on the background loader. Name src: inferred
    // Type location src: inferred.
    struct STREAM_LOAD
    {
        UInt32 pad00;                                         // 00. Name src: inferred
        class BackgroundTask* pTask;                    // 04. Name src: inferred
    };
    QUEUED_FILE* pCurrentFile;                                  // 28. Name src: inferred
    class BackgroundTask* pCurrentTask;                 // 2C. Name src: inferred
    STREAM_LOAD* pCurrentLoad;                                  // 30. Name src: inferred
    class BSCriticalSection* pLock;                             // 34. Name src: inferred
    NiTPointerList<CLONE_TASK_DATA*> kCloneTasks;               // 38. Name src: inferred
    CLONE_TASK_DATA* pCurrentCloneTask;                         // 48 (clone task being finished). Name src: inferred
};
#else
private:
    LockFreeCaseInsensitiveStringMap<Model*>* pModelMap;        // 00. Name src: OR PDB
    LockFreeCaseInsensitiveStringMap<KFModel*>* pKFModelMap;    // 04. Name src: OR PDB
    LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >* pQueuedReferencesMap; // 08. Name src: OR PDB
    LockFreeMap<AnimIdle*, NiPointer<QueuedAnimIdle> >* pQueuedAnimIdleMap; // 0C. Name src: OR PDB
    LockFreeMap<TESObjectREFR*, NiPointer<QueuedHelmet> >* pQueuedHelmetMap; // 10. Name src: OR PDB
    LockFreeQueue<NiPointer<AttachDistant3DTask> >* pAttachDistant3DTaskQueue; // 14. Name src: OR PDB
public:
    UInt32 GetQueuedReferenceCount();
    void RemoveReferenceFromMap(TESObjectREFR* apRef);
    void RemoveAnimIdleFromMap(AnimIdle* apAnimIdle);
    void RemoveHelmetFromMap(TESObjectREFR* apRef);
#ifdef VIBLIVION
    void RemoveAnimIdleFromMap(AnimIdle* apAnimIdle, class QueuedAnimIdle* apTask);
    void RemoveHelmetFromMap(TESObjectREFR* apRef, class QueuedHelmet* apTask);
#endif
private:
    class BackgroundCloneThread* pBackgroundCloneThread;        // 18. Name src: OR PDB

public:
    // Defined after BackgroundCloneThread. Name src: OR PDB
    inline void PauseBackgroundCloning();
    inline void ResumeBackgroundCloning();
    // Name src: OR PDB
    inline UInt32 GetBackgroundCloningCount();
    void LoadFlames(NiNode* apNode);
};
#endif

// GLOBAL PC1.2.1 0x00B33A1C XB1.2.1 0x82AF1238 PC1.2 0x00B33A1C PC1.1 0x00AECFDC PC1.0 0x00AD6F84 XB1.0 ?. Name src: OR PDB
extern ModelLoader* pModelLoader;

#endif

#ifndef GAME_MODEL_H
#define GAME_MODEL_H

class NiNode;
class NiAVObject;
class QueuedModel;
class AttachDistant3DTask;

// A model held by the ModelLoader. Only the members used so far are declared.
// Type location src: OR PDB.
// CLASS Model. Name src: OR PDB
class Model
{
    friend class QueuedModel;
    friend class TESObject;
    char* pFilename;       // 00. Name src: OR PDB
    SInt32 iRefCount;        // 04. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetRefCount() { return this->iRefCount; }
private:
    NiPointer<NiNode> spObject3D; // 08. Name src: OR PDB

public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void IncRefCount() { InterlockedIncrement((volatile LONG*)&iRefCount); }
    // The model map frees unreferenced models; releasing never deletes.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void DecRefCount() { InterlockedDecrement((volatile LONG*)&iRefCount); }

    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00434A70 XB1.2.1 ? PC1.2 0x00434940 PC1.1 0x00432F40 PC1.0 0x00432FF0 XB1.0 ?.
    Model(const char* path, NiNode* node);
    // FUNCTION PC1.2.1 0x004349B0 XB1.2.1 0x8214CBD8 PC1.2 0x00434880 PC1.1 0x00432E90 PC1.0 0x00432F40 XB1.0 ?.
    ~Model();
    // Replaces the model node with a fade node, if it is not one already.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00434B40 XB1.2.1 0x8214D0E8 PC1.2 0x00434A10 PC1.1 0x00433580 PC1.0 0x00433630 XB1.0 ?.
    class BSFadeNode* ConvertToFadeNode();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // Replaces the model node with a NiBSLODNode over it, moving its extra data.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00433440 PC1.0 0x004334F0 XB1.0 ?.
    NiBSLODNode* ConvertToLODNode();
#endif
    // Adds a signed amount to the reference count.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00434C00 XB1.2.1 0x8214D1A8 PC1.2 0x00434AD0 PC1.1 0x004327F0 PC1.0 0x004328A0 XB1.0 ?.
    void ModRefCount(SInt16 asVal);
    // Loads a model from an open stream; forwards to InitModel.
    // FUNCTION PC1.2.1 0x004390B0 XB1.2.1 ? PC1.2 0x00438F30 PC1.1 0x004347A0 PC1.0 0x00434830 XB1.0 ?.
    Model(const char* apPath, class BSStream* apStream, bool abFlag);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // Loads "Meshes\\<path>" through the background loader stream. Name src: inferred
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00434660 PC1.0 0x004346F0 XB1.0 ?.
    Model(const char* apPath, bool abPrepareObject);
#endif
    // Copies the path and takes the scene of the stream, falling back to the error marker; names the root
    // "BASE <path>" and drops default z-buffer and vertex colour properties.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00436880 XB1.2.1 0x8214CCE8 PC1.2 0x00436610 PC1.1 0x00432FF0 PC1.0 0x004330A0 XB1.0 ?.
    void InitModel(const char* apFilename, class BSStream* apStream, bool abPrepareObject);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    char* GetFileName() { return pFilename; }
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiNode* GetModel() { return spObject3D; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetActualRefCount() const { return iRefCount; }
};

template <> NiTArray<NiPointer<QueuedFile> >::NiTArray(unsigned int maxSize, unsigned int blockSize);

template <>
void NiTArray<NiPointer<QueuedFile> >::SetAt(unsigned int index, const NiPointer<QueuedFile>& element);

// Child tasks of a queued file.
// Type location src: inferred.
// CLASS QueuedChildren. Name src: EXE
class QueuedChildren : public NiTArray<NiPointer<QueuedFile> >
{
public:
// FUNCTION PC1.2.1 0x00436DF0 XB1.2.1 0x82158798 PC1.2 0x00436B80 PC1.1 - PC1.0 - XB1.0 ?.
virtual ~QueuedChildren();
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00435C20 XB1.2.1 ? PC1.2 0x00435AF0 PC1.1 - PC1.0 - XB1.0 ?.
    void RemoveAllChildren();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    QueuedChildren(UInt32 uiMaxSize, UInt32 uiGrowBy) : NiTArray<NiPointer<QueuedFile> >(uiMaxSize, uiGrowBy)
    {
        iNumChildrenFinished = 0;
    }

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void AddFinishedChild();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetChildCountFinished() { return iNumChildrenFinished; }

private:
    volatile LONG iNumChildrenFinished;      // 10. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS QueuedFile. Name src: EXE
class QueuedFile : public IOTask
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    QueuedFile(IO_TASK_PRIORITY aePriority) : IOTask(aePriority), spParent(0), pChildren(0) {}
    // FUNCTION PC1.2.1 0x00436E90 XB1.2.1 0x8214D468 PC1.2 0x00436C20 PC1.1 - PC1.0 - XB1.0 ?.
    virtual ~QueuedFile();
    // Removes the queued child tasks from the IO manager and drops the parent.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004392E0 XB1.2.1 0x8214D7A0 PC1.2 0x00439160 PC1.1 - PC1.0 - XB1.0 ?.
virtual void Cancel(bool abWait);
    // Sets the parent task and registers this task as its child.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0043AC40 XB1.2.1 0x82159990 PC1.2 0x0043AB30 PC1.1 - PC1.0 - XB1.0 ?.
    void SetParent(QueuedFile* apParent);
protected:
    // Adds a child task, creating the child list on first use.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0043A7E0 XB1.2.1 0x8214D500 PC1.2 0x0043A830 PC1.1 - PC1.0 - XB1.0 ?.
    void AddChild(QueuedFile* apChild);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00434C60 XB1.2.1 0x8214D700 PC1.2 0x00434B30 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void Requeue(IO_TASK_PRIORITY aeNewPriority);            // 07
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void QueueMe() // 08
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00436E70 XB1.2.1 0x82158760 PC1.2 0x00436C00 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void NotifyChildFinished(QueuedFile* apChild); // 09
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00436F30 XB1.2.1 0x8214D648 PC1.2 0x00436CC0 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void CheckFinished();                       // 0A
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00435260 XB1.2.1 ? PC1.2 F0x00435130 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void Finish();

    // Whether every child task has finished.
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	bool GetAllChildrenFinished()
	{
		return pChildren ? pChildren->GetEffectiveSize() == pChildren->GetChildCountFinished() : true;
	}

protected:
    NiPointer<QueuedFile> spParent;  // 18. Name src: OR PDB
    QueuedChildren* pChildren;      // 1C. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS QueuedReference. Name src: EXE
class QueuedReference : public QueuedFile
{
public:
    // Name src: EXE.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void Run()
    {
    }
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00437C30 XB1.2.1 ? PC1.2 0x004379C0 PC1.1 - PC1.0 - XB1.0 ?.
    QueuedReference(TESObjectREFR* apRef, IO_TASK_PRIORITY aePriority);
    // Attaches the cloned model on the main thread.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004BDDA0 XB1.2.1 0x82158748 PC1.2 F0x00437A00 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void PostProcess();                         // 05
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004354A0 XB1.2.1 0x82150A48 PC1.2 0x00435370 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void QueueMe();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00439B90 XB1.2.1 0x821510C0 PC1.2 0x00439A10 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void Cancel(bool abFinished);
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x0043CAE0 XB1.2.1 0x82150F18 PC1.2 0x0043CCA0 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void CheckFinished();                       // 0A
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0043C9B0 XB1.2.1 0x82150AF8 PC1.2 0x0043CB70 PC1.1 - PC1.0 - XB1.0 -.
    virtual void QueueModels();                         // 0B
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00437D40 XB1.2.1 0x82150C00 PC1.2 0x00437AE0 PC1.1 - PC1.0 - XB1.0 -.
    virtual void UseDistant3D();                        // 0C
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0043AE10 XB1.2.1 0x82150D10 PC1.2 0x0043AD10 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void AttachDistant3D(NiNode* apNode);       // 0D
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0043B000 XB1.2.1 0x82151258 PC1.2 0x0043AF00 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void Attach();                              // 0E
    // Clones the reference's models on the background thread.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0043AF30 XB1.2.1 0x82151128 PC1.2 0x0043AE30 PC1.1 - PC1.0 - XB1.0 ?.
    void BackgroundClone();

protected:
    TESObjectREFR* pRef;            // 20. Name src: OR PDB
    NiPointer<QueuedModel> spQueuedModel; // 24. Name src: OR PDB
    NiPointer<Model> spModel;       // 28. Name src: OR PDB
    NiPointer<NiAVObject> spCloned3D; // 2C. Name src: OR PDB
    NiPointer<AttachDistant3DTask> spAttachDistant3DTask; // 30. Name src: OR PDB
public:
    UInt32 pad34;                   // 34 never set by the ctors. Name src: inferred
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void Finish()
    {
    }
};

// Type location src: FNV PDB.
// CLASS QueuedActor. Name src: OR PDB
class QueuedActor : public QueuedReference
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    QueuedActor(TESObjectREFR* apRef, IO_TASK_PRIORITY aePriority) : QueuedReference(apRef, aePriority) {}
};

// Type location src: OR PDB.
// CLASS QueuedFileEntry. Name src: EXE
class QueuedFileEntry : public QueuedFile
{
    friend class QueuedTexture;
    friend class QueuedTreeBillboard;
    friend class SkyTask;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00436FF0 XB1.2.1 0x8214D938 PC1.2 0x00436D80 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void GenerateKey();
    // FUNCTION PC1.2.1 0x00436FD0 XB1.2.1 0x8214D8E0 PC1.2 0x00436D60 PC1.1 - PC1.0 - XB1.0 ?.
    virtual ~QueuedFileEntry();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00436FA0 XB1.2.1 ? PC1.2 0x00436D30 PC1.1 - PC1.0 - XB1.0 ?.
    QueuedFileEntry(IO_TASK_PRIORITY aePriority);
    // Copies the file name into a new heap string.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00434600 XB1.2.1 0x8214D9F0 PC1.2 0x00434500 PC1.1 - PC1.0 - XB1.0 ?.
    void SetFileName(const char* apFileName);
    // Opens the file of the task.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00434650 XB1.2.1 ? PC1.2 0x00434550 PC1.1 - PC1.0 - XB1.0 ?.
    class BSFile* GetFile(ARCHIVE_TYPE_INDEX aeArchiveTypeIndex, ARCHIVE_TYPE aeArchiveType);
    virtual UInt8 GetFileIndex() = 0;                       // 0B
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00434CB0 XB1.2.1 0x8214DA88 PC1.2 0x00434B80 PC1.1 - PC1.0 - XB1.0 ?.
    void LookupFileEntry(ARCHIVE_TYPE_INDEX aeArchiveTypeIndex, bool abMesh);
    // Describes the task and its children for a file type name.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00434D40 XB1.2.1 0x8214DB98 PC1.2 0x00434C10 PC1.1 - PC1.0 - XB1.0 ?.
    bool GetDescription(char* apDescription, char* apFileEntryTypeDescription);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline char* GetFileName() { return pFileName; }
private:
    char* pFileName;          // 20. Name src: OR PDB
    class BSFileEntry* pFileEntry; // 24. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSFileEntry* GetFileEntry();
#ifdef XENON
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void SetFileEntry(BSFileEntry* apFileEntry) { pFileEntry = apFileEntry; }
#endif
};

// Type location src: OR PDB.
// CLASS QueuedKF. Name src: EXE
class QueuedKF : public QueuedFileEntry
{
    friend class ModelLoader;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004346D0 XB1.2.1 0x8214FED8 PC1.2 0x00434590 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void QueueMe();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual UInt8 GetFileIndex() { return 1; }
    // Task for an already loaded KF model; starts out finished.
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00437890 XB1.2.1 ? PC1.2 0x00437620 PC1.1 - PC1.0 - XB1.0 ?.
    QueuedKF(class KFModel* apKFModel, IO_TASK_PRIORITY aePriority);
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004377D0 XB1.2.1 0x8214F8B0 PC1.2 0x00437560 PC1.1 - PC1.0 - XB1.0 ?.
    QueuedKF(const char* apFileName, IO_TASK_PRIORITY aePriority);
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00439940 XB1.2.1 0x8214F9F8 PC1.2 0x00439770 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void Run();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004378F0 XB1.2.1 0x8214FB50 PC1.2 0x00437680 PC1.1 - PC1.0 - XB1.0 -.
    virtual void Finish();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00435290 XB1.2.1 0x8214FBE8 PC1.2 F0x00401230 PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool GetDescription(char* apDescription);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetAlreadyInKFMap();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAlreadyInKFMap(bool abSet);
protected:
    NiPointer<class KFModel> spKFModel; // 28. Name src: OR PDB
    UInt8 cFlags;                   // 2C. Name src: OR PDB
public:
    UInt8 pad2D;                    // 2D. Name src: inferred
    UInt16 pad2E;                   // 2E. Name src: inferred
};

// Type location src: OR PDB.
// CLASS QueuedAnimIdle. Name src: EXE
class QueuedAnimIdle : public QueuedKF
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline QueuedAnimIdle(const char* apFileName, IO_TASK_PRIORITY aePriority, AnimIdle* apAnimIdle, TESObjectREFR* apRef);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0043ADD0 XB1.2.1 0x8214FD40 PC1.2 0x0043ACD0 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void Finish();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004352B0 XB1.2.1 0x8214FD78 PC1.2 0x00435180 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void PostProcess();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004352E0 XB1.2.1 0x8214FE40 PC1.2 F0x004351B0 PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool GetDescription(char* apDescription);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004398F0 XB1.2.1 ? PC1.2 F0x00439920 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void Cancel(bool abFinished);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0043C820 XB1.2.1 0x8214FC58 PC1.2 0x0043C9A0 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void QueueMe();

protected:
    TESObjectREFR* pQueuedForRef;   // 30. Name src: OR PDB
    AnimIdle* pAnimIdle;            // 34. Name src: OR PDB
};

// Enum src: OR PDB
// Type location src: inferred.
enum QUEUED_MODEL_FLAGS
{
    QUEUED_MODEL_PREPARE_AFTER_LOAD = 0x1,
    QUEUED_MODEL_ADD_REF_COUNT = 0x2,
    QUEUED_MODEL_CONVERT_TO_FADE_NODE = 0x4,
    QUEUED_MODEL_QUEUED_CHILD_TEXTURES = 0x8,
    QUEUED_MODEL_ALREADY_IN_MODEL_MAP = 0x10,
    QUEUED_MODEL_FORCE_LOAD = 0x20,
};

// Enum src: OR PDB
// Type location src: inferred.
enum QUEUED_KF_FLAGS
{
    QUEUED_KF_ALREADY_IN_KF_MAP = 0x1,
};

// Type location src: OR PDB.
// CLASS QueuedModel. Name src: EXE
class QueuedModel : public QueuedFileEntry
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual UInt8 GetFileIndex() { return 1; }
    // Task for an already loaded model; starts out finished.
    // FUNCTION PC1.2.1 0x00437430 XB1.2.1 0x8214E3D8 PC1.2 0x004371C0 PC1.1 - PC1.0 - XB1.0 ?.
    QueuedModel(Model* apModel, IO_TASK_PRIORITY aePriority);
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00437350 XB1.2.1 0x8214E2B0 PC1.2 0x004370E0 PC1.1 - PC1.0 - XB1.0 ?.
    QueuedModel(TESModel* apModel, IO_TASK_PRIORITY aePriority, NiBSLODNode::ENUM_LOD_MULT aeLODFadeMult, UInt8 abConvertToFadeNode, bool abPrepareAfterLoad, bool bAddRefCount);
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00437250 XB1.2.1 0x8214E090 PC1.2 0x00436FE0 PC1.1 - PC1.0 - XB1.0 ?.
    QueuedModel(const char* apFileName, IO_TASK_PRIORITY aePriority, NiBSLODNode::ENUM_LOD_MULT aeLODFadeMult, bool abConvertToFadeNode, bool abPrepareAfterLoad, bool bAddRefCount);
    // Loads the model from its archive entry or file.
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00439400 XB1.2.1 0x8214E600 PC1.2 0x00439280 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void Run();
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x004374A0 XB1.2.1 0x8214E498 PC1.2 0x00437230 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void CheckFinished();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004395D0 XB1.2.1 0x8214E770 PC1.2 0x00439450 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void Finish();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00435000 XB1.2.1 0x8214E520 PC1.2 0x00434ED0 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void QueueMe();
    // Parameter is a TESTextureList*.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00435020 XB1.2.1 0x8214E548 PC1.2 0x00434EF0 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void QueueMe(TESTextureList* apTextureList);          // 0C
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00435040 XB1.2.1 0x8214E990 PC1.2 F0x00401230 PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool GetDescription(char* apDescription);
protected:
    NiPointer<Model> spModel;       // 28. Name src: OR PDB
    TESModel* pTESModel;            // 2C. Name src: OR PDB
    NiBSLODNode::ENUM_LOD_MULT eLODFadeMult;            // 30 NiBSLODNode::ENUM_LOD_MULT. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetPrepareAfterLoad();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPrepareAfterLoad(bool abSet);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetAddRefCount();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAddRefCount(bool abSet);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetConvertToFadeNode();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetConvertToFadeNode(bool abSet);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetQueuedChildTextures();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetQueuedChildTextures(bool abSet);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetAlreadyInModelMap();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAlreadyInModelMap(bool abSet);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetForceLoad();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetForceLoad(bool abSet);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Model* GetModel() { return spModel; }
protected:
    UInt8 cFlags;                   // 34. Name src: OR PDB
public:
    UInt8 pad35;                    // 35. Name src: inferred
    UInt16 pad36;                   // 36. Name src: inferred
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00437490 XB1.2.1 ? PC1.2 F0x00437220 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void GenerateKey() { QueuedFileEntry::GenerateKey(); }
};

// Type location src: OR PDB.
// CLASS QueuedTreeModel. Name src: EXE
class QueuedTreeModel : public QueuedModel
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00435260 XB1.2.1 ? PC1.2 F0x00435130 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void Finish();
    // FUNCTION PC1.2.1 0x004376A0 XB1.2.1 ? PC1.2 0x00437430 PC1.1 - PC1.0 - XB1.0 ?.
    QueuedTreeModel(TESObjectREFR* apRef, class TESObjectTREE* apTree, IO_TASK_PRIORITY aePriority, NiBSLODNode::ENUM_LOD_MULT aeLODFadeMult);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~QueuedTreeModel() {}
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004398D0 XB1.2.1 0x8214F1A8 PC1.2 0x00439750 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void Cancel(bool abFinished);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0043C710 XB1.2.1 0x8214EFC0 PC1.2 0x0043C890 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void QueueMe();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00435270 XB1.2.1 0x8214F250 PC1.2 F0x00435140 PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool GetDescription(char* apDescription);
    // Name src: EXE. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004346A0 XB1.2.1 0x8214F108 PC1.2 0x004345C0 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void Run();

protected:
    TESObjectREFR* pRef;            // 38. Name src: OR PDB
    class TESObjectTREE* pTree;     // 3C. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS AttachDistant3DTask. Name src: EXE
class AttachDistant3DTask : public IOTask
{
public:
    // Name src: EXE.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void Run()
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void Finish()
    {
    }
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    AttachDistant3DTask(TESObjectREFR* apRef, NiNode* apNode) : IOTask(IO_TASK_PRIORITY_CRITICAL), pRef(apRef), spNode(apNode) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00437BB0 XB1.2.1 0x82150900 PC1.2 0x00437940 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void PostProcess();

private:
    TESObjectREFR* pRef;            // 18. Name src: OR PDB
    NiPointer<NiNode> spNode;  // 1C. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS BackgroundCloneThread. Name src: EXE
class BackgroundCloneThread : public BSTaskThread
{
    friend class IOManager;
    friend class ModelLoader;
public:
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00439C10 XB1.2.1 0x82151930 PC1.2 0x00439A90 PC1.1 - PC1.0 - XB1.0 ?.
    BackgroundCloneThread(UInt32 auiMaxThreads);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Pause()
    {
        DWORD uiThreadID = iThreadID;
        if (uiThreadID != GetCurrentThreadId())
            BSTaskThread::Pause();
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00431FA0 XB1.2.1 ? PC1.2 0x00431CA0 PC1.1 - PC1.0 - XB1.0 ?.
    void Resume();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0043CC20 XB1.2.1 0x82151B20 PC1.2 0x0043CDE0 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void ThreadUpdate();
    // FUNCTION PC1.2.1 0x0043E8C0 XB1.2.1 ? PC1.2 0x0043EB40 PC1.1 - PC1.0 - XB1.0 ?.
    virtual ~BackgroundCloneThread();

private:
    volatile SInt32 iRunningCount;                              // 24. Name src: OR PDB
    LockFreeQueue<NiPointer<QueuedReference> >* pCloneReferencesQueue; // 28. Name src: OR PDB
};

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
inline void ModelLoader::PauseBackgroundCloning()
{
    pBackgroundCloneThread->Pause();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
inline void ModelLoader::ResumeBackgroundCloning()
{
    pBackgroundCloneThread->Resume();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
inline UInt32 ModelLoader::GetBackgroundCloningCount()
{
    BackgroundCloneThread* pClone = pBackgroundCloneThread;
    return pClone->pCloneReferencesQueue->GetCount() + pClone->iRunningCount;
}
#endif

// Type location src: OR PDB.
// CLASS QueuedCharacter. Name src: EXE
class QueuedCharacter : public QueuedActor
{
public:
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00437F00 XB1.2.1 ? PC1.2 0x00437CA0 PC1.1 - PC1.0 - XB1.0 ?.
    QueuedCharacter(TESObjectREFR* apRef, IO_TASK_PRIORITY aePriority);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0043DC00 XB1.2.1 0x821515D8 PC1.2 0x0043DD40 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void QueueModels();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0043B090 XB1.2.1 0x821517D0 PC1.2 0x0043AF90 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void Attach();

protected:
    NiPointer<class QueuedHead> spQueuedHead; // 38. Name src: OR PDB
    NiPointer<class QueuedHelmet> spQueuedHelmet; // 3C. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS QueuedCreature. Name src: EXE
class QueuedCreature : public QueuedActor
{
public:
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00437FE0 XB1.2.1 ? PC1.2 0x00437D80 PC1.1 - PC1.0 - XB1.0 ?.
    QueuedCreature(TESObjectREFR* apRef, IO_TASK_PRIORITY aePriority);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0043DD80 XB1.2.1 0x82151840 PC1.2 0x0043DEC0 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void QueueModels();
};

// Type location src: OR PDB.
// CLASS QueuedDistantLOD. Name src: EXE
class QueuedDistantLOD : public QueuedModel
{
public:
    // FUNCTION PC1.2.1 0x004374E0 XB1.2.1 ? PC1.2 0x00437270 PC1.1 - PC1.0 - XB1.0 ?.
    QueuedDistantLOD(const char* apFileName, IO_TASK_PRIORITY aePriority, DISTANT_3D_LOC_DATA* apOwner);
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x0043AD10 XB1.2.1 0x8214EA80 PC1.2 0x0043AC10 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void Run();
protected:
    // Clones the distant 3D of the loaded model.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00435060 XB1.2.1 0x8214EAD0 PC1.2 0x00434F30 PC1.1 - PC1.0 - XB1.0 ?.
    void BuildDistantLOD(Model* apModel, DISTANT_3D_LOC_DATA* apOwner);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00437490 XB1.2.1 0x8214E490 PC1.2 F0x00437220 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void GenerateKey();
    // FUNCTION PC1.2.1 0x00439780 XB1.2.1 0x8214EA00 PC1.2 0x00439600 PC1.1 - PC1.0 0x00434130 XB1.0 ?.
    virtual ~QueuedDistantLOD();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004351E0 XB1.2.1 0x8214ECC8 PC1.2 0x004350B0 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void PostProcess();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00435220 XB1.2.1 0x8214ED38 PC1.2 F0x004350F0 PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool GetDescription(char* apDescription);

protected:
    DISTANT_3D_LOC_DATA* pDistantLODData; // 38. Name src: OR PDB
    NiPointer<NiAVObject> spFadeNode;     // 3C. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS QueuedHead. Name src: EXE
class QueuedHead : public QueuedFile
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004346D0 XB1.2.1 ? PC1.2 F0x00434590 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void QueueMe();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00437970 XB1.2.1 ? PC1.2 0x00437700 PC1.1 - PC1.0 - XB1.0 ?.
    QueuedHead(class TESNPC* apNPC, IO_TASK_PRIORITY aePriority);
    // Name src: EXE. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00435300 XB1.2.1 0x8214FEF8 PC1.2 0x004351D0 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void Run();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00437A40 XB1.2.1 0x821500F0 PC1.2 0x004377D0 PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool GetDescription(char* apDescription);
    // Attaches the head to the actor. Name src: OR PDB
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004353D0 XB1.2.1 0x8214FFC0 PC1.2 0x004352A0 PC1.1 - PC1.0 - XB1.0 ?.
    void Attach(TESObjectREFR* apRef, class BipedAnim* apBipedAnim);

protected:
    class TESNPC* pNPC;             // 20. Name src: OR PDB
    NiPointer<BSFaceGenNiNode> spBipedNode;    // 24. Name src: OR PDB
    NiPointer<BSFaceGenNiNode> spSkinnedNode;  // 28. Name src: OR PDB
public:
    UInt32 pad2C;                              // 2C. Name src: inferred
};

// Type location src: OR PDB.
// CLASS QueuedHelmet. Name src: EXE
class QueuedHelmet : public QueuedFile
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    QueuedHelmet(class BipedAnim* apBipedAnim, IO_TASK_PRIORITY aePriority);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0075FA90 XB1.2.1 ? PC1.2 F0x0089CD80 PC1.1 F0x00470EF0 PC1.0 F0x006FF250 XB1.0 ?.
    virtual void Run();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00437B60 XB1.2.1 0x82150818 PC1.2 0x004378F0 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void PostProcess();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004346F0 XB1.2.1 0x821508C8 PC1.2 0x004345F0 PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool GetDescription(char* apDescription);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00439B60 XB1.2.1 0x821507C8 PC1.2 0x004399E0 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void Cancel(bool abFinished);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0043C8C0 XB1.2.1 0x821501D8 PC1.2 0x0043CA40 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void QueueMe();
    // Finishes the helmet on the main thread: clones the helmet node and morphs its face geometry.
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x0043EB80 XB1.2.1 0x821502D0 PC1.2 0x0043EE20 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void CheckFinished();

protected:
    class BipedAnim* pBipedAnim;    // 20. Name src: OR PDB
    NiPointer<QueuedModel> spQueuedHelmetModel; // 24. Name src: OR PDB
    NiPointer<class BSFaceGenModel> spHelmetFaceGenModel; // 28. Name src: OR PDB
    NiPointer<NiNode> spClonedHelmetNode; // 2C. Name src: OR PDB
    TESObjectREFR* pRef;            // 30. Name src: OR PDB
public:
    UInt32 pad34;                   // 34. Name src: inferred
#ifdef VIBLIVION
    class BipedAnim* GetBipedAnim() const { return pBipedAnim; }
    bool Matches(const class BipedAnim* apBipedAnim, const TESForm* apParent, const TESModel* apModel) const
    {
        return pBipedAnim == apBipedAnim && pHelmetParent == apParent && pHelmetModel == apModel;
    }
protected:
    TESForm* pHelmetParent;
    TESModel* pHelmetModel;
    class TESNPC* pNPC;
    bool bIsPlayer;
    char cHelmetModelPath[260];
#endif
};

// Type location src: OR PDB.
// CLASS QueuedMagicItem. Name src: EXE
class QueuedMagicItem : public QueuedFile
{
public:
    // Name src: EXE.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void Run()
    {
    }
    // FUNCTION PC1.2.1 0x00437760 XB1.2.1 ? PC1.2 0x004374F0 PC1.1 - PC1.0 - XB1.0 ?.
    QueuedMagicItem(class MagicItem* apMagicItem, class EffectSetting* apAVEffectSetting, IO_TASK_PRIORITY aePriority);
    // FUNCTION PC1.2.1 F0x00436E90 XB1.2.1 ? PC1.2 F0x00436C20 PC1.1 - PC1.0 - XB1.0 ?.
    virtual ~QueuedMagicItem();
    // Queues the models and animations of every effect of the magic item.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0043D770 XB1.2.1 0x8214F260 PC1.2 F0x0043D8D0 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void QueueMe();
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00437790 XB1.2.1 0x8214F800 PC1.2 0x00437520 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void CheckFinished();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void Finish()
    {
    }

protected:
    class MagicItem* pMagicItem;    // 20. Name src: OR PDB
    class EffectSetting* pEffectSetting;     // 24. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS QueuedPlayer. Name src: EXE
class QueuedPlayer : public QueuedCharacter
{
public:
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00438020 XB1.2.1 ? PC1.2 0x00437DC0 PC1.1 - PC1.0 - XB1.0 ?.
    QueuedPlayer(IO_TASK_PRIORITY aePriority);
    // FUNCTION PC1.2.1 F0x00437F40 XB1.2.1 ? PC1.2 F0x00437CE0 PC1.1 - PC1.0 - XB1.0 ?.
    virtual ~QueuedPlayer();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0043DE00 XB1.2.1 0x821518D8 PC1.2 0x0043DF40 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void QueueModels();
};

// Type location src: OR PDB.
// CLASS QueuedTree. Name src: EXE
class QueuedTree : public QueuedReference
{
public:
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00437E20 XB1.2.1 ? PC1.2 0x00437BC0 PC1.1 - PC1.0 - XB1.0 ?.
    QueuedTree(TESObjectREFR* apRef, IO_TASK_PRIORITY aePriority);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0043CB90 XB1.2.1 0x821513E0 PC1.2 0x0043CD50 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void QueueModels();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00437E60 XB1.2.1 0x82151478 PC1.2 0x00437C00 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void UseDistant3D();
    // FUNCTION PC1.2.1 F0x00437C70 XB1.2.1 ? PC1.2 F0x00437A10 PC1.1 - PC1.0 F0x00452E70 XB1.0 ?.
    virtual ~QueuedTree();
};

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// 1.0/1.1: set by Character while it unloads its 3D; ReleaseKF only deletes unreferenced KF models
// while it is set. 1.2 removed it.
// GLOBAL PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00AECFF0 PC1.0 0x00AD6F98 XB1.0 ?. Name src: inferred
extern bool g_bCharacterUnloading3D;
#endif



#include "Types.h"

// Type location src: FNV PDB.
// CLASS QueuedTexture. Name src: EXE
class QueuedTexture : public QueuedFileEntry
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004346D0 XB1.2.1 ? PC1.2 F0x00434590 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void QueueMe();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual UInt8 GetFileIndex();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00437050 XB1.2.1 0x8214DD20 PC1.2 0x00436DE0 PC1.1 - PC1.0 - XB1.0 ?.
    QueuedTexture(const char* apFileName, IO_TASK_PRIORITY aePriority);
    // Task for an already loaded texture; starts out finished.
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004371A0 XB1.2.1 0x8214DEA8 PC1.2 0x00436F30 PC1.1 - PC1.0 - XB1.0 ?.
    QueuedTexture(class NiTexture* apFileName, IO_TASK_PRIORITY aePriority);
#ifdef XENON
    // Task for a texture named by its archive file entry.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    QueuedTexture(BSFileEntry* apFileEntry, IO_TASK_PRIORITY aePriority);
#endif
    // Loads the texture through the palette, or from its file.
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00434EA0 XB1.2.1 0x8214DF60 PC1.2 0x00434D70 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void Run();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00434F90 XB1.2.1 ? PC1.2 0x00434E60 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void Finish();
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00434FE0 XB1.2.1 0x8214E080 PC1.2 F0x00434EB0 PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool GetDescription(char* apDescription);

protected:
    NiPointer<class NiTexture> spTexture; // 28. Name src: OR PDB
public:
    UInt32 pad2C;                   // 2C. Name src: inferred
};


#include "Types.h"

// Type location src: FNV PDB.
// CLASS QueuedTreeBillboard. Name src: EXE
class QueuedTreeBillboard : public QueuedTexture
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    QueuedTreeBillboard(const char* apFileName, struct TREE_BILLBOARD_DATA* apBillboardData)
        : QueuedTexture(apFileName, IO_TASK_PRIORITY_LOW)
    {
        pBillboardData = apBillboardData;
    }
    // FUNCTION PC1.2.1 0x00437590 XB1.2.1 0x8214EDA8 PC1.2 0x00437320 PC1.1 - PC1.0 - XB1.0 ?.
    virtual ~QueuedTreeBillboard();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0043AD60 XB1.2.1 0x8214EE20 PC1.2 0x0043AC60 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void Finish();
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00435240 XB1.2.1 0x8214EF48 PC1.2 F0x00435110 PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool GetDescription(char* apDescription);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00434690 XB1.2.1 0x8214EE60 PC1.2 F0x004345B0 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void PostProcess();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual UInt8 GetFileIndex() { return 0; }
protected:
    // Renders the billboard of the tree.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00437600 XB1.2.1 0x8214EE70 PC1.2 0x00437390 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void CreateBillboard();

    struct TREE_BILLBOARD_DATA* pBillboardData; // 30. Name src: OR PDB
public:
    UInt32 pad34;                               // 34 allocated (0x38 bytes) but never set here. Name src: inferred
};

#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"

// Placement of one distant LOD instance.
// Type location src: OR PDB.
// CLASS DISTANT_3D_LOC_DATA. Name src: OR PDB
struct DISTANT_3D_LOC_DATA
{
    NiPoint3 Position;              // 00. Name src: OR PDB
    NiPoint3 Rotation;              // 0C. Name src: OR PDB
    float fScale;                   // 18. Name src: OR PDB
    NiPointer<NiNode> spDistantNode; // 1C. Name src: OR PDB
};

#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Types.h"


// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00436E70 XB1.2.1 0x82158760 PC1.2 0x00436C00 PC1.1 - PC1.0 - XB1.0 ?.
inline void QueuedFile::NotifyChildFinished(QueuedFile* apChild)
{
    pChildren->AddFinishedChild();
    CheckFinished();
}

class ThreadSpecificInterfaceManager;
// Name src: inferred.
// FUNCTION PC1.2.1 0x0043C4C0 XB1.2.1 0x821F2B30 PC1.2 0x004BD570 PC1.1 - PC1.0 - XB1.0 ?.
void __fastcall RefMap_DestroyInterfaces(ThreadSpecificInterfaceManager* apManager);

#endif
