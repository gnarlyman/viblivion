// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShaderFactory.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturePalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <string.h>

// INIT PC1.2.1 0x00A09AD0 XB1.2.1 ? PC1.2 0x00A05AE0 PC1.1 0x009DB900 PC1.0 0x009CA2B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3F96C XB1.2.1 0x82A8523C PC1.2 0x00BA486C PC1.1 0x00B61F18 PC1.0 0x00B48294 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiTexturingProperty, NiProperty);

// INIT PC1.2.1 0x00A09AF0 XB1.2.1 ? PC1.2 0x00A05B00 PC1.1 0x009DB920 PC1.0 0x009CA2D0 XB1.0 ?.
// DEST PC1.2.1 0x00A26980 XB1.2.1 ? PC1.2 0x00A27200 PC1.1 0x009FA540 PC1.0 0x009E8ED0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3F974 XB1.2.1 ? PC1.2 0x00BA4874 PC1.1 0x00B61F20 PC1.0 0x00B4829C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiPointer<NiTexturingProperty> NiTexturingProperty::ms_spDefault;

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00704100 XB1.2.1 ? PC1.2 0x008CF7A0 PC1.1 0x006F9C30 PC1.0 0x006F9E20 XB1.0 ?.
NiTexturingProperty::Map::Map() :
    m_uFlags(0),
    m_pkTextureTransform(NULL)
{
    SetClampMode(WRAP_S_WRAP_T);
    SetFilterMode(FILTER_BILERP);
    SetTextureIndex(0);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NiDelete -> delete).
// FUNCTION PC1.2.1 0x00703DC0 XB1.2.1 0x825FBB80 PC1.2 0x008CF460 PC1.1 0x006F98D0 PC1.0 0x006F9AC0 XB1.0 ?.
void NiTexturingProperty::SetDecalMap(UInt32 uiIndex, Map* pkMap)
{
    unsigned int uiDecalIndex = uiIndex + DECAL_BASE;
    if (uiDecalIndex < m_kMaps.GetSize())
    {
        Map* pkOld = m_kMaps.GetAt(uiDecalIndex);
        if(pkMap)
        {
            if(!pkOld)
                IncrementDecalCount();
        }
        else if(pkOld)
        {
            DecrementDecalCount();
        }

        m_kMaps.SetAt(uiDecalIndex, pkMap);
        delete pkOld;
    }
    else
    {
        m_kMaps.SetAtGrow(uiDecalIndex, pkMap);
        if(pkMap)
            IncrementDecalCount();
    }

    SetMultiTexture(pkMap);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007062F0 XB1.2.1 0x825FDF20 PC1.2 0x008D1990 PC1.1 0x006FBE10 PC1.0 0x006FC000 XB1.0 ?.
NiObject* NiTexturingProperty::CreateClone(NiCloningProcess& kCloning)
{
    NiTexturingProperty* pkDest = new NiTexturingProperty;
    CopyMembers(pkDest, kCloning);
    return pkDest;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x00705860 XB1.2.1 0x825FDCC0 PC1.2 0x008D0F00 PC1.1 0x006FB2E0 PC1.0 0x006FB4D0 XB1.0 ?.
void NiTexturingProperty::CopyMembers(NiTexturingProperty* pkDest, NiCloningProcess& kCloning)
{
    NiProperty::CopyMembers(pkDest, kCloning);
    // 2.0: apply mode, decal count and multitexture bit share m_uFlags
    pkDest->m_uFlags = m_uFlags;

    unsigned int uiMax = m_kMaps.GetSize();
    for (unsigned int i = 0; i < uiMax; i++)
    {
        if(m_kMaps.GetAt(i))
        {
            if (i == BUMP_INDEX)
            {
                pkDest->m_kMaps.SetAtGrow(i, new BumpMap(
                    *((BumpMap*)(m_kMaps.GetAt(i)))));
            }
            else
            {
                pkDest->m_kMaps.SetAtGrow(i, new Map(*m_kMaps.GetAt(i)));
            }
        }
    }

    if (m_pkShaderMaps)
    {
        if (!pkDest->m_pkShaderMaps)
            pkDest->m_pkShaderMaps = new NiTArray<ShaderMap*>;

        uiMax = m_pkShaderMaps->GetSize();
        for (unsigned int i = 0; i < uiMax; i++)
        {
            if (m_pkShaderMaps->GetAt(i))
            {
                pkDest->m_pkShaderMaps->SetAtGrow(i, new ShaderMap(
                        *((ShaderMap*)(m_pkShaderMaps->GetAt(i)))));
            }
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00703A70 XB1.2.1 0x825FAFB0 PC1.2 0x008CF110 PC1.1 0x006F9590 PC1.0 0x006F9780 XB1.0 ?.
char* NiTexturingProperty::GetViewerString(const char* pcPrefix, ClampMode eMode)
{
    UInt32 length = static_cast<UInt32>(strlen(pcPrefix)) + 20;
    char* pcString = new char[length];
    switch (eMode)
    {
    case CLAMP_S_CLAMP_T:
        NiSprintf(pcString, length, "%s = CLAMP_S_CLAMP_T", pcPrefix);
        break;
    case CLAMP_S_WRAP_T:
        NiSprintf(pcString, length, "%s = CLAMP_S_WRAP_T", pcPrefix);
        break;
    case WRAP_S_CLAMP_T:
        NiSprintf(pcString, length, "%s = WRAP_S_CLAMP_T", pcPrefix);
        break;
    case WRAP_S_WRAP_T:
        NiSprintf(pcString, length, "%s = WRAP_S_WRAP_T", pcPrefix);
        break;
    }
    return pcString;
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00703B20 XB1.2.1 0x825FB070 PC1.2 0x008CF1C0 PC1.1 0x006F9630 PC1.0 0x006F9820 XB1.0 ?.
char* NiTexturingProperty::GetViewerString(const char* pcPrefix, FilterMode eMode)
{
    UInt32 length = static_cast<UInt32>(strlen(pcPrefix)) + 30;
    char* pcString = new char[length];
    switch (eMode)
    {
    case FILTER_NEAREST:
        NiSprintf(pcString, length, "%s = FILTER_NEAREST", pcPrefix);
        break;
    case FILTER_BILERP:
        NiSprintf(pcString, length, "%s = FILTER_BILERP", pcPrefix);
        break;
    case FILTER_TRILERP:
        NiSprintf(pcString, length, "%s = FILTER_TRILERP", pcPrefix);
        break;
    case FILTER_NEAREST_MIPNEAREST:
        NiSprintf(pcString, length, "%s = FILTER_NEAREST_MIPNEAREST", pcPrefix);
        break;
    case FILTER_NEAREST_MIPLERP:
        NiSprintf(pcString, length, "%s = FILTER_NEAREST_MIPLERP", pcPrefix);
        break;
    case FILTER_BILERP_MIPNEAREST:
        NiSprintf(pcString, length, "%s = FILTER_BILERP_MIPNEAREST", pcPrefix);
        break;
    }
    return pcString;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x00704AD0 XB1.2.1 0x825FC348 PC1.2 0x008D0170 PC1.1 0x006FA560 PC1.0 0x006FA790 XB1.0 ?.
void NiTexturingProperty::LoadBinary(NiStream& kStream)
{
    NiProperty::LoadBinary(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(20, 1, 0, 2))
    {
        // In 20.1.0.2 and later, this value is located in the flags. 
        ApplyMode eApply;
        NiStreamLoadEnum(kStream, eApply);
        SetApplyMode(eApply);
    }
    else
    {
        NiStreamLoadBinary(kStream, m_uFlags);

        // Variable should not be streamed in; return to initialized value.
        InitializeDecalCount();
    }

    unsigned int uiListSize;
    NiStreamLoadBinary(kStream, uiListSize);

    // We must account for holes in the array - most datasets won't have
    // them, but a few might to allow for insertion of additional decals
    // in a specific order.
    m_kMaps.SetSize(uiListSize);
    if (kStream.GetFileVersion() < NiStream::GetVersion(3, 3, 0, 13))
    {
        kStream.SetNumberOfLinkIDs(uiListSize+1);
    }
    else
    {
        kStream.SetNumberOfLinkIDs(uiListSize);
    }
    for (unsigned int i = 0; i < uiListSize; i++)
    {
        unsigned int uiArrayIndex = i;

        Map* pkTemp = 0;
        NiBool bHasMap;
        if (kStream.GetFileVersion() < NiStream::GetVersion(4, 1, 0, 0))
        {
            NiStreamLoadBinary(kStream, pkTemp);
            bHasMap = (pkTemp != NULL);
        }
        else
        {
            NiStreamLoadBinary(kStream, bHasMap);
        }

        if (kStream.GetFileVersion() < NiStream::GetVersion(3, 3, 0, 13))
        {
            // in old versions of NIF, there were no bump maps - so skip, and
            // then be sure to set the array index to the later value
            // we added the BUMP_MAP, which means that the old indices must
            // slide over one slot to skip the new bump map.
            if (i >= BUMP_INDEX)
            {
                kStream.SetNumberOfLinkIDs(0);  // skip bump map in link phase
                uiArrayIndex = i + 1; 
            }
        }
        else
        {
            if (i == BUMP_INDEX)
            {
                kStream.SetNumberOfLinkIDs((unsigned int)bHasMap);

                if (bHasMap)
                {
                    // We need to allocate and read a bump map in this case,
                    // not the base-class map.
                    pkTemp = new BumpMap();
                    assert(pkTemp);
                    pkTemp->LoadBinary(kStream);
                }
            
                m_kMaps.SetAtGrow(uiArrayIndex, pkTemp);

                continue;
            }
        }
        kStream.SetNumberOfLinkIDs((unsigned int)bHasMap);

        // If the slot is not the bump map, then load a regular map
        if (bHasMap)
        {
            pkTemp = new Map();
            assert(pkTemp);
            pkTemp->LoadBinary(kStream);
        }
            
        m_kMaps.SetAtGrow(uiArrayIndex, pkTemp);
    }

    if (kStream.GetFileVersion() >= NiStream::GetVersion(5, 0, 0, 17))
    {
        NiStreamLoadBinary(kStream, uiListSize);
        kStream.SetNumberOfLinkIDs(uiListSize);

        if (uiListSize)
        {
            m_pkShaderMaps = new NiTArray<ShaderMap*>;
            assert(m_pkShaderMaps);

            for (unsigned int i = 0; i < uiListSize; i++)
            {
                NiBool bHasMap;
                NiStreamLoadBinary(kStream, bHasMap);
                kStream.SetNumberOfLinkIDs((unsigned int)bHasMap);

                ShaderMap* pkTemp = 0;
                if (bHasMap)
                {
                    pkTemp = new ShaderMap();
                    assert(pkTemp);
                    pkTemp->LoadBinary(kStream);
                }
                
                m_pkShaderMaps->SetAtGrow(i, pkTemp);
            }
        }
    }

    SetMultiTexture(NULL);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00703D70 XB1.2.1 0x825FAF28 PC1.2 0x008CF410 PC1.1 0x006F9880 PC1.0 0x006F9A70 XB1.0 ?.
void NiTexturingProperty::SetMultiTexture(Map* pkMap)
{
    bool bMultiTexture = (pkMap != NULL);

    if (!bMultiTexture)
    {
        unsigned int uiSize = m_kMaps.GetSize();
        for (unsigned int i = 1; i < uiSize; i++)
        {
            if (m_kMaps.GetAt(i) != NULL)
            {
                bMultiTexture = true;
                break;
            }
        }
    }

    SetBit(bMultiTexture, MULTITEXTURE_MASK);
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x00703EC0 XB1.2.1 0x825FBCF0 PC1.2 0x008CF560 PC1.1 0x006F99F0 PC1.0 0x006F9BE0 XB1.0 ?.
void NiTexturingProperty::LinkObject(NiStream& kStream)
{
    NiProperty::LinkObject(kStream);

    UInt32 uiSize = kStream.GetNumberOfLinkIDs();
    InitializeDecalCount();
    for (UInt32 i = 0; i < uiSize; ++i)
    {
        if (kStream.GetNumberOfLinkIDs())
        {
            assert(m_kMaps.GetAt(i));
            m_kMaps.GetAt(i)->SetTexture(
                (NiTexture*)kStream.GetObjectFromLinkID());

            // If this map is a decal, then increment the number of decals
            if (i >= DECAL_BASE)
                IncrementDecalCount();
        }
    }

    if (kStream.GetFileVersion() >= 0x05000011)
    {
        uiSize = kStream.GetNumberOfLinkIDs();
        for (UInt32 i = 0; i < uiSize; ++i)
        {
            if (kStream.GetNumberOfLinkIDs())
            {
            assert(m_pkShaderMaps && m_pkShaderMaps->GetAt(i));
            m_pkShaderMaps->GetAt(i)->SetTexture(
                (NiTexture*)kStream.GetObjectFromLinkID());
            }
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00704030 XB1.2.1 0x825FBE08 PC1.2 0x008CF6D0 PC1.1 0x006F9B60 PC1.0 0x006F9D50 XB1.0 ?.
bool NiTexturingProperty::RegisterStreamables(NiStream& kStream)
{
    if ( !NiProperty::RegisterStreamables(kStream) )
        return false;

    // register images
    for (unsigned int i = 0; i < m_kMaps.GetSize(); i++)
    {
        Map* pkMap = m_kMaps.GetAt(i);
        if ( pkMap && pkMap->GetTexture())
            pkMap->GetTexture()->RegisterStreamables(kStream);
    }

    // register shader textures
    if (m_pkShaderMaps)
    {
        for (unsigned int i = 0; i < m_pkShaderMaps->GetSize(); i++)
        {
            ShaderMap* pkMap = m_pkShaderMaps->GetAt(i);

            if (pkMap && pkMap->GetTexture())
                pkMap->GetTexture()->RegisterStreamables(kStream);
        }
    }

    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x00704FA0 XB1.2.1 0x825FC928 PC1.2 0x008D0640 PC1.1 0x006FAA10 PC1.0 0x006FAC40 XB1.0 ?.
void NiTexturingProperty::SaveBinary(NiStream& kStream)
{
    NiProperty::SaveBinary(kStream);

    // 2.0: apply mode lives in the flags from 20.1.0.2 on (2.3 shape)
    if (kStream.GetFileVersion() < NiStream::GetVersion(20, 1, 0, 2))
    {
        ApplyMode eApply = GetApplyMode();
        NiStreamSaveEnum(kStream, eApply);
    }
    else
    {
        NiStreamSaveBinary(kStream, m_uFlags);
    }

    unsigned int uiListSize = m_kMaps.GetSize();
    NiStreamSaveBinary(kStream, uiListSize);

    // we must account for holes in the array - most datasets won't have
    // them, but a few might to allow for insertion of additional decals
    // in a specific order.
    for (unsigned int i = 0; i < uiListSize; i++)
    {
        Map* pkMap = m_kMaps.GetAt(i);
        NiBool bHasMap = (pkMap != NULL);
        NiStreamSaveBinary(kStream, bHasMap);
        if (bHasMap)
            pkMap->SaveBinary(kStream);
    }

    // save the optional shader maps
    if (m_pkShaderMaps)
    {
        uiListSize = m_pkShaderMaps->GetSize();
        NiStreamSaveBinary(kStream, uiListSize);

        for (unsigned int i = 0; i < uiListSize; i++)
        {
            ShaderMap* pkMap = m_pkShaderMaps->GetAt(i);
            NiBool bHasMap = (pkMap != NULL);
            NiStreamSaveBinary(kStream, bHasMap);

            if (bHasMap)
                pkMap->SaveBinary(kStream);
        }
    }
    else
    {
        uiListSize = 0;
        NiStreamSaveBinary(kStream, uiListSize);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (m_eApply -> m_uFlags; m_eApply -> m_uFlags).
// FUNCTION PC1.2.1 0x00705150 XB1.2.1 0x825FBF08 PC1.2 0x008D07F0 PC1.1 0x006FABD0 PC1.0 0x006FAE00 XB1.0 ?.
bool NiTexturingProperty::IsEqual(NiObject* pkObject)
{
    if (!NiProperty::IsEqual(pkObject))
        return false;

    NiTexturingProperty* pkTex = (NiTexturingProperty*) pkObject;
    // 2.0: the apply mode lives in m_uFlags (2.3 shape)
    if (m_uFlags != pkTex->m_uFlags)
        return false;

    unsigned int uiList1Size = m_kMaps.GetSize();
    unsigned int uiList2Size = pkTex->m_kMaps.GetSize();

    if (uiList1Size != uiList2Size)
        return false;

    for (unsigned int i = 0; i < uiList1Size; i++)
    {
        Map* pkMap1 = m_kMaps.GetAt(i);
        Map* pkMap2 = pkTex->m_kMaps.GetAt(i);

        if (pkMap1 && pkMap2)
        {
            if (i == BUMP_INDEX)
            {
                if (!((BumpMap*)pkMap1)->IsEqual((BumpMap*)pkMap2))
                    return false;
            }
            else
            {
                if (!pkMap1->IsEqual(pkMap2))
                    return false;
            }
        }
        else if (pkMap1 || pkMap2)
            return false;
    }

    if (m_pkShaderMaps)
    {
        if (!pkTex->m_pkShaderMaps)
            return false;

        uiList1Size = m_pkShaderMaps->GetSize();
        uiList2Size = pkTex->m_pkShaderMaps->GetSize();

        if (uiList1Size != uiList2Size)
            return false;

        for (unsigned int i = 0; i < uiList1Size; i++)
        {
            ShaderMap* pkMap1 = m_pkShaderMaps->GetAt(i);
            ShaderMap* pkMap2 = pkTex->m_pkShaderMaps->GetAt(i);

            if (pkMap1 && pkMap2)
            {
                if (!pkMap1->IsEqual(pkMap2))
                    return false;
            }
            else if (pkMap1 || pkMap2)
                return false;
        }
    }
    else if (pkTex->m_pkShaderMaps)
    {
        return false;
    }

    return true;
}

// FUNCTION PC1.2.1 0x007043B0 XB1.2.1 0x825FB498 PC1.2 0x008CFA50 PC1.1 0x006F9F20 PC1.0 0x006FA150 XB1.0 ?.
NiTexturingProperty::NiTexturingProperty() :
    m_uFlags(0),
    m_kMaps(DECAL_BASE + 1, 1),
    m_pkShaderMaps(NULL)
{
    // must NULL these out to avoid "holes" in the array that might not be
    // NULL (when NiTArray allocated space, it is not zeroed)
    m_kMaps.SetAt(BASE_INDEX, 0);
    m_kMaps.SetAt(DARK_INDEX, 0);
    m_kMaps.SetAt(DETAIL_INDEX, 0);
    m_kMaps.SetAt(GLOSS_INDEX, 0);
    m_kMaps.SetAt(GLOW_INDEX, 0);
    m_kMaps.SetAt(BUMP_INDEX, 0);
    m_kMaps.SetAt(DECAL_BASE, 0);

    InitializeDecalCount();
    SetMultiTexture(NULL);
    SetApplyMode(APPLY_MODULATE);
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00704800 XB1.2.1 0x825FB920 PC1.2 0x008CFEA0 PC1.1 0x006FA2D0 PC1.0 0x006FA500 XB1.0 ?.
NiTexturingProperty::NiTexturingProperty(NiPixelData* pkPixelData)
    : NiProperty(), m_uFlags(0), m_kMaps(7, 1)
{
    m_pkShaderMaps = 0;
    NiTexture* pkTexture = NiSourceTexture::Create(pkPixelData, NiSourceTexture::ms_kDefaultPrefs);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    Map* pkMap = new Map(pkTexture, 0, WRAP_S_WRAP_T, FILTER_BILERP, 0);
#else
    Map* pkMap = new Map(pkTexture, 0);
#endif
    m_kMaps.SetAtGrow(0, pkMap);
    { Map* pkNull = 0; m_kMaps.SetAtGrow(1, pkNull); }
    { Map* pkNull = 0; m_kMaps.SetAtGrow(2, pkNull); }
    { Map* pkNull = 0; m_kMaps.SetAtGrow(3, pkNull); }
    { Map* pkNull = 0; m_kMaps.SetAtGrow(4, pkNull); }
    { Map* pkNull = 0; m_kMaps.SetAtGrow(5, pkNull); }
    { Map* pkNull = 0; m_kMaps.SetAtGrow(6, pkNull); }
    InitializeDecalCount();
    SetMultiTexture(0);
    SetApplyMode(APPLY_MODULATE);
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x006FA0A0 PC1.0 0x006FA2D0 XB1.0 ?.
NiTexturingProperty::NiTexturingProperty(const char* pcTextureName)
    : NiProperty(), m_uFlags(0), m_kMaps(7, 1)
{
    m_pkShaderMaps = 0;
    NiTexture* pkTexture = NiSourceTexture::Create(pcTextureName, NiSourceTexture::ms_kDefaultPrefs, true);
#else
// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00704530 XB1.2.1 0x825FB608 PC1.2 0x008CFBD0 PC1.1 - PC1.0 - XB1.0 ?.
NiTexturingProperty::NiTexturingProperty(
    const char* pcTextureName, NiPersistentSrcTextureRendererData* apFile)
    : NiProperty(), m_uFlags(0), m_kMaps(7, 1)
{
    m_pkShaderMaps = 0;
#ifdef VIBLIVION
    NiPointer<NiTexture> spShared;
#endif
    NiTexture* pkTexture;
    if (apFile)
    {
        // The created texture registers itself in the default palette under the file name.
        NiPointer<NiSourceTexture> sptexture = NiSourceTexture::Create(apFile, NiSourceTexture::ms_kDefaultPrefs, true);
#ifdef VIBLIVION
        spShared = NiTexturePalette::k_pGlobalPalette->GetTexturePtr(pcTextureName, 0);
        pkTexture = spShared;
#else
        pkTexture = NiTexturePalette::k_pGlobalPalette->GetTexture(pcTextureName, 0);
#endif
    }
    else
        pkTexture = NiSourceTexture::Create(pcTextureName, NiSourceTexture::ms_kDefaultPrefs, true);
#endif
    Map* pkMap = new Map(pkTexture, 0);
    m_kMaps.SetAtGrow(0, pkMap);
    { Map* pkNull = 0; m_kMaps.SetAtGrow(1, pkNull); }
    { Map* pkNull = 0; m_kMaps.SetAtGrow(2, pkNull); }
    { Map* pkNull = 0; m_kMaps.SetAtGrow(3, pkNull); }
    { Map* pkNull = 0; m_kMaps.SetAtGrow(4, pkNull); }
    { Map* pkNull = 0; m_kMaps.SetAtGrow(5, pkNull); }
    { Map* pkNull = 0; m_kMaps.SetAtGrow(6, pkNull); }
    InitializeDecalCount();
    SetMultiTexture(0);
    SetApplyMode(APPLY_MODULATE);
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00705B20 XB1.2.1 0x825FCB48 PC1.2 0x008D11C0 PC1.1 0x006FB5A0 PC1.0 0x006FB790 XB1.0 ?.
void NiTexturingProperty::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiProperty::GetViewerStrings(pkStrings);
    pkStrings->Add(NiGetViewerString(ms_RTTI.GetName()));

    UInt32 uiListSize = m_kMaps.m_usSize;
    char acPrefix2[64];
    NiSprintf(acPrefix2, 64, "ApplyMode ");
    pkStrings->Add(NiGetViewerString(acPrefix2,
        static_cast<int>(GetApplyMode())));

    char acPrefix[64];
    for (UInt32 i = 0; i < uiListSize; ++i)
    {
        Map* pkMap = m_kMaps.m_pBase[i];
        if (!pkMap)
            continue;

        switch (i)
        {
        case 1:
            pkStrings->Add(NiGetViewerString("MultiTexture Dark Map", i));
            break;
        case 2:
            pkStrings->Add(NiGetViewerString("MultiTexture Detail Map", i));
            break;
        case 3:
            pkStrings->Add(NiGetViewerString("MultiTexture Gloss Map", i));
            break;
        case 4:
            pkStrings->Add(NiGetViewerString("MultiTexture Glow Map", i));
            break;
        case 5:
        {
            BumpMap* bump = static_cast<BumpMap*>(pkMap);
            pkStrings->Add(NiGetViewerString("MultiTexture Bump Map", i));
            pkStrings->Add(NiGetViewerString("m_fLumaScale",
                bump->GetLumaScale()));
            pkStrings->Add(NiGetViewerString("m_fLumaOffset",
                bump->GetLumaOffset()));
            pkStrings->Add(NiGetViewerString("m_fBumpMat00",
                bump->GetBumpMat00()));
            pkStrings->Add(NiGetViewerString("m_fBumpMat01",
                bump->GetBumpMat01()));
            pkStrings->Add(NiGetViewerString("m_fBumpMat10",
                bump->GetBumpMat10()));
            pkStrings->Add(NiGetViewerString("m_fBumpMat11",
                bump->GetBumpMat11()));
            break;
        }
        default:
            pkStrings->Add(NiGetViewerString("MultiTexture Decal Map", i));
            break;
        }

        NiSprintf(acPrefix, 64, "m_spTexture ");
        pkStrings->Add(NiGetViewerString(acPrefix, pkMap->GetTexture()));
        NiSprintf(acPrefix, 64, "Clamp Mode ");
        pkStrings->Add(GetViewerString(acPrefix, pkMap->GetClampMode()));
        NiSprintf(acPrefix, 64, "Filter Mode");
        pkStrings->Add(GetViewerString(acPrefix, pkMap->GetFilterMode()));
        NiSprintf(acPrefix, 64, "Texture Coord Index ");
        pkStrings->Add(NiGetViewerString(acPrefix, pkMap->GetTextureIndex()));
    }

    if (m_pkShaderMaps)
    {
        uiListSize = m_pkShaderMaps->m_usSize;
        for (UInt32 i = 0; i < uiListSize; ++i)
        {
            ShaderMap* pkMap = static_cast<ShaderMap*>(
                m_pkShaderMaps->m_pBase[i]);
            if (!pkMap)
                continue;

            pkStrings->Add(NiGetViewerString("Shader Map", i));
            pkStrings->Add(NiGetViewerString("m_uiID", pkMap->GetID()));
            NiSprintf(acPrefix, 64, "m_spTexture ");
            pkStrings->Add(NiGetViewerString(acPrefix, pkMap->GetTexture()));
            NiSprintf(acPrefix, 64, "Clamp Mode ");
            pkStrings->Add(GetViewerString(acPrefix, pkMap->GetClampMode()));
            NiSprintf(acPrefix, 64, "Filter Mode");
            pkStrings->Add(GetViewerString(acPrefix, pkMap->GetFilterMode()));
            NiSprintf(acPrefix, 64, "Texture Coord Index ");
            pkStrings->Add(NiGetViewerString(acPrefix, pkMap->GetTextureIndex()));
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007052F0 XB1.2.1 0x825FD648 PC1.2 0x008D0990 PC1.1 0x006FAD90 PC1.0 0x006FAFE0 XB1.0 ?.
void NiTexturingProperty::Map::LoadBinary(NiStream& kStream)
{
    kStream.ReadLinkID();
    if (kStream.GetFileVersion() < NiStream::GetVersion(20, 1, 0, 2))
    {
        // In 20.1.0.2 and later, these values are located in the flags. 
        ClampMode eClamp;
        NiStreamLoadEnum(kStream, eClamp);
        SetClampMode(eClamp);

        FilterMode eFilter;
        NiStreamLoadEnum(kStream, eFilter);
        SetFilterMode(eFilter);

        unsigned int uiTexCoord;
        NiStreamLoadBinary(kStream, uiTexCoord);
        SetTextureIndex(uiTexCoord);
    }
    else
    {
        NiStreamLoadBinary(kStream, m_uFlags);
    }

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 3, 0, 4))
    {
        short sLandK;
        NiStreamLoadBinary(kStream, sLandK);
        NiStreamLoadBinary(kStream, sLandK);
    }

    if (kStream.GetFileVersion() < NiStream::GetVersion(4, 1, 0, 16))
    {
        NiBool abManual[2];
        NiStreamLoadBinary(kStream, abManual);
    }

    if (kStream.GetFileVersion() >= NiStream::GetVersion(10, 0, 1, 10))
    {
        m_pkTextureTransform = NULL;

        NiBool bTextureTransform;
        NiStreamLoadBinary(kStream, bTextureTransform);

        // Load the Texture transform if one is needed
        if (bTextureTransform == 1)
        {
            m_pkTextureTransform = new NiTextureTransform();
            m_pkTextureTransform->LoadBinary(kStream);
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x007054D0 XB1.2.1 0x825FD8C0 PC1.2 0x008D0B70 PC1.1 0x006FAF60 PC1.0 0x006FB1B0 XB1.0 ?.
void NiTexturingProperty::Map::SaveBinary(NiStream& kStream)
{
    kStream.SaveLinkID(m_spTexture);

    // 2.0: clamp/filter/texcoord packed into the flags from 20.1.0.2 on
    if (kStream.GetFileVersion() < NiStream::GetVersion(20, 1, 0, 2))
    {
        ClampMode eClamp = GetClampMode();
        NiStreamSaveEnum(kStream, eClamp);
        FilterMode eFilter = GetFilterMode();
        NiStreamSaveEnum(kStream, eFilter);
        unsigned int uiTexCoord = GetTextureIndex();
        NiStreamSaveBinary(kStream, uiTexCoord);
    }
    else
    {
        NiStreamSaveBinary(kStream, m_uFlags);
    }

    // Check for the Texture Transform and Save if Necessary
    NiBool bTextureTransform = (m_pkTextureTransform != NULL);
    NiStreamSaveBinary(kStream, bTextureTransform);
    
    if (m_pkTextureTransform != NULL)
    {
        m_pkTextureTransform->SaveBinary(kStream);
    }

}

// FUNCTION PC1.2.1 F0x00705810 XB1.2.1 ? PC1.2 F0x008D0EB0 PC1.1 F0x006FB280 PC1.0 F0x006FAFC0 XB1.0 ?.
NiTexturingProperty::BumpMap::BumpMap()
    : m_fLumaScale(1.0f), m_fLumaOffset(0.0f),
      m_fBumpMat00(0.5f), m_fBumpMat01(0.0f),
      m_fBumpMat10(0.0f), m_fBumpMat11(0.5f)
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007055F0 XB1.2.1 0x825FDA00 PC1.2 0x008D0C90 PC1.1 0x006FB080 PC1.0 0x006FB2D0 XB1.0 ?.
void NiTexturingProperty::BumpMap::LoadBinary(NiStream& kStream)
{
    Map::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_fLumaScale);
    NiStreamLoadBinary(kStream, m_fLumaOffset);
    NiStreamLoadBinary(kStream, m_fBumpMat00);
    NiStreamLoadBinary(kStream, m_fBumpMat01);
    NiStreamLoadBinary(kStream, m_fBumpMat10);
    NiStreamLoadBinary(kStream, m_fBumpMat11);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007056C0 XB1.2.1 0x825FDB00 PC1.2 0x008D0D60 PC1.1 0x006FB140 PC1.0 0x006FB390 XB1.0 ?.
void NiTexturingProperty::BumpMap::SaveBinary(NiStream& kStream)
{
    Map::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_fLumaScale);
    NiStreamSaveBinary(kStream, m_fLumaOffset);
    NiStreamSaveBinary(kStream, m_fBumpMat00);
    NiStreamSaveBinary(kStream, m_fBumpMat01);
    NiStreamSaveBinary(kStream, m_fBumpMat10);
    NiStreamSaveBinary(kStream, m_fBumpMat11);
}

// FUNCTION PC1.2.1 F0x00705810 XB1.2.1 ? PC1.2 F0x008D0EB0 PC1.1 F0x006FB280 PC1.0 F0x006FAFC0 XB1.0 ?.
NiTexturingProperty::ShaderMap::ShaderMap() : m_uiID(0)
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00705790 XB1.2.1 0x825FDC00 PC1.2 0x008D0E30 PC1.1 0x006FB200 PC1.0 0x006FB450 XB1.0 ?.
void NiTexturingProperty::ShaderMap::LoadBinary(NiStream& kStream)
{
    Map::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_uiID);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007057D0 XB1.2.1 0x825FDC60 PC1.2 0x008D0E70 PC1.1 0x006FB240 PC1.0 0x006FB490 XB1.0 ?.
void NiTexturingProperty::ShaderMap::SaveBinary(NiStream& kStream)
{
    Map::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_uiID);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00704290 XB1.2.1 0x825FB280 PC1.2 0x008CF930 PC1.1 0x006F9DB0 PC1.0 0x006F9FE0 XB1.0 ?.
bool NiTexturingProperty::Map::operator==(const Map& kObj) const
{
    if (((m_spTexture == 0) && (kObj.m_spTexture != 0)) ||
        ((m_spTexture != 0) && !m_spTexture->IsEqual(kObj.m_spTexture)) ||
        (m_uFlags != kObj.m_uFlags))
    {
        return false;
    }

    if (m_pkTextureTransform != NULL && kObj.m_pkTextureTransform != NULL)
    {
        if (*m_pkTextureTransform != *kObj.m_pkTextureTransform)
            return false;
    }
    else if (m_pkTextureTransform == NULL && kObj.m_pkTextureTransform != NULL)
    {
        return false;
    }
    else if (m_pkTextureTransform != NULL && kObj.m_pkTextureTransform == NULL)
    {
        return false;
    }

    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool NiTexturingProperty::Map::IsEqual(Map* pkObject)
{
    return (*this == *pkObject);
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00704300 XB1.2.1 0x825FB388 PC1.2 0x008CF9A0 PC1.1 0x006F9E20 PC1.0 0x006FA050 XB1.0 ?.
bool NiTexturingProperty::BumpMap::operator==(
    const BumpMap& kObj) const
{
    if (!(*((Map*)this) == *((Map*)&kObj)))
        return false;

    if ((m_fLumaScale != kObj.m_fLumaScale) ||
        (m_fLumaOffset != kObj.m_fLumaOffset) ||
        (m_fBumpMat00 != kObj.m_fBumpMat00) ||
        (m_fBumpMat01 != kObj.m_fBumpMat01) ||
        (m_fBumpMat10 != kObj.m_fBumpMat10) ||
        (m_fBumpMat11 != kObj.m_fBumpMat11))
        return false;

    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool NiTexturingProperty::BumpMap::IsEqual(BumpMap* pkObject)
{
    return (*this == *pkObject);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00704380 XB1.2.1 0x825FB438 PC1.2 0x008CFA20 PC1.1 0x006F9EA0 PC1.0 0x006FA0D0 XB1.0 ?.
bool NiTexturingProperty::ShaderMap::operator==(
    const ShaderMap& kObj) const
{
    if (!(*((Map*)this) == *((Map*)&kObj)))
        return false;

    if (m_uiID != kObj.m_uiID)
        return false;

    return true;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool NiTexturingProperty::ShaderMap::IsEqual(ShaderMap* pkObject)
{
    return (*this == *pkObject);
}

// FUNCTION PC1.2.1 0x00704510 XB1.2.1 0x825FB5B8 PC1.2 0x008CFBB0 PC1.1 0x006FA080 PC1.0 0x006FA2B0 XB1.0 ?.

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x006FB2A0 PC1.0 0x006F9FA0 XB1.0 ?.
NiTexturingProperty::Map::~Map()
{
    delete m_pkTextureTransform;
}

// FUNCTION PC1.2.1 0x00705810 XB1.2.1 ? PC1.2 0x008D0EB0 PC1.1 0x006FB280 PC1.0 0x006FAFC0 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00704A60 XB1.2.1 0x825FBCA8 PC1.2 0x008D0100 PC1.1 0x006FA500 PC1.0 0x006FA730 XB1.0 ?.
NiObject* NiTexturingProperty::CreateObject()
{
    return new NiTexturingProperty;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00705240 XB1.2.1 0x825FC080 PC1.2 0x008D08E0 PC1.1 0x006FACF0 PC1.0 0x006FAF20 XB1.0 ?.
void NiTexturingProperty::_SDMInit()
{
    ms_spDefault = new NiTexturingProperty;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007040C0 XB1.2.1 ? PC1.2 0x008CF760 PC1.1 0x006F9BF0 PC1.0 0x006F9DE0 XB1.0 ?.
void NiTexturingProperty::_SDMShutdown()
{
    ms_spDefault = 0;
}


// Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00703C80 XB1.2.1 0x825FAE08 PC1.2 0x008CF320 PC1.1 0x006F9790 PC1.0 0x006F9980 XB1.0 ?.
NiTexturingProperty::~NiTexturingProperty()
{
    for (unsigned int i = 0; i < m_kMaps.GetSize(); i++)
        delete m_kMaps.GetAt(i);

    if (m_pkShaderMaps)
    {
        for (unsigned int i = 0; i < m_pkShaderMaps->GetSize(); i++)
            delete m_pkShaderMaps->GetAt(i);

        delete m_pkShaderMaps;
    }
}

// Member dtor of m_kMaps, called from the ctor/dtor unwind.
// FUNCTION PC1.2.1 0x00703C00 XB1.2.1 ? PC1.2 0x008CF2A0 PC1.1 0x006F9710 PC1.0 0x006F9900 XB1.0 ?.

// FUNCTION PC1.2.1 0x00703C20 XB1.2.1 ? PC1.2 0x008CF2C0 PC1.1 0x006F9730 PC1.0 0x006F9920 XB1.0 ?.
template class NiTArray<NiTexturingProperty::Map *>;

// FUNCTION PC1.2.1 0x00703C50 XB1.2.1 ? PC1.2 0x008CF2F0 PC1.1 0x006F9760 PC1.0 0x006F9950 XB1.0 ?.
template class NiTArray<NiTexturingProperty::ShaderMap *>;

// FUNCTION PC1.2.1 0x00704130 XB1.2.1 ? PC1.2 0x008CF7D0 PC1.1 0x006F9C60 PC1.0 0x006F9E50 XB1.0 ?.
NiTexturingProperty::Map::Map(NiTexture* pkTexture,
    UInt32 index, UInt32 clampMode, UInt32 filterMode,
    NiTextureTransform* pkTextureTransform)
    : m_uFlags(0), m_spTexture(pkTexture), m_pkTextureTransform(pkTextureTransform)
{
    UInt8 hi = static_cast<UInt8>((clampMode << 4) | filterMode);
    m_uFlags = (((hi << 8) | (m_uFlags & 0xC0FF)) & 0xFF00) | index;
}

// Args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00704190 XB1.2.1 0x825FC128 PC1.2 0x008CF830 PC1.1 0x006F9CC0 PC1.0 0x006F9EB0 XB1.0 ?.
NiTexturingProperty::Map::Map(const Map& kObj) :
    m_uFlags(kObj.m_uFlags),
    m_spTexture(kObj.m_spTexture)
{
    if (kObj.m_pkTextureTransform)
    {
        m_pkTextureTransform = new NiTextureTransform(
            kObj.m_pkTextureTransform->GetTranslate(), 
            kObj.m_pkTextureTransform->GetRotate(),
            kObj.m_pkTextureTransform->GetScale(), 
            kObj.m_pkTextureTransform->GetCenter(), 
            kObj.m_pkTextureTransform->GetTransformMethod());
    }
    else
    {
        m_pkTextureTransform = NULL;
    }
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiTexturingProperty::GetDecalArrayCount() const
{
    return m_kMaps.GetSize() - DECAL_BASE;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTexturingProperty::SetBaseTextureIndex(unsigned int uiIndex)
{
    Map* pkBaseMap = m_kMaps.GetAt(0);
    if (!pkBaseMap)
    {
        pkBaseMap = new Map;
        m_kMaps.SetAt(0, pkBaseMap);
    }

    pkBaseMap->SetTextureIndex(uiIndex);
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTexturingProperty::SetBumpMap(BumpMap* pkMap)
{
    // Item in the BUMP_MAP slot is always of the BumpMap subclass
    BumpMap* pkOld = (BumpMap*)(m_kMaps.GetAt(BUMP_INDEX));
    if (pkMap != pkOld)
    {
        delete pkOld;
        m_kMaps.SetAt(BUMP_INDEX, pkMap);
    }

    SetMultiTexture(pkMap);
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTexturingProperty::SetDarkMap(Map* pkMap)
{
    Map* pkOld = m_kMaps.GetAt(DARK_INDEX);
    if(pkMap != pkOld)
    {
        delete pkOld;
        m_kMaps.SetAt(DARK_INDEX, pkMap);
    }

    SetMultiTexture(pkMap);
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTexturingProperty::SetDetailMap(Map* pkMap)
{
    Map* pkOld = m_kMaps.GetAt(DETAIL_INDEX);
    if (pkMap != pkOld)
    {
        delete pkOld;
        m_kMaps.SetAt(DETAIL_INDEX, pkMap);
    }

    SetMultiTexture(pkMap);
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTexturingProperty::SetGlossMap(Map* pkMap)
{
    Map* pkOld = m_kMaps.GetAt(GLOSS_INDEX);
    if (pkMap != pkOld)
    {
        delete pkOld;
        m_kMaps.SetAt(GLOSS_INDEX, pkMap);
    }

    SetMultiTexture(pkMap);
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTexturingProperty::SetGlowMap(Map* pkMap)
{
    Map* pkOld = m_kMaps.GetAt(GLOW_INDEX);
    if (pkMap != pkOld)
    {
        delete pkOld;
        m_kMaps.SetAt(GLOW_INDEX, pkMap);
    }

    SetMultiTexture(pkMap);
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTexturingProperty::SetMap(unsigned int uiIndex, Map* pkMap)
{
    m_kMaps.SetAt(uiIndex, pkMap);
    if (uiIndex != 0)
    {
        SetMultiTexture(pkMap);
    }
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTexturingProperty::SetShaderMap(unsigned int uiIndex, 
    NiTexturingProperty::ShaderMap* pkMap)
{
    if (!m_pkShaderMaps)
    {
        m_pkShaderMaps = new NiShaderMapArray;
        assert(m_pkShaderMaps);
    }

    if (uiIndex < m_pkShaderMaps->GetSize())
    {
        ShaderMap* pkOld = m_pkShaderMaps->GetAt(uiIndex);

        m_pkShaderMaps->SetAt(uiIndex, pkMap);

        delete pkOld;
    }
    else if (pkMap)
    {
        m_pkShaderMaps->SetAtGrow(uiIndex, pkMap);
    }
}
