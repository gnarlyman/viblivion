// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/sky/SkyTextureManager.cpp).
#include "BSShared/BSArchive.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/FileIO/FileFinder.h"
#include "TESShared/IOManager.h"
#include "TESShared/Sky/SkyTextureManager.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESTerrainLODQuad.h"

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x005384F0 PC1.0 0x0062FC50 XB1.0 ?.
SkyTextureManager::~SkyTextureManager()
{
    for (BSSimpleList<BackgroundTask*>* pNode = &kTaskList; pNode; pNode = pNode->GetNext())
    {
        if (pNode->GetItem())
            delete pNode->GetItem();
    }
    kTaskList.RemoveAll();
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0062FA20 PC1.0 0x00538B80 XB1.0 ?.
void SkyTextureManager::Update()
{
    for (BackgroundTask* pTask = kTaskList.GetItem(); pTask; pTask = kTaskList.GetItem())
    {
        if (pTask->PollFinished())
            break;
        delete pTask;
        kTaskList.RemoveHead();
    }
}
#endif

// FUNCTION PC1.2.1 0x00544240 XB1.2.1 0x82298E48 PC1.2 0x005442B0 PC1.1 0x00538760 PC1.0 0x00538DE0 XB1.0 ?.

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x005385D0 PC1.0 F0x00538C50 XB1.0 ?.
SkyTask::SkyTask(NiAVObject* apNode, const char* apFileName, SkyTaskCallback apCallback, bool abHide)
{
    spTexturedObject = apNode;
    kFileName.Set(apFileName, 0);
    bCullUntilLoaded = abHide;
    CallbackFunction = apCallback;
    spTexturingProperty = 0;
    if (spTexturedObject && bCullUntilLoaded)
        spTexturedObject->SetAppCulled(true);
}

// Name src: EXE. Locals src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x005383B0 PC1.0 0x00538A40 XB1.0 ?.
void SkyTask::Run()
{
    if (!kFileName.String())
        return;
    NiPointer<NiTexture> sptexture = spTexturePalette->GetTexture(kFileName.String(), 0);
    if (sptexture)
    {
        spTexturingProperty = new NiTexturingProperty();
        spTexturingProperty->SetBaseTexture(sptexture);
    }
    else if (FileFinder::pFinder && FileFinder::pFinder->Exist(kFileName.String(), 0, 0))
        spTexturingProperty = new NiTexturingProperty(kFileName.String());
    else
        Warning("Warning:  Unable to locate texture file: %s", kFileName.String());
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x00538550 PC1.0 F0x00538BD0 XB1.0 ?.
void SkyTask::Finish()
{
    if (spTexturedObject)
    {
        spTexturedObject->RemoveProperty(6);
        if (spTexturingProperty)
            spTexturedObject->AttachProperty(spTexturingProperty);
        if (bCullUntilLoaded)
            spTexturedObject->SetAppCulled(false);
        spTexturedObject->UpdateProperties();
    }
    if (CallbackFunction)
        CallbackFunction(spTexturingProperty);
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x005386E0 PC1.0 F0x00538D60 XB1.0 ?.
void SkyTextureManager::LoadTextureInBackground(NiAVObject* apNode, const char* apFilename, SkyTaskCallback apCallback, bool abHide)
{
    SkyTask* ptask = new SkyTask(apNode, apFilename, apCallback, abHide);
    kTaskList.Append(ptask);
    BackgroundTaskManager::Get()->AddTask(ptask);
}
#else
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00543E20 XB1.2.1 0x822990E8 PC1.2 0x00543E90 PC1.1 - PC1.0 - XB1.0 ?.
bool SkyTask::GetDescription(char* apDescription)
{
    return QueuedFileEntry::GetDescription(apDescription, "skytask");
}

// FUNCTION PC1.2.1 0x00543E40 XB1.2.1 0x82298D20 PC1.2 0x00543EB0 PC1.1 0x005385D0 PC1.0 0x00538C50 XB1.0 ?.
SkyTask::SkyTask(NiAVObject* apNode, const char* apFileName, SkyTaskCallback apCallback, bool abHide)
    : QueuedFileEntry(IO_TASK_PRIORITY_MID), spTexturedObject(apNode)
{
    bCullUntilLoaded = abHide;
    SetFileName(apFileName);
    LookupFileEntry(ARCHIVE_TYPE_INDEX_TEXTURES, false);
    CallbackFunction = apCallback;
    if (spTexturedObject && this->bCullUntilLoaded)
        spTexturedObject->SetAppCulled(true);
}

// FUNCTION PC1.2.1 0x00543EF0 XB1.2.1 ? PC1.2 0x00543F60 PC1.1 0x00538780 PC1.0 0x00538E00 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x00543F90 XB1.2.1 0x82298ED0 PC1.2 0x00544000 PC1.1 - PC1.0 - XB1.0 ?.
void SkyTask::Run()
{
    NiPointer<NiTexture> sptexture;
#ifdef VIBLIVION
    if (pFileEntry)
        sptexture = spTexturePalette->GetTexturePtr(pFileEntry, 0);
    else if (GetFileName())
        sptexture = spTexturePalette->GetTexturePtr(GetFileName(), 0);
#else
    if (pFileEntry)
    {
        NiTexture* pTexture = spTexturePalette->GetTexture(pFileEntry, 0);
        if (pTexture)
        {
            sptexture.m_pObject = pTexture;
            pTexture->IncRefCount();
        }
    }
    else if (GetFileName())
        sptexture = spTexturePalette->GetTexture(GetFileName(), 0);
#endif
    if (sptexture)
    {
        spTexturingProperty = new NiTexturingProperty();
        this->spTexturingProperty->SetBaseTexture(sptexture);
    }
    else
    {
        const char* pName = GetFileName();
        if (GetFileName())
        {
            spTexturingProperty = new NiTexturingProperty(GetFileName(), 0);
        }
        else
        {
            Warning("Warning:  Unable to locate texture file: %s", pName);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00544260 XB1.2.1 ? PC1.2 0x005442D0 PC1.1 0x00538550 PC1.0 0x00538BD0 XB1.0 ?.
void SkyTask::Finish()
{
    CheckFinished();
    AddToPostProcessQueue();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005440E0 XB1.2.1 0x82299048 PC1.2 0x00544150 PC1.1 - PC1.0 - XB1.0 ?.
void SkyTask::PostProcess()
{
    if (spTexturedObject)
    {
        this->spTexturedObject->RemoveProperty(6);
        if (spTexturingProperty)
            spTexturedObject->AttachProperty(this->spTexturingProperty);
        if (bCullUntilLoaded)
            spTexturedObject->SetAppCulled(false);
        spTexturedObject->UpdateProperties();
    }
    if (CallbackFunction)
        CallbackFunction(spTexturingProperty);
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00544160 XB1.2.1 ? PC1.2 0x005441D0 PC1.1 0x005386E0 PC1.0 0x00538D60 XB1.0 ?.
void SkyTextureManager::LoadTextureInBackground(NiAVObject* apNode, const char* apFilename, SkyTaskCallback apCallback, bool abHide)
{
    char pstandardizedFileName[0x104];
    const char* pPath = 0;
    if (apFilename)
    {
        StandardizeTexturePath(apFilename, pstandardizedFileName);
        pPath = pstandardizedFileName;
    }
    ((BSTaskManager<__int64 >*)pIOManager)->AddTask(new SkyTask(apNode, pPath, apCallback, abHide));
}
#endif
