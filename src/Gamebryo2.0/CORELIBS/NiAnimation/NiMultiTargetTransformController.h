// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiMultiTargetTransformController.h).
#ifndef GAMEBRYO_NIMULTITARGETTRANSFORMCONTROLLER_H
#define GAMEBRYO_NIMULTITARGETTRANSFORMCONTROLLER_H

#include <assert.h>
#include "BSShared/BSAssert.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendTransformInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"

class NiBlendInterpolator;

class NiAVObject;

class NiObject;

class NiBlendTransformInterpolator;

class NiInterpolator;

class NiStream;

class NiCloningProcess;

// Type location src: OR PDB.
// CLASS NiMultiTargetTransformController. Name src: EXE
class NiMultiTargetTransformController : public NiInterpController
{
    friend class NiTreeCtrl;
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiMultiTargetTransformController()
        : m_pkBlendInterps(0), m_ppkTargets(0), m_usNumInterps(0) {}
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006C5EE0 XB1.2.1 ? PC1.2 0x00960C80 PC1.1 0x00711680 PC1.0 0x007118D0 XB1.0 ?.
    explicit NiMultiTargetTransformController(UInt16 usCount);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006C5F50 XB1.2.1 0x82667770 PC1.2 0x00960CF0 PC1.1 0x007116E0 PC1.0 0x00711930 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D02E0 XB1.2.1 0x82676290 PC1.2 0x0096B020 PC1.1 0x00729AC0 PC1.0 0x00729D00 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D0370 XB1.2.1 0x82676378 PC1.2 0x0096B0B0 PC1.1 0x00729B40 PC1.0 0x00729D80 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006CE1C0 XB1.2.1 0x82675880 PC1.2 0x0096AB90 PC1.1 F0x00727490 PC1.0 F0x007276E0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CFE60 XB1.2.1 0x82675888 PC1.2 0x0096ABA0 PC1.1 0x00729680 PC1.0 0x007298F0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D03E0 XB1.2.1 0x82676408 PC1.2 0x0096B120 PC1.1 0x00729BB0 PC1.0 0x00729DF0 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CFE70 XB1.2.1 0x82675890 PC1.2 0x0096ABB0 PC1.1 0x00729690 PC1.0 0x00729900 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006D0450 XB1.2.1 0x82676498 PC1.2 0x0096B190 PC1.1 0x00729C10 PC1.0 0x00729E50 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006D01D0 XB1.2.1 0x82676088 PC1.2 0x0096AF10 PC1.1 0x007299D0 PC1.0 0x00729C10 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006CF9D0 XB1.2.1 0x826759E8 PC1.2 0x0096A710 PC1.1 0x00729240 PC1.0 0x007294A0 XB1.0 ?.
    virtual void Update(NiTime fTime);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CFB50 XB1.2.1 0x826757C0 PC1.2 0x0096A890 PC1.1 0x007293B0 PC1.0 0x00729610 XB1.0 ?.
    virtual UInt16 GetInterpolatorCount() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetForceScale() { return (UInt8)(m_uFlags >> 6) & 1; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetForceScale(bool abForce) { SetBit(abForce, 0x40); }
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CFB60 XB1.2.1 0x82675BF0 PC1.2 0x0096A8A0 PC1.1 0x007293C0 PC1.0 0x00729620 XB1.0 ?.
    virtual const char* GetInterpolatorID(UInt16 usIndex = 0);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CFB80 XB1.2.1 0x82675C08 PC1.2 0x0096A8C0 PC1.1 0x007293E0 PC1.0 0x00729640 XB1.0 ?.
    virtual UInt16 GetInterpolatorIndex(const char* pcID) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CFC00 XB1.2.1 0x826757C8 PC1.2 0x0096A940 PC1.1 0x00729460 PC1.0 0x007296C0 XB1.0 ?.
    virtual NiInterpolator* GetInterpolator(UInt16 usIndex = 0) const;
    // Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void SetInterpolator(NiInterpolator* pkInterpolator,
        UInt16 usIndex = 0);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006CFC20 XB1.2.1 0x82675C98 PC1.2 0x0096A960 PC1.1 0x00729480 PC1.0 0x007296E0 XB1.0 ?.
    virtual void ResetTimeExtrema();
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006CFD00 XB1.2.1 0x82675F48 PC1.2 0x0096AA40 PC1.1 0x00729550 PC1.0 0x007297B0 XB1.0 ?.
    virtual NiInterpolator* CreatePoseInterpolator(UInt16 usIndex = 0);
    // Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void SynchronizePoseInterpolator(NiInterpolator* pkMultiTransform,
        UInt16 usIndex = 0);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CFDE0 XB1.2.1 ? PC1.2 0x0096AB20 PC1.1 0x00729620 PC1.0 0x00729880 XB1.0 ?.
    virtual NiBlendInterpolator* CreateBlendInterpolator(UInt16 usIndex = 0,
        bool bManagerControlled = false, bool bAccumulateAnimations = false,
        float fWeightThreshold = 0.0f, UInt8 ucArraySize = 2) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CFE00 XB1.2.1 0x826757E8 PC1.2 0x0096AB40 PC1.1 0x00729640 PC1.0 0x007298A0 XB1.0 ?.
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);
protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CFE50 XB1.2.1 0x8266F240 PC1.2 F0x0095E890 PC1.1 F0x006FF030 PC1.0 0x007298E0 XB1.0 ?.
    virtual bool InterpolatorIsCorrectType(NiInterpolator* pkInterpolator,
        UInt16 usIndex) const;
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x008B8350 XB1.2.1 ? PC1.2 F0x0097C950 PC1.1 F0x00729940 PC1.0 F0x007796E0 XB1.0 ?.
    virtual bool TargetIsRequiredType() const;
    // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006CFB50 XB1.2.1 ? PC1.2 F0x0096A890 PC1.1 F0x007293B0 PC1.0 F0x00729610 XB1.0 ?.
    UInt16 GetArrayCount();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0047C710 XB1.2.1 ? PC1.2 0x0047C550 PC1.1 0x004754C0 PC1.0 0x00475550 XB1.0 ?.
    UInt16 GetInterpolatorTargetIndex(
        NiAVObject* target)
    {
        for (UInt16 i = 0; i < m_usNumInterps; ++i)
            if (m_ppkTargets[i] == target)
                return i;
        return INVALID_INDEX;
    }
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006C5F80 XB1.2.1 ? PC1.2 0x00960D20 PC1.1 0x00711710 PC1.0 0x00711960 XB1.0 ?.
    UInt16 AddInterpolatorTarget(NiAVObject* pkTarget);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetInterpolatorTarget(UInt16 index,
        NiAVObject* target)
    {
        m_ppkTargets[index] = target;
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 0x004765E0 XB1.0 ?.
    NiBlendTransformInterpolator* GetBlendInterpolator(UInt16 index)
    {
        BS_ASSERT_LINE(index < m_usNumInterps, "c:\\projects\\tes4\\gamebryo2.0\\sdk\\win32\\include\\NiMultiTargetTransformController.inl", 35);
        return &m_pkBlendInterps[index];
    }
    // Locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006CF940 XB1.2.1 0x82675968 PC1.2 0x0096A680 PC1.1 0x007291C0 PC1.0 0x00729420 XB1.0 ?.
    virtual ~NiMultiTargetTransformController();

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D0260 XB1.2.1 0x82676300 PC1.2 0x0096AFA0 PC1.1 0x00729A50 PC1.0 0x00729C90 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D0010 XB1.2.1 0x82675D90 PC1.2 0x0096AD50 PC1.1 0x00729810 PC1.0 0x00729A80 XB1.0 ?.
    void AllocateStorage(UInt16 usCount);
public:
    // Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006CFF00 XB1.2.1 0x82676148 PC1.2 0x0096AC40 PC1.1 0x00729720 PC1.0 0x00729990 XB1.0 ?.
    void ClearInterpolators();
protected:
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D0170 XB1.2.1 0x82676010 PC1.2 0x0096AEB0 PC1.1 0x00729970 PC1.0 0x00729BB0 XB1.0 ?.
    void CopyMembers(NiMultiTargetTransformController* dest,
        NiCloningProcess& cloning);

    NiBlendTransformInterpolator* m_pkBlendInterps; // 3C. Name src: Gamebryo 1.2.2.6
    NiAVObject** m_ppkTargets;                    // 40. Name src: Gamebryo 1.2.2.6
    UInt16 m_usNumInterps;             // 44. Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiAVObject* GetInterpolatorTarget(unsigned short usIndex);
public:
    enum
    {
        FORCESCALE = 64,
    };
};

typedef NiPointer<NiMultiTargetTransformController> NiMultiTargetTransformControllerPtr;

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiAVObject* NiMultiTargetTransformController::GetInterpolatorTarget(
    unsigned short usIndex)
{
    assert(usIndex < m_usNumInterps);
    return m_ppkTargets[usIndex];
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C5F80 XB1.2.1 ? PC1.2 0x00960D20 PC1.1 0x00711710 PC1.0 0x00711960 XB1.0 ?.
inline UInt16 NiMultiTargetTransformController::AddInterpolatorTarget(NiAVObject* pkTarget)
{
    unsigned short usIndex;
    for (usIndex = 0; usIndex < m_usNumInterps; usIndex++)
    {
        if (m_ppkTargets[usIndex] == NULL)
        {
            m_ppkTargets[usIndex] = pkTarget;
            return usIndex;
        }
    }

    return INVALID_INDEX;
}

// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006CFB50 XB1.2.1 ? PC1.2 F0x0096A890 PC1.1 F0x007293B0 PC1.0 F0x00729610 XB1.0 ?.
inline UInt16 NiMultiTargetTransformController::GetArrayCount()
{
    return m_usNumInterps;
}

#endif
