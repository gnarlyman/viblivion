// File src: OR PDB (W:/Altar/Oblivion/Sources/SpeedTree/SpeedTreeRT.h).
///////////////////////////////////////////////////////////////////////  
//         Name: SpeedTreeRT.h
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
//
//      Release version 1.6.0 (December 19, 2003)

#pragma once

//  define static or dynamic library build
#include <cstddef>
#include "Gamebryo2.0/CORELIBS/NiMain/NiTime.h"

#ifdef SPEEDTREERT_DYNAMIC_LIB
    #ifdef IDV_SPEEDTREERT_EXPORTS
        #define BUILD_ST_RT __declspec(dllexport)
    #else
        #define BUILD_ST_RT __declspec(dllimport)
    #endif
#else
    #define BUILD_ST_RT
#endif

//  big or little endian system
#ifdef __ppc__
    #define ST_BIG_ENDIAN
#else
    #define ST_LITTLE_ENDIAN
#endif

//  macintosh-specific
#ifdef __ppc__
    #pragma export on
#define EXP_ST_RT
#else
    #define EXP_ST_RT __cdecl
#endif

//  includes

//  forward refernces
class CIndexedGeometry;
class CTreeEngine;
class CLeafGeometry;
class CLightingEngine;
class CWindEngine;
class CTreeFileAccess;
class CSimpleBillboard;
class CFrondEngine;
struct STreeInstanceData;
struct SInstanceList;
struct SEmbeddedTexCoords;
struct SCollisionObjects;
class CProjectedShadow;

///////////////////////////////////////////////////////////////////////  
// class SpeedTreeRT In an effort to make the SpeedTreeRT.h header file
// dependency free and easy to include into almost any project, a number of
// steps have been taken:
// 1. No external header files need to be included by SpeedTreeRT.h or by
// the application before including it.
// 2. Most of the implementation of the class is hidden by pointers to the
// major sections of the library (the internal classes can then just be
// forward-referenced) 3. Where possible, basic C++ datatypes are used to
// define the member functions' parameters.
    
class BUILD_ST_RT CSpeedTreeRT
{
public:
        ///////////////////////////////////////////////////////////////////////  
        //  Enumerations

        // Type location src: OR PDB.
        enum EWindMethod
        {
            WIND_GPU, WIND_CPU, WIND_NONE
        };

        // Type location src: OR PDB.
        enum ELodMethod
        {
            LOD_POP, LOD_SMOOTH, LOD_NONE = 3
        };

        // Type location src: OR PDB.
        enum ELightingMethod
        {
            LIGHT_DYNAMIC, LIGHT_STATIC
        };

        // Type location src: OR PDB.
        enum EStaticLightingStyle
        {
            SLS_BASIC, SLS_USE_LIGHT_SOURCES, SLS_SIMULATE_SHADOWS
        };

        // Type location src: OR PDB.
        enum ECollisionObjectType
        {
            CO_SPHERE, CO_CYLINDER, CO_BOX
        };

        ///////////////////////////////////////////////////////////////////////
        //  SGeometry bit vectors
        //
        //  Passed into GetGeometry() in order to mask out unneeded geometric elements

        #define                 SpeedTree_BranchGeometry            (1 << 0)
        #define                 SpeedTree_FrondGeometry             (1 << 1)
        #define                 SpeedTree_LeafGeometry              (1 << 2)
        #define                 SpeedTree_BillboardGeometry         (1 << 3)
        #define                 SpeedTree_SimpleBillboardOverride   (1 << 4)
        #define                 SpeedTree_Nearest360Override        (1 << 5)
        #define                 SpeedTree_AllGeometry               (SpeedTree_BranchGeometry + SpeedTree_FrondGeometry + SpeedTree_LeafGeometry + SpeedTree_BillboardGeometry)

        ///////////////////////////////////////////////////////////////////////
        //  struct SGeometry declaration
        
        struct BUILD_ST_RT SGeometry
        {
            SGeometry( );
            ~SGeometry( );

            ///////////////////////////////////////////////////////////////////////
            //  struct SGeometry::SIndexed declaration

            struct BUILD_ST_RT SIndexed
            {
                SIndexed( );
                ~SIndexed( );

                // these values change depending on the active discrete LOD level
                int                     m_nDiscreteLodLevel;    // range: [0, GetNumBranch/FrondLodLevels( ) - 1], -1 if inactive. Name src: SpeedTreeRT 1.6.0
                unsigned short          m_usNumStrips;          // total number of strips in current LOD. Name src: SpeedTreeRT 1.6.0
                const unsigned short*   m_pStripLengths;        // lengths of strips in current LOD (m_usNumStrips in length). Name src: SpeedTreeRT 1.6.0
                const unsigned short**  m_pStrips;              // triangle strip indices (m_usNumStrips in length). Name src: SpeedTreeRT 1.6.0

                // these values are shared across all discete LOD levels
                unsigned short          m_usVertexCount;        // total vertex count in tables, referenced by all LOD levels. Name src: SpeedTreeRT 1.6.0
                const unsigned int*    m_pColors;              // RGBA values for each leaf - static lighting only (m_usVertexCount in length). Name src: SpeedTreeRT 1.6.0
                const float*            m_pNormals;             // normals for each vertex (3 * m_usVertexCount in length). Name src: SpeedTreeRT 1.6.0
                const float*            m_pBinormals;           // binormals (bump mapping) for each vertex (3 * m_usVertexCount in length). Name src: SpeedTreeRT 1.6.0
                const float*            m_pTangents;            // tangents (bump mapping) for each vertex (3 * m_usVertexCount in length). Name src: SpeedTreeRT 1.6.0
                const float*            m_pCoords;              // coordinates for each vertex (3 * m_usVertexCount in length). Name src: SpeedTreeRT 1.6.0
                const float*            m_pTexCoords0;          // 1st layer (s,t) texcoords for each vertex (2 * m_usVertexCount in length). Name src: SpeedTreeRT 1.6.0
                const float*            m_pTexCoords1;          // 2nd layer (s,t) texcoords for each vertex (2 * m_usVertexCount in length). Name src: SpeedTreeRT 1.6.0
                const float*            m_pWindWeights;         // values from from 0.0 for rigid to 1.0 for flexible (m_usVertexCount in length). Name src: SpeedTreeRT 1.6.0
                const unsigned char*    m_pWindMatrixIndices;   // table of wind matrix indices (m_usVertexCount in length). Name src: SpeedTreeRT 1.6.0
            };

            ///////////////////////////////////////////////////////////////////////
            //  struct SGeometry::SLeaf declaration

            struct BUILD_ST_RT SLeaf
            {
                SLeaf( );
                ~SLeaf( );

                // active LOD level data
                bool                    m_bIsActive;            // flag indicating visibility. Name src: SpeedTreeRT 1.6.0
                float                   m_fAlphaTestValue;      // 0.0 to 255.0 alpha testing value, used for fading. Name src: SpeedTreeRT 1.6.0
                int                     m_nDiscreteLodLevel;    // range: [0, GetNumLeafLodLevels( ) - 1]. Name src: SpeedTreeRT 1.6.0
                unsigned short          m_usLeafCount;          // number of leaves stored in this structure. Name src: SpeedTreeRT 1.6.0

                // tables for referencing the leaf cluster table
                const unsigned char*    m_pLeafMapIndices;      // references which leaf texture map used for each leaf (m_usLeafCount in length). Name src: SpeedTreeRT 1.6.0
                const unsigned char*    m_pLeafClusterIndices;  // references which leaf cluster used for each leaf (m_usLeafCount in length). Name src: SpeedTreeRT 1.6.0
                const float*            m_pCenterCoords;        // (x,y,z) values for the centers of leaf clusters (3 * m_usLeafCount in length). Name src: SpeedTreeRT 1.6.0
                const float**           m_pLeafMapTexCoords;    // table of unique leaf cluster texcoords (m_usLeafCount in length) - each entry. Name src: SpeedTreeRT 1.6.0
                                                                // points to 4 pairs of (s,t) texcoords stored in one contiguous array
                const float**           m_pLeafMapCoords;       // table of unique leaf cluster coordinates (m_usLeafCount in length) - each entry. Name src: SpeedTreeRT 1.6.0
                                                                // points to 4 sets of (x,y,z,0) coordinates stored in one contiguous array
                // remaining vertex attributes
                const unsigned int*    m_pColors;              // RGBA values for each leaf (m_usLeafCount in length). Name src: SpeedTreeRT 1.6.0
                const float*            m_pNormals;             // normals for each leaf (3 * m_usLeafCount in length). Name src: SpeedTreeRT 1.6.0
                const float*            m_pBinormals;           // binormals (bump mapping) for each leaf (3 * m_usLeafCount in length). Name src: SpeedTreeRT 1.6.0
                const float*            m_pTangents;            // tangents (bump mapping) for each leaf (3 * m_usLeafCount in length). Name src: SpeedTreeRT 1.6.0
                const float*            m_pWindWeights;         // values from from 0.0 for rigid to 1.0 for flexible (m_usLeafCount in length). Name src: SpeedTreeRT 1.6.0
                const unsigned char*    m_pWindMatrixIndices;   // table of wind matrix indices (m_usLeafCount in length). Name src: SpeedTreeRT 1.6.0
            };

            ///////////////////////////////////////////////////////////////////////
            //  struct SGeometry::SBillboard declaration

            struct BUILD_ST_RT SBillboard
            {
                SBillboard( );
                ~SBillboard( );

                bool                    m_bIsActive;            // flag indicating visibility. Name src: SpeedTreeRT 1.6.0
                const float*            m_pTexCoords;           // 4 pairs of (s,t) texcoords stored in one contiguous array. Name src: SpeedTreeRT 1.6.0
                const float*            m_pCoords;              // 4 sets of (x,y,z) coordindates stored in one contiguous array. Name src: SpeedTreeRT 1.6.0
                float                   m_fAlphaTestValue;      // 0.0 to 255.0 alpha testing value, used for fading. Name src: SpeedTreeRT 1.6.0
                short                   m_sBillboardIndex;      // Oblivion build: index of the billboard texture used (0x10). Name src: SpeedTreeRT 1.6.0
            };

            ///////////////////////////////////////////////////////////////////////
            //  branch geometry

            SIndexed                m_sBranches;                // holds the branch vertices and index buffers for all. Name src: SpeedTreeRT 1.6.0
                                                                // of the discrete LOD levels
            float                   m_fBranchAlphaTestValue;    // 0.0 to 255.0 alpha testing value, used for fading. Name src: SpeedTreeRT 1.6.0

            ///////////////////////////////////////////////////////////////////////
            //  frond geometry

            SIndexed                m_sFronds;                  // holds the frond vertices and index buffers for all. Name src: SpeedTreeRT 1.6.0
                                                                // of the discrete LOD levels
            float                   m_fFrondAlphaTestValue;     // 0.0 to 255.0 alpha testing value, used for fading. Name src: SpeedTreeRT 1.6.0

            ///////////////////////////////////////////////////////////////////////
            //  leaf geometry

            SLeaf                   m_sLeaves0;                 // holds the primary leaf geometry, alpha fades into. Name src: SpeedTreeRT 1.6.0
            SLeaf                   m_sLeaves1;                 // m_sLeaves1 during LOD transitions. Name src: SpeedTreeRT 1.6.0

            ///////////////////////////////////////////////////////////////////////
            //  billboard geometry

            SBillboard              m_sBillboard0;              // holds the main simple billboard geometry, alpha fades. Name src: SpeedTreeRT 1.6.0
            SBillboard              m_sBillboard1;              // into m_sBillboard1 in 360 degree mode. Name src: SpeedTreeRT 1.6.0
            SBillboard              m_sHorizontalBillboard;     // optional horizontal billboard used for aerial views. Name src: SpeedTreeRT 1.6.0
        };

        ///////////////////////////////////////////////////////////////////////
        //  struct SGeometry::STextures declaration

        struct BUILD_ST_RT STextures
        {
            STextures( );
            ~STextures( );

            // branches
            const char*         m_pBranchTextureFilename;   // null-terminated string. Name src: SpeedTreeRT 1.6.0

            // leaves
            unsigned int        m_uiLeafTextureCount;       // the number of char* elements in m_pLeafTextureFilenames. Name src: SpeedTreeRT 1.6.0
            const char**        m_pLeafTextureFilenames;    // array of null-terminated strings m_uiLeafTextureCount in size. Name src: SpeedTreeRT 1.6.0

            // fronds
            unsigned int        m_uiFrondTextureCount;      // the number of char* elements in m_pFrondTextureFilenames. Name src: SpeedTreeRT 1.6.0
            const char**        m_pFrondTextureFilenames;   // array of null-terminated strings m_uiFrondTextureCount in size. Name src: SpeedTreeRT 1.6.0

            // composite
            const char*         m_pCompositeFilename;       // null-terminated string. Name src: SpeedTreeRT 1.6.0

            // self-shadow
            const char*         m_pSelfShadowFilename;      // null-terminated string. Name src: SpeedTreeRT 1.6.0
        };

        ///////////////////////////////////////////////////////////////////////  
        //  Constructor/Destructor

        CSpeedTreeRT( );
        ~CSpeedTreeRT( );

        ///////////////////////////////////////////////////////////////////////  
        //  Memory allocation

static  void* EXP_ST_RT         operator new(size_t nSize);
static  void* EXP_ST_RT         operator new[](size_t nSize);
static  void EXP_ST_RT          operator delete(void* pRawMemory);
static  void EXP_ST_RT          operator delete[](void* pRawMemory);

        ///////////////////////////////////////////////////////////////////////  
        //  Specifying a tree model

        bool                    Compute(const float* pTransform = 0, unsigned int nSeed = 1, bool bCompositeStrips = true);
        CSpeedTreeRT*           Clone(float x = 0.0f, float y = 0.0f, float z = 0.0f, unsigned int nSeed = 0) const;
        const CSpeedTreeRT*     InstanceOf(void) const;
        CSpeedTreeRT*           MakeInstance(void);
        void                    DeleteTransientData(void);

        bool                    LoadTree(const char* pFilename);
        bool                    LoadTree(const unsigned char* pBlock, unsigned int nNumBytes);
        unsigned char*          SaveTree(unsigned int& nNumBytes, bool bSaveLeaves = false) const;

        void                    GetTreeSize(float& fSize, float& fVariance) const;
        void                    SetTreeSize(float fNewSize, float fNewVariance = 0.0f);
        unsigned int            GetSeed(void) const;

        const float*            GetTreePosition(void) const;
        void                    SetTreePosition(float x, float y, float z);

        void                    SetLeafTargetAlphaMask(unsigned char ucMask = 0x54);

        ///////////////////////////////////////////////////////////////////////  
        //  Lighting

        //  lighting style
        ELightingMethod         GetBranchLightingMethod(void) const;
        void                    SetBranchLightingMethod(ELightingMethod eMethod);
        ELightingMethod         GetLeafLightingMethod(void) const;
        void                    SetLeafLightingMethod(ELightingMethod eMethod);
        ELightingMethod         GetFrondLightingMethod(void) const;
        void                    SetFrondLightingMethod(ELightingMethod eMethod);

        EStaticLightingStyle    GetStaticLightingStyle(void) const;
        void                    SetStaticLightingStyle(EStaticLightingStyle eStyle);
        float                   GetLeafLightingAdjustment( ) const;
        void                    SetLeafLightingAdjustment(float fScalar);

        //  global lighting state
static  bool EXP_ST_RT          GetLightState(unsigned int nLightIndex);
static  void EXP_ST_RT          SetLightState(unsigned int nLightIndex, bool bLightOn);
static  const float*EXP_ST_RT   GetLightAttributes(unsigned int nLightIndex);
static  void EXP_ST_RT          SetLightAttributes(unsigned int nLightIndex, const float* pLightAttributes);

        //  branch material
        const float*            GetBranchMaterial(void) const;
        void                    SetBranchMaterial(const float* pMaterial);

        //  leaf material
        const float*            GetLeafMaterial(void) const;
        void                    SetLeafMaterial(const float* pMaterial);

        //  frond material
        const float*            GetFrondMaterial(void) const;
        void                    SetFrondMaterial(const float* pMaterial);

        ///////////////////////////////////////////////////////////////////////  
        //  Camera

static  void EXP_ST_RT          GetCamera(float* pPosition, float* pDirection);
static  void EXP_ST_RT          SetCamera(const float* pPosition, const float* pDirection);

        ///////////////////////////////////////////////////////////////////////  
        //  Wind 

static  void EXP_ST_RT          SetTime(NiTime fTime);
        void                    ComputeWindEffects(bool bBranches, bool bLeaves, bool bFronds = true);
        void                    ResetLeafWindState(void);

        bool                    GetLeafRockingState(void) const;
        void                    SetLeafRockingState(bool bFlag);
        void                    SetNumLeafRockingGroups(unsigned int nRockingGroups);
        
        EWindMethod             GetLeafWindMethod(void) const;
        void                    SetLeafWindMethod(EWindMethod eMethod);
        EWindMethod             GetBranchWindMethod(void) const;
        void                    SetBranchWindMethod(EWindMethod eMethod);
        EWindMethod             GetFrondWindMethod(void) const;
        void                    SetFrondWindMethod(EWindMethod eMethod);

        float                   GetWindStrength(void) const;
        float                   SetWindStrength(float fNewStrength, float fOldStrength = -1.0f, float fFrequencyTimeOffset = -1.0f);
        void                    SetWindStrengthAndLeafAngles(float fNewStrength, const float* pRockAngles = NULL, const float* pRustleAngles = NULL, unsigned int uiNumRockAngles = 0);

static  void EXP_ST_RT          SetNumWindMatrices(int nNumMatrices);
static  void EXP_ST_RT          SetWindMatrix(unsigned int nMatrixIndex, const float* pMatrix);
        void                    GetLocalMatrices(unsigned int& nStartingIndex, unsigned int& nMatrixSpan);
        void                    SetLocalMatrices(unsigned int nStartingMatrix, unsigned int nMatrixSpan);

        ///////////////////////////////////////////////////////////////////////  
        //  LOD

        void                    ComputeLodLevel(void);
        float                   GetLodLevel(void) const;
        void                    SetLodLevel(float fLodLevel);
static  void EXP_ST_RT          SetDropToBillboard(bool bFlag);

        void                    GetLodLimits(float& fNear, float& fFar) const;
        void                    SetLodLimits(float fNear, float fFar);
        void                    FreeLeafLODDataArrays(void);
        void                    FreeBranchWindData(void);
        void                    FreeBranchColors(void);
        void                    FreeProjectedShadowData(void);

        short                   GetDiscreteBranchLodLevel(float fLodLevel = -1.0f) const;
        unsigned short          GetDiscreteLeafLodLevel(float fLodLevel = -1.0f) const;
        short                   GetDiscreteFrondLodLevel(float fLodLevel = -1.0f) const;

        unsigned short          GetNumBranchLodLevels(void) const;
        unsigned short          GetNumLeafLodLevels(void) const;
        unsigned short          GetNumFrondLodLevels(void) const;

static  void EXP_ST_RT          SetHorzBillboardFadeAngles(float fStart, float fEnd); // in degrees
static  void EXP_ST_RT          GetHorzBillboardFadeAngles(float& fStart, float& fEnd); // in degrees

        ///////////////////////////////////////////////////////////////////////  
        //  Geometry

        void                    DeleteBranchGeometry(void);
        // Bethesda additions
        void                    GetBSGeometryLODData(SGeometry& sGeometry, float fLodLevel);
        float                   GetTrunkWidth(void) const;
        float                   GetTrunkLength(void) const;
        void                    SetBranchDimmingScalar(float fBranchDimmingScalar);
        void                    SetLeafDimmingScalar(float fLeafDimmingScalar);
        void                    SetMinimumBudAngle(float fAngle);
        void                    SetMaximumBudAngle(float fAngle);
        void                    DeleteFrondGeometry(void);
        unsigned char*          GetFrondGeometryMapIndexes(int nLodLevel) const;
        const float*            GetLeafBillboardTable(unsigned int& nEntryCount) const;
        const float*            GetLeafLodSizeAdjustments(void);
        void                    GetGeometry(SGeometry& sGeometry, unsigned int ulBitVector = SpeedTree_AllGeometry, short sOverrideBranchLodValue = -1, short sOverrideFrondLodValue = -1, short sOverrideLeafLodValue = -1);

        ///////////////////////////////////////////////////////////////////////  
        //  Textures

        void                    GetTextures(STextures& sTextures) const;
        void                    SetLeafTextureCoords(unsigned int nLeafMapIndex, const float* pTexCoords);
        void                    SetFrondTextureCoords(unsigned int nFrondMapIndex, const float* pTexCoords);
static  bool EXP_ST_RT          GetTextureFlip(void);
static  void EXP_ST_RT          SetTextureFlip(bool bFlag);
        void                    SetBranchTextureFilename(const char* pFilename);
        void                    SetLeafTextureFilename(unsigned int nLeafMapIndex, const char* pFilename);
        void                    SetFrondTextureFilename(unsigned int nFrondMapIndex, const char* pFilename);

        ///////////////////////////////////////////////////////////////////////  
        //  Statistics & information

static  void EXP_ST_RT          Authorize(const char* pKey);
static  bool EXP_ST_RT          IsAuthorized(void);
static  const char* EXP_ST_RT   GetCurrentError(void);
static  void EXP_ST_RT          ResetError(void);

        void                    GetBoundingBox(float* pBounds) const;
        unsigned int            GetLeafTriangleCount(float fLodLevel = -1.0f) const;
        unsigned int            GetBranchTriangleCount(float fLodLevel = -1.0f) const;
        unsigned int            GetFrondTriangleCount(float fLodLevel = -1.0f) const;
 
        ///////////////////////////////////////////////////////////////////////  
        //  Collision objects

        unsigned int            GetCollisionObjectCount(void);
        void                    GetCollisionObject(unsigned int nIndex, ECollisionObjectType& eType, float* pPosition, float* pDimensions);
 
        ///////////////////////////////////////////////////////////////////////  
        //  User Data

        const char*             GetUserData(void) const;

private:
friend class BSTreeModel;
        CSpeedTreeRT(const CSpeedTreeRT* pOrig);

        void                    ComputeLeafStaticLighting(void);
        void                    ComputeSelfShadowTexCoords(void);
static  void EXP_ST_RT          NotifyAllTreesOfEvent(int nMessage);
static  void EXP_ST_RT          SetError(const char* pError);

        ///////////////////////////////////////////////////////////////////////  
        //  File I/O

        void                    ParseLodInfo(CTreeFileAccess* pFile);
        void                    ParseWindInfo(CTreeFileAccess* pFile);
        void                    ParseTextureCoordInfo(CTreeFileAccess* pFile);
        void                    ParseCollisionObjects(CTreeFileAccess* pFile);
        void                    SaveTextureCoords(CTreeFileAccess* pFile) const;
        void                    SaveCollisionObjects(CTreeFileAccess* pFile) const;
        void                    ParseShadowProjectionInfo(CTreeFileAccess* pFile);
        void                    SaveUserData(CTreeFileAccess* pFile) const;
        void                    ParseUserData(CTreeFileAccess* pFile);
        void                    SaveSupplementalTexCoordInfo(CTreeFileAccess* pFile) const;
        void                    ParseSupplementalTexCoordInfo(CTreeFileAccess* pFile);
static  char* EXP_ST_RT         CopyUserData(const char* pData);

        ///////////////////////////////////////////////////////////////////////  
        //  Geometry
        
        void                    GetBranchGeometry(SGeometry& sGeometry, short sOverrideLodValue = -1);
        void                    GetFrondGeometry(SGeometry& sGeometry, short sOverrideLodValue = -1);
        void                    GetLeafGeometry(SGeometry& sGeometry, short sOverrideLodValue = -1);
        void                    Get360BillboardGeometry(SGeometry& sGeometry, unsigned int ulBitVector);
        void                    GetSimpleBillboardGeometry(SGeometry& sGeometry);
static  void EXP_ST_RT          GetTransitionValues(float fLodLevel, unsigned short usLodCount, float fOverlapRadius,
                                                    float fTransitionFactor, float fCurveExponent, float fTargetAlphaValue,
                                                    float& fHighValue, float& fLowValue, short& sHighLod, short& sLowLod);
        void                    SetupHorizontalBillboard( );

        ///////////////////////////////////////////////////////////////////////  
        //  Member variables

        // general
        CTreeEngine*            m_pEngine;                  // core tree-generating engine. Name src: SpeedTreeRT 1.6.0
        CIndexedGeometry*       m_pBranchGeometry;          // abstraction mechanism for branch geometry. Name src: SpeedTreeRT 1.6.0
        CLeafGeometry*          m_pLeafGeometry;            // abstraction mechanism for leaf geometry. Name src: SpeedTreeRT 1.6.0
        CLightingEngine*        m_pLightingEngine;          // engine for computing static/dynamic lighting data. Name src: SpeedTreeRT 1.6.0
        CWindEngine*            m_pWindEngine;              // engine for computing CPU/GPU wind effects. Name src: SpeedTreeRT 1.6.0
        CSimpleBillboard*       m_pSimpleBillboard;  // Name src: SpeedTreeRT 1.6.0

        // leaf lod
        ELodMethod              m_eLeafLodMethod;           // which leaf wind method is currently being used. Name src: SpeedTreeRT 1.6.0
        float                   m_fLeafLodTransitionRadius; // determines how much blending occurs between two separate leaf LOD levels. Name src: SpeedTreeRT 1.6.0
        float                   m_fLeafLodCurveExponent;    // exponent value used in the leaf LOD blending equation. Name src: SpeedTreeRT 1.6.0
        float                   m_fLeafSizeIncreaseFactor;  // value that controls how much larger leaf clusters get as LOD decreases. Name src: SpeedTreeRT 1.6.0
        float                   m_fLeafTransitionFactor;    // value that controls the intersection point of SMOOTH_1 transitions. Name src: SpeedTreeRT 1.6.0
        float*                  m_pLeafLodSizeFactors;      // array, GetNumLeafLodLevels()'s in size, containing leaf LOD scale factors. Name src: SpeedTreeRT 1.6.0

        // instancing & ref counting
        unsigned int*           m_pInstanceRefCount;        // single value shared among instances - number of active instances. Name src: SpeedTreeRT 1.6.0
        STreeInstanceData*      m_pInstanceData;            // if instance, differntiating data is stored here. Name src: SpeedTreeRT 1.6.0
        SInstanceList*          m_pInstanceList;            // each tree contains a list of its instances. Name src: SpeedTreeRT 1.6.0
static  unsigned int            m_uiAllRefCount;            // single value shared by all CSpeedTreeRT instances

        // other
        int                     m_nFrondLevel;              // from SpeedTreeCAD - branch level where fronds begin. Name src: SpeedTreeRT 1.6.0
        float*                  m_pTreeSizes;               // contains all tree extents, including billboard sizes. Name src: SpeedTreeRT 1.6.0
        unsigned char           m_ucTargetAlphaValue;       // value used for leaf alpha mask function. Name src: SpeedTreeRT 1.6.0
        bool                    m_bTreeComputed;            // some operations are not valid once the geometry has been computed. Name src: SpeedTreeRT 1.6.0
        int                     m_nBranchWindLevel;         // from SpeedTreeCAD - branch level where wind effects are active. Name src: SpeedTreeRT 1.6.0

        // texture coords
        SEmbeddedTexCoords*     m_pEmbeddedTexCoords;       // embedded leaf and billboard texture coords. Name src: SpeedTreeRT 1.6.0
static  bool                    m_bTextureFlip;             // used to flip coordinates for DirectX, Gamebryo, etc.

        // shadow projection
        CProjectedShadow*       m_pProjectedShadow;         // self-shadow projection. Name src: SpeedTreeRT 1.6.0

        // billboard
static  bool                    m_bDropToBillboard;         // flag specifying if last LOD will be simple single billboard
        unsigned short          m_usNum360Billboards;       // Oblivion build: number of 360 degree billboards (0x54). Name src: SpeedTreeRT 1.6.0

        // collision objects
        SCollisionObjects*      m_pCollisionObjects;        // collision objects. Name src: SpeedTreeRT 1.6.0

        // fronds
        CFrondEngine*           m_pFrondEngine;             // engine for computing fronds based on branch geometry. Name src: SpeedTreeRT 1.6.0
        CIndexedGeometry*       m_pFrondGeometry;           // abstraction mechanism for frond geometry. Name src: SpeedTreeRT 1.6.0
        unsigned short          m_usNumFrondLodLevels;      // place to store LOD count after m_pFrondGeometry is deleted. Name src: SpeedTreeRT 1.6.0

        // user data
        char*                   m_pUserData;                // user specified data. Name src: SpeedTreeRT 1.6.0

        // horizontal billboard
        bool                    m_b360Billboard;            // indicates that a 360 degree billboard sequence is present. Name src: SpeedTreeRT 1.6.0
        bool                    m_bHorizontalBillboard;     // indicates that a horizontal billboard is present in the embedded tex coords. Name src: SpeedTreeRT 1.6.0
        float                   m_afHorizontalCoords[12];   // vertices of the horizontal billboard. Name src: SpeedTreeRT 1.6.0
static  float                   m_fHorizontalFadeStartAngle;// in degrees
static  float                   m_fHorizontalFadeEndAngle;  // in degrees
static  float                   m_fHorizontalFadeValue;
};

// Macintosh-specific
#ifdef __ppc__
#pragma export off
#endif
