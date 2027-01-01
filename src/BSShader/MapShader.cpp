// File src: inferred.
#include "BSShader/ImageSpaceManager.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/MapShader.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/TallGrassTriShape.h"
#include "BSShader/TallGrassTriStrips.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSStream.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderStateGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Pixel.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Vertex.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustum.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElements.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiBinaryStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include <math.h>
#include <new>
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <stdlib.h>
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/IOManager.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "Types.h"
#include <windows.h>
#include "BSShader/BSShader.h"

// FUNCTION PC1.2.1 0x007AF9A0 XB1.2.1 0x826C8208 PC1.2 0x007BE510 PC1.1 0x0085E6F0 PC1.0 0x0085E520 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00955880 XB1.2.1 ? PC1.2 F0x007ADBE0 PC1.1 F0x00848840 PC1.0 F0x008022D0 XB1.0 ?.
SInt32 MapShader::GetShaderType()
{
    return 0xD;
}

// Texture shown in the third stage of the map pass.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007AF9C0 XB1.2.1 0x826C8258 PC1.2 0x007BE530 PC1.1 0x0085E710 PC1.0 0x0085E540 XB1.0 ?.
UInt32 MapShader::UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound)
{
    ResetPasses();
    NiD3DPassPtr spPass;
    NiPointer<NiD3DTextureStage> spStage;
    if (!uiMode)
    {
        spPass = spPass94[0];
        spStage = (NiD3DTextureStage*)spPass->m_kStages.GetAt(0);
        spStage->SetTexture(spRenderedTexture7C->GetTexture());
        UInt32 uiHeight = spRenderedTexture7C->GetHeight();
        UInt32 uiWidth = spRenderedTexture7C->GetWidth();
        kCameraPos = NiColorA(1.0f / (float)uiWidth, 1.0f / (float)uiHeight, 0.0f, 0.0f);
        spStage = (NiD3DTextureStage*)spPass->m_kStages.GetAt(1);
        spStage->SetTexture((NiTexture*)(NiRefObject*)spMapTexture);
        spStage = (NiD3DTextureStage*)spPass->m_kStages.GetAt(2);
        spStage->SetTexture(MapShader::spMapBackgroundTexture);
        m_kPasses.SetAt(m_uiPassCount, spPass);
        ++m_uiPassCount;
    }
    return 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007AF800 XB1.2.1 0x82729EA0 PC1.2 F0x0081DCD0 PC1.1 0x0085E580 PC1.0 0x0085E3B0 XB1.0 ?.
void MapShader::ClearPassStages()
{
    ClearPass(spPass94[0]);
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007AF240 XB1.2.1 0x826C7BE0 PC1.2 0x007BDD20 PC1.1 0x0085DFC0 PC1.0 0x0085DE90 XB1.0 ?.
bool MapShader::LoadStagesAndPasses()
{
    NiPointer<NiD3DTextureStage> spStage;
    spPass94[0] = NiD3DPass::CreateNewPass();
    spStage = NiD3DTextureStage::CreateNewStage();
    BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
    spStage->SetFilterMode(NiTexturingProperty::FILTER_NEAREST);
    spPass94[0]->SetStage(spPass94[0]->m_uiCurrentStage, spStage);
    spStage = NiD3DTextureStage::CreateNewStage();
    BSShader::SetupDefaultStage(spStage, 1, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
    spStage->SetFilterMode(NiTexturingProperty::FILTER_NEAREST);
    spPass94[0]->SetStage(spPass94[0]->m_uiCurrentStage, spStage);
    spStage = NiD3DTextureStage::CreateNewStage();
    BSShader::SetupDefaultStage(spStage, 2, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
    spStage->SetFilterMode(NiTexturingProperty::FILTER_NEAREST);
    spPass94[0]->SetStage(spPass94[0]->m_uiCurrentStage, spStage);
    {
        NiD3DPass* pPass = spPass94[0];
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ZENABLE, 0, false);
    }
    {
        NiD3DPass* pPass = spPass94[0];
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    }
    {
        NiD3DPass* pPass = spPass94[0];
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    }
    {
        NiD3DPass* pPass = spPass94[0];
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    }
    {
        NiD3DPass* pPass = spPass94[0];
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_COLORWRITEENABLE, 15, false);
    }
    SetPassShaders();
    return true;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007AEF80 XB1.2.1 0x826C72D0 PC1.2 0x007BDA60 PC1.1 0x0085DCB0 PC1.0 0x0085DB80 XB1.0 ?.
bool MapShader::SetupGeometry(NiGeometry* apGeometry)
{
    if (m_spVertexConstantMap == 0)
    {
        m_spVertexConstantMap = new NiD3DSCM_Vertex((NiD3DRenderer*)m_pkD3DRenderer);
        m_spVertexConstantMap->AddEntry("texRatio0", 0x10000007, 0, 6, 1, "", 0x10, 4, afTexRatio0, false);
    }
    if (m_spPixelConstantMap == 0)
    {
        m_spPixelConstantMap = new NiD3DSCM_Pixel((NiD3DRenderer*)m_pkD3DRenderer);
        m_spPixelConstantMap->AddEntry("Camera Pos", 0x10000007, 0, 1, 1, "", 0x10, 4, &kCameraPos.r, false);
    }
    return NiD3DShader::SetupGeometry(apGeometry);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x007AFBB0 XB1.2.1 0x826C7A78 PC1.2 0x007BE720 PC1.1 0x0085E990 PC1.0 0x0085E7C0 XB1.0 ?.
BSShaderManager::SDInfo* MapShader::CreateShader()
{
    MapShader* pShader;
    BSShaderManager::SDInfo* pPair = new BSShaderManager::SDInfo;
    pPair->spShaderDecl = NiDX9ShaderDeclaration::Create(BSShaderManager::pRenderer, 2, 1);
    pPair->spShaderDecl->SetEntry(0, 0, 0, 2, 0);
    pPair->spShaderDecl->SetEntry(1, 7, 5, 1, 0);
    NiObject* pDecl = (NiDX9ShaderDeclaration*)pPair->spShaderDecl;
    if (pDecl)
        pDecl->IsKindOf(&NiObject::ms_RTTI);
    pShader = new MapShader;
    pShader->Initialize();
    pShader->LoadShaders();
    pShader->LoadStagesAndPasses();
    pPair->spShader = pShader;
    ((BSShader*)(NiD3DShader*)pPair->spShader)->SetShaderDecl((NiD3DShaderDeclaration*)(NiDX9ShaderDeclaration*)pPair->spShaderDecl);
    return pPair;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x007AF5B0 XB1.2.1 0x826C7F10 PC1.2 0x007BE090 PC1.1 0x0085E330 PC1.0 0x0085E160 XB1.0 ?.
void MapShader::Render(NiGeometry* apGeometry, BSRenderedTexture** appSource, BSRenderedTexture** appTarget, bool abFullRect)
{
    NiRenderTargetGroup* pGroup = ((NiD3DRenderer*)NiRenderer::GetRenderer())->GetDefaultRenderTargetGroup();
    UInt32 uiTextureWidth = (*appSource)->GetWidth();
    float fRatioX = (float)pGroup->GetWidth(0) / (float)uiTextureWidth;
    pGroup = ((NiD3DRenderer*)NiRenderer::GetRenderer())->GetDefaultRenderTargetGroup();
    UInt32 uiTextureHeight = (*appSource)->GetHeight();
    float fRatioY = (float)pGroup->GetHeight(0) / (float)uiTextureHeight;
    NiRect<float> kRect;
    kRect.m_left = 0.0f;
    kRect.m_right = 1.0f;
    kRect.m_top = 1.0f;
    kRect.m_bottom = 0.0f;
    if (g_bBlurP20Flag)
    {
        fRatioX = 1.0f;
        fRatioY = 1.0f;
    }
    float fInvWidth = 0.5f / (float)(*appSource)->GetWidth();
    float fInvHeight = 0.5f / (float)(*appSource)->GetHeight();
    afTexRatio0[0] = fRatioX;
    afTexRatio0[1] = fRatioY;
    afTexRatio0[2] = fInvWidth + 0.0f;
    afTexRatio0[3] = 0.0f + fInvHeight;
    uiMode = 0;
    if (abFullRect)
    {
        kRect.m_right = 1.0f;
        kRect.m_top = 1.0f;
    }
    else
    {
        kRect.m_right = fRatioX;
        kRect.m_top = fRatioY;
    }
    SetRenderedTexture(*appSource);
    BSRenderedTexture* pTarget = *appTarget;
    NiRenderTargetGroup* pTargetGroup;
    if (pTarget)
        pTargetGroup = pTarget->GetRenderTargetGroup();
    else
        pTargetGroup = ((NiD3DRenderer*)NiRenderer::GetRenderer())->GetDefaultRenderTargetGroup();
    PushRenderTargetGroup(pTargetGroup, 1);
    NiD3DRenderer* pRenderer = (NiD3DRenderer*)NiRenderer::GetRenderer();
    pRenderer->SetScreenSpaceCameraData((const NiRect<float>*)&kRect);
    ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
    PopRenderTargetGroups();
    spMapTexture = 0;
}

// FUNCTION PC1.2.1 F0x007016A0 XB1.2.1 ? PC1.2 F0x004C1420 PC1.1 F0x00401080 PC1.0 F0x006D1500 XB1.0 ?.
// FUNCTION PC1.2.1 0x007AF820 XB1.2.1 0x826C75E0 PC1.2 0x007BE390 PC1.1 0x0085E590 PC1.0 0x0085E3C0 XB1.0 ?.
MapShader::MapShader()
{
    uiMode = 0;
    aspVertexShaders[0] = 0;
    aspPixelShaders[0] = 0;
    spPass94[0] = 0;
    m_bUsesNiRenderState = 1;
    spMapTexture = 0;
}

// FUNCTION PC1.2.1 F0x007C88A0 XB1.2.1 ? PC1.2 F0x00532A10 PC1.1 F0x005174E0 PC1.0 F0x0071AF20 XB1.0 ?.
// FUNCTION PC1.2.1 F0x007C88A0 XB1.2.1 ? PC1.2 F0x00532A10 PC1.1 F0x005174E0 PC1.0 F0x0071AF20 XB1.0 ?.
// FUNCTION PC1.2.1 F0x007C88A0 XB1.2.1 ? PC1.2 F0x00532A10 PC1.1 F0x005174E0 PC1.0 F0x0071AF20 XB1.0 ?.
// FUNCTION PC1.2.1 F0x007C88A0 XB1.2.1 ? PC1.2 F0x00532A10 PC1.1 F0x005174E0 PC1.0 F0x0071AF20 XB1.0 ?.
// FUNCTION PC1.2.1 F0x007C88A0 XB1.2.1 ? PC1.2 F0x00532A10 PC1.1 F0x005174E0 PC1.0 F0x0071AF20 XB1.0 ?.
// FUNCTION PC1.2.1 F0x007C88A0 XB1.2.1 ? PC1.2 F0x00532A10 PC1.1 F0x005174E0 PC1.0 F0x0071AF20 XB1.0 ?.
// FUNCTION PC1.2.1 F0x007C88A0 XB1.2.1 ? PC1.2 F0x00532A10 PC1.1 F0x005174E0 PC1.0 F0x0071AF20 XB1.0 ?.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007AF0A0 XB1.2.1 0x826C7420 PC1.2 0x007BDB80 PC1.1 0x0085DE30 PC1.0 0x0085DD00 XB1.0 ?.
void MapShader::LoadShaders()
{
    char szName[0x104];
    char szPath[0x104];
    BSShader::tshader akVertex[1];
    akVertex[0].pFilename = "imagespace\\1x\\v\\base.v.hlsl";
    akVertex[0].pMacros[0].Name = 0;
    akVertex[0].pMacros[0].Definition = 0;
    akVertex[0].pMacros[1].Name = 0;
    memset(&akVertex[0].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    BSShader::tshader akPixel[1];
    akPixel[0].pFilename = "imagespace\\2x\\p\\map_P20.p.hlsl";
    akPixel[0].pMacros[0].Name = 0;
    memset(&akPixel[0].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    for (SInt32 i = 0; i < 1; ++i)
    {
        if (akVertex[i].pFilename)
        {
            BSShader::MakePath(akVertex[i].pFilename, szPath);
            sprintf(szName, "MAP%03i.vso", i);
            aspVertexShaders[i] = BSShader::CompileVertexShaderHLSL(szPath, akVertex[i].pMacros, "vs_1_1", szName, 0, 0);
        }
        if (akPixel[i].pFilename)
        {
            BSShader::MakePath(akPixel[i].pFilename, szPath);
            sprintf(szName, "MAP%03i.pso", i);
            aspPixelShaders[i] = BSShader::CompilePixelShaderHLSL(szPath, akPixel[i].pMacros, "ps_2_0", szName, 0, 0);
        }
    }
}

// FUNCTION PC1.2.1 0x007AEDB0 XB1.2.1 0x826C77A0 PC1.2 0x007BD870 PC1.1 0x0085DB20 PC1.0 0x0085D9F0 XB1.0 ?.
MapShader::~MapShader()
{
    aspVertexShaders[0] = 0;
    aspPixelShaders[0] = 0;
    spPass94[0] = 0;
    bFirstPass = 0;
    uiMode = 0;
    MapShader::spMapBackgroundTexture = 0;
    spMapTexture = 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x007AF510 XB1.2.1 0x826C7EC8 PC1.2 0x007BDFF0 PC1.1 0x0085E290 PC1.0 F0x008604E0 XB1.0 ?.
void MapShader::SetPassShaders()
{
    spPass94[0]->m_spVertexShader = (NiD3DVertexShader*)aspVertexShaders[0];
    spPass94[0]->m_spPixelShader = (NiD3DPixelShader*)aspPixelShaders[0];
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool MapShader::IsActive() const
{
    return 1;
}

// Replaces an atomically counted pointer, releasing the old target.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void AssignTextureRef(NiTexture** appSlot, NiTexture* apNew)
{
#ifdef VIBLIVION
    if (*appSlot != apNew)
    {
        if (apNew)
            apNew->IncRefCount();
        NiTexture* pOld = (NiTexture*)InterlockedExchangePointer((void* volatile*)appSlot, apNew);
        if (pOld)
            pOld->DecRefCount();
    }
#else
    NiTexture* pOld = *appSlot;
    if (pOld != apNew)
    {
        if (pOld && InterlockedDecrement((volatile LONG*)&pOld->m_uiRefCount) == 0 && pOld)
            delete pOld;
        *appSlot = apNew;
        if (apNew)
            InterlockedIncrement((volatile LONG*)&apNew->m_uiRefCount);
    }
#endif
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 F0x008000F0 XB1.2.1 ? PC1.2 F0x007BD5F0 PC1.1 F0x0085FF90 PC1.0 F0x00898D40 XB1.0 ?.
void MapShader::ReloadShaders()
{
    LoadShaders();
    SetPassShaders();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x008052A0 XB1.2.1 ? PC1.2 F0x00813390 PC1.1 F0x00891490 PC1.0 F0x008600C0 XB1.0 ?.
UInt32 MapShader::PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound)
{
    m_pkD3DRenderState->ApplyWireframe((const NiWireframeProperty*)((NiPropertyState*)pkState)->GetAt(8));
    return 0;
}

// INIT PC1.2.1 0x00A10D80 XB1.2.1 ? PC1.2 0x00A04350 PC1.1 0x009EE1C0 PC1.0 0x009DCB70 XB1.0 ?.
// DEST PC1.2.1 0x00A270D0 XB1.2.1 ? PC1.2 0x00A26770 PC1.1 0x009FAFB0 PC1.0 0x009E9940 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B42D44 XB1.2.1 0x82A873E8 PC1.2 0x00B9E87C PC1.1 0x00B6920C PC1.0 0x00B4F58C XB1.0 ?. Name src: OR PDB
NiPointer<NiTexture> MapShader::spMapBackgroundTexture;
