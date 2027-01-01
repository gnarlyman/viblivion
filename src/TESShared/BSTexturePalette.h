// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/BSTexturePalette.h).
#ifndef GAMEBRYO_BSTEXTUREPALETTE_H
#define GAMEBRYO_BSTEXTUREPALETTE_H

#include "BSShared/BSArchive.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturePalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>

class NiTexture;
class BSFileEntry;

template <> NiTPointerMap<const BSFileEntry*, NiPointer<NiTexture> >::NiTPointerMap(UInt32 uiHashSize);
template <> void NiTMapBase<NiTPointerAllocator<unsigned int>, const BSFileEntry*, NiPointer<NiTexture> >::SetAt(const BSFileEntry* key, NiPointer<NiTexture> value);
template <> void NiTMapBase<NiTPointerAllocator<unsigned int>, const BSFileEntry*, NiPointer<NiTexture> >::SetValue(NiTMapItem<const BSFileEntry*, NiPointer<NiTexture> >* item, const BSFileEntry* key, NiPointer<NiTexture> value);
template <> void NiTMapBase<NiTPointerAllocator<unsigned int>, const char*, NiPointer<NiTexture> >::SetAt(const char* key, NiPointer<NiTexture> value);
template <> void NiTStringTemplateMap<NiTPointerMap<const char*, NiPointer<NiTexture> >, NiPointer<NiTexture> >::SetValue(NiTMapItem<const char*, NiPointer<NiTexture> >* item, const char* key, NiPointer<NiTexture> value);

// Type location src: OR PDB.
// CLASS BSTexturePalette. Name src: EXE
class BSTexturePalette : public NiTexturePalette
{
    friend class Script;
protected:
    // GLOBAL PC1.2.1 0x00B35380 XB1.2.1 ? PC1.2 0x00B35380 PC1.1 0x00AF0E80 PC1.0 0x00AD9B00 XB1.0 ?. Name src: OR PDB
    static NiCriticalSection AddCrit;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Lock() { AddCrit.Lock(); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Unlock() { AddCrit.Unlock(); }
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A24F0 XB1.2.1 0x821CFAD0 PC1.2 0x004A2320 PC1.1 0x0049AB30 PC1.0 0x0049AC40 XB1.0 ?.
    BSTexturePalette(unsigned int hashSize = 37);
    // FUNCTION PC1.2.1 0x004A2970 XB1.2.1 ? PC1.2 0x004A27A0 PC1.1 0x0049AC20 PC1.0 0x0049AD30 XB1.0 ?.
    virtual ~BSTexturePalette();

    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A1D80 XB1.2.1 0x821D01A8 PC1.2 0x004A1C60 PC1.1 0x0049A470 PC1.0 0x0049A490 XB1.0 ?.
    virtual NiTexture* GetTexture(const char* path, NiTexture* self);
#ifdef VIBLIVION
    virtual NiPointer<NiTexture> GetTexturePtr(const char* path, NiTexture* self);
#endif
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A2000 XB1.2.1 0x821D06A0 PC1.2 0x004A1EE0 PC1.1 0x00499F30 PC1.0 0x0049A6F0 XB1.0 ?.
    virtual void SetTexture(const char* path, NiTexture* texture);
    // Looks a texture up by file entry. Name + args src: OR PDB
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A1ED0 XB1.2.1 0x821D0280 PC1.2 0x004A1DB0 PC1.1 0x0049A570 PC1.0 0x0049A590 XB1.0 ?.
    NiTexture* GetTexture(const BSFileEntry* apEntry, NiTexture* apSelf) const;
#ifdef VIBLIVION
    NiPointer<NiTexture> GetTexturePtr(const BSFileEntry* apEntry, NiTexture* apSelf) const;
#endif

    // Registers a texture under a file entry. Name + args src: OR PDB
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A1F90 XB1.2.1 ? PC1.2 0x004A1E70 PC1.1 - PC1.0 - XB1.0 ?.
    void SetTexture(const BSFileEntry* apEntry, NiTexture* apTexture);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A2850 XB1.2.1 0x821D00C0 PC1.2 0x004A2680 PC1.1 0x0049AA00 PC1.0 0x0049AB10 XB1.0 ?.
    UInt32 OutputTextureListToWarningFile();
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A23B0 XB1.2.1 0x821D0310 PC1.2 0x004A21E0 PC1.1 0x0049A5F0 PC1.0 0x0049A610 XB1.0 ?.
    void PurgeUnusedEntryTextures();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsEntryEmpty();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void* GetFirstEntryPos();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 0x821D0D48 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void GetNextEntry(void*& arPos, const BSFileEntry*& arKey, NiPointer<NiTexture>& arTexture) { pEntryHash->GetNext(arPos, arKey, arTexture); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsEmpty() { return pHash->m_uiCount == 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A25F0 XB1.2.1 0x821CFD10 PC1.2 0x004A2420 PC1.1 0x0049A7B0 PC1.0 0x0049A8C0 XB1.0 ?.
    void PurgeUnusedTextures();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RemoveAll() { pHash->RemoveAll(); pEntryHash->RemoveAll(); }
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A1A10 XB1.2.1 0x821D07B8 PC1.2 0x004A1890 PC1.1 0x0049A020 PC1.0 0x00499F90 XB1.0 ?.
    bool RemoveTexture(const char* apName);
    // Name src: OR PDB
    bool RemoveTexture(const BSFileEntry*);

protected:
    NiTPointerMap<const BSFileEntry*, NiPointer<NiTexture> >* pEntryHash; // 08. Name src: OR PDB
    NiTStringPointerMap<NiPointer<NiTexture> >* pHash; // 0C. Name src: OR PDB
};

// GLOBAL PC1.2.1 0x00B35300 XB1.2.1 0x82AF1E54 PC1.2 0x00B35300 PC1.1 0x00AF0E38 PC1.0 0x00AD9A80 XB1.0 ?. Name src: OR PDB
extern NiPointer<BSTexturePalette> spTexturePalette;

#endif
