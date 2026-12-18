// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiPathController.h).
#ifndef GAMEBRYO_NIPATHCONTROLLER_H
#define GAMEBRYO_NIPATHCONTROLLER_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPosData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFlags.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"

class NiPosData;
class NiFloatData;
class NiMatrix3;
class NiPoint3;

// Type location src: OR PDB.
// CLASS NiPathController. Name src: EXE
class NiPathController : public NiTimeController
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt16 GetFollowAxis() const { return m_sFollowAxis; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetMaxBankAngle() const { return m_fMaxBankAngle; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiFloatData* GetPctData() { return m_spPctData; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetSmoothing() const { return m_fSmoothing; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFollowAxis(SInt16 v) { m_sFollowAxis = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMaxBankAngle(float v) { m_fMaxBankAngle = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSmoothing(float v) { m_fSmoothing = v; }
    // Type location src: OR PDB.
    enum BankDir { NEGATIVE = -1, POSITIVE = 1 };

protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPathController(NiPosData* pkPathData = 0, NiFloatData* pkPctData = 0);
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DDDC0 XB1.2.1 ? PC1.2 0x0097A3A0 PC1.1 0x0077DBF0 PC1.0 0x0077DDD0 XB1.0 ?.
    static NiObject* CreateObject();

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006DC8D0 XB1.2.1 0x82684A60 PC1.2 0x00978EB0 PC1.1 0x0077C8E0 PC1.0 0x0077CAC0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DDEC0 XB1.2.1 0x826861A0 PC1.2 0x0097A4A0 PC1.1 0x0077DCE0 PC1.0 0x0077DEC0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006DD880 XB1.2.1 0x82685948 PC1.2 0x00979E60 PC1.1 0x0077D680 PC1.0 0x0077D860 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DD230 XB1.2.1 0x826848D8 PC1.2 0x00979810 PC1.1 0x0077D0B0 PC1.0 0x0077D290 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DDA70 XB1.2.1 0x82685B30 PC1.2 0x0097A050 PC1.1 0x0077D860 PC1.0 0x0077DA40 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DD270 XB1.2.1 0x82685248 PC1.2 0x00979850 PC1.1 0x0077D0F0 PC1.0 0x0077D2D0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DD1F0 XB1.2.1 0x82684860 PC1.2 0x009797D0 PC1.1 0x0077D080 PC1.0 0x0077D260 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006DDE70 XB1.2.1 0x82685C40 PC1.2 0x0097A450 PC1.1 0x0077DC90 PC1.0 0x0077DE70 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DC7D0 XB1.2.1 0x82684968 PC1.2 0x00978DB0 PC1.1 0x0077C7F0 PC1.0 0x0077C9D0 XB1.0 ?.
    virtual ~NiPathController();

protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetCVDataNeedsUpdate() const { return GetBit(0x0001); }
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetCurveTypeOpen() const { return GetBit(0x0002); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetAllowFlip() const { return GetBit(0x0004); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetBank() const { return GetBit(0x0008); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetConstVelocity() const { return GetBit(0x0010); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetFollow() const { return GetBit(0x0020); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetFlip() const { return GetBit(0x0040); }
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCVDataNeedsUpdate(bool value)
    { SetBit(value, 0x0001); }
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCurveTypeOpen(bool value)
    { SetBit(value, 0x0002); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAllowFlip(bool value)
    { SetBit(value, 0x0004); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBank(bool value)
    { SetBit(value, 0x0008); }
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82685CB8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    inline void SetConstVelocity(bool bConstVelocity)
    {
        SetBit(bConstVelocity, 0x0010);
        if (bConstVelocity)
            SetConstantVelocityData();
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFollow(bool value)
    { SetBit(value, 0x0020); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFlip(bool value)
    { SetBit(value, 0x0040); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBankDir(BankDir value) { m_eBankDir = value; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007875C0 XB1.2.1 ? PC1.2 0x00928920 PC1.1 0x009380C0 PC1.0 0x00937F50 XB1.0 ?.
    BankDir GetBankDir() const { return m_eBankDir; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DC720 XB1.2.1 ? PC1.2 0x00978D00 PC1.1 - PC1.0 - XB1.0 ?.
    void SetPathData(NiPosData* pkPathData);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0071B140 XB1.2.1 ? PC1.2 0x008E6B30 PC1.1 0x00738E30 PC1.0 0x00738FE0 XB1.0 ?.
    void SetPctData(NiFloatData* pkPctData);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006DC770 XB1.2.1 ? PC1.2 0x00978D50 PC1.1 0x0077C790 PC1.0 0x0077C970 XB1.0 ?.
    void GetPathData(NiPosKey*& pkKeys, unsigned int& uiNumKeys, NiPosKey::KeyType& eType,
        unsigned char& ucSize) const
    {
        if (m_spPathData)
            pkKeys = m_spPathData->GetAnim(uiNumKeys, eType, ucSize);
        else
        {
            uiNumKeys = 0;
            eType = NiPosKey::NOINTERP;
            pkKeys = 0;
            ucSize = 0;
        }
    }
protected:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DD0F0 XB1.2.1 ? PC1.2 0x009796D0 PC1.1 - PC1.0 - XB1.0 ?.
    float PathSpeed(SInt32 iI0, SInt32 iI1, float fTime) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DD180 XB1.2.1 0x82685160 PC1.2 0x00979760 PC1.1 0x0077CFC0 PC1.0 0x0077D1A0 XB1.0 ?.
    float PathLength(SInt32 iI0, SInt32 iI1, float fTime) const;
public:
    // Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x006DD490 XB1.2.1 0x826854B0 PC1.2 0x00979A70 PC1.1 0x0077D280 PC1.0 0x0077D460 XB1.0 ?.
    float GetTotalPathLength() const;
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetConstantVelocityData();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DC8E0 XB1.2.1 0x82684A70 PC1.2 0x00978EC0 PC1.1 0x0077C8F0 PC1.0 0x0077CAD0 XB1.0 ?.
    NiPoint3 GenPathInterp(SInt32 iI1, SInt32 iI2, float fNormTime);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DD540 XB1.2.1 0x82685598 PC1.2 0x00979B20 PC1.1 0x0077D310 PC1.0 0x0077D4F0 XB1.0 ?.
    void GetPercentLoc(float fPercent, UInt32& uiI1, UInt32& uiI2,
        float& fNormTime);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DD710 XB1.2.1 0x826857C0 PC1.2 0x00979CF0 PC1.1 0x0077D500 PC1.0 0x0077D6E0 XB1.0 ?.
    void GetLoc(float fTime, UInt32& uiI1, UInt32& uiI2, float& fNormTime);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x006DC940 XB1.2.1 0x82684B00 PC1.2 0x00978F20 PC1.1 0x0077C960 PC1.0 0x0077CB40 XB1.0 ?.
    void CalcRefFrame(UInt32 uiI1, UInt32 uiI2, float fNormTime,
        NiMatrix3& refFrame);
public:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DD980 XB1.2.1 0x82685A60 PC1.2 0x00979F60 PC1.1 0x0077D770 PC1.0 0x0077D950 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006DDB50 XB1.2.1 0x82685E20 PC1.2 0x0097A130 PC1.1 0x0077D930 PC1.0 0x0077DB10 XB1.0 ?.
    virtual void Update(NiTime fTime);
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x008B8350 XB1.2.1 ? PC1.2 F0x0097C950 PC1.1 F0x00729940 PC1.0 F0x007796E0 XB1.0 ?.
    virtual bool TargetIsRequiredType() const;

public:
    NiDeclareFlags(UInt16);                       // 3C
protected:
    UInt32 m_uiLastPathIdx;                // 40. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiLastPctIdx;                 // 44. Name src: Gamebryo 1.2.2.6
    NiPointer<NiPosData> m_spPathData;     // 48. Name src: Gamebryo 1.2.2.6
    NiPointer<NiFloatData> m_spPctData;    // 4C. Name src: Gamebryo 1.2.2.6
    mutable float* m_pfPartialLength;      // 50. Name src: Gamebryo 1.2.2.6
    mutable float m_fTotalLength;          // 54. Name src: Gamebryo 1.2.2.6
    float m_fMaxBankAngle;                 // 58. Name src: Gamebryo 1.2.2.6
    float m_fSmoothing;                    // 5C. Name src: Gamebryo 1.2.2.6
    SInt16 m_sFollowAxis;                  // 60. Name src: Gamebryo 1.2.2.6
    float m_fMaxCurvature;                 // 64. Name src: Gamebryo 1.2.2.6
    BankDir m_eBankDir;                    // 68. Name src: Gamebryo 1.2.2.6

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DDC60 XB1.2.1 0x82685F58 PC1.2 0x0097A240 PC1.1 0x0077DA40 PC1.0 0x0077DC20 XB1.0 ?.
    void CopyMembers(NiPathController* pkDest, NiCloningProcess& kCloning);

public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsTransformController() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPosData* GetPathData() { return m_spPathData; }
public:
    enum
    {
        CVDATAUPDATE_MASK = 1,
        OPENCURVE_MASK = 2,
        ALLOWFLIP_MASK = 4,
        BANK_MASK = 8,
        CONSTVELOCITY_MASK = 16,
        FOLLOW_MASK = 32,
        FLIP_MASK = 64,
    };
public:
    enum
    {
        MAX_POS = 12,
    };

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ReplacePathData(NiPosKey* pkPathKeys, unsigned int uiNumKeys,
            NiPosKey::KeyType ePathType);
};

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DC720 XB1.2.1 ? PC1.2 0x00978D00 PC1.1 - PC1.0 - XB1.0 ?.
inline void NiPathController::SetPathData(NiPosData* pPathData)
{
    m_spPathData = pPathData;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071B140 XB1.2.1 ? PC1.2 0x008E6B30 PC1.1 0x00738E30 PC1.0 0x00738FE0 XB1.0 ?.
inline void NiPathController::SetPctData(NiFloatData* pPctData)
{
    m_spPctData = pPctData;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPathController::ReplacePathData(NiPosKey* pkKeys,
    unsigned int uiNumKeys, NiPosKey::KeyType eType)
{
    if (!m_spPathData)
        m_spPathData = new NiPosData;

    m_spPathData->ReplaceAnim(pkKeys,uiNumKeys,eType);

    m_uiLastPathIdx = 0;
    unsigned char ucSize;
    GetPathData(pkKeys, uiNumKeys, eType, ucSize);

    // determine if curve is open or closed
    SetCurveTypeOpen(pkKeys->GetKeyAt(0, ucSize)->GetPos() !=
        pkKeys->GetKeyAt(uiNumKeys-1, ucSize)->GetPos());

    // preserve constant velocity status
    SetCVDataNeedsUpdate(true);
    if (GetConstVelocity())
        SetConstantVelocityData();

    // approximate the maximum curvature of path
    NiPosKey::CurvatureFunction pfnCF;
    pfnCF = NiPosKey::GetCurvatureFunction(eType);
    m_fMaxCurvature = pfnCF((NiAnimationKey*) pkKeys, uiNumKeys);
}

#endif
