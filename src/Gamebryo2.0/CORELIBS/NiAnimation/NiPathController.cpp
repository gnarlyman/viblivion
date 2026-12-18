// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiPathController.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPathController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPathInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPoint3Interpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPosData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPosKey.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <string.h>

// INIT PC1.2.1 0x00A053A0 XB1.2.1 ? PC1.2 0x00A12420 PC1.1 0x009E1020 PC1.0 0x009CF9F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3DDC0 XB1.2.1 0x82A86D1C PC1.2 0x00BA8BA8 PC1.1 0x00B64934 PC1.0 0x00B4ACBC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPathController, NiTimeController);

namespace
{
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void ComputeCoordinateFrame(float time, NiAnimationKey* first,
    NiAnimationKey* second, UInt32 type, NiPoint3& tangent,
    NiPoint3& normal, NiPoint3& binormal, float& curvature)
{
    NiPoint3 d1;
    NiPoint3 d2;
    NiAnimationKey::GetInterpD1Function(NiAnimationKey::POSKEY, (NiAnimationKey::KeyType)type)(time, first, second, &d1);
    NiAnimationKey::GetInterpD2Function(NiAnimationKey::POSKEY, (NiAnimationKey::KeyType)type)(time, first, second, &d2);
    float lengthSquared = d1.SqrLength();
    float inverseLength = 1.0f / sqrtf(lengthSquared);
    tangent = inverseLength * d1;
    NiPoint3 cross = d1.Cross(d2);
    curvature = cross.Length() * inverseLength * inverseLength;
    if (fabsf(curvature) > 1.0e-6f)
        normal = lengthSquared * d2 - d1.Dot(d2) * d1;
    else
    {
        curvature = 0.0f;
        if (fabsf(tangent.x) > 1.0e-6f ||
            fabsf(tangent.y) > 1.0e-6f)
        {
            normal.x = tangent.y;
            normal.y = -tangent.x;
            normal.z = 0.0f;
        }
        else
        {
            normal.x = 0.0f;
            normal.y = -tangent.z;
            normal.z = tangent.y;
        }
    }
    normal.Unitize();
    binormal = tangent.Cross(normal);
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void MakeAxisRotation(float angle, const NiPoint3& axis, NiMatrix3& result)
{
    float sine = sinf(angle);
    float cosine = cosf(angle);
    float oneMinusCosine = 1.0f - cosine;
    result.SetEntry(0, 0, cosine + axis.x * axis.x * oneMinusCosine);
    result.SetEntry(0, 1, axis.x * axis.y * oneMinusCosine - axis.z * sine);
    result.SetEntry(0, 2, axis.x * axis.z * oneMinusCosine + axis.y * sine);
    result.SetEntry(1, 0, axis.y * axis.x * oneMinusCosine + axis.z * sine);
    result.SetEntry(1, 1, cosine + axis.y * axis.y * oneMinusCosine);
    result.SetEntry(1, 2, axis.y * axis.z * oneMinusCosine - axis.x * sine);
    result.SetEntry(2, 0, axis.z * axis.x * oneMinusCosine - axis.y * sine);
    result.SetEntry(2, 1, axis.z * axis.y * oneMinusCosine + axis.x * sine);
    result.SetEntry(2, 2, cosine + axis.z * axis.z * oneMinusCosine);
}
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiPathController::NiPathController(NiPosData* pathData, NiFloatData* pctData)
    : m_spPathData(pathData), m_spPctData(pctData)
{
    m_uFlags = 0;
    m_uiLastPathIdx = 0;
    m_uiLastPctIdx = 0;
    SetAllowFlip(false);
    SetConstVelocity(false);
    SetFollow(false);
    m_fMaxBankAngle = 0.0f;
    m_fSmoothing = 0.0f;
    m_eBankDir = POSITIVE;
    m_sFollowAxis = 0;
    SetFlip(false);
    SetCurveTypeOpen(true);
    m_fMaxCurvature = 0.0f;
    m_pfPartialLength = 0;
    m_fTotalLength = -1.0f;
    SetCVDataNeedsUpdate(true);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiPathController::SetConstantVelocityData()
{
    if (!GetCVDataNeedsUpdate())
        return;
    m_fTotalLength = GetTotalPathLength();
    m_uFlags &= ~0x0001;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DC8E0 XB1.2.1 0x82684A70 PC1.2 0x00978EC0 PC1.1 0x0077C8F0 PC1.0 0x0077CAD0 XB1.0 ?.
NiPoint3 NiPathController::GenPathInterp(SInt32 iI1, SInt32 iI2, float fNormTime)
{
    unsigned int uiNumPathKeys;
    NiPosKey::KeyType ePathType;
    NiPosKey* pkPathKeys;
    unsigned char ucSize;
    
    GetPathData(pkPathKeys, uiNumPathKeys, ePathType, ucSize);
    NiPosKey::InterpFunction pfnInterp = 
        NiPosKey::GetInterpFunction(ePathType);
    assert(pfnInterp);
    NiPoint3 kResult;
    pfnInterp(fNormTime, pkPathKeys->GetKeyAt(iI1, ucSize), 
        pkPathKeys->GetKeyAt(iI2, ucSize), &kResult);
    return kResult;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DD540 XB1.2.1 0x82685598 PC1.2 0x00979B20 PC1.1 0x0077D310 PC1.0 0x0077D4F0 XB1.0 ?.
void NiPathController::GetPercentLoc(float fPercent, UInt32& uiI1, UInt32& uiI2, float& fNormTime)
{
    unsigned int uiNumPathKeys;
    NiPosKey::KeyType ePathType;
    NiPosKey* pkPathKeys;
    unsigned char ucSize;

    GetPathData(pkPathKeys, uiNumPathKeys, ePathType, ucSize);
    assert(uiNumPathKeys >= 2);

    if (fPercent == 0.0f)
    {
        uiI1 = 0;
        uiI2 = 1;
        fNormTime = 0.0f;
        return;
    }
    else if (fPercent < 0.0f)
    {
        fPercent = NiFmod(fPercent, 1.0f) + 1.0f;
    }

    if (fPercent == 1.0f)
    {
        uiI1 = uiNumPathKeys - 2;
        uiI2 = uiNumPathKeys - 1;
        fNormTime = 1.0f;
        return;
    }
    else if (fPercent > 1.0f)
    {
        fPercent = NiFmod(fPercent, 1.0f);
    }

    // determine which polynomial segment corresponds to fPercent
    float fLength = fPercent*m_fTotalLength;
    float fDist, fTime;
    unsigned int ui0, ui1;
    for (ui0 = 0, ui1 = 1; ui0 < uiNumPathKeys-1; ui0++, ui1++)
    {
        if (fLength <= m_pfPartialLength[ui1])
        {
            // distance along segment
            fDist = fLength-m_pfPartialLength[ui0];
            
            // initial guess for integral upper limit
            fTime = fDist/(m_pfPartialLength[ui1]-m_pfPartialLength[ui0]);
            break;
        }
    }

    // use Newton's method to invert the path length integral
    const int iMaxIterations = 32;
    for (int i = 0; i < iMaxIterations; i++)
    {
        float fDiff = PathLength(ui0, ui1, fTime) - fDist;
        const float fTolerance = 1e-04f;
        if (NiAbs(fDiff) <= fTolerance)
            break;

        // assert: PathSpeed(i0,i1,fTime) != 0
        fTime -= fDiff/PathSpeed(ui0, ui1, fTime);
    }

    uiI1 = ui0;
    uiI2 = ui1;
    fNormTime = fTime;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006DDB50 XB1.2.1 0x82685E20 PC1.2 0x0097A130 PC1.1 0x0077D930 PC1.0 0x0077DB10 XB1.0 ?.
void NiPathController::Update(NiTime fTime)
{
    if (!m_spPctData)
        return;
    UInt32 uiNumPctKeys;
    NiAnimationKey::KeyType ePctType;
    UInt8 pctStride;
    NiFloatKey* pkPctKeys = m_spPctData->GetAnim(uiNumPctKeys, ePctType, pctStride);
    if (!pkPctKeys || !m_spPathData)
        return;
    UInt32 pathCount;
    NiAnimationKey::KeyType pathType;
    UInt8 ucPathSize;
    NiPosKey* pathKeys = m_spPathData->GetAnim(pathCount, pathType, ucPathSize);
    if (!pathKeys || DontDoUpdate(fTime))
        return;

    float fPct = NiFloatKey::GenInterp(m_fScaledTime, pkPctKeys, ePctType, uiNumPctKeys, m_uiLastPctIdx, ucPathSize);
    UInt32 ui1;
    UInt32 ui2;
    float fNormTime;
    GetLoc(fPct, ui1, ui2, fNormTime);
    if (GetFollow())
    {
        NiMatrix3 kRefFrame;
        CalcRefFrame(ui1, ui2, fNormTime, kRefFrame);
        ((NiAVObject*)m_pTarget)->SetRotate(kRefFrame);
    }
    NiPoint3 kPos = GenPathInterp(ui1, ui2, fNormTime);
    static_cast<NiAVObject*>(m_pTarget)->SetTranslate(kPos);
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DC7D0 XB1.2.1 0x82684968 PC1.2 0x00978DB0 PC1.1 0x0077C7F0 PC1.0 0x0077C9D0 XB1.0 ?.
NiPathController::~NiPathController()
{
    m_spPathData = 0;
    m_spPctData = 0;
    delete[] m_pfPartialLength;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DD710 XB1.2.1 0x826857C0 PC1.2 0x00979CF0 PC1.1 0x0077D500 PC1.0 0x0077D6E0 XB1.0 ?.
void NiPathController::GetLoc(float fTime, UInt32& uiI1, UInt32& uiI2, float& fNormTime)
{
    if (GetConstVelocity())
    {
        GetPercentLoc(fTime, uiI1, uiI2, fNormTime);
        m_uiLastPathIdx = uiI1;
        return;
    }

    unsigned int uiNumPathKeys;
    NiPosKey::KeyType ePathType;
    NiPosKey* pkPathKeys;
    unsigned char ucSize;

    GetPathData(pkPathKeys, uiNumPathKeys, ePathType, ucSize);
    assert(uiNumPathKeys >= 1);

    // clamp to time interval of key sequence
    if (fTime <= pkPathKeys->GetKeyAt(0, ucSize)->GetTime())
    {
        uiI1 = 0;
        uiI2 = 1;
        fNormTime = 0.0f;
        return;
    }

    assert(uiNumPathKeys >= 2);
    if (fTime >= pkPathKeys->GetKeyAt(uiNumPathKeys - 1, ucSize)->GetTime())
    {
        uiI1 = uiNumPathKeys - 2;
        uiI2 = uiNumPathKeys - 1;
        fNormTime = 1.0f;
        return;
    }

    bool bFound = false;
    bool bFirstLoop = true;
    unsigned int ui1, ui2;
    for (ui1 = m_uiLastPathIdx; ui1 < uiNumPathKeys - 1;)
    {
        //
        // Check for direct hit
        //
        if (fTime == pkPathKeys->GetKeyAt(ui1, ucSize)->GetTime())
        {
            m_uiLastPathIdx = ui1;
            ui2 = ui1 + 1;
            bFound = true;
            break;
        }
        else if (fTime > pkPathKeys->GetKeyAt(ui1, ucSize)->GetTime() &&
            fTime < pkPathKeys->GetKeyAt(ui1 + 1, ucSize)->GetTime())
        {
            m_uiLastPathIdx = ui1;
            ui2 = ui1 + 1;
            bFound = true;
            break;
        }
        if (ui1 == uiNumPathKeys - 2 && bFirstLoop)
        {
            ui1 = 0;
            bFirstLoop = false;
            continue;
        }

        ui1++;
    }
        
    assert(bFound);
        
    // Normalize the time between 0 and 1 for the time values represented
    // in the two keys that will be used as interpolants.
    fNormTime = (fTime - pkPathKeys->GetKeyAt(ui1, ucSize)->GetTime()) / 
        (pkPathKeys->GetKeyAt(ui2, ucSize)->GetTime() -
        pkPathKeys->GetKeyAt(ui1, ucSize)->GetTime());
    uiI1 = ui1;
    uiI2 = ui2;
}

// GLOBAL PC1.2.1 0x00B3DD98 XB1.2.1 ? PC1.2 0x00BA8B80 PC1.1 0x00B64920 PC1.0 0x00B4ACA8 XB1.0 ? `NiPathController::CalcRefFrame'::`34'::s_fFourOverPi. Name src: Gamebryo 1.2.2.6
// GLOBAL PC1.2.1 0x00B3DD9C XB1.2.1 ? PC1.2 0x00BA8B84 PC1.1 0x00B64924 PC1.0 0x00B4ACAC XB1.0 ? `NiPathController::CalcRefFrame'::`34'::$S1. Name src: EXE
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x006DC940 XB1.2.1 0x82684B00 PC1.2 0x00978F20 PC1.1 0x0077C960 PC1.0 0x0077CB40 XB1.0 ?.
void NiPathController::CalcRefFrame(UInt32 ui1, UInt32 ui2, float fNormTime, NiMatrix3& kRefFrame)
{
    NiMatrix3 kTm = NiMatrix3::IDENTITY;

    unsigned int uiNumPathKeys;
    NiPosKey::KeyType ePathType;
    NiPosKey* pkPathKeys;
    unsigned char ucSize;
    
    GetPathData(pkPathKeys,uiNumPathKeys,ePathType,ucSize);

    if (uiNumPathKeys < 2)
    {
        kRefFrame = kTm;
        return;
    }

    NiPoint3 kTangent, kNormal, kBinormal;
    float fCurvature;

    if (GetAllowFlip())
    {
        // calculate coordinate frame as kNormal
        NiPosKey::CoordinateFrame(fNormTime,
            pkPathKeys->GetKeyAt(ui1, ucSize),
            pkPathKeys->GetKeyAt(ui2, ucSize), ePathType, kTangent, kNormal,
            kBinormal, fCurvature);

        // This code checks to see if time is within abs(tracking value).
        // If it is, the kNormal is calculated by finding two normals, 
        // one on each side of the control point in question, and weighting
        // their combination to give a single kNormal.  The purpose is to
        // give a result that will smooth any discontinuities in the
        // second derivative that might cause jumping/jerking as a 

        NiPoint3 kTmpTan, kNormal1;
        float fA0, fA1, fCurvature1;

        if (m_fSmoothing)
        {
            if (fNormTime >= 1.0f - m_fSmoothing)
            {
                unsigned int ui2a =
                  (!GetCurveTypeOpen() && ui2 == uiNumPathKeys-1 ? 0 : ui2);
                if (ui2a < uiNumPathKeys-1)
                {
                    fA0 = (1.0f - fNormTime + m_fSmoothing) /
                        (2.0f*m_fSmoothing);
                    fA1 = 1.0f - fA0;

                    NiPosKey::CoordinateFrame(1.0f - m_fSmoothing,
                        pkPathKeys->GetKeyAt(ui1, ucSize),
                        pkPathKeys->GetKeyAt(ui2, ucSize),
                        ePathType, kTmpTan, kNormal, kBinormal, fCurvature);

                    NiPosKey::CoordinateFrame(m_fSmoothing,
                        pkPathKeys->GetKeyAt(ui2a, ucSize),
                        pkPathKeys->GetKeyAt(ui2a + 1, ucSize),
                        ePathType, kTmpTan, kNormal1, kBinormal, fCurvature1);

                    kNormal = fA0*kNormal + fA1*kNormal1;
                    kNormal.Unitize();
                    fCurvature = fA0*fCurvature + fA1*fCurvature1;
                    kBinormal = kTangent.Cross(kNormal);
                }
            }
            else if (fNormTime <= m_fSmoothing)
            {
                unsigned int ui1a =
                  (!GetCurveTypeOpen() && ui1 == 0 ? uiNumPathKeys-1 : ui1);
                if (ui1a >= 1)
                {
                    fA1 = (m_fSmoothing - fNormTime)/(2.0f*m_fSmoothing);
                    fA0 = 1.0f - fA1;

                    NiPosKey::CoordinateFrame(m_fSmoothing,
                        pkPathKeys->GetKeyAt(ui1, ucSize),
                        pkPathKeys->GetKeyAt(ui2, ucSize),
                        ePathType, kTmpTan, kNormal, kBinormal, fCurvature);

                    NiPosKey::CoordinateFrame(1.0f - m_fSmoothing,
                        pkPathKeys->GetKeyAt(ui1a - 1, ucSize),
                        pkPathKeys->GetKeyAt(ui1a, ucSize),ePathType,
                        kTmpTan, kNormal1, kBinormal, fCurvature1);
                    kNormal = fA0*kNormal + fA1*kNormal1;
                    kNormal.Unitize();
                    fCurvature = fA0*fCurvature + fA1*fCurvature1;
                    kBinormal = kTangent.Cross(kNormal);
                }
            }
        }

        // direction
        kTm.SetCol(0, kTangent);
    
        // up
        kTm.SetCol(1, -kNormal);
        
        // right
        kTm.SetCol(2, -kBinormal);
    }
    else
    {
        // calculate the coordinate frame
        NiPosKey::CoordinateFrame(fNormTime,
            pkPathKeys->GetKeyAt(ui1, ucSize),
            pkPathKeys->GetKeyAt(ui2, ucSize), ePathType, kTangent, kNormal,
            kBinormal, fCurvature);

        // direction
        kTm.SetCol(0, kTangent);

        NiPoint3 up = NiPoint3::UNIT_Z.UnitCross(kTangent);
        kTm.SetCol(1, up);

        NiPoint3 right = kTangent.Cross(up);
        kTm.SetCol(2, right);
    }

    // swap axes if necessary
    if (GetFlip())
    {
        NiPoint3 kTemp;
        // at
        kTm.SetCol(0, -kTangent);

        // up
        kTm.GetCol(1, kTemp);

        kTm.SetCol(1, -kTemp);
    }

    NiPoint3 kTmp, kTmp2;

    switch (m_sFollowAxis)
    {
        case 1:
            kTm.GetCol(0, kTmp);
            kTm.GetCol(1, kTmp2);
            kTm.SetCol(0, -kTmp2);
            kTm.SetCol(1, kTmp);
            break;
        case 2:
            kTm.GetCol(0, kTmp);
            kTm.GetCol(2, kTmp2);
            kTm.SetCol(0, -kTmp2);
            kTm.SetCol(2, kTmp);
            break;
    }

    if (GetBank())
    {
        static float s_fFourOverPi = 4.0f/NI_PI;
        float fBankAmt = float(m_eBankDir)*m_fMaxBankAngle;
        if (fCurvature < m_fMaxCurvature)
            fBankAmt *= s_fFourOverPi*NiATan(fCurvature/m_fMaxCurvature);

        NiMatrix3 kBankMat;
        kBankMat.MakeRotation(fBankAmt, kTangent);
        kTm = kBankMat * kTm;
    }

    kRefFrame = kTm;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DD0F0 XB1.2.1 ? PC1.2 0x009796D0 PC1.1 - PC1.0 - XB1.0 ?.
float NiPathController::PathSpeed(SInt32 iI0, SInt32 iI1, float fTime) const
{
    unsigned int uiNumPathKeys;
    NiPosKey::KeyType ePathType;
    NiPosKey* pkPathKeys;
    unsigned char ucSize;
    
    GetPathData(pkPathKeys, uiNumPathKeys, ePathType, ucSize);

    NiPosKey::InterpFunction interpD1 =
        NiPosKey::GetInterpD1Function(ePathType);
    assert(interpD1);

    NiPoint3 deriv;
    interpD1(fTime, pkPathKeys->GetKeyAt(iI0, ucSize), 
        pkPathKeys->GetKeyAt(iI1, ucSize), &deriv);
    return deriv.Length();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DD180 XB1.2.1 0x82685160 PC1.2 0x00979760 PC1.1 0x0077CFC0 PC1.0 0x0077D1A0 XB1.0 ?.
float NiPathController::PathLength(SInt32 iI0, SInt32 iI1, float fTime) const
{
    // Legendre polynomial information for Gaussian quadrature of speed
    // on domain [0,fTime], 0 <= fTime <= 1.
    const int iDegree = 5;
    static float s_afModRoot[iDegree] =
    {
        // Legendre roots mapped to (root+1)/2
        0.046910077f,
        0.230765345f,
        0.5f,
        0.769234655f,
        0.953089922f
    };
    static float s_afModCoeff[iDegree] =
    {
        // original coefficients divided by 2
        0.118463442f,
        0.239314335f,
        0.284444444f,
        0.239314335f,
        0.118463442f
    };

    // Need to transform domain [0,fTime] to [-1,1].  If 0 <= x <= fTime
    // and -1 <= t <= 1, then x = fTime*(t+1)/2.
    float fResult = 0.0f;
    for (int i = 0; i < iDegree; i++)
        fResult += s_afModCoeff[i]*PathSpeed(iI0,iI1,fTime*s_afModRoot[i]);
    fResult *= fTime;

    return fResult;
}

// Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x006DD490 XB1.2.1 0x826854B0 PC1.2 0x00979A70 PC1.1 0x0077D280 PC1.0 0x0077D460 XB1.0 ?.
float NiPathController::GetTotalPathLength() const
{
    if (m_fTotalLength < 0.0f)
    {
        unsigned int uiNumPathKeys;
        NiPosKey::KeyType ePathType;
        NiPosKey* pkPathKeys;
        unsigned char ucSize;

        GetPathData(pkPathKeys, uiNumPathKeys, ePathType, ucSize);
        assert(uiNumPathKeys >= 1);
        NiFree(m_pfPartialLength);
        m_pfPartialLength = new float[uiNumPathKeys];
        assert(m_pfPartialLength);

        m_pfPartialLength[0] = 0.0f;
        for (unsigned int ui0 = 0, ui1 = 1; ui0 < uiNumPathKeys-1; ui0++,
            ui1++)
        {
            // arc length of curve between knots i0 and i1
            float fLength = PathLength(ui0,ui1,1.0f);
    
            // length of curve between knots 0 and i1
            m_pfPartialLength[ui1] = m_pfPartialLength[ui0] + fLength;
        }
        m_fTotalLength = m_pfPartialLength[uiNumPathKeys-1];
    }
    return m_fTotalLength;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DDEC0 XB1.2.1 0x826861A0 PC1.2 0x0097A4A0 PC1.1 0x0077DCE0 PC1.0 0x0077DEC0 XB1.0 ?.
NiObject* NiPathController::CreateClone(NiCloningProcess& kCloning)
{
    NiPathController* pkCtrl = new NiPathController;
    CopyMembers(pkCtrl, kCloning);
    return pkCtrl;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DDC60 XB1.2.1 0x82685F58 PC1.2 0x0097A240 PC1.1 0x0077DA40 PC1.0 0x0077DC20 XB1.0 ?.
void NiPathController::CopyMembers(NiPathController* pkDest, NiCloningProcess& kCloning)
{
    NiTimeController::CopyMembers(pkDest, kCloning);
    pkDest->m_uFlags = m_uFlags;

    // NOTE.  By calling CreateClone() rather than passing m_spPathData &
    // m_spPctData directly, this allows any change in what "clone" means to
    // be encapsulated by the CreateClone() call and does not require 
    // changing the code here.
    if (m_spPathData)
    {
        pkDest->SetPathData((NiPosData*)m_spPathData->CreateClone(
            kCloning));
    }

    if (m_spPctData)
    {
        pkDest->SetPctData((NiFloatData*)m_spPctData->CreateClone(
            kCloning));
    }

    pkDest->SetAllowFlip(GetAllowFlip());
    pkDest->SetBank(GetBank());
    pkDest->SetBankDir(GetBankDir());
    pkDest->SetConstVelocity(GetConstVelocity());
    pkDest->SetFollow(GetFollow());
    pkDest->SetMaxBankAngle(GetMaxBankAngle());
    pkDest->SetSmoothing(GetSmoothing());
    pkDest->SetFollowAxis(GetFollowAxis());
    pkDest->SetFlip(GetFlip());
    pkDest->SetCurveTypeOpen(GetCurveTypeOpen());

    if (m_pfPartialLength != NULL)
    {
        unsigned int uiNumPathKeys;
        NiPosKey::KeyType ePathType;
        NiPosKey* pkPathKeys;
        unsigned char ucSize;

        GetPathData(pkPathKeys, uiNumPathKeys, ePathType, ucSize);
        assert(uiNumPathKeys > 0);
        pkDest->m_pfPartialLength = new float[uiNumPathKeys];
        assert(pkDest->m_pfPartialLength != NULL);
        memcpy(pkDest->m_pfPartialLength, m_pfPartialLength, 
            sizeof(m_pfPartialLength[0]) * uiNumPathKeys);
    }

    pkDest->m_fTotalLength = m_fTotalLength;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DD1F0 XB1.2.1 0x82684860 PC1.2 0x009797D0 PC1.1 0x0077D080 PC1.0 0x0077D260 XB1.0 ?.
void NiPathController::ProcessClone(NiCloningProcess& kCloning)
{
    NiTimeController::ProcessClone(kCloning);

    if (m_spPathData)
    {
        m_spPathData->ProcessClone(kCloning);
    }

    if (m_spPctData)
    {
        m_spPctData->ProcessClone(kCloning);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DDDC0 XB1.2.1 ? PC1.2 0x0097A3A0 PC1.1 0x0077DBF0 PC1.0 0x0077DDD0 XB1.0 ?.
NiObject* NiPathController::CreateObject()
{
    return new NiPathController;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006DD880 XB1.2.1 0x82685948 PC1.2 0x00979E60 PC1.1 0x0077D680 PC1.0 0x0077D860 XB1.0 ?.
void NiPathController::LoadBinary(NiStream& kStream)
{
    NiTimeController::LoadBinary(kStream);
    if (kStream.GetFileVersion() < 0x0A000102)
        m_uFlags = kStream.GetLastNiTimeControllerFlags() >> 5;
    else
        NiStreamLoadBinary(kStream, m_uFlags);

    NiStreamLoadEnum(kStream, m_eBankDir);
    NiStreamLoadBinary(kStream, m_fMaxBankAngle);
    NiStreamLoadBinary(kStream, m_fSmoothing);
    NiStreamLoadBinary(kStream, m_sFollowAxis);

    kStream.ReadLinkID();
    kStream.ReadLinkID();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DD980 XB1.2.1 0x82685A60 PC1.2 0x00979F60 PC1.1 0x0077D770 PC1.0 0x0077D950 XB1.0 ?.
void NiPathController::LinkObject(NiStream& kStream)
{
    NiTimeController::LinkObject(kStream);

    m_spPathData = (NiPosData*)kStream.GetObjectFromLinkID();

    m_spPctData = (NiFloatData*)kStream.GetObjectFromLinkID();

    // Update constant velocity data.
    SetCVDataNeedsUpdate(true);
    if (GetConstVelocity())
        SetConstantVelocityData();

    // approximate the maximum curvature of path
    unsigned int uiNumPathKeys;
    NiPosKey::KeyType ePathType;
    NiPosKey* pkPathKeys;
    unsigned char ucSize;
    GetPathData(pkPathKeys, uiNumPathKeys, ePathType, ucSize);
    if (uiNumPathKeys > 0)
    {
        NiPosKey::CurvatureFunction pfnCF;
        pfnCF = NiPosKey::GetCurvatureFunction(ePathType);
        m_fMaxCurvature = pfnCF((NiAnimationKey*) pkPathKeys, uiNumPathKeys);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DD230 XB1.2.1 0x826848D8 PC1.2 0x00979810 PC1.1 0x0077D0B0 PC1.0 0x0077D290 XB1.0 ?.
bool NiPathController::RegisterStreamables(NiStream& kStream)
{
    if (!NiTimeController::RegisterStreamables(kStream))
        return false;
    
    if (m_spPathData)
        m_spPathData->RegisterStreamables(kStream);

    if (m_spPctData)
        m_spPctData->RegisterStreamables(kStream);
    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DDA70 XB1.2.1 0x82685B30 PC1.2 0x0097A050 PC1.1 0x0077D860 PC1.0 0x0077DA40 XB1.0 ?.
void NiPathController::SaveBinary(NiStream& kStream)
{
    NiTimeController::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_uFlags);

    NiStreamSaveEnum(kStream, m_eBankDir);
    NiStreamSaveBinary(kStream, m_fMaxBankAngle);
    NiStreamSaveBinary(kStream, m_fSmoothing);
    NiStreamSaveBinary(kStream, m_sFollowAxis);

    kStream.SaveLinkID(m_spPathData);
    kStream.SaveLinkID(m_spPctData);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DD270 XB1.2.1 0x82685248 PC1.2 0x00979850 PC1.1 0x0077D0F0 PC1.0 0x0077D2D0 XB1.0 ?.
bool NiPathController::IsEqual(NiObject* pkObject)
{
    if (!NiTimeController::IsEqual(pkObject))
        return false;

    NiPathController* pkCtrl = (NiPathController*) pkObject;

    if (!m_spPathData->IsEqual(pkCtrl->m_spPathData))
        return false;

    if (!m_spPctData->IsEqual(pkCtrl->m_spPctData))
        return false;

    if ((m_pfPartialLength && !pkCtrl->m_pfPartialLength)
    ||   (!m_pfPartialLength && pkCtrl->m_pfPartialLength))
    {
        return false;
    }

    if (m_pfPartialLength)
    {
        unsigned int uiNumPathKeys;
        NiPosKey::KeyType ePathType;
        NiPosKey* pkPathKeys;
        unsigned char ucSize;
        
        GetPathData(pkPathKeys,uiNumPathKeys,ePathType,ucSize);
        
        unsigned int uiCount = uiNumPathKeys*sizeof(float);
        if (memcmp(m_pfPartialLength,pkCtrl->m_pfPartialLength,uiCount) != 0)
            return false;
    }

    if (m_fTotalLength != pkCtrl->m_fTotalLength ||
        GetCVDataNeedsUpdate() != pkCtrl->GetCVDataNeedsUpdate() ||
        GetCurveTypeOpen() != pkCtrl->GetCurveTypeOpen() ||
        m_eBankDir != pkCtrl->m_eBankDir ||
        GetAllowFlip() != pkCtrl->GetAllowFlip() ||
        GetBank() != pkCtrl->GetBank() ||
        GetConstVelocity() != pkCtrl->GetConstVelocity() ||
        GetFollow() != pkCtrl->GetFollow() ||
        m_fMaxBankAngle != pkCtrl->m_fMaxBankAngle ||
        m_fSmoothing != pkCtrl->m_fSmoothing ||
        m_sFollowAxis != pkCtrl->m_sFollowAxis ||
        GetFlip() != pkCtrl->GetFlip())
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006DDE70 XB1.2.1 0x82685C40 PC1.2 0x0097A450 PC1.1 0x0077DC90 PC1.0 0x0077DE70 XB1.0 ?.
void NiPathController::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiTimeController::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPathController::ms_RTTI.GetName()));
}

// FUNCTION PC1.2.1 0x006DD470 XB1.2.1 0x82685460 PC1.2 0x00979A50 PC1.1 0x0077D260 PC1.0 0x0077D440 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x008B8350 XB1.2.1 ? PC1.2 F0x0097C950 PC1.1 F0x00729940 PC1.0 F0x007796E0 XB1.0 ?.
bool NiPathController::TargetIsRequiredType() const
{
    return (m_pTarget && m_pTarget->IsKindOf(&NiAVObject::ms_RTTI));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool NiPathController::IsTransformController() const
{
    return true;
}
