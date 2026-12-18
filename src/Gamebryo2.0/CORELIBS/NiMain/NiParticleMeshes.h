// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiParticleMeshes.h).
#ifndef GAMEBRYO_NIPARTICLEMESHES_H
#define GAMEBRYO_NIPARTICLEMESHES_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiParticles.h"

// Type location src: OR PDB.
// CLASS NiParticleMeshes. Name src: EXE
class NiParticleMeshes : public NiParticles
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00740680 XB1.2.1 0x8263B458 PC1.2 0x0090CA50 PC1.1 0x007E5EC0 PC1.0 0x007E5D30 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiParticleMeshes();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00740620 XB1.2.1 0x8263B4D0 PC1.2 0x0090C9F0 PC1.1 0x007E5E80 PC1.0 0x007E5CF0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007408A0 XB1.2.1 0x8263B4E0 PC1.2 0x0090CC40 PC1.1 0x007E60F0 PC1.0 0x007E5F10 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name src: Gamebryo 2.3.0.1. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00740630 XB1.2.1 0x8263B440 PC1.2 0x0090CA00 PC1.1 0x007E5E90 PC1.0 0x007E5D00 XB1.0 ?.
    virtual void UpdateDownwardPass(NiTime fTime, bool bUpdateControllers);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007407C0 XB1.2.1 0x8263B5F0 PC1.2 0x0090CB60 PC1.1 0x007E6010 PC1.0 0x007E5E30 XB1.0 ?.
    virtual void SetSelectiveUpdateFlags(bool& bSelectiveUpdate,
        bool bSelectiveUpdateTransforms, bool& bRigid);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00740800 XB1.2.1 0x8263B658 PC1.2 0x0090CBA0 PC1.1 0x007E6050 PC1.0 0x007E5E70 XB1.0 ?.
    virtual void UpdatePropertiesDownward(NiPropertyState* parentState);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00740830 XB1.2.1 0x8263B6A0 PC1.2 0x0090CBD0 PC1.1 0x007E6080 PC1.0 0x007E5EA0 XB1.0 ?.
    virtual void UpdateEffectsDownward(NiDynamicEffectState* parentState);
    // Name & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00740720 XB1.2.1 0x8263B548 PC1.2 0x0090CAC0 PC1.1 0x007E5F80 PC1.0 0x007E5DA0 XB1.0 ?.
    virtual void UpdateWorldData();
    // Name src: Gamebryo 2.3.0.1. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00740860 XB1.2.1 0x8263B6E8 PC1.2 0x0090CC00 PC1.1 0x007E60B0 PC1.0 0x007E5ED0 XB1.0 ?.
    virtual void OnVisible(NiCullingProcess& kCuller);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00740870 XB1.2.1 0x8263B700 PC1.2 0x0090CC10 PC1.1 0x007E60C0 PC1.0 0x007E5EE0 XB1.0 ?.
    virtual void PurgeRendererData(NiRenderer* renderer);
    // Name src: EXE. Args src: OR PDB. Body src: Gamebryo 1.2.2.6 (m_RTTI -> ms_RTTI).
    // FUNCTION PC1.2.1 0x00740930 XB1.2.1 0x8263B768 PC1.2 0x0090CCD0 PC1.1 0x007E6170 PC1.0 0x007E5F90 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~NiParticleMeshes();
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00740660 XB1.2.1 0x8263B450 PC1.2 0x0090CA30 PC1.1 0x007E5EB0 PC1.0 0x007E5D20 XB1.0 ?.
    virtual void UpdateSelectedDownwardPass(NiTime fTime);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x00740660 XB1.2.1 ? PC1.2 F0x0090CA30 PC1.1 F0x007E5EB0 PC1.0 F0x007E5D20 XB1.0 ?.
    virtual void UpdateRigidDownwardPass(NiTime fTime);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x007406F0 XB1.2.1 ? PC1.2 F0x008E2F70 PC1.1 F0x007E5F60 PC1.0 F0x0072C090 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00719AB0 XB1.2.1 ? PC1.2 F0x008E2F50 PC1.1 F0x007E5F30 PC1.0 F0x0072C060 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00719AA0 XB1.2.1 ? PC1.2 F0x008E54C0 PC1.1 F0x007E5F20 PC1.0 F0x0072C050 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00719AC0 XB1.2.1 ? PC1.2 F0x008E2F60 PC1.1 F0x007E5F40 PC1.0 F0x0072C070 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);

protected:
    NiTime m_fTime;                     // C0. Name src: Gamebryo 1.2.2.6
    bool m_bUpdateControllers;          // C4. Name src: Gamebryo 1.2.2.6
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00717620 XB1.2.1 ? PC1.2 F0x008E54D0 PC1.1 F0x007E5F50 PC1.0 F0x0072C080 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiParticleMeshes* pkDest, NiCloningProcess& kCloning);
};

#endif
