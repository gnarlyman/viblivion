// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysBoundUpdateModifier.h).
#ifndef GAMEBRYO_NIPSYSBOUNDUPDATEMODIFIER_H
#define GAMEBRYO_NIPSYSBOUNDUPDATEMODIFIER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"

class NiMeshPSysData;

class NiPSysData;

class NiStream;

class NiObject;

class NiBound;

class NiCloningProcess;

// Type location src: OR PDB.
// CLASS NiPSysBoundUpdateModifier. Name src: EXE
class NiPSysBoundUpdateModifier : public NiPSysModifier
{
public:
    enum { AUTO_SKIP_UPDATE = -1 };
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt16 GetUpdateSkip() const;
protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    __declspec(nothrow) NiPSysBoundUpdateModifier()
        : m_sUpdateSkip(0), m_usUpdateCount(0), m_pkSkipBounds(0) {}
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0075A9D0 XB1.2.1 0x82656C40 PC1.2 0x00920010 PC1.1 0x007AE100 PC1.0 0x007AE1D0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075A9E0 XB1.2.1 0x82656B60 PC1.2 0x00920020 PC1.1 0x007AE110 PC1.0 0x007AE1E0 XB1.0 ?.
    static NiObject* CreateObject();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075AC80 XB1.2.1 0x826570C0 PC1.2 0x009202C0 PC1.1 0x007AE3C0 PC1.0 0x007AE490 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075B100 XB1.2.1 0x82657508 PC1.2 0x00920740 PC1.1 0x007AE7D0 PC1.0 0x007AE8A0 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name src: EXE. Args src: OR PDB. Locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiMeshPSysData::IsKindOf; +&; +::ms_RTTI).
    // FUNCTION PC1.2.1 0x0075ACE0 XB1.2.1 0x82657138 PC1.2 0x00920320 PC1.1 0x007AE420 PC1.0 0x007AE4F0 XB1.0 ?.
    virtual void Update(NiTime fTime, NiPSysData* pkData);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075B180 XB1.2.1 0x826575B0 PC1.2 0x009207C0 PC1.1 0x007AE850 PC1.0 0x007AE920 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075AA20 XB1.2.1 0x82656BD8 PC1.2 0x00920060 PC1.1 0x007AE150 PC1.0 0x007AE220 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0075B1C0 XB1.2.1 0x82657610 PC1.2 0x00920800 PC1.1 0x007AE890 PC1.0 0x007AE960 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* strings);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~NiPSysBoundUpdateModifier();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EC2C0 XB1.2.1 ? PC1.2 F0x0091C400 PC1.1 F0x00770820 PC1.0 F0x007AF4B0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075A870 XB1.2.1 0x82656C50 PC1.2 0x0091FEB0 PC1.1 0x007ADFA0 PC1.0 0x007AE070 XB1.0 ?.
    void SetUpdateSkip(SInt16 sUpdateSkip);
protected:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075AA90 XB1.2.1 0x82656E40 PC1.2 0x009200D0 PC1.1 0x007AE1C0 PC1.0 0x007AE290 XB1.0 ?.
    void UpdateMeshBounds(NiTime fTime, NiMeshPSysData* pkMeshData);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiPSysBoundUpdateModifier* dest,
        NiCloningProcess& cloning);

    SInt16 m_sUpdateSkip;                // 18. Name src: Gamebryo 1.2.2.6
    UInt16 m_usUpdateCount;              // 1A. Name src: Gamebryo 1.2.2.6
    NiBound* m_pkSkipBounds;             // 1C. Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ResetUpdateSkipBounds();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0074E220 XB1.2.1 ? PC1.2 F0x0091ACC0 PC1.1 F0x00770810 PC1.0 F0x00763720 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
};

#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysBoundUpdateModifier.inl"

#endif
