// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTexturePalette.h).
#ifndef GAMEBRYO_NITEXTUREPALETTE_H
#define GAMEBRYO_NITEXTUREPALETTE_H

#include "BSShared/BSArchive.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>

class NiTexture;

// Type location src: Gamebryo 2.3.0.1.
// CLASS NiTexturePalette. Name src: Gamebryo 1.2.2.6
class NiTexturePalette : public NiRefObject
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTexturePalette() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~NiTexturePalette() {}
    virtual NiTexture* GetTexture(const char* path, NiTexture* self) = 0;
#ifdef VIBLIVION
    virtual NiPointer<NiTexture> GetTexturePtr(const char* path, NiTexture* self) = 0;
#endif
    virtual void SetTexture(const char* pcPath, NiTexture* pkTex) = 0;

    // GLOBAL PC1.2.1 0x00B3FAC8 XB1.2.1 ? PC1.2 0x00BA49C8 PC1.1 0x000000E0 PC1.0 0x000000E0 XB1.0 ?. Name src: OR PDB
    static NiTexturePalette* k_pGlobalPalette;
};

#endif
