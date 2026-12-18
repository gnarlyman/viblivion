// File src: OR PDB (W:/Altar/Oblivion/Sources/SpeedTree/WindEngine.h).
///////////////////////////////////////////////////////////////////////  
//         Name: WindEngine.h
//
//  *** INTERACTIVE DATA VISUALIZATION (IDV) PROPRIETARY INFORMATION ***
//
//      Copyright (c) 2001-2004 IDV, Inc.
//      All Rights Reserved.
//
//      IDV, Inc.
//      1233 Washington St. Suite 610
//      Columbia, SC 29201
//      Voice: (803) 799-1699
//      Fax:   (803) 931-0320
//      Web:   http://www.idvinc.com
//
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Interactive Data Visualization and may not 
//  be copied or disclosed except in accordance with the terms of that 
//  agreement.

#pragma once
#include "Debug.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTime.h"
#include "SpeedTree/StructsInfo.h"
#include "SpeedTreeRT.h"

// constants
const float c_fStrengthToFrequencyRatio = 8.0f;
const float c_fStrengthToThrowRatio = 180.0f;

///////////////////////////////////////////////////////////////////////  
//  class CWindMatrices declaration/definition
//
//  This class largely exists in order to encapsulate the matrix array,
//  which exists statically globally within the SpeedTree library.  It
//  is allocated globally, and needed to be destructed during the
//  application's exit.

// Type location src: FNV PDB.
// CLASS CWindMatrices. Name src: SpeedTreeRT 1.6.0
class CWindMatrices
{
    public:
        // FUNCTION PC1.2.1 0x00793C60 XB1.2.1 0x826A9AD0 PC1.2 0x009354E0 PC1.1 0x00943870 PC1.0 0x00943620 XB1.0 ?.
        CWindMatrices( ) :
            m_usNumMatrices(0),
            m_pMatrices(new CTransform[4])
        {
            Resize(4);
        }
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        ~CWindMatrices( )
        {
            m_usNumMatrices = 0;
            delete[] m_pMatrices;
            m_pMatrices = NULL;
        }

        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        CTransform&     GetMatrix(unsigned short usIndex) const { return m_pMatrices[usIndex]; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        unsigned short  GetSize(void) const                     { return m_usNumMatrices; }
        // Name src: SpeedTreeRT 1.6.0. Args src: FNV PDB.
        // FUNCTION PC1.2.1 0x00787830 XB1.2.1 0x8269ACA0 PC1.2 0x00928BB0 PC1.1 0x00938210 PC1.0 0x009380A0 XB1.0 ?.
        void            Resize(unsigned short usCount)
        {
            delete[] m_pMatrices;
            m_usNumMatrices = usCount;
            m_pMatrices = new CTransform[usCount];

            for (int i = 0; i < usCount; ++i)
                m_pMatrices[i].LoadIdentity( );
        }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void            SetMatrix(unsigned short usIndex, const float* pMatrix)
        {
            st_assert(usIndex < m_usNumMatrices);
            memcpy(m_pMatrices[usIndex].m_afData, pMatrix, 16 * sizeof(float));
        }

    private:
        unsigned short  m_usNumMatrices;        // number of matrices affecting the trees. Name src: SpeedTreeRT 1.6.0
        CTransform*     m_pMatrices;            // table of wind matrices. Name src: SpeedTreeRT 1.6.0
};

///////////////////////////////////////////////////////////////////////  
//  class CWindEngine declaration

// Type location src: OR PDB.
// CLASS CWindEngine. Name src: SpeedTreeRT 1.6.0
class CWindEngine
{
    public:
        // Args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x00793B40 XB1.2.1 ? PC1.2 0x009353C0 PC1.1 0x00943760 PC1.0 0x00943510 XB1.0 ?.
        CWindEngine( );

        // general
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        float                       GetWindStrength(void) const                 { return m_fWindStrength; }
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x00793B90 XB1.2.1 ? PC1.2 0x00935410 PC1.1 0x009437B0 PC1.0 0x00943560 XB1.0 ?.
        float                       SetWindStrength(float fNewStrength, float fOldStrength, float fOldTimeShift);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                        SetWindStrengthAndLeafAngles(float fNewStrength, const float* pRockAngles = NULL, const float* pRustleAngles = NULL, unsigned int uiNumLeafAngles = 0);

        // Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x00793C00 XB1.2.1 ? PC1.2 0x00935480 PC1.1 0x00943810 PC1.0 0x009435C0 XB1.0 ?.
        void                        Init(const SIdvWindInfo& cWindInfo);
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static  void                        SetTime(NiTime fTime)                       { m_fTime = fTime; }

        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        float                       GetFrequencyTimeShift(void) const           { return m_fTimeFrequencyShift; }

        // branches
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        CSpeedTreeRT::EWindMethod   GetBranchWindMethod(void) const             { return m_eBranchMethod; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                        SetBranchWindMethod(CSpeedTreeRT::EWindMethod eMethod)  { m_eBranchMethod = eMethod; }

        // fronds
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        CSpeedTreeRT::EWindMethod   GetFrondWindMethod(void) const             { return m_eFrondMethod; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                        SetFrondWindMethod(CSpeedTreeRT::EWindMethod eMethod)  { m_eFrondMethod = eMethod; }

        // leaves
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        CSpeedTreeRT::EWindMethod   GetLeafWindMethod(void) const               { return m_eLeafMethod; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                        SetLeafWindMethod(CSpeedTreeRT::EWindMethod eMethod)    { m_eLeafMethod = eMethod; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool                        GetLeafRockingState(void) const             { return m_bRockingLeaves; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                        SetLeafRockingState(bool bFlag)             { m_bRockingLeaves = bFlag; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                        RockLeaf(float fAzimuth, float fPitch, int nIndex, float fTimeOffset, CRotTransform& cTrans) const;

        // wind matrices
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static  unsigned int                GetNumWindMatrices(void)                            { return m_cWindMatrices.GetSize( ); }
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static  void                        SetNumWindMatrices(unsigned short usNumMatrices)    { m_cWindMatrices.Resize(usNumMatrices); }
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static  CTransform&                 GetWindMatrix(unsigned short nMatrixIndex)          { return m_cWindMatrices.GetMatrix(nMatrixIndex); }
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static  void                        SetWindMatrix(unsigned short nMatrixIndex, const float* pMatrix) { m_cWindMatrices.SetMatrix(nMatrixIndex, pMatrix); }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                        GetLocalMatrices(unsigned int& nStartingMatrix, unsigned int& nMatrixSpan) { nStartingMatrix = m_nStartingMatrix; nMatrixSpan = m_nMatrixSpan; }
        // Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x00793C40 XB1.2.1 ? PC1.2 0x009354C0 PC1.1 0x00943850 PC1.0 0x00943600 XB1.0 ?.
        void                        SetLocalMatrices(unsigned int nStartingMatrix, unsigned int nMatrixSpan);

        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                        ResetLeafWindState( );

        // external rocking angles
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool                        UsingExternalRockAngles(void) const                 { return m_uiNumLeafAngles != 0; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                        RockLeaf(float fAzimuth, float fPitch, int nIndex, CRotTransform& cTrans) const;

        // speedwind support
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                        SetSpeedWindRockScalar(float fRockScalar)           { m_fSpeedWindRockScalar = fRockScalar; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        float                       GetSpeedWindRockScalar(void) const                  { return m_fSpeedWindRockScalar; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                        SetSpeedWindRustleScalar(float fRustleScalar)       { m_fSpeedWindRustleScalar = fRustleScalar; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        float                       GetSpeedWindRustleScalar(void) const                { return m_fSpeedWindRustleScalar; }

private:
        // general
static  NiTime                      m_fTime;                    // global absolute time in seconds
        float                       m_fTimeFrequencyShift;      // changing wind strength causes undesired side effect in leaf rocking - this compensates. Name src: SpeedTreeRT 1.6.0
        float                       m_fWindStrength;            // strength of wind, 0.0 = no wind, 1.0 = hurricane strength. Name src: SpeedTreeRT 1.6.0
                                                            
        // branches                                         
        CSpeedTreeRT::EWindMethod   m_eBranchMethod;            // wind method applied to branches. Name src: SpeedTreeRT 1.6.0
                                                            
        // fronds                                           
        CSpeedTreeRT::EWindMethod   m_eFrondMethod;             // wind method applied to fronds. Name src: SpeedTreeRT 1.6.0

        // leaves
        CSpeedTreeRT::EWindMethod   m_eLeafMethod;              // wind method applied to leaves. Name src: SpeedTreeRT 1.6.0
        bool                        m_bRockingLeaves;           // flag for leaf rocking. Name src: SpeedTreeRT 1.6.0
        float                       m_fLeafFactors[2];          // set by SpeedTreeCAD, [0] = frequency multiplier, [1] = throw multiplier. Name src: SpeedTreeRT 1.6.0
        float                       m_fLeafFrequency;           // leaf rocking frequency set by SpeedTreeCAD. Name src: SpeedTreeRT 1.6.0
        float                       m_fLeafThrow;               // leaf throw set by SpeedTreeCAD. Name src: SpeedTreeRT 1.6.0
                                                            
        // wind matrices                                    
static  CWindMatrices               m_cWindMatrices;            // matrices shared by all SpeedTree instances
        unsigned int                m_nStartingMatrix;          // the start of the global matrix group that this instance of CWindEngine uses. Name src: SpeedTreeRT 1.6.0
        unsigned int                m_nMatrixSpan;              // the span of the global matrix group that this instance of CWindEngine uses. Name src: SpeedTreeRT 1.6.0
                                                            
        // externally supplied rocking angles               
        unsigned int                m_uiNumLeafAngles;          // number of entries in the leaf angles arrays. Name src: SpeedTreeRT 1.6.0
        const float*                m_pRockingAngles;           // an array of rocking angles supplied by the app. Name src: SpeedTreeRT 1.6.0
        const float*                m_pRustleAngles;            // an array of rustling angles supplied by the app. Name src: SpeedTreeRT 1.6.0
        
        // speedwind support
        float                       m_fSpeedWindRockScalar;     // percentage of speedwind rock angles used for leaf rocking. Name src: SpeedTreeRT 1.6.0
        float                       m_fSpeedWindRustleScalar;   // percentage of speedwind rustle angles used for leaf rocking. Name src: SpeedTreeRT 1.6.0
};
