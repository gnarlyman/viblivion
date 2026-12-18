// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitterCtlr.h).
#ifndef GAMEBRYO_NIPSYSEMITTERCTLR_H
#define GAMEBRYO_NIPSYSEMITTERCTLR_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"

#ifndef GENERATED_SKELETONS_H
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifierCtlr.h"
#endif

class NiBoolInterpolator;
class NiFloatInterpolator;

// Type location src: OR PDB.
// CLASS NiPSysEmitterCtlr. Name src: EXE
class NiPSysEmitterCtlr : public NiPSysModifierCtlr
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074FDE0 XB1.2.1 0x82649268 PC1.2 0x00915400 PC1.1 0x00765110 PC1.0 0x00765200 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82648FA8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    NiPSysEmitterCtlr() throw();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0074FB10 XB1.2.1 ? PC1.2 0x00915130 PC1.1 0x00764DF0 PC1.0 0x00764EE0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007501F0 XB1.2.1 0x82649AA8 PC1.2 0x00915810 PC1.1 0x007654E0 PC1.0 0x007655D0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074FDB0 XB1.2.1 0x82649210 PC1.2 0x009153D0 PC1.1 0x007650F0 PC1.0 0x007651E0 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074F980 XB1.2.1 0x826492B0 PC1.2 0x00914E50 PC1.1 0x00764BE0 PC1.0 0x00764D20 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0074FE30 XB1.2.1 0x82649AF8 PC1.2 0x00915450 PC1.1 0x00765160 PC1.0 0x00765250 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074FF60 XB1.2.1 0x826492F8 PC1.2 0x00915580 PC1.1 0x007652D0 PC1.0 0x007653C0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074FF90 XB1.2.1 0x82649368 PC1.2 0x009155B0 PC1.1 0x00765300 PC1.0 0x007653F0 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074FFB0 XB1.2.1 0x826493B8 PC1.2 0x009155D0 PC1.1 0x00765320 PC1.0 0x00765410 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00750AE0 XB1.2.1 0x8264A6C8 PC1.2 0x00916100 PC1.1 0x00765CA0 PC1.0 0x00765D90 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00750260 XB1.2.1 0x82649CD8 PC1.2 0x00915880 PC1.1 0x00765550 PC1.0 0x00765640 XB1.0 ?.
    virtual void Update(NiTime fTime);

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074F820 XB1.2.1 ? PC1.2 0x00914D00 PC1.1 0x00764A90 PC1.0 0x00764BD0 XB1.0 ?.
    virtual void Stop();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074F830 XB1.2.1 ? PC1.2 F0x00977110 PC1.1 F0x0077ADB0 PC1.0 F0x0077AF90 XB1.0 ?.
    virtual UInt16 GetInterpolatorCount() const;
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0074F840 XB1.2.1 ? PC1.2 0x00914D10 PC1.1 0x00764AA0 PC1.0 0x00764BE0 XB1.0 ?.
    virtual const char* GetInterpolatorID(UInt16 usIndex = 0);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0074F870 XB1.2.1 0x82648B58 PC1.2 0x00914D40 PC1.1 0x00764AD0 PC1.0 0x00764C10 XB1.0 ?.
    virtual UInt16 GetInterpolatorIndex(const char* pcID) const;
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0074FCF0 XB1.2.1 ? PC1.2 0x00915310 PC1.1 0x00764FB0 PC1.0 0x007650A0 XB1.0 ?.
    virtual NiInterpolator* GetInterpolator(UInt16 usIndex = 0) const;
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0074FD20 XB1.2.1 ? PC1.2 0x00915340 PC1.1 0x00764FE0 PC1.0 0x007650D0 XB1.0 ?.
    virtual void SetInterpolator(NiInterpolator* pkInterpolator,
        UInt16 usIndex = 0);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074FC20 XB1.2.1 0x82649010 PC1.2 0x00915240 PC1.1 0x00764F10 PC1.0 0x00765000 XB1.0 ?.
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0074FC70 XB1.2.1 0x82649078 PC1.2 0x00915290 PC1.1 0x00764F40 PC1.0 0x00765030 XB1.0 ?.
    virtual void ResetTimeExtrema();
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0074F8C0 XB1.2.1 0x82648BE8 PC1.2 0x00914D90 PC1.1 0x00764B20 PC1.0 0x00764C60 XB1.0 ?.
    virtual NiInterpolator* CreatePoseInterpolator(UInt16 usIndex = 0);
    // Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void SynchronizePoseInterpolator(NiInterpolator* pkInterp,
        UInt16 usIndex = 0);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0074F910 XB1.2.1 0x82648C70 PC1.2 0x00914DE0 PC1.1 0x00764B70 PC1.0 0x00764CB0 XB1.0 ?.
    virtual NiBlendInterpolator* CreateBlendInterpolator(UInt16 usIndex = 0,
        bool bManagerControlled = false, bool bAccumulateAnimations = false,
        float fWeightThreshold = 0.0f, UInt8 ucArraySize = 2) const;
protected:
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0074FB80 XB1.2.1 0x826499A8 PC1.2 0x009151A0 PC1.1 0x00764E60 PC1.0 0x00764F50 XB1.0 ?.
    virtual bool InterpolatorIsCorrectType(NiInterpolator* pkInterp,
        UInt16 usIndex) const;
    // Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiPSysEmitter::IsKindOf; +&; +::ms_RTTI).
    // FUNCTION PC1.2.1 0x0074FB20 XB1.2.1 0x82649920 PC1.2 0x00915140 PC1.1 0x00764E00 PC1.0 0x00764EF0 XB1.0 ?.
    virtual bool TargetIsRequiredType() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void SetTargetData();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (-{; -}; -assert(pkModifier);).
    // FUNCTION PC1.2.1 F0x00758250 XB1.2.1 ? PC1.2 F0x0091C0C0 PC1.1 F0x007AB930 PC1.0 F0x007ABAE0 XB1.0 ?.
    virtual bool InterpTargetIsCorrectType(NiObjectNET* target) const;

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x00750040 XB1.2.1 0x826497E8 PC1.2 0x00915660 PC1.1 0x00765390 PC1.0 0x00765480 XB1.0 ?.
    void EmitParticles(NiTime fTime, float fCurTime, float fLastTime,
        float fEmitStart, float fEmitStop, float fBirthRate);
public:
    // Name & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0074FA90 XB1.2.1 0x826496B8 PC1.2 0x009150B0 PC1.1 0x00764D70 PC1.0 0x00764E60 XB1.0 ?.
    NiBoolInterpolator* GetEmitterActiveInterpolator() const;
    // Name & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0053D850 XB1.2.1 0x82293B98 PC1.2 0x0053D8C0 PC1.1 0x00531F20 PC1.0 0x005324D0 XB1.0 ?.
    NiFloatInterpolator* GetBirthRateInterpolator() const;

protected:
    NiPointer<NiInterpolator> m_spEmitterActiveInterpolator; // 48. Name src: Gamebryo 1.2.2.6
    NiInterpolator* m_pkLastBirthRateInterpolator;           // 4C. Name src: Gamebryo 1.2.2.6
    float m_fLastScaledTime;                                 // 50. Name src: Gamebryo 1.2.2.6
    bool m_bLastActive;                                      // 54. Name src: Gamebryo 1.2.2.6
#ifdef GENERATED_SKELETONS_H
    float* m_pkParticleAges;                                 // 58. Name src: inferred
    UInt32 m_uiParticleAgeCapacity;                          // 5C. Name src: inferred
    UInt32 m_uiParticleAgeCount;                             // 60. Name src: inferred
#else
    NiTSet<float> m_kParticleAges;                           // 58. Name src: Gamebryo 1.2.2.6
#endif

    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0074FD50 XB1.2.1 0x82649168 PC1.2 0x00915370 PC1.1 0x00765050 PC1.0 0x00765140 XB1.0 ?.
    void CopyMembers(NiPSysEmitterCtlr* dest,
        NiCloningProcess& cloning);
    static const char* ms_pcBirthRate;
    static const char* ms_pcEmitterActive;

public:
    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBirthRateInterpolator(NiFloatInterpolator* pkInterpolator);

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetEmitterActiveInterpolator(NiBoolInterpolator* pkInterpolator);
};

#endif
