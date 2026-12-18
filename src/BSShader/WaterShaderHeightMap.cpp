// File src: inferred.
#include "BSShader/BlurShader.h"
#include "BSShader/BlurShader_P20.h"
#include "BSShader/BoltShader.h"
#include "BSShader/ImageSpaceManager.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShader.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/CopyShader.h"
#include "BSShader/DebugShader.h"
#include "BSShader/DistantLODShader.h"
#include "BSShader/GeometryDecalShader.h"
#include "BSShader/GethitShader.h"
#include "BSShader/HairShader.h"
#include "BSShader/HDRShader.h"
#include "BSShader/Lighting30Shader.h"
#include "BSShader/MapShader.h"
#include "BSShader/MenuBGShader.h"
#include "BSShader/ParallaxShader.h"
#include "BSShader/ParticleShader.h"
#include "BSShader/PrecipitationShader.h"
#include "BSShader/RefractionShader.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowLightShader.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/SkinShader.h"
#include "BSShader/SkyShader.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/SpeedTreeFrondShader.h"
#include "BSShader/SpeedTreeLeafShader.h"
#include "BSShader/TallGrassShader.h"
#include "BSShader/TallGrassTriShape.h"
#include "BSShader/TallGrassTriStrips.h"
#include "BSShader/WaterShader.h"
#include "BSShader/WaterShaderDisplacement.h"
#include "BSShader/WaterShaderHeightMap.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSStream.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Pixel.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Vertex.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStageGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElements.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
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
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/IOManager.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TES.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESWater.h"
#include <windows.h>

// GLOBAL PC1.2.1 0x00B45FE0 XB1.2.1 ? PC1.2 0x00BA1B60 PC1.1 0x00B6BDD8 PC1.0 0x00B526FC XB1.0 ?. Name src: inferred
WaterShaderHeightMap* g_pkWaterShaderHeightMap;
// FUNCTION PC1.2.1 0x007E1100 XB1.2.1 0x826FC440 PC1.2 0x007F0100 PC1.1 0x00880CC0 PC1.0 0x00882850 XB1.0 ?.

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007E0260 XB1.2.1 0x826FB850 PC1.2 0x007EF260 PC1.1 0x00880040 PC1.0 0x00881BD0 XB1.0 ?.
void WaterShaderHeightMap::ReloadShaders()
{
    LoadHeightMapShaders();
    CreateHeightMapPass();
}

// GLOBAL PC1.2.1 0x00B45FF4 XB1.2.1 0x82A8A7BC PC1.2 0x00BA1B74 PC1.1 0x00B6BDEC PC1.0 0x00B52710 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(WaterShaderHeightMap, NiD3DDefaultShader);

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007E0EB0 XB1.2.1 0x826FAF58 PC1.2 0x007EFEB0 PC1.1 0x00880AA0 PC1.0 0x00882630 XB1.0 ?.
void WaterShaderHeightMap::ClearPassStages()
{
    ClearPass(spPassD4);
}

// Time source of the water animation, called with (0, 1).
// Scale of the water animation time.

// GLOBAL PC1.2.1 0x00B45FC0 XB1.2.1 ? PC1.2 0x00BA1B40 PC1.1 0x00000040 PC1.0 0x00000040 XB1.0 ?. Name src: OR PDB
float WaterShaderHeightMap::fWindDirection;

// GLOBAL PC1.2.1 0x00B45FC4 XB1.2.1 ? PC1.2 0x00BA1B44 PC1.1 0x0000003C PC1.0 0x0000003C XB1.0 ?. Name src: OR PDB
float WaterShaderHeightMap::fWindVelocity;

// GLOBAL PC1.2.1 0x00B45FC8 XB1.2.1 ? PC1.2 0x00BA1B48 PC1.1 0x00B6BDC0 PC1.0 0x00B526E4 XB1.0 ?. Name src: OR PDB
SInt32 WaterShaderHeightMap::iGridResolution;

// GLOBAL PC1.2.1 0x00B45FCC XB1.2.1 ? PC1.2 0x00BA1B4C PC1.1 0x00B6BDC4 PC1.0 0x00B526E8 XB1.0 ?. Name src: OR PDB
SInt32 WaterShaderHeightMap::iLog2GridResolution;

// GLOBAL PC1.2.1 0x00B45FD0 XB1.2.1 ? PC1.2 0x00BA1B50 PC1.1 0x00B6BDC8 PC1.0 0x00B526EC XB1.0 ?. Name src: OR PDB
bool WaterShaderHeightMap::bUseWaterHiRes;
// GLOBAL PC1.2.1 0x00B45FD1 XB1.2.1 ? PC1.2 0x00BA1B51 PC1.1 0x00B6BDD4 PC1.0 0x00B526F8 XB1.0 ?. Name src: OR PDB
bool WaterShaderHeightMap::bNormals;

// GLOBAL PC1.2.1 0x00B45FD4 XB1.2.1 ? PC1.2 0x00BA1B54 PC1.1 0x00B6BDCC PC1.0 0x00B526F0 XB1.0 ?. Name src: OR PDB
float WaterShaderHeightMap::fFrequency;

// GLOBAL PC1.2.1 0x00B45FD8 XB1.2.1 ? PC1.2 0x00BA1B58 PC1.1 0x00000044 PC1.0 0x00000044 XB1.0 ?. Name src: OR PDB
float WaterShaderHeightMap::fAmplitude;

// GLOBAL PC1.2.1 0x00B45FE4 XB1.2.1 ? PC1.2 0x00BA1B64 PC1.1 0x00B6BDDC PC1.0 0x00B52700 XB1.0 ?. Name src: OR PDB
NiColorA WaterShaderHeightMap::fInvResolution;

// FUNCTION PC1.2.1 0x007E0ED0 XB1.2.1 0x826FAF70 PC1.2 0x007EFED0 PC1.1 0x00880AB0 PC1.0 0x00882640 XB1.0 ?.
WaterShaderHeightMap::WaterShaderHeightMap()
{
    m_bUsesNiRenderState = 1;
    g_pkWaterShaderHeightMap = this;
    uiMode = 0;
    WaterShaderHeightMap::fWindVelocity = 5.0f;
    WaterShaderHeightMap::fWindDirection = 90.0f;
    WaterShaderHeightMap::fAmplitude = 0.5f;
    WaterShaderHeightMap::fFrequency = 1.0f;
    spTexture0 = 0;
    spTexture1 = 0;
    spTexture2 = 0;
    spTexture3 = 0;
    spTexture5 = 0;
    m_fTime = 0.0f;
    m_fPassNum = 0.0f;
    if (WaterShaderHeightMap::bUseWaterHiRes)
    {
        WaterShaderHeightMap::iGridResolution = 0x100;
        WaterShaderHeightMap::iLog2GridResolution = 8;
    }
    else
    {
        WaterShaderHeightMap::iGridResolution = 0x80;
        WaterShaderHeightMap::iLog2GridResolution = 7;
    }
    WaterShaderHeightMap::bNormals = true;
    float fInv = 1.0f / WaterShaderHeightMap::iGridResolution;
    WaterShaderHeightMap::fInvResolution.r = fInv;
    WaterShaderHeightMap::fInvResolution.g = fInv;
    WaterShaderHeightMap::fInvResolution.b = fInv;
    WaterShaderHeightMap::fInvResolution.a = fInv;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007E1120 XB1.2.1 0x826FC490 PC1.2 0x007F0120 PC1.1 0x00880CE0 PC1.0 0x00882870 XB1.0 ?.
UInt32 WaterShaderHeightMap::UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound)
{
    ResetPasses();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    m_fTime = (float)((BSShaderManager::pTimerFunction ? BSShaderManager::pTimerFunction(0) : 0.0) * 0.04 * (double)WaterShaderHeightMap::fFrequency);
#else
    double dTime = BSShaderManager::pTimerFunction ? BSShaderManager::pTimerFunction(0, 1) : 0.0;
    m_fTime = (float)(dTime / 25.0 * (double)WaterShaderHeightMap::fFrequency);
#endif
    spPassD4->m_kStages.GetAt(0)->m_pkTexture = 0;
    spPassD4->m_kStages.GetAt(1)->m_pkTexture = 0;
    spPassD4->m_kStages.GetAt(2)->m_pkTexture = 0;
    switch (uiMode)
    {
    case 0:
    {
        NiPointer<NiD3DTextureStage> spStage = spPassD4->GetStage(0);
        SetStageAddressMode(spStage, 1);
        spStage->SetTexture(spTexture1->GetTexture());
        spStage = spPassD4->GetStage(1);
        SetStageAddressMode(spStage, 1);
        spStage->SetTexture(spTexture0->GetTexture());
        break;
    }
    case 1:
    case 2:
    case 3:
    case 4:
    {
        NiPointer<NiD3DTextureStage> spStage = spPassD4->GetStage(0);
        SetStageAddressMode(spStage, 3);
        spStage->SetTexture(spTexture2->GetTexture());
        spStage = spPassD4->GetStage(1);
        SetStageAddressMode(spStage, 3);
        spStage->SetTexture(spTexture3->GetTexture());
        spStage = spPassD4->GetStage(2);
        SetStageAddressMode(spStage, 1);
        spStage->SetTexture(spTexture5->GetTexture());
        break;
    }
    case 5:
    {
        NiPointer<NiD3DTextureStage> spStage = spPassD4->GetStage(0);
        SetStageAddressMode(spStage, 1);
        spStage->SetTexture(spTexture5->GetTexture());
        break;
    }
    case 6:
    {
        NiPointer<NiD3DTextureStage> spStage = spPassD4->GetStage(0);
        SetStageAddressMode(spStage, 1);
        spStage->SetTexture(spTexture5->GetTexture());
        break;
    }
    }
    spPassD4->m_spPixelShader = (NiD3DPixelShader*)apkPixelShaders[uiMode];
    m_kPasses.SetAt(m_uiPassCount, spPassD4);
    ++m_uiPassCount;
    return 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007DFA30 XB1.2.1 0x826FA978 PC1.2 0x007EEA30 PC1.1 0x0087F7C0 PC1.0 0x00881350 XB1.0 ?.
void WaterShaderHeightMap::CreateConstantMaps()
{
    if (m_spPixelConstantMap == 0)
    {
        m_spPixelConstantMap = new NiD3DSCM_Pixel((NiD3DRenderer*)m_pkD3DRenderer);
        m_spPixelConstantMap->AddEntry("Time", 0x10000007, 0, 0, 1, "", 0x10, 4, &m_fTime, false);
        m_spPixelConstantMap->AddEntry("fPassNum", 0x10000007, 0, 1, 1, "", 0x10, 4, &m_fPassNum, false);
        m_spPixelConstantMap->AddEntry("fResolution", 0x10000007, 0, 2, 1, "", 0x10, 4, &WaterShaderHeightMap::fInvResolution, false);
    }
    if (m_spVertexConstantMap == 0)
    {
        m_spVertexConstantMap = new NiD3DSCM_Vertex((NiD3DRenderer*)m_pkD3DRenderer);
        m_spVertexConstantMap->AddEntry("texRatio0", 0x10000007, 0, 6, 1, "", 0x10, 4, afTexRatio0, false);
        m_spVertexConstantMap->AddEntry("texRatio1", 0x10000007, 0, 7, 1, "", 0x10, 4, afTexRatio1, false);
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x007E06B0 XB1.2.1 0x826FBE60 PC1.2 0x007EF6B0 PC1.1 0x008803C0 PC1.0 0x00881F50 XB1.0 ?.
void WaterShaderHeightMap::FillWaterUtilityTextures(bool* abFirstTimeThrough)
{
    rhi::Texture* pTexture;
    D3DLOCKED_RECT kRect;
    if (*abFirstTimeThrough)
    {
        NiRenderedTexture* pFirst = spTexture0->GetTexture();
        pTexture = (rhi::Texture*)((NiDX9TextureData*)pFirst->GetRendererData())->GetD3DTexture();
        pTexture->LockRect(0, &kRect, 0, 0);
        float* pDst = (float*)kRect.pBits;
        for (SInt32 i = 0; i < WaterShaderHeightMap::iGridResolution; ++i)
        {
            for (SInt32 j = 0; j < WaterShaderHeightMap::iGridResolution; ++j)
                *pDst++ = ppfRowsF8[i][j];
        }
        pTexture->UnlockRect(0);
        *abFirstTimeThrough = false;
    }
    NiRenderedTexture* pRendered = spTexture1 ? spTexture1->m_spRenderedTexture : NiPointer<NiRenderedTexture>();
    pTexture = (rhi::Texture*)((NiDX9TextureData*)pRendered->GetRendererData())->GetD3DTexture();
    pTexture->LockRect(0, &kRect, 0, 0);
    float* pDst = (float*)kRect.pBits;
    for (SInt32 i = 0; i < WaterShaderHeightMap::iGridResolution; ++i)
    {
        for (SInt32 j = 0; j < WaterShaderHeightMap::iGridResolution; ++j)
        {
            *pDst++ = ppfRowsFC[WaterShaderHeightMap::iGridResolution - i][WaterShaderHeightMap::iGridResolution - j];
            *pDst++ = ppfRowsFC[WaterShaderHeightMap::iGridResolution - i][WaterShaderHeightMap::iGridResolution - j];
            *pDst++ = ppfRowsFC[i][j];
            *pDst++ = ppfRowsFC[i][j];
        }
    }
    pTexture->UnlockRect(0);
}

// Builds the bit-reversal index texture and the butterfly texture of the height map FFT.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007E0270 XB1.2.1 0x826FB9A0 PC1.2 0x007EF270 PC1.1 0x00880050 PC1.0 0x00881BE0 XB1.0 ?.
void WaterShaderHeightMap::FillFFTUtilityTextures(SInt32 iResolution, SInt32 iLog2Resolution)
{
    SInt32 j = 0;
    float* pfTable = new float[iResolution];
    UInt16* pusIndices = new UInt16[iResolution];
    memset(pfTable, 0, iResolution * 4);
    rhi::Texture* pTexture = (rhi::Texture*)((NiDX9TextureData*)spTexture3->GetTexture()->GetRendererData())->GetD3DTexture();
    D3DLOCKED_RECT kRect;
    for (SInt32 i = 0; i < iResolution; ++i)
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        pfTable[i] = (float)(i + 0.5f) / (float)iResolution;
#else
        pfTable[i] = (float)(i + 0.5) / (float)iResolution;
#endif
    for (SInt32 i = 0; i < iResolution; ++i)
    {
        if (i > j)
        {
            float fTemp = pfTable[j];
            pfTable[j] = pfTable[i];
            pfTable[i] = fTemp;
        }
        SInt32 iMask = iResolution >> 1;
        while ((j >= iMask) & (iMask >= 2))
        {
            j -= iMask;
            iMask >>= 1;
        }
        j += iMask;
    }
    for (SInt32 i = 0; i < iResolution; ++i)
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        pusIndices[i] = (UInt16)(pfTable[i] * 65535.0f);
#else
        pusIndices[i] = (UInt16)(pfTable[i] * 65535.0);
#endif
    pTexture->LockRect(0, &kRect, 0, 0);
    memcpy(kRect.pBits, pusIndices, iResolution * 2);
    pTexture->UnlockRect(0);
    delete pfTable;
    delete pusIndices;
    NiRenderedTexture* pRendered = spTexture2 ? spTexture2->m_spRenderedTexture : NiPointer<NiRenderedTexture>();
    pTexture = (rhi::Texture*)((NiDX9TextureData*)pRendered->GetRendererData())->GetD3DTexture();
    float* pfButterfly = new float[iResolution * 64];
    SInt32 iBytes = iResolution << 8;
    memset(pfButterfly, 0, iBytes);
    SInt32 iStep = 1;
    for (SInt32 iStage = 0; iStage < iLog2Resolution; ++iStage)
    {
        SInt32 iHalf = iStep;
        iStep <<= 1;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        float fAngle = (float)(-6.2831854820251465f / (double)(-iStep));
        float fSin = (float)NiSin(0.5f * fAngle);
        float fWpr = (float)(-2.0f * fSin * fSin);
#else
        float fAngle = (float)(-6.2831854820251465 / (double)(-iStep));
        float fSin = (float)NiSin(0.5 * fAngle);
        float fWpr = (float)(-2.0 * fSin * fSin);
#endif
        float fWpi = (float)sin(fAngle);
        float fWr = 1.0f;
        float fWi = 0.0f;
        for (SInt32 m = 0; m < iHalf; ++m)
        {
            for (SInt32 i = m; i < iResolution; i += iStep)
            {
                float* pfI = pfButterfly + (iStage * iResolution + i) * 4;
                float* pfJ = pfButterfly + (iStage * iResolution + i + iHalf) * 4;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                double dJ = ((i + iHalf) + 0.5f) / (float)iResolution;
#else
                double dJ = ((i + iHalf) + 0.5) / (float)iResolution;
#endif
                pfJ[0] = -dJ;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                float fI = (float)((i + 0.5f) / (float)iResolution);
#else
                float fI = (float)((i + 0.5) / (float)iResolution);
#endif
                pfJ[1] = fI;
                pfI[1] = fI;
                pfI[0] = dJ;
                pfJ[2] = fWr;
                pfJ[3] = fWi;
                pfI[2] = fWr;
                pfI[3] = fWi;
            }
            float fTemp = fWr;
            fWr = fWr * fWpr - fWi * fWpi + fWr;
            fWi = fWi * fWpr + fTemp * fWpi + fWi;
        }
    }
    pTexture->LockRect(0, &kRect, 0, 0);
    memcpy(kRect.pBits, pfButterfly, iBytes);
    pTexture->UnlockRect(0);
    delete pfButterfly;
}

// Fills the height map spectrum and its phase table with the wave statistics.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007E0840 XB1.2.1 0x826FC020 PC1.2 0x007EF840 PC1.1 0x00880520 PC1.0 0x008820B0 XB1.0 ?.
void WaterShaderHeightMap::FillWaterUtilityBuffers()
{
    bool bDirty = true;
    SInt32 iRow = 0;
    for (; iRow < WaterShaderHeightMap::iGridResolution + 1; ++iRow)
    {
        memset(ppfRowsF8[iRow], 0, WaterShaderHeightMap::iGridResolution * 4 + 1);
        memset(ppfRowsFC[iRow], 0, WaterShaderHeightMap::iGridResolution * 4 + 1);
        if (iRow < WaterShaderHeightMap::iGridResolution)
            memset(ppfRowsF8[iRow], 0, WaterShaderHeightMap::iGridResolution * 4);
    }
    if (WaterShaderHeightMap::bUseWaterHiRes)
    {
        for (SInt32 i = 0; i <= WaterShaderHeightMap::iGridResolution; ++i)
        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            float fX = (float)((i - WaterShaderHeightMap::iGridResolution * 0.5f) * 0.04908738657832146f);
#else
            float fX = (float)((i - WaterShaderHeightMap::iGridResolution * 0.5) * 0.04908738657832146);
#endif
            for (SInt32 j = 0; j <= WaterShaderHeightMap::iGridResolution; ++j)
            {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                float fY = (float)((j - WaterShaderHeightMap::iGridResolution * 0.5f) * 0.04908738657832146f);
#else
                float fY = (float)((j - WaterShaderHeightMap::iGridResolution * 0.5) * 0.04908738657832146);
#endif
                float fLength = (float)sqrt((float)(fY * fY + (double)(fX * fX)));
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                fLength = (float)sqrt((float)(fLength * 9.8100004196167f));
#else
                fLength = (float)sqrt((float)(fLength * 9.8100004196167));
#endif
                ppfRowsF8[i][j] = fLength;
                if (i < 0x20 && j < 0x20)
                    continue;
                if (i > WaterShaderHeightMap::iGridResolution - 0x20 && j < 0x20)
                    ppfRowsFC[i][j] = ppfRowsFC[i - WaterShaderHeightMap::iGridResolution + 0x40][j];
                else if (i < 0x20 && j > WaterShaderHeightMap::iGridResolution - 0x20)
                    ppfRowsFC[i][j] = ppfRowsFC[i][j - WaterShaderHeightMap::iGridResolution + 0x40];
                else if (i > WaterShaderHeightMap::iGridResolution - 0x20 && j > WaterShaderHeightMap::iGridResolution - 0x20)
                {
                    SInt32 iWrapOffset = 0x40 - WaterShaderHeightMap::iGridResolution;
                    ppfRowsFC[i][j] = ppfRowsFC[iWrapOffset + i][iWrapOffset + j];
                }
                else
                {
                    float fK;
                    if (fX != 0.0f || fY != 0.0f)
                        fK = (float)sqrt(Phillips(fX, fY));
                    else
                        fK = 0.0f;
                    float fPhase;
                    float fGauss = GetRandomSample(0.0f, 1.0f);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                    fPhase = (float)(rand() / 32767.0f);
                    fPhase = 2.0f * fPhase * 3.1415927410125732f;
#else
                    fPhase = (float)(rand() / 32767.0);
                    fPhase = 2.0f * fPhase * 3.1415927410125732;
#endif
                    ppfRowsFC[i][j] = fGauss * fK * (float)sin(fPhase);
                }
            }
        }
    }
    else
    {
        for (SInt32 i = 0; i <= WaterShaderHeightMap::iGridResolution; ++i)
        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            float fX = (float)((i - WaterShaderHeightMap::iGridResolution * 0.5f) * 0.04908738657832146f);
#else
            float fX = (float)((i - WaterShaderHeightMap::iGridResolution * 0.5) * 0.04908738657832146);
#endif
            for (SInt32 j = 0; j <= WaterShaderHeightMap::iGridResolution; ++j)
            {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                float fY = (float)((j - WaterShaderHeightMap::iGridResolution * 0.5f) * 0.04908738657832146f);
#else
                float fY = (float)((j - WaterShaderHeightMap::iGridResolution * 0.5) * 0.04908738657832146);
#endif
                float fLength = (float)sqrt((float)(fY * fY + (double)(fX * fX)));
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                fLength = (float)sqrt((float)(fLength * 9.8100004196167f));
#else
                fLength = (float)sqrt((float)(fLength * 9.8100004196167));
#endif
                ppfRowsF8[i][j] = fLength;
                float fK;
                if (fX != 0.0f || fY != 0.0f)
                    fK = (float)sqrt(Phillips(fX, fY));
                else
                    fK = 0.0f;
                float fPhase;
                float fGauss = GetRandomSample(0.0f, 1.0f);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                fPhase = (float)(rand() / 32767.0f);
                fPhase = 2.0f * fPhase * 3.1415927410125732f;
#else
                fPhase = (float)(rand() / 32767.0);
                fPhase = 2.0f * fPhase * 3.1415927410125732;
#endif
                ppfRowsFC[i][j] = fGauss * fK * (float)sin(fPhase);
            }
        }
    }
    FillWaterUtilityTextures(&bDirty);
}

// Type location src: inferred.
struct HeightMapRect
{
    float m_fLeft, m_fRight, m_fTop, m_fBottom;  // Name src: inferred
};

// Name src: inferred.
// FUNCTION PC1.2.1 0x007E17D0 XB1.2.1 0x826FC8B0 PC1.2 0x007F07D0 PC1.1 0x00881400 PC1.0 0x00882F90 XB1.0 ?.
void WaterShaderHeightMap::Render(NiGeometry* apGeometry, BSRenderedTexture** appSource, BSRenderedTexture** appTarget, bool abFullRect)
{
    if (!bReady)
        InitializeUtilityBuffers();
    NiRenderTargetGroup* pGroup = ((NiD3DRenderer*)NiRenderer::GetRenderer())->GetDefaultRenderTargetGroup();
    UInt32 uiTextureWidth = (*appSource)->GetWidth();
    float fRatioX = (float)pGroup->GetWidth(0) / (float)uiTextureWidth;
    pGroup = ((NiD3DRenderer*)NiRenderer::GetRenderer())->GetDefaultRenderTargetGroup();
    UInt32 uiTextureHeight = (*appSource)->GetHeight();
    float fRatioY = (float)pGroup->GetHeight(0) / (float)uiTextureHeight;
    HeightMapRect kRect;
    kRect.m_fLeft = 0.0f;
    kRect.m_fRight = 1.0f;
    kRect.m_fTop = 1.0f;
    kRect.m_fBottom = 0.0f;
    if (g_bBlurP20Flag)
    {
        fRatioX = 1.0f;
        fRatioY = 1.0f;
    }
    float fInvWidth = 0.5f / (float)((*appSource)->GetWidth());
    float fInvHeight = 0.5f / (float)((*appSource)->GetHeight());
    afTexRatio0[0] = fRatioX;
    afTexRatio0[1] = fRatioY;
    afTexRatio0[2] = fInvWidth + 0.0f;
    afTexRatio0[3] = 0.0f + fInvHeight;
    if (abFullRect)
    {
        kRect.m_fRight = 1.0f;
        kRect.m_fTop = 1.0f;
    }
    else
    {
        kRect.m_fRight = fRatioX;
        kRect.m_fTop = fRatioY;
    }
    UInt32 uiClear = BSShaderManager::bSLIMode ? 7 : 0;
    SInt32 iCount = WaterShaderHeightMap::iLog2GridResolution;
    NiPointer<BSRenderedTexture>* pTexA = &spTexture4;
    NiPointer<BSRenderedTexture>* pTexB = &spF0;
    NiPointer<BSRenderedTexture>* pTexC = &spF4;
    if (!*pTexA)
        *pTexA = BSShaderManager::pTextureManager->BorrowRenderedTexture(BSShaderManager::pRenderer, BSTextureManager::TEX_TESWATER_FFT);
    if (!*pTexB)
        *pTexB = BSShaderManager::pTextureManager->BorrowRenderedTexture(BSShaderManager::pRenderer, BSTextureManager::TEX_TESWATER_FFT);
    if (!*pTexC)
        *pTexC = BSShaderManager::pTextureManager->BorrowRenderedTexture(BSShaderManager::pRenderer, BSTextureManager::TEX_TESWATER_FFT);
    // Two smart-pointer slots ping-pong: each pass renders into spDst, then the previous result becomes the shader's
    // source texture (spTexture5) and the slots swap.
    NiPointer<BSRenderedTexture> spDst = *pTexB;
    spTexture5 = *pTexC;
    NiPointer<BSRenderedTexture> spSrc = spTexture5;
    NiPointer<BSRenderedTexture> spTmp = 0;
    uiMode = 0;
    BSRenderedTexture::StartOffscreen(uiClear, (*pTexA)->GetRenderTargetGroup());
    ((NiD3DRenderer*)NiRenderer::GetRenderer())->SetScreenSpaceCameraData((const NiRect<float>*)&kRect);
    ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
    BSRenderedTexture::StopOffscreen();
    spTexture5 = *pTexA;
    uiMode = 3;
    BSRenderedTexture::StartOffscreen(uiClear, spDst->GetRenderTargetGroup());
    ((NiD3DRenderer*)NiRenderer::GetRenderer())->SetScreenSpaceCameraData((const NiRect<float>*)&kRect);
    ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
    BSRenderedTexture::StopOffscreen();
#define HEIGHTMAP_SWAP() spTmp = spSrc; spTexture5 = spDst; spSrc = spTexture5; spDst = spTmp;
    HEIGHTMAP_SWAP()
    uiMode = 1;
    BSRenderedTexture::StartOffscreen(uiClear, spDst->GetRenderTargetGroup());
    ((NiD3DRenderer*)NiRenderer::GetRenderer())->SetScreenSpaceCameraData((const NiRect<float>*)&kRect);
    ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
    BSRenderedTexture::StopOffscreen();
    SInt32 i;
    for (i = 0; i < iCount; ++i)
    {
        m_fPassNum = (float)i * 0.0625f + 0.03125f;
        BSRenderedTexture::StartOffscreen(uiClear, spDst->GetRenderTargetGroup());
        ((NiD3DRenderer*)NiRenderer::GetRenderer())->SetScreenSpaceCameraData((const NiRect<float>*)&kRect);
        ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
        HEIGHTMAP_SWAP()
        BSRenderedTexture::StopOffscreen();
    }
    uiMode = 4;
    BSRenderedTexture::StartOffscreen(uiClear, spDst->GetRenderTargetGroup());
    ((NiD3DRenderer*)NiRenderer::GetRenderer())->SetScreenSpaceCameraData((const NiRect<float>*)&kRect);
    ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
    BSRenderedTexture::StopOffscreen();
    HEIGHTMAP_SWAP()
    uiMode = 2;
    for (i = 0; i < iCount; ++i)
    {
        m_fPassNum = (float)i * 0.0625f + 0.03125f;
        BSRenderedTexture::StartOffscreen(uiClear, (i == iCount - 1 ? (BSRenderedTexture*)*appSource : (BSRenderedTexture*)spDst)->GetRenderTargetGroup());
        ((NiD3DRenderer*)NiRenderer::GetRenderer())->SetScreenSpaceCameraData((const NiRect<float>*)&kRect);
        ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
        if (i == iCount - 1)
            spTexture5 = *appSource;
        else
        {
            HEIGHTMAP_SWAP()
        }
        BSRenderedTexture::StopOffscreen();
    }
#undef HEIGHTMAP_SWAP
    if (WaterShaderHeightMap::bNormals)
        uiMode = 5;
    else
        uiMode = 6;
    BSRenderedTexture::StartOffscreen(uiClear, (*appTarget)->GetRenderTargetGroup());
    ((NiD3DRenderer*)NiRenderer::GetRenderer())->SetScreenSpaceCameraData((const NiRect<float>*)&kRect);
    ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
    BSRenderedTexture::StopOffscreen();
    BSShaderManager::pTextureManager->ReturnRenderedTexture(*pTexA);
    BSShaderManager::pTextureManager->ReturnRenderedTexture(*pTexB);
    BSShaderManager::pTextureManager->ReturnRenderedTexture(*pTexC);
    *pTexA = 0;
    *pTexB = 0;
    *pTexC = 0;
}

// Builds the height map pass.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007DFEE0 XB1.2.1 0x826FB590 PC1.2 0x007EEEE0 PC1.1 0x0087FCC0 PC1.0 0x00881850 XB1.0 ?.
bool WaterShaderHeightMap::CreateHeightMapPass()
{
    if (!(NiD3DPass*)spPassD4)
    {
        spPassD4 = NiD3DPass::CreateNewPass();
        NiPointer<NiD3DTextureStage> spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        spStage->SetFilterMode(NiTexturingProperty::FILTER_NEAREST);
        spPassD4->SetStage(spPassD4->m_uiCurrentStage, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 1, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        spStage->SetFilterMode(NiTexturingProperty::FILTER_NEAREST);
        spPassD4->SetStage(spPassD4->m_uiCurrentStage, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 2, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        spStage->SetFilterMode(NiTexturingProperty::FILTER_NEAREST);
        spPassD4->SetStage(spPassD4->m_uiCurrentStage, spStage);
    }
    spPassD4->SetRenderState(D3DRS_ZENABLE, 0, false);
    spPassD4->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    spPassD4->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    spPassD4->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    spPassD4->SetRenderState(D3DRS_COLORWRITEENABLE, 15, false);
    spPassD4->m_spVertexShader = (NiD3DVertexShader*)m_spVertexShader;
    spPassD4->m_spPixelShader = (NiD3DPixelShader*)apkPixelShaders[0];
    return true;
}

// FUNCTION PC1.2.1 0x007DF7A0 XB1.2.1 0x826FB120 PC1.2 0x007EE7A0 PC1.1 0x0087F550 PC1.0 0x008810E0 XB1.0 ?.
WaterShaderHeightMap::~WaterShaderHeightMap()
{
    for (UInt32 i = 0; i < 7; ++i)
        apkPixelShaders[i] = 0;
    m_spVertexShader = 0;
    spPassD4 = 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x007DFBD0 XB1.2.1 0x826FAB88 PC1.2 0x007EEBD0 PC1.1 0x0087F9A0 PC1.0 0x00881530 XB1.0 ?.
void WaterShaderHeightMap::LoadHeightMapShaders()
{
    BSShader::tshader kVertex;
    kVertex.pFilename = "imagespace\\1x\\v\\base.v.hlsl";
    kVertex.pMacros[0].Name = 0;
    kVertex.pMacros[0].Definition = 0;
    kVertex.pMacros[1].Name = 0;
    memset(&kVertex.pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    char szPath[0x104];
    char szName[0x104];
    BSShader::MakePath(kVertex.pFilename, szPath);
    sprintf(szName, "WATERHMAP.vso");
    m_spVertexShader = BSShader::CompileVertexShaderHLSL(szPath, kVertex.pMacros, "vs_1_1", szName, 0, 0);
    const char* pcProfile = "ps_1_3";
    if (BSShaderManager::eShaderLevel >= 2)
        pcProfile = "ps_2_0";
    BSShader::tshader akPixel[7];
    akPixel[0].pFilename = "water\\2_ab\\p\\waterhmap.p.hlsl";
    akPixel[0].pMacros[0].Name = "WATER_SPECTRUM";
    akPixel[0].pMacros[0].Definition = "";
    akPixel[0].pMacros[1].Name = 0;
    memset(&akPixel[0].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akPixel[1].pFilename = "water\\2_ab\\p\\waterhmap.p.hlsl";
    akPixel[1].pMacros[0].Name = "HORIZONTAL_BUTTERFLY";
    akPixel[1].pMacros[0].Definition = "";
    akPixel[1].pMacros[1].Name = 0;
    memset(&akPixel[1].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akPixel[2].pFilename = "water\\2_ab\\p\\waterhmap.p.hlsl";
    akPixel[2].pMacros[0].Name = "VERTICAL_BUTTERFLY";
    akPixel[2].pMacros[0].Definition = "";
    akPixel[2].pMacros[1].Name = 0;
    memset(&akPixel[2].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akPixel[3].pFilename = "water\\2_ab\\p\\waterhmap.p.hlsl";
    akPixel[3].pMacros[0].Name = "HORIZONTAL_SCRAMBLE";
    akPixel[3].pMacros[0].Definition = "";
    akPixel[3].pMacros[1].Name = 0;
    memset(&akPixel[3].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akPixel[4].pFilename = "water\\2_ab\\p\\waterhmap.p.hlsl";
    akPixel[4].pMacros[0].Name = "VERTICAL_SCRAMBLE";
    akPixel[4].pMacros[0].Definition = "";
    akPixel[4].pMacros[1].Name = 0;
    memset(&akPixel[4].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akPixel[5].pFilename = "water\\2_ab\\p\\waterhmap.p.hlsl";
    akPixel[5].pMacros[0].Name = "NORMALS";
    akPixel[5].pMacros[0].Definition = "";
    akPixel[5].pMacros[1].Name = 0;
    memset(&akPixel[5].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akPixel[6].pFilename = "water\\2_ab\\p\\waterhmap.p.hlsl";
    akPixel[6].pMacros[0].Name = "FILTER";
    akPixel[6].pMacros[0].Definition = "";
    akPixel[6].pMacros[1].Name = 0;
    memset(&akPixel[6].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    for (SInt32 i = 0; i < 7; ++i)
    {
        if (akPixel[i].pFilename)
        {
            BSShader::MakePath(akPixel[i].pFilename, szPath);
            sprintf(szName, "WATERHMAP%03i.pso", i);
            apkPixelShaders[i] = BSShader::CompilePixelShaderHLSL(szPath, akPixel[i].pMacros, pcProfile, szName, 0, 1);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool WaterShaderHeightMap::IsActive() const
{
    return 1;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x007E1430 XB1.2.1 0x826FC738 PC1.2 0x007F0430 PC1.1 0x00880FD0 PC1.0 0x00882B60 XB1.0 ?.
BSShaderManager::SDInfo* WaterShaderHeightMap::CreateShader()
{
    WaterShaderHeightMap* pShader;
    BSShaderManager::SDInfo* pPair = new BSShaderManager::SDInfo;
    pPair->spShaderDecl = NiDX9ShaderDeclaration::Create(BSShaderManager::pRenderer, 2, 1);
    pPair->spShaderDecl->SetEntry(0, 0, 0, 2, 0);
    pPair->spShaderDecl->SetEntry(1, 7, 5, 1, 0);
    NiObject* pDecl = (NiDX9ShaderDeclaration*)pPair->spShaderDecl;
    if (pDecl)
        pDecl->IsKindOf(&NiObject::ms_RTTI);
    pShader = new WaterShaderHeightMap;
    pShader->Initialize();
    pShader->LoadHeightMapShaders();
    pShader->CreateHeightMapPass();
    pShader->CreateConstantMaps();
    pShader->SetShaderDecl((NiD3DShaderDeclaration*)(NiDX9ShaderDeclaration*)pPair->spShaderDecl);
    pPair->spShader = pShader;
    return pPair;
}

// Standard normal distribution: { x, P(X <= x) } from the median out to the upper tail.
// GLOBAL PC1.2.1 0x00B2D638 XB1.2.1 ? PC1.2 0x00B284E8 PC1.1 0x00AE7990 PC1.0 0x00AD2380 XB1.0 ?. Name src: inferred
float g_afShaderSampleValues[53][2] = {
    { 0.0f, 0.5f },
    { 0.01f, 0.504f },
    { 0.02f, 0.508f },
    { 0.03f, 0.512f },
    { 0.06f, 0.5239f },
    { 0.08f, 0.5319f },
    { 0.11f, 0.5438f },
    { 0.13f, 0.5517f },
    { 0.16f, 0.5636f },
    { 0.18f, 0.5714f },
    { 0.21f, 0.5832f },
    { 0.23f, 0.591f },
    { 0.26f, 0.6026f },
    { 0.28f, 0.6103f },
    { 0.31f, 0.6217f },
    { 0.34f, 0.6331f },
    { 0.36f, 0.6406f },
    { 0.39f, 0.6517f },
    { 0.42f, 0.6628f },
    { 0.44f, 0.67f },
    { 0.47f, 0.6808f },
    { 0.5f, 0.6915f },
    { 0.53f, 0.7019f },
    { 0.56f, 0.7123f },
    { 0.59f, 0.7224f },
    { 0.62f, 0.7324f },
    { 0.65f, 0.7422f },
    { 0.68f, 0.7517f },
    { 0.71f, 0.7611f },
    { 0.74f, 0.7703f },
    { 0.78f, 0.7823f },
    { 0.81f, 0.791f },
    { 0.85f, 0.8023f },
    { 0.88f, 0.8106f },
    { 0.92f, 0.8212f },
    { 0.96f, 0.8315f },
    { 1.0f, 0.8413f },
    { 1.04f, 0.8508f },
    { 1.09f, 0.8621f },
    { 1.13f, 0.8708f },
    { 1.18f, 0.881f },
    { 1.23f, 0.8907f },
    { 1.29f, 0.9015f },
    { 1.35f, 0.9115f },
    { 1.41f, 0.9207f },
    { 1.48f, 0.9306f },
    { 1.56f, 0.9406f },
    { 1.65f, 0.9505f },
    { 1.76f, 0.9608f },
    { 1.89f, 0.9706f },
    { 2.06f, 0.9803f },
    { 2.33f, 0.9901f },
    { 99.0f, 1.0f },
};

// Builds the temporary grid rows and feeds them to the setup helpers.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007E15C0 XB1.2.1 0x826FD368 PC1.2 0x007F05C0 PC1.1 0x00881150 PC1.0 0x00882CE0 XB1.0 ?.
void WaterShaderHeightMap::Do_InitializeUtilityBuffers()
{
    ppfRowsF8 = new float*[WaterShaderHeightMap::iGridResolution + 1];
    ppfRowsFC = new float*[WaterShaderHeightMap::iGridResolution + 1];
    for (SInt32 i = 0; i < WaterShaderHeightMap::iGridResolution + 1; ++i)
    {
        ppfRowsF8[i] = new float[WaterShaderHeightMap::iGridResolution + 1];
        ppfRowsFC[i] = new float[WaterShaderHeightMap::iGridResolution + 1];
    }
    FillWaterUtilityBuffers();
    FillFFTUtilityTextures(WaterShaderHeightMap::iGridResolution, WaterShaderHeightMap::iLog2GridResolution);
    for (SInt32 i = 0; i < WaterShaderHeightMap::iGridResolution + 1; ++i)
    {
        delete ppfRowsF8[i];
        delete ppfRowsFC[i];
    }
    delete ppfRowsF8;
    delete ppfRowsFC;
    ppfRowsF8 = 0;
    ppfRowsFC = 0;
    bReady = 1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007E0CB0 XB1.2.1 0x826FAE28 PC1.2 0x007EFCB0 PC1.1 0x008808B0 PC1.0 0x00882440 XB1.0 ?.
void WaterShaderHeightMap::FreeUpTextureMemory()
{
    if (spTexture2)
        BSShaderManager::pTextureManager->ReturnRenderedTexture(spTexture2);
    if (spTexture3)
        BSShaderManager::pTextureManager->ReturnRenderedTexture(spTexture3);
    if (spTexture4)
        BSShaderManager::pTextureManager->ReturnRenderedTexture(spTexture4);
    if (spTexture0)
        BSShaderManager::pTextureManager->ReturnRenderedTexture(spTexture0);
    if (spTexture1)
        BSShaderManager::pTextureManager->ReturnRenderedTexture(spTexture1);
    if (spF0)
        BSShaderManager::pTextureManager->ReturnRenderedTexture(spF0);
    if (spF4)
        BSShaderManager::pTextureManager->ReturnRenderedTexture(spF4);
    spTexture2 = 0;
    spTexture3 = 0;
    spTexture4 = 0;
    spTexture0 = 0;
    spTexture1 = 0;
    spF0 = 0;
    spF4 = 0;
    spTexture5 = 0;
    bReady = 0;
}

#ifdef XENON
// The Xbox builds the grid rows on the render thread.
// Type location src: inferred.
// CLASS WaterShaderHeightMapInitTask. Name src: inferred
class WaterShaderHeightMapInitTask : public NiXenonRendererTask
{
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    WaterShaderHeightMapInitTask(WaterShaderHeightMap* apShader) : pShader(apShader) {}
    // FUNCTION PC1.2.1 - XB1.2.1 0x826FD4C0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual void DoTask()
    {
        pShader->Do_InitializeUtilityBuffers();
        delete this;
    }

    WaterShaderHeightMap* pShader; // 0C. Name src: inferred
};
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007E1710 XB1.2.1 0x826FB888 PC1.2 0x007F0710 PC1.1 0x00881280 PC1.0 0x00882E10 XB1.0 ?.
void WaterShaderHeightMap::InitializeUtilityBuffers()
{
    if (!spTexture3)
        spTexture3 = BSShaderManager::pTextureManager->BorrowRenderedTexture(((NiD3DRenderer*)BSShaderManager::pRenderer), BSTextureManager::TEX_TESWATER_SCRAMBLEMAP);
    if (!spTexture2)
        spTexture2 = BSShaderManager::pTextureManager->BorrowRenderedTexture(((NiD3DRenderer*)BSShaderManager::pRenderer), BSTextureManager::TEX_TESWATER_IFFT_BUTTERFLYMAP);
    if (!spTexture0)
        spTexture0 = BSShaderManager::pTextureManager->BorrowRenderedTexture(((NiD3DRenderer*)BSShaderManager::pRenderer), BSTextureManager::TEX_TESWATER_HIGH_W);
    if (!spTexture1)
        spTexture1 = BSShaderManager::pTextureManager->BorrowRenderedTexture(((NiD3DRenderer*)BSShaderManager::pRenderer), BSTextureManager::TEX_TESWATER_HIGH_AMPLITUDE);
#ifdef XENON
    ((NiXenonRenderer*)NiRenderer::GetRenderer())->AddTask(new WaterShaderHeightMapInitTask(this), NiTaskManager::MEDIUM);
#else
    Do_InitializeUtilityBuffers();
#endif
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x007DF580 XB1.2.1 0x826FA770 PC1.2 0x007EE580 PC1.1 0x0087F390 PC1.0 0x00880F20 XB1.0 ?.
float GetRandomSample(float afBase, float afScale)
{
    UInt32 uiIndex = 0;
    float fRandom = (float)rand() / 32767.0f;
    float fSample;
    if (fRandom >= 0.5)
    {
        while (fRandom > g_afShaderSampleValues[uiIndex][1])
            ++uiIndex;
        fSample = g_afShaderSampleValues[uiIndex - 1][0];
    }
    else
    {
        fRandom = 1.0f - fRandom;
        while (fRandom > g_afShaderSampleValues[uiIndex][1])
            ++uiIndex;
        fSample = 1.0f - g_afShaderSampleValues[uiIndex - 1][0];
    }
    return fSample * afScale + afBase;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x007DF640 XB1.2.1 0x826FA850 PC1.2 0x007EE640 PC1.1 0x0087F440 PC1.0 0x00880FD0 XB1.0 ?.
float WaterShaderHeightMap::Phillips(float kx, float ky)
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    float fAngle = (float)(WaterShaderHeightMap::fWindDirection * 3.1415927410125732 / 180.0);
    float fScale = (float)(WaterShaderHeightMap::fAmplitude / 100000.0f);
    float fSteep = (float)((double)(WaterShaderHeightMap::fWindVelocity * WaterShaderHeightMap::fWindVelocity) / 9.8100004196167);
    float fRate = (float)((double)fSteep / 75.0f);
    float fNorm = kx * kx + ky * ky;
    float fDot = (float)(cos(fAngle) * kx + sin(fAngle) * ky);
    if (0.0f > fDot)
        fDot = 0.0f;
    float fBase = exp((float)(-1.0 / (double)(fSteep * fSteep * fNorm)));
    float fWeight = (float)(fBase * ((double)fDot * fDot) * fScale / ((double)fNorm * fNorm * fNorm));
    float fFalloff = exp((float)(-fNorm * fRate * fRate));
    if (fDot < 0.0)
        fWeight = (float)(fWeight * 0.25);
#else
    float fAngle = WaterShaderHeightMap::fWindDirection * 3.1415927f / 180.0f;
    float fScale = WaterShaderHeightMap::fAmplitude / 100000.0f;
    float fSteep = WaterShaderHeightMap::fWindVelocity * WaterShaderHeightMap::fWindVelocity / 9.81f;
    float fRate = fSteep / 75.0f;
    float fNorm = kx * kx + ky * ky;
    float fDot = cos(fAngle) * kx + sin(fAngle) * ky;
    if (0.0f > fDot)
        fDot = 0.0f;
    float fWeight = exp(-1.0f / (fSteep * fSteep * fNorm)) * (fDot * fDot) * fScale / (fNorm * fNorm * fNorm);
    float fFalloff = exp(-fNorm * fRate * fRate);
    if (fDot < 0.0f)
        fWeight = fWeight * 0.25f;
#endif
    return fFalloff * fWeight;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x007DF560 XB1.2.1 ? PC1.2 F0x007EE560 PC1.1 F0x00884450 PC1.0 F0x00885FC0 XB1.0 ?.
bool WaterShaderHeightMap::SetupGeometry(NiGeometry* apGeometry)
{
    apGeometry->GetProperty(NiProperty::SHADE);
    return true;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x007DF570 XB1.2.1 ? PC1.2 F0x00808DE0 PC1.1 F0x00886FC0 PC1.0 F0x00888B00 XB1.0 ?.
UInt32 WaterShaderHeightMap::PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound)
{
    return NiD3DShader::PreProcessPipeline(pkGeometry, pkSkin, pkRendererData, pkState, pkEffects, kWorld, kWorldBound);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x007E2D40 XB1.2.1 ? PC1.2 F0x007EE570 PC1.1 F0x00886F90 PC1.0 F0x00888AF0 XB1.0 ?.
bool WaterShaderHeightMap::Initialize()
{
    return BSShader::Initialize();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008C4830 XB1.2.1 ? PC1.2 F0x00418E80 PC1.1 F0x00417FD0 PC1.0 F0x00807960 XB1.0 ?.
SInt32 WaterShaderHeightMap::GetShaderType()
{
    return 16;
}
