// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESObjectTREE.cpp).
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkEntityListener.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkWindListener.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldM.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#include "TESShared/Havok/HavokStreambufFactory.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSWindModifier.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoneLODController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoundingVolume.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBBlock.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBChip.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBDynamicSet.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <intrin.h>
#include <malloc.h>
#include <math.h>
#include <mbstring.h>
#include <new>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdexcept>
#include <stdlib.h>
#include <string>
#include <string.h>
#include "TESShared/ActorValue.h"
#include "TESShared/Animation.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/FileIO/FileFinder.h"
#include "TESShared/GridCell.h"
#include "TESShared/GridDistant.h"
#include "TESShared/Havok/CellMopp.h"
#include "TESShared/Havok/HavokError.h"
#include "TESShared/Havok/SpecificItemCollector.h"
#include "TESShared/Havok/TESArrowTargetListener.h"
#include "TESShared/Havok/TESTrapListener.h"
#include "TESShared/Havok/TESWaterListener.h"
#include "TESShared/IOManager.h"
#include "TESShared/BSTaskManager.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Sky/Clouds.h"
#include "TESShared/Sky/Moon.h"
#include "TESShared/Sky/Precipitation.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/Sky/Stars.h"
#include "TESShared/Sky/Sun.h"
#include "TESShared/SpeedTree/BSTreeManager.h"
#include "TESShared/TempEffects/BSTempEffectGeometryDecal.h"
#include "TESShared/TES.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESAmmo.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESCreature.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLevItem.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQualityForm.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESSigilStone.h"
#include "TESShared/TESSoulGem.h"
#include "TESShared/TESTerrainLODQuad.h"
#include "TESShared/TESTexture.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
#include "TESShared/TESUsesForm.h"
#include "TESShared/TESValueForm.h"
#include "TESShared/TESWater.h"
#include "TESShared/TESWaterForm.h"
#include "TESShared/TESWeather.h"
#include "TESShared/TESWeightForm.h"
#include "TESShared/TESWorldSpace.h"
#include "TESShared/ThreadSafeStructures.h"
#include <time.h>
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>

// Name src: EXE.
// FUNCTION PC1.2.1 0x0065DD90 XB1.2.1 ? PC1.2 0x0065D840 PC1.1 0x004B1040 PC1.0 0x004B1200 XB1.0 ?.
template void NiTArray<UInt32>::RemoveAll();

class DistantLODGroup;

// FUNCTION PC1.2.1 0x004BA2D0 XB1.2.1 ? PC1.2 0x004BA030 PC1.1 - PC1.0 - XB1.0 ?.
TREE_BILLBOARD_DATA::TREE_BILLBOARD_DATA(TESObjectTREE* apTree, UInt32 aiCellChunk, UInt32 aiCellKey, NiNode* apInstancedNode,
    UInt32 aiArraySize, NiPoint3* apLocArray, float* apColorArray)
{
    pTree = apTree;
    iCellChunk = aiCellChunk;
    iCellKey = aiCellKey;
    pInstancedNode = apInstancedNode;
    iArraySize = aiArraySize;
    pLocArray = new NiPoint3[iArraySize];
    memcpy(pLocArray, apLocArray, iArraySize * sizeof(NiPoint3));
    pColorArray = new float[iArraySize];
    memcpy(pColorArray, apColorArray, iArraySize * sizeof(float));
}

// FUNCTION PC1.2.1 0x004B9CF0 XB1.2.1 ? PC1.2 0x004B9A50 PC1.1 - PC1.0 - XB1.0 ?.
TREE_BILLBOARD_DATA::~TREE_BILLBOARD_DATA()
{
    delete pLocArray;
    delete pColorArray;
}

template <> bool NiTMapBase<NiTPointerAllocator<unsigned int>, unsigned int, NiPointer<DistantLODShaderProperty::CachedGeometry> >::GetAt(unsigned int key, NiPointer<DistantLODShaderProperty::CachedGeometry>& value) const;
extern NiTPointerMap<unsigned int, NiPointer<DistantLODShaderProperty::CachedGeometry> > g_kCachedDistantLODGeometryMap;

// FUNCTION PC1.2.1 0x004B9DA0 XB1.2.1 0x821ED538 PC1.2 0x004B9B00 PC1.1 0x004B1100 PC1.0 0x004B12A0 XB1.0 ?.
TESObjectTREE::TESObjectTREE()
{
    SetFormType(TREE_ID);
    Data.fCurveScalar = 2.5f;
    Data.fMinimumLeafAngle = 5.0f;
    Data.fMaximumLeafAngle = 85.0f;
    Data.fBranchDimming = 0.5f;
    Data.fLeafDimming = 0.7f;
    Data.fRockSpeed = 1.0f;
    Data.fRustleSpeed = 1.0f;
    BillboardSize = NiPoint2::ZERO;
}

// FUNCTION PC1.2.1 0x004B9F90 XB1.2.1 0x82192560 PC1.2 0x004B9CF0 PC1.1 0x004B12E0 PC1.0 0x004B1470 XB1.0 ?.
TESObjectTREE::~TESObjectTREE()
{
    TESForm::ClearData();
}

// FUNCTION PC1.2.1 0x004B9E90 XB1.2.1 0x821EEAF8 PC1.2 0x004B9BF0 PC1.1 0x004B12D0 PC1.0 0x004B1460 XB1.0 ?.
// FUNCTION PC1.2.1 0x004BA3A0 XB1.2.1 0x821ED638 PC1.2 0x004BA120 PC1.1 0x004B1A40 PC1.0 0x004B1BD0 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004BA030 XB1.2.1 0x821ED718 PC1.2 0x004B9D90 PC1.1 0x004B1380 PC1.0 0x004B1510 XB1.0 ?.
UInt8 TESObjectTREE::GetIndexForSeed(UInt32 aiSeed)
{
    UInt8 index = 0xFF;
    for (UInt32 i = 0; i < SeedArray.GetSize(); i++)
    {
        if (this->SeedArray.GetAt(i) == aiSeed)
        {
            index = i;
            break;
        }
    }
    return index;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004BA060 XB1.2.1 0x821ED760 PC1.2 0x004B9DC0 PC1.1 0x004B13B0 PC1.0 0x004B1540 XB1.0 ?.
UInt32 TESObjectTREE::GetSeedAtIndex(UInt8 aiIndex)
{
    if (aiIndex != 0xFF && SeedArray.m_usSize)
    {
        if (aiIndex >= this->SeedArray.m_usSize)
            aiIndex %= (UInt32)SeedArray.m_usSize;
        return SeedArray.GetAt(aiIndex);
    }
    return GetRandomSeed();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007B22F0 XB1.2.1 0x826CF110 PC1.2 0x004B9C00 PC1.1 0x004B11E0 PC1.0 0x004B1380 XB1.0 ?.
OBJ_TREE* TESObjectTREE::GetData()
{
    return &Data;
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004BAD20 XB1.2.1 0x821ED7B8 PC1.2 0x004BAA60 PC1.1 0x004B1E20 PC1.0 0x004B1F70 XB1.0 ?.
bool TESObjectTREE::Load(TESFile* apFile)
{
    if ((UInt8)apFile->GetTESForm() != TREE_ID)
        return false;
    LoadForm(apFile);
    for (SInt32 chunkid = apFile->GetTESChunk(); chunkid; chunkid = apFile->GetTESChunk())
    {
        switch (chunkid)
        {
        case 'DIDE':
            {
                char* pdata = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pdata, 0x200);
                SetFormEditorID(pdata);
            }
            break;
        case 'LDOM':
        case 'BDOM':
        case 'TDOM':
            TESModel::LoadModelChunk(this, apFile);
            break;
        case 'NOCI':
            TESTexture::LoadTextureChunk(this, apFile);
            break;
        case 'MANS':
            {
                UInt32 isize = apFile->GetChunkSize();
                if (isize && !(isize & 3))
                {
                    UInt32 inumSeeds = isize >> 2;
                    UInt32* pdata = new UInt32[inumSeeds];
                    memset(pdata, 0, isize);
                    apFile->GetChunkData(pdata, isize);
                    SeedArray.RemoveAll();
                    for (UInt32 i = 0; i < inumSeeds; i++)
                    {
                        if (pdata[i] > 0)
                            this->SeedArray.Add(pdata[i]);
                    }
                    delete[] pdata;
                }
            }
            break;
        case 'MANC':
            if (apFile->GetChunkSize() == 0x20)
                apFile->GetChunkData(&Data, 0x20);
            break;
        case 'MANB':
            if (apFile->GetChunkSize() == 8)
                apFile->GetChunkData(&BillboardSize, 8);
            break;
        }
        if (!apFile->NextChunk())
            break;
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B9CB0 XB1.2.1 ? PC1.2 0x004B9A10 PC1.1 0x004B0FD0 PC1.0 0x004B1190 XB1.0 ?.
bool TESObjectTREE::IsLargeEnoughForDistantLOD()
{
    if (!(BillboardSize.x > 0.0f && BillboardSize.x <= 200.0f) && !(BillboardSize.y > 0.0f && BillboardSize.y <= 350.0f))
        return true;
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BA0A0 XB1.2.1 0x821EDAF8 PC1.2 0x004B9E00 PC1.1 0x004B13F0 PC1.0 0x004B1580 XB1.0 ?.
void TESObjectTREE::Save()
{
    StartForm();
    TESModelTree::Save(MODL_ID, MODB_ID, MODT_ID);
    TESIconTree::Save(ICON_ID);
    if (SeedArray.m_usSize > 0)
    {
        UInt32 inumSeeds = this->SeedArray.m_usSize;
        UInt32 isize = inumSeeds * sizeof(UInt32);
        UInt32* pdata = new UInt32[inumSeeds];
        memset(pdata, 0, isize);
        for (UInt32 i = 0; i < inumSeeds; i++)
        {
            UInt32 ival = SeedArray.m_pBase[i];
            if (ival > 0)
                pdata[i] = ival;
        }
        AddChunk(SNAM_ID, pdata, isize);
    }
    AddChunk(CNAM_ID, &Data, sizeof(Data));
    AddChunk(BNAM_ID, &BillboardSize, sizeof(BillboardSize));
    CloseForm();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004BAF50 XB1.2.1 0x821EDC58 PC1.2 0x004BAC90 PC1.1 0x004B2050 PC1.0 0x004B21A0 XB1.0 ?.
void TESObjectTREE::Copy(TESForm* apCopy)
{
    TESObjectTREE* ptree = dynamic_cast<TESObjectTREE*>(apCopy);
    if (ptree)
    {
        CopyAllComponents(apCopy);
        unsigned int count = ptree->SeedArray.GetSize();
        this->SeedArray.RemoveAll();
        for (unsigned int i = 0; i < count; i++)
            SeedArray.AddFirstEmpty(ptree->SeedArray.m_pBase[i]);
        Data = *ptree->GetData();
        BillboardSize = ptree->BillboardSize;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004BA170 XB1.2.1 0x821EDE00 PC1.2 0x004B9ED0 PC1.1 0x004B14C0 PC1.0 0x004B1650 XB1.0 ?.
bool TESObjectTREE::Compare(TESForm* apCompare)
{
    TESObjectTREE* pcomp = dynamic_cast<TESObjectTREE*>(apCompare);
    if (!pcomp)
        return true;
    if (memcmp(&Data, pcomp->GetData(), sizeof(OBJ_TREE)))
        return true;
    if (BillboardSize != pcomp->BillboardSize)
        return true;
    UInt32 isize = SeedArray.m_usSize;
    if (isize != pcomp->SeedArray.m_usSize)
        return true;
    for (UInt32 i = 0; i < isize; i++)
    {
        if (this->SeedArray.m_pBase[i] != pcomp->SeedArray.m_pBase[i])
            return true;
    }
    return CompareAllComponents(pcomp) ? true : false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004BAA80 XB1.2.1 0x821EE768 PC1.2 0x004BA800 PC1.1 0x004B1D50 PC1.0 0x004B1EA0 XB1.0 ?.
void TESObjectTREE::CreateDistant3D(NiPoint3* apLocArray, NiPoint3* apRotArray, float* apColorArray,
    UInt32 aiArraySize, UInt32 aiCellChunk, UInt32 aiCellKey, NiNode* apInstancedNode, NiNode* apFullNode)
{
    if (!apInstancedNode || !apLocArray || !apColorArray || !aiArraySize || !BSTreeManager::bEnableTrees.uValue.b || !IsLargeEnoughForDistantLOD())
        return;
    NiNode* node = 0;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (!DistantLODShaderProperty::HasCachedGeometry(GetFormID()))
    {
        node = BuildDistant3D(1);
        if (!node)
            return;
    }
#else
    if (!DistantLODShaderProperty::HasCachedGeometry(GetFormID()))
    {
        char normalized[0x104];
        char path[0x104];
        GetBillboardTextureFilename(path);
        StandardizeTexturePath(path, normalized);
#ifdef VIBLIVION
        NiPointer<NiTexture> cached = spTexturePalette->GetTexturePtr(normalized, 0);
#else
        NiPointer<NiObject> cached = spTexturePalette->GetTexture(normalized, 0);
#endif
        if (!cached)
        {
            pModelLoader->QueueTreeBillboard(normalized,
                new TREE_BILLBOARD_DATA(this, aiCellChunk, aiCellKey, apInstancedNode, aiArraySize, apLocArray,
                    apColorArray));
            return;
        }
        node = BuildDistant3D(1);
        if (!node)
            return;
    }
#endif
    DistantLODShaderProperty::DistantLODParam param;
    param.iBaseObjectID = GetFormID();
    param.p3DData = node;
    param.pcGeomFilename = 0;
    DistantLODShaderProperty::AddDistantLOD(aiCellChunk, aiCellKey, apInstancedNode, &param, apLocArray,
        apColorArray, aiArraySize);
    if (param.p3DData)
        delete param.p3DData;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004BA2A0 XB1.2.1 0x821EDF48 PC1.2 0x004BA000 PC1.1 0x004B1560 PC1.0 0x004B16F0 XB1.0 ?.
UInt32 TESObjectTREE::GetRandomSeed() const
{
    UInt32 isize = SeedArray.GetSize();
    if (!isize)
        return 0;
    int ival = Random();
    return this->SeedArray.m_pBase[ival % isize];
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B9EA0 XB1.2.1 0x821EEB78 PC1.2 0x004B9C10 PC1.1 0x004B11F0 PC1.0 0x004B1390 XB1.0 ?.
float TESObjectTREE::GetCurveScalar() const
{
    return Data.fCurveScalar;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B9EB0 XB1.2.1 0x821EEB70 PC1.2 0x004B9C20 PC1.1 0x004B1200 PC1.0 0x004B13A0 XB1.0 ?.
void TESObjectTREE::SetCurveScalar(float afCurveScalar)
{
    Data.fCurveScalar = afCurveScalar;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B9EC0 XB1.2.1 0x821EEB68 PC1.2 0x004B9C30 PC1.1 0x004B1210 PC1.0 0x004B13B0 XB1.0 ?.
float TESObjectTREE::GetMinimumLeafAngle() const
{
    return Data.fMinimumLeafAngle;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B9ED0 XB1.2.1 0x821EEB60 PC1.2 0x004B9C40 PC1.1 0x004B1220 PC1.0 0x004B13C0 XB1.0 ?.
void TESObjectTREE::SetMinimumLeafAngle(float afAngle)
{
    Data.fMinimumLeafAngle = afAngle;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B9EF0 XB1.2.1 0x821EEB58 PC1.2 0x004B9C60 PC1.1 0x004B1240 PC1.0 0x004B13D0 XB1.0 ?.
void TESObjectTREE::SetMaximumLeafAngle(float afAngle)
{
    Data.fMaximumLeafAngle = afAngle;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B9F00 XB1.2.1 0x821EEB50 PC1.2 0x004B9C70 PC1.1 0x004B1250 PC1.0 0x004B13E0 XB1.0 ?.
void TESObjectTREE::SetBranchDimming(float afDimming)
{
    Data.fBranchDimming = afDimming;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B9F10 XB1.2.1 0x821EEB48 PC1.2 0x004B9C80 PC1.1 0x004B1260 PC1.0 0x004B13F0 XB1.0 ?.
float TESObjectTREE::GetLeafDimming() const
{
    return Data.fLeafDimming;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B9F20 XB1.2.1 0x821EEB40 PC1.2 0x004B9C90 PC1.1 0x004B1270 PC1.0 0x004B1400 XB1.0 ?.
void TESObjectTREE::SetLeafDimming(float afDimming)
{
    Data.fLeafDimming = afDimming;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B9C40 XB1.2.1 0x821EDFB0 PC1.2 0x004B99A0 PC1.1 0x004B0F60 PC1.0 0x004B1120 XB1.0 ?.
void TESObjectTREE::GetBillboardTextureFilename(char* apOutString)
{
    const char* prefix = "Textures\\Trees\\Billboards";
    char c = *prefix;
    for (char* start = apOutString; c; c = prefix[apOutString - start])
        *apOutString++ = c;
    const char* pmodel = GetModel();
    for (c = *pmodel; c != '.' && c; c = *pmodel)
    {
        pmodel++;
        *apOutString++ = c;
    }
    if (*pmodel == '.')
    {
        *apOutString++ = '.';
        *apOutString++ = 'd';
        *apOutString++ = 'd';
        *apOutString++ = 's';
    }
    *apOutString = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B9F70 XB1.2.1 0x821EEB08 PC1.2 0x004B9CD0 PC1.1 0x004B12B0 PC1.0 0x004B1440 XB1.0 ?.
void TESObjectTREE::SetRockSpeed(float afRockSpeed)
{
    Data.fRockSpeed = afRockSpeed;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B9F80 XB1.2.1 0x821EEB00 PC1.2 0x004B9CE0 PC1.1 0x004B12C0 PC1.0 0x004B1450 XB1.0 ?.
void TESObjectTREE::SetRustleSpeed(float afRustleSpeed)
{
    Data.fRustleSpeed = afRustleSpeed;
}

// FUNCTION PC1.2.1 0x007B29E0 XB1.2.1 ? PC1.2 0x007C1450 PC1.1 0x0084D490 PC1.0 0x00856930 XB1.0 ?.

static void SetPoint3(NiPoint3& arPoint, float afX, float afY, float afZ)
{
    arPoint.x = afX;
    arPoint.y = afY;
    arPoint.z = afZ;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004BA3C0 XB1.2.1 0x821EE098 PC1.2 0x004BA140 PC1.1 0x004B1590 PC1.0 0x004B1720 XB1.0 ?.
NiPointer<NiTriShapeData> TESObjectTREE::CreateBillboardGeomData(bool abZUp)
{
    NiPoint3* pverts = (NiPoint3*)operator new(4 * sizeof(NiPoint3));
    NiPoint2 flatsize = BillboardSize;
    float& fSize = flatsize.y;
    if (fSize <= 0.0f)
        fSize = 1400.0f;
    float fHalf = 0.5f * fSize;
    { NiPoint3 value; value.x = -fHalf; value.y = 0.0f; value.z = 0.0f; pverts[0] = value; }
    { NiPoint3 value; value.x = fHalf; value.y = 0.0f; value.z = 0.0f; pverts[3] = value; }
    if (abZUp)
    {
        { NiPoint3 value; value.x = -fHalf; value.y = 0.0f; value.z = fSize; pverts[1] = value; }
        { NiPoint3 value; value.x = fHalf; value.y = 0.0f; value.z = fSize; pverts[2] = value; }
    }
    else
    {
        { NiPoint3 value; value.x = -fHalf; value.y = fSize; value.z = 0.0f; pverts[1] = value; }
        { NiPoint3 value; value.x = fHalf; value.y = fSize; value.z = 0.0f; pverts[2] = value; }
    }
    NiPoint3* pnorm = (NiPoint3*)operator new(4 * sizeof(NiPoint3));
    { NiPoint3 value; value.x = 0.0f; value.y = 1.0f; value.z = 0.0f; pnorm[0] = value; }
    { NiPoint3 value; value.x = 0.0f; value.y = 1.0f; value.z = 0.0f; pnorm[1] = value; }
    { NiPoint3 value; value.x = 0.0f; value.y = 1.0f; value.z = 0.0f; pnorm[2] = value; }
    { NiPoint3 value; value.x = 0.0f; value.y = 1.0f; value.z = 0.0f; pnorm[3] = value; }
    NiPoint2* ptext = (NiPoint2*)operator new(4 * sizeof(NiPoint2));
    { NiPoint2 value; value.x = 1.0f; value.y = 1.0f; ptext[0] = value; }
    { NiPoint2 value; value.x = 1.0f; value.y = 0.0f; ptext[1] = value; }
    { NiPoint2 value; value.x = 0.0f; value.y = 0.0f; ptext[2] = value; }
    { NiPoint2 value; value.x = 0.0f; value.y = 1.0f; ptext[3] = value; }
    NiColorA* pcol = new NiColorA[4];
    for (UInt32 i = 0; i < 4; i++)
    {
        pcol[i] = NiColorA(1.0f, 1.0f, 1.0f, 0.0f);
    }
    UInt16* ptrilist = (UInt16*)operator new(6 * sizeof(UInt16));
    ptrilist[0] = 0;
    ptrilist[1] = 2;
    ptrilist[2] = 1;
    ptrilist[3] = 0;
    ptrilist[4] = 3;
    ptrilist[5] = 2;
    NiPointer<NiTriShapeData> spgeomData = new NiTriShapeData(4, pverts, pnorm, pcol, ptext, 1, NiTriShapeData::NBT_METHOD_NONE, 2, ptrilist);
    return spgeomData;
}

#include "Gamebryo2.0/CORELIBS/NiMain/NiTArrayImpl.h"

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004BA780 XB1.2.1 0x821EE4D0 PC1.2 0x004BA500 PC1.1 0x004B1A60 PC1.0 0x004B1BF0 XB1.0 ?.
NiNode* TESObjectTREE::BuildDistant3D(bool abZUp)
{
#if OBLIVION_VERSION >= OBLIVION_1_1_425 // 1.1 addition
    if (!IsLargeEnoughForDistantLOD())
        return 0;
#endif
    char texfile[0x104];
    GetBillboardTextureFilename(texfile);
    NiPointer<NiSourceTexture> sptex = tes ? tes->CreateTextureImage(texfile, false, false) : NiPointer<NiSourceTexture>();
    if (!sptex)
        return 0;
    NiPointer<NiTriShapeData> spgeomData = CreateBillboardGeomData(abZUp);
    NiTriShape* p3D = new NiTriShape(spgeomData);
    p3D->SetName("STBB");
    NiTexturingProperty* ptexprop = new NiTexturingProperty;
    ptexprop->SetBaseTexture(sptex);
    ptexprop->SetBaseClampMode(NiTexturingProperty::CLAMP_S_CLAMP_T);
    p3D->AttachProperty(ptexprop);
    NiProperty* paprop = BSTreeManager::GetDistantBillboardAlphaProperty();
    if (paprop)
        p3D->AttachProperty(paprop);
    NiBillboardNode* pnode = new NiBillboardNode;
    pnode->m_uFlags = (pnode->m_uFlags & ~2) | 5;
    pnode->AttachChild(p3D, true);
    pnode->SetName("Tree distant 3d billboard");
    return pnode;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x004BACA0 XB1.2.1 ? PC1.2 0x006C10A0 PC1.1 0x006E23E0 PC1.0 0x006E2480 XB1.0 ?.
template unsigned int NiTArray<unsigned int>::AddFirstEmpty(const unsigned int& element);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x004B9D10 XB1.2.1 ? PC1.2 0x004B9A70 PC1.1 0x004B0F20 PC1.0 0x004B10C0 XB1.0 ?.

// FUNCTION PC1.2.1 0x004B9D50 XB1.2.1 ? PC1.2 0x004B9AB0 PC1.1 0x004B1020 PC1.0 0x004B11E0 XB1.0 ?.

// FUNCTION PC1.2.1 0x004B9D70 XB1.2.1 0x825A9C00 PC1.2 0x004B9AD0 PC1.1 0x004B1070 PC1.0 0x004B1230 XB1.0 ?.
template class NiTArray<unsigned int >;
