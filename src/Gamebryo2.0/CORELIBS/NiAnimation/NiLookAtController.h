// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiLookAtController.h).
#ifndef GAMEBRYO_NILOOKATCONTROLLER_H
#define GAMEBRYO_NILOOKATCONTROLLER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiFlags.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"

class NiAVObject;

// Type location src: OR PDB.
// CLASS NiLookAtController. Name src: EXE
class NiLookAtController : public NiTimeController
{
public:
    // Type location src: OR PDB.
    enum Axis { X, Y, Z };

protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiLookAtController();

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E0460 XB1.2.1 0x82688908 PC1.2 0x0097C940 PC1.1 0x00780090 PC1.0 0x00780250 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E0490 XB1.2.1 0x82688C88 PC1.2 0x0097C980 PC1.1 0x007800C0 PC1.0 0x00780280 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E0630 XB1.2.1 0x82688D70 PC1.2 0x0097CB20 PC1.1 0x00780240 PC1.0 0x00780400 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E03C0 XB1.2.1 0x82688698 PC1.2 0x0097C8A0 PC1.1 0x0077FFF0 PC1.0 0x007801B0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E03E0 XB1.2.1 0x826886E0 PC1.2 0x0097C8C0 PC1.1 0x00780010 PC1.0 0x007801D0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E06A0 XB1.2.1 0x82688E00 PC1.2 0x0097CB90 PC1.1 0x007802B0 PC1.0 0x00780470 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E0410 XB1.2.1 0x82688758 PC1.2 0x0097C8F0 PC1.1 0x00780040 PC1.0 0x00780200 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006E06F0 XB1.2.1 0x82688E78 PC1.2 0x0097CBE0 PC1.1 0x007802F0 PC1.0 0x007804B0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (-assert(bCloned);; pkLookAt -> pkDest; -{; }pkLookAt -> pkDest).
    // FUNCTION PC1.2.1 0x006E0550 XB1.2.1 0x82688888 PC1.2 0x0097CA40 PC1.1 0x00780170 PC1.0 0x00780330 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
public:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DFFE0 XB1.2.1 0x82688918 PC1.2 0x0097C4C0 PC1.1 0x0077FC10 PC1.0 0x0077FDD0 XB1.0 ?.
    virtual void Update(NiTime fTime);
    // FUNCTION PC1.2.1 F0x006E0470 XB1.2.1 ? PC1.2 F0x00919160 PC1.1 F0x007800A0 PC1.0 F0x00780260 XB1.0 ?.
    virtual ~NiLookAtController() {}
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x008B8350 XB1.2.1 ? PC1.2 0x0097C950 PC1.1 F0x00729940 PC1.0 F0x007796E0 XB1.0 ?.
    virtual bool TargetIsRequiredType() const;

public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E05B0 XB1.2.1 0x82688CF8 PC1.2 0x0097CAA0 PC1.1 0x007801D0 PC1.0 0x00780390 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiLookAtController* dest, NiCloningProcess& cloning);
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetLookAt(NiAVObject* lookAt) { m_pkLookAt = lookAt; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiAVObject* GetLookAt() const { return m_pkLookAt; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFlip(bool flip)
    { SetBit(flip, 1); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetFlip() const { return GetBit(1); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAxis(Axis axis)
    { SetField(axis, 6, 1); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Axis GetAxis() const { return static_cast<Axis>(GetField(0x6, 1)); }

    NiDeclareFlags(UInt16);           // 3C
protected:
    NiAVObject* m_pkLookAt;    // 40. Name src: Gamebryo 1.2.2.6

public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsTransformController() const;
public:
    enum
    {
        FLIP_MASK = 1,
        AXIS_MASK = 6,
        AXIS_POS = 1,
    };
public:
    enum
    {
        MAX_POS = 8,
    };
};

#endif
