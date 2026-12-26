// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/LowProcess.cpp).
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
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSFurnitureMarker.h"
#include "BSShared/BSWindModifier.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <intrin.h>
#include <math.h>
#include <mbstring.h>
#include <new>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/AlarmPackage.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/LowProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MiddleLowProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/AI/Procedure.h"
#include "Oblivion/Misc/calendar.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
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
#include "Oblivion/Misc/SeenData.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathBuilder.h"
#include "Oblivion/Pathfinding/PathHigh.h"
#include "Oblivion/Pathfinding/PathLow.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdexcept>
#include <stdio.h>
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
#include "TESShared/CombatFormulas.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/DistantLODLoader.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/FileIO/FileFinder.h"
#include "TESShared/GamePlayFormulas.h"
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
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionDataLandscape.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Settings/Setting.h"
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
#include "TESShared/TESFile.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectSTAT.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESTerrainLODQuad.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
#include "TESShared/TESWater.h"
#include "TESShared/TESWaterForm.h"
#include "TESShared/TESWeather.h"
#include "TESShared/TESWorldSpace.h"
#include "TESShared/ThreadSafeStructures.h"
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>

// Low process locks keyed by process.
// INIT PC1.2.1 0x009FD930 XB1.2.1 ? PC1.2 0x009FD650 PC1.1 0x009D0AA0 PC1.0 0x009C0A30 XB1.0 ?.
// DEST PC1.2.1 0x00A257A0 XB1.2.1 ? PC1.2 0x00A254C0 PC1.1 0x009F9E20 PC1.0 0x009E87A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14E24 XB1.2.1 ? PC1.2 0x00B14E24 PC1.1 0x00AFDC80 PC1.0 0x00AE4580 XB1.0 ?. Name src: OR PDB
NiTMap<LowProcess*, LP_LOCK_DATA> LowProcessLockMap;

// INIT PC1.2.1 0x009FD980 XB1.2.1 ? PC1.2 0x009FD6A0 PC1.1 0x009D0AC0 PC1.0 0x009C0A50 XB1.0 ?.
// DEST PC1.2.1 0x00A25790 XB1.2.1 ? PC1.2 0x00A254B0 PC1.1 0x009F9E10 PC1.0 0x009E8790 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3BA00 XB1.2.1 ? PC1.2 0x00B3BA00 PC1.1 0x00AFDC00 PC1.0 0x00AE4500 XB1.0 ?. Name src: OR PDB
BSCriticalSection LowProcCritSection;
float GetAIMagicSpellScore(float cost);
extern SettingT<GameSettingCollection> iActorLuckSkillBase;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00629240 XB1.2.1 0x823E4BA0 PC1.2 0x00629020 PC1.1 F0x0068B5B0 PC1.0 F0x0061BB00 XB1.0 ?.
void LowProcess::SetLastTimeProcessed(float afTime)
{
    fHourLastProcessed = afTime;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00629250 XB1.2.1 0x823E4B98 PC1.2 0x00629030 PC1.1 0x0061B8A0 PC1.0 0x0061BB10 XB1.0 ?.
float LowProcess::GetLastTimeProcessed()
{
    return fHourLastProcessed;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006292D0 XB1.2.1 0x823E47E8 PC1.2 0x006290A0 PC1.1 0x0061B930 PC1.0 0x0061BBB0 XB1.0 ?.
void LowProcess::SetTargetActivated(bool abflag)
{
    bActivatedPackTarget = abflag;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006292E0 XB1.2.1 0x823E4AD8 PC1.2 0x006290C0 PC1.1 0x0061B950 PC1.0 0x0061BBE0 XB1.0 ?.
bool LowProcess::GetLockedLocation()
{
    return bLockedLocation;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00629300 XB1.2.1 0x823E49A8 PC1.2 0x006290E0 PC1.1 0x0061B970 PC1.0 0x0061BC00 XB1.0 ?.
bool LowProcess::GetAlert()
{
    return bAlert;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00629310 XB1.2.1 0x823E49A0 PC1.2 0x006290F0 PC1.1 0x0061B980 PC1.0 0x0061BC10 XB1.0 ?.
void LowProcess::SetAlert(bool abflag)
{
    bAlert = abflag;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006292F0 XB1.2.1 0x823E4AD0 PC1.2 0x006290D0 PC1.1 0x0061B960 PC1.0 0x0061BBF0 XB1.0 ?.
void LowProcess::SetLockedLocation(bool bflag)
{
    bLockedLocation = bflag;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00629270 XB1.2.1 0x823E4AC8 PC1.2 0x00629040 PC1.1 0x0061B8D0 PC1.0 0x0061BB50 XB1.0 ?.
bool LowProcess::GetIsAggressor()
{
    return bCombatAggresson;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00629280 XB1.2.1 0x823E4AC0 PC1.2 0x00629050 PC1.1 0x0061B8E0 PC1.0 0x0061BB60 XB1.0 ?.
void LowProcess::SetIsAggressor(bool abflag)
{
    bCombatAggresson = abflag;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00629220 XB1.2.1 0x823E4AB8 PC1.2 0x00628FE0 PC1.1 F0x0066A930 PC1.0 F0x0066ACB0 XB1.0 ?.
void LowProcess::SetItemBeingUsed(TESBoundObject* apobject)
{
    pItemBeingUsed = apobject;
}

// MiddleHighProcess body not decompiled yet; defined here so its vtable is emitted.
// FUNCTION PC1.2.1 0x006438F0 XB1.2.1 0x823E5398 PC1.2 0x00643510 PC1.1 0x00632B30 PC1.0 0x00632D70 XB1.0 ?.
LowProcess::LowProcess()
{
    fHourLastProcessed = -1.0f;
    pCurrentPackage = 0;
    fPackageStartTime = -1.0f;
    pPathSystem = 0;
    iCurrentProcedureIndex = 0;
    pTarget = 0;
    fSystemTimeClock = 0.0f;
    iDateLastProcessed = 0;
    bActivatedPackTarget = 0;
    bCompleteAction = 0;
    pAquireObject = 0;
    pSavedAquireObject = 0;
    pGenericLocation = 0;
    bLockedLocation = 0;
    bAlert = 0;
    bFollower = 0;
    pObjecttoAquire = 0;
    pObjectForLocation = 0;
    eFormType = POTYPE_NONE;
    pItemBeingUsed = 0;
    fFadeDelayTimer = 0.0f;
    iNumberItemsActivate = 0;
    fDeathTime = 0.0f;
    bCombatAggresson = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006434A0 XB1.2.1 0x823E5910 PC1.2 0x006430B0 PC1.1 0x0062FDC0 PC1.0 0x00630000 XB1.0 ?.
void LowProcess::SetActorValue(TESActorBase* apActorBase, ActorValue::Index aiWhich, float afValue)
{
    apActorBase->SetActorValue(aiWhich, afValue);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00643480 XB1.2.1 0x823E58F0 PC1.2 0x00643090 PC1.1 0x0062FDA0 PC1.0 0x0062FFE0 XB1.0 ?.
void LowProcess::SetActorValue(TESActorBase* apActorBase, ActorValue::Index aiWhich, SInt32 aiValue)
{
    apActorBase->SetActorValue(aiWhich, aiValue);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00643340 XB1.2.1 0x823E56C8 PC1.2 0x00642F50 PC1.1 0x0062FC80 PC1.0 0x0062FEC0 XB1.0 ?.
SInt32 LowProcess::GetActorValue(TESActorBase* apActorBase, ActorValue::Index aiWhich, Actor* apActor)
{
    float fscriptmodvalue = 0.0f;
    if (apActor)
        fscriptmodvalue = apActor->pScriptModifiers.GetModifier(aiWhich);
    if (aiWhich == ActorValue::ENCUMBRANCE && apActor)
    {
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 && !defined(XENON)
        double game = pGameModifiers.GetModifier(aiWhich);
#else
        float game = pGameModifiers.GetModifier(aiWhich);
#endif
        return (SInt32)(apActor->GetWeightInContainer() + fscriptmodvalue + game);
    }
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 && !defined(XENON)
    double game = pGameModifiers.GetModifier(aiWhich);
#else
    float game = pGameModifiers.GetModifier(aiWhich);
#endif
    return (SInt32)(apActorBase->GetActorValue(aiWhich) + fscriptmodvalue + game);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006433E0 XB1.2.1 0x823E57F8 PC1.2 0x00642FF0 PC1.1 0x0062FD20 PC1.0 0x0062FF60 XB1.0 ?.
float LowProcess::GetActorFloatValue(TESActorBase* apActorBase, ActorValue::Index aiWhich, Actor* apActor)
{
    float fscriptmodvalue = 0.0f;
    if (apActor)
        fscriptmodvalue = apActor->pScriptModifiers.GetModifier(aiWhich);
    if (aiWhich == ActorValue::ENCUMBRANCE && apActor)
    {
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 && !defined(XENON)
        double game = pGameModifiers.GetModifier(aiWhich);
#else
        float game = pGameModifiers.GetModifier(aiWhich);
#endif
        return (float)(apActor->GetWeightInContainer() + fscriptmodvalue + game);
    }
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 && !defined(XENON)
    double game = pGameModifiers.GetModifier(aiWhich);
#else
    float game = pGameModifiers.GetModifier(aiWhich);
#endif
    return (float)(apActorBase->GetActorFloatValue(aiWhich) + fscriptmodvalue + game);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006439C0 XB1.2.1 0x823E5B48 PC1.2 0x006435E0 PC1.1 0x0062FF40 PC1.0 0x00630180 XB1.0 ?.
void LowProcess::ModEssentialDownTimer()
{
    fEssentialDownTimer -= appTimer.GetSeconds();
}

// Stamps the current game time.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00643640 XB1.2.1 0x823E5B68 PC1.2 0x00643250 PC1.1 0x0062FF60 PC1.0 0x006301A0 XB1.0 ?.
void LowProcess::ComputeLastTimeProcessed()
{
    fHourLastProcessed = appCalendar.GetHour();
    iDateLastProcessed = ((appCalendar.GetYear() << 4 | appCalendar.GetMonth()) << 9) | appCalendar.GetDay();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004EF1E0 XB1.2.1 0x825DCD30 PC1.2 0x00643390 PC1.1 0x00630A90 PC1.0 0x00630CB0 XB1.0 ?.
PathLow* LowProcess::GetPathSystem()
{
    return pPathSystem;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00643690 XB1.2.1 0x823E5C28 PC1.2 0x006432A0 PC1.1 0x0062FFB0 PC1.0 0x006301F0 XB1.0 ?.
SInt32 LowProcess::GetProcessedDay()
{
    return iDateLastProcessed & 0x1FF;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006436A0 XB1.2.1 0x823E5C38 PC1.2 0x006432B0 PC1.1 0x0062FFC0 PC1.0 0x00630200 XB1.0 ?.
SInt32 LowProcess::GetProcessedMonth()
{
    return (iDateLastProcessed >> 9) & 0xF;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006436B0 XB1.2.1 0x823E5C48 PC1.2 0x006432C0 PC1.1 0x0062FFD0 PC1.0 0x00630210 XB1.0 ?.
SInt32 LowProcess::GetProcessedYear()
{
    return (iDateLastProcessed >> 13) & 0x3FFF;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00629260 XB1.2.1 0x825DCA88 PC1.2 0x004B20D0 PC1.1 0x006E5BC0 PC1.0 0x0061BB30 XB1.0 ?.
void LowProcess::SetLastDateProcessed(UInt32 aiDate)
{
    iDateLastProcessed = aiDate;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00644A70 XB1.2.1 0x823E7E50 PC1.2 0x00644690 PC1.1 0x00630660 PC1.0 0x00630880 XB1.0 ?.
void LowProcess::ProcessFleeNonCombat(Actor* apActor)
{
    TESPackage* ppackage = GetPackageThatIsRunning();
    if (!pTarget)
        SetTargetForPackage(apActor);
    SetLocationForPackage(apActor);
    float fradius = 0.0f;
    if (ppackage->GetPackageTarget())
        fradius = (float)ppackage->GetPackageTarget()->GetTargValue();
    if ((!pTarget || !(apActor->GetDistanceFromReference(pTarget, false) > fradius)) && !pTarget)
        ppackage->IsActorAtLocation(apActor, false, -1.0f);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00644CE0 XB1.2.1 0x823E8208 PC1.2 0x00644900 PC1.1 0x00630890 PC1.0 0x00630AB0 XB1.0 ?.
void LowProcess::ResetTarget()
{
    if (pCurrentPackage && pCurrentPackage->GetPackageTarget() && pCurrentPackage->GetPackageTarget()->GetTargReference())
    {
        TESObjectREFR* pref = this->pCurrentPackage->GetPackageTarget()->GetTargReference();
        if (!pref->GetDelete() && pref != pTarget)
            SetTarget(pref);
    }
}

// Checks whether the actor carries the package's target item.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00644D30 XB1.2.1 0x823E8B60 PC1.2 0x00644950 PC1.1 0x006308E0 PC1.0 0x00630B00 XB1.0 ?.
bool LowProcess::CheckIfHasObject(Actor* apActor, SInt32 ainumb)
{
    PackageTarget* ptarg = pCurrentPackage->GetPackageTarget();
    if (!ptarg)
        return false;
    PACKAGE_OBJECT_TYPE eUseItem;
    UInt32 etype = ptarg->GetTargType();
    if (ptarg->GetTargType() == PTT_REFERENCE)
    {
        return apActor->HasObjects((TESBoundObject*)((ptarg->GetTargReference())->GetObjectReference()), POTYPE_NONE, 1, ptarg->GetTargReference()->GetFormID(), eUseItem);
    }
    if (etype == 1)
        return apActor->HasObjects((TESBoundObject*)ptarg->GetTargObject(), POTYPE_NONE, ainumb, 0, eUseItem);
    return apActor->HasObjects(0, ptarg->GetTargObjectType(), ainumb, 0, eUseItem);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00644DE0 XB1.2.1 0x823EA5D8 PC1.2 0x00644A00 PC1.1 0x006309F0 PC1.0 0x00630C10 XB1.0 ?.
void LowProcess::CreatePathSystem()
{
    if (!pPathSystem)
    {
        pPathSystem = new PathLow;
        pPathSystem->bTempPath = false;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006434C0 XB1.2.1 0x823E5928 PC1.2 0x006430D0 PC1.1 0x0062FDE0 PC1.0 0x00630020 XB1.0 ?.
void LowProcess::GameModActorValue(TESActorBase* apActorBase, ActorValue::Index aiWhich, SInt32 aiValue)
{
    SInt32 code = aiWhich;
    if (code >= 8 && code <= 10)
        pGameModifiers.AdjustModifier(aiWhich, (float)aiValue, ModifierList::LE_ZERO);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00643740 XB1.2.1 0x823EA670 PC1.2 0x00643350 PC1.1 0x00630A50 PC1.0 0x00630C70 XB1.0 ?.
void LowProcess::ClearPathSystem(Actor* apActor)
{
    if (pPathBuilder && apActor)
        pPathBuilder->RemovePathForActor(apActor);
    if (pPathSystem)
        delete pPathSystem;
    pPathSystem = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00643780 XB1.2.1 0x823EA6E0 PC1.2 0x006433A0 PC1.1 0x00630AA0 PC1.0 0x00630CC0 XB1.0 ?.
PathHigh* LowProcess::GetPathSystemHigh()
{
    if (pPathSystem && pPathSystem->GetPathLevel() == PATH_HIGH)
        return static_cast<PathHigh*>(pPathSystem);
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006434F0 XB1.2.1 0x823E5978 PC1.2 0x00643100 PC1.1 0x0062FE10 PC1.0 0x00630050 XB1.0 ?.
void LowProcess::GameModActorValue(TESActorBase* apActorBase, ActorValue::Index aiWhich, float afValue)
{
    SInt32 code = aiWhich;
    if (code >= 8 && code <= 10)
        pGameModifiers.AdjustModifier(aiWhich, afValue, ModifierList::LE_ZERO);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006456F0 XB1.2.1 0x823EB690 PC1.2 0x00645310 PC1.1 0x00631110 PC1.0 0x00631330 XB1.0 ?.
bool LowProcess::IsWandering()
{
    if (pCurrentPackage && Procedure_Action[pCurrentPackage->ePROCEDURE_TYPE][iCurrentProcedureIndex] == 1)
        return true;
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006437B0 XB1.2.1 0x823ED0E0 PC1.2 0x006433D0 PC1.1 0x00631AA0 PC1.0 0x00631CC0 XB1.0 ?.
bool LowProcess::MountTheHorse(Actor* apActor)
{
    Creature* phorse = apActor->GetHorse();
    if (!phorse)
        return false;
    AddToProcedureIndexRunning(apActor, 1);
    return true;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0064ABD0 XB1.2.1 0x823ED150 PC1.2 0x0064A7F0 PC1.1 0x00635360 PC1.0 0x006355B0 XB1.0 ?.
bool LowProcess::DismountTheHorse(Actor* apActor)
{
    Actor* phorse = apActor->GetHorse();
    if (!phorse)
        return false;
    apActor->SetHorse(0);
    phorse->SetRider(0);
    phorse->SetPackageStartLocation(phorse->GetWorldSpace(), phorse->GetParentCell(), phorse->GetLocationOnReference(), phorse->GetData()->Angle.z);
    AddToProcedureIndexRunning(apActor, 1);
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006437F0 XB1.2.1 0x823ED438 PC1.2 0x00643410 PC1.1 0x00630240 PC1.0 0x00631E60 XB1.0 ?.
void LowProcess::ProcessMovementBlockedWait(Actor* apActor)
{
    AddToProcedureIndexRunning(apActor, 1);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x006437F0 XB1.2.1 ? PC1.2 F0x00643410 PC1.1 F0x00630240 PC1.0 F0x00631E60 XB1.0 ?.
void LowProcess::ProcessAim(Actor* apActor)
{
    AddToProcedureIndexRunning(apActor, 1);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x006437F0 XB1.2.1 ? PC1.2 F0x00643410 PC1.1 F0x00630240 PC1.0 F0x00631E60 XB1.0 ?.
void LowProcess::ProcessCast(Actor* apActor)
{
    AddToProcedureIndexRunning(apActor, 1);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x006437F0 XB1.2.1 ? PC1.2 F0x00643410 PC1.1 F0x00630240 PC1.0 F0x00631E60 XB1.0 ?.
void LowProcess::ProcessNotify(Actor* apActor)
{
    AddToProcedureIndexRunning(apActor, 1);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00646C30 XB1.2.1 0x823EDDA8 PC1.2 0x00646850 PC1.1 0x00631C40 PC1.0 0x00631E80 XB1.0 ?.
NiPoint3 LowProcess::GetCurrentDestinationCoordinate(Actor* apActor, bool abInterrupt)
{
    NiPoint3 ppoint = NiPoint3::ZERO;
    TESPackage* pPack = pCurrentPackage;
    TESObjectREFR* ptarg = pTarget;
    SInt32 iIndex = iCurrentProcedureIndex;
    if (!abInterrupt)
    {
        if (!pPack)
            return ppoint;
        if (pPack->IsInterruptPackage())
        {
            ExtraDataList* list = apActor->GetExtra();
            pPack = list->GetPackageExtra();
            iIndex = list->GetPackageExtraIndex();
            ptarg = list->GetPackageExtraTarget();
        }
    }
    if (!pPack || pPack->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_NONE)
        return ppoint;
    switch (Procedure_Action[pPack->ePROCEDURE_TYPE][iIndex])
    {
    case 0:
        if (pPack->GetPackageLocation())
        {
            ppoint = pPack->GetLocationCoord(apActor);
            return ppoint;
        }
        break;
    case 0x1E:
        if (pPack->GetPackageLocation())
        {
            ppoint = pPack->GetLocationCoord(apActor);
            return ppoint;
        }
        ppoint = apActor->GetLocationOnReference();
        return ppoint;
    case 4:
        if (pPack->GetPackageLocation())
        {
            ppoint = pPack->GetLocationCoord(apActor);
            return ppoint;
        }
        ppoint = apActor->GetLocationOnReference();
        return ppoint;
    case 5:
        if (pPack->GetPackageLocation())
        {
            ppoint = pPack->GetLocationCoord(apActor);
            return ppoint;
        }
        ppoint = apActor->GetLocationOnReference();
        return ppoint;
    case 7:
        if (pPack->GetPackageLocation())
        {
            ppoint = pPack->GetLocationCoord(apActor);
            return ppoint;
        }
        ppoint = apActor->GetLocationOnReference();
        return ppoint;
    case 9:
        if (ptarg)
            ppoint = ptarg->GetLocationOnReference();
        else
            ppoint = apActor->GetLocationOnReference();
    case 0x2C:
        if (!abInterrupt)
        {
            switch (pPack->GetPackType())
            {
            case 1:
            case 2:
            case 7:
                ppoint = ptarg ? ptarg->GetLocationOnReference() : apActor->GetLocationOnReference();
                return ppoint;
            case 3:
            case 4:
            case 5:
                break;
            case 6:
                if (pPack->GetPackageLocation())
                {
                    ppoint = pPack->GetLocationCoord(apActor);
                    return ppoint;
                }
                ppoint = apActor->GetPackageStartLocationCoord();
                return ppoint;
            }
        }
    case 1:
    case 2:
    case 3:
    case 6:
    case 8:
    case 0xD:
    case 0xE:
    case 0xF:
    case 0x20:
    case 0x28:
        if (ptarg)
        {
            ppoint = ptarg->GetLocationOnReference();
            return ppoint;
        }
        break;
    case 0x1D:
        ppoint = apActor->GetLocationOnReference();
        return ppoint;
    }
    ppoint = apActor->GetLocationOnReference();
    return ppoint;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00646E60 XB1.2.1 0x823EE120 PC1.2 0x00646A80 PC1.1 0x00631E90 PC1.0 0x006320D0 XB1.0 ?.
TESObjectCELL* LowProcess::GetCurrentDestinationCell(Actor* apActor)
{
    TESObjectCELL* pCell = 0;
    TESPackage* current = pCurrentPackage;
    if (!current)
        return pCell;
    switch (Procedure_Action[current->ePROCEDURE_TYPE][iCurrentProcedureIndex])
    {
    case 0:
    case 4:
    case 5:
    case 7:
        return current->GetPackageLocation() ? current->GetLocationCell(apActor) : apActor->GetParentCell();
    case 1:
    case 2:
    case 3:
    case 6:
    case 8:
    case 0xD:
    case 0xE:
    case 0xF:
    case 0x20:
    {
        TESObjectREFR* ref = pTarget;
        if (!ref)
            ref = apActor;
        pCell = ref->GetParentCell();
        break;
    }
    case 0x1D:
    case 0x2C:
        pCell = apActor->GetParentCell();
        break;
    }
    return pCell;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00646F00 XB1.2.1 0x823EE2A8 PC1.2 0x00646B20 PC1.1 0x00631F30 PC1.0 0x00632170 XB1.0 ?.
TESWorldSpace* LowProcess::GetCurrentDestinationWorldSpace(Actor* apActor)
{
    TESWorldSpace* pWorld = 0;
    TESPackage* ppack = pCurrentPackage;
    if (!ppack)
        return pWorld;
    switch (Procedure_Action[ppack->ePROCEDURE_TYPE][iCurrentProcedureIndex])
    {
    case 0:
    case 4:
    case 5:
    case 7:
        return ppack->GetPackageLocation() ? ppack->GetLocationWorld(apActor) : apActor->GetWorldSpace();
    case 1:
    case 2:
    case 3:
    case 6:
    case 8:
    case 0xD:
    case 0xE:
    case 0xF:
    case 0x20:
    {
        TESObjectREFR* ref = pTarget;
        if (!ref)
            ref = apActor;
        pWorld = ref->GetWorldSpace();
        break;
    }
    case 0x1D:
    case 0x2C:
        pWorld = apActor->GetWorldSpace();
        break;
    }
    return pWorld;
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006436E0 XB1.2.1 0x823E9CE0 PC1.2 0x006432F0 PC1.1 0x00630990 PC1.0 0x00630BB0 XB1.0 ?.
void LowProcess::Update(MobileObject* apRef, float afTimeDelta)
{
    if (apRef)
    {
        Actor* apActor = dynamic_cast<Actor*>((MobileObject*)apRef);
        if (apActor)
        {
            if (afTimeDelta > 3600.0f)
                UpdateMissedPackages(apRef, 1);
            apActor->Process(0.0f);
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00646FA0 XB1.2.1 0x823EE418 PC1.2 0x00646BC0 PC1.1 0x00631FD0 PC1.0 0x00632210 XB1.0 ?.
float LowProcess::GetCurrentDestinationRadius(Actor* apActor)
{
    float result = 128.0f;
    TESPackage* current = pCurrentPackage;
    if (!current)
        return result;
    switch (Procedure_Action[current->ePROCEDURE_TYPE][iCurrentProcedureIndex])
    {
    case 0:
        if (current->GetPackageLocation())
            result = current->GetRadiusofPackage(apActor, 1);
        break;
    case 1:
    case 2:
    case 3:
    case 8:
    case 0xE:
    case 0xF:
        if (current->GetPackageTarget())
            result = current->GetRadiusofPackage(apActor, 2);
        break;
    case 6:
    case 7:
    case 0xD:
    case 0x20:
        if (current->GetPackageTarget())
            result = current->GetRadiusofPackage(apActor, 2);
        break;
    }
    return result;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00647060 XB1.2.1 0x823EE548 PC1.2 0x00646C80 PC1.1 0x00632090 PC1.0 0x006322D0 XB1.0 ?.
UInt16 LowProcess::GetSaveSize(UInt32 aiFlags, MobileObject* pmob)
{
    UInt16 isize = BaseProcess::GetSaveSize(aiFlags, pmob);
    UInt16 base = isize;
    if (pSaveLoadGame->UseSaveGameBlocks())
        isize += 6;
    isize += 0xB;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x34)
        isize += 1;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x37)
        isize += 1;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x4B)
        isize += 4;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x4F)
        isize += 8;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x56)
        isize += 4;
    isize += 8;
    if (aiFlags & CHANGE_ACTOR_GAME_MODIFIERS)
        isize += pGameModifiers.GetSaveSize();
    if (pSaveLoadGame->GetCurrentVersion() >= 0x74)
        isize += 4;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x76)
        isize += 1;
    LOG_SAVE_SIZE(isize - base, OBLIVION_SRC_LINE(0xED8, 0xECB, 0xECB), ".\\AI\\LowProcess.cpp");
    return isize;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00645500 XB1.2.1 0x823EB3D0 PC1.2 0x00645120 PC1.1 0x00634B50 PC1.0 0x00634DA0 XB1.0 ?.
void LowProcess::ClearObjectFromAquireList(TESObjectREFR* apRef)
{
    ObjectstoAquire* pobj = (ObjectstoAquire*)pAquireObject;
    if (pobj && pobj->pRef == apRef)
    {
        ::operator delete(pobj);
        pAquireObject = 0;
    }
    pobj = (ObjectstoAquire*)pSavedAquireObject;
    if (pobj && pobj->pRef == apRef)
    {
        ::operator delete(pobj);
        pSavedAquireObject = 0;
    }
    for (BSSimpleList<ObjectstoAquire*>* plist = &ObjectList; plist && plist->GetItem();)
    {
        pobj = (ObjectstoAquire*)plist->m_item;
        if (pobj->pRef == apRef)
        {
            ObjectList.Remove(pobj);
            ::operator delete(pobj);
            plist = &ObjectList;
        }
        else
            plist = plist->m_pkNext;
    }
    TESObjectREFR* pref = (TESObjectREFR*)apRef;
    if (pGenericLocation == pref)
        pGenericLocation = 0;
    BSSimpleList<TESObjectREFR*>* plist = &GenericLocationsList;
    BSSimpleList<TESObjectREFR*>* plastlist = 0;
    while (plist && plist->GetItem())
    {
        if (plist->m_item == apRef)
        {
            if (plastlist)
            {
                plastlist->Remove(plist->m_item);
                plist = plastlist->m_pkNext;
            }
            else
                plist->RemoveHead();
        }
        else
        {
            plastlist = plist;
            plist = plist->m_pkNext;
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006455F0 XB1.2.1 0x823EB520 PC1.2 0x00645210 PC1.1 0x00634C40 PC1.0 0x00634E90 XB1.0 ?.
void LowProcess::ClearObjectFromAquireList(UInt32 aID)
{
    ObjectstoAquire* pobj = (ObjectstoAquire*)pAquireObject;
    if (pobj && pobj->pRef->GetFormID() == aID)
    {
        ::operator delete(pobj);
        pAquireObject = 0;
    }
    pobj = (ObjectstoAquire*)pSavedAquireObject;
    if (pobj && pobj->pRef->GetFormID() == aID)
    {
        ::operator delete(pobj);
        pSavedAquireObject = 0;
    }
    for (BSSimpleList<ObjectstoAquire*>* plist = &ObjectList; plist && plist->GetItem();)
    {
        pobj = (ObjectstoAquire*)plist->m_item;
        if (pobj->pRef->GetFormID() == aID)
        {
            ObjectList.Remove(pobj);
            ::operator delete(pobj);
            plist = &ObjectList;
        }
        else
            plist = plist->m_pkNext;
    }
    if (pGenericLocation && ((TESObjectREFR*)pGenericLocation)->GetFormID() == aID)
        pGenericLocation = 0;
    BSSimpleList<TESObjectREFR*>* plist = &GenericLocationsList;
    BSSimpleList<TESObjectREFR*>* plastlist = 0;
    while (plist && plist->GetItem())
    {
        if (((TESObjectREFR*)plist->m_item)->GetFormID() == aID)
        {
            if (plastlist)
            {
                plastlist->Remove(plist->m_item);
                plist = plastlist->m_pkNext;
            }
            else
                plist->RemoveHead();
        }
        else
        {
            plastlist = plist;
            plist = plist->m_pkNext;
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006471A0 XB1.2.1 0x823EE6B0 PC1.2 0x00646DC0 PC1.1 0x006321A0 PC1.0 0x006323E0 XB1.0 ?.
void LowProcess::SaveGame(UInt32 aiFlags, MobileObject* pmob)
{
    BaseProcess::SaveGame(aiFlags, pmob);
    SAVE_BLOCK_BEGIN_LOG();
    pSaveLoadGame->SaveGameData(&fHourLastProcessed, 4);
    pSaveLoadGame->SaveGameData(&iDateLastProcessed, 4);
    pSaveLoadGame->SaveGameData(&bActivatedPackTarget, 1);
    pSaveLoadGame->SaveGameData(&bCompleteAction, 1);
    pSaveLoadGame->SaveGameData(&bLockedLocation, 1);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x34)
        pSaveLoadGame->SaveGameData(&bAlert, 1);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x37)
        pSaveLoadGame->SaveGameData(&bFollower, 1);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x4B)
        pSaveLoadGame->SaveGameData(&fEssentialDownTimer, 4);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x4F)
    {
        pSaveLoadGame->SaveGameData(&fFadeDelayTimer, 4);
        UInt32 iitemBeingUsedID = 0;
        if (pItemBeingUsed)
            iitemBeingUsedID = pItemBeingUsed->GetFormID();
        pSaveLoadGame->SaveNumericID(&iitemBeingUsedID, 4);
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x56)
        pSaveLoadGame->SaveGameData(&iNumberItemsActivate, 4);
    UInt32 itargetID = 0;
    if (pTarget && !pAquireObject)
        itargetID = pTarget->GetFormID();
    pSaveLoadGame->SaveNumericID(&itargetID, 4);
    UInt32 ilocationID = 0;
    if (pGenericLocation)
        ilocationID = ((TESForm*)pGenericLocation)->GetFormID();
    pSaveLoadGame->SaveNumericID(&ilocationID, 4);
    if (aiFlags & CHANGE_ACTOR_GAME_MODIFIERS)
        pGameModifiers.SaveGame();
    if (pSaveLoadGame->GetCurrentVersion() >= 0x74)
        pSaveLoadGame->SaveGameData(&fDeathTime, 4);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x76)
        pSaveLoadGame->SaveGameData(&bCombatAggresson, 1);
    SAVE_BLOCK_END(OBLIVION_SRC_LINE(0xF2B, 0xF1E, 0xF1E), ".\\AI\\LowProcess.cpp");
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00643810 XB1.2.1 0x823EEE70 PC1.2 0x00643430 PC1.1 0x006328B0 PC1.0 0x00632AF0 XB1.0 ?.
void LowProcess::InitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags, MobileObject* pmob)
{
    BaseProcess::InitLoadGame(aiFlags, aiOldFlags, pmob);
    UInt32 itargetID = (UInt32)(uintptr_t)pTarget;
    if (itargetID)
    {
        pTarget = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(itargetID));
        if (pTarget)
            pTarget->SetTargeted(1);
    }
    UInt32 ilocationID = (UInt32)(uintptr_t)pGenericLocation;
    if (ilocationID)
        pGenericLocation = (TESObjectREFR*)dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(ilocationID));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006478E0 XB1.2.1 0x823EEF00 PC1.2 0x00647500 PC1.1 0x00635A10 PC1.0 0x00635C60 XB1.0 ?.
void LowProcess::Revert(UInt32 aiFlags, MobileObject* pmob)
{
    BaseProcess::Revert(aiFlags, pmob);
    if (pSaveLoadGame->GetRevertBefore())
    {
        if (pPathSystem)
            delete pPathSystem;
        pPathSystem = 0;
        iNumberItemsActivate = 0;
        for (BSSimpleList<ObjectstoAquire*>* list = &ObjectList; list->m_pkNext || list->m_item;)
        {
            ObjectstoAquire* pobj = list->m_item;
            list->Remove(pobj);
            if (pobj)
                ::operator delete(pobj);
        }
        GenericLocationsList.RemoveAll();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        pAquireObject = 0;
        pSavedAquireObject = 0;
        bLockedLocation = 0;
        pTarget = 0;
        pGenericLocation = 0;
        iDateLastProcessed = 0;
        bActivatedPackTarget = 0;
        bCompleteAction = 0;
        bAlert = 0;
        bFollower = 0;
        fEssentialDownTimer = 0.0f;
        pItemBeingUsed = 0;
        fFadeDelayTimer = 0.0f;
        fDeathTime = 0.0f;
        bCombatAggresson = 0;
        fHourLastProcessed = -1.0f;
#else
        fHourLastProcessed = -1.0f;
        fEssentialDownTimer = 0.0f;
        pAquireObject = 0;
        fFadeDelayTimer = 0.0f;
        pSavedAquireObject = 0;
        bLockedLocation = 0;
        fDeathTime = 0.0f;
        pTarget = 0;
        pGenericLocation = 0;
        iDateLastProcessed = 0;
        bActivatedPackTarget = 0;
        bCompleteAction = 0;
        bAlert = 0;
        bFollower = 0;
        pItemBeingUsed = 0;
        bCombatAggresson = 0;
#endif
    }
    if (aiFlags & CHANGE_ACTOR_GAME_MODIFIERS)
        pGameModifiers.Revert();
}

// Clears the target and frees the queued lists.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006479C0 XB1.2.1 0x823EF058 PC1.2 0x006475E0 PC1.1 0x00635AE0 PC1.0 0x00635D30 XB1.0 ?.
void LowProcess::ClearCurrentDataforProcess(Actor* apActor)
{
    SetCurrentActionComplete(0);
    SetTargetActivated(0);
    pTarget = 0;
    pGenericLocation = 0;
    if (pAquireObject)
    {
        ObjectList.Remove((ObjectstoAquire*)pAquireObject);
        if (pAquireObject)
            ::operator delete((void*)pAquireObject);
        pAquireObject = 0;
    }
    if (pSavedAquireObject)
    {
        ObjectList.Remove((ObjectstoAquire*)pSavedAquireObject);
        if (pSavedAquireObject)
            ::operator delete((void*)pSavedAquireObject);
        pSavedAquireObject = 0;
    }
    BSSimpleList<ObjectstoAquire*>* list = &ObjectList;
    while (list->m_pkNext || list->m_item)
    {
        ObjectstoAquire* pobj = list->m_item;
        if (pobj)
            ::operator delete(pobj);
        list->Remove(pobj);
    }
    GenericLocationsList.RemoveAll();
}

// Updates a package that acts on the target.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00647A80 XB1.2.1 0x823EF168 PC1.2 0x006476A0 PC1.1 0x00632930 PC1.0 0x00632B70 XB1.0 ?.
void LowProcess::ProcessAmbushWait(Actor* apActor)
{
    TESPackage* pPack = GetPackageThatIsRunning();
    if (!pTarget || pTarget->GetDisabled())
    {
        AddToProcedureIndexRunning(apActor, 2);
        return;
    }
    if (pTarget->GetDelete())
    {
        pPack->SetNeverRun(pTarget, 1);
        AddToProcedureIndexRunning(apActor, 2);
        return;
    }
    if (pTarget->IsDead(1) && !pAquireObject)
    {
        pPack->SetNeverRun(pTarget, 1);
        apActor->InitiateDeadReaction((Actor*)pTarget);
        return;
    }
    if (!pPack->IsActorAtLocation(apActor, 0, -1.0f))
    {
        AddToProcedureIndexRunning(apActor, -1);
        return;
    }
    float fdistanceref = apActor->GetDistanceFromReference(pTarget, 0);
    if (fdistanceref == 3.402823466e+38F)
        return;
    SInt32 idistance = (SInt32)pTarget->GetDistanceFromPoint(pPack->GetLocationCoord(apActor));
    if ((UInt32)idistance <= pPack->GetLocationRadius())
        AddToProcedureIndexRunning(apActor, 1);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00648120 XB1.2.1 0x823EFB18 PC1.2 0x00647D40 PC1.1 0x00632A50 PC1.0 0x00632C90 XB1.0 ?.
void LowProcess::AddToProcedureIndexRunning(Actor* apActor, SInt32 ainumb)
{
    iCurrentProcedureIndex += ainumb;
    TESPackage* pPack = pCurrentPackage;
    if ((SInt32)this->iCurrentProcedureIndex < 0)
        this->iCurrentProcedureIndex = 0;
    if (pPack)
    {
        PACKAGE_PROCEDURE_TYPE index = pPack->ePROCEDURE_TYPE;
        SInt32 irange = Procedure::GetProcedureCount(index);
        if ((SInt32)GetProcedureIndexPackingRunning() >= irange)
        {
            SetProcedureIndexRunning(irange - 1);
            UInt32 procedure = pPack->ePROCEDURE_TYPE;
            if (Procedure_Action[procedure][GetProcedureIndexPackingRunning()] == 0x2C)
                Script::SetActionFlag(pPack, apActor->GetExtra(), 0x400);
        }
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00643890 XB1.2.1 0x823F0B38 PC1.2 0x006434B0 PC1.1 0x00632AD0 PC1.0 0x00632D10 XB1.0 ?.
void LowProcess::SetTarget(TESObjectREFR* apRef)
{
#ifdef VIBLIVION
    if (apRef && !(pDataHandler && pDataHandler->GetClearingData()))
        apRef->SetTargeted(true);
#else
    if (apRef)
        apRef->SetTargeted(true);
#endif
    pTarget = apRef;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00629320 XB1.2.1 0x823E46E0 PC1.2 0x00629110 PC1.1 0x0061B9A0 PC1.0 0x0061BC20 XB1.0 ?.
void LowProcess::SetDeathTime(float afDeathTime)
{
    fDeathTime = afDeathTime;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006438B0 XB1.2.1 0x823F0B58 PC1.2 0x006434D0 PC1.1 0x00632AF0 PC1.0 0x00632D30 XB1.0 ?.
void LowProcess::ProcessSummonCreatureDefend(Actor* apActor)
{
    ProcessFollow(apActor, 0, -1, 0);
}

// GLOBAL PC1.2.1 0x00B36C68 XB1.2.1 ? PC1.2 0x00B36C68 PC1.1 0x00AF5A58 PC1.0 0x00ADCBD8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fCombatRoundAmount;

// Runs a few rounds of combat between the actor and its target.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00645710 XB1.2.1 0x823EB6D0 PC1.2 0x00645330 PC1.1 0x00631130 PC1.0 0x00631350 XB1.0 ?.
void LowProcess::ProcessCombat(Actor* apActor)
{
    if (!pTarget)
        SetTargetForPackage(apActor);
    if (pTarget)
    {
        if (!pCurrentPackage->IsActorAtRefTarget(apActor))
        {
            ProcessFollow(apActor, 0, -1, 0);
            return;
        }
    }
    if (pTarget == pPlayer && pPlayer->IsSleepingorResting() && !pPlayer->btransporting)
    {
        pPlayer->SetSleeping(0, true);
        AddToProcedureIndexRunning(apActor, -1);
        return;
    }
    SInt32 inumber = (SInt32)(fCombatRoundAmount.uValue.f * 4.0f);
    bool bflag = false;
    Actor* ptarget = 0;
    if (inumber)
    {
        do
        {
            if (apActor->IsDead(0))
                break;
            apActor->PerformOneRoundofCombat();
            if (!apActor->IsInCombat(1))
                break;
            ptarget = dynamic_cast<Actor*>(pTarget);
            ptarget->SetCurrentTarget(apActor);
            if (ptarget && !ptarget->IsDead(0))
            {
                if (!ptarget->IsInCombat(1))
                    ptarget->GetCurrentAIProcess()->EnterCombat(ptarget, apActor, 0, 0, 0, 0, 0, 0, 0, 1);
                ptarget->PerformOneRoundofCombat();
                bflag = true;
            }
        } while (--inumber);
    }
    if (bflag)
        ptarget->GetCurrentAIProcess()->ComputeLastTimeProcessed();
}

// Decides whether the actor fights the criminals of its alarm package.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006458A0 XB1.2.1 0x823EB978 PC1.2 0x006454C0 PC1.1 0x00634D40 PC1.0 0x00634F90 XB1.0 ?.
void LowProcess::ProcessAlarm(Actor* apActor)
{
    AlarmPackage* ppack = dynamic_cast<AlarmPackage*>(pCurrentPackage);
    if (!ppack)
        return;
    if (!apActor->GetClass()->IsGuard())
    {
        bool bcombatflag = false;
        for (BSSimpleList<Crime*>* plist = ppack->GetCrimeList(); plist && plist->GetItem(); plist = plist->m_pkNext)
        {
            if (bcombatflag)
                break;
            Crime* pcrime = plist->m_item;
            Actor* pcriminal = pcrime->GetCriminal();
            if ((SInt32)pcrime->GetCrimeType() <= TESPackage::CRIME_TYPE_TRESPASS)
            {
                if (AiFormulas::WantsEngageCombat(apActor->GetDisposition(pcriminal), 0, apActor->GetActorValue(ActorValue::AGGRESSION),
                        apActor->GetDistanceFromReference(pcriminal, false), 0, 0, 0, 100) > 0)
                    bcombatflag = true;
            }
        }
        if (bcombatflag)
        {
            ProcessFollow(apActor, 0, -1, 0);
            EnterCombat(apActor, 0, 0, 0, 0, 0, 0, 0, 0, 1);
        }
        else
            AddToProcedureIndexRunning(apActor, 3);
    }
    else
    {
        AddToProcedureIndexRunning(apActor, 1);
        ProcessPursue(apActor, 0, 1, -1);
        if (apActor->GetDistanceFromReference(pPlayer, false) > 3500.0f && pPlayer->GetWorldSpace()
            && pPlayer->GetWorldSpace() == apActor->GetWorldSpace())
            apActor->EndInterruptPackage();
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00646A80 XB1.2.1 0x823EDB10 PC1.2 0x006466A0 PC1.1 0x00635860 PC1.0 0x00635AB0 XB1.0 ?.
bool LowProcess::EvaluateGenericLocation(TESObjectREFR* apRef, intptr_t aiFilterData)
{
    Actor* pActor = (Actor*)aiFilterData;
    if (!apRef || apRef == pActor || apRef->GetDelete() || apRef->GetTemporary() || apRef->GetDisabled())
        return false;
    if (!pActor)
        return true;
    BaseProcess* base = pActor->GetCurrentAIProcess();
    LowProcess* pProcess = dynamic_cast<LowProcess*>(base);
    if (!pProcess)
        return true;
    if (pProcess->eFormType && TESPackage::FormMatchesPackageObjectType(apRef->GetObjectReference(), (PACKAGE_OBJECT_TYPE)pProcess->eFormType))
    {
        if (!apRef->IsDead(false))
        {
            apRef->SetTargeted(true);
            pProcess->TempLocList.Append(apRef);
        }
    }
    else if (pProcess->pObjectForLocation && pProcess->pObjectForLocation == apRef->GetObjectReference())
    {
        if (!apRef->IsDead(false))
        {
            apRef->SetTargeted(true);
            pProcess->TempLocList.Append(apRef);
        }
    }
    else if (!pProcess->eFormType && !pProcess->pObjectForLocation)
    {
        apRef->SetTargeted(true);
        pProcess->TempLocList.Append(apRef);
    }
    if ((apRef->IsActor() && apRef != pPlayer) || apRef->GetObjectReference()->GetFormType() == CONT_ID)
    {
        SInt32 iamount = apRef->GetInventoryCount(false);
        for (SInt32 i = 0; i < iamount; i++)
        {
            ItemChange* pitem = apRef->GetInventoryItem(i, false);
            if (!pitem)
                continue;
            if (!pitem->GetWorn(false))
            {
                if ((pProcess->eFormType && TESPackage::FormMatchesPackageObjectType(pitem->GetContainerObject(), (PACKAGE_OBJECT_TYPE)pProcess->eFormType)) || pProcess->pObjectForLocation == pitem->GetContainerObject()
                    || (!pProcess->eFormType && !pProcess->pObjecttoAquire && !pProcess->pObjectForLocation))
                {
                    apRef->SetTargeted(true);
                    pProcess->TempLocList.Append(apRef);
                }
            }
            delete pitem;
        }
    }
    return false;
}

// GLOBAL PC1.2.1 0x00B368E8 XB1.2.1 0x82A718B4 PC1.2 0x00B368E8 PC1.1 0x00AF5E48 PC1.0 0x00ADCC18 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIAcquireObjectDistance;

// Picks the next object of the package location to use.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00649190 XB1.2.1 0x823E6950 PC1.2 0x00648DB0 PC1.1 0x00636EF0 PC1.0 0x00637160 XB1.0 ?.
void LowProcess::SetLocationForPackage(Actor* apActor)
{
    if (!pCurrentPackage)
        return;
    if (!pCurrentPackage->GetPackageLocation())
        return;
    PackageLocation* pLoc = pCurrentPackage->GetPackageLocation();
    if (!pLoc->GetLocType())
    {
        pGenericLocation = (TESObjectREFR*)pLoc->GetLocReference();
        return;
    }
    if (!pLoc->IsLocationGeneric())
        return;
    if (pCurrentPackage->GetMustComplete())
    {
        if (GenericLocationsList.IsEmpty())
        {
            TESObjectCELL* pCell = apActor->GetParentCell();
            NiPoint3 pointB = apActor->GetLocationOnReference();
            PACK_LOC_TYPE etype = pLoc->GetLocType();
            if (etype == 4)
            {
                pObjectForLocation = (TESBoundObject*)pLoc->GetLocObject();
                eFormType = POTYPE_NONE;
            }
            else if (etype == 5)
            {
                pObjectForLocation = 0;
                eFormType = pLoc->GetLocObjectType();
            }
            pDataHandler->EnumReferencesCloseToPoint(pCell, pointB, *fAIAcquireObjectDistance.GetFloatPtr(), apActor->GetLocationOnReference(),
                                       *fAIAcquireObjectDistance.GetFloatPtr(), EvaluateGenericLocation, (intptr_t)apActor);
            eFormType = POTYPE_NONE;
            pObjectForLocation = 0;
            BSSimpleList<TESObjectREFR*>* plist = &TempLocList;
            while (plist && plist->GetItem())
            {
                GenericLocationsList.AddHead(plist->GetItem());
                plist->RemoveHead();
            }
        }
        if (!(&GenericLocationsList)->IsEmpty())
        {
            pGenericLocation = (TESObjectREFR*)(&GenericLocationsList)->m_item;
            (&GenericLocationsList)->RemoveHead();
        }
        else
            AddToProcedureIndexRunning(apActor, 1);
        return;
    }
    AddToProcedureIndexRunning(apActor, 1);
}

// Runs a package that acts on its target.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006440B0 XB1.2.1 0x823E7000 PC1.2 0x00643CD0 PC1.1 0x00630260 PC1.0 0x00630480 XB1.0 ?.
void LowProcess::ProcessAquire(Actor* apActor)
{
    PackageTarget* pPackTarget = 0;
    if (!pTarget)
        SetTargetForPackage(apActor);
    if (pTarget)
    {
        pPackTarget = pCurrentPackage->GetPackageTarget();
        if (pCurrentPackage->GetPackType() == 8)
        {
            ENUM_FORM_ID etype = (ENUM_FORM_ID)pTarget->GetObjectReference()->GetFormType();
            switch (etype)
            {
            case LIGH_ID:
            {
                TESObjectLIGH* plight = dynamic_cast<TESObjectLIGH*>(static_cast<TESBoundObject*>(pTarget->GetObjectReference()));
                if (!plight || plight->GetCanCarry())
                    return;
                AddToProcedureIndexRunning(apActor, 1);
                return;
            }
            case ACTI_ID:
            case CONT_ID:
            case DOOR_ID:
            case STAT_ID:
            case GRAS_ID:
            case TREE_ID:
            case FLOR_ID:
            case FURN_ID:
            case NPC__ID:
            case CREA_ID:
            case LVLC_ID:
            case ACHR_ID:
            case ACRE_ID:
                AddToProcedureIndexRunning(apActor, 1);
                return;
            }
        }
    }
    if ((pPackTarget && pPackTarget->GetTargReference()) || pCurrentPackage->GetMustComplete())
    {
        SInt32 ainumb = 1;
        if (pCurrentPackage->GetPackageTarget() && pCurrentPackage->GetPackageTarget()->GetTargValue())
            ainumb = pCurrentPackage->GetPackageTarget()->GetTargValue();
        if (CheckIfHasObject(apActor, ainumb))
        {
            if (!pCurrentPackage->IsActorAtLocation(apActor, false, -1.0f) && pCurrentPackage->GetPackType() == 3)
                SetProcedureIndexRunning(0);
            else if (pCurrentPackage->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_EXPLORE_AQUIRE_GENERIC && !pCurrentPackage->GetPackageSchedule()->GetDuration())
                AddToProcedureIndexRunning(apActor, 2);
            else
                AddToProcedureIndexRunning(apActor, 1);
            if (pCurrentPackage->GetPackType() == 2)
                ProcessEscort(apActor);
        }
        else if ((SInt32)apActor->GetCurrentProccesType() < PROCESS_TYPE_MIDDLE_LOW)
            ProcessActivateOneHour(apActor, 3600.0f);
        else
            ProcessActivate(apActor, true);
        return;
    }
    if (pCurrentPackage->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_EXPLORE_AQUIRE_GENERIC)
        AddToProcedureIndexRunning(apActor, 2);
    else
        AddToProcedureIndexRunning(apActor, 1);
}

// GLOBAL PC1.2.1 0x00B36A80 XB1.2.1 0x82A71A4C PC1.2 0x00B36A80 PC1.1 0x00AF5E68 PC1.0 0x00ADCCD8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iNumberActorsAllowedToFollowPlayer;

// Moves the actor towards the package location.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00644B10 XB1.2.1 0x823E7F38 PC1.2 0x00644730 PC1.1 0x006306F0 PC1.0 0x00630910 XB1.0 ?.
void LowProcess::ProcessFollow(Actor* apActor, bool abflag, SInt32 emovemode, bool abpursuit)
{
    if (pCurrentPackage && (pCurrentPackage->GetWaiting()))
    {
        if (pPlayer->IsPlayerFollower(apActor) || pPlayer->GetNumberOfFollowers() >= iNumberActorsAllowedToFollowPlayer.uValue.i)
            return;
        this->pCurrentPackage->SetWaiting(false);
    }
    bool bMove = false;
    if (pTarget || (SetTargetForPackage(apActor), pTarget))
    {
        if (!pCurrentPackage->GetPackageLocation() || !pCurrentPackage->IsActorAtLocation(apActor, false, -1.0f) || pCurrentPackage->GetPackType() != 1)
            bMove = true;
    }
    if (!bMove)
    {
        AddToProcedureIndexRunning(apActor, 1);
        if (pCurrentPackage->GetIsCreated())
        {
            TESPackage* pfollow = pCurrentPackage;
            pCurrentPackage = 0;
            if (pfollow)
                delete pfollow;
            CheckforNewPackage(apActor, false);
            return;
        }
    }
    TESGlobal* ptimescale = (TESGlobal*)TESForm::GetFormByNumericID(0x3A);
    float fhour = appCalendar.GetHour();
    if (fhour < apActor->GetLastTimeProcessed())
        fhour += 24.0f;
    float ftimedelta = fhour - apActor->GetLastTimeProcessed();
    float scale = ptimescale->GetValue();
    float distance = pCurrentPackage->GetRadiusofPackage(apActor, 2);
    if (!pTarget)
        return;
    if (apActor->GetDistanceFromReference(pTarget, false) > distance)
    {
        TESObjectREFR* target = pTarget;
        MoveActorTowardsGoalTimeDelta(apActor, target->GetLocationOnReference(), pTarget->GetParentCell(), target->GetWorldSpace(), ftimedelta * (3600.0f / scale), distance);
    }
}

// GLOBAL PC1.2.1 0x00B36A60 XB1.2.1 ? PC1.2 0x00B36A60 PC1.1 0x00AF5C38 PC1.0 0x00ADCE28 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iCrimeGoldAttackMin;

// Moves the actor towards the package location.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00644910 XB1.2.1 0x823E7C50 PC1.2 0x00644530 PC1.1 0x00630520 PC1.0 0x00630740 XB1.0 ?.
void LowProcess::ProcessFlee(Actor* apActor)
{
    if (!pCurrentPackage->IsActorAtLocation(apActor, false, -1.0f))
    {
        if (!pPathSystem)
        {
            if (!SetupPathFinding(apActor, this->pCurrentPackage->GetLocationCoord(apActor), this->pCurrentPackage->GetLocationCell(apActor), this->pCurrentPackage->GetLocationWorld(apActor)))
                return;
        }
        TESGlobal* ptimescale = (TESGlobal*)TESForm::GetFormByNumericID(0x3A);
        float fhour = appCalendar.GetHour();
        if (fhour < apActor->GetLastTimeProcessed())
            fhour += 24.0f;
        float ftimedelta = fhour - apActor->GetLastTimeProcessed();
        float scale = ptimescale->GetValue();
        MoveActorTowardsGoalTimeDelta(apActor, pCurrentPackage->GetLocationCoord(apActor), pCurrentPackage->GetLocationCell(apActor), pCurrentPackage->GetLocationWorld(apActor), ftimedelta * (3600.0f / scale), pCurrentPackage->GetRadiusofPackage(apActor, 1));
    }
    else
        apActor->EndInterruptPackage();
}

// Starts a created package that follows the target.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00646020 XB1.2.1 0x823EC528 PC1.2 0x00645C40 PC1.1 0x00634EC0 PC1.0 0x00635110 XB1.0 ?.
bool LowProcess::EnterCombat(Actor* apActor, Actor* apTarget, bool absendalarm, bool abfleeing, bool abForceFlee, bool abIsAggressor, char acTeam, bool bforcecombat, bool bIgnoreDefensivepackage, bool abCastSpell)
{
    TESPackage* ppack = new TESPackage;
    ppack->SetPackType(PTYPE_COMBAT_LOW);
    ppack->SetMustReachLocation(true);
    ppack->SetMustComplete(true);
    PackageLocation* ploc = new PackageLocation;
    ploc->SetLocType(PLT_REFERENCE);
    ploc->SetLocReference((TESObjectREFR*)apTarget);
    ppack->SetPackageLocation(ploc);
    delete ploc;
    PackageTarget* pnew = new PackageTarget;
    ppack->SetPackageTarget(pnew);
    delete pnew;
    ppack->ePROCEDURE_TYPE = PACKAGE_PROCEDURE_COMBAT_NOT_IN_HIGH;
    ppack->GetPackageTarget()->SetTargType(PTT_REFERENCE);
    ppack->GetPackageTarget()->SetTargReference((TESObjectREFR*)apTarget);
    ppack->GetPackageTarget()->SetTargValue(0x5A);
    SetIsAggressor(abIsAggressor);
    Actor* actor = (Actor*)apActor;
    if (actor->GetCurrentPackage())
    {
        BaseProcess* process = actor->GetCurrentAIProcess();
        actor->GetExtra()->SetPackageExtra(actor->GetCurrentPackage(), process->GetProcedureIndexPackingRunning(), process->GetTarget(), process->GetCurrentActionComplete(), process->IsTargetActivated());
    }
    actor->PutCreatedPackage(ppack, false, true);
    if (abfleeing)
        actor->GetCurrentAIProcess()->AddToProcedureIndexRunning(actor, 1);
    return true;
}

// Confronts the target about its crime gold.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00646200 XB1.2.1 0x823EC7C0 PC1.2 0x00645E20 PC1.1 0x00631860 PC1.0 0x00631A80 XB1.0 ?.
void LowProcess::ProcessPursue(Actor* apActor, bool abNewpackage, bool abInterateIndex, SInt32 emovemode)
{
    if (!pTarget)
        SetTargetForPackage(apActor);
    Actor* ptarg = (Actor*)pTarget;
    if (!ptarg)
    {
        AddToProcedureIndexRunning(apActor, 1);
        return;
    }
    if ((SInt32)ptarg->GetCurrentProccesType() < PROCESS_TYPE_MIDDLE_HIGH && !apActor->IsAlarmed())
    {
        AddToProcedureIndexRunning(apActor, 2);
        ptarg->RemoveFleeTarget(apActor);
    }
    if (apActor->GetDistanceFromReference(pTarget, false) > 200.0f)
    {
        ProcessFollow(apActor, 0, emovemode, 1);
        return;
    }
    if (!apActor->IsActoraGuard() || pCurrentPackage->GetPackType() == 0xD)
    {
        AddToProcedureIndexRunning(apActor, 1);
        return;
    }
    Character* pchar = dynamic_cast<Character*>(pTarget);
    if (pchar)
    {
        if (pchar->GetCrimeGold() >= iCrimeGoldAttackMin.uValue.i)
        {
            EnterCombat(apActor, pchar, 0, 0, 0, 0, 0, 0, 0, 1);
            return;
        }
        if (pchar->GetGoldAmount() >= pchar->GetCrimeGold())
        {
            pchar->PayGoldToActor(apActor, (SInt32)pchar->GetCrimeGold());
            pchar->ModCrimeGold(pchar->GetCrimeGold() * -1.0f);
            AddToProcedureIndexRunning(apActor, 2);
            ptarg->RemoveFleeTarget(apActor);
            return;
        }
    }
    AddToProcedureIndexRunning(apActor, 2);
    ptarg->RemoveFleeTarget(apActor);
    EnterCombat(apActor, pchar, 0, 0, 0, 0, 0, 0, 0, 1);
}

// Whether paths are built in the background.
// GLOBAL PC1.2.1 0x00B15800 XB1.2.1 0x82A75108 PC1.2 0x00B15800 PC1.1 0x00AFE9AC PC1.0 0x00AE512C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bUseBackgroundPathing;

// Takes over the state of the process being replaced.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00643520 XB1.2.1 0x823E59A0 PC1.2 0x00643130 PC1.1 0x0062FE40 PC1.0 0x00630080 XB1.0 ?.
void LowProcess::LowCopy(LowProcess* apProcess)
{
    SetLastTimeProcessed(apProcess->GetLastTimeProcessed());
    pCurrentPackage = apProcess->pCurrentPackage;
    apProcess->pCurrentPackage = 0;
    this->fPackageStartTime = apProcess->fPackageStartTime;
    bAlert = apProcess->bAlert;
    bCompleteAction = apProcess->GetCurrentActionComplete();
    bActivatedPackTarget = apProcess->IsTargetActivated();
    pAquireObject = apProcess->pAquireObject;
    apProcess->pAquireObject = 0;
    bLockedLocation = apProcess->bLockedLocation;
    fFadeDelayTimer = apProcess->fFadeDelayTimer;
    pItemBeingUsed = apProcess->pItemBeingUsed;
    bCombatAggresson = apProcess->GetIsAggressor();
    if (apProcess->pSavedAquireObject)
    {
        pSavedAquireObject = apProcess->pSavedAquireObject;
        apProcess->pSavedAquireObject = 0;
    }
    if (apProcess->GetPathSystem())
    {
        if (!pPathSystem)
            CreatePathSystem();
        pPathSystem->Copy((PathLow*)apProcess->GetPathSystem());
    }
    iDateLastProcessed = apProcess->GetLastDateProcessed();
    pTarget = apProcess->pTarget;
    this->iCurrentProcedureIndex = apProcess->iCurrentProcedureIndex;
    iNumberItemsActivate = apProcess->iNumberItemsActivate;
    pGameModifiers.SetAllModifiers(&apProcess->pGameModifiers);
    fEssentialDownTimer = apProcess->fEssentialDownTimer;
    fDeathTime = apProcess->fDeathTime;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00648ED0 XB1.2.1 0x823E64D8 PC1.2 0x00648AF0 PC1.1 0x00636C10 PC1.0 0x00636E80 XB1.0 ?.
void LowProcess::SetTargetForPackage(Actor* apActor)
{
    PackageTarget* ptarget = pCurrentPackage->GetPackageTarget();
    if (!pCurrentPackage->GetPackageTarget())
        return;
    if (!ptarget->GetTargType())
    {
        if (!ptarget->GetTargReference())
        {
            SetTarget(0);
            return;
        }
        if (ptarget->GetTargReference()->IsDead(true))
        {
            this->pCurrentPackage->SetNeverRun(pTarget, true);
            return;
        }
        SInt32 etype = (SInt8)pCurrentPackage->GetPackType();
        if (etype > 0 && (etype <= 2 || etype == 7) && pCurrentPackage->IsTargetAnActor())
            pCurrentPackage->SetEscortTargetForPackage(apActor);
        else
            SetTarget(ptarget->GetTargReference());
        if (pTarget && pTarget->GetDelete() && !pTarget->IsActor())
        {
            if ((pTarget->GetExtra()))
                SetTarget((pTarget->GetExtra())->GetReferencePointer());
        }
        return;
    }
    if (!pCurrentPackage->GetMustComplete())
        return;
    if (ObjectList.IsEmpty())
    {
        SInt32 etype = (SInt8)pCurrentPackage->GetPackType();
        if (etype > 0 && (etype <= 2 || etype == 7) && pCurrentPackage->IsTargetAnActor())
            pCurrentPackage->SetEscortTargetForPackage(apActor);
        else
        {
            TESObjectCELL* pCell = apActor->GetParentCell();
            NiPoint3 pointB = apActor->GetLocationOnReference();
            PackageTarget* ppackageTarget = pCurrentPackage->GetPackageTarget();
            UInt32 targetType = ppackageTarget->GetTargType();
            if (targetType == 1)
            {
                pObjecttoAquire = (TESBoundObject*)ppackageTarget->GetTargObject();
                eFormType = POTYPE_NONE;
            }
            else if (targetType == 2)
            {
                pObjecttoAquire = 0;
                eFormType = ppackageTarget->GetTargObjectType();
            }
            pDataHandler->EnumReferencesCloseToPoint(pCell, pointB, fAIAcquireObjectDistance.uValue.f, apActor->GetLocationOnReference(), fAIAcquireObjectDistance.uValue.f, EvaluateReferenceforAquire, (intptr_t)apActor);
            eFormType = POTYPE_NONE;
            pObjecttoAquire = 0;
            EvaluateOrderAquireList(apActor);
            ppackageTarget = pCurrentPackage->GetPackageTarget();
            if (ppackageTarget && ppackageTarget->GetTargType())
                iNumberItemsActivate = ppackageTarget->GetTargValue();
        }
    }
    BSSimpleList<ObjectstoAquire*>* list = &ObjectList;
    if (!list->IsEmpty())
    {
        ObjectstoAquire* entry = (ObjectstoAquire*)list->m_item;
        pAquireObject = (ObjectstoAquire*)entry;
        if (entry->eType == 2)
        {
            if (entry->pRef->IsActor())
                SetTarget(((ObjectstoAquire*)pAquireObject)->pRef);
            else
            {
                TESNPC* pnpc = dynamic_cast<TESNPC*>(((ObjectstoAquire*)pAquireObject)->pRef->GetOwner());
                if (pnpc)
                    SetTarget(g_processManager.GetActorRefInHigh((TESNPC*)pnpc));
            }
        }
        else
            SetTarget(entry->pRef);
        list->Remove((ObjectstoAquire*)pAquireObject);
    }
}

// Makes the target follow the actor with a copy of the package.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00643E30 XB1.2.1 0x823E6C10 PC1.2 0x00643A50 PC1.1 0x0062FFE0 PC1.0 0x00630220 XB1.0 ?.
void LowProcess::CreateFollowforEscort(Actor* apActor, TESPackage* apEscort, bool abCheck)
{
    TESPackage* ppack = 0;
    Actor* pactor = dynamic_cast<Actor*>(pTarget);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (pactor == apActor || !pactor)
#else
    if (pactor == apActor || !pactor || !pactor->GetCurrentAIProcess()) // 1.2 addition
#endif
        return;
    if (!apActor->GetHorse() && apActor->GetSitSleepState())
        apActor->InitiateGetUpPackage();
    ppack = new TESPackage;
    ppack->SetPackType(PTYPE_FOLLOW);
    ppack->SetMustReachLocation(true);
    ppack->SetMustComplete(true);
    ppack->SetPackageLocation(pCurrentPackage->GetPackageLocation());
    ppack->SetPackageTarget(this->pCurrentPackage->GetPackageTarget());
    ppack->ePROCEDURE_TYPE = PACKAGE_PROCEDURE_FOLLOW_WITH_ESCORT;
    ppack->GetPackageTarget()->SetTargType(PTT_REFERENCE);
    ppack->GetPackageTarget()->SetTargReference(apActor);
    PackageTarget* followTarget = ppack->GetPackageTarget();
    followTarget->SetTargValue(apEscort->GetPackageTarget()->GetTargValue());
    if (apEscort->GetAllowFalls())
        ppack->PackData.iPackFlags |= 0x80000;
    else
        ppack->PackData.iPackFlags &= ~0x80000;
    if ((apEscort->GetAllowsSwim()) ? true : false)
        ppack->PackData.iPackFlags |= 0x40000;
    else
        ppack->PackData.iPackFlags &= ~0x40000;
    if ((apEscort->GetAlwaysRun()) ? true : false)
        ppack->PackData.iPackFlags |= 0x2000;
    else
        ppack->PackData.iPackFlags &= ~0x2000;
    if ((apEscort->GetAlwaysSneak()) ? true : false)
        ppack->PackData.iPackFlags |= 0x20000;
    else
        ppack->PackData.iPackFlags &= ~0x20000;
    if (apEscort->GetSkipFalloutBehavior())
        ppack->PackData.iPackFlags |= 0x1000;
    else
        ppack->PackData.iPackFlags &= ~0x1000;
    pactor->GetCurrentAIProcess()->ComputeLastTimeProcessed();
    if (pactor->GetCurrentPackage())
    {
        BaseProcess* ptargetAIProc = pactor->GetCurrentAIProcess();
        pactor->GetExtra()->SetPackageExtra(pactor->GetCurrentPackage(), ptargetAIProc->GetProcedureIndexPackingRunning(), ptargetAIProc->GetTarget(), ptargetAIProc->GetCurrentActionComplete(), ptargetAIProc->IsTargetActivated());
    }
    apActor->GetExtra()->AddFollower(pactor);
    pactor->PutCreatedPackage(ppack, false, true);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00644050 XB1.2.1 0x823E6F68 PC1.2 0x00643C70 PC1.1 0x006301E0 PC1.0 0x00630420 XB1.0 ?.
bool LowProcess::ProcessUseItemAt(Actor* apActor)
{
    if (pCurrentPackage && !pCurrentPackage->IsActorAtLocation(apActor, false, -1.0f))
    {
        AddToProcedureIndexRunning(apActor, -1);
        return false;
    }
    if (this->pCurrentPackage->GetMustComplete())
        AddToProcedureIndexRunning(apActor, 1);
    return false;
}

// Moves the actor along its low-level path for one time step.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00645280 XB1.2.1 0x823EAEE8 PC1.2 0x00644EA0 PC1.1 0x00630EA0 PC1.0 0x006310C0 XB1.0 ?.
bool LowProcess::MoveActorTowardsGoalTimeDelta(Actor* apActor, const NiPoint3& aDestPt, TESObjectCELL* apDestIntCell, TESWorldSpace* apDestWorld, float afTimeDelta, float afDestRadius)
{
    if (!apActor || !(afTimeDelta > 0.0f))
        return true;
    if (!pPathSystem || pPathSystem->IsLowPathTargetListEmpty())
    {
        if (!pPathSystem)
            CreatePathSystem();
        if (pPathSystem->IsLowPathTargetListEmpty())
        {
            if (bUseBackgroundPathing.uValue.b)
            {
                pPathBuilder->BuildPathForActor(apActor, apDestIntCell, apDestWorld, aDestPt, pPlayer->IsSleepingorResting());
                bool bgoodpath = false;
                if (!pPathBuilder->CheckPathForActor(apActor, bgoodpath))
                    return false;
                if (!bgoodpath)
                {
                    apActor->InitiateMovementBlockedPackage(0, 0);
                    return false;
                }
            }
            else if (!pPathSystem->BuildLowPathForActor(apActor, aDestPt, apDestIntCell, apDestWorld))
            {
                apActor->InitiateMovementBlockedPackage(0, 0);
                return false;
            }
            pPathSystem->BuildPathToPoint(apActor, pPathSystem->GetCurrentLowTargetCoord(), false);
            if (pPathSystem->IsLowPathTargetListEmpty())
            {
                apActor->SetMovementComplete(1);
                return true;
            }
        }
    }
    pPathSystem->SetDestRadius(afDestRadius);
    float ftimeleft = afTimeDelta;
    do
    {
        if (pPathSystem->IsActorAtCurrentLowTarget(apActor))
        {
            UInt32 eoldtype = apActor->GetCurrentProccesType();
            if (!pPathSystem->MoveActorToNextLowPathStep(apActor))
                return false;
            if (eoldtype != apActor->GetCurrentProccesType() || eoldtype != apActor->GetDesiredProcessLevel() || !pPathSystem)
                return true;
        }
        if (pPathSystem->IsLowPathTargetListEmpty())
        {
            apActor->SetMovementComplete(1);
            return true;
        }
        UInt32 eoldtype = apActor->GetCurrentProccesType();
        if (pPathSystem->IsHighPathTargetListEmpty())
            pPathSystem->BuildPathToPoint(apActor, pPathSystem->GetCurrentLowTargetCoord(), false);
        if (!apActor->IsCreature() && !apActor->GetHorse() && apActor->GetCurrentAIProcess()->ShouldActorRideHorse(apActor, 0))
            return false;
        ftimeleft = pPathSystem->MoveActorTimeDelta(apActor, ftimeleft);
        if (eoldtype != apActor->GetCurrentProccesType() || eoldtype != apActor->GetDesiredProcessLevel() || !pPathSystem)
            return true;
        if (pPathSystem->GetPathingFailed())
            return true;
    } while (ftimeleft > 0.0f);
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00646490 XB1.2.1 0x823ED230 PC1.2 0x006460B0 PC1.1 0x00631AE0 PC1.0 0x00631D00 XB1.0 ?.
bool LowProcess::SetupPathFinding(Actor* apActor, NiPoint3 aDestPoint, TESObjectCELL* apDestIntCell, TESWorldSpace* apDestWorld)
{
    bool bsuccess = false;
    if (!GetPackageThatIsRunning() && !apActor)
        return true;
    if (apDestIntCell && !apDestIntCell->GetInterior())
        apDestIntCell = 0;
    if (!apDestIntCell && !apDestWorld)
        return true;
    TESObjectCELL* pactorintcell = apActor->GetParentCell();
    TESWorldSpace* pactorworld = apActor->GetWorldSpace();
    if (pactorintcell && !pactorintcell->GetInterior())
        pactorintcell = 0;
    if (!pactorintcell && !pactorworld)
        return true;
    bool changed = false;
    if (apDestIntCell ? apDestIntCell != pactorintcell : apDestWorld != pactorworld)
        changed = true;
    if (!pPathSystem || changed)
    {
        if (!pPathSystem)
            CreatePathSystem();
        else
            pPathSystem->ClearLowPathTargets();
        bool built;
        bool bPending = false;
        if (bUseBackgroundPathing.uValue.b)
        {
            pPathBuilder->BuildPathForActor(apActor, apDestIntCell, apDestWorld, aDestPoint, pPlayer->IsSleepingorResting());
            bool bgoodpath = false;
            if (!pPathBuilder->CheckPathForActor(apActor, bgoodpath))
                bPending = true;
            built = bgoodpath;
        }
        else
            built = pPathSystem->BuildLowPathForActor(apActor, aDestPoint, apDestIntCell, apDestWorld);
        if (!bPending)
        {
            if (built)
            {
                bsuccess = true;
                pPathSystem->AddRoadsToLowPath(apActor);
            }
            else
                apActor->InitiateMovementBlockedPackage(0, 0);
        }
    }
    if (pPathSystem)
        pPathSystem->SetPathingFailed(false);
    return bsuccess;
}

// FUNCTION PC1.2.1 0x00628EB0 XB1.2.1 ? PC1.2 0x00628C70 PC1.1 0x00616CD0 PC1.0 0x00616E20 XB1.0 ?.
ObjectstoAquire::ObjectstoAquire() throw()
{
    pRef = 0;
    pObject = 0;
    istealvalue = 0x7FFFFFFF;
    ikillvalue = 0x7FFFFFFF;
    eType = (AQUIRE_TYPE)0xFFFFFFFF;
    iamount = 0;
    iWantValue = 0x7FFFFFFF;
    pExtra = 0;
}

// Collects the package target objects near the actor.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00646600 XB1.2.1 0x823ED450 PC1.2 0x00646220 PC1.1 0x006353E0 PC1.0 0x00635630 XB1.0 ?.
bool LowProcess::EvaluateReferenceforAquire(TESObjectREFR* apRef, intptr_t aiFilterData)
{
    Actor* actor = (Actor*)aiFilterData;
    if (!apRef || apRef == actor || apRef->GetDelete() || apRef->GetTemporary() || apRef->GetDisabled())
        return false;
    if (!actor)
        return true;
    bool badd = false;
    LowProcess* pProcess = 0;
    if (actor->GetCurrentAIProcess())
    {
        switch (actor->GetCurrentAIProcess()->GetProcessLevel())
        {
        case PROCESS_TYPE_HIGH:
        case PROCESS_TYPE_MIDDLE_HIGH:
        case PROCESS_TYPE_MIDDLE_LOW:
        case PROCESS_TYPE_LOW:
            pProcess = (LowProcess*)actor->GetCurrentAIProcess();
            break;
        }
    }
    if (!pProcess)
        return true;
    if (pProcess->eFormType && TESPackage::FormMatchesPackageObjectType(apRef->GetObjectReference(), (PACKAGE_OBJECT_TYPE)pProcess->eFormType))
    {
        if (!apRef->IsDead(false))
            badd = true;
    }
    else if (pProcess->pObjecttoAquire && (TESForm*)pProcess->pObjecttoAquire == apRef->GetObjectReference())
    {
        if (!apRef->IsDead(false))
            badd = true;
    }
    else if (!pProcess->eFormType && !pProcess->pObjecttoAquire)
        badd = true;
    UInt32 type = apRef->GetObjectReference()->GetFormType();
    switch (type)
    {
    case 0x1A:
    {
        TESObjectLIGH* plight = (TESObjectLIGH*)apRef->GetObjectReference();
        if (!plight->GetCanCarry())
            badd = false;
        break;
    }
    case 0x15:
    {
        TESObjectBOOK* pbook = (TESObjectBOOK*)apRef->GetObjectReference();
        if (pbook->Data.cFlags & 2)
            badd = false;
        break;
    }
    }
    bool busehealth = false;
    if (apRef->GetObjectReference()->GetFormType() == WEAP_ID)
    {
        TESObjectWEAP* pweapon = (TESObjectWEAP*)apRef->GetObjectReference();
        TESHealthForm* phealthForm = pweapon ? static_cast<TESHealthForm*>(pweapon) : 0;
        if (actor->IsInCombat(true))
            busehealth = true;
        if (phealthForm && apRef->GetHealth() <= 0.0f && busehealth)
            badd = false;
    }
    if (badd)
    {
        ObjectstoAquire* pObject = new ObjectstoAquire;
        pObject->pObject = apRef->GetObjectReference();
        pObject->pRef = apRef;
        pObject->iamount = apRef->GetExtra()->GetCount();
        pObject->eType = AQUIRE_TYPE_NOOWNED_GROUND;
        pObject->pExtra = apRef->GetExtra();
        pProcess->TempObjectList.Append(pObject);
    }
    if ((!apRef->IsActor() || apRef == pPlayer) && apRef->GetObjectReference()->GetFormType() != CONT_ID)
        return false;
    InventoryChanges* pchanges = apRef->GetExtra()->GetContainerChanges();
    if (pchanges && pchanges->GetRef() && pchanges->GetRef()->HasContainer())
    {
        TESContainer* pCont = pchanges->GetRef() ? pchanges->GetRef()->HasContainer() : 0;
        for (BSSimpleList<ContainerObject*>* plist = pCont->GetObjectList(); plist; plist = plist->m_pkNext)
        {
            ContainerObject* pitem = plist->m_item;
            if (!pitem)
                break;
            if (pchanges->GetObjectInList(pitem->pObj, true, 0))
                continue;
            if (!((pProcess->eFormType && TESPackage::FormMatchesPackageObjectType(pitem->pObj, (PACKAGE_OBJECT_TYPE)pProcess->eFormType)) || (pProcess->pObjecttoAquire && (TESForm*)pProcess->pObjecttoAquire == pitem->pObj) || (!pProcess->eFormType && !pProcess->pObjecttoAquire)))
                continue;
            if (apRef->GetSpace() != actor->GetSpace())
                continue;
            ObjectstoAquire* pObject = new ObjectstoAquire;
            pObject->pObject = (TESBoundObject*)pitem->pObj;
            pObject->pRef = apRef;
            pObject->eType = AQUIRE_TYPE_NOOWNED_CONTAINER;
            if (TESContainer* refContainer = apRef->HasContainer())
            {
                InventoryChanges* pchange = InventoryChanges::GetInventoryChanges(apRef, refContainer);
                if (pchange)
                    pObject->iamount = pchange->GetObjectCount(pitem->pObj);
            }
            else
                pObject->iamount = 1;
            pProcess->TempObjectList.Append(pObject);
        }
    }
    SInt32 iamount = apRef->GetInventoryCount(false);
    for (SInt32 i = 0; i < iamount; i++)
    {
        ItemChange* pitem = apRef->GetInventoryItem(i, false);
        if (!pitem)
            continue;
        if (!pitem->GetWorn(false) && ((pProcess->eFormType && TESPackage::FormMatchesPackageObjectType(pitem->GetContainerObject(), (PACKAGE_OBJECT_TYPE)pProcess->eFormType)) || (pProcess->pObjecttoAquire && (TESForm*)pProcess->pObjecttoAquire == pitem->GetContainerObject()) || (!pProcess->eFormType && !pProcess->pObjecttoAquire))
            && apRef->GetSpace() == actor->GetSpace())
        {
            ObjectstoAquire* pObject = new ObjectstoAquire;
            pObject->pObject = pitem->GetContainerObject();
            pObject->pRef = apRef;
            pObject->eType = AQUIRE_TYPE_NOOWNED_CONTAINER;
            if (TESContainer* refContainer = apRef->HasContainer())
            {
                InventoryChanges* pchange = InventoryChanges::GetInventoryChanges(apRef, refContainer);
                if (pchange)
                    pObject->iamount = pchange->GetObjectCount(pObject->pObject);
            }
            else
                pObject->iamount = 1;
            pProcess->TempObjectList.Append(pObject);
            if (pitem->GetExtraDataList())
                pObject->pExtra = pitem->GetExtraDataList()->GetItem();
        }
        delete pitem;
    }
    return false;
}

// GLOBAL PC1.2.1 0x00B37528 XB1.2.1 0x82A724F4 PC1.2 0x00B37528 PC1.1 0x00AF6C10 PC1.0 0x00ADDBE8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMinDistanceUseHorse;

// Rates the owned objects the actor has noticed.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006439E0 XB1.2.1 0x823E5DC0 PC1.2 0x00643600 PC1.1 0x00632DD0 PC1.0 0x00633020 XB1.0 ?.
void LowProcess::EvaluateOrderAquireList(Actor* apActor)
{
    BSSimpleList<ObjectstoAquire*>* list = &TempObjectList;
    BSSimpleList<ObjectstoAquire*>* pRefItem = &TempObjectList;
    while (pRefItem)
    {
        ObjectstoAquire* pObject = pRefItem->m_item;
        if (!pObject)
            break;
        TESObjectREFR* pRef = pObject->pRef;
        TESBoundObject* pObj = pObject->pObject;
        bool keep = true;
        bool badd = true;
        if ((pRef->GetOwner() && pRef->GetOwner() != apActor->GetObjectReference()) || pRef->IsActor())
        {
            SInt32 ikillvalue = -1;
            SInt32 ivalue = TESValueForm::GetFormValue(pObj);
            bool bEvaluateTheft = true;
            if (!pRef->IsDead(false) && apActor->GetGoldAmount() >= ivalue)
            {
                Actor* pbuyactor = 0;
                if (pRef->IsNPC())
                    pbuyactor = (Actor*)pRef;
                if (!pbuyactor)
                {
                    TESNPC* pnpc = dynamic_cast<TESNPC*>(pRef->GetOwner());
                    if (pnpc)
                        pbuyactor = g_processManager.GetActorRefInHigh((TESNPC*)pnpc);
                }
                if (pbuyactor && !pbuyactor->GetActorBase(false)->IsInEvilFactionsOnly() && pbuyactor && pbuyactor->GetActorBase(false)->SellBuysItem(pObj))
                {
                    if (!apActor->IsInCombat(true))
                    {
                        pObject->eType = AQUIRE_TYPE_BUY_NPC;
                        pObject->iWantValue = (SInt32)apActor->GetDistanceFromReference(pRef);
                        bEvaluateTheft = false;
                    }
                    else
                        keep = false;
                }
            }
            if (bEvaluateTheft)
            {
                SInt32 istealvalue = 0;
                if (!pRef->IsActor())
                    istealvalue = AiFormulas::WantstoStealFromGround((SInt32)apActor->GetLuckModifiedSkillValue(ActorValue::SNEAK), apActor->GetActorValue(ActorValue::RESPONSIBILITY));
                else if (!pRef->IsDead(false) && pRef->IsNPC())
                {
                    istealvalue = AiFormulas::WantstoPickPocket((SInt32)apActor->GetLuckModifiedSkillValue(ActorValue::SNEAK), apActor->GetActorValue(ActorValue::RESPONSIBILITY));
                    SInt32 icombatlevel = AiFormulas::WantsEngageCombat(apActor->GetDisposition((Actor*)pRef), 0, apActor->GetActorValue(ActorValue::AGGRESSION),
                                                                 apActor->GetDistanceFromReference(pRef), 0, 0, 0, 100);
                    apActor->GetActorValue(ActorValue::RESPONSIBILITY);
                    if (((Actor*)pRef)->GetActorBase(false)->IsInEvilFactionsOnly())
                        icombatlevel = 100;
                    ikillvalue = AiFormulas::WantstoKillForItem(icombatlevel, apActor->GetActorValue(ActorValue::RESPONSIBILITY));
                }
                if (istealvalue <= 0 && ikillvalue <= 0)
                {
                    if (apActor->IsCreature() || !pRef->IsActor() || pRef->IsNPC() || pRef->GetOwner() == apActor->GetObjectReference())
                        badd = false;
                    else
                        pObject->eType = AQUIRE_TYPE_KILL;
                }
                else
                {
                    if (!pRef->IsActor())
                    {
                        if (pObject->eType == 1)
                        {
                            pObject->eType = AQUIRE_TYPE_PICKPOCKET;
                            PACKAGE_OBJECT_TYPE eUseItem = POTYPE_NONE;
                            if (!apActor->HasObjects((TESBoundObject*)pLockpick, (PACKAGE_OBJECT_TYPE)POTYPE_NONE, 1, 0, eUseItem) && !apActor->HasObjects((TESBoundObject*)pSkeletonKey, POTYPE_NONE, 1, 0, eUseItem) && pRef->GetLock())
                                keep = false;
                        }
                        else
                            pObject->eType = AQUIRE_TYPE_STEALGROUND;
                    }
                    else
                    {
                        if (ikillvalue > istealvalue)
                        {
                            if (!apActor->IsInCombat(true))
                                pObject->eType = AQUIRE_TYPE_KILL;
                            else
                                keep = false;
                        }
                        else
                        {
                            if (!apActor->IsInCombat(true))
                                pObject->eType = AQUIRE_TYPE_PICKPOCKET;
                            else
                                keep = false;
                        }
                    }
                    pObject->istealvalue = istealvalue;
                    pObject->ikillvalue = ikillvalue;
                    badd = keep;
                }
            }
        }
        else
            pObject->iWantValue = (SInt32)apActor->GetDistanceFromReference(pRef);
        if (badd)
        {
            pObject->pRef->SetTargeted(true);
            ((BSSimpleList<ObjectstoAquire*>*)&ObjectList)->AddTail(pObject);
        }
        else
            delete pObject;
        pRefItem = pRefItem->m_pkNext;
    }
    list->RemoveAll();
}

// Handles the actor colliding with its travel horse.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064A8B0 XB1.2.1 0x823ECB10 PC1.2 0x0064A4D0 PC1.1 0x00635090 PC1.0 0x006352E0 XB1.0 ?.
bool LowProcess::ShouldActorRideHorse(Actor* apActor, bool bIngoreDistance)
{
    if (apActor->IsCreature() || apActor->GetHorse())
        return false;
    bool state1 = false;
    bool state0 = false;
    TESPackage* ppack = apActor->GetCurrentPackage();
    TESObjectREFR* ptravelhorse = apActor->GetExtra()->GetTravelHorse();
    Actor* phorse = 0;
    if (ptravelhorse && ptravelhorse->IsActor())
        phorse = (Actor*)ptravelhorse;
    float fdistance = 0.0f;
    bool close = false;
    if (!ppack)
        return false;
    if (!ppack->GetHorseFlag())
    {
        if (pPathSystem)
            fdistance = pPathSystem->CalcCurrentLowPathStepLength(apActor);
        if (fdistance >= fMinDistanceUseHorse.uValue.f && phorse)
            close = true;
    }
    if (ppack->GetHorseFlag() || close)
    {
        if (ptravelhorse && phorse && phorse->GetCurrentAIProcess() && !phorse->IsDead(false) && !phorse->GetRider())
        {
            ptravelhorse->GetExtra()->SetOwnership(apActor->GetObjectReference());
            if (apActor->GetCurrentAIProcess()->GetProcessLevel() == PROCESS_TYPE_LOW && phorse->GetCurrentAIProcess()->GetProcessLevel() == PROCESS_TYPE_LOW)
                state0 = true;
            if (ptravelhorse->GetWorldSpace() == apActor->GetWorldSpace() && !ptravelhorse->IsDead(false) && !ptravelhorse->GetDisabled()
                && (ptravelhorse->GetDistanceFromReference(apActor, false) <= *fAIAcquireObjectDistance.GetFloatPtr() || state0))
            {
                if (GetPathSystem() && ((PathLow*)GetPathSystem())->GetCurrentLowTargetReference()
                    && ((PathLow*)GetPathSystem())->GetCurrentLowTargetReference()->GetObjectReference()->GetFormType() == DOOR_ID)
                    return false;
                apActor->SetHorse((Creature*)ptravelhorse);
                ((Creature*)ptravelhorse)->SetRider(static_cast<Character*>(apActor));
            }
        }
        else
        {
            apActor->GetParentCell();
            apActor->GetLocationOnReference();
            pDataHandler->EnumReferencesCloseToRef(apActor, fAIAcquireObjectDistance.uValue.f, apActor->GetLocationOnReference(), fAIAcquireObjectDistance.uValue.f, LowProcess::EvaluateReferenceforHorse, (intptr_t)apActor);
        }
    }
    if (apActor->GetHorse() && apActor->Get3D() && apActor->GetHorse()->Get3D())
    {
        apActor->GetHorse()->StopCombat(0);
        apActor->GetHorse()->InitiateDoNothingPackage();
        apActor->InitiateMountHorsePackage((Creature*)apActor->GetHorse());
        state1 = true;
    }
    return state1;
}

// Collects nearby references that block the actor.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00646400 XB1.2.1 0x823ECFE0 PC1.2 0x00646020 PC1.1 0x00631A20 PC1.0 0x00631C40 XB1.0 ?.
bool LowProcess::EvaluateReferenceforHorse(TESObjectREFR* apRef, intptr_t aiFilterData)
{
    if (!apRef || apRef->GetDelete() || apRef->GetTemporary() || apRef->GetDisabled())
        return false;
    Actor* actor = (Actor*)aiFilterData;
    if (!actor)
        return false;
    if (apRef->IsHorse() && !apRef->IsDead(false) && !((Actor*)apRef)->GetRider() && apRef->IsAnOwner(actor, true))
    {
        actor->InitiateMountHorsePackage((Creature*)apRef);
        return true;
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00647450 XB1.2.1 0x823EE970 PC1.2 0x00647070 PC1.1 0x00632460 PC1.0 0x006326A0 XB1.0 ?.
void LowProcess::LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags, MobileObject* pmob)
{
    BaseProcess::LoadGame(aiFlags, aiCurrentFlags, pmob);
    LOAD_BLOCK_BEGIN_OUTER(OBLIVION_SRC_LINE(0xF38, 0xF2B, 0xF2B), ".\\AI\\LowProcess.cpp")
    pSaveLoadGame->LoadGameData(&fHourLastProcessed, 4);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x36)
        pSaveLoadGame->LoadGameData(&iDateLastProcessed, 4);
    if (pSaveLoadGame->GetCurrentVersion() < 0x36)
    {
        float ftemp;
        pSaveLoadGame->LoadGameData(&ftemp, 4);
        float rest = (float)fmod((double)ftemp, 10000.0);
        this->iDateLastProcessed = (((UInt32)(rest / 100.0) | ((UInt32)(ftemp / 10000.0f) << 4)) << 9) | (UInt32)(float)fmod((double)ftemp, 100.0);
    }
    pSaveLoadGame->LoadGameData(&bActivatedPackTarget, 1);
    pSaveLoadGame->LoadGameData(&bCompleteAction, 1);
    pSaveLoadGame->LoadGameData(&bLockedLocation, 1);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x34)
        pSaveLoadGame->LoadGameData(&bAlert, 1);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x37)
        pSaveLoadGame->LoadGameData(&bFollower, 1);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x4B)
        pSaveLoadGame->LoadGameData(&fEssentialDownTimer, 4);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x4F)
    {
        pSaveLoadGame->LoadGameData(&fFadeDelayTimer, 4);
        UInt32 iitemBeingUsedID;
        pSaveLoadGame->LoadNumericID(&iitemBeingUsedID, 4);
        pItemBeingUsed = dynamic_cast<TESBoundObject*>(TESForm::GetFormByNumericID(iitemBeingUsedID));
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x56)
        pSaveLoadGame->LoadGameData(&iNumberItemsActivate, 4);
    UInt32 itargetID;
    pSaveLoadGame->LoadNumericID(&itargetID, 4);
    pTarget = (TESObjectREFR*)(uintptr_t)itargetID;
    UInt32 ilocationID;
    pSaveLoadGame->LoadNumericID(&ilocationID, 4);
    pGenericLocation = (TESObjectREFR*)(uintptr_t)ilocationID;
    if (aiFlags & CHANGE_ACTOR_GAME_MODIFIERS)
        pGameModifiers.LoadGame();
    if (pSaveLoadGame->GetCurrentVersion() < 0x33 && (aiFlags & CHANGE_ACTOR_SCRIPT_MODIFIERS))
    {
        UInt16 icount;
        pSaveLoadGame->LoadGameData(&icount, 2);
        if (icount)
            pSaveLoadGame->AdvanceBuffer(icount * 8);
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x74)
        pSaveLoadGame->LoadGameData(&fDeathTime, 4);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x76)
        pSaveLoadGame->LoadGameData(&bCombatAggresson, 1);
    LOAD_BLOCK_END_NORETURN(OBLIVION_SRC_LINE(0xF8F, 0xF82, 0xF82), ".\\AI\\LowProcess.cpp")
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006489E0 XB1.2.1 0x823F07B8 PC1.2 0x00648600 PC1.1 0x006368A0 PC1.0 0x00636AF0 XB1.0 ?.
void LowProcess::UpdateFollowers(Actor* apActor, float afDelta)
{
    bool bremoveall = false;
    if (apActor->IsDead(false) || apActor->GetDisabled())
        bremoveall = true;
    ExtraDataList* extraList = apActor->GetExtra();
    ExtraFollower* pfollow = extraList->GetFollowerExtra();
    if (!pfollow)
        return;
    BSSimpleList<Actor*>* ptemp = new BSSimpleList<Actor*>;
    BSSimpleList<Actor*>* pTempList = new BSSimpleList<Actor*>;
    BSSimpleList<Actor*>* pHead = pTempList;
    BSSimpleList<Actor*>* plist = pfollow->pActorlist;
    while (plist && plist->GetItem())
    {
        pTempList->AddTail(plist->GetItem());
        plist = plist->m_pkNext;
    }
    if (pTempList)
    {
        while (pHead && pHead->GetItem())
        {
            Actor* ptarget = pHead->GetItem();
            if (bremoveall)
                ptemp->AddHead(ptarget);
            else if (ptarget != (Actor*)pPlayer)
            {
            bool bremove = false;
            TESPackage* pactpack = apActor->GetPackageSetAsPcurrent();
            TESPackage* pactEdit = extraList->GetPackageExtra();
            if ((!pactpack || pactpack->IsInterruptPackage()) && pactEdit)
                pactpack = pactEdit;
            if (pactpack && pactpack->GetPackType() == 2)
                bremove = true;
            TESPackage* ptargpack = ptarget->GetPackageSetAsPcurrent();
            TESPackage* pEditorpack = ptarget->GetExtra()->GetPackageExtra();
            if (!ptargpack || (ptargpack->IsInterruptPackage() && pEditorpack))
                ptargpack = pEditorpack;
            if (!bremove && (!ptargpack || (ptargpack->GetPackType() != 1 && ptargpack->GetPackType() != 7)))
                ptemp->AddHead(ptarget);
            else
            {
                PROCESS_TYPE etype = ptarget->GetCurrentProccesType();
                if (etype)
                {
                    ptarget->Process(afDelta);
                    ptarget->RunScript();
                }
            }
            }
            pHead = pHead->m_pkNext;
        }
    }
    BSSimpleList<Actor*>* pNode = ptemp;
    while (pNode && pNode->GetItem())
    {
        extraList->RemoveFollower(pNode->GetItem());
        pNode = pNode->m_pkNext;
    }
    pTempList->RemoveAll();
    delete pTempList;
    ptemp->RemoveAll();
    delete ptemp;
    if (pfollow->pActorlist->IsEmpty())
        extraList->RemoveFollowerExtra();
}


// Places the package item at its location or in a container.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00644390 XB1.2.1 0x823E7488 PC1.2 0x00643FB0 PC1.1 0x006331A0 PC1.0 0x006333F0 XB1.0 ?.
void LowProcess::ProcessEscort(Actor* apActor)
{
    TESPackage* pPack = GetPackageThatIsRunning();
    if (!pTarget)
        SetTargetForPackage(apActor);
    SInt32 ainumb = 0;
    ItemChange* pitem = apActor->GetItemBeingEscorted();
    if (!pitem)
    {
        if (!(pTarget && (pTarget->IsActor() || apActor->HasObjectId(pTarget->GetFormID()))))
        {
            SetTargetForPackage(apActor);
            if (!pTarget || (!pTarget->IsActor() && !apActor->HasObjectId(pTarget->GetFormID())))
            {
                AddToProcedureIndexRunning(apActor, 1);
                return;
            }
        }
        if (pAquireObject && ((ObjectstoAquire*)pAquireObject)->pRef == apActor)
            pitem = apActor->GetInventoryItem((TESBoundObject*)(((ObjectstoAquire*)pAquireObject)->pObject), 0);
    }
    if (this->pCurrentPackage->GetPackageTarget() && this->pCurrentPackage->GetPackageTarget()->GetTargValue())
        ainumb = this->pCurrentPackage->GetPackageTarget()->GetTargValue();
    if (!(pTarget && (pTarget->IsActor() || apActor->HasObjectId(pTarget->GetFormID()))) && !CheckIfHasObject(apActor, ainumb))
    {
        AddToProcedureIndexRunning(apActor, 1);
        if (pitem)
            delete pitem;
        return;
    }
    TESGlobal* ptimescale = (TESGlobal*)TESForm::GetFormByNumericID(0x3A);
    float fhour = appCalendar.GetHour();
    if (apActor->GetLastTimeProcessed() > fhour)
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        fhour += 24.0f;
#else
        fhour += 24.0;
#endif
    float ftimedelta = fhour - apActor->GetLastTimeProcessed();
    float scale = ptimescale->GetValue();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    ftimedelta = 3600.0f / scale * ftimedelta;
#else
    ftimedelta = 3600.0 / scale * ftimedelta;
#endif
    if (this->pCurrentPackage->IsActorAtLocation(apActor, false, -1.0f))
    {
        Actor* pactor = (pTarget && pTarget->IsActor()) ? (Actor*)pTarget : 0;
        if (pactor)
        {
            if (this->pCurrentPackage->IsActorAtLocation(pactor, false, -1.0f))
                AddToProcedureIndexRunning(apActor, 1);
        }
        else
        {
            if (pitem)
            {
                ExtraDataList* plist = 0;
                if (pitem->pExtraObjectList)
                    plist = pitem->pExtraObjectList->m_item;
                UInt32 id = 0;
                if (plist && plist->GetReferencePointer())
                    id = plist->GetReferencePointer()->GetFormID();
                TESObjectREFR* pcont = pPack->GetPackageLocation()->GetLocReference();
                if (!pcont)
                    pcont = (TESObjectREFR*)pGenericLocation;
                if (pcont && pcont->HasContainer())
                {
                    apActor->PutItemInReference(pitem->GetContainerObject(), plist, pcont, pPack->GetPackageTarget()->GetTargValue(), id);
                    AddToProcedureIndexRunning(apActor, 1);
                    if (pitem)
                        delete pitem;
                    return;
                }
                if (pitem->pExtraObjectList)
                    plist = pitem->pExtraObjectList->m_item;
                NiPoint3* ppoint = 0;
                PackageTarget* ptargactor = pPack->GetPackageTarget();
                if (pPack->GetPackageLocation())
                {
                    TESObjectREFR* pref = pPack->GetPackageLocation()->GetLocReference();
                    if (!pref)
                        pref = (TESObjectREFR*)pGenericLocation;
                    if (pref && (pref->GetObjectReference() == pXMarker || pref->GetObjectReference() == pXMarkerHeading))
                    {
                        NiPoint3 point = pref->GetLocationOnReference();
                        ppoint = new NiPoint3(point);
                    }
                }
                if (!ptargactor->GetTargReference())
                    pPack->GetPackageTarget()->GetTargValue();
                apActor->DropObject(pitem->GetContainerObject(), plist, pPack->GetPackageTarget()->GetTargValue(), ppoint, 0);
            }
            AddToProcedureIndexRunning(apActor, 1);
        }
    }
    else
    {
        SInt32 distance = (SInt32)this->pCurrentPackage->GetRadiusofPackage(apActor, 2);
        float fMydistance = 0.0f;
        float ftargdistance = 0.0f;
        if (pTarget)
        {
            if (pTarget->IsActor())
            {
                PathLow temppath;
                TESWorldSpace* pdestworld = pPack->GetLocationWorld(apActor);
                TESObjectCELL* pdestcell = pPack->GetLocationCell(apActor);
                NiPoint3 destcoord = pPack->GetLocationCoord(apActor);
                temppath.BuildLowPathForActor(apActor, destcoord, pdestcell, pdestworld);
                fMydistance = temppath.CalcTotalLowPathLength(apActor);
                Actor* ptargactor = (Actor*)pTarget;
                temppath.BuildLowPathForActor(ptargactor, destcoord, pdestcell, pdestworld);
                ftargdistance = temppath.CalcTotalLowPathLength(ptargactor);
            }
            if (pTarget && pTarget->IsActor() && !((float)distance > apActor->GetDistanceFromReference(pTarget, 0))
                && !(ftargdistance < fMydistance))
            {
                if (pitem)
                    delete pitem;
                return;
            }
        }
        MoveActorTowardsGoalTimeDelta(apActor, this->pCurrentPackage->GetLocationCoord(apActor), this->pCurrentPackage->GetLocationCell(apActor),
                this->pCurrentPackage->GetLocationWorld(apActor), ftimedelta, (float)distance);
    }
    if (pitem)
        delete pitem;
}

// Re-evaluates the current package.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00649340 XB1.2.1 0x823E8280 PC1.2 0x00648F60 PC1.1 0x006336D0 PC1.0 0x00633920 XB1.0 ?.
bool LowProcess::CheckforNewPackage(Actor* apActor, bool abFlag)
{
    float fHour = appCalendar.GetHour();
    TESPackage* ppack = this->pCurrentPackage;
    if (!abFlag && (apActor->IsAlarmed() || apActor->IsInCombat(true)))
        return false;
    if (this->pCurrentPackage && !this->pCurrentPackage->GetLockDoorsAtEnd())
        this->pCurrentPackage->GetUnlockDoorsAtEnd();
    bool bflag = false;
    if (!ppack)
    {
        bflag = true;
        SetCurrentPackage(apActor);
        ppack = this->pCurrentPackage;
        if (!ppack)
            bflag = false;
        fPackageStartTime = fHour;
        iCurrentProcedureIndex = 0;
        pTarget = 0;
        SetTargetActivated(0);
        if (!bflag)
            return bflag;
    }
    else
    {
        bool bDone = false;
        if (ppack->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_NONE)
            ppack->CalculateProcedureType();
        if (ppack->GetPackageSchedule()->GetDuration() && ppack->GetMustComplete())
        {
            SInt8 type = ppack->GetPackType();
            if (!(type != 5 && type != 4 && type != 3
                && Procedure_Action[this->pCurrentPackage->ePROCEDURE_TYPE][this->iCurrentProcedureIndex] != 0x2C))
            {
                SInt32 iTimedone;
                if (ppack->GetPackageSchedule()->GetStartTime() == -1)
                    iTimedone = (SInt32)this->fPackageStartTime + (SInt32)ppack->GetPackageSchedule()->GetDuration();
                else
                    iTimedone = ppack->GetPackageSchedule()->GetStartTime() + ppack->GetPackageSchedule()->GetDuration();
                if (iTimedone > 23)
                    iTimedone -= 23;
                else if ((float)ppack->GetPackageSchedule()->GetStartTime() > fHour)
                    bflag = true;
                if ((SInt32)fHour >= iTimedone)
                    bflag = true;
                else if (!bflag && abFlag)
                    abFlag = false;
                Script::SetActionFlag(ppack, apActor->GetExtra(), 0x400);
                if (ppack->GetOncePerDay())
                    apActor->GetExtra()->SetRunOnceExtraPackage(ppack, appCalendar.GetDay());
                if (bflag)
                    bDone = true;
            }
        }
        else
        {
            if (ppack->GetMustComplete())
            {
                if (Procedure_Action[ppack->ePROCEDURE_TYPE][this->iCurrentProcedureIndex] != 0x2C)
                {
                    bflag = false;
                    return bflag;
                }
            }
            else if (ppack->GetMustReachLocation())
            {
                if (!ppack->IsActorAtLocation(apActor, false, -1.0f)
                    && Procedure_Action[ppack->ePROCEDURE_TYPE][this->iCurrentProcedureIndex] != 0x2C)
                    return bflag;
            }
            bflag = true;
            bDone = true;
        }
        if (!bDone && (!abFlag || ppack->IsScriptPackage()))
            return bflag;
        if (ppack->GetIsCreated())
        {
            apActor->EndInterruptPackage();
            if (this->pCurrentPackage && ppack == this->pCurrentPackage)
                delete ppack;
            ppack = 0;
        }
        SetCurrentPackage(apActor);
        if (!ppack || ppack == this->pCurrentPackage)
        {
            bflag = false;
            return bflag;
        }
        if (ppack->GetPCContinue() && pPlayer->GetParentCell() == apActor->GetParentCell())
        {
            if (this->iCurrentProcedureIndex)
                SetContinuingPackage(1);
            this->pCurrentPackage = ppack;
            return false;
        }
        this->fPackageStartTime = fHour;
        this->iCurrentProcedureIndex = 0;
        if (!bflag)
            return bflag;
    }
    if (ppack && this->pCurrentPackage != ppack)
    {
        if (ppack->GetLockDoorsAtEnd())
            pDataHandler->EnumReferencesCloseToPoint(apActor->GetParentCell(), apActor->GetLocationOnReference(), 5000.0f, apActor->GetLocationOnReference(), 5000.0f, LowProcess::LockDoorsatLocation, (intptr_t)apActor);
        else if (ppack->GetUnlockDoorsAtEnd())
            pDataHandler->EnumReferencesCloseToPoint(apActor->GetParentCell(), apActor->GetLocationOnReference(), 5000.0f, apActor->GetLocationOnReference(), 5000.0f, LowProcess::UnLockDoorsatLocation, (intptr_t)apActor);
    }
    if (this->pCurrentPackage && this->pCurrentPackage != ppack)
    {
        if (this->pCurrentPackage->GetLockDoorsAtStart())
            pDataHandler->EnumReferencesCloseToPoint(apActor->GetParentCell(), apActor->GetLocationOnReference(), 5000.0f, apActor->GetLocationOnReference(), 5000.0f, LowProcess::LockDoorsatLocation, (intptr_t)apActor);
        else if (this->pCurrentPackage->GetUnlockDoorsAtStart())
            pDataHandler->EnumReferencesCloseToPoint(apActor->GetParentCell(), apActor->GetLocationOnReference(), 5000.0f, apActor->GetLocationOnReference(), 5000.0f, LowProcess::UnLockDoorsatLocation, (intptr_t)apActor);
    }
    if (this->pCurrentPackage && (ppack != this->pCurrentPackage || !apActor->GetCurrentTarget())
        && this->pCurrentPackage->IsTargetAnActor() && this->pCurrentPackage->GetPackType())
        this->pCurrentPackage->SetEscortTargetForPackage(apActor);
    if (this->pCurrentPackage->IsActorAtLocation(apActor, false, -1.0f))
        apActor->UnlockLockDoorsProcedure();
    bLockedLocation = 0;
    apActor->SetPackageStartLocation(apActor->GetWorldSpace(), apActor->GetParentCell(), apActor->GetLocationOnReference(), apActor->GetData()->Angle.z);
    SetContinuingPackage(0);
    pTarget = 0;
    TESPackage* prunOncePackage = (TESPackage*)GetRunOncePackage();
    if (prunOncePackage && prunOncePackage->GetPackType() != 0x15)
        SetRunOncePackage(0);
    SetCurrentActionComplete(0);
    SetTargetActivated(0);
    while (!ObjectList.IsEmpty())
    {
        ObjectstoAquire* pobj = ObjectList.m_item;
        if (pobj)
            ::operator delete(pobj);
        ObjectList.Remove(pobj);
    }
    return bflag;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00645A30 XB1.2.1 0x823EBBD0 PC1.2 0x00645650 PC1.1 0x006312A0 PC1.0 0x006314C0 XB1.0 ?.
bool LowProcess::LockDoorsatLocation(TESObjectREFR* apRef, intptr_t aiFilterData)
{
    Actor* pactor = (Actor*)aiFilterData;
    if (pactor && !pactor->IsDead(false) && apRef && apRef->GetObjectReference()->GetFormType() == DOOR_ID)
    {
        bool busefaction = false;
        DoorTeleportData* pteleport = apRef->GetTeleport();
        if (pteleport && (pteleport->GetTeleportWorldSpace() || !pactor->GetParentCell() || !pactor->GetParentCell()->GetInterior()))
            busefaction = true;
        if (apRef->IsAnOwner(pactor, busefaction) && apRef->GetLock())
        {
            apRef->Lock();
            DoorTeleportData* ptel = apRef->GetTeleport();
            if (ptel)
                ptel->SetConnectedCellsPublic(apRef, false);
        }
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00645AF0 XB1.2.1 0x823EBCF8 PC1.2 0x00645710 PC1.1 0x00631360 PC1.0 0x00631580 XB1.0 ?.
bool LowProcess::UnLockDoorsatLocation(TESObjectREFR* apRef, intptr_t aiFilterData)
{
    Actor* pactor = (Actor*)aiFilterData;
    if (!pactor || pactor->IsDead(false))
        return false;
    if (!apRef || apRef->GetObjectReference()->GetFormType() != DOOR_ID)
        return false;
    bool busefaction = false;
    DoorTeleportData* ptel = apRef->GetTeleport();
    if (ptel && (ptel->GetTeleportWorldSpace() || !pactor->GetParentCell() || !pactor->GetParentCell()->GetInterior()))
        busefaction = true;
    if (apRef->IsAnOwner(pactor, busefaction) && apRef->GetLock())
    {
        apRef->UnLock();
        if (ptel)
            ptel->SetConnectedCellsPublic(apRef, true);
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00645BC0 XB1.2.1 0x823EBE00 PC1.2 0x006457E0 PC1.1 0x00631420 PC1.0 0x00631640 XB1.0 ?.
bool LowProcess::ProcessActivate(Actor* apActor, bool abInterateindex)
{
    TESPackage* pPack = pCurrentPackage;
    if (!pTarget || pTarget->GetDelete())
        SetTargetForPackage(apActor);
    if (!pTarget)
    {
        if (abInterateindex)
            AddToProcedureIndexRunning(apActor, 2);
        return false;
    }
    if (!pPack->GetPackageTarget()->GetTargType())
        iNumberItemsActivate = 0;
    TESObjectREFR* pref = pPack->GetLocationReference(apActor);
    if (pref && pref->IsFurniture()
        && (pTarget->GetObjectReference() == pXMarkerHeading || pTarget->GetObjectReference() == pXMarker))
        return true;
    if (pPack->GetPackType() == 9)
    {
        if (!pPack->IsActorAtLocation(apActor, false, (float)pPack->GetLocationRadius() + 300.0f))
            AddToProcedureIndexRunning(apActor, -2);
    }
    if (!pPathSystem)
    {
        if (!SetupPathFinding(apActor, pTarget->GetLocationOnReference(), pTarget->GetParentCell(), pTarget->GetWorldSpace()))
            return false;
    }
    {
        TESGlobal* ptimescale = (TESGlobal*)TESForm::GetFormByNumericID(0x3A);
        float fhour = appCalendar.GetHour();
        if (fhour < apActor->GetLastTimeProcessed())
            fhour += 24.0f;
        float ftimedelta = fhour - apActor->GetLastTimeProcessed();
        float scale = ptimescale->GetValue();
        float distance = this->pCurrentPackage->GetRadiusofPackage(apActor, 2);
        if (pTarget && apActor->GetDistanceFromReference(pTarget, false) > distance)
        {
            UInt32 etype = apActor->GetCurrentProccesType();
            float time = 3600.0f / scale * ftimedelta;
            TESObjectREFR* pobj = pTarget;
            MoveActorTowardsGoalTimeDelta(apActor, pobj->GetLocationOnReference(), pTarget->GetParentCell(), pobj->GetWorldSpace(), time, distance);
            if (apActor->GetCurrentProccesType() != etype)
                return true;
        }
    }
    if (!pPack->IsActorAtRefTarget(apActor))
        return false;
    TESObjectREFR* pobj = pTarget;
    if (abInterateindex)
    {
        UInt32 count = 1;
        TESBoundObject* pboundObject = 0;
        bool bkill = false;
        if (pAquireObject)
        {
            if (!((ObjectstoAquire*)pAquireObject)->pRef || ((ObjectstoAquire*)pAquireObject)->pRef->IsDead(false) || !((ObjectstoAquire*)pAquireObject)->pRef->IsNPC())
            {
                count = ((ObjectstoAquire*)pAquireObject)->iamount;
                pboundObject = ((ObjectstoAquire*)pAquireObject)->pObject;
                iNumberItemsActivate -= count;
                if (((ObjectstoAquire*)pAquireObject)->pRef->IsDead(false))
                    bkill = true;
            }
            if ((SInt32)iNumberItemsActivate <= 0)
                AddToProcedureIndexRunning(apActor, 2);
        }
        bool batRef = false;
        if (pTarget->IsActor() && !bkill)
        {
            if (!pTarget->IsActor())
                batRef = true;
            else if (pTarget == pPlayer && pPlayer->IsSleepingorResting() && !pPlayer->btransporting)
            {
                pPlayer->SetSleeping(0, false);
                return false;
            }
            else if (pAquireObject)
            {
                if (((ObjectstoAquire*)pAquireObject)->ikillvalue > 0)
                {
                    EnterCombat(apActor, (Actor*)pTarget, 0, 0, 1, 0, 1, 0, 0, 1);
                    batRef = true;
                }
                else if (!((ObjectstoAquire*)pAquireObject)->istealvalue)
                    batRef = true;
                else
                    pTarget->Activate(apActor, 1, ((ObjectstoAquire*)pAquireObject)->pObject, count);
            }
            else
            {
                if (pTarget == pPlayer)
                    batRef = true;
                else
                {
                    AddToProcedureIndexRunning(apActor, 2);
                    return false;
                }
            }
        }
        else
            pTarget->Activate(apActor, 1, pboundObject, count);
        if (!batRef)
        {
            if (pAquireObject)
                ::operator delete((void*)pAquireObject);
            pAquireObject = 0;
            pTarget = 0;
        }
    }
    else if (!pobj->IsActor())
    {
        pTarget->Activate(apActor, 0, 0, 1);
    }
    else
    {
        if (pPack->GetPackType() == 2)
            apActor->GetCurrentAIProcess()->AddToProcedureIndexRunning(apActor, 2);
        else
        {
            if (pTarget == pPlayer && pPlayer->IsSleepingorResting())
            {
                if (!pPlayer->btransporting)
                {
                    pPlayer->SetSleeping(0, true);
                    return false;
                }
            }
            return true;
        }
    }
    if (pobj)
        pobj->RunScript();
    return true;
}

// Weapon reach of an actor.
// Formula terms of the attack chance.
// GLOBAL PC1.2.1 0x00B36D20 XB1.2.1 ? PC1.2 0x00B36D20 PC1.1 0x00AF625C PC1.0 0x00ADD3E4 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIMagicSpellMult;
// GLOBAL PC1.2.1 0x00B37308 XB1.2.1 ? PC1.2 0x00B37308 PC1.1 0x00AF5FF0 PC1.0 0x00ADD178 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fCombatVulnerabilityMod;
// GLOBAL PC1.2.1 0x00B37310 XB1.2.1 ? PC1.2 0x00B37310 PC1.1 0x00AF64C8 PC1.0 0x00ADD650 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fCombatRelativeDamageMod;
// GLOBAL PC1.2.1 0x00B37320 XB1.2.1 ? PC1.2 0x00B37320 PC1.1 0x00AF610C PC1.0 0x00ADD294 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fCombatDistanceMin;
// GLOBAL PC1.2.1 0x00B37318 XB1.2.1 ? PC1.2 0x00B37318 PC1.1 0x00AF5FE8 PC1.0 0x00ADD170 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fCombatDamageScale;
// Equips the default outfit of the actor.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006442B0 XB1.2.1 0x823E7350 PC1.2 0x00643ED0 PC1.1 0x00630440 PC1.0 0x00630660 XB1.0 ?.
void LowProcess::ProcessRemoveWorn(Actor* apActor, bool abInterateIndex)
{
    TESNPC* pnpc = dynamic_cast<TESNPC*>(apActor->GetObjectReference());
    TESCreature* pcreature = dynamic_cast<TESCreature*>(apActor->GetObjectReference());
    bool abweararmor = true;
    bool abwearweapon = true;
    if (pCurrentPackage)
    {
        if (this->pCurrentPackage->GetPackType() == 4)
        {
            abweararmor = false;
            abwearweapon = false;
        }
        else
        {
            if (pCurrentPackage->GetForceUnequipArmor())
                abweararmor = false;
            if (pCurrentPackage->GetForceUnequipWeapon())
                abwearweapon = false;
        }
    }
    if (pnpc)
        pnpc->InitDefaultWorn(apActor, abweararmor, abwearweapon, false, true);
    else if (pcreature)
        pcreature->InitDefaultWorn(apActor, abweararmor, abwearweapon, 1);
    if ((UInt8)abInterateIndex)
        AddToProcedureIndexRunning(apActor, 1);
}

// Runs the packages the actor missed while unloaded.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0064A380 XB1.2.1 0x823E9D88 PC1.2 0x00649FA0 PC1.1 0x00634600 PC1.0 0x00634850 XB1.0 ?.
void LowProcess::UpdateMissedPackages(MobileObject* apRef, bool abActionflag)
{
    Actor* apActor = dynamic_cast<Actor*>((MobileObject*)apRef);
    TESPackage* ppack = pCurrentPackage;
    if ((!apActor || ppack) && (((UInt8)(ppack->PackData.iPackFlags >> 2) & 1) || ppack->IsScriptPackage() || ((UInt8)(ppack->PackData.iPackFlags >> 1) & 1)))
    {
    }
    else
    {
        BSSimpleList<TESPackage*>* pList = new BSSimpleList<TESPackage*>;
        apActor->GetMissedPacks(pList, (float)GetLastDateProcessed());
        BSSimpleList<TESPackage*>* pmissedList = pList;
        TESObjectCELL* ptelcell = 0;
        TESWorldSpace* ptelworld = 0;
        bool bZMaxFlag = false;
        if (!pList->IsEmpty())
        {
            while (pmissedList)
            {
                if (pmissedList->IsEmpty())
                    break;
                TESPackage* pPack = pmissedList->m_item;
                TESObjectREFR* pTargetRef = 0;
                PackageTarget* pPackageTarget = pPack->GetPackageTarget();
                if (pPackageTarget)
                    pTargetRef = pPackageTarget->GetTargReference();
                SetLockedLocation(0);
                if (pPack->GetPackageConditions()->IsTrue(apActor, pTargetRef))
                {
                if (abActionflag)
                {
                    Script::SetActionFlag(pPack, apActor->GetExtra(), 0x200);
                    Script::SetActionFlag(this->pCurrentPackage, apActor->GetExtra(), 0x400);
                }
                pCurrentPackage = pPack;
                apActor->UnlockLockDoorsProcedure();
                SetLocationForPackage(apActor);
                switch ((SInt8)pPack->GetPackType())
                {
                case 5:
                case 6:
                    apActor->SetLocationOnReference(pPack->GetLocationCoord(apActor));
                    ptelcell = pPack->GetLocationCell(apActor);
                    ptelworld = pPack->GetLocationWorld(apActor);
                    if (pPack->GetPackageLocation() && pPack->GetPackageLocation()->GetLocType() == PLT_CELL)
                    {
                        bZMaxFlag = true;
                        break;
                    }
                    bZMaxFlag = false;
                    break;
                case 0:
                    if (!pPack->GetPackageTarget())
                    {
                        apActor->SetLocationOnReference(pPack->GetLocationCoord(apActor));
                        ptelcell = pPack->GetLocationCell(apActor);
                        ptelworld = pPack->GetLocationWorld(apActor);
                        bZMaxFlag = false;
                    }
                    else
                    {
                        TESObjectREFR* pref = pPack->GetPackageTarget()->GetTargReference();
                        if (pref && !((UInt8)(pref->GetFormFlags() >> 5) & 1))
                        {
                            apActor->SetLocationOnReference(pref->GetLocationOnReference());
                            bZMaxFlag = true;
                            if (!pref->IsActor() && !((UInt8)(pref->GetFormFlags() >> 11) & 1) && !((UInt8)(pref->GetFormFlags() >> 5) & 1))
                                pref->Activate(apActor, 0, 0, 1);
                            ptelcell = pref->GetParentCell();
                            ptelworld = pref->GetWorldSpace();
                        }
                        else
                        {
                            apActor->SetLocationOnReference(pPack->GetLocationCoord(apActor));
                            ptelcell = pPack->GetLocationCell(apActor);
                            ptelworld = pPack->GetLocationWorld(apActor);
                            bZMaxFlag = false;
                        }
                    }
                    break;
                case 3:
                    apActor->SetLocationOnReference(pPack->GetLocationCoord(apActor));
                    ptelcell = pPack->GetLocationCell(apActor);
                    ptelworld = pPack->GetLocationWorld(apActor);
                    if (pPack->GetPackageLocation() && pPack->GetPackageLocation()->GetLocReference())
                    {
                        bZMaxFlag = true;
                        break;
                    }
                    bZMaxFlag = false;
                    break;
                case 4:
                    apActor->SetLocationOnReference(pPack->GetLocationCoord(apActor));
                    ptelcell = pPack->GetLocationCell(apActor);
                    ptelworld = pPack->GetLocationWorld(apActor);
                    if (pPack->GetPackageLocation() && pPack->GetPackageLocation()->GetLocReference())
                    {
                        bZMaxFlag = true;
                        break;
                    }
                    bZMaxFlag = false;
                    break;
                case 1:
                    if (pPack->GetPackageTarget() && (pPack->GetPackageTarget()->GetTargReference() || pPack->GetPackageTarget()->GetTargObject() || pPack->GetPackageTarget()->GetTargObjectType()))
                    {
                        TESObjectREFR* pref = pPack->GetPackageTarget()->GetTargReference();
                        if (pref && !((UInt8)(pref->GetFormFlags() >> 5) & 1) && pref != pPlayer)
                        {
                            apActor->SetLocationOnReference(pref->GetLocationOnReference());
                            ptelcell = pref->GetParentCell();
                            ptelworld = pref->GetWorldSpace();
                            bZMaxFlag = false;
                        }
                    }
                    break;
                }
                apActor->UnlockLockDoorsProcedure();
                if (pPack->GetOncePerDay())
                    apActor->GetExtra()->SetRunOnceExtraPackage(pPack, appCalendar.GetDay());
                if (pPack->GetLockDoorsAtEnd())
                    pDataHandler->EnumReferencesCloseToPoint(apActor->GetParentCell(), apActor->GetLocationOnReference(), 5000.0f, apActor->GetLocationOnReference(), 5000.0f, LowProcess::LockDoorsatLocation, (intptr_t)apActor);
                else if (pPack->GetUnlockDoorsAtEnd())
                    pDataHandler->EnumReferencesCloseToPoint(apActor->GetParentCell(), apActor->GetLocationOnReference(), 5000.0f, apActor->GetLocationOnReference(), 5000.0f, LowProcess::UnLockDoorsatLocation, (intptr_t)apActor);
                }
                pmissedList = pmissedList->m_pkNext;
            }
            pList->RemoveAll();
            delete pList;
            if (ptelcell || ptelworld)
            {
                if (bZMaxFlag)
                    apActor->SetAngleOnReferenceX(3.402823466e+38f);
                TESObjectREFR::MoveRefToNewSpace(apActor, ptelcell, ptelworld);
                pCurrentPackage = 0;
            }
        }
        delete pmissedList;
    }
    apActor->GetCurrentAIProcess()->SetLockedLocation(0);
}

// Moves the actor along its low path towards a point.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00644E50 XB1.2.1 0x823EA750 PC1.2 0x00644A70 PC1.1 0x00630AC0 PC1.0 0x00630CE0 XB1.0 ?.
bool LowProcess::MoveActorTowardsGoal(Actor* apActor, const NiPoint3& aDestPt, TESObjectCELL* apDestIntCell, TESWorldSpace* apDestWorld, float afDestRadius)
{
    if (apActor == pPlayer)
    {
        if (!pPathSystem)
            CreatePathSystem();
        if (pPathSystem->IsLowPathTargetListEmpty())
            apActor->SetPosition(aDestPt);
        else
            apActor->SetPosition(pPathSystem->GetCurrentLowTargetCoord());
        if (GetCurrentFurniture() && GetFurnitureMarker())
        {
            pPlayer->SetHeading(((FurnitureMark*)GetFurnitureMarker())->GetHeading());
            return true;
        }
        if (pPlayer->GetHorse())
        {
            pPlayer->SetHeading(pPlayer->GetHorse()->GetHeading() + 1.5707963705062866f);
        }
        return true;
    }
    if (!apActor || GetMovementStoped())
        return true;
    if (!pPathSystem || pPathSystem->IsLowPathTargetListEmpty())
    {
        if (!pPathSystem)
            CreatePathSystem();
        if (pPathSystem->IsLowPathTargetListEmpty())
        {
            NiPoint3 pdestPoint = aDestPt;
            TESObjectREFR* ptarget = (TESObjectREFR*)GetTarget();
            if (!apActor->IsSwimming() && ptarget && ptarget->IsActor() && ((Actor*)ptarget)->IsSwimming())
                pdestPoint.z = pdestPoint.z - apActor->GetHeight();
            bool bpathfound = false;
            if (bUseBackgroundPathing.uValue.b)
            {
                pPathBuilder->BuildPathForActor(apActor, apDestIntCell, apDestWorld, pdestPoint, pPlayer->IsSleepingorResting());
                bool bgoodpath = false;
                if (pPathBuilder->CheckPathForActor(apActor, bgoodpath))
                {
                    if (bgoodpath)
                        bpathfound = true;
                    else
                        apActor->InitiateMovementBlockedPackage(0, 0);
                }
            }
            else if (pPathSystem->BuildLowPathForActor(apActor, pdestPoint, apDestIntCell, apDestWorld))
                bpathfound = true;
            else
                apActor->InitiateMovementBlockedPackage(0, 0);
            if (bpathfound)
            {
            pPathSystem->BuildPathToPoint(apActor, pPathSystem->GetCurrentLowTargetCoord(), false);
            if (pPathSystem->IsLowPathTargetListEmpty())
            {
                apActor->SetMovementComplete(1);
                return true;
            }
            }
            else
                return false;
        }
    }
    {
        TESObjectREFR* pdoorref;
        if (apActor->GetHorse() && pPathSystem && (pdoorref = pPathSystem->GetCurrentLowTargetReference()) != 0 && pdoorref->GetTeleport()
            && pdoorref->GetDistanceFromReference(apActor, false) <= 800.0f)
        {
            if (!apActor->GetHorse()->IsMountPointClear())
                apActor->GetHorse()->InitiateClearMountPositionPackage();
            apActor->InitiateDisMountHorsePackage();
            return false;
        }
    }
    pPathSystem->SetDestRadius(afDestRadius);
    {
        PROCESS_TYPE eoldtype = apActor->GetCurrentProccesType();
        if (!pPathSystem->IsActorAtCurrentLowTarget(apActor))
        {
            if (!apActor->IsCreature() && !apActor->GetHorse() && apActor->GetCurrentAIProcess()->ShouldActorRideHorse(apActor, 0))
                return false;
            pPathSystem->MoveActor(apActor);
        }
        if (eoldtype != apActor->GetCurrentProccesType())
            return true;
        if (pPathSystem->IsActorAtCurrentLowTarget(apActor))
        {
            if (!pPathSystem->IsHighPathTargetListEmpty())
            {
                PathHigh* ppathhigh = GetPathSystemHigh();
                if (ppathhigh)
                {
                    ppathhigh->InitHighPathData();
                    apActor->SetMovementComplete(1);
                }
            }
            if (!pPathSystem->MoveActorToNextLowPathStep(apActor))
                return false;
            if (!pPathSystem || eoldtype != apActor->GetCurrentProccesType() || eoldtype != apActor->GetDesiredProcessLevel())
                return true;
        }
    }
    if (pPathSystem->IsLowPathTargetListEmpty())
        apActor->SetMovementComplete(1);
    return true;
}

// Chance that an attack on the target succeeds.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006481B0 XB1.2.1 0x823EFBE0 PC1.2 0x00647DD0 PC1.1 0x006360D0 PC1.0 0x00636320 XB1.0 ?.
float LowProcess::GetPotentialThreatDamage(Actor* apActor, Actor* apTarget)
{
    double armorSkill = apTarget->GetActorValue(ActorValue::RESIST_NORMAL_WEAPONS);
    float farmorpotential = (float)(apTarget->GetArmorRating() / 100.0f * armorSkill);
    double luck = apTarget->GetActorValue(ActorValue::WILLPOWER) * 0.005;
    float fmagicresistance = (float)(apTarget->GetActorValue(ActorValue::RESIST_MAGIC) + luck);
    float fweapondamage = 0.0f;
    if (!apActor->GetCurrentAIProcess()->GetCurrentWeapon(true))
    {
        float ffatiguedamage = 0.0f;
        CombatFormulas::CalcHandToHandDamage(apActor->GetActorValue((ActorValue::Index)ActorValue::HANDTOHAND), apActor->GetActorValue(ActorValue::LUCK), apActor->GetActorValue(ActorValue::STRENGTH),
                                             apActor->GetFatiguePercentage(), 1, fweapondamage, ffatiguedamage);
    }
    else
    {
        ItemChange* puseWeapon = apActor->GetCurrentAIProcess()->GetCurrentWeapon(true);
        TESObjectWEAP* pweapon;
        if (puseWeapon && (pweapon = dynamic_cast<TESObjectWEAP*>((TESBoundObject*)puseWeapon->GetContainerObject())) != 0)
        {
            fweapondamage = apActor->GetCurrentAIProcess()->GetWeaponScore();
            if (fweapondamage <= 0.0f)
            {
                fweapondamage = CombatController::CalcWeaponScore(apActor, apActor->GetCurrentAIProcess()->GetCurrentWeapon(true));
                apActor->GetCurrentAIProcess()->SetWeaponScore(fweapondamage);
            }
        }
    }
    float fweaponpotential = fweapondamage / 100.0f;
    BSSimpleList<SpellItem*>* pspellhead = apActor->FindSpells(true);
    float fSpellpotential = 0.0f;
    CombatMagicItem* pMeleeMagic = 0;
    CombatMagicItem* pRangedMagic = 0;
    if (pspellhead)
    {
        for (BSSimpleList<SpellItem*>* pspelllist = pspellhead; pspelllist && pspelllist->m_item;)
        {
            SpellItem* spell = pspelllist->m_item;
            pspelllist = pspelllist->m_pkNext;
            EffectItem* peffectitem = spell->GetCostliestEffect((MagicSystem::Range)3, false);
            if (peffectitem->data.iRange == MagicSystem::TARGET)
            {
                if (GetAIMagicSpellScore(apActor->GetSpellCost(spell)) > 0.0f)
                {
                    if (!pRangedMagic)
                        pRangedMagic = new CombatMagicItem(spell, 0);
                    else
                        pRangedMagic->pMagicItem = spell;
                }
            }
            else if (peffectitem->data.iRange == MagicSystem::TOUCH)
            {
                if (GetAIMagicSpellScore(apActor->GetSpellCost(spell)) > 0.0f)
                {
                    if (!pMeleeMagic)
                        pMeleeMagic = new CombatMagicItem(spell, 0);
                    else
                        pMeleeMagic->pMagicItem = spell;
                }
            }
        }
        CombatMagicItem* chosen = pMeleeMagic;
        if (chosen || (chosen = pRangedMagic) != 0)
            fSpellpotential = (float)(apActor->GetActorValue(chosen->pMagicItem->GetAssociatedSkill()) * 0.0f / 100.0f);
    }
    float offense = fweaponpotential - farmorpotential;
    float guard = fSpellpotential - fmagicresistance;
    float fDamage = offense > guard ? fweapondamage : 0.0f;
    float fdistance = apActor->GetDistanceFromReference(apTarget, false);
    float fPriority = CombatFormulas::GetInitialTargetValue(apActor->GetBaseActorFloatValue(ActorValue::HEALTH), (float)apActor->GetActorValue(ActorValue::HEALTH),
                                (float)(SInt32)apTarget->GetActorBase(false)->GetHealth(), fDamage, fdistance);
    if (pspellhead)
    {
        pspellhead->RemoveAll();
        delete pspellhead;
    }
    delete pMeleeMagic;
    delete pRangedMagic;
    if (fPriority <= 0.0f)
        fPriority = 1.0f;
    return fPriority;
}

// Applies a number of simulated attacks to the package target.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006485B0 XB1.2.1 0x823F01E0 PC1.2 0x006481D0 PC1.1 0x006364A0 PC1.0 0x006366F0 XB1.0 ?.
void LowProcess::PerformOneRoundofCombat(Actor* apAttacker, SInt32 iaRounds)
{
    Actor* ptarget = dynamic_cast<Actor*>(apAttacker->GetCurrentPackageTarget());
    if (!ptarget || ptarget->IsDead(false))
    {
        apAttacker->EndInterruptPackage();
        return;
    }
    if (ptarget == pPlayer)
        return;
    double armorSkill = ptarget->GetActorValue(ActorValue::RESIST_NORMAL_WEAPONS);
    float farmorpotential = (float)(ptarget->GetArmorRating() / 100.0f * armorSkill);
    double luck = ptarget->GetActorValue(ActorValue::WILLPOWER) * 0.005;
    float fmagicresistance = (float)(ptarget->GetActorValue(ActorValue::RESIST_MAGIC) + luck);
    float fweapondamage = 0.0f;
    if (!apAttacker->GetCurrentAIProcess()->GetCurrentWeapon(true))
    {
        float ffatiguedamage = 0.0f;
        CombatFormulas::CalcHandToHandDamage(apAttacker->GetActorValue((ActorValue::Index)ActorValue::HANDTOHAND), apAttacker->GetActorValue(ActorValue::LUCK), apAttacker->GetActorValue(ActorValue::STRENGTH),
                                             apAttacker->GetFatiguePercentage(), 1, fweapondamage, ffatiguedamage);
    }
    else
    {
        ItemChange* puseWeapon = apAttacker->GetCurrentAIProcess()->GetCurrentWeapon(true);
        TESObjectWEAP* pweapon = puseWeapon ? dynamic_cast<TESObjectWEAP*>((TESBoundObject*)puseWeapon->GetContainerObject()) : 0;
        if (pweapon)
        {
            fweapondamage = apAttacker->GetCurrentAIProcess()->GetWeaponScore();
            if (fweapondamage <= 0.0f)
            {
                fweapondamage = CombatController::CalcWeaponScore(apAttacker, apAttacker->GetCurrentAIProcess()->GetCurrentWeapon(true));
                apAttacker->GetCurrentAIProcess()->SetWeaponScore(fweapondamage);
            }
        }
    }
    float fweaponpotential = fweapondamage / 100.0f;
    BSSimpleList<SpellItem*>* pspellhead = apAttacker->FindSpells(true);
    float fSpellpotential = 0.0f;
    float afScore = 0.0f;
    CombatMagicItem* pMeleeMagic = 0;
    CombatMagicItem* pRangedMagic = 0;
    if (pspellhead)
    {
        BSSimpleList<SpellItem*>* pspelllist = pspellhead;
        while (pspelllist && pspelllist->m_item)
        {
            SpellItem* spell = pspelllist->m_item;
            pspelllist = pspelllist->m_pkNext;
            EffectItem* peffectitem = spell->GetCostliestEffect((MagicSystem::Range)3, false);
            if (peffectitem->GetRange() == MagicSystem::TARGET)
            {
                if (GetAIMagicSpellScore(apAttacker->GetSpellCost(spell)) > 0.0f)
                {
                    if (!pRangedMagic)
                        pRangedMagic = new CombatMagicItem(spell, 0);
                    else
                        pRangedMagic->pMagicItem = spell;
                }
            }
            else if (peffectitem->GetRange() == MagicSystem::TOUCH)
            {
                if (GetAIMagicSpellScore(apAttacker->GetSpellCost(spell)) > 0.0f)
                {
                    if (!pMeleeMagic)
                        pMeleeMagic = new CombatMagicItem(spell, 0);
                    else
                        pMeleeMagic->pMagicItem = spell;
                }
            }
        }
    }
    for (; iaRounds; --iaRounds)
    {
        if (!apAttacker->IsInCombat(true))
            return;
        CombatMagicItem* chosen = pMeleeMagic;
        if (chosen || (chosen = pRangedMagic) != 0)
            fSpellpotential = (float)(apAttacker->GetActorValue(chosen->pMagicItem->GetAssociatedSkill()) * 0.0f / 100.0f);
        ptarget->GameModActorValue(ActorValue::HEALTH, (fweaponpotential -= farmorpotential) > (fSpellpotential -= fmagicresistance) ? (float)(fweapondamage * -1.0) : (float)(afScore
 * -1.0), apAttacker);
        if (ptarget->IsDead(false))
            apAttacker->EndInterruptPackage();
    }
    if (pspellhead)
    {
        pspellhead->RemoveAll();
        delete pspellhead;
    }
}

// GLOBAL PC1.2.1 0x00B36AA0 XB1.2.1 ? PC1.2 0x00B36AA0 PC1.1 0x00AF5C98 PC1.0 0x00ADD098 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIEscortWaitDistanceInterior;
// GLOBAL PC1.2.1 0x00B36A98 XB1.2.1 ? PC1.2 0x00B36A98 PC1.1 0x00AF5BE8 PC1.0 0x00ADCDD0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIEscortWaitDistanceExterior;

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006497F0 XB1.2.1 0x823E8C38 PC1.2 0x00649410 PC1.1 0x00633B30 PC1.0 0x00633D80 XB1.0 ?.
void LowProcess::Update(MobileObject* apRef)
{
    char string[300];
    if (!apRef)
        return;
    float fHour = appCalendar.GetHour();
    Actor* apActor = dynamic_cast<Actor*>((MobileObject*)apRef);
    if (apActor)
    {
        TESPackage* ppack = pCurrentPackage;
        if (CheckforNewPackage(apActor, false))
        {
            ClearCurrentDataforProcess(apActor);
            ppack = this->pCurrentPackage;
            apActor->AlertAccompanyToPackageChange();
            SetLocationForPackage(apActor);
            PackageTarget* ptarget = pCurrentPackage->GetPackageTarget();
            if (ptarget && ptarget->GetTargType())
                iNumberItemsActivate = ptarget->GetTargValue();
        }
        if (pCurrentPackage && pCurrentPackage->ePROCEDURE_TYPE != PACKAGE_PROCEDURE_NONE
            && !((pPlayer->GetisInJail() || pPlayer->bEscapedfromJail) && (pCurrentPackage->GetWaiting())))
        {
            ResetTarget();
            switch (Procedure_Action[pCurrentPackage->ePROCEDURE_TYPE][iCurrentProcedureIndex])
            {
            case 0:
            {
                TESObjectREFR* pRef = (TESObjectREFR*)pGenericLocation;
                if (!pCurrentPackage->IsActorAtLocation(apActor, false, -1.0f))
                {
                    if (!pPathSystem)
                    {
                        if (!SetupPathFinding(apActor, pCurrentPackage->GetLocationCoord(apActor), pCurrentPackage->GetLocationCell(apActor), pCurrentPackage->GetLocationWorld(apActor)))
                            return;
                    }
                    TESGlobal* ptimescale = (TESGlobal*)TESForm::GetFormByNumericID(0x3A);
                    float fhour = appCalendar.GetHour();
                    if (fhour < apActor->GetLastTimeProcessed())
                        fhour += 24.0f;
                    float ftimedelta = fhour - apActor->GetLastTimeProcessed();
                    ftimedelta = (3600.0f / ptimescale->GetValue()) * ftimedelta;
                    float fradius = pCurrentPackage->GetRadiusofPackage(apActor, 1);
                    if (pCurrentPackage->GetPackType() == PTYPE_WANDER)
                        fradius = 0.0f;
                    MoveActorTowardsGoalTimeDelta(apActor, pCurrentPackage->GetLocationCoord(apActor), pCurrentPackage->GetLocationCell(apActor), pCurrentPackage->GetLocationWorld(apActor),
                            ftimedelta, fradius);
                    if (apActor->GetCurrentAIProcess()->GetProcessLevel() != PROCESS_TYPE_LOW || !pCurrentPackage->IsActorAtLocation(apActor, false, -1.0f))
                        break;
                    if (!bLockedLocation)
                    {
                        if (pCurrentPackage->GetLockDoorsAtLocation())
                            pDataHandler->EnumReferencesCloseToPoint(apActor->GetParentCell(), apActor->GetLocationOnReference(), 5000.0f, apActor->GetLocationOnReference(), 5000.0f,
                                                       LowProcess::LockDoorsatLocation, (intptr_t)apActor);
                        bLockedLocation = 1;
                    }
                    if (pCurrentPackage->GetUnlockDoorsAtLocation())
                        pDataHandler->EnumReferencesCloseToPoint(apActor->GetParentCell(), apActor->GetLocationOnReference(), 5000.0f, apActor->GetLocationOnReference(), 5000.0f,
                                                   LowProcess::UnLockDoorsatLocation, (intptr_t)apActor);
                    AddToProcedureIndexRunning(apActor, 1);
                    if ((pRef && pRef->GetObjectReference() == pXMarkerHeading)
                        || (pCurrentPackage->GetPackageLocation() && pCurrentPackage->GetPackageLocation()->GetLocType() == PLT_EDITORLOC))
                    {
                        float ftargetangle;
                        if (pRef)
                            ftargetangle = pRef->GetData()->Angle.z;
                        else
                            ftargetangle = apActor->GetStartingAngle().z;
                        apActor->SetHeading(ftargetangle);
                    }
                    break;
                }
                if (!bLockedLocation)
                {
                    if (pCurrentPackage->GetLockDoorsAtLocation())
                        pDataHandler->EnumReferencesCloseToPoint(apActor->GetParentCell(), apActor->GetLocationOnReference(), 5000.0f, apActor->GetLocationOnReference(), 5000.0f,
                                                   LowProcess::LockDoorsatLocation, (intptr_t)apActor);
                    bLockedLocation = 1;
                }
                if (pCurrentPackage->GetUnlockDoorsAtLocation())
                    pDataHandler->EnumReferencesCloseToPoint(apActor->GetParentCell(), apActor->GetLocationOnReference(), 5000.0f, apActor->GetLocationOnReference(), 5000.0f,
                                               LowProcess::UnLockDoorsatLocation, (intptr_t)apActor);
                if ((pRef && pRef->GetObjectReference() == pXMarkerHeading)
                    || (pCurrentPackage->GetPackageLocation() && pCurrentPackage->GetPackageLocation()->GetLocType() == PLT_EDITORLOC))
                {
                    float ftargetangle;
                    if (pRef)
                        ftargetangle = pRef->GetData()->Angle.z;
                    else
                        ftargetangle = apActor->GetStartingAngle().z;
                    apActor->SetHeading(ftargetangle);
                }
                AddToProcedureIndexRunning(apActor, 1);
                break;
            }
            case 27:
                ProcessAim(apActor);
                break;
            case 41:
                ProcessMovementBlockedWait(apActor);
                break;
            case 35:
                ProcessChooseSpell(apActor);
                break;
            case 43:
                AddToProcedureIndexRunning(apActor, 2);
                break;
            case 10:
                ProcessFlee(apActor);
                break;
            case 36:
                ProcessFleeNonCombat(apActor);
                break;
            case 37:
                ProcessRemoveWorn(apActor, 1);
                break;
            case 28:
                ProcessNotify(apActor);
                break;
            case 26:
                ProcessCast(apActor);
                break;
            case 40:
                ProcessSummonCreatureDefend(apActor);
                break;
            case 29:
                ProcessAccompany(apActor);
                break;
            case 30:
                ProcessUseItemAt(apActor);
                break;
            case 17:
                if (!pTarget)
                    SetTargetForPackage(apActor);
                if (pTarget && pTarget != pPlayer && pTarget->IsActor())
                    CreateFollowforEscort(apActor, pCurrentPackage, 1);
                AddToProcedureIndexRunning(apActor, 1);
                break;
            case 14:
                ProcessActivate(apActor, false);
                break;
            case 3:
                ProcessAquire(apActor);
                break;
            case 12:
                apActor->EndInterruptPackage();
                break;
            case 8:
                ProcessAlarm(apActor);
                break;
            case 15:
                ProcessPursue(apActor, 0, 1, -1);
                break;
            case 2:
                ProcessActivate(apActor, true);
                break;
            case 24:
                DismountTheHorse(apActor);
                break;
            case 23:
                MountTheHorse(apActor);
                break;
            case 1:
                if (pCurrentPackage->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_EXPLORE_AQUIRE_GENERIC)
                    AddToProcedureIndexRunning(apActor, -1);
                break;
            case 4:
                if (Interface::GetTargetREFR() == apActor)
                {
                    const char* packageName = PackageTypeNames[(SInt8)pCurrentPackage->GetPackType()];
                    sprintf(string, "%s is sleeping with %s", apActor->GetFullName(), packageName);
                    Interface::PrintLine(string);
                }
                break;
            case 5:
                if (Interface::GetTargetREFR() == apActor)
                {
                    const char* packageName = PackageTypeNames[(SInt8)pCurrentPackage->GetPackType()];
                    sprintf(string, "%s is eating with %s", apActor->GetFullName(), packageName);
                    Interface::PrintLine(string);
                }
                break;
            case 6:
                ProcessFollow(apActor, 1, -1, 0);
                break;
            case 32:
                ProcessAmbushWait(apActor);
                break;
            case 13:
                if (!pTarget)
                    SetTargetForPackage(apActor);
                if (!pTarget || pTarget->GetDelete())
                {
                    AddToProcedureIndexRunning(apActor, 1);
                    break;
                }
                if (ppack->GetWaiting())
                {
                    if (!pPlayer->IsPlayerFollower(apActor) && pPlayer->GetNumberOfFollowers() < iNumberActorsAllowedToFollowPlayer.uValue.i)
                        pCurrentPackage->SetWaiting(false);
                    break;
                }
                if (ppack->GetPackType() == PTYPE_DIALOGUE)
                    break;
                if (ppack->GetPackType() == PTYPE_FOLLOW)
                {
                    float distance = (float)(SInt32)ppack->GetPackageTarget()->GetTargValue();
                    if (apActor->GetDistanceFromReference(pTarget, false) <= distance)
                        AddToProcedureIndexRunning(apActor, 1);
                }
                else
                {
                    SInt32 idistpack = ppack->GetPackageTarget()->GetTargValue();
                    if (idistpack <= 0)
                        idistpack = 200;
                    float fwaitdistance;
                    if (apActor->GetParentCell() && apActor->GetParentCell()->GetInterior())
                        fwaitdistance = *fAIEscortWaitDistanceInterior.GetFloatPtr();
                    else
                        fwaitdistance = idistpack * *fAIEscortWaitDistanceExterior.GetFloatPtr();
                    if (apActor->GetDistanceFromReference(pTarget, false) <= fwaitdistance * 0.5f)
                        AddToProcedureIndexRunning(apActor, 1);
                }
                break;
            case 7:
                switch ((SInt8)pCurrentPackage->GetPackType())
                {
                case PTYPE_FOLLOW:
                case PTYPE_ESCORT:
                case PTYPE_ACCOMPANY:
                case PTYPE_FLEE:
                    ProcessEscort(apActor);
                    break;
                }
                break;
            case 9:
                ProcessCombat(apActor);
                break;
            }
            if (apActor->GetCurrentProccesType() == PROCESS_TYPE_LOW && pCurrentPackage && Procedure_Action[pCurrentPackage->ePROCEDURE_TYPE][this->iCurrentProcedureIndex] == 0x2C)
            {
                SetIsAggressor(0);
                if (pCurrentPackage && !pCurrentPackage->ePROCEDURE_TYPE && !pCurrentPackage->IsActorAtLocation(apActor, false, -1.0f))
                {
                    AddToProcedureIndexRunning(apActor, -1);
                    return;
                }
                Script::SetActionFlag(pCurrentPackage, apActor->GetExtra(), 0x400);
                if (pCurrentPackage && pCurrentPackage->GetOncePerDay())
                    apActor->GetExtra()->SetRunOnceExtraPackage(pCurrentPackage, appCalendar.GetDay());
                if (pCurrentPackage && pCurrentPackage->GetIsCreated())
                    apActor->EndInterruptPackage();
                if (Interface::GetTargetREFR() == apActor)
                {
                    const char* packageName = PackageTypeNames[(SInt8)pCurrentPackage->GetPackType()];
                    sprintf(string, "%s is done with %s", apActor->GetFullName(), packageName);
                    Interface::PrintLine(string);
                }
                if (pAquireObject)
                    operator delete((void*)pAquireObject);
                pAquireObject = 0;
                BSSimpleList<ObjectstoAquire*>* list = &ObjectList;
                while (list->m_pkNext || list->m_item)
                {
                    ObjectstoAquire* pobj = list->m_item;
                    if (pobj)
                        delete pobj;
                    list->Remove(pobj);
                }
                TESPackage* old = pCurrentPackage;
                if (old && !old->GetPackageSchedule()->GetDuration())
                {
                    SetCurrentPackage(apActor);
                    fPackageStartTime = fHour;
                    if (old != pCurrentPackage)
                        this->iCurrentProcedureIndex = 0;
                }
            }
        }
    }
    if (bUseBackgroundPathing.uValue.b && apActor && pPathBuilder)
    {
        if (pPathBuilder->ActorHasPathQueued(apActor))
            return;
        pPathBuilder->RemovePathForActor(apActor);
    }
    apRef->GetCurrentAIProcess()->ComputeLastTimeProcessed();
}

// FUNCTION PC1.2.1 0x00648CB0 XB1.2.1 0x823E54D8 PC1.2 0x006488D0 PC1.1 0x00632BF0 PC1.0 0x00632E40 XB1.0 ?.
LowProcess::~LowProcess()
{
    if (pPathSystem)
        delete pPathSystem;
    if (pCurrentPackage && pCurrentPackage->GetIsCreated())
    {
        if (pSaveLoadGame->GetLoading())
            pSaveLoadGame->DeleteForm(this->pCurrentPackage);
        else if (pCurrentPackage)
            delete pCurrentPackage;
    }
    pCurrentPackage = 0;
    if (pAquireObject)
    {
        if (pSavedAquireObject == pAquireObject)
            pSavedAquireObject = 0;
        operator delete((void*)pAquireObject);
        pAquireObject = 0;
    }
    if (pSavedAquireObject)
    {
        operator delete((void*)pSavedAquireObject);
        pSavedAquireObject = 0;
    }
    while (!ObjectList.IsEmpty())
    {
        ObjectstoAquire* pobj = ObjectList.m_item;
        ObjectList.Remove(pobj);
        if (pobj)
            delete pobj;
    }
    GenericLocationsList.RemoveAll();
    pGenericLocation = 0;
    while (!TempObjectList.IsEmpty())
    {
        ObjectstoAquire* pobj = TempObjectList.m_item;
        TempObjectList.Remove(pobj);
        if (pobj)
            delete pobj;
    }
    TempLocList.RemoveAll();
    if (pObjecttoAquire)
        delete (TESForm*)pObjecttoAquire;
}

// FUNCTION PC1.2.1 0x00648C60 XB1.2.1 0x823F0BD8 PC1.2 0x00648880 PC1.1 0x00636B20 PC1.0 0x00636D70 XB1.0 ?.
template class NiTMapBase<DFALL<LP_LOCK_DATA>,LowProcess *,LP_LOCK_DATA>;

// FUNCTION PC1.2.1 0x00648C80 XB1.2.1 0x823F0C90 PC1.2 0x006488A0 PC1.1 0x00636BB0 PC1.0 0x00636E20 XB1.0 ?.
template class NiTMapBase<DFALL<LP_LOCK_DATA >, LowProcess *, LP_LOCK_DATA >;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00628400 XB1.2.1 ? PC1.2 0x006281E0 PC1.1 0x006192B0 PC1.0 0x006193E0 XB1.0 ?.
void HighProcess::ProcessKill(Actor* actor)
{
    if (!pTarget)
        return;
    if (pTarget->IsDead(false))
        ProcessActivate(actor, false);
    else
        EnterCombat(actor, (Actor*)pTarget, 0, 0, 1, 1, 0, 0, 0, 1);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00648E40 XB1.2.1 0x823E5C58 PC1.2 0x00648A60 PC1.1 0x00632D40 PC1.0 0x00632F90 XB1.0 ?.
void LowProcess::SetCurrentPackage(Actor* apActor)
{
    UInt32 uiFormID;
    TESPackage* pnewPackage = apActor->GetPackage();
    if (pCurrentPackage && pnewPackage != pCurrentPackage && (!pnewPackage || !(uiFormID = pnewPackage->GetFormID(), pDataHandler->IsFormIDCreated(uiFormID))))
        apActor->RemoveChange(CHANGE_ACTOR_NONSAVED_PACKAGE | CHANGE_ACTOR_INTERRUPT_PACKAGE);
    this->pCurrentPackage = pnewPackage;
    if (pnewPackage && (!pnewPackage->GetPackageLocation() || pnewPackage->GetPackageLocation()->GetLocType() == PLT_CURRLOC))
        apActor->SetPackageStartLocation(apActor->GetWorldSpace(), apActor->GetParentCell(), apActor->GetLocationOnReference(), apActor->GetData()->Angle.z);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00647BD0 XB1.2.1 0x823EF340 PC1.2 0x006477F0 PC1.1 0x00635B90 PC1.0 0x00635DE0 XB1.0 ?.
void LowProcess::BuildMulitTargetObjectList(Actor* apActor, TESObjectREFR* pref, PACKAGE_OBJECT_TYPE eType)
{
    TESContainer* pCont;
    InventoryChanges* pchange;
    if (!pref || !(pCont = pref->HasContainer()) || !(pchange = InventoryChanges::GetInventoryChanges(pref, pCont)))
    {
        TESObjectCELL* pCell = apActor->GetParentCell();
        NiPoint3 pointB = apActor->GetLocationOnReference();
        eFormType = eType;
        pDataHandler->EnumReferencesCloseToPoint(pCell, pointB, fAIAcquireObjectDistance.uValue.f, apActor->GetLocationOnReference(), fAIAcquireObjectDistance.uValue.f,
                                   EvaluateReferenceforAquire, (intptr_t)apActor);
        eFormType = POTYPE_NONE;
        pObjecttoAquire = 0;
        EvaluateOrderAquireList(apActor);
        return;
    }
    switch (eType)
    {
    case POTYPE_COMBATWEAR:
    {
        SInt32 icount = pchange->GetCount();
        for (SInt32 i = 0; i < icount; i++)
        {
            ItemChange* pitem = pchange->GetItembyIndex(i);
            if (pitem)
            {
            TESObjectARMO* parmo = dynamic_cast<TESObjectARMO*>(pitem->GetContainerObject());
            TESObjectWEAP* pweap = dynamic_cast<TESObjectWEAP*>(pitem->GetContainerObject());
            TESAmmo* pammo = dynamic_cast<TESAmmo*>(pitem->GetContainerObject());
            if (parmo || pweap || pammo)
            {
                ObjectstoAquire* paquire = new ObjectstoAquire;
                paquire->pObject = pitem->GetContainerObject();
                paquire->iamount = pitem->GetCount();
                paquire->pRef = pref;
                paquire->eType = AQUIRE_TYPE_NOOWNED_CONTAINER;
                ObjectList.AddHead(paquire);
            }
            delete pitem;
            }
        }
        break;
    }
    case POTYPE_WEAR:
    {
        SInt32 icount = pchange->GetCount();
        for (SInt32 i = 0; i < icount; i++)
        {
            ItemChange* pitem = pchange->GetItembyIndex(i);
            if (pitem)
            {
            TESObjectARMO* parmo = dynamic_cast<TESObjectARMO*>(pitem->GetContainerObject());
            TESObjectWEAP* pweap = dynamic_cast<TESObjectWEAP*>(pitem->GetContainerObject());
            TESAmmo* pammo = dynamic_cast<TESAmmo*>(pitem->GetContainerObject());
            TESObjectCLOT* pcloth = dynamic_cast<TESObjectCLOT*>(pitem->GetContainerObject());
            if (parmo || pweap || pammo || pcloth)
            {
                ObjectstoAquire* paquire = new ObjectstoAquire;
                paquire->pObject = pitem->GetContainerObject();
                paquire->iamount = pitem->GetCount();
                paquire->pRef = pref;
                paquire->eType = AQUIRE_TYPE_NOOWNED_CONTAINER;
                ObjectList.AddHead(paquire);
            }
            delete pitem;
            }
        }
        break;
    }
    case POTYPE_WEAP:
    {
        SInt32 icount = pchange->GetCount();
        for (SInt32 i = 0; i < icount; i++)
        {
            ItemChange* pitem = pchange->GetItembyIndex(i);
            if (pitem)
            {
            if (dynamic_cast<TESObjectWEAP*>(pitem->GetContainerObject()))
            {
                ObjectstoAquire* paquire = new ObjectstoAquire;
                paquire->pObject = pitem->GetContainerObject();
                paquire->iamount = pitem->GetCount();
                paquire->pRef = pref;
                paquire->eType = AQUIRE_TYPE_NOOWNED_CONTAINER;
                ObjectList.AddHead(paquire);
            }
            delete pitem;
            }
        }
        break;
    }
    case POTYPE_WEAP_MELEE:
    {
        SInt32 icount = pchange->GetCount();
        for (SInt32 i = 0; i < icount; i++)
        {
            ItemChange* pitem = pchange->GetItembyIndex(i);
            if (pitem)
            {
            TESObjectWEAP* pweap = dynamic_cast<TESObjectWEAP*>(pitem->GetContainerObject());
            if (pweap && (SInt8)pweap->GetWeaponType() <= WEAPON_BLUNT_TWO_HAND)
            {
                ObjectstoAquire* paquire = new ObjectstoAquire;
                paquire->pObject = pitem->GetContainerObject();
                paquire->iamount = pitem->GetCount();
                paquire->pRef = pref;
                paquire->eType = AQUIRE_TYPE_NOOWNED_CONTAINER;
                ObjectList.AddHead(paquire);
            }
            delete pitem;
            }
        }
        break;
    }
    case POTYPE_WEAP_RANGED:
    {
        SInt32 icount = pchange->GetCount();
        for (SInt32 i = 0; i < icount; i++)
        {
            ItemChange* pitem = pchange->GetItembyIndex(i);
            if (pitem)
            {
            TESObjectWEAP* pweap = dynamic_cast<TESObjectWEAP*>(pitem->GetContainerObject());
            if (pweap && (SInt8)pweap->GetWeaponType() > WEAPON_BLUNT_TWO_HAND)
            {
                ObjectstoAquire* paquire = new ObjectstoAquire;
                paquire->pObject = pitem->GetContainerObject();
                paquire->iamount = pitem->GetCount();
                paquire->pRef = pref;
                paquire->eType = AQUIRE_TYPE_NOOWNED_CONTAINER;
                ObjectList.AddHead(paquire);
            }
            delete pitem;
            }
        }
        break;
    }
    }
}

// Stores three values at +4, +8 and +0xC.
// Name src: inferred.
// FUNCTION PC1.2.1 0x006438D0 XB1.2.1 0x823F0C80 PC1.2 0x006434F0 PC1.1 0x00632B10 PC1.0 0x00632D50 XB1.0 ?.
void __stdcall SetValues(UInt32* apOut, UInt32 auiA, UInt32 auiB, UInt32 auiC)
{
    apOut[1] = auiA;
    apOut[2] = auiB;
    apOut[3] = auiC;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void LowProcess::ProcessSleep(class Actor * apActor)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void LowProcess::ProcessEat(class Actor * apActor)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void LowProcess::ProcessVampireFeed(class Actor * apActor)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void LowProcess::ProcessChooseSpell(class Actor * apActor)
{
}


// Callback for references near a moved actor.

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TESPackage::GetAllowsSwim()
{
    return ((PackData.iPackFlags >> 18) & 1) ? true : false;
}
