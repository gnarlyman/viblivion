// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESLandTexture.cpp).
#include "TESShared/FileIO/FileFinder.h"
#include "BSShared/BSArchive.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <malloc.h>
#include "TESShared/MessageHandler.h"
#include <stdio.h>
#include <string.h>
#include "TESShared/BSTexturePalette.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESGrass.h"
#include "TESShared/TES.h"
#include "TESShared/TESLandTexture.h"
#include "BSHavok/bhkCharacterListener.h"

// FUNCTION PC1.2.1 0x004C9760 XB1.2.1 0x821FF718 PC1.2 0x004C9760 PC1.1 0x004C05B0 PC1.0 0x004C0490 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004C8D80 XB1.2.1 0x821FF7D0 PC1.2 0x004C8D80 PC1.1 0x004BFE60 PC1.0 0x004BFD40 XB1.0 ?.
void TESLandTexture::InitializeData()
{
    if (spImage.m_pObject)
    {
        spImage.m_pObject->DecRefCount();
        spImage.m_pObject = 0;
    }
    HavokData.cMaterialType = 2;
    HavokData.cFriction = 30;
    HavokData.cRestitution = 30;
    cSpecularExponent = 30;
    TESForm::InitializeData();
}

// FUNCTION PC1.2.1 0x004C93D0 XB1.2.1 0x821FF690 PC1.2 0x004C93D0 PC1.1 0x004C0430 PC1.0 0x004C0310 XB1.0 ?.
TESLandTexture::TESLandTexture()
{
    SetFormType(LTEX_ID);
    SetInitialized(1);
    spImage = 0;
    HavokData.cMaterialType = 2;
    HavokData.cFriction = 0x1E;
    HavokData.cRestitution = 0x1E;
    cSpecularExponent = 0x1E;
    TESForm::InitializeData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004C8DD0 XB1.2.1 0x821FF830 PC1.2 0x004C8DD0 PC1.1 0x004BFEB0 PC1.0 0x004BFD90 XB1.0 ?.
void TESLandTexture::ClearData()
{
    if (spImage.m_pObject)
    {
        spImage.m_pObject->DecRefCount();
        spImage.m_pObject = 0;
    }
    TextureGrassList.RemoveAll();
    TESForm::ClearData();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004C8E30 XB1.2.1 0x821FF880 PC1.2 0x004C8E30 PC1.1 0x004BFEF0 PC1.0 0x004BFDD0 XB1.0 ?.
void TESLandTexture::Copy(TESForm* apCopy)
{
    TESLandTexture* pcopy = dynamic_cast<TESLandTexture*>(apCopy);
    if (!pcopy)
        return;
    TextureGrassList.RemoveAll();
    CopyAllComponents(pcopy);
    HavokData = pcopy->HavokData;
    cSpecularExponent = pcopy->cSpecularExponent;
    for (BSSimpleList<TESGrass*>* plist = &pcopy->TextureGrassList; plist && (!plist->IsEmpty()); plist = plist->m_pkNext)
    {
        TESGrass* pgrass = plist->m_item;
        if (pgrass)
        {
            BSSimpleList<TESGrass*>* last = &TextureGrassList;
            while (last->m_pkNext)
                last = last->m_pkNext;
            if (last->m_item)
                last->m_pkNext = new BSSimpleList<TESGrass*>(pgrass);
            else
                last->m_item = pgrass;
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004C8EF0 XB1.2.1 0x821FF948 PC1.2 0x004C8EF0 PC1.1 0x004BFF70 PC1.0 0x004BFE50 XB1.0 ?.
bool TESLandTexture::Compare(TESForm* apCompare)
{
    TESLandTexture* pcomp = dynamic_cast<TESLandTexture*>(apCompare);
    if (!pcomp)
        return true;
    if (CompareAllComponents(pcomp))
        return true;
    if (memcmp(&HavokData, &pcomp->HavokData, sizeof(HavokData)) != 0)
        return true;
    if (GetSpecularExponent() != pcomp->GetSpecularExponent())
        return true;
    BSSimpleList<TESGrass*>* plist = &TextureGrassList;
    BSSimpleList<TESGrass*>* pcomplist = &pcomp->TextureGrassList;
    while (plist && pcomplist)
    {
        if (plist->GetItem() != pcomplist->GetItem())
            return true;
        plist = plist->m_pkNext;
        pcomplist = pcomplist->m_pkNext;
    }
    if (pcomplist)
    {
    }
    else if (plist)
    {
    }
    else
        return false;
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004C8FB0 XB1.2.1 0x821FFA58 PC1.2 0x004C8FB0 PC1.1 0x004C0000 PC1.0 0x004BFEE0 XB1.0 ?.
void TESLandTexture::InitItem()
{
    if (!GetInitialized())
    {
        BSSimpleList<TESGrass*>* plastlist = 0;
        BSSimpleList<TESGrass*>* plist = &TextureGrassList;
        while (plist)
        {
            if (plist->IsEmpty())
                break;
            UInt32 tempint = (UInt32)(uintptr_t)plist->m_item;
            AddCompileIndex(tempint, GetFile(-1));
            TESGrass* pgrass = dynamic_cast<TESGrass*>(TESForm::GetFormByNumericID(tempint));
            if (!pgrass)
            {
                Warning("Could not find Grass (%08X) for LandTexture '%s' (%08X).",
                             tempint, GetFormEditorID(), GetFormID());
                if (plastlist)
                {
                    plastlist->Remove((TESGrass*)(uintptr_t)tempint);
                    plist = plastlist->m_pkNext;
                }
                else
                    plist->RemoveHead();
            }
            else
            {
                plist->m_item = pgrass;
                plastlist = plist;
                plist = plist->m_pkNext;
            }
        }
        SetInitialized(1);
    }
}

// FUNCTION PC1.2.1 0x004C9490 XB1.2.1 ? PC1.2 0x004C9490 PC1.1 0x004C04E0 PC1.0 0x004C03C0 XB1.0 ?.
TESLandTexture::~TESLandTexture()
{
    ClearData();
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004C90A0 XB1.2.1 0x821FFBB8 PC1.2 0x004C90A0 PC1.1 0x004C00F0 PC1.0 0x004BFFD0 XB1.0 ?.
bool TESLandTexture::Load(TESFile* apFile)
{
    if ((UInt8)apFile->GetTESForm() != LTEX_ID)
        return false;
    LoadForm(apFile);
    do
    {
        switch ((SInt32)apFile->GetTESChunk())
        {
        case 'MANG':
            {
                UInt32 tempint = 0;
                apFile->GetChunkData(tempint);
                if (tempint)
                    TextureGrassList.Append((TESGrass*)(uintptr_t)tempint);
            }
            break;
        case 'DIDE':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0x200);
                SetFormEditorID(pMessage);
            }
            break;
        case 'MANH':
            apFile->GetChunkData(&HavokData, 3);
            break;
        case 'MANS':
            apFile->GetChunkData(&cSpecularExponent, 1);
            break;
        case 'LDOM':
        case 'NOCI':
            TESTexture::LoadTextureChunk(this, apFile);
            break;
        }
    } while (apFile->NextChunk());
    SetInitialized(0);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004C91C0 XB1.2.1 0x821FFD68 PC1.2 0x004C91C0 PC1.1 0x004C0210 PC1.0 0x004C00F0 XB1.0 ?.
void TESLandTexture::Save()
{
    StartForm();
    TESTexture::Save(ICON_ID);
    AddChunk(HNAM_ID, &HavokData, sizeof(HavokData));
    AddChunk(SNAM_ID, &cSpecularExponent, 1);
    for (BSSimpleList<TESGrass*>* plist = &TextureGrassList; plist; plist = plist->m_pkNext)
    {
        if (plist->IsEmpty())
            break;
        AddChunk(GNAM_ID, plist->m_item->GetFormID());
    }
    CloseForm();
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// 1.2 change: the texture is queued on the model loader instead of preloading its archive entry.
// Name src: OR PDB. Args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004C05D0 PC1.0 0x004C04B0 XB1.0 ?.
void TESLandTexture::QueueTexture(BSFileLoader* apLoader)
{
    if (apLoader)
    {
        BSStringT<char> fileName;
        fileName.SPrintF("%s\\Landscape\\%s", "Textures", GetTextureName());
        BSHash dirHash(fileName.m_data, BSHash::HASH_DIRECTORY);
        BSHash fileHash(fileName.m_data, BSHash::HASH_FILENAME);
        BSFileEntry* pEntry = ArchiveManager::GetFileEntryForFile(ARCHIVE_TYPE_INDEX_TEXTURES, dirHash, fileHash, 0);
        if (pEntry)
            tes->PreloadTextureEntry(pEntry);
    }
}
#else
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004C9530 XB1.2.1 0x821FFE50 PC1.2 0x004C9530 PC1.1 - PC1.0 - XB1.0 ?.
void TESLandTexture::QueueTexture()
{
    char pfileName[0x104];
    char pstandardizedFileName[0x104];
    sprintf(pfileName, "%s\\Landscape\\%s", "Textures", GetTextureName());
    StandardizeTexturePath(pfileName, pstandardizedFileName);
    pModelLoader->QueueTexture(pstandardizedFileName, IO_TASK_PRIORITY_VERY_LOW, 0);
}
#endif

// Use counts of the loaded landscape textures.
// Out of line in another file.
template <> NiTMap<NiSourceTexture*, unsigned int>::~NiTMap();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
// INIT PC1.2.1 0x009E2F50 XB1.2.1 ? PC1.2 0x009E2C70 PC1.1 - PC1.0 - XB1.0 ?.
// DEST PC1.2.1 0x00A1BA80 XB1.2.1 ? PC1.2 0x00A1B7A0 PC1.1 - PC1.0 - XB1.0 ?.
// GLOBAL PC1.2.1 0x00B09414 XB1.2.1 0x82A71174 PC1.2 0x00B09414 PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
NiTMap<NiSourceTexture*, unsigned int> TESLandTexture::LandTextureUseMap;
#endif
// The lookup view of the same object.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004C95B0 XB1.2.1 0x821FFEC0 PC1.2 0x004C95B0 PC1.1 0x004C0280 PC1.0 0x004C0160 XB1.0 ?.
bool TESLandTexture::AddToTesTextures()
{
    char pmessage[260];
    char pmessage2[260];
    NiTexture* pTex = spImage;
    if (pTex)
        return false;
    BSTexturePalette* ppal = spTexturePalette;
    if (!ppal)
        return false;
    NiPointer<NiTexture> pimage;
    sprintf(pmessage, "%s\\Landscape\\%s", "Textures", GetTextureName());
#ifdef VIBLIVION
    pimage = ppal->GetTexturePtr(pmessage, 0);
#else
    pimage = ppal->GetTexture(pmessage, 0);
#endif
    if (!pimage)
    {
        if (FileFinder::pFinder && FileFinder::pFinder->Exist(pmessage, pmessage2, 0, 0xFFFFFFFF))
            spImage = NiSourceTexture::Create(pmessage2, NiSourceTexture::ms_kDefaultPrefs, true);
        else
            spImage = NiSourceTexture::Create(pmessage, NiSourceTexture::ms_kDefaultPrefs, true);
        NiTexture* pNew = spImage;
        ppal->SetTexture(pmessage, pNew);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
        TESLandTexture::LandTextureUseMap.SetAt(spImage, 1);
#endif
        return true;
    }
    spImage = (NiSourceTexture*)NiObject::DynamicCast(&NiSourceTexture::ms_RTTI, pimage);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    UInt32 icount = 0;
    TESLandTexture::LandTextureUseMap.GetAt(spImage, icount);
    UInt32 uiNew = icount + 1;
    TESLandTexture::LandTextureUseMap.SetAt(spImage, uiNew);
#endif
    return false;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004C9230 XB1.2.1 0x82200050 PC1.2 0x004C9230 PC1.1 0x004C03F0 PC1.0 0x004C02D0 XB1.0 ?.
bool TESLandTexture::RemoveFromTesTextures()
{
    if (!spImage)
        return false;
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.2 added the use count lookup
    spImage = 0;
    return true;
#else
    UInt32 ilandtexcount = 0;
    TESLandTexture::LandTextureUseMap.GetAt(spImage.m_pObject, ilandtexcount);
    if (spTexturePalette)
    {
        if (spImage.m_pObject->GetRefCount() == ilandtexcount + 1)
        {
            if (--ilandtexcount)
                TESLandTexture::LandTextureUseMap.SetAt(spImage.m_pObject, ilandtexcount);
            else
                TESLandTexture::LandTextureUseMap.RemoveAt(spImage.m_pObject);
            spImage = 0;
            return true;
        }
    }
    else
    {
        if (spImage.m_pObject->GetRefCount() == ilandtexcount)
        {
            if (--ilandtexcount)
                TESLandTexture::LandTextureUseMap.SetAt(spImage.m_pObject, ilandtexcount);
            else
                TESLandTexture::LandTextureUseMap.RemoveAt(spImage.m_pObject);
            spImage = 0;
            return true;
        }
    }
    return false;
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004C9300 XB1.2.1 0x82200120 PC1.2 0x004C9300 PC1.1 - PC1.0 - XB1.0 ?.
bool TESLandTexture::AttemptFreeAllLandTextures()
{
    bool bReleased = false;
    for (BSSimpleList<TESLandTexture*>* pNode = pDataHandler->GetLandTextList(); pNode; pNode = pNode->m_pkNext)
    {
        if (pNode->IsEmpty())
            break;
        if (((TESLandTexture*)pNode->m_item)->RemoveFromTesTextures())
            bReleased = true;
    }
    return bReleased;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004C8D00 XB1.2.1 ? PC1.2 F0x006D06F0 PC1.1 F0x00405380 PC1.0 F0x004055E0 XB1.0 ?.
BSSimpleList<TESGrass*>* TESLandTexture::GetGrassList()
{
    return &TextureGrassList;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004C8D10 XB1.2.1 ? PC1.2 0x004C8D10 PC1.1 0x004BFE40 PC1.0 0x004BFD20 XB1.0 ?.
MATERIAL_TYPE TESLandTexture::GetHavokMaterialType()
{
    return (MATERIAL_TYPE)HavokData.cMaterialType;
}


// FUNCTION PC1.2.1 0x004C16A0 XB1.2.1 ? PC1.2 0x004C16B0 PC1.1 0x004BC3D0 PC1.0 0x004BC5A0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004C8D20 XB1.2.1 ? PC1.2 0x004C8D20 PC1.1 0x004BFE50 PC1.0 0x004BFD30 XB1.0 ?.
UInt8 TESLandTexture::GetSpecularExponent()
{
    return cSpecularExponent;
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
BSSimpleList<TESLandTexture*>* TESDataHandler::GetLandTextList()
{
    return &listLandTexts;
}
