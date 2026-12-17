// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/PrecipitationShader.h).
#ifndef GAMEBRYO_PRECIPITATIONSHADER_H
#define GAMEBRYO_PRECIPITATIONSHADER_H

#include "BSShader/BSShader.h"
#include "BSShader/BSShaderManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Types.h"

// Type location src: FNV PDB.
// CLASS PrecipitationShader. Name src: EXE
class PrecipitationShader : public BSShader
{
public:
    // GLOBAL PC1.2.1 0x00B46704 XB1.2.1 0x82A8AE9C PC1.2 0x00BA2284 PC1.1 0x00B6C6D8 PC1.0 0x00B52A54 XB1.0 ?. Name src: FNV PDB
    static NiD3DPassPtr spPass[1];
    // GLOBAL PC1.2.1 0x00B466E0 XB1.2.1 ? PC1.2 0x00BA2260 PC1.1 0x00B6C6B8 PC1.0 0x00B52A34 XB1.0 ?. Name src: FNV PDB
    static NiPointer<NiD3DVertexShader> spVertexShader[4];
    // GLOBAL PC1.2.1 0x00B46708 XB1.2.1 ? PC1.2 0x00BA2288 PC1.1 0x00B6C6D0 PC1.0 0x00B52A4C XB1.0 ?. Name src: FNV PDB
    static NiPointer<NiD3DPixelShader> spPixelShader[2];
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007EEE40 XB1.2.1 0x827094E8 PC1.2 0x007FE0A0 PC1.1 0x00893130 PC1.0 0x00892EA0 XB1.0 ?.
    static BSShaderManager::SDInfo* CreateShader();
    // FUNCTION PC1.2.1 0x007EE800 XB1.2.1 0x82708F18 PC1.2 0x007FDA50 PC1.1 0x00892A90 PC1.0 0x00892800 XB1.0 ?.
    PrecipitationShader();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007EE890 XB1.2.1 0x82708FC0 PC1.2 0x007FDAE0 PC1.1 0x00892B10 PC1.0 0x00892880 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007EF870 XB1.2.1 0x82709C98 PC1.2 0x007FEAD0 PC1.1 0x00893B40 PC1.0 0x008938B0 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* apGeometry);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007EF5C0 XB1.2.1 0x82709940 PC1.2 0x007FE820 PC1.1 0x00893880 PC1.0 0x008935F0 XB1.0 ?.
    virtual bool Initialize();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007EE9C0 XB1.2.1 0x827089B8 PC1.2 0x007FDC20 PC1.1 0x00892C20 PC1.0 0x00892990 XB1.0 ?.
    virtual void CreateConstantMaps();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007EE7E0 XB1.2.1 0x82708968 PC1.2 0x007FDA30 PC1.1 0x00892A70 PC1.0 0x008927E0 XB1.0 ?.
    virtual void ReloadShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007EF670 XB1.2.1 0x82708F00 PC1.2 0x007FE8D0 PC1.1 0x00893920 PC1.0 0x00893690 XB1.0 ?.
    virtual void ClearPassStages();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 F0x007FAA90 XB1.2.1 ? PC1.2 F0x0081A6F0 PC1.1 F0x008A9080 PC1.0 F0x008927C0 XB1.0 ?.
    virtual void LoadShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007EF000 XB1.2.1 0x82708C98 PC1.2 0x007FE260 PC1.1 0x008932C0 PC1.0 0x00893030 XB1.0 ?.
    virtual bool LoadVertexShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007EF1C0 XB1.2.1 0x82708E08 PC1.2 0x007FE420 PC1.1 0x00893470 PC1.0 0x008931E0 XB1.0 ?.
    virtual void LoadPixelShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007EF2F0 XB1.2.1 0x82709688 PC1.2 0x007FE550 PC1.1 0x008935A0 PC1.0 0x00893310 XB1.0 ?.
    virtual bool LoadStagesAndPasses();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007EEBD0 XB1.2.1 0x82709168 PC1.2 0x007FDE30 PC1.1 0x00892E70 PC1.0 0x00892BE0 XB1.0 ?.
    virtual UInt32 SetupTransformations(NiGeometry* geometry, const NiSkinInstance* skin, const NiSkinPartition::Partition* partition, NiGeometryData::RendererData* rendererData, const NiPropertyState* state, const NiDynamicEffectState* effects, const NiTransform& world, const NiBound& worldBound);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007EF6B0 XB1.2.1 0x82709AC8 PC1.2 0x007FE910 PC1.1 0x00893950 PC1.0 0x008936C0 XB1.0 ?.
    UInt32 UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008904B0 XB1.2.1 0x828E48A0 PC1.2 0x007FDAF0 PC1.1 0x00719210 PC1.0 0x0071A4C0 XB1.0 ?.
    virtual SInt32 GetShaderType();
    // FUNCTION PC1.2.1 0x007EE8A0 XB1.2.1 0x82708FD0 PC1.2 0x007FDB00 PC1.1 0x00892B20 PC1.0 0x00892890 XB1.0 ?.
    virtual ~PrecipitationShader();

    NiPoint3 kVelocity;                     // 7C. Name src: FNV PDB
    NiPoint3 kMin;                          // 88. Name src: FNV PDB
    NiPoint3 kMax;                          // 94. Name src: FNV PDB
    NiPoint3 fParams;                       // A0. Name src: FNV PDB
    NiPointer<NiRefObject> spShaderDecl;        // AC. Name src: FNV PDB
    NiColor AmbientColor;                   // B0. Name src: FNV PDB
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x008052A0 XB1.2.1 ? PC1.2 F0x00813390 PC1.1 F0x00891490 PC1.0 F0x008600C0 XB1.0 ?.
    virtual UInt32 PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound);
};

extern float g_fPrecipitationTimer;
#ifdef VIBLIVION
extern float g_fPrecipitationTimerDraw;  // G-134: the frame's draw value (Main.cpp, SkyVisualClock)
#endif

#endif
