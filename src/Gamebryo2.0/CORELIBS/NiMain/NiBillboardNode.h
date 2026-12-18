// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h).
#ifndef GAMEBRYO_NIBILLBOARDNODE_H
#define GAMEBRYO_NIBILLBOARDNODE_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiCullingProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLODData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include <stddef.h>

// Type location src: OR PDB.
// CLASS NiBillboardNode. Name src: EXE
class NiBillboardNode : public NiNode
{
    friend class TESObjectTREE;
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00722490 XB1.2.1 0x826170A0 PC1.2 0x008EDDB0 PC1.1 0x00741170 PC1.0 0x00741300 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x004BA390 XB1.2.1 0x821EEC98 PC1.2 0x004BA0F0 PC1.1 0x004B10D0 PC1.0 0x004B1290 XB1.0 ?.
    NiDeclareRTTI;
    // FUNCTION PC1.2.1 0x004BA360 XB1.2.1 0x821EEBE0 PC1.2 0x004BA0C0 PC1.1 0x004B10A0 PC1.0 0x004B1260 XB1.0 ?.
    NiBillboardNode();

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007223E0 XB1.2.1 0x82617020 PC1.2 0x008EDD00 PC1.1 0x007410D0 PC1.0 0x00741260 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiStream::GetVersion(10,0,1,2) -> 0x0A000102; NiStream::GetVersion(4,2,0,3) -> 0x04020003; +SetUpdateControllers(true);).
    // FUNCTION PC1.2.1 0x00722510 XB1.2.1 0x82617120 PC1.2 0x008EDE30 PC1.1 0x007411F0 PC1.0 0x00741380 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007225B0 XB1.2.1 0x826171E0 PC1.2 0x008EDED0 PC1.1 0x00741290 PC1.0 0x00741420 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00721A60 XB1.2.1 0x82616508 PC1.2 0x008ED380 PC1.1 0x00740820 PC1.0 0x007409B0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007225F0 XB1.2.1 0x82617240 PC1.2 0x008EDF10 PC1.1 0x007412D0 PC1.0 0x00741460 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);

    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007219C0 XB1.2.1 0x826164B8 PC1.2 0x008ED2F0 PC1.1 0x00740790 PC1.0 0x00740920 XB1.0 ?.
    virtual void UpdateDownwardPass(NiTime fTime, bool bUpdateControllers);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007219F0 XB1.2.1 0x82616420 PC1.2 0x008ED320 PC1.1 0x007407C0 PC1.0 0x00740950 XB1.0 ?.
    virtual void UpdateSelectedDownwardPass(NiTime fTime);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00721A20 XB1.2.1 0x82616468 PC1.2 0x008ED350 PC1.1 0x007407F0 PC1.0 0x00740980 XB1.0 ?.
    virtual void UpdateRigidDownwardPass(NiTime fTime);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00722340 XB1.2.1 0x82616FB8 PC1.2 0x008EDC60 PC1.1 0x00741070 PC1.0 0x00741200 XB1.0 ?.
    virtual void UpdateWorldBound();
protected:
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00722320 XB1.2.1 0x82616F70 PC1.2 0x008EDC40 PC1.1 0x00741050 PC1.0 0x007411E0 XB1.0 ?.
    virtual void OnVisible(NiCullingProcess& kCuller);
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x007416F0 XB1.2.1 ? PC1.2 F0x008EF870 PC1.1 F0x007E6E90 PC1.0 F0x007E6CF0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00721A50 XB1.2.1 ? PC1.2 F0x0090B120 PC1.1 F0x007E46A0 PC1.0 F0x007E6D00 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);

    // Type location src: OR PDB.
    enum FaceMode
    {
        ALWAYS_FACE_CAMERA,
        ROTATE_ABOUT_UP,
        RIGID_FACE_CAMERA,
        ALWAYS_FACE_CENTER,
        RIGID_FACE_CENTER,
        BSROTATE_ABOUT_UP // Bethesda addition (mode 5)
    };

    enum
    {
        FACE_MODE_MASK = 0x0007,
        FACE_MODE_POS = 0,
        UPDATECONTROLLERS_MASK = 0x0008
    };

    // Deprecated flags (Gamebryo 1.2.2.6 NiBillboardNode.h), used by the NIF conversion in LoadBinary.
    enum
    {
        MAX_POS = 11
    };

protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBit(bool bVal, UInt16 uMask);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetBit(UInt16 uMask) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetField(UInt16 uVal, UInt16 uMask, UInt16 uPos);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetField(UInt16 uMask, UInt16 uPos) const;
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMode(FaceMode eMode);
protected:
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetUpdateControllers(bool bUpdate);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetUpdateControllers() const;
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    FaceMode GetMode() const;
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00721A90 XB1.2.1 0x82616570 PC1.2 0x008ED3B0 PC1.1 0x00740850 PC1.0 0x007409E0 XB1.0 ?.
    static char* GetViewerString(const char* pcPrefix, FaceMode eMode);

protected:
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00721B70 XB1.2.1 0x82616898 PC1.2 0x008ED490 PC1.1 0x00740930 PC1.0 0x00740AC0 XB1.0 ?.
    void RotateToCamera(const NiCamera* pkCamera);
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007217C0 XB1.2.1 0x82616650 PC1.2 0x008ED0F0 PC1.1 0x00740590 PC1.0 0x00740720 XB1.0 ?.
    bool RotateToCenter(const NiCamera* pkCamera,
        const NiPoint3& kWorldTranslate, NiPoint3& kCamD, NiPoint3& kCamU,
        NiPoint3& kCamR);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiBillboardNode* dest, NiCloningProcess& cloning);

    union
    {
        UInt16 m_uFlags;                   // DC. Name src: OR PDB
        UInt8 m_aucDC[2];  // Name src: inferred
    };
    NiTime m_fSavedTime;                // E0. Name src: Gamebryo 1.2.2.6
};

#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.inl"

#endif
