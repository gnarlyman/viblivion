// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h).
#ifndef GAMEBRYO_NITIMECONTROLLER_H
#define GAMEBRYO_NITIMECONTROLLER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"

class NiObjectNET;

// The inherited reference-counted prefix and streaming declarations are known.
// Controller fields and the remaining virtual slots are not reconstructed yet.
// Type location src: OR PDB.
// CLASS NiTimeController. Name src: EXE
class NiTimeController : public NiObject
{
    friend class TESObjectREFR;
    friend class TESWater;
    friend class Animation;
    friend class NiPSysUpdateCtlr;
protected:
    // GLOBAL PC1.2.1 0x00B3FCA0 XB1.2.1 ? PC1.2 0x00BA4BA0 PC1.1 0x00B6267C PC1.0 0x00B48A14 XB1.0 ?. Name src: OR PDB
    static NiFastCriticalSection ms_kCachedValuesLock;
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetStartTime() const { return m_fStartTime; }
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00715990 XB1.2.1 0x826088D8 PC1.2 0x008E0F90 PC1.1 0x00724E50 PC1.0 0x007250B0 XB1.0 ?.
    NiTimeController();
    // Donor animation core types.  These are non-ABI declarations retained
    // verbatim from NiTimeController so derived controller code can recover
    // the original semantic names without changing Oblivion's virtual order.
    // Type location src: OR PDB.
    enum AnimType
    {
        APP_TIME,
        APP_INIT
    };

    // Type location src: OR PDB.
    enum CycleType
    {
        LOOP,
        REVERSE,
        CLAMP,
        MAX_CYCLE_TYPES
    };

    // Donor-compatible accessors.  These are intentionally nonvirtual so the
    // Oblivion vtable remains unchanged while the original flag semantics are
    // available to adapted controller bodies.
    // flags (Gamebryo NiTimeController.h; Oblivion's NiDeclareFlags(unsigned short))
    enum
    {
        ANIMTYPE_MASK      = 0x0001,
        ANIMTYPE_POS       = 0,
        CYCLETYPE_MASK     = 0x0006,
        CYCLETYPE_POS      = 1,
        ACTIVE_MASK        = 0x0008,
        DIRECTION_MASK     = 0x0010,
        MANAGERCONTROLLED_MASK = 0x0020
    };
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetField(UInt16 uVal, UInt16 uMask, UInt16 uPos)
    { m_uFlags = (m_uFlags & ~uMask) | (uVal << uPos); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetField(UInt16 uMask, UInt16 uPos) const
    { return (m_uFlags & uMask) >> uPos; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBit(bool bVal, UInt16 uMask)
    {
        if (bVal)
            m_uFlags |= uMask;
        else
            m_uFlags &= ~uMask;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetBit(UInt16 uMask) const { return (m_uFlags & uMask) != 0; }

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAnimType(AnimType eType)
    {
        SetField(eType, ANIMTYPE_MASK, ANIMTYPE_POS);
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    AnimType GetAnimType() const
    {
        return (AnimType)GetField(ANIMTYPE_MASK, ANIMTYPE_POS);
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCycleType(CycleType eType)
    {
        SetField(eType, CYCLETYPE_MASK, CYCLETYPE_POS);
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    CycleType GetCycleType() const
    {
        return (CycleType)GetField(CYCLETYPE_MASK, CYCLETYPE_POS);
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPlayBackwards(bool bPlayBackwards)
    {
        SetBit(bPlayBackwards, DIRECTION_MASK);
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetPlayBackwards() const { return GetBit(DIRECTION_MASK); }
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetManagerControlledBit(bool bManagerControlled)
    {
        SetBit(bManagerControlled, MANAGERCONTROLLED_MASK);
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetManagerControlledBit() const
    {
        return GetBit(MANAGERCONTROLLED_MASK);
    }
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetActive(bool bActive) { SetBit(bActive, ACTIVE_MASK); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetActive() const { return GetBit(ACTIVE_MASK); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFrequency(float frequency) { m_fFrequency = frequency; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetFrequency() const { return m_fFrequency; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPhase(float phase) { m_fPhase = phase; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetPhase() const { return m_fPhase; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBeginKeyTime(float begin) { m_fLoKeyTime = begin; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetBeginKeyTime() const { return m_fLoKeyTime; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetEndKeyTime(float end) { m_fHiKeyTime = end; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetEndKeyTime() const { return m_fHiKeyTime; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiObjectNET* GetTarget() const { return m_pTarget; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetLastTime() const { return m_fLastTime; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetLastScaledTime() const { return m_fScaledTime; }
    // Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00715B20 XB1.2.1 0x82608338 PC1.2 0x008E1120 PC1.1 0x00724FD0 PC1.0 0x00725230 XB1.0 ?.
    UInt32 ItemsInList() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTimeController* GetNext() const { return m_spNext; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00715A60 XB1.2.1 0x826089A0 PC1.2 0x008E1060 PC1.1 0x00724F20 PC1.0 0x00725180 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00715F40 XB1.2.1 0x82608E30 PC1.2 0x008E1540 PC1.1 0x007253C0 PC1.0 0x00725620 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiGeometry::IsKindOf; +&; +::ms_RTTI).
    // FUNCTION PC1.2.1 0x00715E70 XB1.2.1 0x82608D88 PC1.2 0x008E1470 PC1.1 0x007252F0 PC1.0 0x00725550 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00715F10 XB1.2.1 0x82608750 PC1.2 0x008E1510 PC1.1 0x00725390 PC1.0 0x007255F0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00716050 XB1.2.1 0x82608F90 PC1.2 0x008E1650 PC1.1 0x007254D0 PC1.0 0x00725730 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00715820 XB1.2.1 0x82608268 PC1.2 0x008E0E20 PC1.1 0x00724CF0 PC1.0 0x00724F50 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: OR PDB. Body src: Gamebryo 1.2.2.6 (m_RTTI -> ms_RTTI).
    // FUNCTION PC1.2.1 0x00716140 XB1.2.1 0x826090D8 PC1.2 0x008E1740 PC1.1 0x007255B0 PC1.0 0x00725810 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00715E40 XB1.2.1 0x826086F8 PC1.2 0x008E1440 PC1.1 0x007252D0 PC1.0 0x00725530 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00715540 XB1.2.1 0x82608360 PC1.2 0x008E0B40 PC1.1 0x00724A20 PC1.0 0x00724C80 XB1.0 ?.
    virtual void Start(float fTime = -3.402823466e+38F);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00715570 XB1.2.1 0x82608390 PC1.2 0x008E0B70 PC1.1 0x00724A50 PC1.0 0x00724CB0 XB1.0 ?.
    virtual void Stop();
    virtual void Update(float fTime) = 0;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiGeometry::IsKindOf; +&; +::ms_RTTI).
    // FUNCTION PC1.2.1 0x00715CE0 XB1.2.1 0x82608C70 PC1.2 0x008E12E0 PC1.1 0x00725150 PC1.0 0x007253B0 XB1.0 ?.
    virtual void SetTarget(NiObjectNET* pkTarget);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool IsTransformController(void) const { return false; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool IsVertexController(void) const { return false; }
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007155A0 XB1.2.1 0x826083C8 PC1.2 0x008E0BA0 PC1.1 0x00724A80 PC1.0 0x00724CE0 XB1.0 ?.
    virtual float ComputeScaledTime(float fTime);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void OnPreDisplay();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsStreamable(void) const { return true; }
protected:
    virtual bool TargetIsRequiredType() const = 0;
public:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00715A70 XB1.2.1 0x826089B0 PC1.2 0x008E1070 PC1.1 0x00724F30 PC1.0 0x00725190 XB1.0 ?.
    virtual ~NiTimeController();
    // Starts the controllers of a scene graph at their begin time (single-argument overload).
    // Name & args & locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00715B40 XB1.2.1 0x82608A58 PC1.2 0x008E1140 PC1.1 0x00724FE0 PC1.0 0x00725240 XB1.0 ?.
    static void StartAnimations(NiObjectNET* pkRoot);
    // Name & args & locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00715C10 XB1.2.1 0x82608B60 PC1.2 0x008E1210 PC1.1 0x00725090 PC1.0 0x007252F0 XB1.0 ?.
    static void StartAnimations(NiObjectNET* pkRoot, float fTime);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006C61E0 XB1.2.1 ? PC1.2 0x008F4330 PC1.1 0x00747E30 PC1.0 0x006F1D80 XB1.0 ?.
    inline void SetNext(NiTimeController* pkNext)
    {
        m_spNext = pkNext;
    }
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006C36B0 XB1.2.1 0x826494B0 PC1.2 0x00914EE0 PC1.1 0x006FF090 PC1.0 0x006FF2A0 XB1.0 ?.
    bool DontDoUpdate(float fTime);
    // Not in the exe. Moves the app-time bases (start and last update time) by afDelta, so that the controller
    // keeps its phase when the clock that drives it is moved by afDelta (TES::LoadGame rebasing fCellAppTime).
    void ShiftTimeBase(float afDelta)
    {
        if (m_fStartTime != -3.402823466e+38F)
            m_fStartTime += afDelta;
        if (m_fLastTime != -3.402823466e+38F)
            m_fLastTime += afDelta;
    }

    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007158A0 XB1.2.1 0x826087C0 PC1.2 0x008E0EA0 PC1.1 0x00724D70 PC1.0 0x00724FD0 XB1.0 ?.
    static char* GetViewerString(const char* pcPrefix, AnimType eType);
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00715910 XB1.2.1 0x82608840 PC1.2 0x008E0F10 PC1.1 0x00724DD0 PC1.0 0x00725030 XB1.0 ?.
    static char* GetViewerString(const char* pcPrefix, CycleType eType);

protected:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00715D80 XB1.2.1 0x826085F0 PC1.2 0x008E1380 PC1.1 0x007251F0 PC1.0 0x00725450 XB1.0 ?.
    void CopyMembers(NiTimeController* dest, NiCloningProcess& cloning);

    UInt16 m_uFlags;                    // 08. Name src: OR PDB
    // ABI: offsets retained only where independently compatible with Oblivion.
    float m_fFrequency;                  // 0C. Name src: Gamebryo 1.2.2.6
    float m_fPhase;                      // 10. Name src: Gamebryo 1.2.2.6
    float m_fLoKeyTime;                  // 14. Name src: Gamebryo 1.2.2.6
    float m_fHiKeyTime;                  // 18. Name src: Gamebryo 1.2.2.6
    float m_fStartTime;                  // 1C. Name src: Gamebryo 1.2.2.6
    float m_fLastTime;                   // 20. Name src: Gamebryo 1.2.2.6
    float m_fWeightedLastTime;           // 24. Name src: Gamebryo 1.2.2.6
    float m_fScaledTime;                 // 28. Name src: Gamebryo 1.2.2.6
    bool m_bComputeScaledTime;           // 2C. Name src: Gamebryo 1.2.2.6
    NiObjectNET* m_pTarget;             // 30. Name src: Gamebryo 1.2.2.6
    NiPointer<NiTimeController> m_spNext; // 34. Name src: Gamebryo 1.2.2.6
    bool m_bForceUpdate;                 // 38. Name src: Gamebryo 1.2.2.6
public:
    enum
    {
        MAX_POS = 5,
    };

    // Name src: OR PDB. Args src: FNV PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void OnPreDisplayIterate(NiTimeController* pkController);
};

// Name src: OR PDB. Args src: FNV PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTimeController::OnPreDisplayIterate(
    NiTimeController* pkController)
{
    while (pkController != NULL)
    {
        pkController->OnPreDisplay();
        pkController = pkController->m_spNext;
    }
}

#endif
