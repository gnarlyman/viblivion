// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiFloatsExtraDataPoint3Controller.h).
#ifndef GAMEBRYO_NIFLOATSEXTRADATAPOINT3CONTROLLER_H
#define GAMEBRYO_NIFLOATSEXTRADATAPOINT3CONTROLLER_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiExtraDataController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiSingleInterpController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"

class NiStream;

class NiInterpolator;

class NiCloningProcess;

class NiObject;

// Type location src: OR PDB.
// CLASS NiFloatsExtraDataPoint3Controller. Name src: EXE
class NiFloatsExtraDataPoint3Controller : public NiExtraDataController
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E26A0 XB1.2.1 0x8268B420 PC1.2 0x0097EC30 PC1.1 0x00782540 PC1.0 0x00782780 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiFloatsExtraDataPoint3Controller()
        : m_iFloatsExtraDataIndex(static_cast<UInt32>(-1)), m_pcCtlrID(0) {}
public:
    // FUNCTION PC1.2.1 0x006E2720 XB1.2.1 0x8268B4A8 PC1.2 0x0097ED00 PC1.1 0x007825D0 PC1.0 0x00782840 XB1.0 ?.
    virtual ~NiFloatsExtraDataPoint3Controller();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E2610 XB1.2.1 0x8268B498 PC1.2 0x0097EB30 PC1.1 0x007824A0 PC1.0 0x00782680 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006E29A0 XB1.2.1 0x8268B650 PC1.2 0x0097EF80 PC1.1 0x00782810 PC1.0 0x00782A80 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006E2A40 XB1.2.1 0x8268B880 PC1.2 0x0097F020 PC1.1 0x007828A0 PC1.0 0x00782B10 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x006E0770 XB1.2.1 0x82688EF8 PC1.2 0x0097ECB0 PC1.1 F0x00780370 PC1.0 F0x00780530 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006E2A80 XB1.2.1 0x8268B8E0 PC1.2 0x0097F060 PC1.1 0x007828E0 PC1.0 F0x00783000 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB. Body src: Gamebryo 2.3.0.1 (restructured).
    // FUNCTION PC1.2.1 0x006E28E0 XB1.2.1 0x8268B778 PC1.2 0x0097EEC0 PC1.1 0x00782770 PC1.0 0x007829E0 XB1.0 ?.
    virtual void Update(NiTime fTime);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006E2620 XB1.2.1 ? PC1.2 F0x0097EB40 PC1.1 F0x007824D0 PC1.0 F0x007826B0 XB1.0 ?.
    virtual NiBlendInterpolator* CreateBlendInterpolator(UInt16 usIndex = 0,
        bool bManagerControlled = false, bool bAccumulateAnimations = false,
        float fWeightThreshold = 0.0f, UInt8 ucArraySize = 2) const;
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; NiNew -> new).
    // FUNCTION PC1.2.1 0x006E2760 XB1.2.1 0x8268B510 PC1.2 0x0097ED40 PC1.1 0x007825F0 PC1.0 0x00782860 XB1.0 ?.
    virtual NiInterpolator* CreatePoseInterpolator(UInt16 usIndex = 0);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x006E2B60 XB1.2.1 ? PC1.2 0x0097EBC0 PC1.1 F0x00782A50 PC1.0 0x00782720 XB1.0 ?.
    virtual const char* GetCtlrID();
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB. Locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 F0x006E2C40 XB1.2.1 ? PC1.2 F0x0097ECD0 PC1.1 F0x00782B30 PC1.0 F0x00782810 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006E2840 XB1.2.1 0x8268B6C8 PC1.2 0x0097EE20 PC1.1 0x007826C0 PC1.0 0x00782930 XB1.0 ?.
    virtual void SynchronizePoseInterpolator(NiInterpolator* pkInterp,
        UInt16 usIndex = 0);
protected:
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x006ECB50 XB1.2.1 0x82695870 PC1.2 0x0097EC20 PC1.1 0x007DE120 PC1.0 0x007DE0F0 XB1.0 ?.
    virtual bool InterpolatorIsCorrectType(NiInterpolator* pkInterpolator,
        UInt16 usIndex) const;
public:
    // Name src: EXE. Args src: OR PDB. Body src: Gamebryo 2.3.0.1 (restructured).
    // FUNCTION PC1.2.1 0x006E2AC0 XB1.2.1 0x8268B940 PC1.2 0x0097F0A0 PC1.1 0x00782920 PC1.0 0x00782B50 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x006E40F0 XB1.2.1 ? PC1.2 F0x0097ECC0 PC1.1 0x007825C0 PC1.0 F0x00782800 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);

protected:
    SInt32 m_iFloatsExtraDataIndex;                       // 48. Name src: Gamebryo 2.3.0.1
    char* m_pcCtlrID;                   // 4C - owned controller ID. Name src: OR PDB

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiFloatsExtraDataPoint3Controller* destination,
        NiCloningProcess& cloning);

public:
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int GetFloatsExtraDataIndex() const;

    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFloatsExtraDataIndex(int iFloatsExtraDataIndex);
};

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiFloatsExtraDataPoint3Controller::SetFloatsExtraDataIndex(
    int iFloatsExtraDataIndex)
{
    m_iFloatsExtraDataIndex = iFloatsExtraDataIndex;
    m_pcCtlrID = NULL;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline int NiFloatsExtraDataPoint3Controller::GetFloatsExtraDataIndex() const
{
    return m_iFloatsExtraDataIndex;
}

#endif
