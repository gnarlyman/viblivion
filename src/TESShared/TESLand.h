// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESLand.h).
#ifndef TESSHARED_TESLAND_H
#define TESSHARED_TESLAND_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/TESChildCell.h"
#include "TESShared/TESForm.h"


#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/TESChildCell.h"
#include "TESShared/TESForm.h"

class TESLandTexture;

// Subrecord layouts written by TESObjectLAND::Unk_09.
// Type location src: FNV PDB.
// CLASS HGT_STRUCT. Name src: OR PDB
struct HGT_STRUCT                       // VHGT
{
    float fOrigin;                      // 000. Name src: OR PDB
    char pVdelta[0x441];                // 004. Name src: OR PDB
};
// Type location src: inferred.
// CLASS CHAR_NORM. Name src: OR PDB
struct CHAR_NORM                        // VNML entry
{
    char cX;                            // 0. Name src: OR PDB
    char cY;                            // 1. Name src: OR PDB
    char cZ;                            // 2. Name src: OR PDB
};
// Type location src: inferred.
// CLASS CLR_RGB. Name src: OR PDB
struct CLR_RGB                          // VCLR entry
{
    UInt8 cR;                           // 0. Name src: OR PDB
    UInt8 cG;                           // 1. Name src: OR PDB
    UInt8 cB;                           // 2. Name src: OR PDB
};
// Type location src: FNV PDB.
// CLASS FILE_TEX_DATA. Name src: OR PDB
struct FILE_TEX_DATA                    // BTXT, ATXT
{
    UInt32 iTextureID;                  // 0. Name src: OR PDB
    UInt8 cBlock;                       // 4. Name src: OR PDB
    UInt16 sIndex;                      // 6. Name src: OR PDB
};
// Type location src: FNV PDB.
// CLASS FILE_TEX_VERT_DATA. Name src: OR PDB
struct FILE_TEX_VERT_DATA               // VTXT entry
{
    UInt16 iVertIndex;                  // 0. Name src: OR PDB
    UInt16 pad2;                        // 2. Name src: inferred
    float fPercent;                     // 4. Name src: OR PDB
};

class TESGrassAreaParam;

// Default landscape texture.
// World offsets of the quadrant corners. Names unknown.

class NiPoint3;

// Path grid of a cell (PGRD).
class NiNode;
class NiTriShape;
class TESFile;

#include "TESShared/TESPathGridPoint.h"

class NiPoint3;

class TESFile;

class TESLandTexture;
class NiAVObject;
class TESWorldSpace;

class TESObjectCELL;

class FORM;

// Landscape of a cell (LAND).
// CLASS TESObjectLAND. Name src: EXE
class NiTriStrips;
class NiLines;
class bhkRigidBody;
class hkMoppCode;
// Where a point falls on a land: cell, quadrant (block), quad cell (tile), closest vertex and triangle.
// Type location src: inferred.
// CLASS COORD_DATA. Name src: OR PDB
struct COORD_DATA
{
    NiPoint2 Cellpoint;         // 00 offset inside the land. Name src: OR PDB
    NiPoint2 Blockpoint;        // 08 offset inside the quadrant. Name src: OR PDB
    POINT Block;                // 10. Name src: OR PDB
    SInt32 iBlock;              // 18. Name src: OR PDB
    NiPoint2 Tilepoint;         // 1C offset inside the quad cell. Name src: OR PDB
    POINT Tile;                 // 24. Name src: OR PDB
    SInt32 iShape;              // 2C. Name src: OR PDB
    NiPoint3 Vertcoord;         // 30 closest vertex in world space. Name src: OR PDB
    SInt32 iVertidx;            // 3C. Name src: OR PDB
    SInt32 iTrivertidx[3];      // 40 vertex indices of the triangle. Name src: OR PDB
    bool bTriright;             // 4C. Name src: OR PDB
    bool bTriupper;             // 4D. Name src: OR PDB
    UInt16 pad4E;               // 4E. Name src: inferred
};

class TESObjectLAND;
// The eight lands around a land, from the north-west corner clockwise to the west one.
// Type location src: inferred.
// CLASS LANDS8. Name src: OR PDB
struct LANDS8
{
    TESObjectLAND* pNWLand;     // 00. Name src: OR PDB
    TESObjectLAND* pNLand;      // 04. Name src: OR PDB
    TESObjectLAND* pNELand;     // 08. Name src: OR PDB
    TESObjectLAND* pWLand;      // 0C. Name src: OR PDB
    TESObjectLAND* pELand;      // 10. Name src: OR PDB
    TESObjectLAND* pSWLand;     // 14. Name src: OR PDB
    TESObjectLAND* pSLand;      // 18. Name src: OR PDB
    TESObjectLAND* pSELand;     // 1C. Name src: OR PDB
};

// DATA flags of a land.
// Type location src: FNV PDB.
// CLASS OBJ_LAND. Name src: OR PDB
struct OBJ_LAND
{
    UInt32 iFlags;                  // 00. Name src: OR PDB
};

// Type location src: OR PDB.
class TESObjectLAND : public TESForm, public TESChildCell
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static SInt32 GetGrassEvalSize();
    // Loaded landscape data of a LAND.
    // Type location src: FNV PDB.
    // CLASS TESObjectLAND::LoadedLandData. Name src: OR PDB
    struct LoadedLandData
    {
        // FUNCTION PC1.2.1 0x004C6170 XB1.2.1 0x821FEF30 PC1.2 0x004C6180 PC1.1 0x004BC640 PC1.0 0x004BC810 XB1.0 ?.
        LoadedLandData();
        NiNode** ppMesh;                // 00 one per quadrant. Name src: OR PDB
        NiPoint3** ppVertices;          // 04 one per quadrant, 17x17. Name src: OR PDB
        NiPoint3** ppNormals;           // 08 one per quadrant, 17x17. Name src: OR PDB
        NiColorA** ppColorsA;           // 0C one per quadrant, 17x17. Name src: OR PDB
        bool** ppNormalsSet;            // 10 one per quadrant, 17x17. Name src: OR PDB
        NiPointer<NiLines> spBorder;    // 14. Name src: OR PDB
        NiPoint2 HeightExtents;         // 18 min, max. Name src: OR PDB
        TESLandTexture* pDefQuadTexture[4]; // 20 base texture per quadrant. Name src: OR PDB
        TESLandTexture** pQuadTextureArray[4]; // 30 eight layer textures per quadrant. Name src: OR PDB
        float** ppPercentArrays[4];     // 40 layer opacities per vertex. Name src: OR PDB
        hkMoppCode* pMoppCode;          // 50. Name src: OR PDB
        NiTPointerMap<UInt32, TESGrassAreaParam**> pmGrassMap[4]; // 54. Name src: OR PDB
        NiPointer<bhkRigidBody> spLandRB; // 94. Name src: OR PDB
        SInt32 iCellX;                  // 98. Name src: OR PDB
        SInt32 iCellY;                  // 9C. Name src: OR PDB
    };

private:
    // GLOBAL PC1.2.1 0x00B35B98 XB1.2.1 ? PC1.2 0x00B35B98 PC1.1 0x00AF31D0 PC1.0 0x00ADB020 XB1.0 ?. Name src: OR PDB
    static float pYOffsetBLOCK[4];
    // GLOBAL PC1.2.1 0x00B35BA8 XB1.2.1 ? PC1.2 0x00B35BA8 PC1.1 0x00AF31F0 PC1.0 0x00ADB040 XB1.0 ?. Name src: OR PDB
    static float pXOffsetBLOCK[4];
    // GLOBAL PC1.2.1 0x00B35BE4 XB1.2.1 ? PC1.2 0x00B35BE4 PC1.1 0x00AF321C PC1.0 0x00ADB06C XB1.0 ?. Name src: OR PDB
    static TESLandTexture* pDefText;
    // GLOBAL PC1.2.1 0x00B35BF0 XB1.2.1 ? PC1.2 0x00B35BF0 PC1.1 0x00AF32B0 PC1.0 0x00ADB100 XB1.0 ?. Name src: OR PDB
    static SInt32 iGrassEvalSize;
    // GLOBAL PC1.2.1 0x00B35BEC XB1.2.1 ? PC1.2 0x00B35BEC PC1.1 0x00AF329C PC1.0 0x00ADB0EC XB1.0 ?. Name src: OR PDB
    static NiPointer<NiTexturingProperty> spDefTexProp;
    // GLOBAL PC1.2.1 0x00B35BE0 XB1.2.1 ? PC1.2 0x00B35BE0 PC1.1 0x00AF3218 PC1.0 0x00ADB068 XB1.0 ?. Name src: OR PDB
    static SInt32 iLANDsinuse;
    // GLOBAL PC1.2.1 0x00B35BDC XB1.2.1 ? PC1.2 0x00B35BDC PC1.1 0x00AF3214 PC1.0 0x00ADB064 XB1.0 ?. Name src: OR PDB
    static bool bStaticsDefined;
    // GLOBAL PC1.2.1 0x00B35BC8 XB1.2.1 ? PC1.2 0x00B35BC8 PC1.1 0x00AF3200 PC1.0 0x00ADB050 XB1.0 ?. Name src: OR PDB
    static UInt16* pDefTriListBLOCK;
    // GLOBAL PC1.2.1 0x00B08BA8 XB1.2.1 ? PC1.2 0x00B08BA8 PC1.1 0x00AC9DC8 PC1.0 0x00AB47C8 XB1.0 ?. Name src: OR PDB
    static UInt16 pTriStripListBLOCK[0x3FD];
public:
    // Refreshes the land LOD state.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004C2300 XB1.2.1 0x821F82D0 PC1.2 0x004C2310 PC1.1 - PC1.0 - XB1.0 ?.
    void InitLandscapeLODTexturing();
#ifdef VIBLIVION
    static void Shutdown();
#endif
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004E4D00 XB1.2.1 0x821F7EF0 PC1.2 0x004C0070 PC1.1 0x004B6410 PC1.0 0x004B6540 XB1.0 ?.
    virtual bool SavesBefore(FORM* apGroupFORM);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004C00B0 XB1.2.1 0x821F7D78 PC1.2 0x004BFF90 PC1.1 0x004B6340 PC1.0 0x004B6470 XB1.0 ?.
    virtual bool SavesBefore(TESForm* form);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004E4D70 XB1.2.1 0x822255F0 PC1.2 0x004C00E0 PC1.1 0x004DABC0 PC1.0 0x004DAD70 XB1.0 ?.
    virtual bool BelongsInGroup(FORM* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004BF0E0 XB1.2.1 0x821F44A8 PC1.2 0x004BF020 PC1.1 0x004B6090 PC1.0 0x004B61B0 XB1.0 ?.
    virtual TESForm* CreateDuplicateForm(bool autoEditorID, NiTPointerMap<TESForm*, TESForm*>* cloneMap);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00452A60 XB1.2.1 ? PC1.2 F0x0053AEB0 PC1.1 F0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.
    virtual TESObjectCELL* GetSaveParentCell() { return (TESObjectCELL*)pParentCell; }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E4E00 XB1.2.1 0x822256B8 PC1.2 0x004E4C50 PC1.1 0x004B6480 PC1.0 0x004B65B0 XB1.0 ?.
    virtual void CreateGroupData(FORM* group, FORM_GROUP* parent);
    // FUNCTION PC1.2.1 0x004C6F70 XB1.2.1 0x821F3630 PC1.2 0x004C6F80 PC1.1 0x004BDDA0 PC1.0 0x004BDF80 XB1.0 ?.
    virtual ~TESObjectLAND();
    // FUNCTION PC1.2.1 0x004C4C00 XB1.2.1 0x821F3540 PC1.2 0x004C4C10 PC1.1 0x004BC500 PC1.0 0x004BC6D0 XB1.0 ?.
    TESObjectLAND();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004BFDC0 XB1.2.1 ? PC1.2 0x004BFCA0 PC1.1 0x004B7690 PC1.0 0x004B77E0 XB1.0 ?.
    void SetCell(TESObjectCELL* cell);
    // Centre of the land's cell in world units.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004BFE00 XB1.2.1 ? PC1.2 0x004BFCE0 PC1.1 0x004B60C0 PC1.0 0x004B61E0 XB1.0 ?.
    NiPoint3 GetWorldOffsetForBlock(SInt32 auiBlock);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004BF110 XB1.2.1 0x82225B78 PC1.2 0x004E4970 PC1.1 0x004DAA90 PC1.0 0x004DAC40 XB1.0 ?.
    virtual void SetAltered(bool set);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004C8520 XB1.2.1 0x821F4500 PC1.2 0x004C8530 PC1.1 0x004BF400 PC1.0 0x004BF600 XB1.0 ?.
    virtual void Copy(TESForm* apCopy);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004C79A0 XB1.2.1 0x821F5100 PC1.2 0x004C79B0 PC1.1 0x004BE800 PC1.0 0x004BEA00 XB1.0 ?.
    bool LoadVertices(bool abLoad3D);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004C6730 XB1.2.1 0x821F9480 PC1.2 0x004C6740 PC1.1 0x004BD5B0 PC1.0 0x004BD790 XB1.0 ?.
    void UpdateMesh(bool updatescene, LANDS8* pL8);
protected:
    // Builds the geometry of one quad of the land.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004BFF00 XB1.2.1 0x821F6298 PC1.2 0x004BFDE0 PC1.1 0x004B6160 PC1.0 0x004B6280 XB1.0 ?.
    NiTriStrips* MakeLandTriStrips(UInt8 aiBlock);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004C5640 XB1.2.1 0x821F6430 PC1.2 0x004C5650 PC1.1 0x004BB8C0 PC1.0 0x004BBA40 XB1.0 ?.
    void Attach3D();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004C58D0 XB1.2.1 0x821F67F8 PC1.2 0x004C58E0 PC1.1 0x004BBB50 PC1.0 0x004BBD20 XB1.0 ?.
    void Detach3D();
    // Builders run by Attach3D.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004C0640 XB1.2.1 0x821FAF20 PC1.2 0x004C0620 PC1.1 0x004B9000 PC1.0 0x004B9160 XB1.0 ?.
    bool CalculateGrasParams();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004BF5C0 XB1.2.1 0x821FA348 PC1.2 0x004BF4B0 PC1.1 0x004B6A90 PC1.0 0x004B6BE0 XB1.0 ?.
    void MergeSameFileTextures();
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004C2630 XB1.2.1 0x821F86A0 PC1.2 0x004C2640 PC1.1 0x004B7B20 PC1.0 0x004B7C80 XB1.0 ?.
    bool InitLandscape();
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004C5BA0 XB1.2.1 0x821FE7D0 PC1.2 0x004C5BB0 PC1.1 0x004BBE00 PC1.0 0x004BBFD0 XB1.0 ?.
    void DrawLandBorder(bool bShow);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004C4C80 XB1.2.1 0x821F5248 PC1.2 0x004C4C90 PC1.1 0x004BC740 PC1.0 0x004BC910 XB1.0 ?.
    bool LoadVerticesIntoArrays();
    // Allocates the landscape data.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004C64E0 XB1.2.1 0x821F7FA8 PC1.2 0x004C64F0 PC1.1 0x004BD370 PC1.0 0x004BD550 XB1.0 ?.
    bool CreateLandscape();
    // Drops the texture references of the loaded land.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004BFE80 XB1.2.1 0x821F61D0 PC1.2 0x004BFD60 PC1.1 0x004B7AB0 PC1.0 0x004B7C10 XB1.0 ?.
    void AttemptFreeLandTextures();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004C5AA0 XB1.2.1 0x821F9568 PC1.2 0x004C5AB0 PC1.1 0x004BBD00 PC1.0 0x004BBED0 XB1.0 ?.
    TESLandTexture* GetMainTexture(const NiPoint3& aCoord);
    // First child (the geometry) of the loaded quad node under a position, or null.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004C5AF0 XB1.2.1 ? PC1.2 0x004C5B00 PC1.1 0x004BBD50 PC1.0 0x004BBF20 XB1.0 ?.
    NiGeometry* GetGeometry(const NiPoint3& coord);
    // Name src: OR PDB
    NiGeometry* GetGeometry(const COORD_DATA&);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004C5B50 XB1.2.1 0x821FDB38 PC1.2 0x004C5B60 PC1.1 0x004BBDB0 PC1.0 0x004BBF80 XB1.0 ?.
    bool GetLandHeight(const NiPoint3& aCoord, float& height);
    // Name src: OR PDB
    bool GetLandHeight(SInt32, SInt32, float&);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004C3C00 XB1.2.1 0x821FBF30 PC1.2 0x004C3C10 PC1.1 0x004BA200 PC1.0 0x004BA370 XB1.0 ?.
    bool GetLandNormal(const NiPoint3& aCoord, NiPoint3& aNormal, NiPoint3& aFaceNormal);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004C4790 XB1.2.1 0x821FDE40 PC1.2 0x004C47A0 PC1.1 0x004BAE40 PC1.0 0x004BAFC0 XB1.0 ?.
    bool GetLandColor(const NiPoint3& aCoord, NiColorA& apColor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004C4B70 XB1.2.1 ? PC1.2 0x004C4B80 PC1.1 0x004BB1E0 PC1.0 0x004BB360 XB1.0 ?.
    bool GetLandColor(const COORD_DATA& arData, NiColorA& arColor);
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004C2000 XB1.2.1 0x821F42B0 PC1.2 0x004C2010 PC1.1 0x004B7940 PC1.0 0x004B7AA0 XB1.0 ?.
    void GetColorA(SInt32 iblock, SInt32 index, NiColorA& color);
    // The eight lands around a land, from the north-west corner clockwise to the west one.
    // Averages the normal of a vertex with the normals around it across the quad and land borders.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004C3C90 XB1.2.1 0x821FD090 PC1.2 0x004C3CA0 PC1.1 0x004BA290 PC1.0 0x004BA400 XB1.0 ?.
    void CalculateEdgeNormal(SInt32 iblock, SInt32 vertidx, NiPoint3& normal, LANDS8* pL8);
public:
    // Fills the neighbour table of the land.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004C7A30 XB1.2.1 0x821FBF90 PC1.2 0x004C7A40 PC1.1 0x004BE8A0 PC1.0 0x004BEAA0 XB1.0 ?.
    void FillLands8(LANDS8* pL8, bool abForceLoad, bool* apLoaded);
    // Recomputes the border normals of every quadrant of a land that has its neighbours.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004C80F0 XB1.2.1 0x821FC7C0 PC1.2 0x004C8100 PC1.1 0x004BEF40 PC1.0 0x004BF140 XB1.0 ?.
    void SetLandNormals(LANDS8* apNeighbors, tagRECT* apBounds);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004C3030 XB1.2.1 0x821FA998 PC1.2 0x004C3040 PC1.1 0x004B8B20 PC1.0 0x004B8C80 XB1.0 ?.
    bool GetCoordData(COORD_DATA* cdata, const NiPoint3& coord, bool forcetovertex);
    // Name src: OR PDB
    bool GetCoordData(COORD_DATA*, SInt32, SInt32, SInt32*, SInt32*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004C0190 XB1.2.1 0x821F95D8 PC1.2 0x004C0170 PC1.1 0x004B84D0 PC1.0 0x004B8630 XB1.0 ?.
    TESLandTexture* GetMainTexture(UInt8 acBlock, UInt16 asVertIndex);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004C3540 XB1.2.1 0x821FBA70 PC1.2 0x004C3550 PC1.1 0x004B9B70 PC1.0 0x004B9CD0 XB1.0 ?.
    bool GetLandNormal(const COORD_DATA& cdata, NiPoint3& aNormal, NiPoint3& aFaceNormal);
protected:
    // Position of a vertex of a quadrant.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004C1DD0 XB1.2.1 0x821F3EF8 PC1.2 0x004C1DE0 PC1.1 0x004B76D0 PC1.0 0x004B7820 XB1.0 ?.
    void GetVertex(SInt32 iblock, SInt32 index, NiPoint3& vert);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004C1E80 XB1.2.1 0x821F4058 PC1.2 0x004C1E90 PC1.1 0x004B77D0 PC1.0 0x004B7930 XB1.0 ?.
    void GetNormal(SInt32 iblock, SInt32 index, NiPoint3& norm);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004C44C0 XB1.2.1 0x821FDBB0 PC1.2 0x004C44D0 PC1.1 0x004BABC0 PC1.0 0x004BAD30 XB1.0 ?.
    bool GetLandHeight(const COORD_DATA& info, float& height);
    // Frees the landscape data.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004C6280 XB1.2.1 0x821F5D28 PC1.2 0x004C6290 PC1.1 0x004BD110 PC1.0 0x004BD2F0 XB1.0 ?.
    bool UnLoadVertices();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004C8680 XB1.2.1 0x821F6A48 PC1.2 0x004C8690 PC1.1 0x004BF540 PC1.0 0x004BF740 XB1.0 ?.
    virtual void Save();
    // Prepare the data for saving.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004C8210 XB1.2.1 0x821FC920 PC1.2 0x004C8220 PC1.1 0x004BF040 PC1.0 0x004BF240 XB1.0 ?.
    bool ForceGoodNormals();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004C0290 XB1.2.1 0x821F9998 PC1.2 0x004C0270 PC1.1 0x004B8780 PC1.0 0x004B88E0 XB1.0 ?.
    void AdjustTextureArrays();
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004C7090 XB1.2.1 0x821F46A8 PC1.2 0x004C70A0 PC1.1 0x004BDEB0 PC1.0 0x004BE090 XB1.0 ?.
    virtual bool Load(TESFile* pFile);
    // Builds the MPCD block.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004C2230 XB1.2.1 0x821F7C10 PC1.2 0x004C2240 PC1.1 0x004BC570 PC1.0 0x004BC740 XB1.0 ?.
    bool ReadMoppCodeFromBuffer(char* apBuffer, UInt32 aiBufferSize, hkMoppCode** apOutCode);
    // Grid coordinates from the loaded data or the cell.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004BF020 XB1.2.1 0x821F3D88 PC1.2 0x004BEF60 PC1.1 0x004B5FD0 PC1.0 0x004B60F0 XB1.0 ?.
    SInt32 GetCellX();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004BF040 XB1.2.1 0x821F3DD8 PC1.2 0x004BEF80 PC1.1 0x004B5FF0 PC1.0 0x004B6110 XB1.0 ?.
    SInt32 GetCellY();
    // Whether a world position, offset by the land corner, is inside a bounds rectangle.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004C1080 XB1.2.1 ? PC1.2 0x004C1060 PC1.1 0x004B6FE0 PC1.0 0x004B7130 XB1.0 ?.
    bool VertexInRect(tagRECT* apRect, const NiPoint3& aPoint);
    // Recomputes per-vertex normals for the land quads, optionally clipped to bounds.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004C1170 XB1.2.1 0x821FCD40 PC1.2 0x004C1150 PC1.1 0x004B70C0 PC1.0 0x004B7210 XB1.0 ?.
    void InvalidateNormals(tagRECT* apInvalidateRect);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004BF270 XB1.2.1 ? PC1.2 0x004BF160 PC1.1 0x004B6510 PC1.0 0x004B6660 XB1.0 ?.
    void SetTexturePercent(UInt8 quad, UInt16 pos, UInt16 layer, float opacity);
    // Removes a layer from a quadrant, shifting the later layers and their opacities down.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004BF2F0 XB1.2.1 0x821F9E80 PC1.2 0x004BF1E0 PC1.1 0x004B6590 PC1.0 0x004B66E0 XB1.0 ?.
    void RemoveTextureFromArrays(UInt8 acBlock, UInt16 asRemoveIndex);
    // Swaps the base texture of a quadrant with one of its layer textures and refills that layer's opacity.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004BF440 XB1.2.1 0x821FA008 PC1.2 0x004BF330 PC1.1 0x004B66F0 PC1.0 0x004B6840 XB1.0 ?.
    void SetNewDefaultTexture(UInt8 quad, UInt16 layer);
    // Sum of a layer's opacity over every vertex of a quadrant.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004BF550 XB1.2.1 0x821FA2A8 PC1.2 0x004BF440 PC1.1 0x004B68D0 PC1.0 0x004B6A20 XB1.0 ?.
    float GetTextureUsePercent(UInt8 quad, UInt16 layer);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004C4630 XB1.2.1 ? PC1.2 0x004C4640 PC1.1 0x004BACF0 PC1.0 0x004BAE70 XB1.0 ?.
    NiPoint2 GetMinMaxBlockHeight(SInt32 iblock);
    // World position of a vertex of a quadrant, using the grid position of the land unless one is given.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004C0530 XB1.2.1 0x821FA858 PC1.2 0x004C0510 PC1.1 0x004B6EB0 PC1.0 0x004B7000 XB1.0 ?.
    NiPoint3 GetVertexLocation(UInt8 acBlock, UInt16 asVertIndex, SInt32* apCellX, SInt32* apCellY);
    // Lowest and highest vertex heights of the land, found on first use.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004C46B0 XB1.2.1 0x821FDCF8 PC1.2 0x004C46C0 PC1.1 0x004BAD80 PC1.0 0x004BAF00 XB1.0 ?.
    NiPoint2 GetMinMaxLandHeight();
    // Opacity left for the base texture at a vertex.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004BF160 XB1.2.1 0x821F9810 PC1.2 0x004BF050 PC1.1 - PC1.0 - XB1.0 ?.
    float GetDefaultTexturePercent(UInt8 acBlock, UInt16 asVertIndex);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESLandTexture* GetDefaultTexture(UInt8 acBlock);
    // Name src: OR PDB
    static TESLandTexture* GetDefaultTexture();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESLandTexture* GetTexture(UInt8 acBlock, UInt16 asTexIndex);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004BF210 XB1.2.1 ? PC1.2 0x004BF100 PC1.1 - PC1.0 - XB1.0 ?.
    float GetTexturePercent(UInt8 acBlock, UInt16 asVertIndex, UInt16 asTexIndex);

    // Byte of the per-vertex data under a position; 0 when off the land.
    // Name src: OR PDB. Args & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x004C3C50 XB1.2.1 0x821FD018 PC1.2 0x004C3C60 PC1.1 0x004BA250 PC1.0 0x004BA3C0 XB1.0 ?.
    bool IsNormalSet(const NiPoint3& apPos);
    // Name src: OR PDB
    bool IsNormalSet(SInt32, SInt32);
    // Value of the vertex map of a quadrant; 0 without one or near the border.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004C1030 XB1.2.1 0x821FB9A0 PC1.2 0x004C1010 PC1.1 0x004B9B20 PC1.0 0x004B9C80 XB1.0 ?.
    TESGrassAreaParam**GetGrassParameters(SInt32 aiBlock, SInt32 aiVert);
    // World position of the land corner. Names unknown.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004BF060 XB1.2.1 0x821F3E28 PC1.2 0x004BEFA0 PC1.1 0x004B6010 PC1.0 0x004B6130 XB1.0 ?.
    float GetWorldCellX();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004BF0A0 XB1.2.1 0x821F3E90 PC1.2 0x004BEFE0 PC1.1 0x004B6050 PC1.0 0x004B6170 XB1.0 ?.
    float GetWorldCellY();

    // Data flags.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsLandAltered();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004BF150 XB1.2.1 ? PC1.2 F0x00565D00 PC1.1 F0x00559720 PC1.0 F0x00559D70 XB1.0 ?.
    bool IsLoaded();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void MarkLoaded(bool loaded);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool HasGoodNormals();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetGoodNormals(bool abVal);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetLandRemapped();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetLandRemapped(bool abVal);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetGoodMopp(bool abVal);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESWorldSpace* GetWorldSpace();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiNode* GetQuadLandNode(SInt32 aiBlock);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESObjectCELL* GetParentCell() { return (TESObjectCELL*)pParentCell; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool HasVertices();
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPoint3** GetNormalArray() { return this->pLoadedData ? this->pLoadedData->ppNormals : 0; }

private:
    OBJ_LAND Data;                    // 1C. Name src: OR PDB
    TESObjectCELL* pParentCell;           // 20. Name src: OR PDB
    LoadedLandData* pLoadedData;     // 24. Name src: OR PDB
    // GLOBAL PC1.2.1 0x00B35BB8 XB1.2.1 ? PC1.2 0x00B35BB8 PC1.1 0x00AF31E0 PC1.0 0x00ADB030 XB1.0 ?. Name src: OR PDB
    static NiPoint3* ppDefVertexBLOCK[4];
    // GLOBAL PC1.2.1 0x00B35BCC XB1.2.1 ? PC1.2 0x00B35BCC PC1.1 0x00AF3204 PC1.0 0x00ADB054 XB1.0 ?. Name src: OR PDB
    static NiColorA* pDefColorBLOCK;
    // GLOBAL PC1.2.1 0x00B35BD0 XB1.2.1 ? PC1.2 0x00B35BD0 PC1.1 0x00AF3208 PC1.0 0x00ADB058 XB1.0 ?. Name src: OR PDB
    static NiPoint3* pDefNormalBLOCK;
    // GLOBAL PC1.2.1 0x00B35BD4 XB1.2.1 ? PC1.2 0x00B35BD4 PC1.1 0x00AF320C PC1.0 0x00ADB05C XB1.0 ?. Name src: OR PDB
    static NiPoint2* pDefTextureBLOCK;
    // GLOBAL PC1.2.1 0x00B35BD8 XB1.2.1 ? PC1.2 0x00B35BD8 PC1.1 0x00AF3210 PC1.0 0x00ADB060 XB1.0 ?. Name src: OR PDB
    static bool* pDefNormalSetBLOCK;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004C1840 XB1.2.1 0x821F37D8 PC1.2 0x004C1850 PC1.1 0x004BB2D0 PC1.0 0x004BB450 XB1.0 ?.
    static void InitializeStatics();
};

#endif
