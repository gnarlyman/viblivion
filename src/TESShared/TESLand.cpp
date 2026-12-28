// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESLand.cpp).
#include "BSShared/BSAssert.h"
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
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowLightShader.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSWindModifier.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBinaryExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkinternal/collide/mopp/code/hkMoppCode.h>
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
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/Font.h"
#include "BSShared/BSTPersistentList.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/LoadingMenu.h"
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
#include "Oblivion/Misc/SeenData.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/Renderer.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "SDK/zlib/zlib121/zlib.h"
#include <stdexcept>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <string.h>
#include "TESShared/ActorValue.h"
#include "TESShared/Animation.h"
#include "TESShared/BirthSigns.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/DistantLODLoader.h"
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
#include "TESShared/Magic/EffectSettingCollection.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Package.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/RegionSystem/TESRegionDataLandscape.h"
#include "TESShared/RegionSystem/TESRegionDataManager.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Settings/XGameSetting.h"
#include "TESShared/Sky/Clouds.h"
#include "TESShared/Sky/Moon.h"
#include "TESShared/Sky/Precipitation.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/Sky/Stars.h"
#include "TESShared/Sky/Sun.h"
#include "TESShared/SpeedTree/BSTreeManager.h"
#include "TESShared/SpeedTree/BSTreeModel.h"
#include "TESShared/SpeedTree/BSTreeNode.h"
#include "TESShared/TeleportData.h"
#include "TESShared/TempEffects/BSTempEffectGeometryDecal.h"
#include "TESShared/TES.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESActorBaseData.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESAmmo.h"
#include "TESShared/TESAnimation.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESAttackDamageForm.h"
#include "TESShared/TESAttributes.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESCreature.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESDescription.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESEyes.h"
#include "TESShared/TESFaction.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESFlora.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESFurniture.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESGrass.h"
#include "TESShared/TESHair.h"
#include "TESShared/Havok/TEShavokUtilities.h"
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESKey.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLevCreature.h"
#include "TESShared/TESLeveledList.h"
#include "TESShared/TESLevItem.h"
#include "TESShared/TESLevSpell.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESLoadScreen.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESModelList.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectACTI.h"
#include "TESShared/TESObjectANIO.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectCONT.h"
#include "TESShared/TESObjectDOOR.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectSTAT.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESProduceForm.h"
#include "TESShared/TESQualityForm.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESRaceForm.h"
#include "TESShared/TESReactionForm.h"
#include "TESShared/TESRoad.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESSigilStone.h"
#include "TESShared/TESSkill.h"
#include "TESShared/TESSoulGem.h"
#include "TESShared/TESSound.h"
#include "TESShared/TESSoundFile.h"
#include "TESShared/TESSpellList.h"
#include "TESShared/TESSubSpace.h"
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
#include "BSHavok/bhkUtilFunctions.h"
#include "TESShared/GlobalFunc.h"

// GLOBAL PC1.2.1 0x00B35BC8 XB1.2.1 ? PC1.2 0x00B35BC8 PC1.1 0x00AF3200 PC1.0 0x00ADB050 XB1.0 ?. Name src: OR PDB
UInt16* TESObjectLAND::pDefTriListBLOCK;

// GLOBAL PC1.2.1 0x00B35BD4 XB1.2.1 ? PC1.2 0x00B35BD4 PC1.1 0x00AF320C PC1.0 0x00ADB05C XB1.0 ?. Name src: OR PDB
NiPoint2* TESObjectLAND::pDefTextureBLOCK;

// GLOBAL PC1.2.1 0x00B35BDC XB1.2.1 ? PC1.2 0x00B35BDC PC1.1 0x00AF3214 PC1.0 0x00ADB064 XB1.0 ?. Name src: OR PDB
bool TESObjectLAND::bStaticsDefined;

// GLOBAL PC1.2.1 0x00B35BB8 XB1.2.1 ? PC1.2 0x00B35BB8 PC1.1 0x00AF31E0 PC1.0 0x00ADB030 XB1.0 ?. Name src: OR PDB
NiPoint3* TESObjectLAND::ppDefVertexBLOCK[4];

// GLOBAL PC1.2.1 0x00B35B98 XB1.2.1 ? PC1.2 0x00B35B98 PC1.1 0x00AF31D0 PC1.0 0x00ADB020 XB1.0 ?. Name src: OR PDB
float TESObjectLAND::pYOffsetBLOCK[4];

// GLOBAL PC1.2.1 0x00B35BA8 XB1.2.1 ? PC1.2 0x00B35BA8 PC1.1 0x00AF31F0 PC1.0 0x00ADB040 XB1.0 ?. Name src: OR PDB
float TESObjectLAND::pXOffsetBLOCK[4];

// GLOBAL PC1.2.1 0x00B35BD8 XB1.2.1 ? PC1.2 0x00B35BD8 PC1.1 0x00AF3210 PC1.0 0x00ADB060 XB1.0 ?. Name src: OR PDB
bool* TESObjectLAND::pDefNormalSetBLOCK;

// GLOBAL PC1.2.1 0x00B35BD0 XB1.2.1 ? PC1.2 0x00B35BD0 PC1.1 0x00AF3208 PC1.0 0x00ADB058 XB1.0 ?. Name src: OR PDB
NiPoint3* TESObjectLAND::pDefNormalBLOCK;

// GLOBAL PC1.2.1 0x00B35BCC XB1.2.1 ? PC1.2 0x00B35BCC PC1.1 0x00AF3204 PC1.0 0x00ADB054 XB1.0 ?. Name src: OR PDB
NiColorA* TESObjectLAND::pDefColorBLOCK;

// GLOBAL PC1.2.1 0x00B35BE4 XB1.2.1 ? PC1.2 0x00B35BE4 PC1.1 0x00AF321C PC1.0 0x00ADB06C XB1.0 ?. Name src: OR PDB
TESLandTexture* TESObjectLAND::pDefText;

// GLOBAL PC1.2.1 0x00B35BE0 XB1.2.1 ? PC1.2 0x00B35BE0 PC1.1 0x00AF3218 PC1.0 0x00ADB068 XB1.0 ?. Name src: OR PDB
SInt32 TESObjectLAND::iLANDsinuse;

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESObjectLAND::SetLandRemapped(bool abVal)
{
    if (abVal)
        Data.iFlags |= 0x400;
    else
        Data.iFlags &= ~0x400;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESObjectLAND::SetGoodNormals(bool abVal)
{
    if (abVal)
        Data.iFlags |= 0x10;
    else
        Data.iFlags &= ~0x10;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESObjectLAND::SetGoodMopp(bool abVal)
{
    if (abVal)
        Data.iFlags |= 0x800;
    else
        Data.iFlags &= ~0x800;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESObjectLAND::MarkLoaded(bool loaded)
{
    if (loaded)
        Data.iFlags |= 8;
    else
        Data.iFlags &= ~8;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004BF150 XB1.2.1 ? PC1.2 F0x00565D00 PC1.1 F0x00559720 PC1.0 F0x00559D70 XB1.0 ?.
bool TESObjectLAND::IsLoaded()
{
    return (Data.iFlags & 8) == 8;
}

// Data flags.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool TESObjectLAND::IsLandAltered()
{
    return (Data.iFlags & 1) || (Data.iFlags & 4) || (Data.iFlags & 2);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool TESObjectLAND::HasGoodNormals()
{
    return (Data.iFlags & 0x10) == 0x10;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool TESObjectLAND::GetLandRemapped()
{
    return (Data.iFlags & 0x400) == 0x400;
}

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009E2AC0 XB1.2.1 ? PC1.2 0x009E27E0 PC1.1 0x009AD030 PC1.0 0x009A2110 XB1.0 ?.
// DEST PC1.2.1 0x00A1B840 XB1.2.1 ? PC1.2 0x00A1B560 PC1.1 0x009F1D10 PC1.0 0x009E0690 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B08B44 XB1.2.1 ? PC1.2 0x00B08B44 PC1.1 0x00AF326C PC1.0 0x00ADB0BC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fLandTextureTilingMult("fLandTextureTilingMult:Landscape", 2.0f);
// INIT PC1.2.1 0x009E2B20 XB1.2.1 ? PC1.2 0x009E2840 PC1.1 0x009AD050 PC1.0 0x009A2130 XB1.0 ?.
// DEST PC1.2.1 0x00A1B870 XB1.2.1 ? PC1.2 0x00A1B590 PC1.1 0x009F1D20 PC1.0 0x009E06A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B08B4C XB1.2.1 ? PC1.2 0x00B08B4C PC1.1 0x00AF3274 PC1.0 0x00ADB0C4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bPreventSafetyCheck("bPreventSafetyCheck:Landscape", false);
// INIT PC1.2.1 0x009E2B80 XB1.2.1 ? PC1.2 0x009E28A0 PC1.1 0x009AD070 PC1.0 0x009A2150 XB1.0 ?.
// DEST PC1.2.1 0x00A1B8A0 XB1.2.1 ? PC1.2 0x00A1B5C0 PC1.1 0x009F1D30 PC1.0 0x009E06B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B08B54 XB1.2.1 ? PC1.2 0x00B08B54 PC1.1 0x00AF322C PC1.0 0x00ADB07C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bCurrentCellOnly("bCurrentCellOnly:Landscape", false);
// INIT PC1.2.1 0x009E2BE0 XB1.2.1 ? PC1.2 0x009E2900 PC1.1 0x009AD090 PC1.0 0x009A2170 XB1.0 ?.
// DEST PC1.2.1 0x00A1B8D0 XB1.2.1 ? PC1.2 0x00A1B5F0 PC1.1 0x009F1D40 PC1.0 0x009E06C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B08B5C XB1.2.1 ? PC1.2 0x00B08B5C PC1.1 0x00AF3224 PC1.0 0x00ADB074 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iMaxGrassTypesPerTexture("iMaxGrassTypesPerTexure:Grass", 2);
// INIT PC1.2.1 0x009E2C40 XB1.2.1 ? PC1.2 0x009E2960 PC1.1 0x009AD0B0 PC1.0 0x009A2190 XB1.0 ?.
// DEST PC1.2.1 0x00A1B900 XB1.2.1 ? PC1.2 0x00A1B620 PC1.1 0x009F1D50 PC1.0 0x009E06D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B08B64 XB1.2.1 ? PC1.2 0x00B08B64 PC1.1 0x00AF32A0 PC1.0 0x00ADB0F0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iGrassDensityEvalSize("iGrassDensityEvalSize:Grass", 2);
// INIT PC1.2.1 0x009E2CA0 XB1.2.1 ? PC1.2 0x009E29C0 PC1.1 0x009AD0D0 PC1.0 0x009A21B0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B930 XB1.2.1 ? PC1.2 0x00A1B650 PC1.1 0x009F1D60 PC1.0 0x009E06E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B08B6C XB1.2.1 ? PC1.2 0x00B08B6C PC1.1 0x00AF3238 PC1.0 0x00ADB088 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fTexturePctThreshold("fTexturePctThreshold:Grass", 0.3f);
// INIT PC1.2.1 0x009E2D00 XB1.2.1 ? PC1.2 0x009E2A20 PC1.1 0x009AD0F0 PC1.0 0x009A21D0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B960 XB1.2.1 ? PC1.2 0x00A1B680 PC1.1 0x009F1D70 PC1.0 0x009E06F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B08B74 XB1.2.1 ? PC1.2 0x00B08B74 PC1.1 0x00AF3284 PC1.0 0x00ADB0D4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iLandBorder1R("iLandBorder1R:Landscape", 255);
// INIT PC1.2.1 0x009E2D60 XB1.2.1 ? PC1.2 0x009E2A80 PC1.1 0x009AD110 PC1.0 0x009A21F0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B990 XB1.2.1 ? PC1.2 0x00A1B6B0 PC1.1 0x009F1D80 PC1.0 0x009E0700 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B08B7C XB1.2.1 ? PC1.2 0x00B08B7C PC1.1 0x00AF325C PC1.0 0x00ADB0AC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iLandBorder1G("iLandBorder1G:Landscape", 255);
// INIT PC1.2.1 0x009E2DC0 XB1.2.1 ? PC1.2 0x009E2AE0 PC1.1 0x009AD130 PC1.0 0x009A2210 XB1.0 ?.
// DEST PC1.2.1 0x00A1B9C0 XB1.2.1 ? PC1.2 0x00A1B6E0 PC1.1 0x009F1D90 PC1.0 0x009E0710 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B08B84 XB1.2.1 ? PC1.2 0x00B08B84 PC1.1 0x00AF32A8 PC1.0 0x00ADB0F8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iLandBorder1B("iLandBorder1B:Landscape", 0);
// INIT PC1.2.1 0x009E2E20 XB1.2.1 ? PC1.2 0x009E2B40 PC1.1 0x009AD150 PC1.0 0x009A2230 XB1.0 ?.
// DEST PC1.2.1 0x00A1B9F0 XB1.2.1 ? PC1.2 0x00A1B710 PC1.1 0x009F1DA0 PC1.0 0x009E0720 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B08B8C XB1.2.1 ? PC1.2 0x00B08B8C PC1.1 0x00AF32C4 PC1.0 0x00ADB114 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iLandBorder2R("iLandBorder2R:Landscape", 0);
// INIT PC1.2.1 0x009E2E80 XB1.2.1 ? PC1.2 0x009E2BA0 PC1.1 0x009AD170 PC1.0 0x009A2250 XB1.0 ?.
// DEST PC1.2.1 0x00A1BA20 XB1.2.1 ? PC1.2 0x00A1B740 PC1.1 0x009F1DB0 PC1.0 0x009E0730 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B08B94 XB1.2.1 ? PC1.2 0x00B08B94 PC1.1 0x00AF32D8 PC1.0 0x00ADB128 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iLandBorder2G("iLandBorder2G:Landscape", 0);
// INIT PC1.2.1 0x009E2EE0 XB1.2.1 ? PC1.2 0x009E2C00 PC1.1 0x009AD190 PC1.0 0x009A2270 XB1.0 ?.
// DEST PC1.2.1 0x00A1BA50 XB1.2.1 ? PC1.2 0x00A1B770 PC1.1 0x009F1DC0 PC1.0 0x009E0740 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B08B9C XB1.2.1 ? PC1.2 0x00B08B9C PC1.1 0x00AF3294 PC1.0 0x00ADB0E4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iLandBorder2B("iLandBorder2B:Landscape", 0);

// Defined in Oblivion/Interface/Interface.cpp.
class TESGrassAreaParam;

// Buffers shared by every landscape, freed with the last one. Names unknown.

// Number of live landscapes.

// Index of a quadrant vertex in the packed 33x33 grid.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline SInt32 GetPackedIndex(SInt32 base, SInt32 vertex)
{
    return vertex / 17 * 16 + base + vertex;
}

// FUNCTION PC1.2.1 0x004C4C00 XB1.2.1 0x821F3540 PC1.2 0x004C4C10 PC1.1 0x004BC500 PC1.0 0x004BC6D0 XB1.0 ?.
TESObjectLAND::TESObjectLAND()
{
    if (!TESObjectLAND::bStaticsDefined)
        TESObjectLAND::InitializeStatics();
    Data.iFlags = 0;
    pParentCell = 0;
    SetFormType(LAND_ID);
    pLoadedData = 0;
    TESObjectLAND::iLANDsinuse++;
}

// FUNCTION PC1.2.1 0x004C6F70 XB1.2.1 0x821F3630 PC1.2 0x004C6F80 PC1.1 0x004BDDA0 PC1.0 0x004BDF80 XB1.0 ?.
TESObjectLAND::~TESObjectLAND()
{
    UnLoadVertices();
    if (--TESObjectLAND::iLANDsinuse == 0)
    {
        delete TESObjectLAND::pDefTriListBLOCK;
        delete TESObjectLAND::pDefColorBLOCK;
        delete TESObjectLAND::pDefNormalBLOCK;
        delete TESObjectLAND::pDefTextureBLOCK;
        delete TESObjectLAND::pDefNormalSetBLOCK;
        for (int i = 0; i < 4; i++)
        {
            NiPoint3* old = TESObjectLAND::ppDefVertexBLOCK[i];
            delete old;
        }
        TESObjectLAND::bStaticsDefined = false;
        delete TESObjectLAND::pDefText;
        TESObjectLAND::pDefText = 0;
        TESObjectLAND::spDefTexProp = 0;
    }
    TESForm::ClearData();
}

#ifdef VIBLIVION
void TESObjectLAND::Shutdown()
{
    TESObjectLAND::spDefTexProp = 0;
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004BF0E0 XB1.2.1 0x821F44A8 PC1.2 0x004BF020 PC1.1 0x004B6090 PC1.0 0x004B61B0 XB1.0 ?.
TESForm* TESObjectLAND::CreateDuplicateForm(bool abCreateEditorID, NiTPointerMap<TESForm*, TESForm*>* apCopyMap)
{
    return dynamic_cast<TESObjectLAND*>(TESForm::CreateDuplicateForm(false, apCopyMap));
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004E4D00 XB1.2.1 0x821F7EF0 PC1.2 0x004C0070 PC1.1 0x004B6410 PC1.0 0x004B6540 XB1.0 ?.
bool TESObjectLAND::SavesBefore(FORM* apGroupFORM)
{
    bool bretval = false;
    if (apGroupFORM && apGroupFORM->form == formEnumString[2].iFormString)
    {
        switch (apGroupFORM->iFormID)
        {
        case 8:
        case 9:
        case 10:
            {
                TESObjectCELL* pformcell = dynamic_cast<TESObjectCELL*>(TESForm::GetFormByNumericID(apGroupFORM->flags));
                if (pformcell && pParentCell == pformcell)
                    bretval = false;
            }
            break;
        default:
            bretval = pParentCell->SavesBefore(apGroupFORM);
            break;
        }
    }
    return bretval;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BFD90 XB1.2.1 ? PC1.2 0x004BFC70 PC1.1 - PC1.0 - XB1.0 ?.
NiPointer<NiAVObject> TESTerrainLODQuad::GetQuadMesh()
{
    return pQuadMesh;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004C00B0 XB1.2.1 0x821F7D78 PC1.2 0x004BFF90 PC1.1 0x004B6340 PC1.0 0x004B6470 XB1.0 ?.
bool TESObjectLAND::SavesBefore(TESForm* apForm)
{
    bool bretval = false;
    if (TESObjectCELL::IsFormTypeCellChild(apForm->GetFormType()))
    {
        TESObjectCELL* pformcell = dynamic_cast<TESChildCell*>(apForm)->GetSaveParentCell();
        if (pformcell == GetSaveParentCell())
        {
            SInt32 type = apForm->GetFormType();
            switch (type)
            {
            case 0x31:
            case 0x32:
            case 0x33:
                {
                    TESObjectREFR* pref = dynamic_cast<TESObjectREFR*>(apForm);
                    if (pref && !pref->GetRefPersists())
                        bretval = true;
                    else
                        bretval = false;
                }
                break;
            case 0x34:
                bretval = true;
                break;
            }
        }
        else
            bretval = GetSaveParentCell()->SavesBefore(pformcell);
    }
    else
        bretval = GetSaveParentCell()->SavesBefore(apForm);
    return bretval;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004C8520 XB1.2.1 0x821F4500 PC1.2 0x004C8530 PC1.1 0x004BF400 PC1.0 0x004BF600 XB1.0 ?.
void TESObjectLAND::Copy(TESForm* apCopy)
{
    TESObjectLAND* pcopyland = dynamic_cast<TESObjectLAND*>(apCopy);
    if (!pcopyland)
        return;
    bool bcopyloaded;
    if (pcopyland->IsLoaded())
        bcopyloaded = true;
    else
    {
        bcopyloaded = false;
        pcopyland->LoadVertices(0);
    }
    pParentCell = pcopyland->pParentCell;
    CreateLandscape();
    for (SInt32 i = 0; i < 4; i++)
    {
        memcpy(pLoadedData->ppVertices[i], pcopyland->pLoadedData->ppVertices[i], 0x121 * sizeof(NiPoint3));
        memcpy(this->pLoadedData->ppNormals[i], pcopyland->pLoadedData->ppNormals[i], 0x121 * sizeof(NiPoint3));
        memcpy(pLoadedData->ppColorsA[i], pcopyland->pLoadedData->ppColorsA[i], 0x121 * sizeof(NiColorA));
        memcpy(pLoadedData->ppNormalsSet[i], pcopyland->pLoadedData->ppNormalsSet[i], 0x121 * sizeof(bool));
        memcpy(*pLoadedData->ppPercentArrays[i], *pcopyland->pLoadedData->ppPercentArrays[i], 0x121 * 8 * sizeof(float));
        memcpy(pLoadedData->pQuadTextureArray[i], pcopyland->pLoadedData->pQuadTextureArray[i], 8 * sizeof(TESLandTexture*));
        pLoadedData->pDefQuadTexture[i] = pcopyland->pLoadedData->pDefQuadTexture[i];
    }
    Data.iFlags = pcopyland->Data.iFlags;
    pLoadedData->HeightExtents = pcopyland->pLoadedData->HeightExtents;
    if (!bcopyloaded)
        pcopyland->UnLoadVertices();
    MarkLoaded(true);
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004C7090 XB1.2.1 0x821F46A8 PC1.2 0x004C70A0 PC1.1 0x004BDEB0 PC1.0 0x004BE090 XB1.0 ?.
bool TESObjectLAND::Load(TESFile* pFile)
{
    if ((UInt8)pFile->GetTESForm() != LAND_ID)
        return false;
    UInt32 iid = GetFormID();
    LoadForm(pFile);
    if (iid && iid != this->GetFormID())
        Warning("Potentially duplicate Land (%08x) encountered in file %s.", GetFormID(), pFile->GetFilename());
    SInt32 ilasttexindex = -1;
    SInt32 ilastblock = -1;
    bool bloaddata = false;
    if ((pFile->GetActive() || TESObjectCELL::GetLoadingTempData()) && !GetLandRemapped())
    {
        bloaddata = true;
        CreateLandscape();
    }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.2 change: textures are queued on the model loader whether or not the loading menu is up.
    BSFileLoader* pLoader = FileFinder::pFinder ? FileFinder::pFinder->GetFileLoader() : 0;
    bool bQueueTextures = pLoader && Interface::GetLoadingMenuVisible();
#endif
    do
    {
        switch ((SInt32)pFile->GetTESChunk())
        {
        case 'DCPM':
            if (bloaddata)
            {
                UInt32 ibuffersize = pFile->GetChunkSize();
                void* data = FormHeap_Allocate(ibuffersize);
                pFile->GetChunkData(data, ibuffersize);
                hkMoppCode* block = pLoadedData->pMoppCode;
                if (block)
                {
                    block->removeReference();
                    this->pLoadedData->pMoppCode = 0;
                }
                char* pbuffer = (char*)data;
                ReadMoppCodeFromBuffer(pbuffer, ibuffersize, &pLoadedData->pMoppCode);
                block = pLoadedData->pMoppCode;
                if (block)
                {
                    block->addReference();
                    SetGoodMopp(true);
                }
                delete data;
            }
            break;
        case 'ATAD':
            {
                bool keep = (Data.iFlags >> 10) & 1;
                pFile->GetChunkData(&Data.iFlags, 4);
                MarkLoaded(false);
                SetLandRemapped(keep);
            }
            break;
        case 'LMNV':
            if (bloaddata && (Data.iFlags & 1))
            {
                CHAR_NORM norms[0x441];
                pFile->GetChunkData(norms, 0);
                for (SInt32 j = 0; j < 4; j++)
                {
                    SInt32 orig = (j / 2 * 33 + j % 2) * 16;
                    for (SInt32 i = 0; i < 0x121; i++)
                    {
                        SInt32 curvert = GetPackedIndex(orig, i);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                        pLoadedData->ppNormals[j][i].x = norms[curvert].cX / 127.0f;
                        pLoadedData->ppNormals[j][i].y = norms[curvert].cY / 127.0f;
                        pLoadedData->ppNormals[j][i].z = norms[curvert].cZ / 127.0f;
#else
                        pLoadedData->ppNormals[j][i].x = norms[curvert].cX / 127.0;
                        pLoadedData->ppNormals[j][i].y = norms[curvert].cY / 127.0;
                        pLoadedData->ppNormals[j][i].z = norms[curvert].cZ / 127.0;
#endif
                        ((NiPoint3*)&pLoadedData->ppNormals[j][i])->Unitize();
                    }
                }
            }
            break;
        case 'RLCV':
            if (bloaddata && (Data.iFlags & 2))
            {
                CLR_RGB clrarray[0x441];
                pFile->GetChunkData(clrarray, 0);
                NiColorA color;
                color.a = 1.0f;
                for (SInt32 j = 0; j < 4; j++)
                {
                    SInt32 orig = (j / 2 * 33 + j % 2) * 16;
                    for (SInt32 i = 0; i < 0x121; i++)
                    {
                        SInt32 curvert = GetPackedIndex(orig, i);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                        color.r = clrarray[curvert].cR / 255.0f;
                        color.g = clrarray[curvert].cG / 255.0f;
                        color.b = clrarray[curvert].cB / 255.0f;
#else
                        color.r = clrarray[curvert].cR / 255.0;
                        color.g = clrarray[curvert].cG / 255.0;
                        color.b = clrarray[curvert].cB / 255.0;
#endif
                        pLoadedData->ppColorsA[j][i] = color;
                    }
                }
            }
            break;
        case 'TGHV':
            if (bloaddata && (Data.iFlags & 1))
            {
                HGT_STRUCT hgts;
                pFile->GetChunkData(&hgts, 0);
                float verts[0x441];
                pLoadedData->HeightExtents = NiPoint2(FLT_MAX, -FLT_MAX);
                float height = hgts.fOrigin;
                for (SInt32 i = 0; i < 0x441; i++)
                {
                    float lastheight = hgts.pVdelta[i] + height;
                    verts[i] = lastheight;
                    if ((i + 1) % 33)
                        height = lastheight;
                    else
                        height = verts[i - 32];
                }
                for (SInt32 j = 0; j < 4; j++)
                {
                    SInt32 orig = (j / 2 * 33 + j % 2) * 16;
                    for (SInt32 i = 0; i < 0x121; i++)
                    {
                        SInt32 y = i / 17;
                        SInt32 x = i - y * 17;
                        float z = (float)(FastFloatToInt(verts[y * 33 + x + orig]) * 8);
                        pLoadedData->ppVertices[j][i].x = (float)(x * 128) + TESObjectLAND::pXOffsetBLOCK[j];
                        pLoadedData->ppVertices[j][i].y = (float)(y * 128) + TESObjectLAND::pYOffsetBLOCK[j];
                        pLoadedData->ppVertices[j][i].z = z;
                        if (pLoadedData->HeightExtents.x > z)
                            pLoadedData->HeightExtents.x = z;
                        else if (pLoadedData->HeightExtents.y < z)
                            pLoadedData->HeightExtents.y = z;
                    }
                }
            }
            break;
        case 'TXTV':
            if (bloaddata)
            {
                if (ilastblock >= 0 && ilasttexindex >= 0)
                {
                    UInt32 ibuffersize = pFile->GetChunkSize();
                    if (!(ibuffersize & 7))
                    {
                        FILE_TEX_VERT_DATA* pvertdata = (FILE_TEX_VERT_DATA*)g_formHeap.AllocateMemory(ibuffersize, 1);
                        pFile->GetChunkData(pvertdata, ibuffersize);
                        FILE_TEX_VERT_DATA* entry = pvertdata;
                        for (UInt32 ivertcount = ibuffersize >> 3; ivertcount; entry++, ivertcount--)
                        {
                            if (entry->fPercent > 1.0f)
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                                entry->fPercent /= 100.0f;
#else
                                entry->fPercent /= 100.0;
#endif
                            SetTexturePercent((UInt8)ilastblock, entry->iVertIndex, (UInt16)ilasttexindex, entry->fPercent);
                        }
                        g_formHeap.FreeIfNotNull(pvertdata);
                    }
                    else
                        Warning("Land (%i, %i) found unrecognized vertex texture data in file %s.", GetCellX(),
                                     GetCellY(), pFile->GetFilename());
                }
                else
                    BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESLand.cpp", 952);
                ilasttexindex = -1;
                ilastblock = -1;
            }
            break;
        case 'TXTB':
            if (bloaddata)
            {
                FILE_TEX_DATA texdata;
                memset(&texdata, 0, sizeof(texdata));
                pFile->GetChunkData(&texdata, 8);
                AddCompileIndex(texdata.iTextureID, pFile);
                pLoadedData->pDefQuadTexture[texdata.cBlock] = dynamic_cast<TESLandTexture*>(TESForm::GetFormByNumericID(texdata.iTextureID));
                if (!pLoadedData->pDefQuadTexture[texdata.cBlock])
                {
                    Warning("Land (%i, %i) unable to find orig texture ID (%08X) for block %i.",
                                 GetCellX(),
                                 GetCellY(), texdata.iTextureID,
                                 texdata.cBlock);
                }
                else
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                    if (bQueueTextures)
                        pLoadedData->pDefQuadTexture[texdata.cBlock]->QueueTexture(pLoader);
#else
                    pLoadedData->pDefQuadTexture[texdata.cBlock]->QueueTexture();
#endif
            }
            break;
        case 'TXTA':
            if (bloaddata)
            {
                FILE_TEX_DATA texdata;
                memset(&texdata, 0, sizeof(texdata));
                pFile->GetChunkData(&texdata, 8);
                if ((UInt16)texdata.sIndex > 7)
                {
                    Warning("Land (%i, %i) clamping invalid curvert %i for block %i.",
                                 GetCellX(),
                                 GetCellY(),
                                 (UInt16)texdata.sIndex, texdata.cBlock);
                    texdata.sIndex = 7;
                }
                TESLandTexture* ptex;
                if (texdata.iTextureID)
                {
                    AddCompileIndex(texdata.iTextureID, pFile);
                    ptex = dynamic_cast<TESLandTexture*>(TESForm::GetFormByNumericID(texdata.iTextureID));
                    if (!ptex)
                    {
                        Warning("Land (%i, %i) unable to find additional texture ID (%08X) for block %i.",
                                     GetCellX(),
                                     GetCellY(),
                                     texdata.iTextureID, texdata.cBlock);
                    }
                }
                else
                    ptex = TESObjectLAND::pDefText;
                pLoadedData->pQuadTextureArray[texdata.cBlock][(UInt16)texdata.sIndex] = ptex;
                if (ptex)
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                    if (bQueueTextures)
                        ptex->QueueTexture(pLoader);
#else
                    ptex->QueueTexture();
#endif
                ilastblock = texdata.cBlock;
                ilasttexindex = (UInt16)texdata.sIndex;
            }
            break;
        }
    } while (pFile->NextChunk());
    MarkLoaded(bloaddata);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BF020 XB1.2.1 0x821F3D88 PC1.2 0x004BEF60 PC1.1 0x004B5FD0 PC1.0 0x004B60F0 XB1.0 ?.
SInt32 TESObjectLAND::GetCellX()
{
    if (pLoadedData)
        return this->pLoadedData->iCellX;
    if (pParentCell)
        return ((TESObjectCELL*)pParentCell)->GetDataX();
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline TESWorldSpace* TESObjectLAND::GetWorldSpace()
{
    if (pParentCell)
        return ((TESObjectCELL*)pParentCell)->GetWorldSpace();
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BF040 XB1.2.1 0x821F3DD8 PC1.2 0x004BEF80 PC1.1 0x004B5FF0 PC1.0 0x004B6110 XB1.0 ?.
SInt32 TESObjectLAND::GetCellY()
{
    if (pLoadedData)
        return this->pLoadedData->iCellY;
    if (pParentCell)
        return ((TESObjectCELL*)pParentCell)->GetDataY();
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BF210 XB1.2.1 ? PC1.2 0x004BF100 PC1.1 - PC1.0 - XB1.0 ?.
float TESObjectLAND::GetTexturePercent(UInt8 acBlock, UInt16 asVertIndex, UInt16 asTexIndex)
{
    float fOpacity = 0.0f;
    if (acBlock < 4 && asVertIndex < 0x121 && asTexIndex < 8 && pLoadedData && pLoadedData->ppPercentArrays[acBlock])
        fOpacity = this->pLoadedData->ppPercentArrays[acBlock][asVertIndex][asTexIndex];
    return fOpacity;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004C3C00 XB1.2.1 0x821FBF30 PC1.2 0x004C3C10 PC1.1 0x004BA200 PC1.0 0x004BA370 XB1.0 ?.
bool TESObjectLAND::GetLandNormal(const NiPoint3& aCoord, NiPoint3& aNormal, NiPoint3& aFaceNormal)
{
    COORD_DATA cdata;
    if (!GetCoordData(&cdata, aCoord, false))
        return false;
    return GetLandNormal(cdata, aNormal, aFaceNormal);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004C8680 XB1.2.1 0x821F6A48 PC1.2 0x004C8690 PC1.1 0x004BF540 PC1.0 0x004BF740 XB1.0 ?.
void TESObjectLAND::Save()
{
    if (!IsLandAltered())
        return;
    if (!(Data.iFlags & 8))
    {
        if (!pLoadedData || !pLoadedData->ppVertices || !pLoadedData->ppNormals || !pLoadedData->ppColorsA)
            return;
    }
    if (!HasGoodNormals())
        ForceGoodNormals();
    StartForm();
    AddChunk(DATA_ID, &Data.iFlags, 4);

    if (Data.iFlags & 1)
    {
        HGT_STRUCT hgts;
        SInt32 verts[0x441];
        CHAR_NORM norms[0x441];
        for (SInt32 iblock = 0; iblock < 4; iblock++)
        {
            SInt32 row = iblock / 2;
            SInt32 col = iblock % 2;
            SInt32 orig = (row * 33 + col) * 16;
            for (SInt32 i = 0; i < 0x121; i++)
            {
                UInt32 y = (UInt32)i / 17;
                SInt32 curvert = y * 16 + i + orig;
                BOOL skipvert = FALSE;
                if (y == 16)
                {
                    skipvert = TRUE;
                    if (row == 1)
                        skipvert = FALSE;
                }
                UInt32 x = i - y * 17;
                if (x == 16)
                {
                    if (col != 1)
                        continue;
                }
                else if (skipvert)
                    continue;
                verts[curvert] = FastFloatToInt(this->pLoadedData->ppVertices[iblock][i].z) >> 3;
                ((NiPoint3*)&pLoadedData->ppNormals[iblock][i])->Unitize();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                norms[curvert].cX = (char)(SInt32)(pLoadedData->ppNormals[iblock][i].x * 127.0f);
                norms[curvert].cY = (char)(SInt32)(pLoadedData->ppNormals[iblock][i].y * 127.0f);
                norms[curvert].cZ = (char)(SInt32)(pLoadedData->ppNormals[iblock][i].z * 127.0f);
#else
                norms[curvert].cX = (char)(SInt32)(pLoadedData->ppNormals[iblock][i].x * 127.0);
                norms[curvert].cY = (char)(SInt32)(pLoadedData->ppNormals[iblock][i].y * 127.0);
                norms[curvert].cZ = (char)(SInt32)(pLoadedData->ppNormals[iblock][i].z * 127.0);
#endif
            }
        }
        AddChunk(VNML_ID, norms, 0xCC3);

        SInt32 lastheight = verts[0];
        hgts.fOrigin = (float)lastheight;
        bool saveerror = false;
        for (SInt32 i = 0; i < 0x441; i++)
        {
            if (abs(verts[i] - lastheight) >= 0x80)
            {
                saveerror = true;
                if (verts[i] > lastheight)
                    hgts.pVdelta[i] = 0x7F;
                else
                    hgts.pVdelta[i] = -0x7F;
            }
            else
                hgts.pVdelta[i] = (SInt8)(verts[i] - lastheight);
            if ((i + 1) % 33 == 0)
                lastheight = verts[i - 32];
            else if (!saveerror)
                lastheight = verts[i];
            else
                lastheight += hgts.pVdelta[i];
        }
        AddChunk(VHGT_ID, &hgts, sizeof(hgts));
        if (saveerror)
        {
            Warning("Error saving land height Data for cell (%i, %i). Error correction attempted.\r\n",
                         GetCellX(),
                         GetCellY());
        }
    }

    if (Data.iFlags & 2)
    {
        CLR_RGB clrarray[0x441];
        for (SInt32 iblock = 0; iblock < 4; iblock++)
        {
            SInt32 row = iblock / 2;
            SInt32 col = iblock % 2;
            SInt32 orig = (row * 33 + col) * 16;
            for (SInt32 i = 0; i < 0x121; i++)
            {
                UInt32 y = (UInt32)i / 17;
                SInt32 curvert = y * 16 + i + orig;
                BOOL skipvert = FALSE;
                if (y == 16)
                {
                    skipvert = TRUE;
                    if (row == 1)
                        skipvert = FALSE;
                }
                UInt32 x = i - y * 17;
                if (x == 16)
                {
                    if (col != 1)
                        continue;
                }
                else if (skipvert)
                    continue;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                clrarray[curvert].cR = (UInt8)(pLoadedData->ppColorsA[iblock][i].r * 255.0f);
                clrarray[curvert].cG = (UInt8)(pLoadedData->ppColorsA[iblock][i].g * 255.0f);
                clrarray[curvert].cB = (UInt8)(pLoadedData->ppColorsA[iblock][i].b * 255.0f);
#else
                clrarray[curvert].cR = (UInt8)(pLoadedData->ppColorsA[iblock][i].r * 255.0);
                clrarray[curvert].cG = (UInt8)(pLoadedData->ppColorsA[iblock][i].g * 255.0);
                clrarray[curvert].cB = (UInt8)(pLoadedData->ppColorsA[iblock][i].b * 255.0);
#endif
            }
        }
        AddChunk(VCLR_ID, clrarray, 0xCC3);
    }

    if (Data.iFlags & 4)
    {
        AdjustTextureArrays();
        for (SInt32 iblock = 0; iblock < 4; iblock++)
        {
            if (pLoadedData->pDefQuadTexture[iblock] && pLoadedData->pDefQuadTexture[iblock] != TESObjectLAND::pDefText)
            {
                FILE_TEX_DATA texdata;
                texdata.cBlock = (UInt8)iblock;
                texdata.sIndex = -1;
                texdata.iTextureID = pLoadedData->pDefQuadTexture[iblock]->GetFormID();
                AddChunk(BTXT_ID, &texdata, 8);
            }
            if (!pLoadedData->pQuadTextureArray[iblock])
                continue;
            for (SInt32 itex = 0; itex < 8; itex++)
            {
                TESLandTexture* ptex = pLoadedData->pQuadTextureArray[iblock][itex];
                if (!ptex)
                    continue;
                FILE_TEX_DATA texdata;
                FILE_TEX_VERT_DATA pvertarray[0x121];
                texdata.cBlock = (UInt8)iblock;
                texdata.sIndex = (SInt16)itex;
                texdata.iTextureID = ptex != TESObjectLAND::pDefText ? ptex->GetFormID() : 0;
                AddChunk(ATXT_ID, &texdata, 8);
                SInt32 itexverts = 0;
                for (SInt32 ivert = 0; ivert < 0x121; ivert++)
                {
                    if (!pLoadedData->ppPercentArrays[iblock])
                    {
                        BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESLand.cpp", 2235);
                        continue;
                    }
                    float opacity = GetTexturePercent((UInt8)iblock, (UInt16)ivert, (UInt16)itex);
                    if (opacity > 0.0f)
                    {
                        pvertarray[itexverts].iVertIndex = (UInt16)ivert;
                        pvertarray[itexverts].fPercent = opacity;
                        itexverts++;
                    }
                }
                if (itexverts)
                    AddChunk(VTXT_ID, pvertarray, itexverts * 8);
            }
        }
    }
    CloseForm();
    CompressSaveBuffer();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004C5AA0 XB1.2.1 0x821F9568 PC1.2 0x004C5AB0 PC1.1 0x004BBD00 PC1.0 0x004BBED0 XB1.0 ?.
TESLandTexture* TESObjectLAND::GetMainTexture(const NiPoint3& aCoord)
{
    TESLandTexture* prettex = 0;
    COORD_DATA cdata;
    if (GetCoordData(&cdata, aCoord, true))
        prettex = (TESLandTexture*)GetMainTexture(cdata.iBlock, cdata.iVertidx);
    return prettex;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004C5AF0 XB1.2.1 ? PC1.2 0x004C5B00 PC1.1 0x004BBD50 PC1.0 0x004BBF20 XB1.0 ?.
NiGeometry* TESObjectLAND::GetGeometry(const NiPoint3& coord)
{
    COORD_DATA cdata;
    if (GetCoordData(&cdata, coord, false) && pLoadedData && pLoadedData->ppMesh && (pLoadedData->ppMesh)[cdata.iBlock])
    {
        NiNode* pNode = (this->pLoadedData->ppMesh)[cdata.iBlock];
        if (pNode->m_kChildren.m_usSize > 0)
            return (NiGeometry*)pNode->m_kChildren.m_pBase[0].m_pObject;
    }
    return 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004C5B50 XB1.2.1 0x821FDB38 PC1.2 0x004C5B60 PC1.1 0x004BBDB0 PC1.0 0x004BBF80 XB1.0 ?.
CPP_INLINE bool TESObjectLAND::GetLandHeight(const NiPoint3& coord, float& height)
{
    COORD_DATA cdata;
    if (!GetCoordData(&cdata, coord, false))
    {
        height = -2048.0f;
        return false;
    }
    return GetLandHeight(cdata, height);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004BF270 XB1.2.1 ? PC1.2 0x004BF160 PC1.1 0x004B6510 PC1.0 0x004B6660 XB1.0 ?.
void TESObjectLAND::SetTexturePercent(UInt8 acBlock, UInt16 asVertIndex, UInt16 asTexIndex, float afPercent)
{
    if (acBlock < 4 && asVertIndex < 0x121 && asTexIndex < 8 && pLoadedData)
    {
        if (afPercent > 0.0f)
            this->pLoadedData->ppPercentArrays[acBlock][asVertIndex][asTexIndex] = afPercent;
        else if (pLoadedData->ppPercentArrays[acBlock])
            pLoadedData->ppPercentArrays[acBlock][asVertIndex][asTexIndex] = 0.0f;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BF160 XB1.2.1 0x821F9810 PC1.2 0x004BF050 PC1.1 - PC1.0 - XB1.0 ?.
float TESObjectLAND::GetDefaultTexturePercent(UInt8 acBlock, UInt16 asVertIndex)
{
    float fOpacity = 0.0f;
    if (acBlock < 4 && asVertIndex < 0x121 && pLoadedData && pLoadedData->ppPercentArrays[acBlock])
    {
        float* pLayers = this->pLoadedData->ppPercentArrays[acBlock][asVertIndex];
        float fSum = 0.0f;
        for (int i = 0; i < 8; i++)
            fSum += pLayers[i];
        fOpacity = fSum;
    }
    return 1.0f - fOpacity;
}

// Picks the grasses of every land vertex at the density evaluation step: the base texture's grasses where the
// base texture covers enough of the vertex area, then the grasses of every layer texture shown there; the
// vertex's grasses are kept in the quad's grass map.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004C0640 XB1.2.1 0x821FAF20 PC1.2 0x004C0620 PC1.1 0x004B9000 PC1.0 0x004B9160 XB1.0 ?.
bool TESObjectLAND::CalculateGrasParams()
{
    if (!pLoadedData)
        return false;
    float fThreshold = fTexturePctThreshold.uValue.f < 0.0 ? 0.0 : fTexturePctThreshold.uValue.f;
    fThreshold = fThreshold > 1.0 ? 0.9 : fThreshold;
    SInt32 iMaxTypes = iMaxGrassTypesPerTexture.uValue.i;
    TESObjectLAND::iGrassEvalSize = iGrassDensityEvalSize.uValue.i;
    if (TESObjectLAND::iGrassEvalSize != 1 && TESObjectLAND::iGrassEvalSize != 2 && TESObjectLAND::iGrassEvalSize != 4 && TESObjectLAND::iGrassEvalSize != 8)
        TESObjectLAND::iGrassEvalSize = 2;
    for (SInt32 uiQuad = 0; uiQuad < 4; uiQuad++)
    {
        SInt32 iCount = 0;
        for (SInt32 iX = TESObjectLAND::iGrassEvalSize; iX < 16; iX += TESObjectLAND::iGrassEvalSize * 2)
        {
            for (SInt32 iY = TESObjectLAND::iGrassEvalSize; iY < 16; iY += TESObjectLAND::iGrassEvalSize * 2)
            {
                SInt32 iMaxParams = 16;
                TESGrassAreaParam** ppParams = new TESGrassAreaParam*[iMaxParams];
                memset(ppParams, 0, 16 * sizeof(TESGrassAreaParam*));
                SInt32 iVertex = iY * 17 + iX;
                if (this->pLoadedData->pDefQuadTexture[uiQuad])
                {
                    BSSimpleList<TESGrass*>* pgrassList = pLoadedData->pDefQuadTexture[uiQuad]->GetGrassList();
                    SInt32 iTypes = 0;
                    for (;
                        pgrassList && iCount < 16 && iTypes <= iMaxTypes; pgrassList = pgrassList->m_pkNext)
                    {
                        TESGrass* pGrass = pgrassList->m_item;
                        if (!pGrass)
                            continue;
                        iTypes++;
                        TESGrassAreaParam* pParam = new TESGrassAreaParam;
                        ppParams[iCount] = pParam;
                        memset(pParam, 0, sizeof(TESGrassAreaParam));
                        ppParams[iCount]->kGrassParam.pcGeomFilename = pGrass->GetModel();
                        ppParams[iCount]->kGrassParam.iGrassID = pGrass->GetFormID();
                        ppParams[iCount]->kGrassParam.fWaveOffsetRange = TESGrass::fWaveOffsetRange.uValue.f;
                        ppParams[iCount]->kGrassParam.fWavePeriod = pGrass->GetWavePeriod();
                        ppParams[iCount]->kGrassParam.fColorRange = pGrass->GetColorRange();
                        ppParams[iCount]->kGrassParam.fPositionRange = pGrass->GetPositionRange();
                        ppParams[iCount]->kGrassParam.fHeightRange = pGrass->GetHeightRange();
                        ppParams[iCount]->kGrassParam.bVertexLighting = pGrass->GetVertexLighting();
                        ppParams[iCount]->kGrassParam.bFitToSlope = pGrass->GetFitToSlope();
                        ppParams[iCount]->kGrassParam.bUniformScaing = pGrass->GetUniformScaling();
                        float fDensity = pGrass->GetDensity() / 100.0;
                        ppParams[iCount]->pfDensity[0] = GetDefaultTexturePercent(uiQuad, iVertex - 18) > fThreshold ? fDensity : 0.0f;
                        ppParams[iCount]->pfDensity[1] = GetDefaultTexturePercent(uiQuad, iVertex - 17) > fThreshold ? fDensity : 0.0f;
                        ppParams[iCount]->pfDensity[2] = GetDefaultTexturePercent(uiQuad, iVertex - 16) > fThreshold ? fDensity : 0.0f;
                        ppParams[iCount]->pfDensity[3] = GetDefaultTexturePercent(uiQuad, iVertex - 1) > fThreshold ? fDensity : 0.0f;
                        ppParams[iCount]->pfDensity[4] = GetDefaultTexturePercent(uiQuad, iVertex) > fThreshold ? fDensity : 0.0f;
                        ppParams[iCount]->pfDensity[5] = GetDefaultTexturePercent(uiQuad, iVertex + 1) > fThreshold ? fDensity : 0.0f;
                        ppParams[iCount]->pfDensity[6] = GetDefaultTexturePercent(uiQuad, iVertex + 16) > fThreshold ? fDensity : 0.0f;
                        ppParams[iCount]->pfDensity[7] = GetDefaultTexturePercent(uiQuad, iVertex + 17) > fThreshold ? fDensity : 0.0f;
                        ppParams[iCount]->pfDensity[8] = GetDefaultTexturePercent(uiQuad, iVertex + 18) > fThreshold ? fDensity : 0.0f;
                        float* pfDensity = ppParams[iCount]->pfDensity;
                        float* pf = pfDensity;
                        float fSum = 0.0f;
                        SInt32 i = 9;
                        do
                        {
                            fSum += *pf++;
                        } while (--i);
                        if (fSum / 9.0 < fThreshold)
                            memset(pfDensity, 0, sizeof(pParam->pfDensity));
                        iCount++;
                    }
                }
                for (SInt32 uiLayer = 0; uiLayer < 8; uiLayer++)
                {
                    if (!pLoadedData->pQuadTextureArray[uiQuad][uiLayer] || !pLoadedData->ppPercentArrays[uiQuad])
                        continue;
                    if (!(pLoadedData->ppPercentArrays[uiQuad][iVertex - 18][uiLayer] > 0.1f || pLoadedData->ppPercentArrays[uiQuad][iVertex - 17][uiLayer] > 0.1f
                        || pLoadedData->ppPercentArrays[uiQuad][iVertex - 16][uiLayer] > 0.1f || pLoadedData->ppPercentArrays[uiQuad][iVertex - 1][uiLayer] > 0.1f
                        || pLoadedData->ppPercentArrays[uiQuad][iVertex][uiLayer] > 0.1f || pLoadedData->ppPercentArrays[uiQuad][iVertex + 1][uiLayer] > 0.1f
                        || pLoadedData->ppPercentArrays[uiQuad][iVertex + 16][uiLayer] > 0.1f || pLoadedData->ppPercentArrays[uiQuad][iVertex + 17][uiLayer] > 0.1f
                        || pLoadedData->ppPercentArrays[uiQuad][iVertex + 18][uiLayer] > 0.1f))
                        continue;
                    SInt32 iTypes = 0;
                    for (BSSimpleList<TESGrass*>* pgrassList = pLoadedData->pQuadTextureArray[uiQuad][uiLayer]->GetGrassList();
                        pgrassList && iCount < 16 && iTypes <= iMaxTypes; pgrassList = pgrassList->m_pkNext)
                    {
                        TESGrass* pGrass = pgrassList->m_item;
                        if (!pGrass)
                            continue;
                        TESGrassAreaParam* pParam = new TESGrassAreaParam;
                        iTypes++;
                        ppParams[iCount] = pParam;
                        memset(pParam, 0, sizeof(TESGrassAreaParam));
                        memset(ppParams[iCount]->pfDensity, 0, sizeof(pParam->pfDensity));
                        ppParams[iCount]->kGrassParam.pcGeomFilename = pGrass->GetModel();
                        ppParams[iCount]->kGrassParam.iGrassID = pGrass->GetFormID();
                        ppParams[iCount]->kGrassParam.fWaveOffsetRange = TESGrass::fWaveOffsetRange.uValue.f;
                        ppParams[iCount]->kGrassParam.fWavePeriod = pGrass->GetWavePeriod();
                        ppParams[iCount]->kGrassParam.fColorRange = pGrass->GetColorRange();
                        ppParams[iCount]->kGrassParam.fPositionRange = pGrass->GetPositionRange();
                        ppParams[iCount]->kGrassParam.fHeightRange = pGrass->GetHeightRange();
                        ppParams[iCount]->kGrassParam.bVertexLighting = pGrass->GetVertexLighting();
                        ppParams[iCount]->kGrassParam.bFitToSlope = pGrass->GetFitToSlope();
                        ppParams[iCount]->kGrassParam.bUniformScaing = pGrass->GetUniformScaling();
                        float fDensity = pGrass->GetDensity() / 100.0;
                        ppParams[iCount]->pfDensity[2] = pLoadedData->ppPercentArrays[uiQuad][iVertex - 16][uiLayer] > fThreshold ? fDensity : 0.0f;
                        ppParams[iCount]->pfDensity[1] = pLoadedData->ppPercentArrays[uiQuad][iVertex - 17][uiLayer] > fThreshold ? fDensity : 0.0f;
                        ppParams[iCount]->pfDensity[0] = pLoadedData->ppPercentArrays[uiQuad][iVertex - 18][uiLayer] > fThreshold ? fDensity : 0.0f;
                        ppParams[iCount]->pfDensity[5] = pLoadedData->ppPercentArrays[uiQuad][iVertex + 1][uiLayer] > fThreshold ? fDensity : 0.0f;
                        ppParams[iCount]->pfDensity[4] = pLoadedData->ppPercentArrays[uiQuad][iVertex][uiLayer] > fThreshold ? fDensity : 0.0f;
                        ppParams[iCount]->pfDensity[3] = pLoadedData->ppPercentArrays[uiQuad][iVertex - 1][uiLayer] > fThreshold ? fDensity : 0.0f;
                        ppParams[iCount]->pfDensity[8] = pLoadedData->ppPercentArrays[uiQuad][iVertex + 18][uiLayer] > fThreshold ? fDensity : 0.0f;
                        ppParams[iCount]->pfDensity[7] = pLoadedData->ppPercentArrays[uiQuad][iVertex + 17][uiLayer] > fThreshold ? fDensity : 0.0f;
                        ppParams[iCount]->pfDensity[6] = pLoadedData->ppPercentArrays[uiQuad][iVertex + 16][uiLayer] > fThreshold ? fDensity : 0.0f;
                        float* pfDensity = ppParams[iCount]->pfDensity;
                        float* pf = pfDensity;
                        float fSum = 0.0f;
                        SInt32 i = 9;
                        do
                        {
                            fSum += *pf++;
                        } while (--i);
                        if (fSum / 9.0 < fThreshold)
                            memset(pfDensity, 0, sizeof(pParam->pfDensity));
                        iCount++;
                    }
                }
                if (ppParams[0])
                    pLoadedData->pmGrassMap[uiQuad].SetAt(iVertex, ppParams);
                else
                    delete ppParams;
                iCount = 0;
            }
        }
    }
    return true;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004BFDC0 XB1.2.1 ? PC1.2 0x004BFCA0 PC1.1 0x004B7690 PC1.0 0x004B77E0 XB1.0 ?.
void TESObjectLAND::SetCell(TESObjectCELL* apCell)
{
    pParentCell = apCell;
    if (apCell)
    {
        TESWorldSpace* pworld = apCell->GetWorldSpace();
        if (pworld && pworld->GetParent())
            SetLandRemapped(true);
        else
            SetLandRemapped(false);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004C79A0 XB1.2.1 0x821F5100 PC1.2 0x004C79B0 PC1.1 0x004BE800 PC1.0 0x004BEA00 XB1.0 ?.
bool TESObjectLAND::LoadVertices(bool abLoad3D)
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    if (Interface::GetLoadingMenuVisible())
#else
    // 1.2 change: the loading menu no longer only counts while the background file loader exists.
    if (FileFinder::pFinder && FileFinder::pFinder->GetFileLoader() && Interface::GetLoadingMenuVisible())
#endif
        abLoad3D = false;
    if (IsLoaded())
    {
        if (!pLoadedData->ppMesh && abLoad3D)
            Attach3D();
        return true;
    }
    if (!GetLandRemapped() && ((!(Data.iFlags & 1) && !(Data.iFlags & 2) && !(Data.iFlags & 4)) || !GetFile(-1)))
    {
        CreateLandscape();
        if (abLoad3D)
            Attach3D();
        return true;
    }
    CreateLandscape();
    bool success = LoadVerticesIntoArrays();
    MarkLoaded(true);
    if (abLoad3D)
        Attach3D();
    return success;
}

// Sets up the shading of the quads: unless the land has vertex colours they are reset to white, every quad node
// gets its layer opacities as binary extra data, and its shader property gets the textures and specular
// exponents of the base and layer textures.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004C2630 XB1.2.1 0x821F86A0 PC1.2 0x004C2640 PC1.1 0x004B7B20 PC1.0 0x004B7C80 XB1.0 ?.
bool TESObjectLAND::InitLandscape()
{
    if (!pLoadedData || !pLoadedData->ppMesh || !*pLoadedData->ppMesh)
        return false;
    NiColorA defcol;
    defcol.b = defcol.g = defcol.r = 1.0f;
    defcol.a = 0.0f;
    if (!(Data.iFlags & 2))
    {
        for (SInt32 uiQuad = 0; uiQuad < 4; uiQuad++)
        {
            for (SInt32 i = 0; i < 17; i++)
            {
                for (SInt32 j = 0; j < 17; j++)
                    this->pLoadedData->ppColorsA[uiQuad][i * 17 + j] = defcol;
            }
        }
    }
    Data.iFlags |= 8;
    for (SInt32 uiQuad = 0; uiQuad < 4; uiQuad++)
    {
        float*** pppPercent = pLoadedData->ppPercentArrays;
        if (pppPercent)
        {
            NiBinaryExtraData* pExtra = new NiBinaryExtraData(0x2420, (char*)pLoadedData->ppPercentArrays[uiQuad][0]);
            (pLoadedData->ppMesh)[uiQuad]->AddExtraData("tex %", pExtra);
        }
        BSShaderManager::PrepareObject((pLoadedData->ppMesh)[uiQuad], 1, 1, 1);
        NiProperty* pProperty = (pLoadedData->ppMesh)[uiQuad]->GetAt(0)->GetProperty(NiProperty::SHADE);
        BOOL bLighting = pProperty && ((BSShaderProperty*)pProperty)->GetShaderPropertyType() >= 5
            && ((BSShaderProperty*)pProperty)->GetShaderPropertyType() <= 10;
        BSShaderProperty* pShader = bLighting ? (BSShaderProperty*)pProperty : 0;
        if (!pShader)
            continue;
        if (pLoadedData->pDefQuadTexture[uiQuad])
            pLoadedData->pDefQuadTexture[uiQuad]->AddToTesTextures();
        for (SInt32 i = 0; i < 8; i++)
        {
            if (pLoadedData->pQuadTextureArray[uiQuad][i])
                pLoadedData->pQuadTextureArray[uiQuad][i]->AddToTesTextures();
        }
        ((BSShaderPPLightingProperty*)pShader)->SetLandscapeTextures((pLoadedData->pDefQuadTexture[uiQuad] ? pLoadedData->pDefQuadTexture[uiQuad]->GetImage() : NiPointer<NiSourceTexture>(0)),
            (pLoadedData->pQuadTextureArray[uiQuad][0] ? pLoadedData->pQuadTextureArray[uiQuad][0]->GetImage() : NiPointer<NiSourceTexture>(0)), (pLoadedData->pQuadTextureArray[uiQuad][1] ? pLoadedData->pQuadTextureArray[uiQuad][1]->GetImage() : NiPointer<NiSourceTexture>(0)),
            (pLoadedData->pQuadTextureArray[uiQuad][2] ? pLoadedData->pQuadTextureArray[uiQuad][2]->GetImage() : NiPointer<NiSourceTexture>(0)), (pLoadedData->pQuadTextureArray[uiQuad][3] ? pLoadedData->pQuadTextureArray[uiQuad][3]->GetImage() : NiPointer<NiSourceTexture>(0)),
            (pLoadedData->pQuadTextureArray[uiQuad][4] ? pLoadedData->pQuadTextureArray[uiQuad][4]->GetImage() : NiPointer<NiSourceTexture>(0)), (pLoadedData->pQuadTextureArray[uiQuad][5] ? pLoadedData->pQuadTextureArray[uiQuad][5]->GetImage() : NiPointer<NiSourceTexture>(0)),
            (pLoadedData->pQuadTextureArray[uiQuad][6] ? pLoadedData->pQuadTextureArray[uiQuad][6]->GetImage() : NiPointer<NiSourceTexture>(0)), (pLoadedData->pQuadTextureArray[uiQuad][7] ? pLoadedData->pQuadTextureArray[uiQuad][7]->GetImage() : NiPointer<NiSourceTexture>(0)));
        ((BSShaderPPLightingProperty*)pShader)->SetLandscapeSpecularExponents(
            pLoadedData->pDefQuadTexture[uiQuad] ? pLoadedData->pDefQuadTexture[uiQuad]->GetSpecularExponent() : 0,
            pLoadedData->pQuadTextureArray[uiQuad][0] ? pLoadedData->pQuadTextureArray[uiQuad][0]->GetSpecularExponent() : 0,
            pLoadedData->pQuadTextureArray[uiQuad][1] ? pLoadedData->pQuadTextureArray[uiQuad][1]->GetSpecularExponent() : 0,
            pLoadedData->pQuadTextureArray[uiQuad][2] ? pLoadedData->pQuadTextureArray[uiQuad][2]->GetSpecularExponent() : 0,
            pLoadedData->pQuadTextureArray[uiQuad][3] ? pLoadedData->pQuadTextureArray[uiQuad][3]->GetSpecularExponent() : 0,
            pLoadedData->pQuadTextureArray[uiQuad][4] ? pLoadedData->pQuadTextureArray[uiQuad][4]->GetSpecularExponent() : 0,
            pLoadedData->pQuadTextureArray[uiQuad][5] ? pLoadedData->pQuadTextureArray[uiQuad][5]->GetSpecularExponent() : 0,
            pLoadedData->pQuadTextureArray[uiQuad][6] ? pLoadedData->pQuadTextureArray[uiQuad][6]->GetSpecularExponent() : 0,
            pLoadedData->pQuadTextureArray[uiQuad][7] ? pLoadedData->pQuadTextureArray[uiQuad][7]->GetSpecularExponent() : 0, 0);
    }
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    InitLandscapeLODTexturing();
#endif
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004BF2F0 XB1.2.1 0x821F9E80 PC1.2 0x004BF1E0 PC1.1 0x004B6590 PC1.0 0x004B66E0 XB1.0 ?.
void TESObjectLAND::RemoveTextureFromArrays(UInt8 acBlock, UInt16 asRemoveIndex)
{
    if (acBlock < 4 && asRemoveIndex < 8 && pLoadedData)
    {
        for (SInt32 i = asRemoveIndex; i < 7; i++)
            this->pLoadedData->pQuadTextureArray[acBlock][i] = this->pLoadedData->pQuadTextureArray[acBlock][i + 1];
        pLoadedData->pQuadTextureArray[acBlock][7] = 0;
        if (pLoadedData->ppPercentArrays[acBlock])
        {
            for (SInt32 pos = 0; pos < 0x121; pos++)
            {
                for (SInt32 i = asRemoveIndex; i < 7; i++)
                    pLoadedData->ppPercentArrays[acBlock][pos][i] = pLoadedData->ppPercentArrays[acBlock][pos][i + 1];
                pLoadedData->ppPercentArrays[acBlock][pos][7] = 0.0f;
            }
        }
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004BF440 XB1.2.1 0x821FA008 PC1.2 0x004BF330 PC1.1 0x004B66F0 PC1.0 0x004B6840 XB1.0 ?.
void TESObjectLAND::SetNewDefaultTexture(UInt8 acBlock, UInt16 asNewDefaultIndex)
{
    if (acBlock < 4 && asNewDefaultIndex < 8 && pLoadedData)
    {
        TESLandTexture* pOld = this->pLoadedData->pDefQuadTexture[acBlock];
        pLoadedData->pDefQuadTexture[acBlock] = pLoadedData->pQuadTextureArray[acBlock][asNewDefaultIndex];
        pLoadedData->pQuadTextureArray[acBlock][asNewDefaultIndex] = pOld;
        if (pLoadedData->ppPercentArrays[acBlock])
        {
            for (SInt32 i = 0; i < 0x121; i++)
            {
                float fSum = 0.0f;
                for (UInt32 j = 0; j < 8; j++)
                    fSum += GetTexturePercent(acBlock, i, j);
                fSum = 1.0f - fSum;
                if (fSum < 0.0f)
                    fSum = 0.0f;
                pLoadedData->ppPercentArrays[acBlock][i][asNewDefaultIndex] = fSum;
            }
        }
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004BF550 XB1.2.1 0x821FA2A8 PC1.2 0x004BF440 PC1.1 0x004B68D0 PC1.0 0x004B6A20 XB1.0 ?.
float TESObjectLAND::GetTextureUsePercent(UInt8 acBlock, UInt16 asTexIndex)
{
    float fSum = 0.0f;
    if (acBlock < 4 && asTexIndex < 8 && pLoadedData && pLoadedData->pQuadTextureArray[acBlock] && pLoadedData->pQuadTextureArray[acBlock][asTexIndex])
    {
        for (SInt32 i = 0; i < 0x121; i++)
            fSum += GetTexturePercent(acBlock, i, asTexIndex);
    }
    return fSum;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x004BFCC0 XB1.2.1 ? PC1.2 0x004BFBA0 PC1.1 0x004BB200 PC1.0 0x004BB380 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int>,unsigned int,TESGrassAreaParam * *>;

// FUNCTION PC1.2.1 0x004BFD10 XB1.2.1 0x821FF078 PC1.2 0x004BFBF0 PC1.1 0x004BB290 PC1.0 0x004BB410 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, unsigned int, TESGrassAreaParam * * >;

// FUNCTION PC1.2.1 0x004C16E0 XB1.2.1 0x821FF478 PC1.2 0x004C16F0 PC1.1 0x004BB220 PC1.0 0x004BB3A0 XB1.0 ?.
template <>
NiTPointerMap<unsigned int, TESGrassAreaParam * *>::~NiTPointerMap()
{
    this->RemoveAll();
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004BC360 PC1.0 0x004BC530 XB1.0 ?.
// FUNCTION PC1.2.1 0x004C4BE0 XB1.2.1 0x821FF0E0 PC1.2 0x004C4BF0 PC1.1 0x004BC3B0 PC1.0 0x004BC580 XB1.0 ?.
template class NiTPointerMap<unsigned int, TESGrassAreaParam * * >;

// FUNCTION PC1.2.1 0x004C6170 XB1.2.1 0x821FEF30 PC1.2 0x004C6180 PC1.1 0x004BC640 PC1.0 0x004BC810 XB1.0 ?.
TESObjectLAND::LoadedLandData::LoadedLandData()
{
    ppMesh = 0;
    ppVertices = 0;
    ppNormals = 0;
    ppColorsA = 0;
    ppNormalsSet = 0;
    spBorder = 0;
    HeightExtents = NiPoint2(3.402823466e+38f, -3.402823466e+38f);
    for (int i = 0; i < 4; ++i)
        pDefQuadTexture[i] = TESObjectLAND::pDefText;
    memset(pQuadTextureArray, 0, sizeof(pQuadTextureArray));
    memset(ppPercentArrays, 0, sizeof(ppPercentArrays));
    pMoppCode = 0;
}

// FUNCTION PC1.2.1 0x004C2180 XB1.2.1 ? PC1.2 0x004C2190 PC1.1 0x004BB820 PC1.0 0x004BB9A0 XB1.0 ?.

// Position of a vertex of a land quad: from the loaded vertex array, else from the quad geometry, else (0, 0, -2048).
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004C1DD0 XB1.2.1 0x821F3EF8 PC1.2 0x004C1DE0 PC1.1 0x004B76D0 PC1.0 0x004B7820 XB1.0 ?.
void TESObjectLAND::GetVertex(SInt32 iblock, SInt32 index, NiPoint3& vert)
{
    if (!HasVertices())
    {
        vert = NiPoint3(0.0f, 0.0f, -2048.0f);
    }
    else if (pLoadedData->ppVertices && pLoadedData->ppVertices[iblock])
    {
        vert = pLoadedData->ppVertices[iblock][index];
    }
    else if (pLoadedData->ppMesh && pLoadedData->ppMesh[iblock])
    {
        NiGeometry* shape = (NiGeometry*)pLoadedData->ppMesh[iblock]->GetAt(0);
        vert = shape->GetVertices()[index];
    }
    else
    {
        BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESLand.cpp", 464);
        vert = NiPoint3(0.0f, 0.0f, -2048.0f);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004C44C0 XB1.2.1 0x821FDBB0 PC1.2 0x004C44D0 PC1.1 0x004BABC0 PC1.0 0x004BAD30 XB1.0 ?.
bool TESObjectLAND::GetLandHeight(const COORD_DATA& cdata, float& height)
{
#if OBLIVION_VERSION < OBLIVION_1_1_425
    // 1.0 re-reads iBlock for each call.
    NiPoint3 v0;
    NiPoint3 v1;
    NiPoint3 v2;
    GetVertex(cdata.iBlock, cdata.iTrivertidx[0], v0);
    GetVertex(cdata.iBlock, cdata.iTrivertidx[1], v1);
    GetVertex(cdata.iBlock, cdata.iTrivertidx[2], v2);
#else
    UInt32 uiQuad = cdata.iBlock;
    NiPoint3 v0;
    NiPoint3 v1;
    NiPoint3 v2;
    GetVertex(uiQuad, cdata.iTrivertidx[0], v0);
    GetVertex(uiQuad, cdata.iTrivertidx[1], v1);
    GetVertex(uiQuad, cdata.iTrivertidx[2], v2);
#endif
    if (!cdata.bTriright)
    {
        float fT = (v0.z - v1.z) * 0.0078125f;
        float fU = (v2.z - v0.z) * 0.0078125f;
        if (!cdata.bTriupper)
            height = v1.z + cdata.Tilepoint.x * fT + cdata.Tilepoint.y * fU;
        else
            height = v1.z + cdata.Tilepoint.y * fT + cdata.Tilepoint.x * fU;
    }
    else if (cdata.bTriupper)
    {
        float fP = (v0.z - v2.z) * 0.0078125f;
        float fQ = (v0.z - v1.z) * 0.0078125f;
        height = v0.z - ((128.0f - cdata.Tilepoint.x) * fP + (128.0f - cdata.Tilepoint.y) * fQ);
    }
    else
    {
        float fT = (v1.z - v0.z) * 0.0078125f;
        float fU = (v2.z - v0.z) * 0.0078125f;
        height = v0.z + cdata.Tilepoint.x * fT + cdata.Tilepoint.y * fU;
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004BF060 XB1.2.1 0x821F3E28 PC1.2 0x004BEFA0 PC1.1 0x004B6010 PC1.0 0x004B6130 XB1.0 ?.
float TESObjectLAND::GetWorldCellX()
{
    SInt32 ival;
    ival = GetCellX();
    return (float)(ival << 12);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004BF0A0 XB1.2.1 0x821F3E90 PC1.2 0x004BEFE0 PC1.1 0x004B6050 PC1.0 0x004B6170 XB1.0 ?.
float TESObjectLAND::GetWorldCellY()
{
    SInt32 ival;
    ival = GetCellY();
    return (float)(ival << 12);
}

// Name src: OR PDB. Args & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x004C3C50 XB1.2.1 0x821FD018 PC1.2 0x004C3C60 PC1.1 0x004BA250 PC1.0 0x004BA3C0 XB1.0 ?.
bool TESObjectLAND::IsNormalSet(const NiPoint3& coord)
{
    COORD_DATA cdata;
    if (!GetCoordData(&cdata, coord, false))
        return 0;
    return pLoadedData->ppNormalsSet[cdata.iBlock][cdata.iVertidx];
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004C1E80 XB1.2.1 0x821F4058 PC1.2 0x004C1E90 PC1.1 0x004B77D0 PC1.0 0x004B7930 XB1.0 ?.
void TESObjectLAND::GetNormal(SInt32 iblock, SInt32 index, NiPoint3& norm)
{
    if (!HasVertices())
    {
        norm = NiPoint3(0.0f, 0.0f, 1.0f);
    }
    else
    {
        bool bFound = false;
        if (pLoadedData->ppNormals && pLoadedData->ppNormals[iblock])
        {
            norm = pLoadedData->ppNormals[iblock][index];
            bFound = true;
        }
        else if (pLoadedData->ppMesh && pLoadedData->ppMesh[iblock])
        {
        NiGeometry* shape = (NiGeometry*)pLoadedData->ppMesh[iblock]->GetAt(0);
            if (shape->GetNormals())
            {
                norm = shape->GetNormals()[index];
                bFound = true;
            }
            else
            {
                NiGeometryDataIteratorNiPoint3 normaliter(0, 0, 0, false);
                NiGeometryData* pgeodata = shape->GetModelData();
                NiAdditionalGeometryData* pkAGD = pgeodata->GetAdditionalGeometryData();
                if (pkAGD && pkAGD->GetVBReady() && pgeodata->LockPackedVertexData(true))
                {
                    pgeodata->GetNormalsIterator(normaliter);
                    normaliter.Get(index, norm);
                    pgeodata->UnlockPackedVertexData();
                    bFound = true;
                }
            }
        }
        if (!bFound)
            norm = NiPoint3(0.0f, 0.0f, 1.0f);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BFE80 XB1.2.1 0x821F61D0 PC1.2 0x004BFD60 PC1.1 0x004B7AB0 PC1.0 0x004B7C10 XB1.0 ?.
void TESObjectLAND::AttemptFreeLandTextures()
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    BSShaderManager::GetAccumulator()->ClearRenderPasses();
#endif
    for (SInt32 iblock = 0; iblock < 4; ++iblock)
    {
        TESLandTexture* pBase = GetDefaultTexture(iblock);
        if (pBase)
            pBase->RemoveFromTesTextures();
        for (SInt32 itex = 0; itex < 8; ++itex)
        {
            TESLandTexture* pTexture = GetTexture(iblock, itex);
            if (pTexture)
                pTexture->RemoveFromTesTextures();
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004C0190 XB1.2.1 0x821F95D8 PC1.2 0x004C0170 PC1.1 0x004B84D0 PC1.0 0x004B8630 XB1.0 ?.
TESLandTexture* TESObjectLAND::GetMainTexture(UInt8 acBlock, UInt16 asVertIndex)
{
    TESLandTexture* prettex = 0;
    if (acBlock < 4 && asVertIndex < 0x121)
    {
        float fBest = -FLT_MAX;
        float fSum = 0.0f;
        UInt32 uiBest = 0;
        for (UInt32 uiLayer = 0; uiLayer < 8; ++uiLayer)
        {
            float fOpacity = GetTexturePercent(acBlock, asVertIndex, uiLayer);
            if (fOpacity > fBest)
            {
                fBest = fOpacity;
                uiBest = uiLayer;
            }
            fSum += fOpacity;
        }
        float fRemaining = 1.0f - fSum;
        if (fBest > fRemaining)
            prettex = GetTexture(acBlock, uiBest);
        else
            prettex = GetDefaultTexture(acBlock);
    }
    return prettex;
}

// Finds the lowest and highest vertex heights of one quad.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004C4630 XB1.2.1 ? PC1.2 0x004C4640 PC1.1 0x004BACF0 PC1.0 0x004BAE70 XB1.0 ?.
NiPoint2 TESObjectLAND::GetMinMaxBlockHeight(SInt32 iblock)
{
    NiPoint2 kRange;
    kRange.x = FLT_MAX;
    kRange.y = -FLT_MAX;
    if (iblock < 16)
    {
        for (SInt32 i = 0; i < 0x121; i++)
        {
            NiPoint3 pt;
            GetVertex(iblock, i, pt);
            float fZ = pt.z;
            if (fZ < kRange.x)
                kRange.x = fZ;
            if (fZ > kRange.y)
                kRange.y = fZ;
        }
    }
    return kRange;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004C1030 XB1.2.1 0x821FB9A0 PC1.2 0x004C1010 PC1.1 0x004B9B20 PC1.0 0x004B9C80 XB1.0 ?.
TESGrassAreaParam** TESObjectLAND::GetGrassParameters(SInt32 aiBlock, SInt32 aiVert)
{
    if (!pLoadedData || aiBlock >= 4 || aiVert + 18 >= 0x121 || aiVert - 18 < 0)
        return 0;
    TESGrassAreaParam** pparam;
    return this->pLoadedData->pmGrassMap[aiBlock].GetAt(aiVert, pparam) ? pparam : 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline TESLandTexture* TESObjectLAND::GetDefaultTexture(UInt8 acBlock)
{
    TESLandTexture* pTexture = 0;
    if (acBlock < 4 && pLoadedData)
        pTexture = this->pLoadedData->pDefQuadTexture[acBlock];
    return pTexture;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline TESLandTexture* TESObjectLAND::GetTexture(UInt8 acBlock, UInt16 asTexIndex)
{
    TESLandTexture* pTexture = 0;
    if (acBlock < 4 && asTexIndex < 8 && pLoadedData)
    {
        if (this->pLoadedData->pQuadTextureArray[acBlock])
        {
            TESLandTexture*** ppLayers = &pLoadedData->pQuadTextureArray[acBlock];
            pTexture = (*ppLayers)[asTexIndex];
        }
    }
    return pTexture;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004C3C90 XB1.2.1 0x821FD090 PC1.2 0x004C3CA0 PC1.1 0x004BA290 PC1.0 0x004BA400 XB1.0 ?.
void TESObjectLAND::CalculateEdgeNormal(SInt32 iblock, SInt32 vertidx, NiPoint3& normal, LANDS8* pL8)
{
    NiPoint3 scaledvert;
    if (pLoadedData->ppNormalsSet[iblock][vertidx])
        return;
    if (!pL8)
        return;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    float fOffsetX = (float)(GetWorldCellX() + 2048.0f);
    float fOffsetY = (float)(GetWorldCellY() + 2048.0f);
#else
    float fOffsetX = (float)(GetWorldCellX() + 2048.0);
    float fOffsetY = (float)(GetWorldCellY() + 2048.0);
#endif
    const NiPoint3* pVertex = &this->pLoadedData->ppVertices[iblock][vertidx];
    scaledvert.x = pVertex->x + fOffsetX;
    scaledvert.y = pVertex->y + fOffsetY;
    scaledvert.z = (float)(pVertex->z + 0.0);
    NiPoint3 tempnormal = *(const NiPoint3*)&pLoadedData->ppNormals[iblock][vertidx];
    NiPoint3 retnormal;
    float divisor = 1.0f;
    bool celldown = false;
    bool cellup = false;
    bool blockdown = false;
    bool blockup = false;
    bool cellleft = false;
    bool cellright = false;
    TESObjectLAND* pland = 0;
    if (iblock < 2)
    {
        if (vertidx < 17)
        {
            blockdown = true;
            pland = pL8->pSLand;
            {
                NiPoint3 pfacenorm;
                if (!pland || !pland->GetLandNormal(scaledvert, retnormal, pfacenorm))
                    retnormal = NiPoint3(0.0f, 0.0f, 1.0f);
            }
            if (pland && pland->IsNormalSet(scaledvert))
            {
                normal = retnormal;
                pLoadedData->ppNormalsSet[iblock][vertidx] = 1;
                return;
            }
            tempnormal += retnormal;
            divisor = 2.0f;
        }
    }
    else if (vertidx >= 0x110)
    {
        blockup = true;
        pland = pL8->pNLand;
        {
            NiPoint3 pfacenorm;
            if (!pland || !pland->GetLandNormal(scaledvert, retnormal, pfacenorm))
                retnormal = NiPoint3(0.0f, 0.0f, 1.0f);
        }
        if (pland && pland->IsNormalSet(scaledvert))
        {
            normal = retnormal;
            pLoadedData->ppNormalsSet[iblock][vertidx] = 1;
            return;
        }
        tempnormal += retnormal;
        divisor = 2.0f;
    }
    if (iblock % 2 == 0 && vertidx % 17 == 0)
    {
        cellleft = true;
        pland = pL8->pWLand;
        {
            NiPoint3 pfacenorm;
            if (!pland || !pland->GetLandNormal(scaledvert, retnormal, pfacenorm))
                retnormal = NiPoint3(0.0f, 0.0f, 1.0f);
        }
        if (pland && pland->IsNormalSet(scaledvert))
        {
            normal = retnormal;
            pLoadedData->ppNormalsSet[iblock][vertidx] = 1;
            return;
        }
        tempnormal += retnormal;
        divisor = divisor + 1.0f;
        if (blockdown)
            pland = pL8->pSWLand;
        else
            pland = pL8->pNWLand;
    }
    else if ((iblock + 1) % 2 == 0 && (vertidx + 1) % 17 == 0)
    {
        cellright = true;
        pland = pL8->pELand;
        {
            NiPoint3 pfacenorm;
            if (!pland || !pland->GetLandNormal(scaledvert, retnormal, pfacenorm))
                retnormal = NiPoint3(0.0f, 0.0f, 1.0f);
        }
        if (pland && pland->IsNormalSet(scaledvert))
        {
            normal = retnormal;
            pLoadedData->ppNormalsSet[iblock][vertidx] = 1;
            return;
        }
        tempnormal += retnormal;
        divisor = divisor + 1.0f;
        if (blockdown)
            pland = pL8->pSELand;
        else
            pland = pL8->pNELand;
    }
    if ((cellleft || cellright) && (blockdown || blockup))
    {
        {
            NiPoint3 pfacenorm;
            if (!pland || !pland->GetLandNormal(scaledvert, retnormal, pfacenorm))
                retnormal = NiPoint3(0.0f, 0.0f, 1.0f);
        }
        if (pland && pland->IsNormalSet(scaledvert))
        {
            normal = retnormal;
            pLoadedData->ppNormalsSet[iblock][vertidx] = 1;
            return;
        }
        tempnormal += retnormal;
        divisor = divisor + 1.0f;
    }
    if (vertidx < 17 && !blockdown)
    {
        celldown = true;
        retnormal = *(const NiPoint3*)&pLoadedData->ppNormals[iblock - 2][vertidx + 0x110];
        if (pLoadedData->ppNormalsSet[iblock - 2][vertidx + 0x110])
        {
            normal = retnormal;
            pLoadedData->ppNormalsSet[iblock][vertidx] = 1;
            return;
        }
        tempnormal += retnormal;
        divisor = divisor + 1.0f;
    }
    if (vertidx >= 0x110 && !blockup)
    {
        cellup = true;
        retnormal = *(const NiPoint3*)&pLoadedData->ppNormals[iblock + 2][vertidx - 0x110];
        if (pLoadedData->ppNormalsSet[iblock + 2][vertidx - 0x110])
        {
            normal = retnormal;
            pLoadedData->ppNormalsSet[iblock][vertidx] = 1;
            return;
        }
        tempnormal += retnormal;
        divisor = divisor + 1.0f;
    }
    if (vertidx % 17 == 0 && !cellleft)
    {
        retnormal = *(const NiPoint3*)&pLoadedData->ppNormals[iblock - 1][vertidx + 16];
        if (pLoadedData->ppNormalsSet[iblock - 1][vertidx + 16])
        {
            normal = retnormal;
            pLoadedData->ppNormalsSet[iblock][vertidx] = 1;
            return;
        }
        tempnormal += retnormal;
        divisor = divisor + 1.0f;
        if (celldown)
        {
            retnormal = *(const NiPoint3*)&pLoadedData->ppNormals[iblock - 3][0x120];
            if (pLoadedData->ppNormalsSet[iblock - 3][0x120])
            {
                normal = retnormal;
                pLoadedData->ppNormalsSet[iblock][vertidx] = 1;
                return;
            }
            tempnormal += retnormal;
            divisor = divisor + 1.0f;
        }
        else if (cellup)
        {
            retnormal = *(const NiPoint3*)&pLoadedData->ppNormals[iblock + 1][16];
            if (pLoadedData->ppNormalsSet[iblock + 1][16])
            {
                normal = retnormal;
                pLoadedData->ppNormalsSet[iblock][vertidx] = 1;
                return;
            }
            tempnormal += retnormal;
            divisor = divisor + 1.0f;
        }
    }
    if ((vertidx + 1) % 17 == 0 && !cellright)
    {
        retnormal = *(const NiPoint3*)&pLoadedData->ppNormals[iblock + 1][vertidx - 16];
        if (pLoadedData->ppNormalsSet[iblock + 1][vertidx - 16])
        {
            normal = retnormal;
            pLoadedData->ppNormalsSet[iblock][vertidx] = 1;
            return;
        }
        tempnormal += retnormal;
        divisor = divisor + 1.0f;
        if (celldown)
        {
            retnormal = *(const NiPoint3*)&pLoadedData->ppNormals[iblock - 1][0x110];
            if (pLoadedData->ppNormalsSet[iblock - 1][0x110])
            {
                normal = retnormal;
                pLoadedData->ppNormalsSet[iblock][vertidx] = 1;
                return;
            }
            tempnormal += retnormal;
            divisor = divisor + 1.0f;
        }
        else if (cellup)
        {
            retnormal = *(const NiPoint3*)&pLoadedData->ppNormals[iblock + 3][0];
            if (pLoadedData->ppNormalsSet[iblock + 3][0])
            {
                normal = retnormal;
                pLoadedData->ppNormalsSet[iblock][vertidx] = 1;
                return;
            }
            tempnormal += retnormal;
            divisor = divisor + 1.0f;
        }
    }
    normal = tempnormal * (1.0f / divisor);
    pLoadedData->ppNormalsSet[iblock][vertidx] = 1;
}

// Type location src: inferred.
struct HeightRange
{
    float fMin;  // Name src: inferred
    float fMax;  // Name src: inferred
};

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004C0530 XB1.2.1 0x821FA858 PC1.2 0x004C0510 PC1.1 0x004B6EB0 PC1.0 0x004B7000 XB1.0 ?.
NiPoint3 TESObjectLAND::GetVertexLocation(UInt8 acBlock, UInt16 asVertIndex, SInt32* apCellX, SInt32* apCellY)
{
    NiPoint3 resultLocation;
    resultLocation.x = 4096.0f;
    resultLocation.y = 4096.0f;
    SInt32 iGridX;
    if (apCellX)
        iGridX = *apCellX;
    else
        iGridX = GetCellX();
    resultLocation.x = iGridX * resultLocation.x;
    SInt32 iGridY;
    if (apCellY)
        iGridY = *apCellY;
    else
        iGridY = GetCellY();
    SInt32 iRow = asVertIndex / 17;
    SInt32 iColumn = asVertIndex % 17;
    float fX = resultLocation.x + (SInt32)((acBlock & 1) << 11);
    fX = fX + (SInt32)(iColumn << 7);
    resultLocation.x = fX;
    float fY = iGridY * resultLocation.y;
    fY = fY + (SInt32)((acBlock & 2) << 10);
    fY = fY + (SInt32)(iRow << 7);
    resultLocation.y = fY;
    resultLocation.z = 0.0f;
    return resultLocation;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004C1080 XB1.2.1 ? PC1.2 0x004C1060 PC1.1 0x004B6FE0 PC1.0 0x004B7130 XB1.0 ?.
bool TESObjectLAND::VertexInRect(tagRECT* apRect, const NiPoint3& aPoint)
{
    if (apRect)
    {
        SInt32 iCellY = GetCellY();
        SInt32 iCellX = GetCellX();
        NiPoint3 point;
        point.x = (float)(iCellX << 12) + 2048.0f;
        point.y = (float)(2048.0f + (iCellY << 12));
        point.x = aPoint.x + point.x;
        point.y = aPoint.y + point.y;
        if (point.x > apRect->right || point.y > apRect->top || point.x < apRect->left || point.y < apRect->bottom)
            return false;
    }
    return true;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004C80F0 XB1.2.1 0x821FC7C0 PC1.2 0x004C8100 PC1.1 0x004BEF40 PC1.0 0x004BF140 XB1.0 ?.
void TESObjectLAND::SetLandNormals(LANDS8* pL8, tagRECT* apCalcRect)
{
    if (!IsLoaded())
        return;
    LANDS8 tempL8;
    if (!pL8)
    {
        pL8 = &tempL8;
        FillLands8(&tempL8, false, 0);
    }
    for (SInt32 iQuad = 0; iQuad < 4; iQuad++)
    {
        SInt32 iVertex = 0;
        do
        {
            if (iVertex < 17 || iVertex > 272 || iVertex % 17 == 0 || (iVertex + 1) % 17 == 0)
            {
                if (!apCalcRect || VertexInRect(apCalcRect, ((NiPoint3*)pLoadedData->ppVertices[iQuad])[iVertex]))
                    CalculateEdgeNormal(iQuad, iVertex, ((NiPoint3*)this->pLoadedData->ppNormals[iQuad])[iVertex], pL8);
            }
        } while (++iVertex < 289);
    }
    if (pL8->pNELand && pL8->pNLand && pL8->pNWLand && pL8->pSELand
        && pL8->pSLand && pL8->pSWLand && pL8->pELand && pL8->pWLand)
        Data.iFlags |= 0x10;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004C46B0 XB1.2.1 0x821FDCF8 PC1.2 0x004C46C0 PC1.1 0x004BAD80 PC1.0 0x004BAF00 XB1.0 ?.
NiPoint2 TESObjectLAND::GetMinMaxLandHeight()
{
    if (!pLoadedData)
    {
        return NiPoint2(FLT_MAX, -FLT_MAX);
    }
    if (this->pLoadedData->HeightExtents.x == FLT_MAX || this->pLoadedData->HeightExtents.y == -FLT_MAX)
    {
        if (Data.iFlags & 1)
        {
            for (SInt32 i = 0; i < 4; i++)
            {
                NiPoint2 blockVal = GetMinMaxBlockHeight(i);
                if (blockVal.x < pLoadedData->HeightExtents.x)
                    pLoadedData->HeightExtents.x = blockVal.x;
                if (blockVal.y > pLoadedData->HeightExtents.y)
                    pLoadedData->HeightExtents.y = blockVal.y;
            }
        }
        else
        {
            HeightRange kDefault;
            kDefault.fMin = -2048.0f;
            kDefault.fMax = -2048.0f;
            *(HeightRange*)&pLoadedData->HeightExtents.x = kDefault;
        }
    }
    return *(NiPoint2*)&pLoadedData->HeightExtents.x;
}

// Default strip indices of a land quad.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004BFF00 XB1.2.1 0x821F6298 PC1.2 0x004BFDE0 PC1.1 0x004B6160 PC1.0 0x004B6280 XB1.0 ?.
NiTriStrips* TESObjectLAND::MakeLandTriStrips(UInt8 aiBlock)
{
    NiTriStrips* ptrigeom = 0;
    BS_ASSERT_LINE(pLoadedData, "C:\\Projects\\tes4\\TES Shared\\TESLand.cpp", 1678);
    if (aiBlock < 4 && pLoadedData)
    {
        // 1.0/1.1 array-new the texture coords (operator new + vector ctor).
        NiPoint2* ptextures = new NiPoint2[0x121];
        memcpy(ptextures, pDefTextureBLOCK, 0x908);
        UInt16* pstriplength = (UInt16*)FormHeap_Allocate(2);
        UInt16* ptriplist = (UInt16*)FormHeap_Allocate(0x7FA);
        pstriplength[0] = 0x3FD;
        memcpy(ptriplist, TESObjectLAND::pTriStripListBLOCK, 0x7FA);
        ptrigeom = new NiTriStrips(0x121, this->pLoadedData->ppVertices[aiBlock], this->pLoadedData->ppNormals[aiBlock],
            ((NiColorA**)pLoadedData->ppColorsA)[aiBlock], ptextures, 1, NiGeometryData::NBT_METHOD_NONE, pstriplength[0] - 2, 1, pstriplength, ptriplist);
        UInt32 uiBlock = aiBlock;
        NiPoint3 blockcenter = GetWorldOffsetForBlock(uiBlock);
        ptrigeom->SetTranslate(blockcenter);
        char message[260];
        sprintf(message, "Block (%i, %i)", (SInt32)uiBlock % 4, uiBlock >> 2);
        ptrigeom->SetName(message);
    }
    return ptrigeom;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004C2230 XB1.2.1 0x821F7C10 PC1.2 0x004C2240 PC1.1 0x004BC570 PC1.0 0x004BC740 XB1.0 ?.
bool TESObjectLAND::ReadMoppCodeFromBuffer(char* apBuffer, UInt32 aiBufferSize, hkMoppCode** apOutCode)
{
    bool bResult = false;
    if (apBuffer && aiBufferSize && apOutCode)
    {
        hkMoppCode* pCode = new hkMoppCode();
        *apOutCode = pCode;
        if (aiBufferSize > sizeof(hkMoppCode::CodeInfo))
        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            memcpy(&pCode->m_info, apBuffer, sizeof(hkMoppCode::CodeInfo));
            UInt32 isizeleft = aiBufferSize - sizeof(hkMoppCode::CodeInfo);
            UInt8* pBytes = (UInt8*)apBuffer + sizeof(hkMoppCode::CodeInfo);
            if (isizeleft > 0)
#else
            SInt32 isizeleft = aiBufferSize - sizeof(hkMoppCode::CodeInfo);
            memcpy(&pCode->m_info, apBuffer, sizeof(hkMoppCode::CodeInfo));
            UInt8* pBytes = (UInt8*)apBuffer + sizeof(hkMoppCode::CodeInfo);
            if (isizeleft)
#endif
            {
                pCode->m_data.setSize(isizeleft);
                memcpy(pCode->m_data.begin(), pBytes, isizeleft);
                bResult = true;
            }
        }
        if (!bResult)
        {
            if (pCode)
                delete pCode;
            *apOutCode = 0;
        }
    }
    return bResult;
}

// INIT PC1.2.1 0x009E2AB0 XB1.2.1 ? PC1.2 0x009E27D0 PC1.1 0x009AD020 PC1.0 0x009A2100 XB1.0 ?.
// DEST PC1.2.1 0x00A1B810 XB1.2.1 ? PC1.2 0x00A1B530 PC1.1 0x009F1CE0 PC1.0 0x009E0660 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35BEC XB1.2.1 ? PC1.2 0x00B35BEC PC1.1 0x00AF329C PC1.0 0x00ADB0EC XB1.0 ?. Name src: OR PDB
NiPointer<NiTexturingProperty> TESObjectLAND::spDefTexProp;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004C1840 XB1.2.1 0x821F37D8 PC1.2 0x004C1850 PC1.1 0x004BB2D0 PC1.0 0x004BB450 XB1.0 ?.
void TESObjectLAND::InitializeStatics()
{
    TESObjectLAND::pDefText = new TESLandTexture;
    TESObjectLAND::pDefText->SetTextureName("Default.DDS");
    TESObjectLAND::pDefText->AddToTesTextures();
    NiTexturingProperty::Map* pdefmap = new NiTexturingProperty::Map(TESObjectLAND::pDefText->GetImage(), 0, 3, 5, 0);
    TESObjectLAND::spDefTexProp = new NiTexturingProperty;
    ((NiTexturingProperty*)(NiRefObject*)TESObjectLAND::spDefTexProp)->SetApplyMode(NiTexturingProperty::APPLY_MODULATE);
    ((NiTexturingProperty*)(NiRefObject*)TESObjectLAND::spDefTexProp)->SetBaseMap(pdefmap);
    UInt16* pIndex = (UInt16*)operator new(0xC00);
    TESObjectLAND::pDefTriListBLOCK = pIndex;
    UInt32 k = 0;
    for (SInt32 i = 0; i < 16; i++)
    {
        for (SInt32 j = 0; j < 16; j++)
        {
            UInt16 uj = (UInt16)j;
            if ((j % 2) ^ (i % 2))
            {
                ((UInt16*)TESObjectLAND::pDefTriListBLOCK)[k++] = uj + i * 17 + 0x11;
                ((UInt16*)TESObjectLAND::pDefTriListBLOCK)[k++] = uj + i * 17;
                ((UInt16*)TESObjectLAND::pDefTriListBLOCK)[k++] = uj + i * 17 + 1;
                ((UInt16*)TESObjectLAND::pDefTriListBLOCK)[k++] = uj + i * 17 + 1;
                ((UInt16*)TESObjectLAND::pDefTriListBLOCK)[k++] = uj + i * 17 + 0x12;
                ((UInt16*)TESObjectLAND::pDefTriListBLOCK)[k++] = uj + i * 17 + 0x11;
            }
            else
            {
                ((UInt16*)TESObjectLAND::pDefTriListBLOCK)[k++] = uj + i * 17 + 0x12;
                ((UInt16*)TESObjectLAND::pDefTriListBLOCK)[k++] = uj + i * 17 + 0x11;
                ((UInt16*)TESObjectLAND::pDefTriListBLOCK)[k++] = uj + i * 17;
                ((UInt16*)TESObjectLAND::pDefTriListBLOCK)[k++] = uj + i * 17;
                ((UInt16*)TESObjectLAND::pDefTriListBLOCK)[k++] = uj + i * 17 + 1;
                ((UInt16*)TESObjectLAND::pDefTriListBLOCK)[k++] = uj + i * 17 + 0x12;
            }
        }
    }
    float fTiling = fLandTextureTilingMult.uValue.f;
    if (fLandTextureTilingMult.uValue.f == 0.0f)
    {
        Warning("INI setting fLandTextureTilingMult cannot be 0.");
        fTiling = 16.0f;
    }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    float fScale = (float)(4.0f / fTiling);
#else
    float fScale = (float)(4.0 / fTiling);
#endif
    TESObjectLAND::pDefColorBLOCK = new NiColorA[0x121];
    TESObjectLAND::pDefNormalBLOCK = new NiPoint3[0x121];
    TESObjectLAND::pDefNormalSetBLOCK = (bool*)operator new(0x121 * sizeof(bool));
    TESObjectLAND::pDefTextureBLOCK = new NiPoint2[0x121];
    NiColorA kColor;
    kColor.r = 1.0f;
    kColor.g = 1.0f;
    kColor.b = 1.0f;
    kColor.a = 0.0f;
    NiPoint3 kNormal;
    kNormal.x = 0.0f;
    kNormal.y = 0.0f;
    kNormal.z = 1.0f;
    UInt32 n = 0;
    for (SInt32 y = 0; y < 17; y++)
    {
        for (SInt32 x = 0; x < 17; x++, n++)
        {
            TESObjectLAND::pDefColorBLOCK[n] = kColor;
            TESObjectLAND::pDefNormalBLOCK[n] = kNormal;
            TESObjectLAND::pDefNormalSetBLOCK[n] = true;
            TESObjectLAND::pDefTextureBLOCK[n] = NiPoint2(x / fScale, y / fScale);
        }
    }
    for (SInt32 c = 0; 4 > c; c++)
    {
        TESObjectLAND::pXOffsetBLOCK[c] = (float)((c % 2 << 11) - 0x800);
        TESObjectLAND::pYOffsetBLOCK[c] = (float)((c / 2 << 11) - 0x800);
    }
    float fZ = -2048.0f;
    for (SInt32 q = 0; q < 4; q++)
    {
        TESObjectLAND::ppDefVertexBLOCK[q] = new NiPoint3[0x121];
        UInt32 m = 0;
        for (SInt32 y = 0; y < 0x880; y += 0x80)
        {
            float fY = (float)y;
            for (SInt32 x = 0; x < 0x880; x += 0x80)
            {
                TESObjectLAND::ppDefVertexBLOCK[q][m++] = NiPoint3(x + TESObjectLAND::pXOffsetBLOCK[q], TESObjectLAND::pYOffsetBLOCK[q] + fY, fZ);
            }
        }
    }
    TESObjectLAND::pDefText->AddToTesTextures();
    TESObjectLAND::bStaticsDefined = true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004C6280 XB1.2.1 0x821F5D28 PC1.2 0x004C6290 PC1.1 0x004BD110 PC1.0 0x004BD2F0 XB1.0 ?.
bool TESObjectLAND::UnLoadVertices()
{
    Data.iFlags &= ~8;
    Detach3D();
    if (pLoadedData)
    {
        TESGrassAreaParam** pgrassParam = 0;
        for (SInt32 i = 0; i < 4; i++)
        {
            if (this->pLoadedData->ppPercentArrays[i])
            {
                delete pLoadedData->ppPercentArrays[i][0];
                delete pLoadedData->ppPercentArrays[i];
                pLoadedData->ppPercentArrays[i] = 0;
            }
            if (pLoadedData->pQuadTextureArray[i])
            {
                delete pLoadedData->pQuadTextureArray[i];
                pLoadedData->pQuadTextureArray[i] = 0;
            }
            if (pLoadedData->ppVertices)
            {
                delete pLoadedData->ppVertices[i];
                pLoadedData->ppVertices[i] = 0;
            }
            if (pLoadedData->ppNormals)
            {
                delete pLoadedData->ppNormals[i];
                pLoadedData->ppNormals[i] = 0;
            }
            if (pLoadedData->ppColorsA)
            {
                delete pLoadedData->ppColorsA[i];
                pLoadedData->ppColorsA[i] = 0;
            }
            if (pLoadedData->ppNormalsSet)
            {
                delete pLoadedData->ppNormalsSet[i];
                pLoadedData->ppNormalsSet[i] = 0;
            }
            if (pLoadedData->pmGrassMap[i].GetCount() > 0)
            {
                NiTMapIterator kiter = pLoadedData->pmGrassMap[i].GetFirstPos();
                while (kiter)
                {
                    UInt32 ikey;
                    pLoadedData->pmGrassMap[i].GetNext(kiter, ikey, pgrassParam);
                    if (pgrassParam)
                    {
                        for (SInt32 j = 0; j < 16; j++)
                        {
                            if (pgrassParam[j])
                            {
                                *(UInt32*)pgrassParam[j] = 0;
                                delete pgrassParam[j];
                            }
                        }
                        delete pgrassParam;
                    }
                }
            }
            pLoadedData->pmGrassMap[i].RemoveAll();
        }
        delete pLoadedData->ppNormalsSet;
        delete pLoadedData->ppVertices;
        delete pLoadedData->ppColorsA;
        delete pLoadedData->ppNormals;
        hkMoppCode* pBlock = pLoadedData->pMoppCode;
        if (pBlock)
        {
            pBlock->removeReference();
            pLoadedData->pMoppCode = 0;
        }
    }
    delete pLoadedData;
    pLoadedData = 0;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004C5640 XB1.2.1 0x821F6430 PC1.2 0x004C5650 PC1.1 0x004BB8C0 PC1.0 0x004BBA40 XB1.0 ?.
void TESObjectLAND::Attach3D()
{
    TESObjectCELL* pCell = (TESObjectCELL*)pParentCell;
    if (!pCell || !pCell->Get3D())
    {
        BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESLand.cpp", 1715);
        return;
    }
    NiNode** ppQuads = pLoadedData->ppMesh;
    if (!ppQuads)
    {
        this->pLoadedData->ppMesh = (NiNode**)FormHeap_Allocate(4 * sizeof(NiNode*));
        bool pbculled[4];
        *(UInt32*)pbculled = 0;
        NiTriStrips* pquadstrips[4];
        memset(pquadstrips, 0, sizeof(pquadstrips));
        for (SInt32 iblock = 0; iblock < 4; iblock++)
        {
            NiNode* pQuad = 0;
            if (pParentCell && (SInt32)iblock < 4)
                pQuad = (NiNode*)((TESObjectCELL*)pParentCell)->QuadNodeChild(iblock, TESObjectCELL::QNC_LAND);
            (pLoadedData->ppMesh)[iblock] = pQuad;
            BS_ASSERT_LINE((pLoadedData->ppMesh)[iblock], "C:\\Projects\\tes4\\TES Shared\\TESLand.cpp", 1733);
            if (!(pLoadedData->ppMesh)[iblock])
                continue;
            pbculled[iblock] = (pLoadedData->ppMesh)[iblock]->GetAppCulled();
            (pLoadedData->ppMesh)[iblock]->SetAppCulled(true);
            (pLoadedData->ppMesh)[iblock]->AttachProperty((NiProperty*)(NiRefObject*)TESObjectLAND::spDefTexProp);
            NiTriStrips* ptrigeom = MakeLandTriStrips(iblock);
            pquadstrips[iblock] = ptrigeom;
            (pLoadedData->ppMesh)[iblock]->SetAt(0, (NiAVObject*)ptrigeom);
            NiGeometryData* pgeodata = ((NiGeometry*)ptrigeom)->GetModelData();
            pgeodata->GetBound().ComputeFromData(pgeodata->GetVertexCount(), pgeodata->GetVertices());
            ((NiGeometry*)ptrigeom)->GetModelData()->MarkAsChanged(0xF);
        }
        CellMopp* pcm = GetParentCell()->GetCellMopp();
        pcm->Kill();
        pcm->Create(pquadstrips, 4);
        CalculateGrasParams();
        MergeSameFileTextures();
        InitLandscape();
        for (SInt32 iblock = 0; iblock < 4; iblock++)
        {
            NiGeometry* pGeometry = (NiGeometry*)pquadstrips[iblock];
            if (pGeometry)
            {
                NiGeometryData* pgeodata = pGeometry->GetModelData();
                pgeodata->SetConsistency(NiGeometryData::STATIC);
                pgeodata->SetCompressFlags(0x1F);
                pgeodata->SetKeepFlags(0x17);
                ShadowLightShader* pShader = (ShadowLightShader*)((NiGeometry*)pquadstrips[iblock])->GetShader();
#if OBLIVION_VERSION < OBLIVION_1_1_425
                if (pShader && (pShader->GetShaderType() < 1 || pShader->GetShaderType() > 5) || !pShader)
                    BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESLand.cpp", 1805);
                else
#else
                if (pShader && pShader->GetShaderType() >= 1 && pShader->GetShaderType() <= 5)
#endif
                {
                    NiRenderer* pRenderer = NiRenderer::GetRenderer();
                    pRenderer->PrecacheGeometry((NiGeometry*)pquadstrips[iblock], 0, 0, (NiD3DShaderDeclaration*)(NiRefObject*)pShader->spSplatTexturingShaderDecl);
                    ((NiDX9Renderer*)pRenderer)->PerformPrecache();
                }
#if OBLIVION_VERSION >= OBLIVION_1_1_425
                else
                    BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESLand.cpp", 1805);
#endif
            }
            if ((pLoadedData->ppMesh)[iblock])
            {
                (pLoadedData->ppMesh)[iblock]->SetAppCulled(pbculled[iblock]);
                (pLoadedData->ppMesh)[iblock]->Update(0.0f, false);
                (pLoadedData->ppMesh)[iblock]->UpdateEffects();
                (pLoadedData->ppMesh)[iblock]->UpdateProperties();
            }
        }
    }
    if (pLoadedData->ppMesh && (Data.iFlags & 0x400) && pParentCell)
    {
        TESObjectCELL* pParent = (TESObjectCELL*)pParentCell;
        if (!pParent->HasReferences() || pParent->GetHideLand())
        {
            for (SInt32 iblock = 0; iblock < 4; iblock++)
                pLoadedData->ppMesh[iblock]->SetAppCulled(true);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004C64E0 XB1.2.1 0x821F7FA8 PC1.2 0x004C64F0 PC1.1 0x004BD370 PC1.0 0x004BD550 XB1.0 ?.
bool TESObjectLAND::CreateLandscape()
{
    if (pLoadedData && pLoadedData->ppVertices)
        return false;
    this->pLoadedData = new TESObjectLAND::LoadedLandData;
    pLoadedData->iCellX = ((TESObjectCELL*)pParentCell)->GetDataX();
    pLoadedData->iCellY = ((TESObjectCELL*)pParentCell)->GetDataY();
    pLoadedData->ppVertices = (NiPoint3**)FormHeap_Allocate(4 * sizeof(NiPoint3*));
    pLoadedData->ppColorsA = (NiColorA**)FormHeap_Allocate(4 * sizeof(NiColorA*));
    pLoadedData->ppNormals = (NiPoint3**)FormHeap_Allocate(4 * sizeof(NiPoint3*));
    pLoadedData->ppNormalsSet = (bool**)FormHeap_Allocate(4 * sizeof(bool*));
    for (SInt32 i = 0; i < 4; i++)
    {
        pLoadedData->ppVertices[i] = (NiPoint3*)FormHeap_Allocate(0x121 * sizeof(NiPoint3));
        memcpy(pLoadedData->ppVertices[i], ppDefVertexBLOCK[i], 0x121 * sizeof(NiPoint3));
        pLoadedData->ppColorsA[i] = new NiColorA[0x121];
        memcpy(pLoadedData->ppColorsA[i], pDefColorBLOCK, 0x121 * sizeof(NiColorA));
        pLoadedData->ppNormals[i] = (NiPoint3*)FormHeap_Allocate(0x121 * sizeof(NiPoint3));
        memcpy(pLoadedData->ppNormals[i], pDefNormalBLOCK, 0x121 * sizeof(NiPoint3));
        pLoadedData->ppNormalsSet[i] = (bool*)FormHeap_Allocate(0x121 * sizeof(bool));
        memcpy(pLoadedData->ppNormalsSet[i], pDefNormalSetBLOCK, 0x121 * sizeof(bool));
        pLoadedData->ppPercentArrays[i] = (float**)FormHeap_Allocate(0x121 * sizeof(float*));
        float* ppercentArrays = (float*)FormHeap_Allocate(0x121 * 8 * sizeof(float));
        memset(ppercentArrays, 0, 0x121 * 8 * sizeof(float));
        for (SInt32 j = 0; j < 0x121; j++)
        {
            pLoadedData->ppPercentArrays[i][j] = ppercentArrays;
            ppercentArrays += 8;
        }
        pLoadedData->pQuadTextureArray[i] = (TESLandTexture**)FormHeap_Allocate(8 * sizeof(TESLandTexture*));
        memset(pLoadedData->pQuadTextureArray[i], 0, 8 * sizeof(TESLandTexture*));
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004C2300 XB1.2.1 0x821F82D0 PC1.2 0x004C2310 PC1.1 - PC1.0 - XB1.0 ?.
void TESObjectLAND::InitLandscapeLODTexturing()
{
    BSShaderPPLightingProperty* pLODProperty = 0;
    TESTerrainLODQuad* pQuad = 0;
    if (tes->GetWorldSpace() && tes->GetWorldSpace()->GetTerrainLODManager())
    {
        NiPoint3 kPos = NiPoint3::ZERO;
        kPos.x = (pLoadedData->iCellX + 0.5) * 4096.0;
        kPos.y = (pLoadedData->iCellY + 0.5) * 4096.0;
        TESTerrainLODQuadRoot* pHolder =
            tes->GetWorldSpace()->GetTerrainLODManager()->GetLODObjectContainingWorldPointFloor(kPos, false);
        if (pHolder)
        {
            pQuad = pHolder->pLODRoot;
            NiAVObject* pNode = (NiAVObject*)(NiRefObject*)pQuad->GetQuadMesh();
            if (pNode)
                pLODProperty = (BSShaderPPLightingProperty*)pNode->GetProperty(NiProperty::SHADE);
        }
    }
    for (SInt32 i = 0; i < 4; i++)
    {
        if (!pLoadedData || !pLoadedData->ppMesh)
            continue;
        if (!pLoadedData->ppMesh[i])
            continue;
        NiNode** ppNode = &pLoadedData->ppMesh[i];
        if (!((*ppNode)->m_kChildren.m_usSize > 0) || !(*ppNode)->m_kChildren.m_pBase[0])
            continue;
        NiNode* pQuadNode = *ppNode;
        BSShaderPPLightingProperty* pShader = (BSShaderPPLightingProperty*)(pQuadNode->m_kChildren.m_usSize <= 0 ? 0 : pQuadNode->m_kChildren.m_pBase[0].m_pObject)->GetProperty(NiProperty::SHADE);
        BOOL bValid = pShader && pShader->GetShaderPropertyType() >= 5 && pShader->GetShaderPropertyType() <= 10;
        pShader = bValid ? pShader : 0;
        if (!pShader)
            continue;
        if (!pLODProperty)
            continue;
        pShader->SetDiffuseTexture(9, pLODProperty->GetDiffuseTexture(0));
        pShader->SetNormalTexture(9, pLODProperty->GetNormalTexture(0));
        NiPoint2 kOffset = NiPoint2::ZERO;
        switch (i)
        {
        case 0: kOffset = NiPoint2(0.0f, 0.0f); break;
        case 1: kOffset = NiPoint2(0.5f, 0.0f); break;
        case 2: kOffset = NiPoint2(0.0f, 0.5f); break;
        case 3: kOffset = NiPoint2(0.5f, 0.5f); break;
        }
        NiPoint2 kUV;
        kUV.x = ((pLoadedData->iCellX - pQuad->fXoffset * 0.000244140625) + kOffset.x) * 0.03125;
        kUV.y = ((pLoadedData->iCellY - pQuad->fYoffset * 0.000244140625) + kOffset.y) * 0.03125;
        pShader->pHairTintColor = NiColorA(kUV.x, kUV.y, 0.0f, 0.0f);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004C0290 XB1.2.1 0x821F9998 PC1.2 0x004C0270 PC1.1 0x004B8780 PC1.0 0x004B88E0 XB1.0 ?.
void TESObjectLAND::AdjustTextureArrays()
{
    if (!pLoadedData)
        return;
    for (SInt32 iblock = 0; iblock < 4; iblock++)
    {
        for (UInt32 itex = 0; itex < 8; itex++)
        {
            TESLandTexture* pTexture = pLoadedData->pQuadTextureArray[iblock][itex];
            if (pTexture)
            {
                float fblockuse = GetTextureUsePercent(iblock, itex) / 289.0f;
                if (fblockuse < 0.001f)
                    pLoadedData->pQuadTextureArray[iblock][itex] = 0;
            }
        }
        UInt32 itexcount = 8;
        for (UInt32 itex = 0; itex < itexcount; itex++)
        {
            while (!pLoadedData->pQuadTextureArray[iblock][itex] && itex < itexcount)
            {
                RemoveTextureFromArrays(iblock, itex);
                itexcount--;
            }
        }
        UInt32 uiSize = itexcount * 4 + 4;
        float* ptotaluse = (float*)g_formHeap.AllocateMemory(uiSize, 1);
        memset(ptotaluse, 0, uiSize);
        for (SInt32 ivert = 0; ivert < 0x121; ivert++)
        {
            float fTotal = 0.0f;
            for (UInt32 itex = 0; itex < itexcount; itex++)
            {
                float fOpacity = GetTexturePercent(iblock, ivert, itex);
                ptotaluse[itex] += fOpacity;
                fTotal += fOpacity;
            }
            if (fTotal < 1.0f)
                ptotaluse[itexcount] += 1.0f - fTotal;
        }
        SInt32 inewdefault = -1;
        float fmax = ptotaluse[itexcount];
        for (UInt32 itex = 0; itex < itexcount; itex++)
        {
            if (ptotaluse[itex] > fmax)
            {
                fmax = ptotaluse[itex];
                inewdefault = itex;
            }
        }
        if (inewdefault != -1)
            SetNewDefaultTexture(iblock, inewdefault);
        g_formHeap.FreeIfNotNull(ptotaluse);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004C3030 XB1.2.1 0x821FA998 PC1.2 0x004C3040 PC1.1 0x004B8B20 PC1.0 0x004B8C80 XB1.0 ?.
bool TESObjectLAND::GetCoordData(COORD_DATA* cdata, const NiPoint3& coord, bool forcetovertex)
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    float xorig = (float)(GetCellX() * 4096.0f);
    float yorig = (float)(GetCellY() * 4096.0f);
#else
    float xorig = (float)(GetCellX() * 4096.0);
    float yorig = (float)(GetCellY() * 4096.0);
#endif
    if (!pLoadedData || (!pLoadedData->ppVertices && !pLoadedData->ppMesh))
        return false;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (coord.x < xorig || coord.x > (float)(xorig + 4096.0f))
#else
    if (coord.x < xorig || coord.x > (float)(xorig + 4096.0))
#endif
        return false;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (coord.y < yorig || coord.y > (float)(yorig + 4096.0f))
#else
    if (coord.y < yorig || coord.y > (float)(yorig + 4096.0))
#endif
        return false;
    cdata->Cellpoint.x = coord.x - xorig;
    cdata->Cellpoint.y = coord.y - yorig;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    cdata->Block.x = (SInt32)(cdata->Cellpoint.x * (1.0f / 2048.0f));
#else
    cdata->Block.x = (SInt32)(cdata->Cellpoint.x * (1.0 / 2048.0));
#endif
    SInt32 iRaw = (SInt32)cdata->Cellpoint.x;
    if (!(iRaw % 2048) && iRaw)
        cdata->Block.x--;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    cdata->Block.y = (SInt32)(cdata->Cellpoint.y * (1.0f / 2048.0f));
#else
    cdata->Block.y = (SInt32)(cdata->Cellpoint.y * (1.0 / 2048.0));
#endif
    iRaw = (SInt32)cdata->Cellpoint.y;
    if (!(iRaw % 2048) && iRaw)
        cdata->Block.y--;
    cdata->iBlock = cdata->Block.x + cdata->Block.y * 2;
    float blockxorig = xorig + (cdata->Block.x << 11);
    float blockyorig = yorig + (cdata->Block.y << 11);
    cdata->Blockpoint.x = coord.x - blockxorig;
    cdata->Blockpoint.y = coord.y - blockyorig;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    NiPoint3 kOffset(GetWorldCellX() + 2048.0f, GetWorldCellY() + 2048.0f, 0.0f);
    cdata->Tile.x = (SInt32)(cdata->Blockpoint.x * (1.0f / 128.0f));
#else
    NiPoint3 kOffset(GetWorldCellX() + 2048.0, GetWorldCellY() + 2048.0, 0.0f);
    cdata->Tile.x = (SInt32)(cdata->Blockpoint.x * (1.0 / 128.0));
#endif
    SInt32 iCellRawX = (SInt32)cdata->Blockpoint.x;
    if (!(iCellRawX % 128) && iCellRawX)
        cdata->Tile.x--;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    cdata->Tile.y = (SInt32)(cdata->Blockpoint.y * (1.0f / 128.0f));
#else
    cdata->Tile.y = (SInt32)(cdata->Blockpoint.y * (1.0 / 128.0));
#endif
    SInt32 iCellRawY = (SInt32)cdata->Blockpoint.y;
    if (!(iCellRawY % 128) && iCellRawY)
        cdata->Tile.y--;
    blockxorig = (cdata->Tile.x << 7) + blockxorig;
    cdata->Tilepoint.x = coord.x - blockxorig;
    blockyorig = (cdata->Tile.y << 7) + blockyorig;
    cdata->Tilepoint.y = coord.y - blockyorig;
    cdata->iShape = cdata->iBlock;
    SInt32 iVertex;
    if (!((cdata->Tile.x + cdata->Tile.y) % 2))
    {
        iVertex = cdata->Tile.y * 17 + cdata->Tile.x;
        cdata->iTrivertidx[1] = iVertex;
        cdata->iTrivertidx[2] = iVertex + 18;
        cdata->bTriright = 0;
        if (cdata->Tilepoint.x > cdata->Tilepoint.y)
        {
            iVertex += 1;
            cdata->bTriupper = 0;
        }
        else
        {
            iVertex += 17;
            cdata->bTriupper = 1;
        }
    }
    else
    {
        iVertex = cdata->Tile.y * 17 + cdata->Tile.x;
        cdata->iTrivertidx[1] = iVertex + 1;
        cdata->iTrivertidx[2] = iVertex + 17;
        cdata->bTriright = 1;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        if (cdata->Tilepoint.x + cdata->Tilepoint.y > 128.0f)
#else
        if (cdata->Tilepoint.x + cdata->Tilepoint.y > 128.0)
#endif
        {
            iVertex += 18;
            cdata->bTriupper = 1;
        }
        else
        {
            cdata->bTriupper = 0;
        }
    }
    cdata->iTrivertidx[0] = iVertex;
    if (!((SInt32)coord.x % 128) && !((SInt32)coord.y % 128))
    {
        float fIndex = (float)((iCellRawY / 128) * 17 + iCellRawX / 128);
        cdata->iVertidx = FastFloatToInt(fIndex);
    }
    else
    {
        float mindistance = 0.0f;
        NiPoint2 flatcoord(coord.x, coord.y);
        SInt32 nearest = 0;
        SInt32* pVertex = cdata->iTrivertidx;
        for (SInt32 i = 0; i < 3; i++, pVertex++)
        {
            NiPoint3 point;
            GetVertex(cdata->iBlock, *pVertex, point);
            NiPoint2 vector;
            vector = NiPoint2(point.x + kOffset.x, point.y + kOffset.y);
            float distance = (vector - flatcoord).Length();
            if (!i || distance < mindistance)
            {
                mindistance = distance;
                nearest = i;
            }
        }
        cdata->iVertidx = (&cdata->iTrivertidx[0])[nearest];
    }
    NiPoint3 point;
    GetVertex(cdata->iBlock, cdata->iVertidx, point);
    cdata->Vertcoord = point + kOffset;
    return forcetovertex ? GetCoordData(cdata, cdata->Vertcoord, false) : true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004C8210 XB1.2.1 0x821FC920 PC1.2 0x004C8220 PC1.1 0x004BF040 PC1.0 0x004BF240 XB1.0 ?.
bool TESObjectLAND::ForceGoodNormals()
{
    if (!IsLoaded() || GetLandRemapped())
        return false;
    LANDS8 L8;
    bool pbloaded[8];
    memset(pbloaded, 0, sizeof(pbloaded));
    FillLands8(&L8, 1, pbloaded);
    NiPoint3 pnearcurrnormals[8][4][0x121];
    TESObjectLAND** plandarray = (TESObjectLAND**)&L8;
    for (SInt32 i = 0; i < 8; i++)
    {
        if (plandarray[i])
        {
            for (SInt32 j = 0; j < 4; j++)
                memcpy(pnearcurrnormals[i][j], plandarray[i]->GetNormalArray()[j], 0x121 * sizeof(NiPoint3));
            plandarray[i]->InvalidateNormals(0);
        }
    }
    InvalidateNormals(0);
    SetLandNormals(&L8, 0);
    for (SInt32 j = 0; j < 4; j++)
    {
        SInt32 k = 0; do
        {
            ((NiPoint3*)&this->pLoadedData->ppNormals[j][k])->Unitize();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
            double fScale = 127.0;
#else
            // 1.0/1.1 quantize with a float scale (fmul dword)
            float fScale = 127.0f;
#endif
            char cY = (char)(pLoadedData->ppNormals[j][k].y * fScale);
            char cZ = (char)(pLoadedData->ppNormals[j][k].z * fScale);
            char cX = (char)(pLoadedData->ppNormals[j][k].x * fScale);
            pLoadedData->ppNormals[j][k].x = cX / fScale;
            pLoadedData->ppNormals[j][k].y = cY / fScale;
            pLoadedData->ppNormals[j][k].z = cZ / fScale;
            ((NiPoint3*)&pLoadedData->ppNormals[j][k])->Unitize();
        } while (++k < 0x121);
    }
    for (SInt32 i = 0; i < 8; i++)
    {
        if (plandarray[i])
        {
            for (SInt32 j = 0; j < 4; j++)
                memcpy(plandarray[i]->GetNormalArray()[j], pnearcurrnormals[i][j], 0x121 * sizeof(NiPoint3));
            if (pbloaded[i])
                plandarray[i]->UnLoadVertices();
        }
    }
    return true;
}

// Shows or hides the border of the land: the old border lines are detached from the cell, and when shown a
// line strip along the 128 edge vertices, just above the land, is attached in the two alternating border colors.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004C5BA0 XB1.2.1 0x821FE7D0 PC1.2 0x004C5BB0 PC1.1 0x004BBE00 PC1.0 0x004BBFD0 XB1.0 ?.
void TESObjectLAND::DrawLandBorder(bool bShow)
{
    if (!HasVertices())
        return;
    NiNode* pNode = ((TESObjectCELL*)pParentCell)->Get3D();
    if (!pNode)
        return;
    if (pLoadedData->spBorder)
    {
        pNode->DetachChild(this->pLoadedData->spBorder);
        pLoadedData->spBorder = 0;
    }
    if (!bShow)
        return;
    NiPoint3* lineverts = new NiPoint3[0x80];
    NiColorA* lineclr = new NiColorA[0x80];
    UInt8* lineflags = new UInt8[0x80];
    float fX = GetWorldCellX();
    float fY = GetWorldCellY();
    NiPoint3 worldshift;
    worldshift.x = fX;
    worldshift.y = fY;
    worldshift.z = 0.0f;
    for (SInt32 x = 0; x < 0x21; ++x)
    {
        for (SInt32 y = 0; y < 0x21; ++y)
        {
            if (x && y && x != 0x20 && y != 0x20)
                continue;
            SInt32 lineidx;
            if (!y)
                lineidx = x;
            else if (x == 0x20)
                lineidx = y + 0x20;
            else if (y == 0x20)
                lineidx = 0x60 - x;
            else if (!x)
                lineidx = 0x80 - y;
            if (lineidx % 2)
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                lineclr[lineidx] = NiColorA(iLandBorder1R.uValue.i / 255.0f, iLandBorder1G.uValue.i / 255.0f,
                    iLandBorder1B.uValue.i / 255.0f, 1.0);
#else
                lineclr[lineidx] = NiColorA(iLandBorder1R.uValue.i / 255.0, iLandBorder1G.uValue.i / 255.0,
                    iLandBorder1B.uValue.i / 255.0, 1.0);
#endif
            else
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                lineclr[lineidx] = NiColorA(iLandBorder2R.uValue.i / 255.0f, iLandBorder2G.uValue.i / 255.0f,
                    iLandBorder2B.uValue.i / 255.0f, 1.0);
#else
                lineclr[lineidx] = NiColorA(iLandBorder2R.uValue.i / 255.0, iLandBorder2G.uValue.i / 255.0,
                    iLandBorder2B.uValue.i / 255.0, 1.0);
#endif
            lineflags[lineidx] = 1;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            NiPoint3 tmppt = worldshift + NiPoint3(x * 128.0f, y * 128.0f, 0.0f);
#else
            NiPoint3 tmppt = worldshift + NiPoint3(x * 128.0, y * 128.0, 0.0f);
#endif
            float tmphgt;
            GetLandHeight(tmppt, tmphgt);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            tmppt.z = tmphgt + 5.0f;
#else
            tmppt.z = tmphgt + 5.0;
#endif
            lineverts[lineidx] = tmppt - worldshift;
        }
    }
    pLoadedData->spBorder = new NiLines(0x80, lineverts, lineclr, 0, 0, NiGeometryData::NBT_METHOD_NONE, lineflags);
    pLoadedData->spBorder->SetTranslate(worldshift);
    NiTexturingProperty* deftext = new NiTexturingProperty;
    deftext->SetBaseMap(0);
    deftext->SetDecalMap(0, 0);
    pLoadedData->spBorder->AttachProperty(deftext);
    NiVertexColorProperty* vertexColor = new NiVertexColorProperty;
    vertexColor->SetSourceMode(NiVertexColorProperty::SOURCE_EMISSIVE);
    vertexColor->SetLightingMode(NiVertexColorProperty::LIGHTING_E);
    pLoadedData->spBorder->AttachProperty(vertexColor);
    pNode->AttachChild(pLoadedData->spBorder, true);
    pLoadedData->spBorder->UpdateProperties();
    pLoadedData->spBorder->UpdateEffects();
    pLoadedData->spBorder->Update(0.0f, false);
}

// Loaded node of a quadrant of the land under the cell node.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiNode* TESObjectLAND::GetQuadLandNode(SInt32 aiBlock)
{
    TESObjectCELL* pCell = GetParentCell();
    if (pCell && aiBlock < 4)
    {
        NiNode* pNode = pCell->QuadNodeChild(aiBlock, TESObjectCELL::QNC_LAND);
        return pNode;
    }
    return 0;
}

// Texture of a land layer, kept as a temporary of the full expression.
#define TESObjectLAND_LayerTexture(TEXTURE) ((TEXTURE) ? (TEXTURE)->GetImage() : NiPointer<NiSourceTexture>())

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline UInt8 TESObjectLAND_LayerFlag(TESLandTexture* apTexture)
{
    return apTexture ? apTexture->GetSpecularExponent() : 0;
}

// Refreshes the loaded quadrants of the land: with abFull recomputes the bound of each quadrant geometry and
// gives its landscape shader the base and layer textures and their flags, then updates the quadrant nodes and
// the border lines; without landscape data the land is created and attached instead.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004C6730 XB1.2.1 0x821F9480 PC1.2 0x004C6740 PC1.1 0x004BD5B0 PC1.0 0x004BD790 XB1.0 ?.
void TESObjectLAND::UpdateMesh(bool updatescene, LANDS8* pL8)
{
    if (pLoadedData->ppMesh)
    {
        for (SInt32 i = 0; i < 4; i++)
        {
            NiAVObject* pobj = GetQuadLandNode(i);
            if (!pobj)
                continue;
            NiAVObject* pChild;
            if (updatescene && (pChild = ((NiNode*)pobj)->GetAt(0)) != 0)
            {
                NiGeometry* ptrigeom = pChild->IsGeometry();
                if (ptrigeom)
                {
                    NiGeometryData* pData = ptrigeom->GetModelData();
                    pData->GetBound().ComputeFromData(pData->GetVertexCount(), pData->GetVertices());
                    ptrigeom->GetModelData()->MarkAsChanged(0xF);
                    NiProperty* pprop = ptrigeom->GetProperty(NiProperty::SHADE);
                    bool bLighting = pprop && ((BSShaderProperty*)pprop)->GetShaderPropertyType() >= 5
                        && ((BSShaderProperty*)pprop)->GetShaderPropertyType() <= 10;
                    BSShaderProperty* pShader = bLighting ? (BSShaderProperty*)pprop : 0;
                    if (pShader)
                    {
                        ((BSShaderPPLightingProperty*)pShader)->SetLandscapeTextures(TESObjectLAND_LayerTexture(this->pLoadedData->pDefQuadTexture[i]),
                            TESObjectLAND_LayerTexture(pLoadedData->pQuadTextureArray[i][0]),
                            TESObjectLAND_LayerTexture(pLoadedData->pQuadTextureArray[i][1]),
                            TESObjectLAND_LayerTexture(pLoadedData->pQuadTextureArray[i][2]),
                            TESObjectLAND_LayerTexture(pLoadedData->pQuadTextureArray[i][3]),
                            TESObjectLAND_LayerTexture(pLoadedData->pQuadTextureArray[i][4]),
                            TESObjectLAND_LayerTexture(pLoadedData->pQuadTextureArray[i][5]),
                            TESObjectLAND_LayerTexture(pLoadedData->pQuadTextureArray[i][6]),
                            TESObjectLAND_LayerTexture(pLoadedData->pQuadTextureArray[i][7]));
                        ((BSShaderPPLightingProperty*)pShader)->SetLandscapeSpecularExponents(TESObjectLAND_LayerFlag(pLoadedData->pDefQuadTexture[i]),
                            TESObjectLAND_LayerFlag(pLoadedData->pQuadTextureArray[i][0]),
                            TESObjectLAND_LayerFlag(pLoadedData->pQuadTextureArray[i][1]),
                            TESObjectLAND_LayerFlag(pLoadedData->pQuadTextureArray[i][2]),
                            TESObjectLAND_LayerFlag(pLoadedData->pQuadTextureArray[i][3]),
                            TESObjectLAND_LayerFlag(pLoadedData->pQuadTextureArray[i][4]),
                            TESObjectLAND_LayerFlag(pLoadedData->pQuadTextureArray[i][5]),
                            TESObjectLAND_LayerFlag(pLoadedData->pQuadTextureArray[i][6]),
                            TESObjectLAND_LayerFlag(pLoadedData->pQuadTextureArray[i][7]), 0);
                        pShader->ClearRenderPasses();
                    }
                }
            }
            pobj->Update(0.0f, false);
            if (updatescene)
            {
                pobj->UpdateEffects();
                pobj->UpdateProperties();
            }
        }
    if (updatescene)
        DrawLandBorder(tes->bShowLANDborders);
    }
    else
    {
        CreateLandscape();
        Attach3D();
    }
}

void* FormHeapAllocate(UInt32 size);

// Reads the land record into the loaded data: MOPP code, heights (VHGT, with the height range), normals (VNML),
// vertex colours (VCLR), base and layer textures (BTXT/ATXT) and layer opacities (VTXT), by the load flags.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004C4C80 XB1.2.1 0x821F5248 PC1.2 0x004C4C90 PC1.1 0x004BC740 PC1.0 0x004BC910 XB1.0 ?.
bool TESObjectLAND::LoadVerticesIntoArrays()
{
    if (IsLoaded())
        return true;
    SInt32 ilastblock = -1;
    SInt32 ilasttexindex = -1;
    bool bFailed = false;
    TESFile* pfindfile = 0;
    UInt32 ifindoffset = 0;
    if (!GetLandRemapped())
    {
        if (!(Data.iFlags & 1) && !(Data.iFlags & 2) && !(Data.iFlags & 4))
            return true;
        pfindfile = GetFile(-1)->GetThreadSafeFile();
        if (!pfindfile->FindForm(this))
            bFailed = true;
        if (!bFailed && (UInt8)pfindfile->GetTESForm() != LAND_ID)
            bFailed = true;
        if (!bFailed)
            ifindoffset = pfindfile->GetOffset();
    }
    else
    {
        TESWorldSpace* pworld = GetWorldSpace();
        if (!pworld)
            return true;
        if (!pworld->FindLandDataInFile(GetCellX(), GetCellY(), pfindfile, ifindoffset))
            return true;
    }
    if (bFailed)
    {
        bool bOld = MessageHandler::QDisableWarningMessageBox();
        MessageHandler::SetDisableWarningMessageBox(false);
        Warning("Failed to load landscape data for LAND (%08X) in Cell (%i, %i) from file '%s'.", GetFormID(),
            GetParentCell()->GetDataX(), GetParentCell()->GetDataY(), pfindfile ? pfindfile->GetFilename() : "UNKNOWN");
        MessageHandler::SetDisableWarningMessageBox(bOld);
        return false;
    }
    TESFile* pFile = pfindfile;
    if (!pFile->SetOffset(ifindoffset))
        return false;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.2 change: textures are queued on the model loader whether or not the loading menu is up.
    BSFileLoader* pLoader = FileFinder::pFinder ? FileFinder::pFinder->GetFileLoader() : 0;
    bool bQueueTextures = pLoader && Interface::GetLoadingMenuVisible();
#endif
    bool loadedhgt = false;
    bool loadednorms = false;
    do
    {
        switch (pFile->GetTESChunk())
        {
        case 'DCPM':
        {
            UInt32 ibuffersize = pFile->GetChunkSize();
            void* pData = FormHeap_Allocate(ibuffersize);
            pFile->GetChunkData(pData, ibuffersize);
            hkMoppCode* pBlock = pLoadedData->pMoppCode;
            if (pBlock)
            {
                pBlock->removeReference();
                pLoadedData->pMoppCode = 0;
            }
            char* pbuffer = (char*)pData;
            ReadMoppCodeFromBuffer(pbuffer, ibuffersize, &pLoadedData->pMoppCode);
            hkMoppCode* pNewBlock = pLoadedData->pMoppCode;
            if (pNewBlock)
            {
                pNewBlock->addReference();
                Data.iFlags |= 0x800;
            }
            delete pData;
            break;
        }
        case 'ATAD':
            if (GetLandRemapped())
            {
                OBJ_LAND tempdata;
                pFile->GetChunkData(&tempdata, 4);
                tempdata.iFlags &= 7;
                Data.iFlags = (Data.iFlags & ~7) | tempdata.iFlags;
            }
            break;
        case 'LMNV':
            if (Data.iFlags & 1)
            {
                CHAR_NORM norms[0x441];
                pFile->GetChunkData(norms, 0xCC3);
                for (SInt32 j = 0; j < 4; j++)
                {
                    SInt32 orig = (j / 2 * 33 + j % 2) * 16;
                    SInt32 k = 0; do
                    {
                        SInt32 i = GetPackedIndex(orig, k);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                        pLoadedData->ppNormals[j][k].x = norms[i].cX / 127.0f;
                        pLoadedData->ppNormals[j][k].y = norms[i].cY / 127.0f;
                        pLoadedData->ppNormals[j][k].z = norms[i].cZ / 127.0f;
#else
                        pLoadedData->ppNormals[j][k].x = norms[i].cX / 127.0;
                        pLoadedData->ppNormals[j][k].y = norms[i].cY / 127.0;
                        pLoadedData->ppNormals[j][k].z = norms[i].cZ / 127.0;
#endif
                        pLoadedData->ppNormals[j][k].Unitize();
                    } while (++k < 0x121);
                }
                loadednorms = true;
            }
            break;
        case 'RLCV':
            if (Data.iFlags & 2)
            {
                CLR_RGB clrarray[0x441];
                pFile->GetChunkData(clrarray, 0xCC3);
                NiColorA color;
                color.a = 1.0f;
                for (SInt32 j = 0; j < 4; j++)
                {
                    SInt32 orig = (j / 2 * 33 + j % 2) * 16;
                    SInt32 k = 0; do
                    {
                        SInt32 i = GetPackedIndex(orig, k);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                        color.r = clrarray[i].cR / 255.0f;
                        color.g = clrarray[i].cG / 255.0f;
                        color.b = clrarray[i].cB / 255.0f;
#else
                        color.r = clrarray[i].cR / 255.0;
                        color.g = clrarray[i].cG / 255.0;
                        color.b = clrarray[i].cB / 255.0;
#endif
                        pLoadedData->ppColorsA[j][k] = color;
                    } while (++k < 0x121);
                }
            }
            break;
        case 'TGHV':
            if (Data.iFlags & 1)
            {
                HGT_STRUCT hgts;
                pFile->GetChunkData(&hgts, sizeof(HGT_STRUCT));
                float verts[0x441];
                pLoadedData->HeightExtents = NiPoint2(FLT_MAX, -FLT_MAX);
                float height = hgts.fOrigin;
                SInt32 i = 0;
                do
                {
                    float lastheight = hgts.pVdelta[i] + height;
                    verts[i] = lastheight;
                    if ((i + 1) % 33)
                        height = lastheight;
                    else
                        height = verts[i - 32];
                } while (++i < 0x441);
                for (SInt32 j = 0; j < 4; j++)
                {
                    SInt32 orig = (j / 2 * 33 + j % 2) * 16;
                    SInt32 k = 0; do
                    {
                        SInt32 y = k / 17;
                        SInt32 x = k - y * 17;
                        float fZ = (float)(FastFloatToInt(verts[y * 33 + x + orig]) * 8);
                        pLoadedData->ppVertices[j][k].x = (float)(x * 128) + TESObjectLAND::pXOffsetBLOCK[j];
                        pLoadedData->ppVertices[j][k].y = (float)(y * 128) + TESObjectLAND::pYOffsetBLOCK[j];
                        pLoadedData->ppVertices[j][k].z = fZ;
                        if (pLoadedData->HeightExtents.x > fZ)
                            pLoadedData->HeightExtents.x = fZ;
                        else if (pLoadedData->HeightExtents.y < fZ)
                            pLoadedData->HeightExtents.y = fZ;
                    } while (++k < 0x121);
                }
                loadedhgt = true;
            }
            break;
        case 'TXTB':
            if (Data.iFlags & 4)
            {
                FILE_TEX_DATA texdata;
                memset(&texdata, 0, sizeof(texdata));
                pFile->GetChunkData(&texdata, 8);
                TESForm::AddCompileIndex(texdata.iTextureID, pFile);
                pLoadedData->pDefQuadTexture[texdata.cBlock] = dynamic_cast<TESLandTexture*>(TESForm::GetFormByNumericID(texdata.iTextureID));
                if (!pLoadedData->pDefQuadTexture[texdata.cBlock])
                    Warning("Land (%i, %i) unable to find base texture ID (%08X) for block %i.", GetCellX(), GetCellY(),
                        texdata.iTextureID, texdata.cBlock);
                else
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                    if (bQueueTextures)
                        pLoadedData->pDefQuadTexture[texdata.cBlock]->QueueTexture(pLoader);
#else
                    pLoadedData->pDefQuadTexture[texdata.cBlock]->QueueTexture();
#endif
            }
            break;
        case 'TXTA':
            if (Data.iFlags & 4)
            {
                FILE_TEX_DATA texdata;
                pFile->GetChunkData(&texdata, 8);
                if (texdata.sIndex > 7)
                {
                    Warning("Land (%i, %i) clamping invalid index %i for block %i.", GetCellX(), GetCellY(),
                        texdata.sIndex, texdata.cBlock);
                    texdata.sIndex = 7;
                }
                TESLandTexture* ptex;
                if (texdata.iTextureID)
                {
                    TESForm::AddCompileIndex(texdata.iTextureID, pFile);
                    ptex = dynamic_cast<TESLandTexture*>(TESForm::GetFormByNumericID(texdata.iTextureID));
                    if (!ptex)
                        Warning("Land (%i, %i) unable to find additional texture ID (%08X) for block %i.", GetCellX(),
                            GetCellY(), texdata.iTextureID, texdata.cBlock);
                }
                else
                    ptex = TESObjectLAND::pDefText;
                pLoadedData->pQuadTextureArray[texdata.cBlock][texdata.sIndex] = ptex;
                if (ptex)
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                    if (bQueueTextures)
                        ptex->QueueTexture(pLoader);
#else
                    ptex->QueueTexture();
#endif
                ilastblock = texdata.cBlock;
                ilasttexindex = texdata.sIndex;
            }
            break;
        case 'TXTV':
            if (Data.iFlags & 4)
            {
                if (ilastblock >= 0 && ilasttexindex >= 0)
                {
                    UInt32 ibuffersize = pFile->GetChunkSize();
                    if (!(ibuffersize & 7))
                    {
                        FILE_TEX_VERT_DATA* pvertdata = (FILE_TEX_VERT_DATA*)FormHeapAllocate(ibuffersize);
                        pFile->GetChunkData(pvertdata, ibuffersize);
                        for (SInt32 i = 0; i < ibuffersize >> 3; i++)
                            SetTexturePercent((UInt8)ilastblock, pvertdata[i].iVertIndex, (UInt16)ilasttexindex, pvertdata[i].fPercent);
                        g_formHeap.FreeIfNotNull(pvertdata);
                    }
                    else
                        Warning("Land (%i, %i) found unrecognized vertex texture data in file %s.", GetCellX(),
                            GetCellY(), pFile->GetFilename());
                }
                else
                    BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESLand.cpp", 1443);
                ilasttexindex = -1;
                ilastblock = -1;
            }
            break;
        }
    } while (pFile->NextChunk());
    if (loadedhgt && !loadednorms)
    {
        Warning("Land for cell (%i, %i) in file '%s' does not contain Normal Data.", GetCellX(), GetCellY(), pFile->GetFilename());
    }
    return true;
}

// Stores the land of the cell at an offset from this land when its heights are loaded; with abLoad it loads
// the vertices of an unloaded neighbour and flags it in apLoaded.
#define LAND_NEIGHBOR(member, index, dx, dy)                                                                     \
    {                                                                                                            \
        TESWorldSpace* pWorld = pParentCell ? ((TESObjectCELL*)pParentCell)->GetWorldSpace() : 0;                            \
        SInt32 iY = GetCellY();          \
        SInt32 iX = GetCellX();          \
        TESObjectCELL* pCell = pDataHandler->GetCellFromCellCoord(iX + (dx), iY + (dy), pWorld, 0);              \
        if (pCell && pCell->GetLand()->HasVertices())                                                            \
            pL8->member = pCell->GetLand();                                                              \
        else if (pCell && !pCell->GetLand()->HasVertices()                                                     \
                 && (UInt8)abForceLoad && apLoaded)                                                                  \
        {                                                                                                        \
            pL8->member = pCell->GetLand();                                                              \
            pL8->member->LoadVertices(false);                                                            \
            apLoaded[index] = true;                                                                              \
        }                                                                                                        \
        else                                                                                                     \
            pL8->member = 0;                                                                             \
    }

// Fills the neighbour table of the land.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004C7A30 XB1.2.1 0x821FBF90 PC1.2 0x004C7A40 PC1.1 0x004BE8A0 PC1.0 0x004BEAA0 XB1.0 ?.
void TESObjectLAND::FillLands8(LANDS8* pL8, bool abForceLoad, bool* apLoaded)
{
    if (!pL8)
        return;
    LAND_NEIGHBOR(pNWLand, 0, -1, 1);
    LAND_NEIGHBOR(pNLand, 1, 0, 1);
    LAND_NEIGHBOR(pNELand, 2, 1, 1);
    LAND_NEIGHBOR(pWLand, 3, -1, 0);
    LAND_NEIGHBOR(pELand, 4, 1, 0);
    LAND_NEIGHBOR(pSWLand, 5, -1, -1);
    LAND_NEIGHBOR(pSLand, 6, 0, -1);
    LAND_NEIGHBOR(pSELand, 7, 1, -1);
}

// Interpolated vertex normal and face normal of the land triangle under a located position.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004C3540 XB1.2.1 0x821FBA70 PC1.2 0x004C3550 PC1.1 0x004B9B70 PC1.0 0x004B9CD0 XB1.0 ?.
bool TESObjectLAND::GetLandNormal(const COORD_DATA& cdata, NiPoint3& aNormal, NiPoint3& aFaceNormal)
{
    NiPoint3 v0 = GetVertexLocation((UInt8)cdata.iBlock, (UInt16)cdata.iVertidx, 0, 0);
    NiPoint3 kLocal;
    GetVertex(cdata.iBlock, cdata.iVertidx, kLocal);
    SInt32 iY = GetCellY();
    SInt32 iX = GetCellX();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    NiPoint3 kBase;
    kBase.x = (float)((iX << 12) + 2048.0);
    kBase.y = (float)(2048.0 + (iY << 12));
    NiPoint3 kPos;
    kPos.x = kBase.x + kLocal.x;
    kPos.y = kLocal.y + kBase.y;
#else
    // 1.0/1.1 build the cell base as a whole point (float literals) and add it
    NiPoint3 kBase((float)((iX << 12) + 2048.0f), (float)(2048.0f + (iY << 12)), 0.0f);
    NiPoint3 kPos = kBase + kLocal;
#endif
    if (v0.x == kPos.x && kPos.y == v0.y && 0.0 == v0.z)
    {
        GetNormal(cdata.iBlock, cdata.iVertidx, aNormal);
        aFaceNormal = aNormal;
        return true;
    }
    float fpx = (float)fmod((double)v0.x, 128.0) * 0.0078125;
    float fpy = (float)fmod((double)v0.y, 128.0) * 0.0078125;
    NiPoint3 n = NiPoint3::UNIT_Z;
    NiPoint3 n0;
    GetNormal(cdata.iBlock, cdata.iTrivertidx[0], n0);
    NiPoint3 n1;
    GetNormal(cdata.iBlock, cdata.iTrivertidx[1], n1);
    NiPoint3 n2;
    GetNormal(cdata.iBlock, cdata.iTrivertidx[2], n2);
    if (!cdata.bTriright && !cdata.bTriupper)
    {
        n = ((1.0f - fpx) * n1 + fpx * n0) * (1.0f - fpy) + fpy * n2;
    }
    if (!cdata.bTriright && cdata.bTriupper)
    {
        n = ((1.0f - fpx) * n0 + fpx * n2) * fpy + (1.0f - fpy) * n1;
    }
    if (cdata.bTriright && !cdata.bTriupper)
    {
        n = ((1.0f - fpx) * n0 + fpx * n1) * (1.0f - fpy) + fpy * n2;
    }
    if (cdata.bTriright && cdata.bTriupper)
    {
        n = ((1.0f - fpx) * n2 + fpx * n0) * fpy + (1.0f - fpy) * n1;
    }
    aNormal = n;
    aNormal.Unitize();
    {
    NiPoint3 v1a;
    NiPoint3 v1b;
    GetVertex(cdata.iBlock, cdata.iTrivertidx[0], v1a);
    GetVertex(cdata.iBlock, cdata.iTrivertidx[1], v1b);
    v1a -= v1b;
    NiPoint3 v2a;
    NiPoint3 v2b;
    GetVertex(cdata.iBlock, cdata.iTrivertidx[0], v2a);
    GetVertex(cdata.iBlock, cdata.iTrivertidx[2], v2b);
    v2a -= v2b;
    if ((cdata.bTriright && !cdata.bTriupper) || (!cdata.bTriright && cdata.bTriupper))
        aFaceNormal = v1a.UnitCross(v2a);
    else
        aFaceNormal = v2a.UnitCross(v1a);
    }
    return true;
}

// FUNCTION PC1.2.1 0x004C8500 XB1.2.1 0x821F35D0 PC1.2 0x004C8510 PC1.1 0x004BF3E0 PC1.0 0x004BF5E0 XB1.0 ?.

// Centre of the land block in world space.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004BFE00 XB1.2.1 ? PC1.2 0x004BFCE0 PC1.1 0x004B60C0 PC1.0 0x004B61E0 XB1.0 ?.
NiPoint3 TESObjectLAND::GetWorldOffsetForBlock(SInt32 aiBlock)
{
    NiPoint3 kCenter;
    SInt32 iX;
    iX = GetCellX();
    kCenter.x = (float)(iX << 12) + 2048.0f;
    SInt32 iY;
    iY = GetCellY();
    kCenter.y = (float)(iY << 12) + 2048.0f;
    kCenter.z = 0.0f;
    return kCenter;
}

// Local types of UnknownFunctions.cpp used below.
class NiAVObject;
class TESObjectREFR;

NiTriShape* MakeTriPoint(float afDrawSize, const NiColorA& aColor);
NiLines* MakeLine(const NiPoint3& aStart, const NiColorA& aStartColor, const NiPoint3& aEnd, const NiColorA& aEndColor);
// Builds a box of the given extents in a colour.

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004C2000 XB1.2.1 0x821F42B0 PC1.2 0x004C2010 PC1.1 0x004B7940 PC1.0 0x004B7AA0 XB1.0 ?.
void TESObjectLAND::GetColorA(SInt32 iblock, SInt32 index, NiColorA& color)
{
    if (!(pLoadedData ? pLoadedData->ppVertices : 0))
    {
        color = NiColorA::WHITE;
        return;
    }
    if (pLoadedData->ppColorsA && pLoadedData->ppColorsA[iblock])
    {
        color = pLoadedData->ppColorsA[iblock][index];
        return;
    }
    if (pLoadedData->ppMesh && pLoadedData->ppMesh[iblock])
    {
        NiGeometry* shape = (NiGeometry*)pLoadedData->ppMesh[iblock]->GetAt(0);
        {
            NiGeometryData* pgeodata = shape->GetModelData();
            if (pgeodata->GetNormals())
            {
                color = pgeodata->GetColors()[index];
                return;
            }
            NiGeometryDataIteratorNiColorA coloriter(0, 0, 0, false);
            NiAdditionalGeometryData* pkAGD = pgeodata->GetAdditionalGeometryData();
            if (pkAGD && pkAGD->GetVBReady() && pgeodata->LockPackedVertexData(true))
            {
                pgeodata->GetColorsIterator(coloriter);
                coloriter.Get(index, color);
                pgeodata->UnlockPackedVertexData();
                return;
            }
        }
    }
    color = NiColorA::WHITE;
}

// Detaches the quad meshes, the border and the land collision from the cell.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004C58D0 XB1.2.1 0x821F67F8 PC1.2 0x004C58E0 PC1.1 0x004BBB50 PC1.0 0x004BBD20 XB1.0 ?.
void TESObjectLAND::Detach3D()
{
    if (!pLoadedData)
        return;
    SetDeviceThreadMode(3);
    if (this->pLoadedData->ppMesh)
    {
        TESObjectCELL* pCell = GetParentCell();
        if (pCell)
        {
            bhkWorld* phw;
            if (pCell->GetInterior())
                phw = pCell->ExtraData.GetBHKWorld();
            else
                phw = TESObjectCELL::spExteriorWorld;
            if (phw && pLoadedData->spLandRB != 0)
            {
                bhkRigidBody* pLandRB = pLoadedData->spLandRB;
                if (pLandRB)
                    pLandRB->Remove();
            }
        }
        pLoadedData->spLandRB = 0;
        for (SInt32 i = 0; i < 4; i++)
        {
            if (pLoadedData->ppMesh[i])
            {
                pLoadedData->ppVertices[i] = 0;
                pLoadedData->ppNormals[i] = 0;
                pLoadedData->ppColorsA[i] = 0;
                pLoadedData->ppMesh[i]->DetachChildAt(0);
            }
            pLoadedData->ppMesh[i] = 0;
        }
        delete pLoadedData->ppMesh;
        pLoadedData->ppMesh = 0;
    }
    if (pLoadedData->spBorder)
    {
        NiNode* pParent = pLoadedData->spBorder->GetParent();
        if (pParent)
            pParent->DetachChild(pLoadedData->spBorder);
        pLoadedData->spBorder = 0;
    }
    AttemptFreeLandTextures();
    SetDeviceThreadMode(2);
}

// Folds the layers of each quadrant that repeat another layer's texture into it, drops the layers that repeat the
// base texture, and packs the remaining layers.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BF5C0 XB1.2.1 0x821FA348 PC1.2 0x004BF4B0 PC1.1 0x004B6A90 PC1.0 0x004B6BE0 XB1.0 ?.
void TESObjectLAND::MergeSameFileTextures()
{
    for (SInt32 iQuad = 0; iQuad < 4; iQuad++)
    {
        TESTexture* pBase = GetDefaultTexture((UInt8)iQuad);
        for (SInt32 iLayer = 0; iLayer < 8; iLayer++)
        {
            TESTexture* pTexture = GetTexture((UInt8)iQuad, (UInt16)iLayer);
            if (!pTexture)
                continue;
            for (SInt32 iOther = 0; iOther < 8; iOther++)
            {
                if (iLayer == iOther)
                    continue;
                TESTexture* pOther = GetTexture((UInt8)iQuad, (UInt16)iOther);
                if (!pOther || pTexture->TESTexture::CompareComponent(pOther))
                    continue;
                for (SInt32 i = 0; i < 0x121; i++)
                {
                    pLoadedData->ppPercentArrays[iQuad][i][iLayer] += pLoadedData->ppPercentArrays[iQuad][i][iOther];
                    pLoadedData->ppPercentArrays[iQuad][i][iOther] = 0.0f;
                }
                if (pLoadedData)
                    pLoadedData->pQuadTextureArray[(UInt8)iQuad][(UInt16)iOther] = 0;
            }
            if (!pBase || pTexture->TESTexture::CompareComponent(pBase))
                continue;
            for (SInt32 i = 0; i < 0x121; i++)
                pLoadedData->ppPercentArrays[iQuad][i][iLayer] = 0.0f;
            if ((UInt8)iQuad < 4 && pLoadedData)
                pLoadedData->pQuadTextureArray[(UInt8)iQuad][(UInt16)iLayer] = 0;
        }
        UInt32 uiCount = 8;
        for (UInt32 i = 0; i < uiCount; i++)
        {
            while (!pLoadedData->pQuadTextureArray[iQuad][i] && i < uiCount)
            {
                RemoveTextureFromArrays((UInt8)iQuad, (UInt16)i);
                uiCount--;
            }
        }
    }
}

__declspec(noreturn) void ThrowVectorLengthError();
extern SettingT<GameSettingCollection> fMagicCostScale;
extern SettingT<GameSettingCollection> fPotionT3RetMagMult;
extern SettingT<GameSettingCollection> fPotionT3AleMagMult;
extern SettingT<GameSettingCollection> fPotionT3CalMagMult;
extern SettingT<GameSettingCollection> fSneakExteriorDistanceMult;
extern SettingT<GameSettingCollection> fSneakBootWeightMult;
extern SettingT<GameSettingCollection> fSneakBootWeightBase;
extern SettingT<GameSettingCollection> fSneakTargetInCombatBonus;
extern SettingT<GameSettingCollection> fSneakRunningMult;
extern SettingT<GameSettingCollection> fSneakSoundLosMult;
extern SettingT<GameSettingCollection> fSneakSoundsMult;
extern SettingT<GameSettingCollection> fDetectionSneakLightMod;
extern SettingT<GameSettingCollection> fSneakLightMult;
extern SettingT<GameSettingCollection> fSneakSkillMult;
extern SettingT<GameSettingCollection> fSneakTargetAttackBonus;
extern SettingT<GameSettingCollection> fSneakSwimmingLightMult;
extern SettingT<GameSettingCollection> fSneakSleepBonus;
extern SettingT<GameSettingCollection> fSneakBaseValue;
extern SettingT<INISettingCollection> uGridsToLoad;
extern SettingT<INISettingCollection> bFileSkipIconChecks;
extern SettingT<INISettingCollection> bFileShowIcons;
extern SettingT<INISettingCollection> bFileShowTextures;
extern SettingT<GameSettingCollection> fDebrisMinExtent;
extern SettingT<GameSettingCollection> fCharacterControllerMultipleStepSpeed;
extern SettingT<INISettingCollection> iHavokUpdateType;
extern SettingT<INISettingCollection> bAddBipedWhenKeyframed;
extern SettingT<INISettingCollection> iMaxPicks;
extern SettingT<INISettingCollection> fChaseDeltaMult;
extern SettingT<INISettingCollection> iEntityBatchRemoveRate;
extern SettingT<INISettingCollection> fHavokMoveLimitMass;
extern SettingT<INISettingCollection> uGridsToLoad;
extern SettingT<INISettingCollection> iInteriorBufferSize;
extern SettingT<INISettingCollection> iExteriorBufferSize;
extern SettingT<INISettingCollection> ini_bTintMipMaps_General;
extern SettingT<INISettingCollection> ini_fTileTextureDivisor_Water;
extern SettingT<INISettingCollection> sSurfaceTexture;
extern SettingT<GameSettingCollection> sPlural;
extern SettingT<GameSettingCollection> sRemoveItemfromInventory;
extern SettingT<INISettingCollection> iDebugTextLeftRightOffset;
extern SettingT<GameSettingCollection> fPotionT1MagMult;
extern SettingT<GameSettingCollection> fPotionT1RetMagMult;
extern SettingT<GameSettingCollection> fPotionT1RetDurMult;
extern SettingT<GameSettingCollection> fPotionT1CalMagMult;
extern SettingT<GameSettingCollection> fPotionT1AleMagMult;
extern SettingT<GameSettingCollection> fPotionT1AleDurMult;
extern SettingT<GameSettingCollection> fMagicCostScale;
extern SettingT<GameSettingCollection> fMagicDurMagBaseCostMult;
extern SettingT<GameSettingCollection> fWeatherTransMax;
extern SettingT<GameSettingCollection> fWeatherTransMin;
extern SettingT<GameSettingCollection> fWeatherTransAccel;


// Declarations of code that stayed in its original file.
__declspec(noreturn) void ThrowVectorLengthError();

// Colour of the closest vertex.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004C4B70 XB1.2.1 ? PC1.2 0x004C4B80 PC1.1 0x004BB1E0 PC1.0 0x004BB360 XB1.0 ?.
bool TESObjectLAND::GetLandColor(const COORD_DATA& cdata, NiColorA& color)
{
    GetColorA(cdata.iBlock, cdata.iVertidx, color);
    return true;
}

// Vertex colour of the land at a position: the colours of the three vertices of the triangle under it, blended by
// the position inside the quad (the triangle layout picks the blend). False when the position is off the land.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004C4790 XB1.2.1 0x821FDE40 PC1.2 0x004C47A0 PC1.1 0x004BAE40 PC1.0 0x004BAFC0 XB1.0 ?.
bool TESObjectLAND::GetLandColor(const NiPoint3& aCoord, NiColorA& aColor)
{
    COORD_DATA cdata;
    if (!GetCoordData(&cdata, aCoord, false))
        return false;
    float fpx = (float)fmod((double)aCoord.x, 128.0);
    NiColorA c2;
    NiColorA c1;
    NiColorA c0;
    fpx = (float)(fpx * 0.0078125);
    float fpy = (float)fmod((double)aCoord.y, 128.0);
    fpy = (float)(fpy * 0.0078125);
    GetColorA(cdata.iBlock, cdata.iTrivertidx[0], c0);
    GetColorA(cdata.iBlock, cdata.iTrivertidx[1], c1);
    GetColorA(cdata.iBlock, cdata.iTrivertidx[2], c2);
    if (!cdata.bTriright && !cdata.bTriupper)
        aColor = ((1.0f - fpx) * c1 + fpx * c0) * (1.0f - fpy) + fpy * c2;
    if (!cdata.bTriright && cdata.bTriupper)
        aColor = ((1.0f - fpx) * c0 + fpx * c2) * fpy + (1.0f - fpy) * c1;
    if (cdata.bTriright && !cdata.bTriupper)
        aColor = ((1.0f - fpx) * c0 + fpx * c1) * (1.0f - fpy) + fpy * c2;
    if (cdata.bTriright && cdata.bTriupper)
        aColor = ((1.0f - fpx) * c2 + fpx * c0) * fpy + (1.0f - fpy) * c1;
    return true;
}

// Recomputes the vertex normals of the land quads from the shared triangle list, only touching the vertices
// inside the bounds when bounds are given.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004C1170 XB1.2.1 0x821FCD40 PC1.2 0x004C1150 PC1.1 0x004B70C0 PC1.0 0x004B7210 XB1.0 ?.
void TESObjectLAND::InvalidateNormals(tagRECT* apInvalidateRect)
{
    if (!(Data.iFlags & 8))
        return;
    for (SInt32 uiQuad = 0; uiQuad < 4; uiQuad++)
    {
        for (SInt32 i = 0; i < 0x121; i++)
        {
            if (!apInvalidateRect || VertexInRect(apInvalidateRect, ((NiPoint3*)pLoadedData->ppVertices[uiQuad])[i]))
            {
                ((NiPoint3*)this->pLoadedData->ppNormals[uiQuad])[i] = NiPoint3::ZERO;
                pLoadedData->ppNormalsSet[uiQuad][i] = 0;
            }
        }
        UInt16* pTriList = TESObjectLAND::pDefTriListBLOCK;
        for (UInt32 uiTri = 0x200; uiTri; uiTri--)
        {
            UInt16 i0 = *pTriList++;
            UInt16 i1 = *pTriList++;
            UInt16 i2 = *pTriList++;
            NiPoint3 kEdge1 = pLoadedData->ppVertices[uiQuad][i1] - pLoadedData->ppVertices[uiQuad][i0];
            NiPoint3 e2 = pLoadedData->ppVertices[uiQuad][i2] - pLoadedData->ppVertices[uiQuad][i1];
            NiPoint3 normal = kEdge1.Cross(e2);
            NiPoint3::UnitizeVector(normal);
            if (!apInvalidateRect || VertexInRect(apInvalidateRect, ((NiPoint3*)pLoadedData->ppVertices[uiQuad])[i0]))
                ((NiPoint3*)pLoadedData->ppNormals[uiQuad])[i0] += NiPoint3(normal.x, normal.y, normal.z);
            if (!apInvalidateRect || VertexInRect(apInvalidateRect, ((NiPoint3*)pLoadedData->ppVertices[uiQuad])[i1]))
                ((NiPoint3*)pLoadedData->ppNormals[uiQuad])[i1] += NiPoint3(normal.x, normal.y, normal.z);
            if (!apInvalidateRect || VertexInRect(apInvalidateRect, ((NiPoint3*)pLoadedData->ppVertices[uiQuad])[i2]))
                ((NiPoint3*)pLoadedData->ppNormals[uiQuad])[i2] += NiPoint3(normal.x, normal.y, normal.z);
        }
        NiPoint3::UnitizeVectors((NiPoint3*)pLoadedData->ppNormals[uiQuad], 0x121, 0xC);
    }
}

// Strip order of a 17x17 land quad: one strip of 0x3FD indices (1019 triangles).


// Buffers shared by every landscape, freed with the last one. Names unknown.
// Number of live landscapes.


// Root node of the path grid debug geometry.

// Path grid edge to a point of another grid (16 bytes).
// Number of live path grids.
// Shared vertex color property of the path grid lines.

void FormHeap_Free(void* apMemory);

// INIT PC1.2.1 0x009E2F40 XB1.2.1 ? PC1.2 0x009E2C60 PC1.1 0x009AD1B0 PC1.0 0x009A2290 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35BF0 XB1.2.1 ? PC1.2 0x00B35BF0 PC1.1 0x00AF32B0 PC1.0 0x00ADB100 XB1.0 ?. Name src: OR PDB
SInt32 TESObjectLAND::iGrassEvalSize = iGrassDensityEvalSize.uValue.i;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004C1670 XB1.2.1 ? PC1.2 0x004C1680 PC1.1 0x004B7610 PC1.0 0x004B7760 XB1.0 ?.
NiPointer<NiSourceTexture> TESLandTexture::GetImage()
{
    return spImage.m_pObject;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TESObjectCELL::HasReferences()
{
    return !listReferences.IsEmpty();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TESObjectLAND::HasVertices()
{
    return pLoadedData && pLoadedData->ppVertices;
}
