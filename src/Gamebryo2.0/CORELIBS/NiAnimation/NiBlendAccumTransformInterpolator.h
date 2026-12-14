// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBlendAccumTransformInterpolator.h).
#ifndef GAMEBRYO_NIBLENDACCUMTRANSFORMINTERPOLATOR_H
#define GAMEBRYO_NIBLENDACCUMTRANSFORMINTERPOLATOR_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"

class NiInterpolator;

class NiStream;

class NiCloningProcess;

class NiObject;

class NiObjectNET;

// Type location src: OR PDB.
// CLASS NiBlendAccumTransformInterpolator. Name src: EXE
class NiBlendAccumTransformInterpolator : public NiBlendInterpolator
{
public:
#ifdef VIBLIVION
    static thread_local float ms_fMotionWeightOffset;
    static thread_local bool ms_bContinuousMotion;
#endif
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CE690 XB1.2.1 0x82674140 PC1.2 0x009693E0 PC1.1 0x007279C0 PC1.0 0x00727C10 XB1.0 ?.
    static NiObject* CreateObject();
    // Type location src: OR PDB.
    // CLASS AccumArrayItem. Name src: Gamebryo 1.2.2.6
    struct AccumArrayItem
    {
        // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
        // FUNCTION PC1.2.1 0x006C3730 XB1.2.1 ? PC1.2 0x0095E900 PC1.1 0x006FF100 PC1.0 0x006FF310 XB1.0 ?.
        AccumArrayItem();
        // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
        // FUNCTION PC1.2.1 0x006C3500 XB1.2.1 ? PC1.2 0x0095E750 PC1.1 0x006FEF00 PC1.0 0x006FF0B0 XB1.0 ?.
        void ClearValues();
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void LoadBinary(NiStream& kStream);
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SaveBinary(NiStream& kStream);
        float m_fLastTime;  // Name src: Gamebryo 1.2.2.6
        NiQuatTransform m_kLastValue;  // Name src: Gamebryo 1.2.2.6
        NiQuatTransform m_kDeltaValue;  // Name src: Gamebryo 1.2.2.6
        NiMatrix3 m_kRefFrame;  // Name src: Gamebryo 1.2.2.6
    };
protected:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CE4C0 XB1.2.1 0x82673B90 PC1.2 0x00969210 PC1.1 0x007277F0 PC1.0 0x00727A40 XB1.0 ?.
    NiBlendAccumTransformInterpolator();
public:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006C37D0 XB1.2.1 0x8266F588 PC1.2 0x0095E9A0 PC1.1 0x006FF1B0 PC1.0 0x006FF3C0 XB1.0 ?.
    NiBlendAccumTransformInterpolator(bool bManagerControlled,
        float fWeightThreshold, UInt8 ucArraySize);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006C38E0 XB1.2.1 ? PC1.2 0x0095EAB0 PC1.1 0x006FF2A0 PC1.0 0x006FF4B0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CF860 XB1.2.1 0x82675700 PC1.2 0x0096A5A0 PC1.1 0x00728AB0 PC1.0 0x00728D00 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CF560 XB1.2.1 0x826754F0 PC1.2 0x0096A2A0 PC1.1 0x00728810 PC1.0 0x00728A60 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CE700 XB1.2.1 0x82693570 PC1.2 F0x009857C0 PC1.1 F0x00723B00 PC1.0 0x0075E980 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CE710 XB1.2.1 0x82674188 PC1.2 0x00969450 PC1.1 0x00727A20 PC1.0 0x00727C70 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CE770 XB1.2.1 0x82674208 PC1.2 0x009694B0 PC1.1 0x00727A80 PC1.0 0x00727CD0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006CF8E0 XB1.2.1 0x82675750 PC1.2 0x0096A620 PC1.1 0x00728B20 PC1.0 0x00728D70 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+pkInterpolator&&).
    // FUNCTION PC1.2.1 F0x006CBCD0 XB1.2.1 ? PC1.2 F0x00966A20 PC1.1 F0x00723A20 PC1.0 F0x00723CA0 XB1.0 ?.
    virtual bool InterpolatorIsCorrectType(
        NiInterpolator* pkInterpolator) const;
public:
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006CE540 XB1.2.1 0x82673C40 PC1.2 0x00969290 PC1.1 0x00727880 PC1.0 0x00727AD0 XB1.0 ?.
    virtual UInt8 AddInterpInfo(NiInterpolator* pkInterpolator, float fWeight,
        char cPriority = 0, float fEaseSpinner = 1.0f);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006CE7A0 XB1.2.1 0x82674278 PC1.2 0x009694E0 PC1.1 0x00727AB0 PC1.0 0x00727D00 XB1.0 ?.
    virtual NiPointer<NiInterpolator> RemoveInterpInfo(UInt8 ucIndex);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CF780 XB1.2.1 0x826755D0 PC1.2 0x0096A4C0 PC1.1 0x007289D0 PC1.0 0x00728C20 XB1.0 ?.
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget,
        NiQuatTransform& kValue);
protected:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CED50 XB1.2.1 0x82674B30 PC1.2 0x00969A90 PC1.1 0x00728090 PC1.0 0x007282E0 XB1.0 ?.
    virtual bool ReallocateArrays();
public:
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006CE600 XB1.2.1 0x82673E08 PC1.2 0x00969350 PC1.1 0x00727940 PC1.0 0x00727B90 XB1.0 ?.
    virtual bool GetValue(NiQuatTransform& kValue) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EB530 XB1.2.1 ? PC1.2 F0x008E6390 PC1.1 F0x00786710 PC1.0 F0x0075E970 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    virtual ~NiBlendAccumTransformInterpolator();

protected:
    NiQuatTransform m_kAccumulatedTransformValue; // 30. Name src: Gamebryo 1.2.2.6
    AccumArrayItem* m_pkAccumArray;                // 50. Name src: Gamebryo 1.2.2.6
    bool m_bReset;                                 // 54. Name src: Gamebryo 1.2.2.6

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CF490 XB1.2.1 0x82675408 PC1.2 0x0096A1D0 PC1.1 0x00728780 PC1.0 0x007289D0 XB1.0 ?.
    void CopyMembers(NiBlendAccumTransformInterpolator* destination,
        NiCloningProcess& cloning);

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CF630 XB1.2.1 0x826743E0 PC1.2 0x0096A370 PC1.1 0x007288A0 PC1.0 0x00728AF0 XB1.0 ?.
    bool StoreSingleValue(float fTime, NiObjectNET* pkInterpTarget,
        NiQuatTransform& kValue);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006CE840 XB1.2.1 0x826745C0 PC1.2 0x00969580 PC1.1 0x00727BC0 PC1.0 0x00727E10 XB1.0 ?.
    bool BlendValues(float fTime, NiObjectNET* pkInterpTarget,
        NiQuatTransform& kValue);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (-NIVERIFY; -NIVERIFY; -NIVERIFY).
    // FUNCTION PC1.2.1 0x006CEE20 XB1.2.1 0x82673EC8 PC1.2 0x00969B60 PC1.1 0x00728140 PC1.0 0x00728390 XB1.0 ?.
    void CalculateSingleValue(float fTime, NiObjectNET* pkInterpTarget);
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006CEF80 XB1.2.1 0x82674C08 PC1.2 0x00969CC0 PC1.1 0x007282A0 PC1.0 0x007284F0 XB1.0 ?.
    void CalculateValue(UInt8 ucIndex, float fTime, NiObjectNET* pkInterpTarget);

public:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00471640 XB1.2.1 0x821A2530 PC1.2 0x00471550 PC1.1 0x0046A4B0 PC1.0 0x0046A540 XB1.0 ?.
    void ClearAccumulatedTransform();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAccumulatedTransform(const NiQuatTransform& kTransform);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsTransformValueSupported() const;
};

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendAccumTransformInterpolator.inl"

#endif
