// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESPathGridPoint.h).
#ifndef TESSHARED_TESPATHGRIDPOINT_H
#define TESSHARED_TESPATHGRIDPOINT_H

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

// Path grid point.
// Type location src: OR PDB.
// CLASS TESPathGridPoint. Name src: OR PDB
class TESPathGridPoint : public AStarNode
{
public:
    // FUNCTION PC1.2.1 0x004E7DF0 XB1.2.1 0x82229300 PC1.2 0x004E7C60 PC1.1 0x004DDC80 PC1.0 0x004DDEA0 XB1.0 ?.
    TESPathGridPoint();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004E7DE0 XB1.2.1 ? PC1.2 F0x006D06E0 PC1.1 F0x004B5C20 PC1.0 F0x004DDE20 XB1.0 ?.
    BSSimpleList<TESPathGridPoint*>* GetConnections();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004BEF40 XB1.2.1 ? PC1.2 F0x004E7C30 PC1.1 F0x004B5C10 PC1.0 F0x004DDE10 XB1.0 ?.
    const NiPoint3& GetCoord();
    // Collects the points within a radius.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004E80B0 XB1.2.1 0x82229600 PC1.2 0x004E7F20 PC1.1 0x004DDEC0 PC1.0 0x004DE0E0 XB1.0 ?.
    void GetConnectedPoints(float afRadius, BSSimpleList<TESPathGridPoint*>* apList);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E7F80 XB1.2.1 ? PC1.2 0x004E7DF0 PC1.1 0x004DDE00 PC1.0 0x004DE020 XB1.0 ?.
    bool IsConnectedTo(TESPathGridPoint* apPoint);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004BEF50 XB1.2.1 ? PC1.2 F0x004E7C40 PC1.1 F0x004DDBF0 PC1.0 F0x005104C0 XB1.0 ?.
    void SetCoord(const NiPoint3& arCoord);
    // FUNCTION PC1.2.1 0x004E8200 XB1.2.1 0x82229438 PC1.2 0x004E8070 PC1.1 0x004DDFC0 PC1.0 0x004DE1E0 XB1.0 ?.
    ~TESPathGridPoint();
    // Detaches the debug geometry of the point.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004E8190 XB1.2.1 0x82229BC8 PC1.2 0x004E8000 PC1.1 0x004DDF50 PC1.0 0x004DE170 XB1.0 ?.
    void ClearPoint3D();
    // Search flag of the point. Names unknown.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004E8040 XB1.2.1 ? PC1.2 0x004E7EB0 PC1.1 0x004DDC10 PC1.0 0x004DDE30 XB1.0 ?.
    bool IsPreferredPoint();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004E8060 XB1.2.1 ? PC1.2 0x004E7ED0 PC1.1 0x004DDC30 PC1.0 0x004DDE50 XB1.0 ?.
    void SetPreferredPoint(bool abVal);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004E7FB0 XB1.2.1 0x822294C0 PC1.2 0x004E7E20 PC1.1 0x004DDE30 PC1.0 0x004DE050 XB1.0 ?.
    void BreakInterGridConnection(const NiPoint3& aCoord);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E82E0 XB1.2.1 0x82229720 PC1.2 0x004E8150 PC1.1 0x004DE080 PC1.0 0x004DE2A0 XB1.0 ?.
    void DrawPoint(class TESPathGrid* apParentGrid, bool abDrawAllConnect);
#ifdef VIBLIVION
    static void Shutdown();
#endif

private:
    // GLOBAL PC1.2.1 0x00B36080 XB1.2.1 ? PC1.2 0x00B36080 PC1.1 0x00AF3880 PC1.0 0x00ADB5A8 XB1.0 ?. Name src: OR PDB
    static UInt32 iGridPointCount;
    // GLOBAL PC1.2.1 0x00B36084 XB1.2.1 ? PC1.2 0x00B36084 PC1.1 0x00AF38C0 PC1.0 0x00ADB5B0 XB1.0 ?. Name src: OR PDB
    static NiPointer<NiTriShape> spNormalPointTri;
    // GLOBAL PC1.2.1 0x00B36088 XB1.2.1 ? PC1.2 0x00B36088 PC1.1 0x00AF38AC PC1.0 0x00ADB5AC XB1.0 ?. Name src: OR PDB
    static NiPointer<NiTriShape> spPreferredPointTri;

    NiPoint3 PointCoord;                        // 14. Name src: OR PDB
    BSSimpleList<TESPathGridPoint*> ConnectList;   // 20. Name src: OR PDB
    NiNode* pPointNode;                         // 28. Name src: OR PDB
};

#endif // TESSHARED_TESPATHGRIDPOINT_H
