// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Pathfinding/PathAvoider.cpp).
#include "BSHavok/bhkAvoidBox.h"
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
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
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
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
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
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkcollide/collector/raycollector/hkClosestRayHitCollector.h>
#include <hkdynamics/Phantom/hkAabbPhantom.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <intrin.h>
#include <math.h>
#include <mbstring.h>
#include <new>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/BSDoorHavokController.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Audio/ImpactMixer.h"
#include "Oblivion/Misc/MoviePlayer.h"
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
#include "TESShared/GlobalFunc.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathAvoider.h"
#include "Oblivion/Pathfinding/PathBuilder.h"
#include "Oblivion/Pathfinding/PathHigh.h"
#include "Oblivion/Pathfinding/WaypointNode.h"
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
#include "TESShared/InventoryChanges.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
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
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Renderer.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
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
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESCreature.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectDOOR.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESSound.h"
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
#include "BSHavok/bhkSimpleShapePhantom.h"
#include "BSHavok/bhkSphereShape.h"
#include <hkdynamics/world/hkWorldObject.h>
#include <hkvisualize/type/hkColor.h>
#include "TESShared/Havok/ViewCaster.h"
#include <hkcollide/collector/raycollector/hkAllRayHitCollector.h>
#include <hkcollide/shape/hkShapeRayCastOutput.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
#include "BSHavok/bhkShapePhantom.h"
#include "BSHavok/bhkUtilFunctions.h"

#if OBLIVION_VERSION >= OBLIVION_1_1_425
#define FOOTSTEP_SOUND_FLAGS 0x410A
#else
// 1.1 change: footstep and landing sounds are fetched with flags 0x410A instead of 0x210A.
#define FOOTSTEP_SOUND_FLAGS 0x210A
#endif
float RandomFloat(float max);

// FUNCTION PC1.2.1 0x00680DC0 XB1.2.1 ? PC1.2 0x00680750 PC1.1 0x0066AA90 PC1.0 0x0066AE20 XB1.0 ?.
PathAvoider::PathAvoider()
{
    spDrawNode = 0;
    fTargetAngle = 0.0f;
    cState = 0;
    cLastState = 0;
    pLastDoor = 0;
    fDoorTime = 0.0f;
    fLastActorAngle = 0.0f;
    fLastAvoidAngle = 0.0f;
    fWaitTime = 0.0f;
    fAvoidTime = 0.0f;
    HitData.Clear();
}

// Resets the avoidance timers and hit data.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00680C90 XB1.2.1 ? PC1.2 0x00680620 PC1.1 0x0066A900 PC1.0 0x0066AC50 XB1.0 ?.
void PathAvoider::InitAvoidData()
{
    fLastActorAngle = 0.0f;
    fLastAvoidAngle = 0.0f;
    fWaitTime = 0.0f;
    fAvoidTime = 0.0f;
    HitData.Clear();
}

// Out-of-line spDrawNode assignment (NiPointer<NiNode>::operator=) that PathHigh calls.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00680E20 XB1.2.1 ? PC1.2 0x006807B0 PC1.1 0x0066AB80 PC1.0 0x0066AF10 XB1.0 ?.
void PathAvoider::SetDrawNode(NiNode* apNode)
{
    spDrawNode = apNode;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00680CB0 XB1.2.1 ? PC1.2 0x00680640 PC1.1 0x0066A920 PC1.0 0x0066AC70 XB1.0 ?.
AVOID_STATE PathAvoider::GetAvoidState()
{
    return (AVOID_STATE)((SInt8)cState);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0046CAF0 XB1.2.1 ? PC1.2 F0x0046C9F0 PC1.1 F0x004665B0 PC1.0 F0x0066AC80 XB1.0 ?.
void PathAvoider::SetAvoidState(AVOID_STATE aeState)
{
    cState = aeState;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00680D10 XB1.2.1 ? PC1.2 0x006806A0 PC1.1 0x0066A940 PC1.0 0x0066ACC0 XB1.0 ?.
float PathAvoider::GetTargetAngle()
{
    return fTargetAngle;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00680CD0 XB1.2.1 ? PC1.2 0x00680660 PC1.1 F0x007042D0 PC1.0 F0x0066AC90 XB1.0 ?.
void PathAvoider::SetWaitTime(float afTime)
{
    fWaitTime = afTime;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00680CE0 XB1.2.1 ? PC1.2 0x00680670 PC1.1 F0x0068B340 PC1.0 0x0066ACA0 XB1.0 ?.
void PathAvoider::SetAngleTime(float afTime)
{
    fAngleTime = afTime;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00680D00 XB1.2.1 ? PC1.2 0x00680690 PC1.1 0x0066A930 PC1.0 0x0066ACB0 XB1.0 ?.
void PathAvoider::SetAvoidTime(float afTime)
{
    fAvoidTime = afTime;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00680E70 XB1.2.1 0x82437040 PC1.2 0x00680800 PC1.1 0x0066A950 PC1.0 0x0066ACD0 XB1.0 ?.
void PathAvoider::SetTargetAngle(float afAngle)
{
    fTargetAngle = afAngle;
    if (afAngle < 0.0f)
        fTargetAngle = (float)fmod(afAngle + 6.2831855f, 6.2831855f);
    else if (afAngle >= 6.2831855f)
        fTargetAngle = (float)fmod(afAngle, 6.2831855f);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00680D30 XB1.2.1 0x824370A8 PC1.2 0x006806C0 PC1.1 0x0066A9B0 PC1.0 0x0066AD40 XB1.0 ?.
void PathAvoider::SetLastActorAngle(Actor* apMobile)
{
    if (apMobile)
        fLastActorAngle = apMobile->GetHeading();
    else
        fLastActorAngle = 0.0f;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00680D20 XB1.2.1 ? PC1.2 0x006806B0 PC1.1 F0x0068B360 PC1.0 0x0066AD30 XB1.0 ?.
void PathAvoider::SetLastAvoidAngle(float afAngle)
{
    fLastAvoidAngle = afAngle;
}

// Whether the reference is in front of the mobile object within a range.

// GLOBAL PC1.2.1 0x00B3A4A0 XB1.2.1 0x82A74B4C PC1.2 0x00B3A4A0 PC1.1 0x00AFA24C PC1.0 0x00AE0FC0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPathAvoidanceCreatureIntLimit;
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00680D60 XB1.2.1 0x8243D3F8 PC1.2 0x006806F0 PC1.1 0x0066A9E0 PC1.0 0x0066AD70 XB1.0 ?.
bool PathAvoider::ClearLastDoor()
{
    bool bCleared = false;
    if (pLastDoor)
    {
        pLastDoor = 0;
        fDoorTime = 0.0f;
        bCleared = true;
        char ptempstring[260];
        sprintf(ptempstring, "Clearing last door.");
        Interface::PrintLine(ptempstring);
    }
    return bCleared;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00680EE0 XB1.2.1 0x82437360 PC1.2 0x00680870 PC1.1 0x0066AA40 PC1.0 0x0066ADD0 XB1.0 ?.
bool PathAvoider::GetActorUsesSmartAvoidance(Actor* apActor)
{
    bool result = false;
    if (apActor)
    {
        if (!apActor->IsCreature() || (float)apActor->GetActorValue(ActorValue::INTELLIGENCE) > fPathAvoidanceCreatureIntLimit.uValue.f)
            result = true;
    }
    return result;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00681A60 XB1.2.1 0x82438190 PC1.2 0x006813F0 PC1.1 0x0066B640 PC1.0 0x0066B9D0 XB1.0 ?.
bool PathAvoider::CalcHitData(Actor* apActor, AVOID_HIT_DATA& aData)
{
    bool bretval = false;
    bhkCharacterController* pController;
    if (apActor && (pController = apActor->GetCharController()) != 0 && pController->spAvoidBox)
    {
        hkAvoidBox* pBox = **(bhkAvoidBox*)pController->spAvoidBox;
        if (pBox && pBox->QNumCollidables())
        {
            for (SInt32 i = 0; i < pBox->QNumCollidables(); ++i)
            {
                hkCollidable* pcol = pBox->GetCollidable(i);
                NiAVObject* p3D = GetAVObjectForCollidable(pcol);
                TESObjectREFR* pcolref = TESObjectREFR::FindReferenceFor3D(p3D);
                Actor* pcolactor = 0;
                if (pcolref && pcolref->IsActor())
                {
                    pcolactor = (Actor*)pcolref;
                    if (pcolref == pPlayer)
                        continue;
                }
                if (pcol)
                {
                    if (!pcolref)
                        continue;
                    UInt32 layer = pcol->getCollisionFilterInfo() & 0x3F;
                    switch (layer)
                    {
                    case 12:
                    case 14:
                    case 16:
                        if (!pcolref->GetDangerous())
                            continue;
                    }
                }
                if (!pcolref)
                    continue;
                if (!aData.pAvoidDoor && pcolref->GetObjectReference()->GetFormType() == DOOR_ID)
                {
                }
                else if (!aData.pAvoidActor && pcolactor)
                {
                }
                else if (pcolref->GetObjectReference()->GetFormType() != ACTI_ID || !pcolref->GetDangerous())
                    continue;
                if (pcolactor)
                {
                    if (!PathAvoider::IsRefInTheWay(apActor, pcolactor, 0.5f))
                    {
                        if (!pcolactor->IsHorse())
                            continue;
                        if (!PathAvoider::IsRefInTheWay(apActor, pcolref, 0.25f) && !PathAvoider::IsRefInTheWay(apActor, pcolref, 1.0f))
                            continue;
                    }
                    aData.pAvoidActor = (Actor*)pcolactor;
                    bretval = true;
                    continue;
                }
                SInt32 type = pcolref->GetObjectReference()->GetFormType();
                switch (type)
                {
                case 0x18:
                {
                    if (!PathAvoider::IsRefInTheWay(apActor, pcolref, 0.5f))
                        continue;
                    if (pcolref->GetTeleport())
                        continue;
                    TESObjectDOOR* pbasedoor = (TESObjectDOOR*)pcolref->GetObjectReference();
                    if (!pbasedoor || pbasedoor->IsRandomDoor())
                        continue;
                    NiNode* pdoornode = (NiNode*)NiObject::DynamicCast(&NiNode::ms_RTTI, pcolref->Get3D());
                    if (!pdoornode->GetAt(0) || !pdoornode->GetAt(0)->GetControllers())
                        continue;
                    NiControllerManager* pmanager = (NiControllerManager*)NiObject::DynamicCast(
                        &NiControllerManager::ms_RTTI, pdoornode->GetAt(0)->GetControllers());
                    if (!pmanager || !pmanager->GetSequenceByName("Open"))
                        continue;
                    bool bmustpick = false;
                    if (TESObjectDOOR::CanActorOpenDoor(pcolref, (Actor*)apActor, bmustpick) && !bmustpick
                        && GetActorUsesSmartAvoidance((Actor*)apActor))
                        aData.pAvoidDoor = (TESObjectREFR*)pcolref;
                    else
                        aData.bDanger = true;
                    bretval = true;
                    break;
                }
                case 0x12:
                    if (PathAvoider::IsRefInTheWay(apActor, pcolref, 0.25f) || PathAvoider::IsRefInTheWay(apActor, pcolref, 0.5f)
                        || PathAvoider::IsRefInTheWay(apActor, pcolref, 1.0f))
                    {
                        aData.bDanger = true;
                        bretval = true;
                    }
                    break;
                }
            }
        }
    }
    return bretval;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00681D90 XB1.2.1 ? PC1.2 0x00681720 PC1.1 0x0066B960 PC1.0 0x0066BCF0 XB1.0 ?.
bool PathAvoider::CollectAvoidanceData(Actor* apMobile)
{
    if (!apMobile || bhkAvoidBox::bNoAvoidance)
        return false;
    AVOID_HIT_DATA* pData = &HitData;
    memset(pData, 0, sizeof(AVOID_HIT_DATA));
    bool bResult = false;
    bhkCharacterController* pController = apMobile->GetCharController();
    if (pController && !pController->getState())
    {
        if (PathAvoider::CalcHitData(apMobile, *pData))
            bResult = true;
    }
    return bResult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006814B0 XB1.2.1 0x82438608 PC1.2 0x00680E40 PC1.1 0x0066B280 PC1.0 0x0066B610 XB1.0 ?.
bool PathAvoider::IsRefInTheWay(Actor* apActor, TESObjectREFR* apRef, float afHeightPercent)
{
    bool bretval = false;
    PathMiddleHigh* ppath;
    BaseProcess* pProcess;
    if (apActor && apRef && (pProcess = apActor->GetCurrentAIProcess()) != 0 && (ppath = (PathMiddleHigh*)pProcess->GetPathSystemHigh()) != 0 && !ppath->IsHighPathTargetListEmpty())
    {
        NiPoint3 nextpoint = ppath->GetCurrentHighTargetCoord();
        NiPoint3 movedir = nextpoint - apActor->GetData()->Location;
        float fDist = 3.402823466e+38f;
        if (((PathHigh*)ppath)->IsHighPathTargetOnly())
            fDist = movedir.Length() * 0.1428767293691635f;
        float fheading = apActor->GetHeading();
        if (apActor->CheckMoveMode(2))
        {
            fheading = fheading - 3.1415927f;
            if (fheading < 0.0f)
                fheading = fheading + 6.2831855f;
        }
        float fTolerance = 0.01f;
        if (apActor->IsInCombat(true))
            fTolerance = 0.1f;
        float fDiff = PathHigh::GetZAngleFromVector(movedir) - fheading;
        if (fabs(fDiff) < fTolerance)
        {
            hkClosestRayHitCollector collector;
            bhkPickData pd;
            hkAabbPhantom* pPhantom = PathAvoider::GetActorAvoidBox(apActor);
            pd.m_filterInfo = (pPhantom->getCollidable()->getBroadPhaseHandle()->m_collisionFilterInfo & ~0x2A) | 0x15;
            pd.SetClosestCollector(&collector);
            NiPoint3 dir(0.0f, 1.0f, 0.0f);
            NiMatrix3 rot = NiMatrix3::IDENTITY;
            rot.MakeZRotation(apActor->GetHeading());
            dir = rot * dir;
            hkVector4 kMin = pPhantom->m_aabb.m_min;
            hkVector4 kMax = pPhantom->m_aabb.m_max;
            kMin.broadcast(1);
            kMax.broadcast(1);
            float fHeight = hkSimdReal(_mm_sub_ss(kMax.getQuad(), kMin.getQuad()));
            float fRange = fHeight;
            if (!apActor->GetInterior())
                fRange = fHeight + 7.1438365f;
            fRange = fRange > fDist ? fDist : fRange;
            {
                hkVector4 len;
                NI2HK(&len, &dir);
                len.normalize3();
                len.mul4(fRange);
                pd.SetLength(len);
            }
            {
                NiPoint3 from = apActor->GetData()->Location;
                from.z = apActor->GetHeight() * afHeightPercent + from.z;
                NI2HK(&pd.m_from, &from);
            }
            bhkWorld* pw = (bhkWorld*)GetbhkWorldFromhkWorld(pPhantom->getWorld());
            if (pw && pw->PickObject(pd))
            {
                NiAVObject* ppick3D = GetAVObjectForCollidable((hkCollidable*)pd.m_rootCollidable);
                TESObjectREFR* ppickref = TESObjectREFR::FindReferenceFor3D(ppick3D);
                if (ppickref == apRef)
                    bretval = true;
            }
        }
    }
    return bretval;
}

// Bounds of the rigid body of the character controller of an object.
// Type location src: inferred.
// CLASS AVOID_BOX_DATA. Name src: OR PDB
struct AVOID_BOX_DATA
{
    NiPoint3 BoxMin;                // 00. Name src: OR PDB
    NiPoint3 BoxMax;                // 0C. Name src: OR PDB
    NiPoint3 BoxSize;               // 18. Name src: OR PDB
    NiPoint3 BoxPos;               // 24. Name src: OR PDB
};

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00680F60 XB1.2.1 0x82437168 PC1.2 0x006808F0 PC1.1 0x0066AC00 PC1.0 0x0066AF90 XB1.0 ?.
void PathAvoider::CalcAvoidBoxData(Actor* apActor, AVOID_BOX_DATA& aData)
{
    memset(&aData, 0, sizeof(AVOID_BOX_DATA));
    if (!apActor)
        return;
    bhkCharacterController* pController = apActor->GetCharController();
    if (!pController)
        return;
    bhkAvoidBox* pHolder = pController->spAvoidBox;
    if (!pHolder)
        return;
    hkAvoidBox* pBody = **pHolder;
    if (!pBody)
        return;
    const hkAabb& kBounds = pBody->getAabb();
    HK2NI(&aData.BoxMin, &kBounds.m_min);
    HK2NI(&aData.BoxMax, &kBounds.m_max);
    aData.BoxSize = aData.BoxMax - aData.BoxMin;
    aData.BoxPos = aData.BoxMax + aData.BoxMin;
    aData.BoxPos *= 0.5;
}

// The avoidance phantom of a mobile object's character controller.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00680F30 XB1.2.1 0x82437110 PC1.2 0x006808C0 PC1.1 0x0066ABD0 PC1.0 0x0066AF60 XB1.0 ?.
hkAvoidBox* PathAvoider::GetActorAvoidBox(Actor* apMobile)
{
    if (apMobile)
    {
        bhkCharacterController* pController = apMobile->GetCharController();
        if (pController && pController->spAvoidBox.m_pObject)
            return (hkAvoidBox*)((bhkAvoidBox*)pController->spAvoidBox)->GethkObject();
    }
    return 0;
}

#include "TESShared/BSTimer.h"
#include "Oblivion/Interface/Menus/LoadingMenu.h"
extern SettingT<GameSettingCollection> fPathAvoidanceWaitTimeLimit;

// Reacts to the obstacle in the hit data: opens a closed door in the way (waiting while it moves, remembering it
// for seven seconds), waits for an actor that walks the same way or that the package follows, otherwise angles away
// from it (further from horses). True when the avoidance state was set.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00681050 XB1.2.1 0x82437B18 PC1.2 0x006809E0 PC1.1 0x0066AD00 PC1.0 0x0066B090 XB1.0 ?.
bool PathAvoider::HandleRefAvoidance(Actor* apActor)
{
    bool bwait = false;
    bool bfollowing = false;
    bool bmoving = false;
    if (apActor)
    {
    if (HitData.pAvoidDoor)
    {
        if (pLastDoor == (TESObjectREFR*)HitData.pAvoidDoor)
        {
            char ptempstring[260];
            float ftimepassed = (float)(appTimer.GetPreciseTimeMs() - fDoorTime);
            if (ftimepassed > 7000.0f)
            {
                fDoorTime = 0.0f;
                pLastDoor = 0;
                sprintf(ptempstring, "Expiring last door.");
                Interface::PrintLine(ptempstring);
            }
            else
            {
                sprintf(ptempstring, "Ignoring same door.");
                Interface::PrintLine(ptempstring);
            }
        }
        if ((TESObjectREFR*)HitData.pAvoidDoor != pLastDoor)
        {
            DOOR_OPEN_STATE estate = ((TESObjectREFR*)HitData.pAvoidDoor)->GetDoorOpenState();
            switch (estate)
            {
            case DOOR_OPEN:
            case DOOR_CLOSED:
                if (!((TESObjectREFR*)HitData.pAvoidDoor)->Activate(apActor, 0, 0, 1))
                {
                    SetAvoidState(AVOIDING_FAILED);
                    return true;
                }
                if (((TESObjectREFR*)HitData.pAvoidDoor)->Get3D())
                {
                    ((TESObjectREFR*)HitData.pAvoidDoor)->DetachHavok();
                    BSDoorHavokController::AttachController((TESObjectREFR*)HitData.pAvoidDoor);
                }
                pLastDoor = (TESObjectREFR*)HitData.pAvoidDoor;
                fDoorTime = appTimer.GetPreciseTimeMs();
            case DOOR_OPENING:
            case DOOR_CLOSING:
                SetAvoidState(AVOIDING_WAITING);
                fWaitTime = 0.0f;
                break;
            }
            if (cState == 5)
            {
                apActor->ClearMoveMode(0x3F);
                fLastAvoidAngle = 0.0f;
                return true;
            }
        }
    }
    if (!HitData.pAvoidActor || (Actor*)HitData.pAvoidActor == apActor)
        return false;
    if (((Actor*)HitData.pAvoidActor)->IsMoving())
    {
        bmoving = true;
        if (fabs((float)(apActor->GetHeading() - ((Actor*)HitData.pAvoidActor)->GetHeading())) > 0.2617993950843811f)
            bwait = true;
    }
    TESPackage* ppack = apActor->GetCurrentPackage();
    if (ppack)
    {
        switch (ppack->GetPackType())
        {
        case PTYPE_FOLLOW:
            if (apActor->GetCurrentPackageTarget() == (TESObjectREFR*)HitData.pAvoidActor)
            {
                bwait = !bmoving;
                bfollowing = true;
            }
            break;
        case PTYPE_ESCORT:
            if (apActor->GetCurrentPackageTarget() == (TESObjectREFR*)HitData.pAvoidActor)
            {
                bwait = false;
                bfollowing = true;
            }
            break;
        }
    }
    if (!apActor->IsRunning() && !apActor->IsInCombat(true) && bwait)
    {
        if (Main::pDebugTextReference == apActor)
        {
            char ptempstring[260];
            sprintf(ptempstring, "Actor '%s' waiting for Actor '%s'.", apActor->GetFormEditorID(),
                ((Actor*)HitData.pAvoidActor)->GetFormEditorID());
            Interface::PrintLine(ptempstring);
        }
        SetAvoidState(AVOIDING_WAITING);
        fWaitTime = 0.0f;
        apActor->ClearMoveMode(0x3F);
        fLastAvoidAngle = 0.0f;
        return true;
    }
    if (((Actor*)HitData.pAvoidActor)->IsInCombat(true))
        return false;
    bool btooclose = true;
    PathMiddleHigh* ppath = apActor->GetCurrentAIProcess()->GetPathSystemHigh();
    if (ppath)
    {
        NiPoint3 diff = (ppath->GetCurrentHighTargetCoord() - *(NiPoint3*)&((Actor*)HitData.pAvoidActor)->GetData()->Location.x);
        diff.z = 0.0f;
        if (diff.Length() > 100.0f)
            btooclose = false;
    }
    if (bfollowing || bmoving || btooclose)
        return false;
    if (Main::pDebugTextReference == apActor)
    {
        char ptempstring[260];
        sprintf(ptempstring, "Actor '%s' angling away from Actor '%s'.", apActor->GetFormEditorID(),
            ((Actor*)HitData.pAvoidActor)->GetFormEditorID());
        Interface::PrintLine(ptempstring);
    }
    Actor* pAvoid = (Actor*)HitData.pAvoidActor;
    NiPoint3 kDir = (*((NiPoint3*)&pAvoid->GetLocationOnReference()) - apActor->GetLocationOnReference());
    float fangletoactor = PathHigh::GetZAngleFromVector(kDir);
    float fsign = -1.0f;
    SetAvoidState(AVOIDING_LEFTANGLE);
    if (fangletoactor < fTargetAngle)
    {
        fsign = 1.0f;
        SetAvoidState(AVOIDING_RIGHTANGLE);
    }
    float favoidangle = fabs(fangletoactor - fTargetAngle);
    if (favoidangle > 3.1415927f)
    {
        SetAvoidState(AVOIDING_LEFTANGLE);
        fsign = (float)(fsign * -1.0f);
    }
    float fboost = 1.0f;
    if (((Actor*)HitData.pAvoidActor)->IsHorse())
        fboost = 1.5f;
    SetTargetAngle((float)(fsign * 0.52359879f * fboost + fTargetAngle));
    fLastAvoidAngle = fsign;
    fAngleTime = (float)(*fPathAvoidanceWaitTimeLimit.GetFloatPtr() * 0.5f * fboost);
    fWaitTime = 0.0f;
    return true;
    }
    return false;
}

// Declarations of code that stayed in its original file.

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

class NiAVObject;
class TESObjectREFR;


// Builds a box of the given extents in a colour.

#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON) // the Xbox constant is a float (lfs)
static const float hkFactor = 0.142876729f;
#else
extern const double hkFactor;
#endif

// Declarations of code that stayed in its original file.
__declspec(noreturn) void ThrowVectorLengthError();

// Name src: EXE.
// FUNCTION PC1.2.1 0x006818D0 XB1.2.1 0x82438A48 PC1.2 0x00681260 PC1.1 0x0066B100 PC1.0 0x0066B490 XB1.0 ?.
void DrawHitData(Actor* apObject, struct AVOID_HIT_DATA* apHitData, NiNode* apParent)
{
    if (!apObject)
        return;
    bhkCharacterController* pController = apObject->GetCharController();
    if (!pController || !pController->spAvoidBox)
        return;
    hkAvoidBox* pPhantom = **pController->spAvoidBox;
    if (!pPhantom || !apParent)
        return;
    {
        AVOID_BOX_DATA kBounds;
        PathAvoider::CalcAvoidBoxData(apObject, kBounds);
    }
    for (SInt32 i = 0; i < pPhantom->QNumCollidables(); i++)
    {
        hkCollidable* pCollidable = pPhantom->GetCollidable(i);
        const hkShape* pHkShape = pCollidable->getShape();
        bhkShape* pShape = pHkShape ? (bhkShape*)pHkShape->getUserData() : 0;
        if (!pShape)
            continue;
        NiNode* pNode = new NiNode(0);
        pShape->BuildDisplayGeometry(pNode);
        NiPoint3 kPos;
        HK2NI(&kPos, &pCollidable->getTransform().getTranslation());
        pNode->SetTranslate(kPos);
        NiMatrix3 kRot;
        HK2NI(&kRot, &pCollidable->getTransform());

        pNode->SetRotate(kRot);
        apParent->AttachChild(pNode, true);
        pNode->UpdateProperties();
        pNode->UpdateEffects();
        pNode->Update(0.0f, false);
    }
}

extern SettingT<GameSettingCollection> fPathAvoidanceTimeOut;

// Updates the avoidance of an actor walking to a waypoint: aims at the waypoint, then by state waits (5), turns
// towards the target angle (3, 4) or checks for blocking objects, giving up on doors that cannot be avoided and
// stopping the movement when the avoidance ends.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00681DF0 XB1.2.1 0x82437410 PC1.2 0x00681780 PC1.1 0x0066B9C0 PC1.0 0x0066BD50 XB1.0 ?.
void PathAvoider::UpdateAvoidance(Actor* apActor, WaypointNode* apGoalNode)
{
    if (!apActor || !apGoalNode)
        return;
    NiPoint3 goalcoord = apGoalNode->GetCoord();
    NiNode* pavoidnode = 0;
    NiNode* pdrawnode = spDrawNode;
    if (pdrawnode && PathAvoider::bDebugAvoidance.uValue.b)
    {
        NiAVObject* pav = pdrawnode->GetObjectByName("AvoidNode");
        if (pav)
            pavoidnode = pav->IsNode();
        if (!pavoidnode)
        {
            pavoidnode = new NiNode(0);
            pavoidnode->AttachProperty(TESPathGrid::GetVertexColorProperty());
            pavoidnode->SetName("AvoidNode");
            NiWireframeProperty* pwf = new NiWireframeProperty;
            pwf->SetWireframe(true);
            pavoidnode->AttachProperty(pwf);
            pdrawnode->AttachChild(pavoidnode, true);
        }
        else
        {
            UInt32 ichildsize = pavoidnode->GetArrayCount();
            for (UInt32 i = 0; i < ichildsize; i++)
                pavoidnode->DetachChildAt(i);
            pavoidnode->RemoveAllChildren();
        }
    }
    NiPoint3 dir = goalcoord - apActor->GetLocationOnReference();
    float fdesiredangle = PathHigh::GetZAngleFromVector(dir);
    SetTargetAngle(fdesiredangle);
    AVOID_BOX_DATA boxdata;
    memset(&boxdata, 0, sizeof(boxdata));
    if (PathAvoider::bDebugAvoidance.uValue.b)
        PathAvoider::CalcAvoidBoxData(apActor, boxdata);
    float fframetime = appTimer.GetSeconds();
    float favoid = fAvoidTime;
    SInt32 iState = cState;
    switch (iState)
    {
    case 3:
    case 4:
        {
            float fangletime = fAngleTime - fframetime;
            if (fangletime > 0.0f)
            {
                fAngleTime = fangletime;
                SetTargetAngle(fLastAvoidAngle);
                cLastState = cState;
                SetLastActorAngle(apActor);
            }
            else
            {
                fAngleTime = 0.0f;
                SetAvoidState(AVOIDING_NONE);
                cLastState = 0;
                SetLastActorAngle(apActor);
                fLastAvoidAngle = 0.0f;
            }
            return;
        }
    case 5:
        {
            float fwait = fframetime + fWaitTime;
            if (fwait < fPathAvoidanceWaitTimeLimit.uValue.f)
            {
                fWaitTime = fwait;
                apActor->ClearMoveMode(0x3F);
                cLastState = cState;
                SetLastActorAngle(apActor);
            }
            else
            {
                apActor->ClearMoveMode(0x3F);
                fWaitTime = 0.0f;
                SetAvoidState(AVOIDING_NONE);
                cLastState = 0;
                SetLastActorAngle(apActor);
            }
            return;
        }
    }
    bool bavoidobject = CollectAvoidanceData(apActor);
    if (bavoidobject)
    {
        if (HitData.bDanger)
        {
            SetAvoidState(AVOIDING_FAILED);
            return;
        }
        SetAvoidState(AVOIDING_NONE);
        if (GetActorUsesSmartAvoidance(apActor) && HandleRefAvoidance(apActor))
        {
            cLastState = cState;
            SetLastActorAngle(apActor);
            return;
        }
    }
    else
    {
        fLastActorAngle = 0.0f;
        fLastAvoidAngle = 0.0f;
        SetAvoidState(AVOIDING_NONE);
        fWaitTime = 0.0f;
        fAvoidTime = 0.0f;
        HitData.Clear();
        favoid = 0.0f;
    }
    fAvoidTime = favoid;
    if (fPathAvoidanceTimeOut.uValue.f < favoid)
        SetAvoidState(AVOIDING_FAILED);
    if (pavoidnode)
    {
        NiColorA boxcolor(0.0f, 1.0f, 0.0f, 0.0f);
        if (bavoidobject)
            boxcolor = NiColorA(1.0f, 0.0f, 0.0f, 0.0f);
        else if (cState)
            boxcolor = NiColorA(1.0f, 1.0f, 0.0f, 0.0f);
        NiTriShape* pbox = MakeTriBox(boxdata.BoxSize.x, boxdata.BoxSize.y, boxdata.BoxSize.z, boxcolor);
        pbox->SetTranslate(boxdata.BoxPos);
        pavoidnode->AttachChild(pbox, true);
        pbox->UpdateProperties();
        pbox->UpdateEffects();
        pbox->Update(0.0f, false);
        DrawHitData(apActor, &HitData, pavoidnode);
        NiPoint3 kUp(0.0f, 50.0f, 0.0f);
        NiMatrix3 rot = NiMatrix3::IDENTITY;
        rot.MakeZRotation(fTargetAngle);
        dir = rot * kUp;
        NiPoint3 pos = apActor->GetLocationOnReference();
        pos.z += apActor->GetHeight() * 0.5f;
        NiColorA kLineColor(1.0f, 1.0f, 0.0f, 0.0f);
        NiLines* plines = MakeLine(pos, kLineColor, pos + dir, kLineColor);
        pavoidnode->AttachChild(plines, true);
        plines->UpdateProperties();
        plines->UpdateEffects();
        plines->Update(0.0f, false);
    }
    cLastState = cState;
    SetLastActorAngle(apActor);
}

// Plays the step of one foot of a reference near the listener: creatures play the foot sound of their base form,
// people the sound of the surface under them (water, the supporting material or the land texture) and of their
// armor weight, both with sneaking variants and 128 units lower; the player's steps use the foot volume.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x006B1210 XB1.2.1 0x8246E8F0 PC1.2 0x006B0BF0 PC1.1 0x00698440 PC1.0 0x006983A0 XB1.0 ?.
void ImpactMixer::PlayFootstep(TESObjectREFR* apRef, SInt32 aiFootType)
{
    TESForm* pArmorSound = 0;
    TESGameSoundHandle* pArmorHandle = 0;
    TESGameSoundHandle* pStepHandle = 0;
    bool bPlayer = false;
    if (TESGameSound::iImpactSoundCount >= ImpactMixer::iMaxImpactSoundCount.uValue.u)
        return;
    if (!ImpactMixer::pAudioManager)
        ImpactMixer::pAudioManager = appMain->GetAudioManager();
    NiPoint3 kPos = apRef->GetLocationOnReference();
    float fRange = ImpactMixer::fMaxFootstepDistance.uValue.f;
    if (Main::bSceneIsComplex)
        fRange *= 0.5f;
    NiPoint3 kDelta(ImpactMixer::pAudioManager->vListenerPosition.x, ImpactMixer::pAudioManager->vListenerPosition.y, ImpactMixer::pAudioManager->vListenerPosition.z);
    kDelta.x -= kPos.x;
    kDelta.y -= kPos.y;
    kDelta.z -= kPos.z;
    float fDistance = sqrtf(kDelta.x * kDelta.x + kDelta.y * kDelta.y + kDelta.z * kDelta.z);
    if (fDistance > fRange || !apRef->IsActor())
        return;
    Actor* pActor = dynamic_cast<Actor*>(apRef);
    if (pActor->IsCreature())
    {
        TESBoundObject* pBase = apRef->GetObjectReference();
        TESCreature* pCreature = dynamic_cast<TESCreature*>(pBase);
        const TESSound* pSound = pCreature->PickCreatureSound((CREATURE_SOUND_TYPE)aiFootType);
        if (!pSound || !ImpactMixer::pAudioManager)
            return;
        TESGameSoundHandle* pHandle = ImpactMixer::pAudioManager->GetSoundHandle(pSound->GetFormID(), FOOTSTEP_SOUND_FLAGS, 1);
        if (!pHandle)
            return;
        pHandle->SetPosition(kPos.x, kPos.y, kPos.z);
        ImpactMixer::pAudioManager->RegisterMovingSound(*(UInt32*)pHandle, apRef);
        pHandle->SetVolume(0.98f);
        pHandle->SetFrequency(RandomFloat(0.15f) + 1.0f);
        pHandle->Play(false);
        delete pHandle;
        return;
    }
    float fheight = 0.0f;
    TESObjectCELL* pCell = tes->GetInterior();
    bool bWater = false;
    UInt32 uiMaterial = 0;
    if (!pCell)
        pCell = pDataHandler->GetCellFromWorldCoord(kPos.x, kPos.y, tes->GetWorldSpace(), 0);
    if (!pActor->IsSwimming() && pActor->IsPointDeepUnderwater(kPos, pCell, 0.0005f)
        && ((pCell->GetInterior() && pCell->HasWater()) || (!pCell->GetInterior() && !pCell->GetOblivion())))
        bWater = true;
    if (!tes->GetInterior() && pCell && pCell->GetLand())
    {
        COORD_DATA cdata;
        pCell->GetLand()->GetCoordData(&cdata, kPos, true);
        TESLandTexture* pTexture = pCell->GetLand()->GetMainTexture(cdata.iBlock, cdata.iVertidx);
        uiMaterial = 0;
        if (bWater)
            uiMaterial = 8;
        else if (pActor && pActor->GetCharController() && pActor->GetCharController()->eSupportMaterial != MT_INVALID)
            uiMaterial = pActor->GetCharController()->eSupportMaterial;
        else if (pTexture)
        {
            uiMaterial = pTexture->GetHavokMaterialType();
            if (pCell->GetLandHeight(kPos, fheight))
                kPos.z = fheight;
        }
    }
    else if (!(bWater))
    {
        if (pActor && pActor->GetCharController())
            uiMaterial = pActor->GetCharController()->eSupportMaterial;
    }
    else
    {
        uiMaterial = 8;
    }
    ItemChange* pArmor = pActor->GetArmorBeingWorn(BO_FOOT);
    TESObjectARMO* pArmorForm = pArmor ? (TESObjectARMO*)pArmor->GetItemChangeObject() : 0;
    SInt32 iWeight = pArmorForm ? pArmorForm->GetArmorWeight() : -1;
    bool bSneaking = pActor->IsSneaking();
    SInt32 iMaterial = uiMaterial;
    if (iMaterial >= 15)
        iMaterial -= 15;
    SInt32 iStep;
    switch (iMaterial)
    {
    case 2:
        iStep = bSneaking ? 16 : 0;
        break;
    case 4:
        iStep = (bSneaking ? 16 : 0) + 1;
        break;
    case 0:
    case 30:
        iStep = (bSneaking ? 16 : 0) + 3;
        break;
    case 8:
        iStep = (bSneaking ? 16 : 0) + 4;
        break;
    case 9:
        iStep = (bSneaking ? 16 : 0) + 5;
        break;
    case 14:
        iStep = (bSneaking ? 16 : 0) + 6;
        break;
    case 5:
        iStep = (bSneaking ? 16 : 0) + 2;
        break;
    default:
        iStep = bSneaking ? 16 : 0;
        break;
    }
    switch (iWeight)
    {
    case 0:
        pArmorSound = bSneaking ? TESSound::pFootSounds[24] : TESSound::pFootSounds[8];
        break;
    case 1:
        pArmorSound = bSneaking ? TESSound::pFootSounds[23] : TESSound::pFootSounds[7];
        break;
    }
    if (pArmor)
        delete pArmor;
    TESForm* pStep = TESSound::pFootSounds[iStep];
    if (!pStep)
        return;
    if (ImpactMixer::pAudioManager)
    {
        pStepHandle = ImpactMixer::pAudioManager->GetSoundHandle(pStep->GetFormID(), FOOTSTEP_SOUND_FLAGS, 1);
        if (pArmorSound)
            pArmorHandle = ImpactMixer::pAudioManager->GetSoundHandle(pArmorSound->GetFormID(), FOOTSTEP_SOUND_FLAGS, 1);
    }
    if (apRef == (TESObjectREFR*)pPlayer)
        bPlayer = true;
    if (!pStepHandle)
        return;
    pStepHandle->SetPosition(kPos.x, kPos.y, kPos.z - 128.0f);
    ImpactMixer::pAudioManager->RegisterMovingSound(*(UInt32*)pStepHandle, apRef);
    pStepHandle->SetVolume(bPlayer ? *ImpactMixer::fPlayerFootVolume.GetFloatPtr() - RandomFloat(0.1f)
                                    : 1.0f - RandomFloat(0.1f));
    if (pArmorHandle)
    {
        pArmorHandle->SetPosition(kPos.x, kPos.y, kPos.z - 128.0f);
        ImpactMixer::pAudioManager->RegisterMovingSound(*(UInt32*)pArmorHandle, apRef);
        pArmorHandle->SetVolume(bPlayer ? *ImpactMixer::fPlayerFootVolume.GetFloatPtr() - RandomFloat(0.1f)
                                         : 1.0f - RandomFloat(0.1f));
        pArmorHandle->Play(false);
        delete pArmorHandle;
    }
    pStepHandle->Play(false);
    delete pStepHandle;
}

// INIT PC1.2.1 0x009FE6D0 XB1.2.1 ? PC1.2 0x009FE3F0 PC1.1 0x009D24D0 PC1.0 0x009C1EE0 XB1.0 ?.
// DEST PC1.2.1 0x00A25DD0 XB1.2.1 ? PC1.2 0x00A25AF0 PC1.1 0x009FA080 PC1.0 0x009E8A00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B15748 XB1.2.1 ? PC1.2 0x00B15748 PC1.1 0x00AFE8EC PC1.0 0x00AE50B0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> PathAvoider::bDisableAvoidance("bDisableAvoidance:Pathfinding", false);
// INIT PC1.2.1 0x009FE730 XB1.2.1 ? PC1.2 0x009FE450 PC1.1 0x009D24F0 PC1.0 0x009C1F00 XB1.0 ?.
// DEST PC1.2.1 0x00A25E00 XB1.2.1 ? PC1.2 0x00A25B20 PC1.1 0x009FA090 PC1.0 0x009E8A10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B15750 XB1.2.1 ? PC1.2 0x00B15750 PC1.1 0x00AFE8D4 PC1.0 0x00AE5098 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> PathAvoider::bDebugAvoidance("bDebugAvoidance:Pathfinding", false);

// Footstep sounds: 0-6 surfaces of people, 7/8 heavy/light armor, 9-14 surfaces of horses, then the sneaking
// variants of the people sounds (16-22) and of the armor sounds (23/24).

// Defined in Oblivion/Misc/Main.cpp.
// Defined in TESShared/TESDataHandler.cpp.

// Plays the footstep of an actor on a surface material (15 and up are the same materials again): horses and
// riders step with the horse's feet, actors deep in water splash, others play the surface sound and the sound
// of their armor weight.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x006B1900 XB1.2.1 0x8246F128 PC1.2 0x006B12E0 PC1.1 0x00698A80 PC1.0 0x006989F0 XB1.0 ?.
void ImpactMixer::PlayJumpLand(TESObjectREFR* apRef, MATERIAL_TYPE aiMaterial)
{
    TESForm* pArmorSound = 0;
    if (TESGameSound::iImpactSoundCount >= ImpactMixer::iMaxImpactSoundCount.uValue.u)
        return;
    if (aiMaterial >= MT_STAIRS)
        aiMaterial = (MATERIAL_TYPE)(aiMaterial - MT_STAIRS);
    if (!ImpactMixer::pAudioManager)
        ImpactMixer::pAudioManager = appMain->GetAudioManager();
    NiPoint3 loc = static_cast<Actor*>(apRef)->GetLocationOnReference();
    TESObjectCELL* pCell = tes->GetInterior();
    if (!static_cast<Actor*>(apRef)->IsActor())
        return;
    if (static_cast<Actor*>(apRef)->GetHorse() && !static_cast<Actor*>(apRef)->IsHorse())
    {
        ImpactMixer::PlayFootstep(static_cast<Actor*>(apRef)->GetHorse(), 0);
        ImpactMixer::PlayFootstep(static_cast<Actor*>(apRef)->GetHorse(), 1);
        return;
    }
    if (static_cast<Actor*>(apRef)->IsHorse())
    {
        ImpactMixer::PlayFootstep(static_cast<Actor*>(apRef), 0);
        ImpactMixer::PlayFootstep(static_cast<Actor*>(apRef), 1);
        return;
    }
    if (!pCell)
        pCell = pDataHandler->GetCellFromWorldCoord(loc.x, loc.y, tes->GetWorldSpace(), 0);
    if (static_cast<Actor*>(apRef)->IsActor() && pCell && ((pCell->GetInterior() && pCell->HasWater()) || !pCell->GetInterior())
        && !static_cast<Actor*>(apRef)->IsSwimming() && static_cast<Actor*>(apRef)->IsPointDeepUnderwater(loc, pCell, 0.0005f) && !pCell->GetOblivion())
    {
        TESGameSoundHandle* pSound = ImpactMixer::pAudioManager->GetSoundHandleByEditorName("FSTWaterLand", FOOTSTEP_SOUND_FLAGS, true);
        if (pSound)
        {
            pSound->SetPosition(loc.x, loc.y, loc.z);
            ImpactMixer::pAudioManager->RegisterMovingSound(*(UInt32*)pSound, static_cast<Actor*>(apRef));
            float fVolume = 0.95f - RandomFloat(0.1f);
            pSound->SetVolume(fVolume);
            pSound->Play(false);
            delete pSound;
        }
        return;
    }
    TESForm* pSurface;
    switch (aiMaterial)
    {
    case MT_GRASS:
        pSurface = TESSound::pFootSounds[10];
        break;
    case MT_METAL:
        pSurface = TESSound::pFootSounds[11];
        break;
    case MT_STONE:
    case MT_ELEVATOR:
        pSurface = TESSound::pFootSounds[12];
        break;
    case MT_WATER:
        pSurface = TESSound::pFootSounds[13];
        break;
    case MT_WOOD:
        pSurface = TESSound::pFootSounds[14];
        break;
    case MT_DIRT:
        pSurface = TESSound::pFootSounds[9];
        break;
    default:
        pSurface = TESSound::pFootSounds[9];
        break;
    }
    ItemChange* pArmor = static_cast<Actor*>(apRef)->GetArmorBeingWorn(BO_FOOT);
    TESObjectARMO* pForm = pArmor ? (TESObjectARMO*)pArmor->GetContainerObject() : 0;
    SInt32 iWeight = -1;
    if (pForm)
        iWeight = pForm->GetArmorWeight();
    switch (iWeight)
    {
    case 0:
        pArmorSound = TESSound::pFootSounds[8];
        break;
    case 1:
        pArmorSound = TESSound::pFootSounds[7];
        break;
    }
    if (pSurface)
    {
        TESGameSoundHandle* pSound = ImpactMixer::pAudioManager->GetSoundHandle(pSurface->GetFormID(), FOOTSTEP_SOUND_FLAGS, 1);
        if (pSound)
        {
            pSound->SetPosition(loc.x, loc.y, loc.z);
            ImpactMixer::pAudioManager->RegisterMovingSound(*(UInt32*)pSound, static_cast<Actor*>(apRef));
            float fVolume = 0.95f - RandomFloat(0.1f);
            pSound->SetVolume(fVolume);
            pSound->Play(false);
            delete pSound;
        }
    }
    if (pArmorSound)
    {
        TESGameSoundHandle* pSound = ImpactMixer::pAudioManager->GetSoundHandle(pArmorSound->GetFormID(), FOOTSTEP_SOUND_FLAGS, 1);
        if (pSound)
        {
            pSound->SetPosition(loc.x, loc.y, loc.z);
            ImpactMixer::pAudioManager->RegisterMovingSound(*(UInt32*)pSound, static_cast<Actor*>(apRef));
            float fVolume = 0.95f - RandomFloat(0.1f);
            pSound->SetVolume(fVolume);
            pSound->Play(false);
            delete pSound;
        }
    }
    if (pArmor)
        delete pArmor;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004A9720 XB1.2.1 ? PC1.2 F0x0065A6E0 PC1.1 F0x00646110 PC1.0 F0x004A20D0 XB1.0 ?.
float PathAvoider::GetAngleTime()
{
    return fAngleTime;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00680CF0 XB1.2.1 ? PC1.2 0x00680680 PC1.1 F0x004A1FA0 PC1.0 F0x004A20E0 XB1.0 ?.
float PathAvoider::GetAvoidTime()
{
    return fAvoidTime;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00680CC0 XB1.2.1 ? PC1.2 0x00680650 PC1.1 F0x004A1F90 PC1.0 F0x004A20C0 XB1.0 ?.
float PathAvoider::GetWaitTime()
{
    return fWaitTime;
}

// FUNCTION PC1.2.1 F0x00538B60 XB1.2.1 ? PC1.2 F0x00538B70 PC1.1 0x0066AAF0 PC1.0 0x0066AE80 XB1.0 ?.
PathAvoider::~PathAvoider()
{
    spDrawNode = 0;
}

// FUNCTION PC1.2.1 0x00538B60 XB1.2.1 ? PC1.2 0x00538B70 PC1.1 0x0052D410 PC1.0 0x0052D980 XB1.0 ?.
ViewCaster::~ViewCaster()
{
    spShapePhantom = 0;
}
