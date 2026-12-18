// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiProperty.h).
#ifndef GAMEBRYO_NIPROPERTY_H
#define GAMEBRYO_NIPROPERTY_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"

class NiCloningProcess;

// Abstract base of render state properties.
// Type location src: OR PDB.
// CLASS NiProperty. Name src: Gamebryo 1.2.2.6
class NiProperty : public NiObjectNET
{
public:
    // Type location src: OR PDB.
    // Enum src: OR PDB
    enum
    {
        ALPHA = 0,
        FOG = 1,
        MATERIAL = 2,
        REND_SPEC = 3,
        SHADE = 4,
        STENCIL = 5,
        TEXTURING = 6,
        VERTEX_COLOR = 7,
        WIREFRAME = 8,
        ZBUFFER = 9,
        MAX_TYPES = 10,
        DITHER = 11,
        SPECULAR = 12
    };

    NiDeclareRTTI;
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiProperty() {}

    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00700AC0 XB1.2.1 0x825F4B90 PC1.2 0x008CC3C0 PC1.1 0x006F0E60 PC1.0 0x006F1010 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D7DF0 XB1.2.1 0x825F4B18 PC1.2 0x008CC360 PC1.1 0x00777E50 PC1.0 0x007780E0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00700A70 XB1.2.1 0x8267F5A8 PC1.2 0x00974480 PC1.1 0x00777E60 PC1.0 0x007780F0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00700A80 XB1.2.1 0x825F4B20 PC1.2 0x008CC370 PC1.1 0x00777E70 PC1.0 0x00778100 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D7E00 XB1.2.1 0x825F4B28 PC1.2 0x008CC380 PC1.1 0x00777E80 PC1.0 0x00778110 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00700B10 XB1.2.1 0x825F4C00 PC1.2 0x008CC410 PC1.1 0x006F0EB0 PC1.0 0x006F1060 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    virtual int Type() const = 0;
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00700A90 XB1.2.1 0x825F4B30 PC1.2 0x008CC390 PC1.1 0x006F0E30 PC1.0 0x006F0FB0 XB1.0 ?.
    virtual void Update(NiTime fTime);

protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00700A60 XB1.2.1 0x825F4B10 PC1.2 0x008CC350 PC1.1 0x006F0E20 PC1.0 0x006F0FA0 XB1.0 ?.
    void CopyMembers(NiProperty* pkDest, NiCloningProcess& kCloning);
public:
    enum
    {
        MAX_POS = 0,
    };
};

#endif
