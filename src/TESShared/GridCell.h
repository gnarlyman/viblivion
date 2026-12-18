// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/GridCell.h).
#ifndef TESSHARED_GRIDCELL_H
#define TESSHARED_GRIDCELL_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "TESShared/GridArray.h"
#include "Types.h"

// CLASS GridCellArray. Name src: EXE
class TESObjectCELL;
class TESWater;
class NiNode;
class BSRenderedTexture;

// One slot of the loaded cell grid.
// Type location src: OR PDB.
struct GridCell
{
    TESObjectCELL* pCell;           // 00. Name src: OR PDB
    TESWater* pWater;               // 04. Name src: OR PDB
};

// Type location src: OR PDB.
class GridCellArray : public GridArray
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00483320 XB1.2.1 ? PC1.2 0x00483140 PC1.1 0x0047B330 PC1.0 0x0047B470 XB1.0 ?.
    static void FixGridsToLoadINISetting();
    // FUNCTION PC1.2.1 0x00483460 XB1.2.1 0x821ADE08 PC1.2 0x00483280 PC1.1 0x0047B450 PC1.0 0x0047B590 XB1.0 ?.
    virtual ~GridCellArray();
    // FUNCTION PC1.2.1 0x00483350 XB1.2.1 0x821ADC90 PC1.2 0x00483170 PC1.1 0x0047B350 PC1.0 0x0047B490 XB1.0 ?.
    GridCellArray();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00482080 XB1.2.1 0x821ADF20 PC1.2 0x00481EA0 PC1.1 0x0047AD60 PC1.0 0x0047AEA0 XB1.0 ?.
    virtual void Init();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004821E0 XB1.2.1 0x821ADFB0 PC1.2 0x00482000 PC1.1 0x0047AD70 PC1.0 0x0047AEB0 XB1.0 ?.
    virtual void KillAll();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00482090 XB1.2.1 0x821AE020 PC1.2 0x00481EB0 PC1.1 0x0047AD90 PC1.0 0x0047AED0 XB1.0 ?.
    virtual bool SetCenter(SInt32 aiX, SInt32 aiY);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00482200 XB1.2.1 0x821AE0E8 PC1.2 0x00482020 PC1.1 0x0047ADF0 PC1.0 0x0047AF30 XB1.0 ?.
    virtual void Detach(UInt32 aiX, UInt32 aiY);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00482240 XB1.2.1 0x821AE148 PC1.2 0x00482060 PC1.1 0x0047AE30 PC1.0 0x0047AF70 XB1.0 ?.
    virtual void ClearItem(UInt32 aiX, UInt32 aiY);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00482260 XB1.2.1 0x821AE170 PC1.2 0x00482080 PC1.1 0x0047AE50 PC1.0 0x0047AF90 XB1.0 ?.
    virtual void MoveItem(UInt32 aiX1, UInt32 aiY1, UInt32 aiX2, UInt32 aiY2);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004822A0 XB1.2.1 0x821AE1C8 PC1.2 0x004820C0 PC1.1 0x0047AE90 PC1.0 0x0047AFD0 XB1.0 ?.
    virtual void SwapItem(UInt32 aiX1, UInt32 aiY1, UInt32 aiX2, UInt32 aiY2);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00482670 XB1.2.1 0x821AE430 PC1.2 0x00482490 PC1.1 0x0047B2B0 PC1.0 0x0047B3F0 XB1.0 ?.
    void ClearCanopyShadowMaskTexture();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004824C0 XB1.2.1 0x8215FE10 PC1.2 0x004822E0 PC1.1 0x0047B0A0 PC1.0 0x0047B1E0 XB1.0 ?.
    void ShowLandBorders(bool abShow);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004823D0 XB1.2.1 0x821AE310 PC1.2 0x004821F0 PC1.1 0x0047AFC0 PC1.0 0x0047B100 XB1.0 ?.
    void UpdateManagedNodes(NiTime afTime);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00482470 XB1.2.1 ? PC1.2 0x00482290 PC1.1 0x0047B060 PC1.0 0x0047B1A0 XB1.0 ?.
    void RunAnimations();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00482600 XB1.2.1 ? PC1.2 0x00482420 PC1.1 0x0047B240 PC1.0 0x0047B380 XB1.0 ?.
    void ToggleCollisionGeometry();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00482530 XB1.2.1 ? PC1.2 0x00482350 PC1.1 0x0047B100 PC1.0 0x0047B240 XB1.0 ?.
    void ClearItemForCell(TESObjectCELL* apCell);
    // Turns the canopy shadows on for the loaded cells.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004826F0 XB1.2.1 0x821AE4C0 PC1.2 0x00482510 PC1.1 0x0047B560 PC1.0 0x0047B6A0 XB1.0 ?.
    void RecreateCanopyShadowMaskTexture();
    // Slot of the loaded cell at a grid position.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00482150 XB1.2.1 ? PC1.2 0x00481F70 PC1.1 0x0047ACD0 PC1.0 0x0047AE10 XB1.0 ?.
    GridCell* Get(UInt32 aiX, UInt32 aiY);
    // Puts a cell in a grid slot, or clears the slot when null.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00482170 XB1.2.1 ? PC1.2 0x00481F90 PC1.1 0x0047ACF0 PC1.0 0x0047AE30 XB1.0 ?.
    void Set(UInt32 aiX, UInt32 aiY, TESObjectCELL* apCell);
    // Name src: OR PDB
    void Set(UInt32, UInt32, GridCell*);
    // Attaches the cell in a grid slot to a scene root and updates its water.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00482390 XB1.2.1 ? PC1.2 0x004821B0 PC1.1 0x0047AF80 PC1.0 0x0047B0C0 XB1.0 ?.
    void AttachToWorld(NiNode* apRoot, UInt32 aiX, UInt32 aiY);
    // Whether the cell at a grid position is attached.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004821B0 XB1.2.1 ? PC1.2 0x00481FD0 PC1.1 0x0047AD30 PC1.0 0x0047AE70 XB1.0 ?.
    bool GetAttached(UInt32 aiX, UInt32 aiY);
    // Attaches the land of every loaded cell once and sets up its mopp.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00482310 XB1.2.1 0x821AE268 PC1.2 0x00482130 PC1.1 0x0047AF00 PC1.0 0x0047B040 XB1.0 ?.
    void AttachAllLand3D();

protected:
    GridCell* pGridCellA;               // 10. Name src: OR PDB
    NiPoint3 WorldCenter;               // 14. Name src: OR PDB
    bool bLandAttached; // 20. Name src: OR PDB
    NiPointer<BSRenderedTexture> spTexRendered; // 24. Name src: OR PDB
public:
    static bool GetRecreateCanopyShadowMaskTexture();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetRecreateCanopyShadowMaskTexture(bool abRecreate) { bRecreateCanopyShadowMaskTexture = abRecreate; }
protected:
    // GLOBAL PC1.2.1 0x00B06A28 XB1.2.1 0x82A6E972 PC1.2 0x00B06A28 PC1.1 0x00AC8544 PC1.0 0x00AB2F44 XB1.0 ?. Name src: OR PDB
    static bool bRecreateCanopyShadowMaskTexture;
};

#endif
