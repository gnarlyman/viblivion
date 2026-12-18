// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBoneLODController.h).
#ifndef GAMEBRYO_NIBONELODCONTROLLER_H
#define GAMEBRYO_NIBONELODCONTROLLER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"

class NiNode;
class NiTriBasedGeom;
class NiSkinInstance;

// Type location src: OR PDB.
// CLASS NiBoneLODController. Name src: EXE
class NiBoneLODController : public NiTimeController
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E9030 XB1.2.1 0x826920D8 PC1.2 0x00983EC0 PC1.1 0x00788C90 PC1.0 0x00788F10 XB1.0 ?.
    static NiObject* CreateObject();
    // Type location src: inferred.
    // CLASS SkinInfo. Name src: Gamebryo 1.2.2.6
    struct SkinInfo
    {
        NiTriBasedGeom* m_pkSkinGeom;  // Name src: Gamebryo 1.2.2.6
        NiPointer<NiSkinInstance> m_spSkinInst;  // Name src: Gamebryo 1.2.2.6
    };

    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E8D00 XB1.2.1 0x82691898 PC1.2 0x00983B90 PC1.1 0x00788960 PC1.0 0x00788BE0 XB1.0 ?.
    NiBoneLODController();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E8D90 XB1.2.1 ? PC1.2 0x00983C20 PC1.1 0x007889F0 PC1.0 0x00788C70 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E8F40 XB1.2.1 0x82691B10 PC1.2 0x00983DD0 PC1.1 0x00788BA0 PC1.0 0x00788E20 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E9BA0 XB1.2.1 0x82692488 PC1.2 0x00984A30 PC1.1 0x007898B0 PC1.0 0x00789B30 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E90A0 XB1.2.1 0x826914B8 PC1.2 0x00983F30 PC1.1 0x00788CF0 PC1.0 0x00788F70 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E9940 XB1.2.1 0x826921A0 PC1.2 0x009847D0 PC1.1 0x00789670 PC1.0 0x007898F0 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E9220 XB1.2.1 0x82691628 PC1.2 0x009840B0 PC1.1 0x00788E60 PC1.0 0x007890E0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E8FC0 XB1.2.1 0x826913F0 PC1.2 0x00983E50 PC1.1 0x00788C20 PC1.0 0x00788EA0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006EA090 XB1.2.1 0x826928E8 PC1.2 0x00984F20 PC1.1 0x00789DF0 PC1.0 0x0078A070 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
protected:
    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (NiTriBasedGeom -> NiObject; +=0; -(NiObject*&); +(NiTriBasedGeom*)).
    // FUNCTION PC1.2.1 0x006E9410 XB1.2.1 0x82691B70 PC1.2 0x009842A0 PC1.1 0x00789040 PC1.0 0x007892C0 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E91F0 XB1.2.1 0x82692120 PC1.2 0x00984080 PC1.1 0x00788E30 PC1.0 0x007890B0 XB1.0 ?.
    virtual void PostLinkObject(NiStream& kStream);
public:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E93E0 XB1.2.1 ? PC1.2 0x00984270 PC1.1 0x00789010 PC1.0 0x00789290 XB1.0 ?.
    virtual void Update(NiTime fTime);
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E8DA0 XB1.2.1 ? PC1.2 0x00983C30 PC1.1 0x00788A00 PC1.0 0x00788C80 XB1.0 ?.
    virtual bool TargetIsRequiredType() const;
public:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EA160 XB1.2.1 0x82692B90 PC1.2 0x00984FF0 PC1.1 0x00789EE0 PC1.0 0x0078A160 XB1.0 ?.
    virtual ~NiBoneLODController();

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E8DD0 XB1.2.1 0x82691968 PC1.2 0x00983C60 PC1.1 0x00788A20 PC1.0 0x00788CA0 XB1.0 ?.
    bool SetBoneLOD(SInt32 iLOD);
protected:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E9F60 XB1.2.1 0x826929D0 PC1.2 0x00984DF0 PC1.1 0x00789D00 PC1.0 0x00789F80 XB1.0 ?.
    void CleanUp();

    SInt32 m_iLOD;                         // 3C. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiNumLODs;                    // 40. Name src: Gamebryo 1.2.2.6
    NiTArray<NiTSet<NiNode*>*> m_kBoneArray; // 44. Name src: Gamebryo 1.2.2.6
    NiTArray<NiTSet<SkinInfo*>*> m_kSkinArray; // 54. Name src: Gamebryo 1.2.2.6
    NiTSet<NiTriBasedGeom*> m_kSkinSet;    // 64. Name src: Gamebryo 1.2.2.6

    // GLOBAL PC1.2.1 0x00B24DC4 XB1.2.1 ? PC1.2 0x00B30E78 PC1.1 0x00AE6B04 PC1.0 0x00AD14F4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static SInt32 ms_iGlobalLOD;

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int GetBoneLOD() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetNumberOfBoneLODs() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static int GetGlobalLOD();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetGlobalLOD(int iNewLOD);
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 0x0076F770 XB1.0 ?.
    void CopyMembers(NiBoneLODController* dest, NiCloningProcess& cloning);

public:
    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool FindGeom(NiTriBasedGeom* pkGeom);
};

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoneLODController.inl"

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiBoneLODController::FindGeom(NiTriBasedGeom* pkGeom)
{
    for (unsigned int ui = 0; ui < m_kSkinSet.GetSize(); ui++)
    {
        if (pkGeom == m_kSkinSet.GetAt(ui))
        {
            return true;
        }
    }

    return false;
}

#endif
