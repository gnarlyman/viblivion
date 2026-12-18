// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/particleshaderproperty.cpp).
#include "BSShader/ParticleShader.h"
#include "BSShader/ImageSpaceManager.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/MenuBGShader.h"
#include "BSShader/ParticleShaderProperty.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiBinaryStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include <math.h>
#include <new>
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/IOManager.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Types.h"
#include <windows.h>
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "TESShared/BSFadeNode.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "TESShared/ModelLoader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/DisintegrateArmorEffect.h"
#include "Oblivion/Magic/MagicHitEffect.h"
#include "Oblivion/Magic/MagicModelHitEffect.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/TES.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectACTI.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/BSTimer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "TESShared/Animation.h"
#include "TESShared/Magic/EffectItem.h"

// FUNCTION PC1.2.1 0x007E5950 XB1.2.1 0x82701068 PC1.2 0x007F4970 PC1.1 0x00889BF0 PC1.0 0x0088B730 XB1.0 ?.

// INIT PC1.2.1 0x00A11640 XB1.2.1 ? PC1.2 0x00A04C10 PC1.1 0x009EE550 PC1.0 0x009DCF60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B46058 XB1.2.1 0x82A8A814 PC1.2 0x00BA1BD8 PC1.1 0x00B6C044 PC1.0 0x00B52964 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(ParticleShaderProperty, BSShaderProperty);

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007E5810 XB1.2.1 0x82701018 PC1.2 0x007F4830 PC1.1 0x00889AC0 PC1.0 0x0088B600 XB1.0 ?.
NiObject* ParticleShaderProperty::CreateClone(NiCloningProcess& arCloneData)
{
    ParticleShaderProperty* pClone = new ParticleShaderProperty;
    BSShaderProperty::CopyMembers(pClone, arCloneData);
    return pClone;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007E5890 XB1.2.1 0x827000E0 PC1.2 0x007F48B0 PC1.1 0x00889B30 PC1.0 0x0088B670 XB1.0 ?.
BSShaderProperty::RenderPassList* ParticleShaderProperty::GetRenderPasses(NiGeometry* apGeom, SInt32 aiEnabledPasses, UInt32* asCount, bool abUpdateList)
{
    if (!pRenderPassList.GetSize())
    {
        RenderPass* pPass = new RenderPass(apGeom, BSSM_PARTICLE, 1, 0, 0);
        pRenderPassList.AddHead(pPass);
    }
    return &pRenderPassList;
}

// Name src: EXE. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007E5970 XB1.2.1 0x82700FA0 PC1.2 0x007F4990 PC1.1 0x00889C10 PC1.0 0x0088B750 XB1.0 ?.
void ParticleShaderProperty::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    BSShaderProperty::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007E46F0 XB1.2.1 0x826FFBA0 PC1.2 0x007F3720 PC1.1 0x008889A0 PC1.0 0x0088A4E0 XB1.0 ?.
bool ParticleShaderProperty::SetupGeometry(NiGeometry* apGeometry)
{
    pMyGeometry = apGeometry;
    return true;
}

// Per-particle index table, four copies of the index per particle.
// GLOBAL PC1.2.1 0x00B46044 XB1.2.1 0x82A8A800 PC1.2 0x00BA1BC4 PC1.1 0x00B6C030 PC1.0 0x00B52950 XB1.0 ?. Name src: inferred
float* g_pfParticleIndices;

// Builds the particle index table on first use.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007E48E0 XB1.2.1 0x826FFE08 PC1.2 0x007F3910 PC1.1 0x00888BA0 PC1.0 0x0088A6E0 XB1.0 ?.
float* GetParticleIndices()
{
    if (!g_pfParticleIndices)
    {
        UInt32 uiCount = ParticleShader::GetNumParticles();
        g_pfParticleIndices = new float[uiCount * 4];
        for (UInt32 i = 0; i < uiCount; i++)
        {
            float fIndex = (float)i;
            g_pfParticleIndices[i * 4 + 0] = fIndex;
            g_pfParticleIndices[i * 4 + 1] = fIndex;
            g_pfParticleIndices[i * 4 + 2] = fIndex;
            g_pfParticleIndices[i * 4 + 3] = fIndex;
        }
    }
    return g_pfParticleIndices;
}

// Live ParticleShaderProperty count; the last one frees the index table.
// GLOBAL PC1.2.1 0x00B46048 XB1.2.1 ? PC1.2 0x00BA1BC8 PC1.1 0x00B6C034 PC1.0 0x00B52954 XB1.0 ?. Name src: inferred
static SInt32 g_uiParticleShaderPropertyCount;

// FUNCTION PC1.2.1 0x007E56F0 XB1.2.1 0x82700EB0 PC1.2 0x007F4710 PC1.1 0x008899A0 PC1.0 0x0088B4E0 XB1.0 ?.
ParticleShaderProperty::~ParticleShaderProperty()
{
    spBaseTexture = 0;
    TargetArray.RemoveAll();
    delete pInstanceData;
    if (--g_uiParticleShaderPropertyCount == 0)
    {
        delete g_pfParticleIndices;
        g_pfParticleIndices = 0;
    }
}

float* GetParticleIndices();
// Live particle shader properties.
// GLOBAL PC1.2.1 0x00B46048 XB1.2.1 ? PC1.2 0x00BA1BC8 PC1.1 0x00B6C034 PC1.0 0x00B52954 XB1.0 ?. Name src: inferred
extern SInt32 g_uiParticleShaderPropertyCount;

// FUNCTION PC1.2.1 0x007E5460 XB1.2.1 0x82700C90 PC1.2 0x007F4490 PC1.1 0x008896E0 PC1.0 0x0088B220 XB1.0 ?.
ParticleShaderProperty::ParticleShaderProperty() : spBaseTexture(0), TargetArray(10, 10)
{
    spBaseTexture = 0;
    iParticleCount = 0;
    fMaxParticleRatio = 1.0f;
    fTimer = 0.0f;
    kPreciseTimer = 0.0f;
    fLifetime = 0.0f;
    fLifeVar = 0.0f;
    fNormalSpeed = 0.0f;
    fNormalAcceleration = 0.0f;
    Velocity = NiPoint3(0.0f, 0.0f, 0.0f);
    Acceleration = NiPoint3(0.0f, 0.0f, 0.0f);
    Color1 = NiColorA(0.0f, 0.0f, 0.0f, 0.0f);
    Color2 = NiColorA(0.0f, 0.0f, 0.0f, 0.0f);
    Color3 = NiColorA(0.0f, 0.0f, 0.0f, 0.0f);
    eEmitterType = 0;
    bWorldspace = true;
    fAlpha = 1.0f;
    TargetArray.RemoveAll();
    GetParticleIndices();
    pMyGeometry = 0;
    UInt32 uiCount = ParticleShader::GetNumParticles();
    pInstanceData = new ParticleShader::ParticleData[uiCount];
    memset(this->pInstanceData, 0, uiCount * sizeof(ParticleShader::ParticleData));
    g_uiParticleShaderPropertyCount++;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00739670 XB1.2.1 0x825A3C98 PC1.2 0x00532FE0 PC1.1 0x007035F0 PC1.0 0x00703850 XB1.0 ?.

// FUNCTION PC1.2.1 0x004B2E30 XB1.2.1 ? PC1.2 0x004B2B90 PC1.1 0x007014F0 PC1.0 0x00701750 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007E56E0 XB1.2.1 0x82859040 PC1.2 0x007BFF20 PC1.1 0x008171E0 PC1.0 0x00814F30 XB1.0 ?.
SInt32 MenuBGShader::GetShaderType()
{
    return 0xE;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007E4700 XB1.2.1 0x826FFBB0 PC1.2 0x007F3730 PC1.1 0x008889B0 PC1.0 0x0088A4F0 XB1.0 ?.
void ParticleShaderProperty::RewindTimer(NiTime afNewTime)
{
    kPreciseTimer = afNewTime;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007E4800 XB1.2.1 0x826FFD00 PC1.2 0x007F3830 PC1.1 0x00888AB0 PC1.0 0x0088A5F0 XB1.0 ?.
void ParticleShaderProperty::InitParticleData(NiTime afTime)
{
    UInt32 uiCount = ParticleShader::GetNumParticles();
    float fRange = (fLifeVar + fLifeVar) / fLifetime;
    float fBase = (fLifetime - fLifeVar) / fLifetime;
    fTimer = 0.0f;
    kPreciseTimer = afTime;
    for (UInt32 i = 0; i < uiCount; i++)
    {
        pInstanceData[i].fXPos = 3.402823466e+38f;
        pInstanceData[i].fYPos = 3.402823466e+38f;
        pInstanceData[i].fZPos = 3.402823466e+38f;
        pInstanceData[i].fBirthTime = -10000.0f;
        pInstanceData[i].fXVel = 0.0f;
        pInstanceData[i].fYVel = 0.0f;
        pInstanceData[i].fZVel = 0.0f;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        pInstanceData[i].fLifeAdjust = (float)(rand() / 32767.0f) * fRange + fBase;
#else
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        pInstanceData[i].fLifeAdjust = (float)(rand() / 32767.0f) * fRange + fBase;
#else
        pInstanceData[i].fLifeAdjust = (float)(rand() / 32767.0) * fRange + fBase;
#endif
#endif
    }
    iParticleCount = 0;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007E59C0 XB1.2.1 0x827010B8 PC1.2 0x007F49E0 PC1.1 0x00889C60 PC1.0 0x0088B7A0 XB1.0 ?.
void ParticleShaderProperty::CollectGeometryRecursive(NiAVObject* apObject)
{
    if (!apObject)
        return;
    if (apObject->IsKindOf(&NiTriBasedGeom::ms_RTTI))
    {
        NiProperty* pShade = apObject->GetProperty(NiProperty::SHADE);
        if (!NiObject::IsKindOf(&BSShaderLightingProperty::ms_RTTI, pShade))
            return;
        NiProperty* pMaterial = apObject->GetProperty(NiProperty::MATERIAL);
        if (pMaterial && ((NiMaterialProperty*)pMaterial)->GetDiffuseColor() == NiColor::BLACK)
            return;
        NiPointer<NiAVObject> spObject = apObject;
        TargetArray.AddFirstEmpty(spObject);
        return;
    }
    NiNode* pNode = apObject->IsNode();
    if (!pNode)
        return;
    if (strncmp(pNode->GetName(), "Bip", 3) == 0)
        return;
    for (UInt32 i = 0; pNode->m_kChildren.m_usSize > i; i++)
        CollectGeometryRecursive(pNode->m_kChildren.m_usSize <= i ? 0 : pNode->m_kChildren.GetAt(i).m_pObject);
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007E5B50 XB1.2.1 0x82701248 PC1.2 0x007F4B70 PC1.1 0x00889DE0 PC1.0 0x0088B920 XB1.0 ?.
void ParticleShaderProperty::CollectCollisionBonesRecursive(NiAVObject* apObject)
{
    if (!apObject)
        return;
    NiCollisionObject* pCollision = apObject->GetCollisionObject();
    NiNode* pNode = apObject->IsNode();
    if (pCollision)
    {
        if (!pNode)
            return;
        NiPointer<NiAVObject> spObject = apObject;
        TargetArray.AddFirstEmpty(spObject);
    }
    if (!pNode)
        return;
    for (UInt32 i = 0; pNode->m_kChildren.m_usSize > i; i++)
        CollectCollisionBonesRecursive(pNode->m_kChildren.m_usSize <= i ? 0 : pNode->m_kChildren.GetAt(i).m_pObject);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007E5C30 XB1.2.1 0x82701320 PC1.2 0x007F4C50 PC1.1 0x00889EB0 PC1.0 0x0088B9F0 XB1.0 ?.
void ParticleShaderProperty::CollectTargets(NiAVObject* apObject)
{
    ParticleShaderProperty* pCollector = this;
    pCollector->TargetArray.RemoveAll();
    switch (eEmitterType)
    {
    case 0:
        pCollector->CollectGeometryRecursive(apObject);
        break;
    case 1:
        pCollector->CollectCollisionBonesRecursive(apObject);
        break;
    case 2:
    {
        NiPointer<NiAVObject> spNode = apObject;
        pCollector->TargetArray.AddFirstEmpty(spNode);
        break;
    }
    }
    pCollector->TargetArray.Compact();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x007E56E0 XB1.2.1 ? PC1.2 F0x007BFF20 PC1.1 F0x008171E0 PC1.0 F0x00814F30 XB1.0 ?.
SInt32 ParticleShaderProperty::GetShaderPropertyType()
{
    return 14;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007E4D20 XB1.2.1 0x827006B8 PC1.2 0x007F3D50 PC1.1 0x00888FD0 PC1.0 0x0088AB10 XB1.0 ?.
void ParticleShaderProperty::GenerateFromGeometry(UInt32 aiIndex)
{
    NiPoint3 kPos;
    NiPoint3 kDir;
    if (TargetArray.m_usSize > 0)
    {
        NiAVObject* pObject;
        do
            pObject = ((NiAVObject**)TargetArray.m_pBase)[(UInt32)rand() % TargetArray.m_usSize];
        while (!pObject);
        NiAVObject* pParent;
        if (static_cast<NiNode*>(pObject)->m_kChildren.GetEffectiveSize() > 0 && (pParent = pObject->GetParent()) != 0)
        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            float fRand = (float)(rand() / 32767.0f);
#else
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            float fRand = (float)(rand() / 32767.0f);
#else
            float fRand = (float)(rand() / 32767.0);
#endif
#endif
            double fInv = 1.0f - fRand;
            NiPoint3 kA = pParent->GetWorldTransform().m_Translate * fInv;
            NiPoint3 kB = pObject->GetWorldTransform().m_Translate * fRand;
            kPos = kB + kA;
            float fZ = NiSymmetricRandom();
            kDir = NiPoint3(NiSymmetricRandom(), 0.0f, fZ);
            kDir.Unitize();
            kDir = pObject->GetWorldTransform().m_Rotate * kDir;
        }
        else
        {
            kPos = pObject->GetWorldTransform().m_Translate;
            float fZ = NiSymmetricRandom();
            float fY = NiSymmetricRandom();
            float fX = NiSymmetricRandom();
            kDir = NiPoint3(fX, fY, fZ);
            kDir.Unitize();
        }
    }
    else
    {
        kPos = NiPoint3::ZERO;
        kDir = NiPoint3::ZERO;
    }
    ((float*)pInstanceData)[aiIndex * 8 + 0] = kPos.x;
    ((float*)pInstanceData)[aiIndex * 8 + 1] = kPos.y;
    ((float*)pInstanceData)[aiIndex * 8 + 2] = kPos.z;
    ((float*)pInstanceData)[aiIndex * 8 + 3] = fTimer;
    ((float*)pInstanceData)[aiIndex * 8 + 4] = kDir.x;
    ((float*)pInstanceData)[aiIndex * 8 + 5] = kDir.y;
    ((float*)pInstanceData)[aiIndex * 8 + 6] = kDir.z;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007E4960 XB1.2.1 0x82700168 PC1.2 0x007F3990 PC1.1 0x00888C20 PC1.0 0x0088A760 XB1.0 ?.
void ParticleShaderProperty::GenerateFromRay(UInt32 aiIndex)
{
    NiPoint3 kPos = NiPoint3::ZERO;
    NiPoint3 kDir = NiPoint3::ZERO;
    if (TargetArray.m_usSize > 0)
    {
        NiAVObject* pObject;
        do
            pObject = ((NiAVObject**)TargetArray.m_pBase)[(UInt32)rand() % TargetArray.m_usSize];
        while (!pObject || !((NiGeometry*)pObject)->GetModelData());
        NiSkinInstance* pSkin = ((NiGeometry*)pObject)->GetSkinInstance();
        if (pSkin)
        {
            UInt32 uiBones = pSkin->GetSkinData()->GetBoneCount();
            NiAVObject* pBone = pSkin->GetBones()[(UInt32)rand() % uiBones];
            NiAVObject* pParent = pBone->GetParent();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            float fRand = (float)(rand() / 32767.0f);
#else
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            float fRand = (float)(rand() / 32767.0f);
#else
            float fRand = (float)(rand() / 32767.0);
#endif
#endif
            float fInv = 1.0f - fRand;
            NiPoint3 kA = pParent->GetWorldTransform().m_Translate * fInv;
            NiPoint3 kB = pBone->GetWorldTransform().m_Translate * fRand;
            kPos = kB + kA;
            fRand = NiSymmetricRandom();
            float fZ = fRand;
            fRand = NiSymmetricRandom();
            NiPoint3 kTmp;
            kTmp.x = fRand;
            kTmp.y = 0.0f;
            kTmp.z = fZ;
            kTmp.Unitize();
            kDir = pObject->GetWorldTransform().m_Rotate * kTmp;
        }
        else
        {
            NiGeometryData* pData = ((NiGeometry*)pObject)->GetModelData();
            UInt16 usCount = pData->GetVertexCount();
            UInt32 uiIndex = (UInt32)rand() % usCount;
            pData = ((NiGeometry*)pObject)->GetModelData();
            if (pData)
            {
                if (pData->GetAdditionalGeometryData() && pData->GetAdditionalGeometryData()->GetVBReady())
                {
                    NiGeometryDataIteratorNiPoint3 kVerts(0, 0, 0, false);
                    NiGeometryDataIteratorNiPoint3 kNorms(0, 0, 0, false);
                    if (pData->LockPackedVertexData(true))
                    {
                        pData->GetVerticesIterator(kVerts);
                        pData->GetNormalsIterator(kNorms);
                        kVerts.Get(uiIndex, kPos);
                        kNorms.Get(uiIndex, kDir);
                        pData->UnlockPackedVertexData();
                    }
                }
                else
                {
                    kPos = pData->GetVertices() ? pData->GetVertices()[uiIndex] : NiPoint3::ZERO;
                    kDir = pData->GetNormals() ? pData->GetNormals()[uiIndex] : NiPoint3::ZERO;
                }
                if (bWorldspace)
                {
                    kPos = pObject->GetWorldTransform() * kPos;
                    kDir = pObject->GetWorldTransform().m_Rotate * kDir;
                }
            }
        }
    }
    else
    {
        kPos = NiPoint3::ZERO;
        kDir = NiPoint3::ZERO;
    }
    ((float*)pInstanceData)[aiIndex * 8 + 0] = kPos.x;
    ((float*)pInstanceData)[aiIndex * 8 + 1] = kPos.y;
    ((float*)pInstanceData)[aiIndex * 8 + 2] = kPos.z;
    ((float*)pInstanceData)[aiIndex * 8 + 3] = fTimer;
    ((float*)pInstanceData)[aiIndex * 8 + 4] = kDir.x;
    ((float*)pInstanceData)[aiIndex * 8 + 5] = kDir.y;
    ((float*)pInstanceData)[aiIndex * 8 + 6] = kDir.z;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007E5020 XB1.2.1 0x826FFEB8 PC1.2 0x007F4050 PC1.1 0x00889290 PC1.0 0x0088ADD0 XB1.0 ?.
void ParticleShaderProperty::GenerateFromCollisionBones(UInt32 aiIndex)
{
    float fZ;
    NiPoint3 kPos;
    NiPoint3 kDir;
    if (TargetArray.m_usSize > 0)
    {
        NiAVObject* pObject = TargetArray.GetAt(0);
        if (pObject)
        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            float fRand = (float)(rand() / 32767.0f);
#else
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            float fRand = (float)(rand() / 32767.0f);
#else
            float fRand = (float)(rand() / 32767.0);
#endif
#endif
            kPos = NiPoint3(0.0f, fRayLength * fRand, 0.0f);
            fZ = NiSymmetricRandom();
            fRand = NiSymmetricRandom();
            kDir = NiPoint3(fRand, 0.0f, fZ);
            kDir.Unitize();
            if (bWorldspace)
            {
                kPos = pObject->GetWorldTransform() * kPos;
                kDir = pObject->GetWorldTransform().m_Rotate * kDir;
            }
        }
    }
    else
    {
        kPos = NiPoint3::ZERO;
        kDir = NiPoint3::ZERO;
    }
    float* pEntry = ((float*)pInstanceData);
    pEntry[aiIndex * 8 + 0] = kPos.x;
    pEntry = ((float*)pInstanceData);
    pEntry[aiIndex * 8 + 1] = kPos.y;
    pEntry = ((float*)pInstanceData);
    pEntry[aiIndex * 8 + 2] = kPos.z;
    pEntry = ((float*)pInstanceData);
    pEntry[aiIndex * 8 + 3] = fTimer;
    pEntry = ((float*)pInstanceData);
    pEntry[aiIndex * 8 + 4] = kDir.x;
    pEntry = ((float*)pInstanceData);
    pEntry[aiIndex * 8 + 5] = kDir.y;
    pEntry = ((float*)pInstanceData);
    pEntry[aiIndex * 8 + 6] = kDir.z;
}

// Ages the shader particles and spawns new ones.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007E51F0 XB1.2.1 0x82700978 PC1.2 0x007F4220 PC1.1 0x00889460 PC1.0 0x0088AFA0 XB1.0 ?.
void ParticleShaderProperty::UpdateParticles(NiTime afTime, bool abNeedsOffset, bool abGenerateNew)
{
    double dSignedDelta = NiTimeDiff(afTime, kPreciseTimer);
    double dAbsDelta = fabs(dSignedDelta);
    SInt32 iCount = ParticleShader::GetNumParticles();
    float fNewGpuTimer;
    if (fabs((double)fTimer + dSignedDelta) >= 64.0)
    {
        if (fabs(dSignedDelta) >= 64.0)
        {
            double dShift = (double)fTimer + dSignedDelta;
            if (dShift > 10000.0)
                dShift = 10000.0;
            else if (dShift < -10000.0)
                dShift = -10000.0;
            float fShift = (float)dShift;
            for (SInt32 i = 0; i < iCount; i++)
            {
                if (pInstanceData[i].fXPos != FLT_MAX)
                    pInstanceData[i].fBirthTime -= fShift;
            }
            double dClampedDelta = dSignedDelta;
            if (dClampedDelta > 10000.0)
                dClampedDelta = 10000.0;
            else if (dClampedDelta < -10000.0)
                dClampedDelta = -10000.0;
            fTimer = -(float)dClampedDelta;
            fNewGpuTimer = 0.0f;
        }
        else
        {
            float fOldTimer = fTimer;
            for (SInt32 i = 0; i < iCount; i++)
            {
                if (pInstanceData[i].fXPos != FLT_MAX)
                    pInstanceData[i].fBirthTime -= fOldTimer;
            }
            fTimer = 0.0f;
            fNewGpuTimer = (float)dSignedDelta;
        }
    }
    else
    {
        fNewGpuTimer = (float)((double)fTimer + dSignedDelta);
    }
    SInt32 iMax = (SInt32)(fMaxParticleRatio * iCount);
    SInt32 iLimit = iCount;
    if (iCount >= iMax)
        iLimit = iMax;
    double dSpawn = fLifetime > 0.0f ? (double)iLimit * (dAbsDelta / (double)fLifetime) : (double)iLimit;
    SInt32 iSpawn = dSpawn >= (double)iLimit ? iLimit : (SInt32)dSpawn;
    NiPoint3 offset = *(const NiPoint3*)((float*)&NiPoint3::ZERO.x);
    if ((UInt8)abNeedsOffset)
    {
        for (NiAVObject* pNode = pMyGeometry->GetParent(); pNode; pNode = pNode->GetParent())
        {
            if (!strcmp(pNode->GetName(), "Bip01"))
            {
                offset = pNode->GetWorldTranslate() - pNode->GetParent()->GetWorldTranslate();
                break;
            }
        }
    }
    for (SInt32 i = 0; i < iCount; i++)
    {
        float fAge = fNewGpuTimer - ((float*)pInstanceData)[i * 8 + 3];
        if (!(fAge < 0.0f || fAge * ((float*)pInstanceData)[i * 8 + 7] > fLifetime))
            continue;
        if (((float*)pInstanceData)[i * 8 + 0] != FLT_MAX)
        {
            ((float*)pInstanceData)[i * 8 + 0] = FLT_MAX;
            ((float*)pInstanceData)[i * 8 + 1] = FLT_MAX;
            ((float*)pInstanceData)[i * 8 + 2] = FLT_MAX;
            ((float*)pInstanceData)[i * 8 + 3] = -10000.0f;
            ((float*)pInstanceData)[i * 8 + 4] = 0.0f;
            ((float*)pInstanceData)[i * 8 + 5] = 0.0f;
            ((float*)pInstanceData)[i * 8 + 6] = 0.0f;
            iParticleCount--;
        }
        if ((UInt8)abGenerateNew && iSpawn > 0 && iParticleCount < iLimit)
        {
            switch (eEmitterType)
            {
            case 0: GenerateFromRay(i); break;
            case 1: GenerateFromGeometry(i); break;
            case 2: GenerateFromCollisionBones(i); break;
            }
            iSpawn--;
            iParticleCount++;
            if ((UInt8)abNeedsOffset)
            {
                ((float*)pInstanceData)[i * 8 + 0] -= offset.x;
                ((float*)pInstanceData)[i * 8 + 1] -= offset.y;
                ((float*)pInstanceData)[i * 8 + 2] -= offset.z;
            }
        }
    }
    fTimer = fNewGpuTimer;
    kPreciseTimer = afTime;
}
