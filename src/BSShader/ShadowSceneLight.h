// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/ShadowSceneLight.h).
#ifndef GAMEBRYO_SHADOWSCENELIGHT_H
#define GAMEBRYO_SHADOWSCENELIGHT_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPlane.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeom.h"
#include "Types.h"

class NiTriShape;
class BSShaderLightingProperty;

// CLASS ShadowSceneLight. Name src: EXE
class BSCubeMapCamera;
class NiCullingProcess;
// Type location src: FNV PDB.
class ShadowSceneLight : public NiRefObject
{
public:
    // Enum src: OR PDB.
    // Type location src: FNV PDB.
    enum eFrustumCull
    {
        SSL_NONE = 0,
        SSL_POSX = 1,
        SSL_NEGX = 2,
        SSL_POSY = 4,
        SSL_NEGY = 8,
        SSL_POSZ = 16,
        SSL_NEGZ = 32,
        SSL_ALL = 255,
    };
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static inline void* operator new(size_t uiSize) { return FormHeap_Allocate(uiSize); }
    // FUNCTION PC1.2.1 0x007D6060 XB1.2.1 0x826F0278 PC1.2 0x007E5010 PC1.1 0x0086B2A0 PC1.0 0x0086B0D0 XB1.0 ?.
    ShadowSceneLight();
    // FUNCTION PC1.2.1 0x007D54B0 XB1.2.1 0x826ED8E8 PC1.2 0x007E4540 PC1.1 0x0086A760 PC1.0 0x0086A590 XB1.0 ?.
    virtual ~ShadowSceneLight();
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D6390 XB1.2.1 0x826F0C98 PC1.2 0x007E5340 PC1.1 0x0086B5A0 PC1.0 0x0086B3D0 XB1.0 ?.
    void TestFrustumCull(NiCullingProcess& arCuller);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D34C0 XB1.2.1 0x826EEC10 PC1.2 0x007E24C0 PC1.1 0x008688A0 PC1.0 0x008686C0 XB1.0 ?.
    bool FrustumFrustumIntersection(const NiCamera* apCamera1, const NiCamera* apCamera2);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D5B20 XB1.2.1 0x826F0A48 PC1.2 0x007E4BB0 PC1.1 0x0086AD90 PC1.0 0x0086ABC0 XB1.0 ?.
    bool CubeFaceFrustumFrustumIntersection(NiBound aBound, NiCullingProcess& arCuller, UInt16 ausCubeFace);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D4570 XB1.2.1 0x826EF430 PC1.2 0x007E3570 PC1.1 0x00869800 PC1.0 0x00869620 XB1.0 ?.
    void RenderCubeDepthMap(BSCubeMapCamera* apCamera, NiCullingProcess* arCuller);
    // Renders the cube or frustum depth map depending on the light kind.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D59C0 XB1.2.1 ? PC1.2 0x007E4A50 PC1.1 0x0086AC40 PC1.0 0x0086AA70 XB1.0 ?.
    void RenderDepthMap(BSCubeMapCamera* apCamera, NiCullingProcess* apCuller);
    // Resets the cached pass state of every listed geometry's shader property.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D5320 XB1.2.1 0x826ED6C0 PC1.2 0x007E4320 PC1.1 0x0086A590 PC1.0 0x0086A330 XB1.0 ?.
    void ClearRenderPasses();
    // Releases every listed geometry and clears the cursor.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007D6A40 XB1.2.1 0x826F1308 PC1.2 0x007E59F0 PC1.1 0x0086BC60 PC1.0 0x0086BA90 XB1.0 ?.
    void RemoveUnusedGeom();
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D6940 XB1.2.1 0x826F11C0 PC1.2 0x007E58F0 PC1.1 0x0086BB70 PC1.0 0x0086B9A0 XB1.0 ?.
    void RemoveTriGeom(NiAVObject* apEntry);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D46C0 XB1.2.1 0x826EF590 PC1.2 0x007E36C0 PC1.1 0x00869950 PC1.0 0x00869770 XB1.0 ?.
    void RenderFrustumDepthMap(NiCullingProcess* arCuller);
    // Culls the light's geometry list through a culling process.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D2070 XB1.2.1 0x826EDC50 PC1.2 0x007E1070 PC1.1 0x008673E0 PC1.0 0x00867200 XB1.0 ?.
    bool Display(NiCullingProcess* arCuller);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00405AD0 XB1.2.1 ? PC1.2 0x00405AA0 PC1.1 0x00405450 PC1.0 0x00405670 XB1.0 ?.
    NiPointer<NiLight> GetLight();
    // Caches the light position.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C5720 XB1.2.1 ? PC1.2 0x007D4150 PC1.1 0x00864160 PC1.0 0x00864030 XB1.0 ?.
    void SetDynamicPosition(NiPoint3 akPos);
    // Helpers used by ShadowSceneNode. Names unknown.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D2EA0 XB1.2.1 0x826ED0F0 PC1.2 0x007E1EA0 PC1.1 0x00868330 PC1.0 0x00868150 XB1.0 ?.
    bool BoundWithinLightRadius(NiAVObject* apNode, NiLight* apLight);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D5790 XB1.2.1 0x826F0548 PC1.2 0x007E4820 PC1.1 0x0086AA40 PC1.0 0x0086A870 XB1.0 ?.
    void AddTriGeom(NiAVObject* apTriGeom);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D21F0 XB1.2.1 0x826ED038 PC1.2 0x007E11F0 PC1.1 0x00867580 PC1.0 0x008673A0 XB1.0 ?.
    void RemoveAllTriShapes();
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D3370 XB1.2.1 0x826EEAC8 PC1.2 0x007E2370 PC1.1 0x00868760 PC1.0 0x00868580 XB1.0 ?.
    void SetCastShadow(bool abFlag);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D3400 XB1.2.1 0x826EEB60 PC1.2 0x007E2400 PC1.1 0x008687F0 PC1.0 0x00868610 XB1.0 ?.
    void SetLight(NiLight* apLight);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007D5ED0 XB1.2.1 0x826F0AD8 PC1.2 0x007E4F60 PC1.1 0x0086B100 PC1.0 0x0086AF30 XB1.0 ?.
    void InsertUnusedFence();
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D1ED0 XB1.2.1 ? PC1.2 0x007E0EE0 PC1.1 0x008670B0 PC1.0 0x00866E90 XB1.0 ?.
    void SetFadeTarget(float afValue, bool abFlag);
    // Moves the light to a position.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D2280 XB1.2.1 0x826EDE60 PC1.2 0x007E1280 PC1.1 0x00867610 PC1.0 0x00867430 XB1.0 ?.
    void ComputeWeightedShadowLight(BSShaderLightingProperty* apLightingProperty, NiPoint3 aTargetCenter);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C5A10 XB1.2.1 ? PC1.2 0x007D4460 PC1.1 0x008645E0 PC1.0 0x00864330 XB1.0 ?.
    void SetShadowScene(NiAVObject* apObject);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00499310 XB1.2.1 ? PC1.2 0x007D4410 PC1.1 0x00492270 PC1.0 0x004925A0 XB1.0 ?.
    void SetDynamicShadowMap(BSRenderedTexture* apDynamicShadowMap);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSRenderedTexture* GetDynamicShadowMap() { return spDynamicShadowMap; }
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D59E0 XB1.2.1 0x826F0850 PC1.2 0x007E4A70 PC1.1 0x0086AC60 PC1.0 0x0086AA90 XB1.0 ?.
    bool ParseObjectAddRadius(NiAVObject* apObject);
    // Adds the object when it is a node that is not culled and has a non-zero bound radius.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D6900 XB1.2.1 0x826F1120 PC1.2 0x007E58B0 PC1.1 0x0086BB20 PC1.0 0x0086B950 XB1.0 ?.
    void AddObject(NiAVObject* apAVObject);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D2FF0 XB1.2.1 0x826ED438 PC1.2 0x007E1FF0 PC1.1 0x00868460 PC1.0 0x00868280 XB1.0 ?.
    float GetLuminanceToBound(NiAVObject* apBound);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D31B0 XB1.2.1 ? PC1.2 0x007E21B0 PC1.1 0x008685E0 PC1.0 0x00868400 XB1.0 ?.
    float GetLuminanceAtPoint(NiPoint3 apPoint, NiLight* apIgnore);

    UInt32 iEnabledPasses;                  // 08. Name src: FNV PDB
    float fLuminance;                       // 0C. Name src: FNV PDB
    float kViewProjection[16];              // 10. Name src: FNV PDB
    float kShadowView[16];                  // 50. Name src: FNV PDB
    float kShadowProj[16];                  // 90. Name src: FNV PDB
    float fLODDimmer;                         // D0. Name src: FNV PDB
    float fShadowLODDimmer;                         // D4. Name src: FNV PDB
    float fShadowLODDimmerTarget;                         // D8. Name src: FNV PDB
    float fShadowLODDimmerElapsed;                         // DC. Name src: FNV PDB
    float fShadowFadeElapsed;                         // E0. Name src: inferred
    NiTPointerList<NiPointer<NiTriBasedGeom> > lGeomList; // E4. Name src: FNV PDB
    bool bCastShadow;                       // F4. Name src: FNV PDB
    bool bCubeShadowMap;                    // F5. Name src: FNV PDB
    UInt8 aucPadF6[0xF8 - 0xF6];          // F6. Name src: inferred
    NiPointer<NiRefObject> spSpecularAttenuationTexture; // F8. Name src: FNV PDB
    bool bPointLight;                       // FC. Name src: FNV PDB
    bool bAmbientLight;                     // FD. Name src: FNV PDB
    UInt8 aucPadFE[0x100 - 0xFE];         // FE. Name src: inferred
    NiPointer<NiLight> spLight;             // 100. Name src: FNV PDB
    bool bDynamicLight;                     // 104. Name src: FNV PDB
    UInt8 aucPad105[0x108 - 0x105];       // 105. Name src: inferred
    float bPointPosition[3];                // 108. Name src: FNV PDB
    NiPointer<BSRenderedTexture> spDynamicShadowMap; // 114. Name src: FNV PDB
    UInt16 usFrustumCull;                   // 118. Name src: FNV PDB
    UInt8 aucPad11A[0x11C - 0x11A];       // 11A. Name src: inferred
    NiPointer<NiRefObject> spFrustumVis;    // 11C. Name src: FNV PDB
    bool bShadowSpotlight;                  // 120. Name src: FNV PDB
    UInt8 aucPad121[0x124 - 0x121];       // 121. Name src: inferred
    float fSpotlightFOV;                    // 124. Name src: FNV PDB
    float fSpotlightFalloff;                // 128. Name src: FNV PDB
    bool bShowDebugTexture;                 // 12C. Name src: FNV PDB
    UInt8 aucPad12D[0x130 - 0x12D];       // 12D. Name src: inferred
    NiPointer<NiRefObject> spShadowScene;   // 130. Name src: FNV PDB
    NiTPointerList<NiPointer<NiAVObject> > lRootList; // 134. Name src: FNV PDB
    void* kGeomListFence;                   // 144. Name src: FNV PDB
    NiPointer<NiTriShape> kGeomListFenceObject; // 148. Name src: FNV PDB
    NiPointer<NiCamera> spShadowCamera;     // 14C. Name src: FNV PDB
    NiPlane kShadowCameraPlanes[6];                  // 150. Name src: FNV PDB
    UInt32 uiShadowCameraActivePlanes;                      // 1B0. Name src: inferred
    float pfClipSpacePlanes[6][4];          // 1B4. Name src: FNV PDB
    UInt8 bClipSpacePlanesReady;            // 214. Name src: FNV PDB
    UInt8 aucPad215[0x220 - 0x215];       // 215. Name src: inferred
#ifdef VIBLIVION
    bool bWantCloseShadowMap;
    bool bUseCloseShadowMap;
    NiAVObject* pCachedShadowTarget;
    float fCachedFrustumRadius;
    ULONGLONG ullLastFrustumExpandMs;
#endif
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetCubeShadowMap() const { return bCubeShadowMap; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetCastShadow() const { return bCastShadow; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetLODDimmer() const { return fLODDimmer; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetShadowLODDimmer() { return fShadowLODDimmer; }
};

// Name src: inferred.
// FUNCTION PC1.2.1 0x007C8510 XB1.2.1 ? PC1.2 0x007D72B0 PC1.1 0x00870B60 PC1.0 0x00870950 XB1.0 ?.
UInt8 GetCurrentAccumulationHint();

// Empty memory-context hook.
// Name src: inferred.
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
void SetWaterMemoryContext(UInt32 auiContext);

#endif
