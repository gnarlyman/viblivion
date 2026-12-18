// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/BSPlayerDistanceCheckController.h).
#ifndef GAMEBRYO_BSPLAYERDISTANCECHECKCONTROLLER_H
#define GAMEBRYO_BSPLAYERDISTANCECHECKCONTROLLER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"

class NiAVObject;

// Type location src: OR PDB.
// CLASS BSPlayerDistanceCheckController. Name src: EXE
class BSPlayerDistanceCheckController : public NiTimeController
{
public:
    typedef void (__cdecl *DistanceCallback)(NiAVObject* target);

    // FUNCTION PC1.2.1 0x0060E0A0 XB1.2.1 0x827C7B10 PC1.2 0x0060DD40 PC1.1 0x005FDA70 PC1.0 0x005FDB80 XB1.0 ?.
    BSPlayerDistanceCheckController();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0060E0C0 XB1.2.1 ? PC1.2 0x0060DD60 PC1.1 0x005FDAB0 PC1.0 0x005FDBC0 XB1.0 ?.
    void SetCheckDistance(float afDist);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0060E0D0 XB1.2.1 ? PC1.2 0x0060DD70 PC1.1 0x005FDAC0 PC1.0 F0x005116D0 XB1.0 ?.
    void SetCallback(DistanceCallback callback);
    // FUNCTION PC1.2.1 0x0060E0F0 XB1.2.1 0x827C7B80 PC1.2 0x0060DD90 PC1.1 0x005FDAD0 PC1.0 0x005FDBD0 XB1.0 ?.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0060E0E0 XB1.2.1 0x8239F1C8 PC1.2 0x0060DD80 PC1.1 0x005FDA90 PC1.0 0x005FDBA0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0060E120 XB1.2.1 0x8239F138 PC1.2 0x0060DDC0 PC1.1 0x005FDB90 PC1.0 0x005FDC90 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(BSPlayerDistanceCheckController* pkDest, NiCloningProcess& kCloning);
public:
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0060E1C0 XB1.2.1 0x8239F070 PC1.2 0x0060DE60 PC1.1 0x005FDAF0 PC1.0 0x005FDBF0 XB1.0 ?.
    virtual void Update(NiTime time);
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x008B8350 XB1.2.1 0x82680BB0 PC1.2 F0x0097C950 PC1.1 0x00729940 PC1.0 F0x007796E0 XB1.0 ?.
    virtual bool TargetIsRequiredType() const;
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x005FDAA0 PC1.0 0x005FDBB0 XB1.0 ?.
    virtual ~BSPlayerDistanceCheckController() {}

protected:
    float fCheckDistance;           // 3C. Name src: OR PDB
    DistanceCallback pfnCallback;       // 40. Name src: OR PDB
};

#endif
