// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiFlipController.h).
#ifndef GAMEBRYO_NIFLIPCONTROLLER_H
#define GAMEBRYO_NIFLIPCONTROLLER_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatInterpController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"

class NiBlendInterpolator;

// Type location src: OR PDB.
// CLASS NiFlipController. Name src: EXE
class NiFlipController : public NiFloatInterpController
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetAffectedMap() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetIndex() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D21D0 XB1.2.1 0x82676DC0 PC1.2 0x0096CE90 PC1.1 0x0073E650 PC1.0 0x0073E800 XB1.0 ?.
    static NiObject* CreateObject();
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D20C0 XB1.2.1 0x82676B78 PC1.2 0x0096CD80 PC1.1 0x0073E560 PC1.0 0x0073E710 XB1.0 ?.
    NiFlipController();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D1B80 XB1.2.1 ? PC1.2 0x0096C840 PC1.1 0x0073E0D0 PC1.0 0x0073E280 XB1.0 ?.
    NiDeclareRTTI;
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D1AF0 XB1.2.1 ? PC1.2 0x0096C7B0 PC1.1 0x0073E040 PC1.0 0x0073E1F0 XB1.0 ?.
    virtual ~NiFlipController();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D2150 XB1.2.1 0x82677150 PC1.2 0x0096CE10 PC1.1 0x0073E5E0 PC1.0 0x0073E790 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D1CD0 XB1.2.1 0x82676E48 PC1.2 0x0096C990 PC1.1 0x0073E1E0 PC1.0 0x0073E390 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D1F60 XB1.2.1 0x82677058 PC1.2 0x0096CC20 PC1.1 0x0073E420 PC1.0 0x0073E5D0 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D1A90 XB1.2.1 0x82676878 PC1.2 0x0096C750 PC1.1 0x0073DFF0 PC1.0 0x0073E1A0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D2030 XB1.2.1 0x82676AC0 PC1.2 0x0096CCF0 PC1.1 0x0073E4E0 PC1.0 0x0073E690 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D18F0 XB1.2.1 0x82676748 PC1.2 0x0096C5E0 PC1.1 0x0073DE80 PC1.0 0x0073E030 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D1960 XB1.2.1 0x82676938 PC1.2 0x0096C620 PC1.1 0x0073DEE0 PC1.0 0x0073E090 XB1.0 ?.
    virtual void Update(NiTime fTime);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006D18C0 XB1.2.1 0x82676820 PC1.2 0x0096C5B0 PC1.1 0x0073DE50 PC1.0 0x0073E000 XB1.0 ?.
    virtual const char* GetCtlrID();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D1830 XB1.2.1 0x826767A8 PC1.2 0x0096C520 PC1.1 0x0073DDD0 PC1.0 0x0073DF80 XB1.0 ?.
    virtual NiBlendInterpolator* CreateBlendInterpolator(UInt16 usIndex = 0,
        bool bManagerControlled = false, bool bAccumulateAnimations = false,
        float fWeightThreshold = 0.0f, UInt8 ucArraySize = 2) const;
protected:
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D1B90 XB1.2.1 ? PC1.2 0x0096C850 PC1.1 F0x007771C0 PC1.0 F0x00777450 XB1.0 ?.
    virtual bool InterpTargetIsCorrectType(NiObjectNET* pkTarget) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D18A0 XB1.2.1 ? PC1.2 0x0096C590 PC1.1 0x0073DE30 PC1.0 0x0073DFE0 XB1.0 ?.
    virtual void GetTargetFloatValue(float& fValue);

public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D1BC0 XB1.2.1 0x82676C68 PC1.2 0x0096C880 PC1.1 0x0073E0E0 PC1.0 0x0073E290 XB1.0 ?.
    void AttachTexture(NiTexture* pkTexture, UInt32 uiIndex);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPointer<NiTexture> DetachTexture(UInt32 uiIndex);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTexture* GetTextureAt(UInt32 index) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTexture* GetTexture() const;

protected:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D1C80 XB1.2.1 0x82676D48 PC1.2 0x0096C940 PC1.1 0x0073E190 PC1.0 0x0073E340 XB1.0 ?.
    void CopyMembers(NiFlipController* dest, NiCloningProcess& cloning);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ResetCtlrID();

    NiTArray<NiPointer<NiTexture> > m_kTextures; // 40. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiIndex;                            // 50. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiAffectedMap;                      // 54. Name src: Gamebryo 1.2.2.6
    char* m_pcCtlrID;                            // 58. Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetTextureArraySize() const;
};

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFlipController.inl"

#endif
