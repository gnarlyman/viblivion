// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiImageConverter.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSearchPath.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>

// GLOBAL PC1.2.1 0x00B256D0 XB1.2.1 ? PC1.2 0x00B2C324 PC1.1 0x00AE4D78 PC1.0 0x00ACF768 XB1.0 ?. Name src: OR PDB
NiTexture::FormatPrefs NiSourceTexture::ms_kDefaultPrefs;


// INIT PC1.2.1 0x00A09A90 XB1.2.1 ? PC1.2 0x00A05AA0 PC1.1 0x009DB880 PC1.0 0x009CA230 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3F95C XB1.2.1 0x82A84DC0 PC1.2 0x00BA485C PC1.1 0x00B01CB4 PC1.0 0x00AE8034 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiSourceTexture, NiTexture);

// Name & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00701C00 XB1.2.1 0x825EECD8 PC1.2 0x008CD300 PC1.1 0x006F33F0 PC1.0 0x006F35D0 XB1.0 ?.
bool NiSourceTexture::CreateRendererData()
{
    NiRenderer* pkRenderer = NiRenderer::GetRenderer();
    if (!pkRenderer) return false;
    if (!GetRendererData())
    {
        if (!pkRenderer->CreateSourceTextureRendererData(this))
            return false;

    if (ms_bDestroyAppData && GetRendererData() && m_bStatic)
            DestroyAppPixelData();
    }
    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x007023E0 XB1.2.1 0x825EF690 PC1.2 0x008CDAA0 PC1.1 0x006F3C30 PC1.0 0x006F3E50 XB1.0 ?.
void NiSourceTexture::LoadBinary(NiStream& kStream)
{
    NiTexture::LoadBinary(kStream);

    // IncRefCount() guarantees that "this" won't be deleted by
    // kStream.ChangeObject if this texture is a shared texture.
    IncRefCount();

    UInt8 bExternalTexture = 0;
    if (kStream.GetFileVersion() < 0x0A000104)
    {
        UInt8 bSaveName;
        NiStreamLoadBinary(kStream, bSaveName);
        if (bSaveName)
        {
            kStream.LoadCString(m_pcFilename);
            m_spSrcPixelData = 0;
            bExternalTexture = 1;
            kStream.SetNumberOfLinkIDs(0);
        }
        else
        {
            m_pcFilename = 0;
            UInt8 bSavePixelData;
            NiStreamLoadBinary(kStream, bSavePixelData);
            if (bSavePixelData)
            {
                kStream.SetNumberOfLinkIDs(1);
                kStream.ReadLinkID();
            }
            else
                kStream.SetNumberOfLinkIDs(0);
        }
    }
    else
    {
        NiStreamLoadBinary(kStream, bExternalTexture);
        kStream.LoadCString(m_pcFilename);
        kStream.SetNumberOfLinkIDs(1);
        kStream.ReadLinkID();
    }

    if (m_pcFilename)
        m_pcPlatformFilename =
            NiImageConverter::ConvertFilenameToPlatformSpecific(m_pcFilename);

    if (bExternalTexture)
    {
        NiSearchPath& kPath = *kStream.GetSearchPath();
        kPath.SetFilePath(m_pcPlatformFilename);
        kPath.Reset();
        char acFile[260];
#ifdef VIBLIVION
        NiPointer<NiTexture> spShared;
        while (!spShared && kPath.GetNextSearchPath(acFile, sizeof(acFile)))
            spShared = kStream.GetTexturePtr(acFile, this);
        NiTexture* pkShared = spShared;
#else
        NiTexture* pkShared = 0;
        while (!pkShared && kPath.GetNextSearchPath(acFile, sizeof(acFile)))
            pkShared = kStream.GetTexture(acFile, this);
#endif
        if (pkShared)
        {
            delete[] m_pcPlatformFilename;
            m_pcPlatformFilename = new char[sizeof(acFile)];
            NiStrcpy(m_pcPlatformFilename, sizeof(acFile), acFile);
            kStream.ChangeObject(pkShared);
        }
        else
        {
            kPath.Reset();
            while (kPath.GetNextSearchPath(acFile, sizeof(acFile)))
            {
                if (NiFile::Access(acFile, NiFile::READ_ONLY))
                {
                    delete[] m_pcPlatformFilename;
                    m_pcPlatformFilename = new char[sizeof(acFile)];
                    NiStrcpy(m_pcPlatformFilename, sizeof(acFile), acFile);
                    kStream.SetTexture(m_pcPlatformFilename, this);
                    break;
                }
            }
        }
    }
    else if (m_pcPlatformFilename)
    {
#ifdef VIBLIVION
        NiPointer<NiTexture> spShared = kStream.GetTexturePtr(m_pcPlatformFilename, this);
        NiTexture* pkShared = spShared;
#else
        NiTexture* pkShared = kStream.GetTexture(m_pcPlatformFilename, this);
#endif
        if (!(pkShared))
        {
            kStream.SetTexture(m_pcPlatformFilename, this);
        }
        else
        {
            kStream.ChangeObject(pkShared);
        }
    }

    NiStreamLoadEnum(kStream, m_kFormatPrefs.m_ePixelLayout);
    NiStreamLoadEnum(kStream, m_kFormatPrefs.m_eMipMapped);
    NiStreamLoadEnum(kStream, m_kFormatPrefs.m_eAlphaFmt);
    if (kStream.GetFileVersion() < 0x0303000C)
    {
        if (m_kFormatPrefs.m_ePixelLayout == FormatPrefs::BUMPMAP)
            m_kFormatPrefs.m_ePixelLayout = FormatPrefs::PIX_DEFAULT;
    }
    else if (kStream.GetFileVersion() < 0x05000001 &&
        m_kFormatPrefs.m_ePixelLayout == FormatPrefs::PALETTIZED_4)
        m_kFormatPrefs.m_ePixelLayout = FormatPrefs::PIX_DEFAULT;

    UInt8 bStatic;
    NiStreamLoadBinary(kStream, bStatic);
    m_bStatic = bStatic != 0;
    if (kStream.GetFileVersion() >= 0x0A010067)
    {
        UInt8 bLoadDirectToRendererHint;
        NiStreamLoadBinary(kStream, bLoadDirectToRendererHint);
        m_bLoadDirectToRendererHint = bLoadDirectToRendererHint != 0;
    }

    assert(!((bExternalTexture) && (m_bSrcRendererDataIsPersistent)));

    DecRefCount();
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x007028C0 XB1.2.1 0x825EFC70 PC1.2 0x008CDF80 PC1.1 0x006F4140 PC1.0 0x006F4360 XB1.0 ?.
void NiSourceTexture::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiTexture::GetViewerStrings(pkStrings);
    pkStrings->Add(
        NiGetViewerString(ms_RTTI.GetName()));
    pkStrings->Add(
        NiGetViewerString("File:", m_pcPlatformFilename));
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00701D40 XB1.2.1 0x825EF0F0 PC1.2 0x008CD420 PC1.1 - PC1.0 - XB1.0 ?.
NiSourceTexture::~NiSourceTexture()
{
    delete[] m_pcFilename;
    delete[] m_pcPlatformFilename;
    m_spSrcPixelData = 0;
}

// GLOBAL PC1.2.1 0x00B256CD XB1.2.1 ? PC1.2 0x00B2C321 PC1.1 0x00AE4D75 PC1.0 0x00ACF765 XB1.0 ?. Name src: OR PDB
bool NiSourceTexture::ms_bMipmap = true;

// GLOBAL PC1.2.1 0x00B3F958 XB1.2.1 0x82A84DBC PC1.2 0x00BA4858 PC1.1 0x00B01CB0 PC1.0 0x00AE8030 XB1.0 ?. Name src: Gamebryo 1.2.2.6
bool NiSourceTexture::ms_bDestroyAppData;

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007020B0 XB1.2.1 0x825EED98 PC1.2 0x008CD790 PC1.1 0x006F3800 PC1.0 0x006F39E0 XB1.0 ?.
UInt32 NiSourceTexture::GetWidth() const
{
    if (m_pkRendererData)
        return m_pkRendererData->GetWidth();
    else if (m_spSrcPixelData)
        return m_spSrcPixelData->GetWidth();
    else
        return 0;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007020D0 XB1.2.1 0x825EEDD8 PC1.2 0x008CD7B0 PC1.1 0x006F3830 PC1.0 0x006F3A10 XB1.0 ?.
UInt32 NiSourceTexture::GetHeight() const
{
    if (m_pkRendererData)
        return m_pkRendererData->GetHeight();
    else if (m_spSrcPixelData)
        return m_spSrcPixelData->GetHeight();
    else
        return 0;
}

// Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiPixelDataPtr -> NiPointer<NiPixelData>).
// FUNCTION PC1.2.1 0x007020F0 XB1.2.1 0x825EF528 PC1.2 0x008CD7D0 PC1.1 0x006F3860 PC1.0 0x006F3A40 XB1.0 ?.
void NiSourceTexture::LoadPixelDataFromFile()
{
    if (m_pcFilename && !m_spSrcPixelData)
    {
        // Because the application cannot change the filename, we can 
        // safely assume that, if the source NiPixelData instance exists,
        // that the dimensions are correct.  So there is no need to 
        // destroy the pixel data.

        // This will fill the existing pixel data if available and matching
        NiPointer<NiPixelData> spFileData 
            = NiImageConverter::GetImageConverter()->ReadImageFile(
            m_pcPlatformFilename, m_spSrcPixelData);

        // If the existing image data could not be reused or did not
        // exist, point the source pixel data pointer to the new data
        if (m_spSrcPixelData)
        {
            if (spFileData != m_spSrcPixelData)
            {
                // We should only get here if the image could not be 
                // loaded into the existing data object - this would
                // seem to imply that the file or filename have changed
                m_spSrcPixelData = spFileData;
            }
        }
        else
        {
            m_spSrcPixelData = spFileData;
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007021B0 XB1.2.1 ? PC1.2 0x008CD890 PC1.1 0x0073E7A0 PC1.0 0x006F3B00 XB1.0 ?.
void NiSourceTexture::DestroyAppPixelData()
{
    m_spSrcPixelData = 0;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00702260 XB1.2.1 0x825EEE18 PC1.2 0x008CD940 PC1.1 0x006F3980 PC1.0 0x006F3BA0 XB1.0 ?.
void NiSourceTexture::LinkObject(NiStream& kStream)
{
    NiTexture::LinkObject(kStream);

    if (kStream.GetNumberOfLinkIDs())
        m_spSrcPixelData = (NiPixelData*)kStream.GetObjectFromLinkID();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00702290 XB1.2.1 0x825EEE78 PC1.2 0x008CD970 PC1.1 0x006F39F0 PC1.0 0x006F3C10 XB1.0 ?.
bool NiSourceTexture::RegisterStreamables(NiStream& kStream)
{
    if (!NiTexture::RegisterStreamables(kStream))
        return false;

    // Register the NiPixelData only if it exist
    if (m_spSrcPixelData)
        return m_spSrcPixelData->RegisterStreamables(kStream);

    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007022D0 XB1.2.1 0x825EEEF0 PC1.2 0x008CD9B0 PC1.1 0x006F3A30 PC1.0 0x006F3C50 XB1.0 ?.
bool NiSourceTexture::IsEqual(NiObject* pkObject)
{
    if (!NiTexture::IsEqual(pkObject))
        return false;

    NiSourceTexture* pkTexture = (NiSourceTexture*)pkObject;

    if ((m_pcFilename && !pkTexture->m_pcFilename) ||
        (!m_pcFilename && pkTexture->m_pcFilename) ||
        (m_pcFilename && strcmp(m_pcFilename, pkTexture->m_pcFilename)))
    {
        return false;
    }

    if ((m_spSrcPixelData && !pkTexture->m_spSrcPixelData) || 
        (!m_spSrcPixelData && pkTexture->m_spSrcPixelData) ||
        (m_spSrcPixelData && 
        !m_spSrcPixelData->IsEqual(pkTexture->m_spSrcPixelData)))
    {
        return false;
    }

    if ((m_kFormatPrefs.m_ePixelLayout != 
        pkTexture->m_kFormatPrefs.m_ePixelLayout) ||
        (m_kFormatPrefs.m_eMipMapped != 
        pkTexture->m_kFormatPrefs.m_eMipMapped) ||
        (m_kFormatPrefs.m_eAlphaFmt != 
        pkTexture->m_kFormatPrefs.m_eAlphaFmt) ||
        (m_bStatic != pkTexture->m_bStatic) ||
        (m_bLoadDirectToRendererHint != 
        pkTexture->m_bLoadDirectToRendererHint))
    {
        return false;
    }

    return true;
}

// GLOBAL PC1.2.1 0x00B256CC XB1.2.1 0x82A4ED24 PC1.2 0x00B2C320 PC1.1 0x00AE4D74 PC1.0 0x00ACF764 XB1.0 ?. Name src: Gamebryo 1.2.2.6
bool NiSourceTexture::ms_bPreload = true;

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007021F0 XB1.2.1 0x825EF5F8 PC1.2 0x008CD8D0 PC1.1 0x006F3920 PC1.0 0x006F3B40 XB1.0 ?.
NiObject* NiSourceTexture::CreateObject()
{
    return new NiSourceTexture;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 F0x007203F0 XB1.2.1 0x82615160 PC1.2 0x008CD350 PC1.1 0x006F3440 PC1.0 0x006F3620 XB1.0 ?.
void NiSourceTexture::PostLinkObject(NiStream& kStream)
{
    // This cannot be done in LinkObject, as we must assume that the 
    // NiPixelData object (if any) has been linked as well, in case the 
    // NiPixelData object contains a palette.
    if (ms_bPreload)
    {
        //Creating the renderer data may delete the pixels on a shared
        //texture, so we must protect the cleanup code in streaming.
        NiStream::LockCleanupSection();
#if defined(_DEBUG)
        bool bRet = CreateRendererData();
        NiStream::UnlockCleanupSection();
        assert(bRet);
#else
        CreateRendererData();
        NiStream::UnlockCleanupSection();
#endif
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007027A0 XB1.2.1 0x825EFB28 PC1.2 0x008CDE60 PC1.1 0x006F4010 PC1.0 0x006F4230 XB1.0 ?.
void NiSourceTexture::SaveBinary(NiStream& kStream)
{
    NiTexture::SaveBinary(kStream);

    NiBool bExternalImage = (m_spSrcPixelData == NULL);
    NiStreamSaveBinary(kStream, bExternalImage);

    kStream.SaveCString(m_pcFilename);
    kStream.SaveLinkID(m_spSrcPixelData);

    // Stream individual components of FormatPrefs
    NiStreamSaveEnum(kStream, m_kFormatPrefs.m_ePixelLayout);
    NiStreamSaveEnum(kStream, m_kFormatPrefs.m_eMipMapped);
    NiStreamSaveEnum(kStream, m_kFormatPrefs.m_eAlphaFmt);

    NiBool bStatic = m_bStatic;
    NiStreamSaveBinary(kStream, bStatic);

    NiBool bLoadDirectToRendererHint = m_bLoadDirectToRendererHint;
    NiStreamSaveBinary(kStream, bLoadDirectToRendererHint);
}

// Name src: Gamebryo 2.3.0.1. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x00701F00 XB1.2.1 0x825EF2E8 PC1.2 0x008CD5E0 PC1.1 0x006F3650 PC1.0 0x006F3830 XB1.0 ?.
NiSourceTexture* NiSourceTexture::Create(
    NiPersistentSrcTextureRendererData* pkPixelData,
    FormatPrefs& kPrefs, bool bPersistent)
{
    NiSourceTexture* pkTexture = new NiSourceTexture;
    pkTexture->m_kFormatPrefs = kPrefs;
    pkTexture->m_bLoadDirectToRendererHint = bPersistent;
    pkTexture->m_pkPersistentSrcRendererData = pkPixelData;
    if (ms_bPreload &&
        !pkTexture->CreateRendererData())
    {
        delete pkTexture;
        return 0;
    }
    return pkTexture;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00701FC0 XB1.2.1 0x825EF468 PC1.2 0x008CD6A0 PC1.1 0x006F3710 PC1.0 0x006F38F0 XB1.0 ?.
NiSourceTexture* NiSourceTexture::Create(NiPixelData* pkPixelData, FormatPrefs& kPrefs)
{
    NiSourceTexture* pkTexture = new NiSourceTexture;
    assert(pkTexture);

    pkTexture->m_kFormatPrefs = kPrefs;
    pkTexture->m_spSrcPixelData = pkPixelData;

    if (ms_bPreload && !pkTexture->CreateRendererData())
    {
        delete pkTexture;
        return 0;
    }
    else
    {
        return pkTexture;
    }
}

// FUNCTION PC1.2.1 0x007023C0 XB1.2.1 0x825EF640 PC1.2 0x008CDA80 PC1.1 0x006F3B70 PC1.0 0x006F3D90 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00701E00 XB1.2.1 0x825EF1D8 PC1.2 0x008CD4E0 PC1.1 0x006F3530 PC1.0 0x006F3710 XB1.0 ?.
NiSourceTexture* NiSourceTexture::Create(const char* pcFilename, FormatPrefs& kPrefs, bool bLoadDirectToRendererHint)
{
    NiSourceTexture* pkTexture = new NiSourceTexture;
    pkTexture->m_kFormatPrefs = kPrefs;
    pkTexture->m_bLoadDirectToRendererHint = bLoadDirectToRendererHint;
    const size_t length = strlen(pcFilename) + 1;
    pkTexture->m_pcFilename = new char[length];
    NiStrcpy(pkTexture->m_pcFilename, length, pcFilename);
    NiStandardizeFilePath(pkTexture->m_pcFilename);
    pkTexture->m_pcPlatformFilename =
        NiImageConverter::ConvertFilenameToPlatformSpecific(
        pkTexture->m_pcFilename);
    if (ms_bPreload &&
        !pkTexture->CreateRendererData())
    {
        delete pkTexture;
        return 0;
    }
    return pkTexture;
}

// Compiler-generated destructor (no vtable store); emitted through this helper.
// FUNCTION PC1.2.1 0x0072A910 XB1.2.1 0x82620FE0 PC1.2 0x008F62D0 PC1.1 0x0074BEA0 PC1.0 0x0074BF40 XB1.0 ?.
void EmitNiRenderedTextureDtor(NiRenderedTexture* p) { p->NiRenderedTexture::~NiRenderedTexture(); }
