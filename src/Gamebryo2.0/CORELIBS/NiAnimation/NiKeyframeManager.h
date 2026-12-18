// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiKeyframeManager.h).
#ifndef GAMEBRYO_NIKEYFRAMEMANAGER_H
#define GAMEBRYO_NIKEYFRAMEMANAGER_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiSequence.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include <stddef.h>

// Type location src: OR PDB.
// CLASS NiKeyframeManager. Name src: EXE
class NiKeyframeManager : public NiTimeController
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E1A00 XB1.2.1 0x82689F18 PC1.2 0x0097DF20 PC1.1 0x007818F0 PC1.0 0x00781AD0 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E18D0 XB1.2.1 0x82689D38 PC1.2 0x0097DDF0 PC1.1 0x007817E0 PC1.0 0x007819C0 XB1.0 ?.
    NiKeyframeManager();

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E1970 XB1.2.1 0x82689DB0 PC1.2 0x0097DE90 PC1.1 0x00781870 PC1.0 0x00781A50 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E12C0 XB1.2.1 0x82689F60 PC1.2 0x0097D7C0 PC1.1 0x007811C0 PC1.0 0x007813A0 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E16A0 XB1.2.1 0x82689B18 PC1.2 0x0097DBA0 PC1.1 0x007815A0 PC1.0 0x00781780 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x00754EA0 XB1.2.1 ? PC1.2 F0x0097D400 PC1.1 F0x0072A020 PC1.0 F0x00780D70 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x00754EB0 XB1.2.1 ? PC1.2 F0x0091A460 PC1.1 F0x007A8910 PC1.0 F0x0072A260 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006D0540 XB1.2.1 ? PC1.2 F0x00919150 PC1.1 F0x007A8920 PC1.0 F0x0072A270 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void Update(NiTime) {}
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x008B8350 XB1.2.1 ? PC1.2 F0x0097C950 PC1.1 F0x00729940 PC1.0 F0x007796E0 XB1.0 ?.
    virtual bool TargetIsRequiredType() const;

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool Add(NiSequence* sequence);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E11E0 XB1.2.1 0x82689E20 PC1.2 0x0097D6E0 PC1.1 0x007810F0 PC1.0 0x007812D0 XB1.0 ?.
    bool Add(const char* fileName, const char* sequenceName,
        UInt32 index = 0);

public:
    // Type location src: inferred.
    // CLASS LinkRecord. Name src: Gamebryo 1.2.2.6
    class LinkRecord
    {
    public:
        // FUNCTION PC1.2.1 0x006E0EF0 XB1.2.1 ? PC1.2 0x0097D410 PC1.1 0x00780BB0 PC1.0 0x00780D80 XB1.0 ?.
        LinkRecord();
        NiTArray<UInt32> m_kTextKeyReferences;  // Name src: Gamebryo 1.2.2.6
        NiTArray<char*> m_kSequenceNames;  // Name src: Gamebryo 1.2.2.6
        NiTArray<UInt32> m_kNumSequenceKeys;  // Name src: Gamebryo 1.2.2.6
        NiTArray<char*> m_kObjectName;  // Name src: Gamebryo 1.2.2.6
    };

protected:
    // GLOBAL PC1.2.1 0x00B3E040 XB1.2.1 0x82A86D54 PC1.2 0x00BA8E28 PC1.1 0x00B64BC8 PC1.0 0x00B4AF50 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static LinkRecord* ms_pkLinkRecord;

    NiTStringPointerMap<NiPointer<NiSequence> > m_kMap; // 3C. Name src: Gamebryo 1.2.2.6
};

// Type location src: inferred.
struct NiKeyframeManagerLayoutCheck
{
};

#endif
