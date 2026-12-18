// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiFloatsExtraDataController.h).
#ifndef GAMEBRYO_NIFLOATSEXTRADATACONTROLLER_H
#define GAMEBRYO_NIFLOATSEXTRADATACONTROLLER_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiExtraDataController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiSingleInterpController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"

class NiStream;

class NiInterpolator;

class NiCloningProcess;

class NiObject;

// Type location src: OR PDB.
// CLASS NiFloatsExtraDataController. Name src: EXE
class NiFloatsExtraDataController : public NiExtraDataController
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetFloatsExtraDataIndex() const { return m_iFloatsExtraDataIndex; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFloatsExtraDataIndex(SInt32 v) { m_iFloatsExtraDataIndex = v; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E2BC0 XB1.2.1 0x8268B9E8 PC1.2 0x0097F1D0 PC1.1 0x00782AB0 PC1.0 0x00782C90 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiFloatsExtraDataController()
        : m_iFloatsExtraDataIndex(static_cast<UInt32>(-1)), m_pcCtlrID(0) {}
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x007829C0 PC1.0 0x00782BF0 XB1.0 ?.
    virtual ~NiFloatsExtraDataController();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E2B50 XB1.2.1 0x8268BAC0 PC1.2 0x0097F130 PC1.1 0x007829B0 PC1.0 0x00782BE0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E2E00 XB1.2.1 0x8268BB98 PC1.2 0x0097F3E0 PC1.1 0x00782CB0 PC1.0 0x00782E60 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E2EA0 XB1.2.1 0x8268BD58 PC1.2 0x0097F480 PC1.1 0x00782E00 PC1.0 0x00782FB0 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiFloatsExtraData::IsKindOf; +&; +::ms_RTTI).
    // FUNCTION PC1.2.1 0x006E2D80 XB1.2.1 0x8268BC80 PC1.2 0x0097F360 PC1.1 0x00782C30 PC1.0 0x00782DE0 XB1.0 ?.
    virtual void Update(NiTime fTime);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006E2F90 XB1.2.1 ? PC1.2 F0x0097F140 PC1.1 0x007829E0 PC1.0 0x00782C10 XB1.0 ?.
    virtual NiBlendInterpolator* CreateBlendInterpolator(UInt16 usIndex = 0,
        bool bManagerControlled = false, bool bAccumulateAnimations = false,
        float fWeightThreshold = 0.0f, UInt8 ucArraySize = 2) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E2CB0 XB1.2.1 0x8268BB38 PC1.2 0x0097F290 PC1.1 0x00782B80 PC1.0 0x00782D30 XB1.0 ?.
    virtual NiInterpolator* CreatePoseInterpolator(UInt16 usIndex = 0);
    // Name & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E2B60 XB1.2.1 0x8268B5C0 PC1.2 F0x0097EBC0 PC1.1 0x00782A50 PC1.0 F0x00782720 XB1.0 ?.
    virtual const char* GetCtlrID();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E2C40 XB1.2.1 0x8268BA60 PC1.2 0x0097ECD0 PC1.1 0x00782B30 PC1.0 0x00782810 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E2D20 XB1.2.1 0x8268BC10 PC1.2 0x0097F300 PC1.1 0x00782BE0 PC1.0 0x00782D90 XB1.0 ?.
    virtual void SynchronizePoseInterpolator(NiInterpolator* pkInterp,
        UInt16 usIndex = 0);
    // Name src: EXE. Args src: OR PDB. Body src: Gamebryo 2.3.0.1 (restructured).
    // FUNCTION PC1.2.1 0x006E2EF0 XB1.2.1 0x8268BDD8 PC1.2 0x0097F4D0 PC1.1 0x00782E50 PC1.0 0x00783040 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
protected:
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x006D0680 XB1.2.1 ? PC1.2 F0x0097F1C0 PC1.1 F0x0072E470 PC1.0 F0x00782C80 XB1.0 ?.
    virtual bool InterpolatorIsCorrectType(NiInterpolator* pkInterpolator, UInt16 usIndex) const;
public:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E3250 XB1.2.1 ? PC1.2 F0x0096CFA0 PC1.1 F0x007770C0 PC1.0 F0x00777350 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E40F0 XB1.2.1 ? PC1.2 F0x0097ECC0 PC1.1 F0x007825C0 PC1.0 F0x00782800 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E2A80 XB1.2.1 ? PC1.2 F0x0097F060 PC1.1 F0x007828E0 PC1.0 0x00783000 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);

protected:
    SInt32 m_iFloatsExtraDataIndex;                       // 48. Name src: Gamebryo 1.2.2.6
    char* m_pcCtlrID;                   // 4C. Name src: Gamebryo 1.2.2.6

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiFloatsExtraDataController* destination,
        NiCloningProcess& cloning);
};

#endif
