// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiStream.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoneLODController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiKeyframeManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoundingVolume.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBBlock.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBChip.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBDynamicSet.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffect.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiImageReader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiOldScreenSpace.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiMemStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSearchPath.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSemaphore.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiThread.h"
#include "Oblivion/Interface/Tile.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdlib.h>
#include <string.h>
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESTexture.h"
// Explicit specialization defined below (declared before first use).
template <>
NiTStringTemplateMap<NiTPointerMap<char const *,NiObject * (*)(void)>, NiObject * (*)(void) >::~NiTStringTemplateMap();


// FUNCTION PC1.2.1 0x007138D0 XB1.2.1 ? PC1.2 0x008DEF60 PC1.1 F0x007414F0 PC1.0 0x00856540 XB1.0 ?.
template <>
inline NiTPointerMap<char const *, unsigned short >::~NiTPointerMap()
{
    this->RemoveAll();
}
// FUNCTION PC1.2.1 0x00713940 XB1.2.1 ? PC1.2 0x008DEFD0 PC1.1 0x0070DE30 PC1.0 0x0070E090 XB1.0 ?.
template <>
NiTStringTemplateMap<NiTPointerMap<char const *, unsigned short>, unsigned short >::~NiTStringTemplateMap()
{
    if (m_bCopy)
    {
        for (UInt32 i = 0; i < m_uiHashSize; i++)
        {
            NiTMapItem<const char*, unsigned short >* pkItem = m_ppkHashTable[i];
            while (pkItem)
            {
                NiTMapItem<const char*, unsigned short >* save = pkItem;
                pkItem = pkItem->m_pkNext;
                delete[] (char*)save->m_key;
            }
        }
    }
}
// The implicit destructor only tail-jumps to the base destructor above.
// FUNCTION PC1.2.1 0x007146A0 XB1.2.1 ? PC1.2 0x008DFD30 PC1.1 0x0070EAE0 PC1.0 0x0070ED40 XB1.0 ?.

// FUNCTION PC1.2.1 0x007127A0 XB1.2.1 0x82603660 PC1.2 0x008DDE00 PC1.1 0x0070DD60 PC1.0 0x0070DFC0 XB1.0 ?.

// FUNCTION PC1.2.1 0x007127C0 XB1.2.1 ? PC1.2 0x008DDE20 PC1.1 0x0070DBF0 PC1.0 0x00861630 XB1.0 ?.
template NiTMapBase<NiTPointerAllocator<unsigned int>, const char *, NiObject * (*)(void) >::~NiTMapBase();

// FUNCTION PC1.2.1 0x00712810 XB1.2.1 0x82603BA8 PC1.2 0x008DDEA0 PC1.1 0x0070DB60 PC1.0 0x0070DDA0 XB1.0 ?.
template NiTMapBase<NiTPointerAllocator<unsigned int>, const char *, unsigned short >::~NiTMapBase();

// FUNCTION PC1.2.1 0x00712310 XB1.2.1 ? PC1.2 0x008DD970 PC1.1 0x0070D630 PC1.0 0x0070D800 XB1.0 ?.
template NiTArray<NiObjectGroup * >::~NiTArray();

// FUNCTION PC1.2.1 0x00713810 XB1.2.1 ? PC1.2 0x008DEEA0 PC1.1 0x0070DD80 PC1.0 0x00861650 XB1.0 ?.
template <>
NiTPointerMap<char const *,NiObject * (*)(void)>::~NiTPointerMap()
{
    this->RemoveAll();
}



// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00714710 XB1.2.1 0x82604F40 PC1.2 0x008DFDA0 PC1.1 0x0070FA10 PC1.0 0x0070FC70 XB1.0 ?.
void NiStream::_SDMInit()
{
    // error initialization
//*** SAS - 040225 - START
    //ResetLastErrorInfo();
//*** SAS - 040225 - END

    // init create function map
    ms_pkLoaders = new NiTStringPointerMap<CreateFunction>(59, false);
    ms_pkPostProcessFunctions = new NiTArray<PostProcessFunction>(0, 3);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00711F80 XB1.2.1 0x82602C68 PC1.2 0x008DD5E0 PC1.1 0x0070D230 PC1.0 0x0070D400 XB1.0 ?.
void NiStream::_SDMShutdown()
{
    delete ms_pkLoaders;
    delete ms_pkPostProcessFunctions;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00713E50 XB1.2.1 0x826051D8 PC1.2 0x008DF4E0 PC1.1 0x0070F240 PC1.0 0x0070F4A0 XB1.0 ?.
void NiStream::InsertObject(NiObject* pkObject)
{
#ifdef _DEBUG
    assert(pkObject);

    for (unsigned int i = 0; i < m_kTopObjects.GetSize(); i++)
    {
        assert(pkObject != m_kTopObjects.GetAt(i));
    }
#endif
    
    m_kTopObjects.Add(pkObject);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00712930 XB1.2.1 0x82604100 PC1.2 0x008DDFC0 PC1.1 0x0070E0F0 PC1.0 0x0070E350 XB1.0 ?.
void NiStream::RemoveAllObjects()
{
    ms_kCleanupCriticalSection.Lock();
    assert(m_kRegisterMap.GetCount() == 0);

    m_kTopObjects.RemoveAll();
    ms_kCleanupCriticalSection.Unlock();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00712520 XB1.2.1 0x82603160 PC1.2 0x008DDB80 PC1.1 0x0070D7B0 PC1.0 0x0070D9F0 XB1.0 ?.
NiObject* NiStream::CreateObjectByRTTI(const char* pcRTTI)
{
    CreateFunction pfnCreate;
    bool bFound = ms_pkLoaders->GetAt(pcRTTI, pfnCreate);
    if (!bFound)
        return NULL;

    return pfnCreate();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00712590 XB1.2.1 0x82603318 PC1.2 0x008DDBF0 PC1.1 0x0070D820 PC1.0 0x0070DA60 XB1.0 ?.
SInt32 NiStream::RegisterLoader(const char* pcName, CreateFunction pfnFunc)
{    
#ifdef _DEBUG
    bool bRegistered;
    CreateFunction pfnExistingFunc;
    bRegistered = ms_pkLoaders->GetAt(pcName, pfnExistingFunc);
    assert(!bRegistered || pfnExistingFunc == pfnFunc);
#endif

    ms_pkLoaders->SetAt(pcName, pfnFunc);
    return 0;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007125B0 XB1.2.1 0x82603350 PC1.2 0x008DDC10 PC1.1 0x0070D840 PC1.0 0x0070DA80 XB1.0 ?.
void NiStream::UnregisterLoader(const char* pcClassName)
{
    ms_pkLoaders->RemoveAt(pcClassName);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00714680 XB1.2.1 0x82604AA0 PC1.2 0x008DFD10 PC1.1 0x0070F9A0 PC1.0 0x0070FC00 XB1.0 ?.
void NiStream::RegisterPostProcessFunction(PostProcessFunction pfnFunc)
{
#ifdef _DEBUG
    // Assert that this function has not already been registered.
    for (unsigned int ui = 0; ui < ms_pkPostProcessFunctions->GetSize(); ui++)
    {
        PostProcessFunction pfnExistingFunc = ms_pkPostProcessFunctions
            ->GetAt(ui);
        assert(pfnExistingFunc != pfnFunc);
    }
#endif

    ms_pkPostProcessFunctions->AddFirstEmpty(pfnFunc);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007125D0 XB1.2.1 ? PC1.2 0x008DDC30 PC1.1 0x0070D860 PC1.0 0x0070DAA0 XB1.0 ?.
void NiStream::UnregisterPostProcessFunction(PostProcessFunction pfnFunc)
{
    for (unsigned int ui = 0; ui < ms_pkPostProcessFunctions->GetSize(); ui++)
    {
        PostProcessFunction pfnExistingFunc = ms_pkPostProcessFunctions
            ->GetAt(ui);
        if (pfnExistingFunc == pfnFunc)
        {
            ms_pkPostProcessFunctions->RemoveAt(ui);
            break;
        }
    }
}

// GLOBAL PC1.2.1 0x00B40334 XB1.2.1 0x82A85C44 PC1.2 0x00BA3FEC PC1.1 0x00B61F0C PC1.0 0x00B48284 XB1.0 ?. Name src: inferred
NiStream::CreateSearchPathFunction NiStream::ms_pfnCreateSearchPath;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00711EF0 XB1.2.1 0x82603048 PC1.2 0x008DD550 PC1.1 0x0070D1B0 PC1.0 0x0070D380 XB1.0 ?.
NiSearchPath* NiSearchPath::GetSearchPath()
{
    if (NiStream::ms_pfnCreateSearchPath)
        return NiStream::ms_pfnCreateSearchPath();
    return new NiSearchPath;
}

// FUNCTION PC1.2.1 0x00713A30 XB1.2.1 0x82603F60 PC1.2 0x008DF0C0 PC1.1 0x0070EE90 PC1.0 0x0070F0F0 XB1.0 ?.
NiStream::NiStream()
    :
    m_kGroups(0, 1), m_kObjects(0, 0x400),
    m_kTopObjects(0, 1), m_kRegisterMap(37), m_pkThread(0),
    m_pkBGLoadProc(0)
{

    ResetLastErrorInfo();
    // error messages

    // input and output streams
    m_pkIstr = 0;
    m_pkOstr = 0;

    // file version
    // Initialize to maximum number for this rare case:
    // Code involving serialization requiring a newer version than
    // the client is currently using, is provided to client. That 
    // serialization code needs to be aware of the version the client is using.
    // It then saves to the older format, rather than just the latest format.
    m_uiNifFileVersion = ms_uiNifMaxVersion;
    m_uiNifFileUserDefinedVersion = ms_uiNifMaxUserDefinedVersion;

    // endianness export/import option
    m_bSourceIsLittleEndian = m_bSaveLittleEndian = true;

    // filename storage
    m_acFileName[0] = '\0';

    // image sharing
    m_spTexturePalette = NiTexturePalette::k_pGlobalPalette;

    // linking
    m_uiLinkIndex = 0;
    m_uiLinkBlockIndex = 0;

    m_pkSearchPath = NiSearchPath::GetSearchPath();

    m_eBackgroundLoadStatus = IDLE;

    // error messages
    ResetLastErrorInfo();
}

// Locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00713C60 XB1.2.1 0x82605020 PC1.2 0x008DF2F0 PC1.1 0x0070F0B0 PC1.0 0x0070F310 XB1.0 ?.
NiStream::~NiStream()
{
    delete m_pkIstr;
    delete m_pkOstr;

    RemoveAllObjects();

    m_spTexturePalette = 0;

    delete m_pkSearchPath;
    delete m_pkBGLoadProc;

    // If any background load was done, make sure it was properly shut down:
    assert(m_eBackgroundLoadStatus == IDLE);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007120F0 XB1.2.1 0x82602D30 PC1.2 0x008DD750 PC1.1 0x0070D430 PC1.0 0x0070D600 XB1.0 ?.
bool NiStream::Load(NiBinaryStream* pkIstr)
{
    assert(pkIstr != NULL);

    if (!*pkIstr)
    {
        m_pkIstr = 0;
        return false;
    }

    m_pkIstr = pkIstr;

    bool bResult = LoadStream();

    m_pkIstr = 0;

    return bResult;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00712070 XB1.2.1 0x82602CD8 PC1.2 0x008DD6D0 PC1.1 0x0070D3C0 PC1.0 0x0070D590 XB1.0 ?.
bool NiStream::Load(char* pcBuffer, SInt32 iBufferSize)
{
    // new input character stream
    NiMemStream kIstr(pcBuffer, iBufferSize);

    bool bResult = Load(&kIstr);

    return bResult;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (assert(pcFileName);strcpy -> NiStrcpy; +,sizeof(m_acFileName); strcpy -> NiStrcpy; +,NI_MAX_PATH).
// FUNCTION PC1.2.1 0x00711FC0 XB1.2.1 0x82603210 PC1.2 0x008DD620 PC1.1 0x0070D2F0 PC1.0 0x0070D4C0 XB1.0 ?.
bool NiStream::Load(const char* pcFileName)
{
    // save filename & convert to standard format
    NiStrcpy(m_acFileName, sizeof(m_acFileName), pcFileName);
    NiStandardizeFilePath(m_acFileName);
    m_pkSearchPath->SetReferencePath(m_acFileName);

    // create new input file stream
    NiFile* kIst = NiFile::GetFile(m_acFileName, NiFile::READ_ONLY);
    if (!kIst || !*kIst)
    {
        delete kIst;
        m_uiLastError = FILE_NOT_LOADED;
        NiStrcpy(m_acLastErrorMessage, NI_MAX_PATH, "Cannot open file.");
        return false;
    }

    bool bResult = Load(kIst);
    delete kIst;

    return bResult;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00712260 XB1.2.1 0x82602DB0 PC1.2 0x008DD8C0 PC1.1 0x0070D590 PC1.0 0x0070D760 XB1.0 ?.
bool NiStream::Save(NiBinaryStream* pkOstr)
{
    assert(pkOstr != NULL);

    m_pkOstr = pkOstr;

    bool bResult = SaveStream();

    m_pkOstr = 0;

    return bResult;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007121D0 XB1.2.1 0x82603538 PC1.2 0x008DD830 PC1.1 0x0070D510 PC1.0 0x0070D6E0 XB1.0 ?.
bool NiStream::Save(char*& pcBuffer, SInt32& iBufferSize)
{
    // create new output character stream
    NiMemStream kMemStream;

    bool bResult = Save(&kMemStream);

    iBufferSize = kMemStream.GetSize();
    pcBuffer = (char *) kMemStream.Str();

    return bResult;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00712140 XB1.2.1 0x82603458 PC1.2 0x008DD7A0 PC1.1 0x0070D470 PC1.0 0x0070D640 XB1.0 ?.
bool NiStream::Save(const char* pcFileName)
{
    NiStrcpy(m_acFileName, sizeof(m_acFileName), pcFileName);
    NiStandardizeFilePath(m_acFileName);
    m_pkSearchPath->SetReferencePath(m_acFileName);

    NiFile* pkOstr = NiFile::GetFile(pcFileName, NiFile::WRITE_ONLY);
    if (!pkOstr || !pkOstr->operator bool())
    {
        delete pkOstr;
        return false;
    }
    bool bResult = Save(static_cast<NiBinaryStream*>(pkOstr));
    delete pkOstr;
    return bResult;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007124A0 XB1.2.1 0x826030B8 PC1.2 0x008DDB00 PC1.1 0x0070D730 PC1.0 0x0070D970 XB1.0 ?.
NiObject* NiStream::GetObjectFromLinkID()
{
    UInt32 index = m_uiLinkIndex++;
    UInt32 uiLinkID = m_kLinkIDs.m_pBase[index];
    if (uiLinkID == 0xFFFFFFFF)
        return 0;
    return m_kObjects.m_pBase[uiLinkID];
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007124D0 XB1.2.1 0x826030F0 PC1.2 0x008DDB30 PC1.1 0x0070D760 PC1.0 0x0070D9A0 XB1.0 ?.
UInt32 NiStream::GetNumberOfLinkIDs()
{
    UInt32 index = m_uiLinkBlockIndex++;
    return m_kLinkIDBlocks.m_pBase[index];
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x007124F0 XB1.2.1 0x82603110 PC1.2 0x008DDB50 PC1.1 0x0070D780 PC1.0 0x0070D9C0 XB1.0 ?.
UInt32 NiStream::GetLinkIDFromObject(const NiObject* pkObject)
{
    if (!pkObject)
        return 0xFFFFFFFF;
    UInt32 uiLinkID = 0xFFFFFFFF;
    m_kRegisterMap.GetAt(pkObject, uiLinkID);
    return uiLinkID;
}

// Byte order of the running platform: NIF data is swapped when it differs. Xenon is big-endian.
#ifdef XENON
#define NI_STREAM_PLATFORM_LITTLE_ENDIAN false
#else
#define NI_STREAM_PLATFORM_LITTLE_ENDIAN true
#endif

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00712C00 XB1.2.1 0x826043F0 PC1.2 0x008DE290 PC1.1 0x0070E360 PC1.0 0x0070E5C0 XB1.0 ?.
bool NiStream::LoadHeader()
{
    // read NIF file header
    const int iLineCount = 128;
    char acLine[iLineCount];

    m_pkIstr->GetLine(acLine, iLineCount);
    
    if (strstr(acLine, "File Format") == NULL)
    {
        m_uiLastError = NOT_NIF_FILE;
        NiStrcpy(m_acLastErrorMessage, NI_MAX_PATH, "Not a NIF file");
        return false;
    }

    m_pkIstr->SetEndianSwap(!NI_STREAM_PLATFORM_LITTLE_ENDIAN);
    NiStreamLoadBinary(*this, m_uiNifFileVersion);

    if (m_uiNifFileVersion < ms_uiNifMinVersion)
    {
        m_uiLastError = OLDER_VERSION;
        NiStrcpy(m_acLastErrorMessage, NI_MAX_PATH, 
            "NIF version is too old.");
        return false;
    }
    
    if (m_uiNifFileVersion > ms_uiNifMaxVersion)
    {
        m_uiLastError = LATER_VERSION;
        NiStrcpy(m_acLastErrorMessage, NI_MAX_PATH, "Unknown NIF version.");
        return false;
    }

    // Old files all little endian by default.
    m_bSourceIsLittleEndian = true;
    if (m_uiNifFileVersion >= 0x14000003)
        NiStreamLoadBinary(*this, m_bSourceIsLittleEndian);
    if (m_bSourceIsLittleEndian != NI_STREAM_PLATFORM_LITTLE_ENDIAN && NiBinaryStream::GetEndianMatchHint())
    {
        m_uiLastError = ENDIAN_MISMATCH;
            NiStrcpy(m_acLastErrorMessage, NI_MAX_PATH, 
            "Endian mismatch.");
        return false;
    }

    if (m_uiNifFileVersion >= 0x0A000108)
    {
        NiStreamLoadBinary(*this, m_uiNifFileUserDefinedVersion);
        if (m_uiNifFileVersion == 0x0A000165)
            m_uiNifFileUserDefinedVersion = 1;
    }

    if (m_uiNifFileUserDefinedVersion < NiStream::ms_uiNifMinUserDefinedVersion)
    {
        m_uiLastError = OLDER_VERSION;
        NiStrcpy(m_acLastErrorMessage, NI_MAX_PATH,
            "NIF user defined version is too old.");
        return false;
    }
    
    if (m_uiNifFileUserDefinedVersion > ms_uiNifMaxUserDefinedVersion)
    {
        m_uiLastError = LATER_VERSION;
        NiStrcpy(m_acLastErrorMessage, NI_MAX_PATH,
            "Unknown NIF user defined version.");
        return false;
    }

    unsigned int uiObjects;
    NiStreamLoadBinary(*this, uiObjects);
    m_kObjects.SetSize(uiObjects);

    m_BSStreamHeader.uiVersion = 0;
    if (m_uiNifFileVersion > 0x0A000100 &&
        (m_uiNifFileVersion <= 0x0A000108 ||
            m_uiNifFileUserDefinedVersion != 0))
    {
        if (m_uiNifFileVersion > 0x0A000101)
        {
            NiStreamLoadBinary(*this, m_BSStreamHeader.uiVersion);
            if (m_uiNifFileVersion == 0x0A000102)
                m_uiNifFileVersion = 0x0A000101;
        }
        UInt8 ucsize;
        NiStreamLoadBinary(*this, ucsize);
        NiStreamLoadChars(*this, m_BSStreamHeader.pAuthor, ucsize);
        NiStreamLoadBinary(*this, ucsize);
        NiStreamLoadChars(*this, m_BSStreamHeader.pProcessScript, ucsize);
        NiStreamLoadBinary(*this, ucsize);
        NiStreamLoadChars(*this, m_BSStreamHeader.pExportScript, ucsize);
    }

    m_pkIstr->SetEndianSwap(m_bSourceIsLittleEndian != NI_STREAM_PLATFORM_LITTLE_ENDIAN);
    return true;
}

// Name & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00712F10 XB1.2.1 0x82604810 PC1.2 0x008DE5A0 PC1.1 0x0070E650 PC1.0 0x0070E8B0 XB1.0 ?.
void NiStream::LoadTopLevelObjects()
{
    unsigned int uiTopObjects;

    assert(m_kTopObjects.GetSize() == 0);
    NiStreamLoadBinary(*this, uiTopObjects);
    m_kTopObjects.SetSize(uiTopObjects);
    for (unsigned int i = 0; i < uiTopObjects; i++)
    {
        UInt32 uiLinkID;
        NiStreamLoadBinary(*this, uiLinkID);
        NiObject* pkObject;
        if (uiLinkID == 0xFFFFFFFF)
            pkObject = 0;
        else
            pkObject = m_kObjects.m_pBase[uiLinkID];
        m_kTopObjects.SetAt(i, pkObject);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00712550 XB1.2.1 0x826031C0 PC1.2 0x008DDBB0 PC1.1 0x0070D7E0 PC1.0 0x0070DA20 XB1.0 ?.
NiObjectGroup* NiStream::GetGroupFromID(UInt32 uiID) const
{
    return m_kGroups.GetAt(uiID);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00712560 XB1.2.1 ? PC1.2 0x008DDBC0 PC1.1 0x0070D7F0 PC1.0 0x0070DA30 XB1.0 ?.
UInt32 NiStream::GetIDFromGroup(NiObjectGroup* pkGroup) const
{
    for (unsigned int uiGroup = 0; uiGroup < m_kGroups.GetSize(); uiGroup++)
    {
        if (pkGroup == m_kGroups.GetAt(uiGroup))
        {
            return uiGroup;
        }
    }
    return 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00713180 XB1.2.1 0x82604AD0 PC1.2 0x008DE810 PC1.1 0x0070E890 PC1.0 0x0070EAF0 XB1.0 ?.
void NiStream::SaveHeader()
{
    m_pkOstr->SetEndianSwap(!NI_STREAM_PLATFORM_LITTLE_ENDIAN);
    m_pkOstr->PutS("Gamebryo File Format, Version 20.0.0.5\n");
    NiStreamSaveBinary(*this, ms_uiNifMaxVersion);
    NiStreamSaveBinary(*this, m_bSaveLittleEndian);
    NiStreamSaveBinary(*this, ms_uiNifMaxUserDefinedVersion);
    NiStreamSaveBinary(*this, m_kObjects.GetSize());

    if (ms_uiNifMaxUserDefinedVersion != 0)
    {
        NiStreamSaveBinary(*this, m_BSStreamHeader.uiVersion);

        UInt8 ucsize = static_cast<UInt8>(strlen(m_BSStreamHeader.pAuthor) + 1);
        NiStreamSaveBinary(*this, ucsize);
        NiStreamSaveBinary(*this, m_BSStreamHeader.pAuthor, ucsize);

        ucsize = static_cast<UInt8>(strlen(m_BSStreamHeader.pProcessScript) + 1);
        NiStreamSaveBinary(*this, ucsize);
        NiStreamSaveBinary(*this, m_BSStreamHeader.pProcessScript, ucsize);

        ucsize = static_cast<UInt8>(strlen(m_BSStreamHeader.pExportScript) + 1);
        NiStreamSaveBinary(*this, ucsize);
        NiStreamSaveBinary(*this, m_BSStreamHeader.pExportScript, ucsize);
    }

#ifdef XENON
    m_pkOstr->SetEndianSwap(m_bSaveLittleEndian); // big-endian platform: swap exactly when saving little-endian
#else
    int swap = m_bSaveLittleEndian ^ 1;
    m_pkOstr->SetEndianSwap(*(bool*)&swap);
#endif
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00713390 XB1.2.1 0x82603840 PC1.2 0x008DEA20 PC1.1 0x0070EA80 PC1.0 0x0070ECE0 XB1.0 ?.
void NiStream::SaveTopLevelObjects()
{
    unsigned int uiTopObjects = m_kTopObjects.GetSize();
    NiStreamSaveBinary(*this, uiTopObjects);

    for (unsigned int i = 0; i < uiTopObjects; i++)
    {
        SaveLinkID(m_kTopObjects.GetAt(i));
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00712710 XB1.2.1 0x826033F8 PC1.2 0x008DDD70 PC1.1 0x0070D9B0 PC1.0 0x0070DBF0 XB1.0 ?.
void NiStream::RegisterObjects()
{
    for (unsigned int i = 0; i < m_kTopObjects.GetSize(); i++)
    {
        NiObject* pkObject = m_kTopObjects.GetAt(i);
        assert(pkObject);
        pkObject->RegisterStreamables(*this);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00712740 XB1.2.1 ? PC1.2 0x008DDDA0 PC1.1 0x0070DA70 PC1.0 0x0070DCB0 XB1.0 ?.
void NiStream::SetTexture(char* pcURL, NiTexture* pkTexture)
{
    m_spTexturePalette->SetTexture(pcURL, pkTexture);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00712750 XB1.2.1 0x82603638 PC1.2 0x008DDDB0 PC1.1 0x0070DA80 PC1.0 0x0070DCC0 XB1.0 ?.
NiTexture* NiStream::GetTexture(char* pcURL, NiTexture* pkSelf) const
{
    if (m_spTexturePalette)
        return m_spTexturePalette->GetTexture(pcURL, pkSelf);
    else
        return NULL;
}

#ifdef VIBLIVION
NiPointer<NiTexture> NiStream::GetTexturePtr(char* pcURL, NiTexture* pkSelf) const
{
    if (m_spTexturePalette)
        return m_spTexturePalette->GetTexturePtr(pcURL, pkSelf);
    return NiPointer<NiTexture>(0);
}
#endif

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Swaps the palette under the cleanup lock (the background loader reads it).
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x0070D9E0 PC1.0 0x0070DC20 XB1.0 ?.
void NiStream::SetTexturePalette(NiTexturePalette* pkTexturePalette)
{
    LockCleanupSection();
    m_spTexturePalette = pkTexturePalette;
    UnlockCleanupSection();
}
#endif

// FUNCTION PC1.2.1 0x00712770 XB1.2.1 ? PC1.2 0x008DDDD0 PC1.1 0x0070DAA0 PC1.0 0x0070DCE0 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00712980 XB1.2.1 0x82604180 PC1.2 0x008DE010 PC1.1 0x0070E140 PC1.0 0x0070E3A0 XB1.0 ?.
void NiStream::ChangeObject(NiObject* pkNewObject)
{
    m_kObjects.SetAt(m_uiLoad, pkNewObject);
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00713F00 XB1.2.1 0x826052A0 PC1.2 0x008DF590 PC1.1 0x0070F2E0 PC1.0 0x0070F540 XB1.0 ?.
bool NiStream::RegisterSaveObject(NiObject* pkObject)
{
    UInt32 linkID;
    if (m_kRegisterMap.GetAt(pkObject, linkID))
        return false;
    m_kRegisterMap.SetAt(pkObject, m_kObjects.GetSize());
    m_kObjects.Add(pkObject);
    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00712A20 XB1.2.1 0x82604230 PC1.2 0x008DE0B0 PC1.1 0x0070E1D0 PC1.0 0x0070E430 XB1.0 ?.
void NiStream::ReadLinkID()
{
    unsigned int uiLinkID;
    NiStreamLoadBinary(*this, uiLinkID);
    m_kLinkIDs.Add(uiLinkID);
}

// Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x00712A90 XB1.2.1 0x82604290 PC1.2 0x008DE120 PC1.1 0x0070E240 PC1.0 0x0070E4A0 XB1.0 ?.
NiObject* NiStream::ResolveLinkID()
{
    // As of NIF version 5.0.0.1, all objects are created before LoadBinary
    // is called for any object, so this function can be called by LoadBinary
    // to read a link id and immediately resolve it, rather than the process
    // of reading the link id with ReadLinkID in LoadBinary and then resolving
    // the link if by calling GetObjectFromLinkID in LinkObject
    
    assert(GetFileVersion() >= GetVersion(5, 0, 0, 1));

    unsigned int uiLinkID;
    NiStreamLoadBinary(*this, uiLinkID);
    if (uiLinkID == 0xFFFFFFFF)
        return 0;
    return m_kObjects.m_pBase[uiLinkID];
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00712AE0 XB1.2.1 0x82604310 PC1.2 0x008DE170 PC1.1 0x0070E290 PC1.0 0x0070E4F0 XB1.0 ?.
unsigned int NiStream::ReadMultipleLinkIDs()
{
    unsigned int uiNum;
    NiStreamLoadBinary(*this, uiNum);
    m_kLinkIDBlocks.Add(uiNum);
    for (unsigned int ui = 0; ui < uiNum; ui++)
    {
        ReadLinkID();
    }
    return uiNum;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00712BC0 XB1.2.1 0x826036D8 PC1.2 0x008DE250 PC1.1 0x0070E320 PC1.0 0x0070E580 XB1.0 ?.
void NiStream::SetNumberOfLinkIDs(unsigned int uiLinks)
{
    m_kLinkIDBlocks.Add(uiLinks);
}

// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x00713FF0 XB1.2.1 0x826053A8 PC1.2 0x008DF680 PC1.1 0x0070F3C0 PC1.0 0x0070F620 XB1.0 ?.
bool NiStream::LoadRTTI()
{
    UInt16 usRTTICount;
    NiStreamLoadBinary(*this, usRTTICount);

    CreateFunction* ppfnCreate = new CreateFunction[usRTTICount];
    UInt32 i;
    for (i = 0; i < usRTTICount; ++i)
    {
        char aucRTTI[256];
        LoadRTTIString(aucRTTI);
        if (!(ms_pkLoaders->GetAt(aucRTTI, ppfnCreate[i])))
        {
            RTTIError(aucRTTI);
            delete[] ppfnCreate;
            return false;
        }
    }

    for (i = 0; i < m_kObjects.GetAllocatedSize(); i++)
    {
        UInt16 usRTTI;
        NiStreamLoadBinary(*this, usRTTI);
        m_kObjects.Add(ppfnCreate[usRTTI]());
    }

    delete[] ppfnCreate;
    return true;
}

// Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (MAX_RTTI_LEN -> 256).
// FUNCTION PC1.2.1 0x00714240 XB1.2.1 0x826055F8 PC1.2 0x008DF8D0 PC1.1 0x0070F5A0 PC1.0 0x0070F800 XB1.0 ?.
bool NiStream::LoadObject()
{
    CreateFunction pfnCreate;
    char aucRTTI[256];
    LoadRTTIString(aucRTTI);

    bool bFound = ms_pkLoaders->GetAt(aucRTTI, pfnCreate);
    if (!bFound)
    {
        RTTIError(aucRTTI);
        return false;
    }

    NiObject* pkObject = pfnCreate();
    m_kObjects.Add(pkObject);
    pkObject->LoadBinary(*this);
    return true;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiStream::DoThreadPause()
{
    if (m_eBackgroundLoadStatus == PAUSING)
    {
        m_eBackgroundLoadStatus = PAUSED;
        m_pkThread->Suspend();
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00713030 XB1.2.1 0x82604950 PC1.2 0x008DE6C0 PC1.1 0x0070E760 PC1.0 0x0070E9C0 XB1.0 ?.
void NiStream::LoadObjectGroups()
{
    // load number of groups
    unsigned int uiNumGroups;
    NiStreamLoadBinary(*this, uiNumGroups);

    ++uiNumGroups; // add extra for null group at index 0
    m_kGroups.SetSize(uiNumGroups);
    m_kGroups.SetAt(0, 0); 
    for (unsigned int uiGroup = 1; uiGroup < uiNumGroups; uiGroup++)
    {
        unsigned int uiSize;
        NiStreamLoadBinary(*this, uiSize);
        NiObjectGroup* pkGroup = new NiObjectGroup(uiSize);
        m_kGroups.SetAt(uiGroup, pkGroup);
    }

}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00714390 XB1.2.1 0x82605750 PC1.2 0x008DFA20 PC1.1 0x0070F6B0 PC1.0 0x0070F910 XB1.0 ?.
bool NiStream::LoadStream()
{
    if (!LoadHeader())
        return false;

    // Initialize m_uiLoad, m_uiLink, and m_uiPostLink so that progress of
    // background loading thread can be estimated. This has to be postponed
    // until after the header has been read because 
    // m_kObjects.GetAllocatedSize is used in progress estimation.
    m_uiLoad = m_uiLink = m_uiPostLink = 0;

    //Removing all objects can release shared resources.  We must lock this
    //with the stream cleanup critical section.
    RemoveAllObjects();

    const bool newFormat = GetFileVersion() >= 0x05000001;
    if (newFormat && !LoadRTTI())
        return false;

    if (GetFileVersion() >= 0x05000006)
        LoadObjectGroups();

    const UInt32 uiObjects = m_kObjects.GetAllocatedSize();
    for (; m_uiLoad < uiObjects; ++m_uiLoad)
    {
        if (m_eBackgroundLoadStatus == CANCELLING)
        {
            FreeLoadData();
            return false;
        }
        DoThreadPause();

        if (newFormat)
            m_kObjects.GetAt(m_uiLoad)->LoadBinary(*this);
        else if (!LoadObject())
        {
            FreeLoadData();
            return false;
        }
    }

    LoadTopLevelObjects();

    for (; m_uiLink < uiObjects; ++m_uiLink)
    {
        DoThreadPause();
        m_kObjects.GetAt(m_uiLink)->LinkObject(*this);
    }

    for (; m_uiPostLink < uiObjects; ++m_uiPostLink)
    {
        DoThreadPause();
        m_kObjects.GetAt(m_uiPostLink)->PostLinkObject(*this);
    }

    if (m_eBackgroundLoadStatus == CANCELLING)
    {
        FreeLoadData();
        return false;
    }
    if (m_eBackgroundLoadStatus == PAUSING)
    {
        DoThreadPause();
    }

    if (ms_pkPostProcessFunctions->GetEffectiveSize() > 0)
    {
        for (UInt32 ui = 0; ui < m_kTopObjects.GetSize(); ++ui)
        {
            NiObject* pkTopObject = m_kTopObjects.GetAt(ui);
            if (!pkTopObject)
                continue;
            for (UInt32 uj = 0; uj < ms_pkPostProcessFunctions->GetSize(); ++uj)
            {
                PostProcessFunction pfnFunc =
                    ms_pkPostProcessFunctions->GetAt(uj);
                if (pfnFunc)
                    pfnFunc(*this, pkTopObject);
            }
        }
    }

    if (m_eBackgroundLoadStatus == CANCELLING)
    {
        FreeLoadData();
        return false;
    }

    SetSelectiveUpdateFlagsForOldVersions();

    FreeLoadData();

    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x00712640 XB1.2.1 0x82603708 PC1.2 0x008DDCA0 PC1.1 0x0070D8D0 PC1.0 0x0070DB10 XB1.0 ?.
void NiStream::SetSelectiveUpdateFlagsTTTFRecursive(NiAVObject* pkAVObject)
{
    pkAVObject->SetSelectiveUpdate(true);
    pkAVObject->SetSelectiveUpdateTransforms(true);
    pkAVObject->SetSelectiveUpdatePropertyControllers(true);
    pkAVObject->SetSelectiveUpdateRigid(false);

    NiNode* pkNode = pkAVObject->IsNode();
    if (pkNode)
    {
        for (UInt32 ui = 0; ui < pkNode->GetArrayCount(); ++ui)
        {
            NiAVObject* pkChild = pkNode->GetAt(ui);
            if (pkChild)
                SetSelectiveUpdateFlagsTTTFRecursive(pkChild);
        }
    }
}

// Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiAVObject::IsKindOf; +&; +::ms_RTTI).
// FUNCTION PC1.2.1 0x007126A0 XB1.2.1 0x82603798 PC1.2 0x008DDD00 PC1.1 0x0070D940 PC1.0 0x0070DB80 XB1.0 ?.
void NiStream::SetSelectiveUpdateFlagsForOldVersions()
{
    // Set selective update flags
    if (GetFileVersion() < GetVersion(4, 1, 0, 12))
    {
        for (unsigned int i = 0; i < m_kObjects.GetSize(); i++)
        {
            NiObject* pkObject = m_kObjects.GetAt(i);

            if (NiAVObject::IsKindOf(&NiAVObject::ms_RTTI, pkObject))
            {
                NiAVObject* pkAVObject = (NiAVObject*) pkObject;

                if (pkAVObject->GetParent() == NULL)
                {
                    SetSelectiveUpdateFlagsTTTFRecursive(pkAVObject);
                }
            }
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00713400 XB1.2.1 0x826038D0 PC1.2 0x008DEA90 PC1.1 0x0070EAF0 PC1.0 0x0070ED50 XB1.0 ?.
void NiStream::UpdateObjectGroups()
{
    // make array of object groups, and sum buffer size requirements for
    // each object in the group

    // first, create object group array, init buffer sizes to zero,
    m_kGroups.SetSize(1);
    m_kGroups.SetAt(0, 0);  // first entry is null group
    unsigned int i;
    for (i = 0; i < m_kObjects.GetSize(); i++)
    {
        NiObjectGroup* pkGroup = m_kObjects.GetAt(i)->GetGroup();
        if (pkGroup && !GetIDFromGroup(pkGroup))
        {
            m_kGroups.Add(pkGroup);
            pkGroup->SetSize(0);
        }
    }

    // sum up allocation requirements for each object belonging to a group
    for (i = 0; i < m_kObjects.GetSize(); i++)
    {
        NiObjectGroup* pkGroup = m_kObjects.GetAt(i)->GetGroup();
        if (pkGroup)
        {
            NiObject* pkObject = m_kObjects.GetAt(i);
            pkGroup->SetSize(pkObject->GetBlockAllocationSize() +
                pkGroup->GetSize());
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00713520 XB1.2.1 0x82603A40 PC1.2 0x008DEBB0 PC1.1 0x0070EC00 PC1.0 0x0070EE60 XB1.0 ?.
void NiStream::SaveObjectGroups()
{
    // save number of groups
    NiStreamSaveBinary(*this, m_kGroups.GetSize() - 1);

    // for each group
    for (unsigned int i = 1; i < m_kGroups.GetSize(); i++)
    {
        // save size
        NiStreamSaveBinary(*this, m_kGroups.GetAt(i)->GetSize());
    }
}

// Name src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x007135C0 XB1.2.1 0x82604D68 PC1.2 0x008DEC50 PC1.1 0x0070EC90 PC1.0 0x0070EEF0 XB1.0 ?.
void NiStream::FreeLoadData()
{
    ms_kCleanupCriticalSection.Lock();
#ifndef NDEBUG
    // m_kObjects has a smart pointer reference to each of its objects.
    // There should be at least one more smart pointer reference to each 
    // object. If there isn't, then the object shouldn't be in the NIF file.

    NiTStringPointerMap<unsigned int> kTypeToCount;

    unsigned int i;
    for (i = 0; i < m_kObjects.GetSize(); i++)
    {
        NiObject* pkObject = m_kObjects.GetAt(i);
        if (pkObject && pkObject->GetRefCount() == 1)
        {
            if (NiSourceTexture::GetDestroyAppDataFlag() &&
                NiSourceTexture::GetUsePreloading() &&
                NiPixelData::IsKindOf(&NiPixelData::ms_RTTI, pkObject))
            {
                // NiPixelData may have been released intentionally
                // when the NiSourceTexture was precached
                continue;
            }
            unsigned int uiCount;
            const char* pcRTTIName = pkObject->GetStreamableRTTI()
                ->GetName();
            if (kTypeToCount.GetAt(pcRTTIName, uiCount))
            {
                kTypeToCount.SetAt(pcRTTIName, uiCount + 1);
            }
            else
            {
                kTypeToCount.SetAt(pcRTTIName, 1);
            }
        }
    }
    char acMsg[2 * NI_MAX_PATH];
    NiTMapIterator pos = kTypeToCount.GetFirstPos();
    while (pos)
    {
        const char* pcRTTIName;
        unsigned int uiCount;
        kTypeToCount.GetNext(pos, pcRTTIName, uiCount);

        NiSprintf(acMsg, 2 * NI_MAX_PATH, 
            "Warning: %s contains %d unreferenced %s "
            "objects. These objects will be NiDeleted. Re-exporting the NIF "
            "file will usually eliminate this warning.\n", m_acFileName,
            uiCount, pcRTTIName);
        ((void)0);
    }
#endif

    m_kObjects.RemoveAll();
    m_kLinkIDs.RemoveAll();
    m_kLinkIDBlocks.RemoveAll();
    m_uiLinkIndex = 0;
    m_uiLinkBlockIndex = 0;
    ms_kCleanupCriticalSection.Unlock();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x00713620 XB1.2.1 0x82604DF8 PC1.2 0x008DECB0 PC1.1 0x0070ED00 PC1.0 0x0070EF60 XB1.0 ?.
void NiStream::LoadCString(char*& pcString)
{
    assert(m_pkIstr && pcString == 0);

    int iLength;
    NiStreamLoadBinary(*this, iLength);
    if (iLength > 0)
    {
        pcString = new char[iLength + 1];
        NiStreamLoadBinary(*this, pcString, iLength);
        pcString[iLength] = 0;
    }
    else
        pcString = 0;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: FNV PDB.
// FUNCTION PC1.2.1 0x007136B0 XB1.2.1 0x82604EB0 PC1.2 0x008DED40 PC1.1 0x0070ED90 PC1.0 0x0070EFF0 XB1.0 ?.
void NiStream::LoadRTTIString(char* pcString)
{
    UInt32 uiLength;
    NiStreamLoadBinary(*this, uiLength);
    NiStreamLoadBinary(*this, pcString, uiLength);
    pcString[uiLength] = 0;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00713720 XB1.2.1 0x82603AE8 PC1.2 0x008DEDB0 PC1.1 0x0070EDF0 PC1.0 0x0070F050 XB1.0 ?.
void NiStream::SaveCString(const char* pcString)
{
    assert(m_pkOstr);

    unsigned int uiLength = (pcString ? strlen(pcString) : 0);
    NiStreamSaveBinary(*this, uiLength);
    if (uiLength > 0)
    {
        m_pkOstr->Write(pcString, uiLength);
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0070D270 PC1.0 0x0070D440 XB1.0 ?.
void NiStream::RTTIError(const char* rtti)
{
    m_uiLastError = NO_CREATE_FUNCTION;
    NiStrcpy(m_acLastErrorMessage, sizeof(m_acLastErrorMessage), rtti);
    NiStrcat(m_acLastErrorMessage, sizeof(m_acLastErrorMessage),
        ": cannot find create function.");
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007123C0 XB1.2.1 0x82602EE8 PC1.2 0x008DDA20 PC1.1 0x0070D650 PC1.0 0x0070D820 XB1.0 ?.
template bool NiTMapBase<NiTPointerAllocator<unsigned int>, const char*, unsigned short>::GetAt(const char*, unsigned short&) const;
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00712330 XB1.2.1 0x82602DF8 PC1.2 0x008DD990 PC1.1 F0x00676DF0 PC1.0 F0x006E3B90 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x00714820 XB1.2.1 0x82605C40 PC1.2 0x008DFEB0 PC1.1 0x0070FB10 PC1.0 0x0070FD70 XB1.0 ?.
void NiStream::SaveRTTI()
{
    NiTStringPointerMap<unsigned short> kRTTIMap(37, false);

    unsigned int i;
    for (i = 0; i < m_kObjects.GetSize(); i++)
    {
        unsigned short usRTTI;
        NiObject* pkObject = m_kObjects.GetAt(i);
        const char* pcRTTI = pkObject->GetRTTI()->GetName();
        if (!kRTTIMap.GetAt(pcRTTI, usRTTI))
        {
            assert(kRTTIMap.GetCount() < USHRT_MAX);
            kRTTIMap.SetAt(pcRTTI, kRTTIMap.GetCount());
        }
    }

    unsigned short usRTTICount = kRTTIMap.GetCount();
    const char** ppcRTTI = new const char*[usRTTICount];
    assert(ppcRTTI != NULL);

    NiTMapIterator pos = kRTTIMap.GetFirstPos();

    while (pos)
    {
        const char* pcRTTI;
        unsigned short usRTTI;
        kRTTIMap.GetNext(pos, pcRTTI, usRTTI);
        ppcRTTI[usRTTI] = pcRTTI;
    }

    NiStreamSaveBinary(*this, usRTTICount);
    for (i = 0; i < usRTTICount; i++)
    {
        SaveCString(ppcRTTI[i]);
    }

    NiFree(ppcRTTI);

    for (i = 0; i < m_kObjects.GetSize(); i++)
    {
        NiObject* pkObject = m_kObjects.GetAt(i);
        unsigned short usRTTI;
        const char *pcRTTI = m_kObjects.GetAt(i)->GetRTTI()->GetName();
        bool bFound = kRTTIMap.GetAt(pcRTTI, usRTTI);
        assert(bFound && usRTTI < usRTTICount);
        NiStreamSaveBinary(*this, usRTTI);
    }
}

// Name & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00714B20 XB1.2.1 0x82605E90 PC1.2 0x008E01B0 PC1.1 0x0070FD70 PC1.0 0x0070FFD0 XB1.0 ?.
bool NiStream::SaveStream()
{
    assert(m_kObjects.GetSize() == 0);
    assert(m_kRegisterMap.GetCount() == 0);

    RegisterObjects();
    SaveHeader();
    SaveRTTI();

    UpdateObjectGroups();

        // save object groups
    SaveObjectGroups();

    for (UInt32 i = 0; i < m_kObjects.GetSize(); ++i)
        m_kObjects.GetAt(i)->SaveBinary(*this);

    SaveTopLevelObjects();
    m_kObjects.RemoveAll();
    m_kRegisterMap.RemoveAll();
    return true;
}

// FUNCTION PC1.2.1 0x00714800 XB1.2.1 0x82605F98 PC1.2 0x008DFE90 PC1.1 0x0070FAF0 PC1.0 0x0070FD50 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00711FB0 XB1.2.1 ? PC1.2 0x008DD610 PC1.1 0x0070D260 PC1.0 0x0070D430 XB1.0 ?.
void NiStream::SetLastError(UInt32 error)
{
    m_uiLastError = error;
}

// FUNCTION PC1.2.1 0x007139F0 XB1.2.1 ? PC1.2 0x008DF080 PC1.1 0x0070EE70 PC1.0 0x0070F0D0 XB1.0 ?.
template class NiTPointerMap<char const *,NiObject * (*)(void)>;

// FUNCTION PC1.2.1 0x00712450 XB1.2.1 ? PC1.2 0x008DDAB0 PC1.1 0x0070D6E0 PC1.0 F0x0070D8B0 XB1.0 ?.
template class NiTArray<void (*)(NiStream &,NiObject *)>;

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; NIASSERT -> assert; NIASSERT -> assert).
// FUNCTION PC1.2.1 0x00712290 XB1.2.1 0x826035A0 PC1.2 0x008DD8F0 PC1.1 0x0070D5B0 PC1.0 0x0070D780 XB1.0 ?.
UInt32 NiStream::GetVersionFromString(const char* pcVersionString)
{
    // The version number has format "d.d.d.d" where each '.' 
    // separated element is a number between 0 and 255.  The elements 
    // indicate: 
    // * The first element is the major release version number.  
    // * The second element is the minor release version number.
    // * The third element is the patch release version number.
    // * The fourth element is an Emergent internal development revision 
    //   number.
    //

    enum
    {
        MAX_VERSION_LEN = 15 // "255.255.255.255"
    };

    char acVS[MAX_VERSION_LEN + 1];
    NiStrcpy(acVS, MAX_VERSION_LEN + 1, pcVersionString);

    int iShift = 24;
    unsigned int uiVersion = 0;
    char* pcContext;
    char* pcD = NiStrtok(acVS, ".", &pcContext);
    assert(pcD);
    while (pcD) 
    {
        int iD = atoi(pcD);
        assert((iD >= 0) && (iD <= 255));
        assert(iShift >= 0);
        uiVersion |= (iD << iShift);
        iShift -= 8;
        pcD = NiStrtok(NULL, ".", &pcContext);
    }

    return uiVersion;
}

// INIT PC1.2.1 0x00A09D30 XB1.2.1 ? PC1.2 0x00A05D40 PC1.1 0x009DBEA0 PC1.0 0x009CA850 XB1.0 ?.
// DEST PC1.2.1 0x00A26A80 XB1.2.1 ? PC1.2 0x00A27300 PC1.1 0x009FA6A0 PC1.0 0x009E9030 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FC00 XB1.2.1 ? PC1.2 0x00BA4B00 PC1.1 0x00B62280 PC1.0 0x00B48600 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiCriticalSection NiStream::ms_kCleanupCriticalSection;

// INIT PC1.2.1 0x00A09D50 XB1.2.1 ? PC1.2 0x00A05D60 PC1.1 0x009DBEC0 PC1.0 0x009CA870 XB1.0 ?.
// DEST PC1.2.1 0x00A26A90 XB1.2.1 ? PC1.2 0x00A27310 PC1.1 0x009FA6B0 PC1.0 0x009E9040 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FB8C XB1.2.1 ? PC1.2 0x00BA4A8C PC1.1 0x00AE600C PC1.0 0x00AD09FC XB1.0 ?. Name src: OR PDB
NiSemaphore NiStream::m_kSemaphore;

// Name src: inferred.
// FUNCTION PC1.2.1 0x006D7C20 XB1.2.1 ? PC1.2 0x008DDE70 PC1.1 0x0070DD30 PC1.0 0x0070DF90 XB1.0 ?.
void NiStreamLoadChars(NiStream& stream, char* values, UInt32 count)
{
    NiBinaryStreamLoad(&stream.Istr(), values, count);
}

#include "Gamebryo2.0/CORELIBS/NiMain/NiTArrayImpl.h"

// GLOBAL PC1.2.1 0x00B26DF0 XB1.2.1 ? PC1.2 0x00B2DA10 PC1.1 0x00AE6000 PC1.0 0x00AD09F0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const unsigned int NiStream::ms_uiNifMinVersion = NiStream::GetVersion(4, 2, 1, 0);

// GLOBAL PC1.2.1 0x00B26DF4 XB1.2.1 ? PC1.2 0x00B2DA14 PC1.1 0x00AE6004 PC1.0 0x00AD09F4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const unsigned int NiStream::ms_uiNifMaxVersion = NiStream::GetVersion(20, 0, 0, 5);

// GLOBAL PC1.2.1 0x00B26DF8 XB1.2.1 ? PC1.2 0x00B2DA18 PC1.1 0x00AE6008 PC1.0 0x00AD09F8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const unsigned int NiStream::ms_uiNifMaxUserDefinedVersion = NiStream::GetVersion(0, 0, 0, 11);

// GLOBAL PC1.2.1 0x00B3FB80 XB1.2.1 0x82A85380 PC1.2 0x00BA4A80 PC1.1 0x00B62200 PC1.0 0x00B48580 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiTStringPointerMap<NiStream::CreateFunction>* NiStream::ms_pkLoaders;

// GLOBAL PC1.2.1 0x00B3FB84 XB1.2.1 0x82A85384 PC1.2 0x00BA4A84 PC1.1 0x00B62204 PC1.0 0x00B48584 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiTArray<NiStream::PostProcessFunction>* NiStream::ms_pkPostProcessFunctions;

// GLOBAL PC1.2.1 0x00B3FB88 XB1.2.1 ? PC1.2 0x00BA4A88 PC1.1 0x00B62208 PC1.0 0x00B48588 XB1.0 ?. Name src: OR PDB
const UInt32 NiStream::ms_uiNifMinUserDefinedVersion = NiStream::GetVersion(0, 0, 0, 0);



template <>
NiTPointerMap<char const *,NiObject * (*)(void)>::~NiTPointerMap();

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007137A0 XB1.2.1 ? PC1.2 0x008DEE30 PC1.1 0x0070DB80 PC1.0 0x0070DDC0 XB1.0 ?.
NiTPointerMap<const NiObject*, unsigned int>::~NiTPointerMap()
{
    RemoveAll();
}

// Locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00713880 XB1.2.1 ? PC1.2 0x008DEF10 PC1.1 0x0070DC80 PC1.0 0x0070DEC0 XB1.0 ?.
template <>
NiTStringTemplateMap<NiTPointerMap<char const *,NiObject * (*)(void)>, NiObject * (*)(void) >::~NiTStringTemplateMap()
{
    if (m_bCopy)
    {
        for (UInt32 i = 0; i < this->m_uiHashSize; i++)
        {
            NiTMapItem<const char*, NiObject * (*)(void) >* pkItem = this->m_ppkHashTable[i];
            while (pkItem)
            {
                NiTMapItem<const char*, NiObject * (*)(void) >* save = pkItem;
                pkItem = pkItem->m_pkNext;
                delete[] (char*)save->m_key;
            }
        }
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00712420 XB1.2.1 ? PC1.2 0x008DDA80 PC1.1 0x0070D6B0 PC1.0 0x0070D880 XB1.0 ?.
template class NiTArray<NiObjectGroup * >;

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x00712420 XB1.2.1 ? PC1.2 F0x008DDA80 PC1.1 0x0070D6E0 PC1.0 0x0070D8B0 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x008BCA30 XB1.2.1 ? PC1.2 F0x00714DF0 PC1.1 0x00706450 PC1.0 0x007066E0 XB1.0 ?.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x008BCC50 XB1.2.1 ? PC1.2 F0x00715010 PC1.1 0x0070DAD0 PC1.0 0x0070DD10 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 ? XB1.2.1 ? PC1.2 INLINEE PC1.1 F0x0070DD80 PC1.0 0x0070DFE0 XB1.0 ?.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 F0x0070E0B0 PC1.0 F0x0070E310 XB1.0 ?.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 F0x0070E0D0 PC1.0 F0x0070E330 XB1.0 ?.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 F0x0070E030 PC1.0 F0x0070E290 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x00712480 XB1.2.1 ? PC1.2 0x008DDAE0 PC1.1 0x0070D710 PC1.0 0x0070D950 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >,char const *,unsigned short>;

// Name src: EXE.
// FUNCTION PC1.2.1 0x00713990 XB1.2.1 0x82603D58 PC1.2 0x008DF020 PC1.1 0x0070DEE0 PC1.0 0x0070E140 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00713A10 XB1.2.1 ? PC1.2 0x008DF0A0 PC1.1 0x007420D0 PC1.0 0x00742260 XB1.0 ?.
template class NiTPointerMap<char const *, unsigned short >;

// FUNCTION PC1.2.1 0x00712880 XB1.2.1 0x82603CA8 PC1.2 0x008DDF10 PC1.1 0x0070DFB0 PC1.0 0x0070E2D0 XB1.0 ?.
// FUNCTION PC1.2.1 0x007146B0 XB1.2.1 ? PC1.2 0x008DFD40 PC1.1 0x0070F9C0 PC1.0 0x0070FC20 XB1.0 ?.

// FUNCTION PC1.2.1 0x007128B0 XB1.2.1 ? PC1.2 0x008DDF40 PC1.1 0x0070DFF0 PC1.0 0x0070E250 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >,char const *,NiObject * (*)(void)>;

// FUNCTION PC1.2.1 0x007146D0 XB1.2.1 ? PC1.2 0x008DFD60 PC1.1 0x00762810 PC1.0 0x00762940 XB1.0 ?.
template class NiTStringTemplateMap<NiTPointerMap<char const *,NiObject * (*)(void)>,NiObject * (*)(void)>;

// FUNCTION PC1.2.1 0x00712830 XB1.2.1 ? PC1.2 0x008DDEC0 PC1.1 0x0070DF60 PC1.0 F0x0070E1C0 XB1.0 ?.



// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0070DBF0 PC1.0 0x0070DE30 XB1.0 ?.

// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0070DC10 PC1.0 0x0070DE50 XB1.0 ?.

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x0070F9E0 PC1.0 0x0070FC40 XB1.0 ?.


// Name src: EXE.
// FUNCTION PC1.2.1 0x00712910 XB1.2.1 ? PC1.2 0x008DDFA0 PC1.1 0x0070DDF0 PC1.0 0x0070E050 XB1.0 ?.
template class NiTPointerMap<char const *,unsigned short>;

// FUNCTION PC1.2.1 0x007128E0 XB1.2.1 0x82603E28 PC1.2 0x008DDF70 PC1.1 0x0070E070 PC1.0 0x0070E210 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, char const *, unsigned short >;

// FUNCTION PC1.2.1 0x007146F0 XB1.2.1 ? PC1.2 0x008DFD80 PC1.1 0x0070F9F0 PC1.0 0x0070FC50 XB1.0 ?.
