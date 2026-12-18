// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiMeshParticleSystem.h).
#ifndef GAMEBRYO_NIMESHPARTICLESYSTEM_H
#define GAMEBRYO_NIMESHPARTICLESYSTEM_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShader.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"

class NiCullingProcess;

class NiPropertyState;

class NiGeometryData;

class NiStream;

class NiRenderer;

class NiCloningProcess;

class NiDynamicEffectState;

class NiObject;

// Type location src: OR PDB.
// CLASS NiMeshParticleSystem. Name src: EXE
class NiMeshParticleSystem : public NiParticleSystem
{
protected:
    // FUNCTION PC1.2.1 F0x0074ECF0 XB1.2.1 ? PC1.2 F0x0090F550 PC1.1 F0x00730220 PC1.0 F0x00730430 XB1.0 ?.
    NiMeshParticleSystem() throw();
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074ECB0 XB1.2.1 0x826489A8 PC1.2 0x00914180 PC1.1 0x00763FF0 PC1.0 0x00764130 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0074EC30 XB1.2.1 0x826487A0 PC1.2 0x00914100 PC1.1 0x00763F70 PC1.0 0x007640B0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074EC40 XB1.2.1 0x82648928 PC1.2 0x00914110 PC1.1 0x00763F80 PC1.0 0x007640C0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0074E7C0 XB1.2.1 0x82648380 PC1.2 0x00913C90 PC1.1 0x00763B30 PC1.0 0x00763C70 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074E870 XB1.2.1 0x82648360 PC1.2 0x00913D40 PC1.1 0x00763BD0 PC1.0 0x00763D10 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074E880 XB1.2.1 0x82648368 PC1.2 0x00913D50 PC1.1 0x00763BE0 PC1.0 0x00763D20 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074E890 XB1.2.1 0x82648370 PC1.2 0x00913D60 PC1.1 0x00763BF0 PC1.0 0x00763D30 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074E8A0 XB1.2.1 0x82648378 PC1.2 0x00913D70 PC1.1 0x00763C00 PC1.0 0x00763D40 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0074EBE0 XB1.2.1 0x82648A20 PC1.2 0x009140B0 PC1.1 0x00764030 PC1.0 0x00764170 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiMeshPSysData::IsKindOf; +&; +::ms_RTTI).
    // FUNCTION PC1.2.1 0x0074E9F0 XB1.2.1 0x82648648 PC1.2 0x00913EC0 PC1.1 0x00763D30 PC1.0 0x00763E70 XB1.0 ?.
    virtual void SetSelectiveUpdateFlags(bool& bSelectiveUpdate,
        bool bSelectiveUpdateTransforms, bool& bRigid);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiPSysUpdateCtlr::IsKindOf; +&; +::ms_RTTI).
    // FUNCTION PC1.2.1 0x0074E8B0 XB1.2.1 0x82648450 PC1.2 0x00913D80 PC1.1 0x00763C10 PC1.0 0x00763D50 XB1.0 ?.
    virtual void UpdateDownwardPass(NiTime fTime, bool bUpdateControllers);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074E7A0 XB1.2.1 0x82648320 PC1.2 0x00913C70 PC1.1 0x00763B10 PC1.0 0x00763C50 XB1.0 ?.
    virtual void UpdateSelectedDownwardPass(NiTime fTime);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual void UpdateRigidDownwardPass(NiTime fTime);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiMeshPSysData::IsKindOf; +&; +::ms_RTTI).
    // FUNCTION PC1.2.1 0x0074E980 XB1.2.1 0x826485A0 PC1.2 0x00913E50 PC1.1 0x00763CC0 PC1.0 0x00763E00 XB1.0 ?.
    virtual void UpdatePropertiesDownward(NiPropertyState* pkParentState);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiMeshPSysData::IsKindOf; +&; +::ms_RTTI).
    // FUNCTION PC1.2.1 0x0074E9B0 XB1.2.1 0x826485E8 PC1.2 0x00913E80 PC1.1 0x00763CF0 PC1.0 0x00763E30 XB1.0 ?.
    virtual void UpdateEffectsDownward(NiDynamicEffectState* pkParentState);
protected:
    // Name & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0074EA30 XB1.2.1 0x826486B0 PC1.2 0x00913F00 PC1.1 0x00763D70 PC1.0 0x00763EB0 XB1.0 ?.
    virtual void UpdateWorldData();
    // Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiMeshPSysData::IsKindOf; +&; +::ms_RTTI).
    // FUNCTION PC1.2.1 0x0074EAA0 XB1.2.1 0x82648740 PC1.2 0x00913F70 PC1.1 0x00763DE0 PC1.0 0x00763F20 XB1.0 ?.
    virtual void UpdateWorldBound();
public:
    // Name & args & locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0074E9E0 XB1.2.1 0x82648630 PC1.2 0x00913EB0 PC1.1 0x00763D20 PC1.0 0x00763E60 XB1.0 ?.
    virtual void OnVisible(NiCullingProcess& kCuller);
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0074EAD0 XB1.2.1 0x826487B0 PC1.2 0x00913FA0 PC1.1 0x00763E20 PC1.0 0x00763F60 XB1.0 ?.
    virtual void PurgeRendererData(NiRenderer* pkRenderer);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0074E790 XB1.2.1 0x82648318 PC1.2 0x00913C60 PC1.1 0x00763B00 PC1.0 0x00763C40 XB1.0 ?.
    virtual void SetModelData(NiGeometryData* pkModelData);

protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiMeshParticleSystem* destination,
        NiCloningProcess& cloning);

    NiTime m_fTime;                 // F0. Name src: Gamebryo 1.2.2.6
    bool m_bUpdateControllers;      // F4. Name src: Gamebryo 1.2.2.6
};

#endif
