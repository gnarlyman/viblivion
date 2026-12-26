// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Magic/MagicFormulas.cpp).
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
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
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/Tile.h"
#include <stdexcept>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <string.h>
#include "TESShared/GamePlayFormulas.h"
#include "TESShared/Magic/MagicFormulas.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TES.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>
#include "OblivionVersion.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "BSShared/BSUtilities.h"
#include <hkbase/memory/hkMemory.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/collector/bodypaircollector/hkAllCdBodyPairCollector.h>
#include <hkcollide/collector/raycollector/hkAllRayHitCollector.h>
#include <hkcollide/util/hkAabbUtil.h>
#include <hkdynamics/action/hkUnaryAction.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkinternal/collide/broadphase/hkBroadPhase.h>
#include <hkmath/hkMath.h>
#include <hkutilities/mousespring/hkMouseSpringAction.h>
#include <hkvisualize/type/hkColor.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatExtraData.h"
#include <time.h>
#include "BSHavok/bhkBlendCollisionObjectAddRotation.h"
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkForceController.h"
#include "BSHavok/bhkMouseSpringAction.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkPCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkShapeCollection.h"
#include "BSHavok/bhkShapePhantom.h"
#include "BSHavok/bhkSimpleShapePhantom.h"
#include "BSHavok/bhkSphereShape.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSFurnitureMarker.h"
#include "BSShared/BSUtilities.h"
#include "BSShared/BSXFlags.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoneLODController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoundingVolume.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBBlock.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBChip.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBDynamicSet.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObjectPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCollisionObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiIntegerExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArrayImpl.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include <hkbase/memory/hkMemory.h>
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/collector/bodypaircollector/hkAllCdBodyPairCollector.h>
#include <hkcollide/collector/raycollector/hkAllRayHitCollector.h>
#include <hkcollide/util/hkAabbUtil.h>
#include <hkdynamics/action/hkUnaryAction.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkinternal/collide/broadphase/hkBroadPhase.h>
#include <hkmath/hkMath.h>
#include <hkutilities/mousespring/hkMouseSpringAction.h>
#include <hkvisualize/type/hkColor.h>
#include <intrin.h>
#include <math.h>
#include <mbstring.h>
#include <new>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/DefaultCombatStyle.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/FleePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/LowProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MiddleLowProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Audio/ImpactMixer.h"
#include "Oblivion/Dialogue/DialogueItem.h"
#include "Oblivion/Dialogue/DialogueResponse.h"
#include "Oblivion/Misc/calendar.h"
#include "TESShared/Havok/HitCaster.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/FaderManager.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/BookMenu.h"
#include "Oblivion/Interface/Menus/HUDInfoMenu.h"
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/InventoryMenu.h"
#include "Oblivion/Interface/Menus/MagicMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "Oblivion/Interface/Menus/StatsMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/DetectLifeEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicHitEffect.h"
#include "Oblivion/Magic/MagicLight.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Magic/ReanimateEffect.h"
#include "Oblivion/Magic/SummonCreatureEffect.h"
#include "Oblivion/Magic/SunDamageEffect.h"
#include "Oblivion/Magic/ValueModifierEffect.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Pathfinding/AStarGrid.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/PathBuilder.h"
#include "Oblivion/Pathfinding/PathHigh.h"
#include "Oblivion/Pathfinding/WaypointNode.h"
#include "Oblivion/Pathfinding/PathLow.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TESShared/ActorValue.h"
#include "TESShared/Animation.h"
#include "TESShared/BirthSigns.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/DistantLODLoader.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenNiNode.h"
#include "SDK/FaceGen/FanControls.hpp"
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/GamePlayFormulas.h"
#include "TESShared/Havok/SpecificItemCollector.h"
#include "TESShared/Havok/TESTrapListener.h"
#include "TESShared/Havok/WeaponObject.h"
#include "TESShared/LipSynchAnim.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EffectSettingCollection.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicFormulas.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/MagicItemForm.h"
#include "TESShared/Magic/MagicItemObject.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/RegionSystem/TESRegionDataMap.h"
#include "TESShared/RegionSystem/TESRegionDataSound.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/RegionSystem/TESRegionPointList.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/SpeedTree/BSTreeManager.h"
#include "TESShared/TeleportData.h"
#include "TESShared/TES.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESActorBaseData.h"
#include "TESShared/TESAmmo.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESAttackDamageForm.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESCreature.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESDescription.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFurniture.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/Havok/TEShavokUtilities.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESLevItem.h"
#include "TESShared/TESLevSpell.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESMagicTargetForm.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectDOOR.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESQuestStage.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESSkill.h"
#include "TESShared/TESSoulGem.h"
#include "TESShared/TESSound.h"
#include "TESShared/TESTexture.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
#include "TESShared/TESValueForm.h"
#include "TESShared/TESWater.h"
#include "TESShared/TESWeather.h"
#include "TESShared/TESWeightForm.h"
#include "TESShared/TESWorldSpace.h"
#include <time.h>
#include "Types.h"
#ifdef VIBLIVION_OBSE
#include "OBSE/Hooks.h"
#endif
#include <windows.h>
#include <xmmintrin.h>

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009EE260 XB1.2.1 0x829F2F18 PC1.2 0x009EDF80 PC1.1 0x009BA9A0 PC1.0 0x009AC640 XB1.0 ?.
// DEST PC1.2.1 0x00A20290 XB1.2.1 0x82A1CEE0 PC1.2 0x00A1FFB0 PC1.1 0x009F58C0 PC1.0 0x009E4240 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37DB8 XB1.2.1 0x82A72D84 PC1.2 0x00B37DB8 PC1.1 0x00AF7400 PC1.0 0x00ADE338 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicUnitsPerFoot("fMagicUnitsPerFoot", 22.0f);
// INIT PC1.2.1 0x009EE290 XB1.2.1 0x829F2F58 PC1.2 0x009EDFB0 PC1.1 0x009BA9C0 PC1.0 0x009AC660 XB1.0 ?.
// DEST PC1.2.1 0x00A202A0 XB1.2.1 0x82A1CEF0 PC1.2 0x00A1FFC0 PC1.1 0x009F58D0 PC1.0 0x009E4250 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37DC0 XB1.2.1 ? PC1.2 0x00B37DC0 PC1.1 0x00AF75C4 PC1.0 0x00ADE6A8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicFatigueDrainBase("fMagicFatigueDrainBase", 0.0f);
// INIT PC1.2.1 0x009EE2C0 XB1.2.1 0x829F2F98 PC1.2 0x009EDFE0 PC1.1 0x009BA9E0 PC1.0 0x009AC680 XB1.0 ?.
// DEST PC1.2.1 0x00A202B0 XB1.2.1 0x82A1CF00 PC1.2 0x00A1FFD0 PC1.1 0x009F58E0 PC1.0 0x009E4260 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37DC8 XB1.2.1 ? PC1.2 0x00B37DC8 PC1.1 0x00AF7348 PC1.0 0x00ADE518 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicFatigueDrainMult("fMagicFatigueDrainMult", 0.25f);
// INIT PC1.2.1 0x009EE2F0 XB1.2.1 0x829F2FD8 PC1.2 0x009EE010 PC1.1 0x009BAA00 PC1.0 0x009AC6A0 XB1.0 ?.
// DEST PC1.2.1 0x00A202C0 XB1.2.1 0x82A1CF10 PC1.2 0x00A1FFE0 PC1.1 0x009F58F0 PC1.0 0x009E4270 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37DD0 XB1.2.1 ? PC1.2 0x00B37DD0 PC1.1 0x00AF7298 PC1.0 0x00ADE3B8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicAreaBaseCostMult("fMagicAreaBaseCostMult", 0.15f);
// INIT PC1.2.1 0x009EE320 XB1.2.1 0x829F3018 PC1.2 0x009EE040 PC1.1 0x009BAA20 PC1.0 0x009AC6C0 XB1.0 ?.
// DEST PC1.2.1 0x00A202D0 XB1.2.1 0x82A1CF20 PC1.2 0x00A1FFF0 PC1.1 0x009F5900 PC1.0 0x009E4280 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37DD8 XB1.2.1 ? PC1.2 0x00B37DD8 PC1.1 0x00AF7410 PC1.0 0x00ADE560 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicDurMagBaseCostMult("fMagicDurMagBaseCostMult", 0.1f);
// INIT PC1.2.1 0x009EE350 XB1.2.1 0x829F3058 PC1.2 0x009EE070 PC1.1 0x009BAA40 PC1.0 0x009AC6E0 XB1.0 ?.
// DEST PC1.2.1 0x00A202E0 XB1.2.1 0x82A1CF30 PC1.2 0x00A20000 PC1.1 0x009F5910 PC1.0 0x009E4290 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37DE0 XB1.2.1 ? PC1.2 0x00B37DE0 PC1.1 0x00AF73D8 PC1.0 0x00ADE500 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicRangeTargetCostMult("fMagicRangeTargetCostMult", 1.5f);
// INIT PC1.2.1 0x009EE380 XB1.2.1 0x829F3098 PC1.2 0x009EE0A0 PC1.1 0x009BAA60 PC1.0 0x009AC700 XB1.0 ?.
// DEST PC1.2.1 0x00A202F0 XB1.2.1 0x82A1CF40 PC1.2 0x00A20010 PC1.1 0x009F5920 PC1.0 0x009E42A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37DE8 XB1.2.1 ? PC1.2 0x00B37DE8 PC1.1 0x00AF7214 PC1.0 0x00ADE5E0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicCasterSkillCostBase("fMagicCasterSkillCostBase", 0.1f);
// INIT PC1.2.1 0x009EE3B0 XB1.2.1 0x829F30D8 PC1.2 0x009EE0D0 PC1.1 0x009BAA80 PC1.0 0x009AC720 XB1.0 ?.
// DEST PC1.2.1 0x00A20300 XB1.2.1 0x82A1CF50 PC1.2 0x00A20020 PC1.1 0x009F5930 PC1.0 0x009E42B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37DF0 XB1.2.1 ? PC1.2 0x00B37DF0 PC1.1 0x00AF73E0 PC1.0 0x00ADE3A8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicCasterSkillCostMult("fMagicCasterSkillCostMult", 1.2f);
// INIT PC1.2.1 0x009EE3E0 XB1.2.1 0x829F3118 PC1.2 0x009EE100 PC1.1 0x009BAAA0 PC1.0 0x009AC740 XB1.0 ?.
// DEST PC1.2.1 0x00A20310 XB1.2.1 0x82A1CF60 PC1.2 0x00A20030 PC1.1 0x009F5940 PC1.0 0x009E42C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37DF8 XB1.2.1 ? PC1.2 0x00B37DF8 PC1.1 0x00AF71A0 PC1.0 0x00ADE5C0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicSpellLevelCostBase("fMagicSpellLevelCostBase", 0.0f);
// INIT PC1.2.1 0x009EE410 XB1.2.1 0x829F3158 PC1.2 0x009EE130 PC1.1 0x009BAAC0 PC1.0 0x009AC760 XB1.0 ?.
// DEST PC1.2.1 0x00A20320 XB1.2.1 0x82A1CF70 PC1.2 0x00A20040 PC1.1 0x009F5950 PC1.0 0x009E42D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37E00 XB1.2.1 ? PC1.2 0x00B37E00 PC1.1 0x00AF757C PC1.0 0x00ADE668 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicSpellLevelCostMult("fMagicSpellLevelCostMult", 1.0f);
// INIT PC1.2.1 0x009EE440 XB1.2.1 0x829F3198 PC1.2 0x009EE160 PC1.1 0x009BAAE0 PC1.0 0x009AC780 XB1.0 ?.
// DEST PC1.2.1 0x00A20330 XB1.2.1 0x82A1CF80 PC1.2 0x00A20050 PC1.1 0x009F5960 PC1.0 0x009E42E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37E08 XB1.2.1 ? PC1.2 0x00B37E08 PC1.1 0x00AF7430 PC1.0 0x00ADE540 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicSpellLevelApprenticeMin("fMagicSpellLevelApprenticeMin", 25.0f);
// INIT PC1.2.1 0x009EE470 XB1.2.1 0x829F31D8 PC1.2 0x009EE190 PC1.1 0x009BAB00 PC1.0 0x009AC7A0 XB1.0 ?.
// DEST PC1.2.1 0x00A20340 XB1.2.1 0x82A1CF90 PC1.2 0x00A20060 PC1.1 0x009F5970 PC1.0 0x009E42F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37E10 XB1.2.1 ? PC1.2 0x00B37E10 PC1.1 0x00AF763C PC1.0 0x00ADE700 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicSpellLevelJourneymanMin("fMagicSpellLevelJourneymanMin", 5e+01f);
// INIT PC1.2.1 0x009EE4A0 XB1.2.1 0x829F3218 PC1.2 0x009EE1C0 PC1.1 0x009BAB20 PC1.0 0x009AC7C0 XB1.0 ?.
// DEST PC1.2.1 0x00A20350 XB1.2.1 0x82A1CFA0 PC1.2 0x00A20070 PC1.1 0x009F5980 PC1.0 0x009E4300 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37E18 XB1.2.1 ? PC1.2 0x00B37E18 PC1.1 0x00AF7650 PC1.0 0x00ADE728 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicSpellLevelExpertMin("fMagicSpellLevelExpertMin", 75.0f);
// INIT PC1.2.1 0x009EE4D0 XB1.2.1 0x829F3258 PC1.2 0x009EE1F0 PC1.1 0x009BAB40 PC1.0 0x009AC7E0 XB1.0 ?.
// DEST PC1.2.1 0x00A20360 XB1.2.1 0x82A1CFB0 PC1.2 0x00A20080 PC1.1 0x009F5990 PC1.0 0x009E4310 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37E20 XB1.2.1 ? PC1.2 0x00B37E20 PC1.1 0x00AF7340 PC1.0 0x00ADE620 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicSpellLevelMasterMin("fMagicSpellLevelMasterMin", 1e+02f);
// INIT PC1.2.1 0x009EE500 XB1.2.1 0x829F3298 PC1.2 0x009EE220 PC1.1 0x009BAB60 PC1.0 0x009AC800 XB1.0 ?.
// DEST PC1.2.1 0x00A20370 XB1.2.1 0x82A1CFC0 PC1.2 0x00A20090 PC1.1 0x009F59A0 PC1.0 0x009E4320 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37E28 XB1.2.1 ? PC1.2 0x00B37E28 PC1.1 0x00AF7198 PC1.0 0x00ADE610 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicEnchantmentChargeBase("fMagicEnchantmentChargeBase", 0.0f);
// INIT PC1.2.1 0x009EE530 XB1.2.1 0x829F32D8 PC1.2 0x009EE250 PC1.1 0x009BAB80 PC1.0 0x009AC820 XB1.0 ?.
// DEST PC1.2.1 0x00A20380 XB1.2.1 0x82A1CFD0 PC1.2 0x00A200A0 PC1.1 0x009F59B0 PC1.0 0x009E4330 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37E30 XB1.2.1 ? PC1.2 0x00B37E30 PC1.1 0x00AF7550 PC1.0 0x00ADE670 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicEnchantmentChargeMult("fMagicEnchantmentChargeMult", 1.0f);
// INIT PC1.2.1 0x009EE560 XB1.2.1 0x829F3318 PC1.2 0x009EE280 PC1.1 0x009BABA0 PC1.0 0x009AC840 XB1.0 ?.
// DEST PC1.2.1 0x00A20390 XB1.2.1 0x82A1CFE0 PC1.2 0x00A200B0 PC1.1 0x009F59C0 PC1.0 0x009E4340 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37E38 XB1.2.1 ? PC1.2 0x00B37E38 PC1.1 0x00AF7178 PC1.0 0x00ADE2A0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicEnchantmentDrainBase("fMagicEnchantmentDrainBase", 0.0f);
// INIT PC1.2.1 0x009EE590 XB1.2.1 0x829F3358 PC1.2 0x009EE2B0 PC1.1 0x009BABC0 PC1.0 0x009AC860 XB1.0 ?.
// DEST PC1.2.1 0x00A203A0 XB1.2.1 0x82A1CFF0 PC1.2 0x00A200C0 PC1.1 0x009F59D0 PC1.0 0x009E4350 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37E40 XB1.2.1 ? PC1.2 0x00B37E40 PC1.1 0x00AF75B4 PC1.0 0x00ADE698 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicEnchantmentDrainMult("fMagicEnchantmentDrainMult", 0.25f);
// INIT PC1.2.1 0x009EE5C0 XB1.2.1 0x829F3398 PC1.2 0x009EE2E0 PC1.1 0x009BABE0 PC1.0 0x009AC880 XB1.0 ?.
// DEST PC1.2.1 0x00A203B0 XB1.2.1 0x82A1D000 PC1.2 0x00A200D0 PC1.1 0x009F59E0 PC1.0 0x009E4360 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37E48 XB1.2.1 ? PC1.2 0x00B37E48 PC1.1 0x00AF75D4 PC1.0 0x00ADE6B8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicResistActorSkillBase("fMagicResistActorSkillBase", 0.0f);
// INIT PC1.2.1 0x009EE5F0 XB1.2.1 0x829F33D8 PC1.2 0x009EE310 PC1.1 0x009BAC00 PC1.0 0x009AC8A0 XB1.0 ?.
// DEST PC1.2.1 0x00A203C0 XB1.2.1 0x82A1D010 PC1.2 0x00A200E0 PC1.1 0x009F59F0 PC1.0 0x009E4370 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37E50 XB1.2.1 ? PC1.2 0x00B37E50 PC1.1 0x00AF738C PC1.0 0x00ADE628 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicResistActorSkillMult("fMagicResistActorSkillMult", -0.0025f);
// INIT PC1.2.1 0x009EE620 XB1.2.1 0x829F3418 PC1.2 0x009EE340 PC1.1 0x009BAC20 PC1.0 0x009AC8C0 XB1.0 ?.
// DEST PC1.2.1 0x00A203D0 XB1.2.1 0x82A1D020 PC1.2 0x00A200F0 PC1.1 0x009F5A00 PC1.0 0x009E4380 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37E58 XB1.2.1 ? PC1.2 0x00B37E58 PC1.1 0x00AF7304 PC1.0 0x00ADE448 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicResistTargetWillpowerBase("fMagicResistTargetWillpowerBase", 0.0f);
// INIT PC1.2.1 0x009EE650 XB1.2.1 0x829F3458 PC1.2 0x009EE370 PC1.1 0x009BAC40 PC1.0 0x009AC8E0 XB1.0 ?.
// DEST PC1.2.1 0x00A203E0 XB1.2.1 0x82A1D030 PC1.2 0x00A20100 PC1.1 0x009F5A10 PC1.0 0x009E4390 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37E60 XB1.2.1 ? PC1.2 0x00B37E60 PC1.1 0x00AF7428 PC1.0 0x00ADE530 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicResistTargetWillpowerMult("fMagicResistTargetWillpowerMult", 0.005f);
// INIT PC1.2.1 0x009EE680 XB1.2.1 0x829F3498 PC1.2 0x009EE3A0 PC1.1 0x009BAC60 PC1.0 0x009AC900 XB1.0 ?.
// DEST PC1.2.1 0x00A203F0 XB1.2.1 0x82A1D040 PC1.2 0x00A20110 PC1.1 0x009F5A20 PC1.0 0x009E43A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37E68 XB1.2.1 ? PC1.2 0x00B37E68 PC1.1 0x00AF74D0 PC1.0 0x00ADE5B8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicDefaultTouchDistance("fMagicDefaultTouchDistance", 256.0f);
// INIT PC1.2.1 0x009EE6B0 XB1.2.1 0x829F34D8 PC1.2 0x009EE3D0 PC1.1 0x009BAC80 PC1.0 0x009AC920 XB1.0 ?.
// DEST PC1.2.1 0x00A20400 XB1.2.1 0x82A1D050 PC1.2 0x00A20120 PC1.1 0x009F5A30 PC1.0 0x009E43B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37E70 XB1.2.1 ? PC1.2 0x00B37E70 PC1.1 0x00AF74F0 PC1.0 0x00ADE5D0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicAbsorbDistanceReachMult("fMagicAbsorbDistanceReachMult", 3.0f);
// INIT PC1.2.1 0x009EE6E0 XB1.2.1 0x829F3518 PC1.2 0x009EE400 PC1.1 0x009BACA0 PC1.0 0x009AC940 XB1.0 ?.
// DEST PC1.2.1 0x00A20410 XB1.2.1 0x82A1D060 PC1.2 0x00A20130 PC1.1 0x009F5A40 PC1.0 0x009E43C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37E78 XB1.2.1 ? PC1.2 0x00B37E78 PC1.1 0x00AF72F4 PC1.0 0x00ADE418 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicBoltSegmentLength("fMagicBoltSegmentLength", 3e+02f);
// INIT PC1.2.1 0x009EE710 XB1.2.1 0x829F3558 PC1.2 0x009EE430 PC1.1 0x009BACC0 PC1.0 0x009AC960 XB1.0 ?.
// DEST PC1.2.1 0x00A20420 XB1.2.1 0x82A1D070 PC1.2 0x00A20140 PC1.1 0x009F5A50 PC1.0 0x009E43D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37E80 XB1.2.1 ? PC1.2 0x00B37E80 PC1.1 0x00AF7148 PC1.0 0x00ADE558 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicBoltDuration("fMagicBoltDuration", 1.5f);
// INIT PC1.2.1 0x009EE740 XB1.2.1 0x829F3598 PC1.2 0x009EE460 PC1.1 0x009BACE0 PC1.0 0x009AC980 XB1.0 ?.
// DEST PC1.2.1 0x00A20430 XB1.2.1 0x82A1D080 PC1.2 0x00A20150 PC1.1 0x009F5A60 PC1.0 0x009E43E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37E88 XB1.2.1 ? PC1.2 0x00B37E88 PC1.1 0x00AF7458 PC1.0 0x00ADE478 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicProjectileMaxDistance("fMagicProjectileMaxDistance", 1e+04f);
// INIT PC1.2.1 0x009EE770 XB1.2.1 0x829F35D8 PC1.2 0x009EE490 PC1.1 0x009BAD00 PC1.0 0x009AC9A0 XB1.0 ?.
// DEST PC1.2.1 0x00A20440 XB1.2.1 0x82A1D090 PC1.2 0x00A20160 PC1.1 0x009F5A70 PC1.0 0x009E43F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37E90 XB1.2.1 ? PC1.2 0x00B37E90 PC1.1 0x00AF72EC PC1.0 0x00ADE3F8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicExplosionPowerMin("fMagicExplosionPowerMin", 0.0f);
// INIT PC1.2.1 0x009EE7A0 XB1.2.1 0x829F3618 PC1.2 0x009EE4C0 PC1.1 0x009BAD20 PC1.0 0x009AC9C0 XB1.0 ?.
// DEST PC1.2.1 0x00A20450 XB1.2.1 0x82A1D0A0 PC1.2 0x00A20170 PC1.1 0x009F5A80 PC1.0 0x009E4400 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37E98 XB1.2.1 ? PC1.2 0x00B37E98 PC1.1 0x00AF75CC PC1.0 0x00ADE2E0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicExplosionPowerMax("fMagicExplosionPowerMax", 1e+02f);
// INIT PC1.2.1 0x009EE7D0 XB1.2.1 0x829F3658 PC1.2 0x009EE4F0 PC1.1 0x009BAD40 PC1.0 0x009AC9E0 XB1.0 ?.
// DEST PC1.2.1 0x00A20460 XB1.2.1 0x82A1D0B0 PC1.2 0x00A20180 PC1.1 0x009F5A90 PC1.0 0x009E4410 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37EA0 XB1.2.1 ? PC1.2 0x00B37EA0 PC1.1 0x00AF7448 PC1.0 0x00ADE550 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicExplosionPowerBase("fMagicExplosionPowerBase", 1e+02f);
// INIT PC1.2.1 0x009EE800 XB1.2.1 0x829F3698 PC1.2 0x009EE520 PC1.1 0x009BAD60 PC1.0 0x009ACA00 XB1.0 ?.
// DEST PC1.2.1 0x00A20470 XB1.2.1 0x82A1D0C0 PC1.2 0x00A20190 PC1.1 0x009F5AA0 PC1.0 0x009E4420 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37EA8 XB1.2.1 ? PC1.2 0x00B37EA8 PC1.1 0x00AF7490 PC1.0 0x00ADE590 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicExplosionPowerMult("fMagicExplosionPowerMult", 0.4f);
// INIT PC1.2.1 0x009EE830 XB1.2.1 0x829F36D8 PC1.2 0x009EE550 PC1.1 0x009BAD80 PC1.0 0x009ACA20 XB1.0 ?.
// DEST PC1.2.1 0x00A20480 XB1.2.1 0x82A1D0D0 PC1.2 0x00A201A0 PC1.1 0x009F5AB0 PC1.0 0x009E4430 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37EB0 XB1.2.1 ? PC1.2 0x00B37EB0 PC1.1 0x00AF72B0 PC1.0 0x00ADE3D0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicExplosionAgilityMult("fMagicExplosionAgilityMult", 0.0f);
// INIT PC1.2.1 0x009EE860 XB1.2.1 0x829F3718 PC1.2 0x009EE580 PC1.1 0x009BADA0 PC1.0 0x009ACA40 XB1.0 ?.
// DEST PC1.2.1 0x00A20490 XB1.2.1 0x82A1D0E0 PC1.2 0x00A201B0 PC1.1 0x009F5AC0 PC1.0 0x009E4440 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37EB8 XB1.2.1 ? PC1.2 0x00B37EB8 PC1.1 0x00AF730C PC1.0 0x00ADE358 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicExplosionIncorporealMult("fMagicExplosionIncorporealMult", 6e+02f);
// INIT PC1.2.1 0x009EE890 XB1.2.1 0x829F3758 PC1.2 0x009EE5B0 PC1.1 0x009BADC0 PC1.0 0x009ACA60 XB1.0 ?.
// DEST PC1.2.1 0x00A204A0 XB1.2.1 0x82A1D0F0 PC1.2 0x00A201C0 PC1.1 0x009F5AD0 PC1.0 0x009E4450 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37EC0 XB1.2.1 ? PC1.2 0x00B37EC0 PC1.1 0x00AF74E8 PC1.0 0x00ADE538 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicExplosionIncorporealTime("fMagicExplosionIncorporealTime", 1.25f);
// INIT PC1.2.1 0x009EE8C0 XB1.2.1 0x829F3798 PC1.2 0x009EE5E0 PC1.1 0x009BADE0 PC1.0 0x009ACA80 XB1.0 ?.
// DEST PC1.2.1 0x00A204B0 XB1.2.1 0x82A1D100 PC1.2 0x00A201D0 PC1.1 0x009F5AE0 PC1.0 0x009E4460 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37EC8 XB1.2.1 ? PC1.2 0x00B37EC8 PC1.1 0x00AF7204 PC1.0 0x00ADE320 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicExplosionClutterMult("fMagicExplosionClutterMult", 6.5f);
// INIT PC1.2.1 0x009EE8F0 XB1.2.1 0x829F37D8 PC1.2 0x009EE610 PC1.1 0x009BAE00 PC1.0 0x009ACAA0 XB1.0 ?.
// DEST PC1.2.1 0x00A204C0 XB1.2.1 0x82A1D110 PC1.2 0x00A201E0 PC1.1 0x009F5AF0 PC1.0 0x009E4470 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37ED0 XB1.2.1 ? PC1.2 0x00B37ED0 PC1.1 0x00AF75A0 PC1.0 0x00ADE678 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicAreaScale("fMagicAreaScale", 1.75f);
// INIT PC1.2.1 0x009EE920 XB1.2.1 0x829F3818 PC1.2 0x009EE640 PC1.1 0x009BAE20 PC1.0 0x009ACAC0 XB1.0 ?.
// DEST PC1.2.1 0x00A204D0 XB1.2.1 0x82A1D120 PC1.2 0x00A201F0 PC1.1 0x009F5B00 PC1.0 0x009E4480 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37ED8 XB1.2.1 ? PC1.2 0x00B37ED8 PC1.1 0x00AF7510 PC1.0 0x00ADE5F0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicAreaScaleMax("fMagicAreaScaleMax", 1e+02f);
// INIT PC1.2.1 0x009EE950 XB1.2.1 0x829F3858 PC1.2 0x009EE670 PC1.1 0x009BAE40 PC1.0 0x009ACAE0 XB1.0 ?.
// DEST PC1.2.1 0x00A204E0 XB1.2.1 0x82A1D130 PC1.2 0x00A20200 PC1.1 0x009F5B10 PC1.0 0x009E4490 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37EE0 XB1.2.1 ? PC1.2 0x00B37EE0 PC1.1 0x00AF71D8 PC1.0 0x00ADE2B0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicAreaScaleMin("fMagicAreaScaleMin", 2.5f);
// INIT PC1.2.1 0x009EE980 XB1.2.1 0x829F3898 PC1.2 0x009EE6A0 PC1.1 0x009BAE60 PC1.0 0x009ACB00 XB1.0 ?.
// DEST PC1.2.1 0x00A204F0 XB1.2.1 0x82A1D140 PC1.2 0x00A20210 PC1.1 0x009F5B20 PC1.0 0x009E44A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37EE8 XB1.2.1 ? PC1.2 0x00B37EE8 PC1.1 0x00AF75E4 PC1.0 0x00ADE6C0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicProjectileBaseSpeed("fMagicProjectileBaseSpeed", 1e+03f);
// INIT PC1.2.1 0x009EE9B0 XB1.2.1 0x829F38D8 PC1.2 0x009EE6D0 PC1.1 0x009BAE80 PC1.0 0x009ACB20 XB1.0 ?.
// DEST PC1.2.1 0x00A20500 XB1.2.1 0x82A1D150 PC1.2 0x00A20220 PC1.1 0x009F5B30 PC1.0 0x009E44B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37EF0 XB1.2.1 ? PC1.2 0x00B37EF0 PC1.1 0x00AF7574 PC1.0 0x00ADE548 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicCloudSpeedBase("fMagicCloudSpeedBase", 7.5e+02f);
// INIT PC1.2.1 0x009EE9E0 XB1.2.1 0x829F3918 PC1.2 0x009EE700 PC1.1 0x009BAEA0 PC1.0 0x009ACB40 XB1.0 ?.
// DEST PC1.2.1 0x00A20510 XB1.2.1 0x82A1D160 PC1.2 0x00A20230 PC1.1 0x009F5B40 PC1.0 0x009E44C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37EF8 XB1.2.1 ? PC1.2 0x00B37EF8 PC1.1 0x00AF7288 PC1.0 0x00ADE2C0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicCloudLifeScale("fMagicCloudLifeScale", 0.5f);
// INIT PC1.2.1 0x009EEA10 XB1.2.1 0x829F3958 PC1.2 0x009EE730 PC1.1 0x009BAEC0 PC1.0 0x009ACB60 XB1.0 ?.
// DEST PC1.2.1 0x00A20520 XB1.2.1 0x82A1D170 PC1.2 0x00A20240 PC1.1 0x009F5B50 PC1.0 0x009E44D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37F00 XB1.2.1 ? PC1.2 0x00B37F00 PC1.1 0x00AF7350 PC1.0 0x00ADE458 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicCloudSpeedScale("fMagicCloudSpeedScale", 0.75f);
// INIT PC1.2.1 0x009EEA40 XB1.2.1 0x829F3998 PC1.2 0x009EE760 PC1.1 0x009BAEE0 PC1.0 0x009ACB80 XB1.0 ?.
// DEST PC1.2.1 0x00A20530 XB1.2.1 0x82A1D180 PC1.2 0x00A20250 PC1.1 0x009F5B60 PC1.0 0x009E44E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37F08 XB1.2.1 ? PC1.2 0x00B37F08 PC1.1 0x00AF7624 PC1.0 0x00ADE6F0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicCloudSizeScale("fMagicCloudSizeScale", 2.0f);
// INIT PC1.2.1 0x009EEA70 XB1.2.1 0x829F39D8 PC1.2 0x009EE790 PC1.1 0x009BAF00 PC1.0 0x009ACBA0 XB1.0 ?.
// DEST PC1.2.1 0x00A20540 XB1.2.1 0x82A1D190 PC1.2 0x00A20260 PC1.1 0x009F5B70 PC1.0 0x009E44F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37F10 XB1.2.1 ? PC1.2 0x00B37F10 PC1.1 0x00AF7518 PC1.0 0x00ADE5F8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicCloudSlowdownRate("fMagicCloudSlowdownRate", 0.2f);
// INIT PC1.2.1 0x009EEAA0 XB1.2.1 0x829F3A18 PC1.2 0x009EE7C0 PC1.1 0x009BAF20 PC1.0 0x009ACBC0 XB1.0 ?.
// DEST PC1.2.1 0x00A20550 XB1.2.1 0x82A1D1A0 PC1.2 0x00A20270 PC1.1 0x009F5B80 PC1.0 0x009E4500 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37F18 XB1.2.1 ? PC1.2 0x00B37F18 PC1.1 0x00AF71C0 PC1.0 0x00ADE328 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicCloudFindTargetTime("fMagicCloudFindTargetTime", 0.25f);
// INIT PC1.2.1 0x009EEAD0 XB1.2.1 0x829F3A58 PC1.2 0x009EE7F0 PC1.1 0x009BAF40 PC1.0 0x009ACBE0 XB1.0 ?.
// DEST PC1.2.1 0x00A20560 XB1.2.1 0x82A1D1B0 PC1.2 0x00A20280 PC1.1 0x009F5B90 PC1.0 0x009E4510 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37F20 XB1.2.1 ? PC1.2 0x00B37F20 PC1.1 0x00AF74F8 PC1.0 0x00ADE480 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicCloudDurationMin("fMagicCloudDurationMin", 5.0f);
// INIT PC1.2.1 0x009EEB00 XB1.2.1 0x829F3A98 PC1.2 0x009EE820 PC1.1 0x009BAF60 PC1.0 0x009ACC00 XB1.0 ?.
// DEST PC1.2.1 0x00A20570 XB1.2.1 0x82A1D1C0 PC1.2 0x00A20290 PC1.1 0x009F5BA0 PC1.0 0x009E4520 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37F28 XB1.2.1 ? PC1.2 0x00B37F28 PC1.1 0x00AF7180 PC1.0 0x00ADE300 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicCloudAreaMin("fMagicCloudAreaMin", 1.0f);
// INIT PC1.2.1 0x009EEB30 XB1.2.1 0x829F3AD8 PC1.2 0x009EE850 PC1.1 0x009BAF80 PC1.0 0x009ACC20 XB1.0 ?.
// DEST PC1.2.1 0x00A20580 XB1.2.1 0x82A1D1D0 PC1.2 0x00A202A0 PC1.1 0x009F5BB0 PC1.0 0x009E4530 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37F30 XB1.2.1 ? PC1.2 0x00B37F30 PC1.1 0x00AF71A8 PC1.0 0x00ADE658 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagickaReturnBase("fMagickaReturnBase", 0.75f);
// INIT PC1.2.1 0x009EEB60 XB1.2.1 0x829F3B18 PC1.2 0x009EE880 PC1.1 0x009BAFA0 PC1.0 0x009ACC40 XB1.0 ?.
// DEST PC1.2.1 0x00A20590 XB1.2.1 0x82A1D1E0 PC1.2 0x00A202B0 PC1.1 0x009F5BC0 PC1.0 0x009E4540 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37F38 XB1.2.1 ? PC1.2 0x00B37F38 PC1.1 0x00AF7530 PC1.0 0x00ADE398 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagickaReturnMult("fMagickaReturnMult", 0.02f);
// INIT PC1.2.1 0x009EEB90 XB1.2.1 0x829F3B58 PC1.2 0x009EE8B0 PC1.1 0x009BAFC0 PC1.0 0x009ACC60 XB1.0 ?.
// DEST PC1.2.1 0x00A205A0 XB1.2.1 0x82A1D1F0 PC1.2 0x00A202C0 PC1.1 0x009F5BD0 PC1.0 0x009E4550 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37F40 XB1.2.1 ? PC1.2 0x00B37F40 PC1.1 0x00AF7168 PC1.0 0x00ADE3C8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFatigueCastBase("fFatigueCastBase", 15.0f);
// INIT PC1.2.1 0x009EEBC0 XB1.2.1 0x829F3B98 PC1.2 0x009EE8E0 PC1.1 0x009BAFE0 PC1.0 0x009ACC80 XB1.0 ?.
// DEST PC1.2.1 0x00A205B0 XB1.2.1 0x82A1D200 PC1.2 0x00A202D0 PC1.1 0x009F5BE0 PC1.0 0x009E4560 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37F48 XB1.2.1 ? PC1.2 0x00B37F48 PC1.1 0x00AF7480 PC1.0 0x00ADE298 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFatigueCastMult("fFatigueCastMult", 0.0f);
// INIT PC1.2.1 0x009EEBF0 XB1.2.1 0x829F3BD8 PC1.2 0x009EE910 PC1.1 0x009BB000 PC1.0 0x009ACCA0 XB1.0 ?.
// DEST PC1.2.1 0x00A205C0 XB1.2.1 0x82A1D210 PC1.2 0x00A202E0 PC1.1 0x009F5BF0 PC1.0 0x009E4570 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37F50 XB1.2.1 ? PC1.2 0x00B37F50 PC1.1 0x00AF7394 PC1.0 0x00ADE378 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicArmorPenaltyMin("fMagicArmorPenaltyMin", 0.05f);
// INIT PC1.2.1 0x009EEC20 XB1.2.1 0x829F3C18 PC1.2 0x009EE940 PC1.1 0x009BB020 PC1.0 0x009ACCC0 XB1.0 ?.
// DEST PC1.2.1 0x00A205D0 XB1.2.1 0x82A1D220 PC1.2 0x00A202F0 PC1.1 0x009F5C00 PC1.0 0x009E4580 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37F58 XB1.2.1 ? PC1.2 0x00B37F58 PC1.1 0x00AF73F0 PC1.0 0x00ADE4E0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicArmorPenaltyMax("fMagicArmorPenaltyMax", 0.3f);
// INIT PC1.2.1 0x009EEC50 XB1.2.1 0x829F3C58 PC1.2 0x009EE970 PC1.1 0x009BB040 PC1.0 0x009ACCE0 XB1.0 ?.
// DEST PC1.2.1 0x00A205E0 XB1.2.1 0x82A1D230 PC1.2 0x00A20300 PC1.1 0x009F5C10 PC1.0 0x009E4590 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37F60 XB1.2.1 ? PC1.2 0x00B37F60 PC1.1 0x00AF760C PC1.0 0x00ADE488 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fWortcraftChanceIntDenom("fWortcraftChanceIntDenom", 5.0f);
// INIT PC1.2.1 0x009EEC80 XB1.2.1 0x829F3C98 PC1.2 0x009EE9A0 PC1.1 0x009BB060 PC1.0 0x009ACD00 XB1.0 ?.
// DEST PC1.2.1 0x00A205F0 XB1.2.1 0x82A1D240 PC1.2 0x00A20310 PC1.1 0x009F5C20 PC1.0 0x009E45A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37F68 XB1.2.1 ? PC1.2 0x00B37F68 PC1.1 0x00AF7314 PC1.0 0x00ADE348 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fWortcraftChanceLuckDenom("fWortcraftChanceLuckDenom", 1e+01f);
// INIT PC1.2.1 0x009EECB0 XB1.2.1 0x829F3CD8 PC1.2 0x009EE9D0 PC1.1 0x009BB080 PC1.0 0x009ACD20 XB1.0 ?.
// DEST PC1.2.1 0x00A20600 XB1.2.1 0x82A1D250 PC1.2 0x00A20320 PC1.1 0x009F5C30 PC1.0 0x009E45B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37F70 XB1.2.1 ? PC1.2 0x00B37F70 PC1.1 0x00AF7560 PC1.0 0x00ADE580 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fWortcraftStrChanceDenom("fWortcraftStrChanceDenom", 4.0f);
// INIT PC1.2.1 0x009EECE0 XB1.2.1 0x829F3D18 PC1.2 0x009EEA00 PC1.1 0x009BB0A0 PC1.0 0x009ACD40 XB1.0 ?.
// DEST PC1.2.1 0x00A20610 XB1.2.1 0x82A1D260 PC1.2 0x00A20330 PC1.1 0x009F5C40 PC1.0 0x009E45C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37F78 XB1.2.1 ? PC1.2 0x00B37F78 PC1.1 0x00AF7664 PC1.0 0x00ADE748 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fWortcraftStrCostDenom("fWortcraftStrCostDenom", 1e+01f);
// INIT PC1.2.1 0x009EED10 XB1.2.1 0x829F3D58 PC1.2 0x009EEA30 PC1.1 0x009BB0C0 PC1.0 0x009ACD60 XB1.0 ?.
// DEST PC1.2.1 0x00A20620 XB1.2.1 0x82A1D270 PC1.2 0x00A20340 PC1.1 0x009F5C50 PC1.0 0x009E45D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37F80 XB1.2.1 ? PC1.2 0x00B37F80 PC1.1 0x00AF74B0 PC1.0 0x00ADE5A0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fWortAlchmult("fWortalchmult", 1.0f);
// INIT PC1.2.1 0x009EED40 XB1.2.1 0x829F3D98 PC1.2 0x009EEA60 PC1.1 0x009BB0E0 PC1.0 0x009ACD80 XB1.0 ?.
// DEST PC1.2.1 0x00A20630 XB1.2.1 0x82A1D280 PC1.2 0x00A20350 PC1.1 0x009F5C60 PC1.0 0x009E45E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37F88 XB1.2.1 ? PC1.2 0x00B37F88 PC1.1 0x00AF7274 PC1.0 0x00ADE278 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fWortStrMult("fWortStrMult", 0.2f);
// INIT PC1.2.1 0x009EED70 XB1.2.1 0x829F3DD8 PC1.2 0x009EEA90 PC1.1 0x009BB100 PC1.0 0x009ACDA0 XB1.0 ?.
// DEST PC1.2.1 0x00A20640 XB1.2.1 0x82A1D290 PC1.2 0x00A20360 PC1.1 0x009F5C70 PC1.0 0x009E45F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37F90 XB1.2.1 ? PC1.2 0x00B37F90 PC1.1 0x00AF7598 PC1.0 0x00ADE330 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fWortcraftFatigueMag("fWortcraftFatigueMag", 5.0f);
// INIT PC1.2.1 0x009EEDA0 XB1.2.1 0x829F3E18 PC1.2 0x009EEAC0 PC1.1 0x009BB120 PC1.0 0x009ACDC0 XB1.0 ?.
// DEST PC1.2.1 0x00A20650 XB1.2.1 0x82A1D2A0 PC1.2 0x00A20370 PC1.1 0x009F5C80 PC1.0 0x009E4600 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37F98 XB1.2.1 ? PC1.2 0x00B37F98 PC1.1 0x00AF7290 PC1.0 0x00ADE640 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicSunDamageBaseDamage("fMagicSunDamageBaseDamage", 2.0f);
// INIT PC1.2.1 0x009EEDD0 XB1.2.1 0x829F3E58 PC1.2 0x009EEAF0 PC1.1 0x009BB140 PC1.0 0x009ACDE0 XB1.0 ?.
// DEST PC1.2.1 0x00A20660 XB1.2.1 0x82A1D2B0 PC1.2 0x00A20380 PC1.1 0x009F5C90 PC1.0 0x009E4610 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37FA0 XB1.2.1 ? PC1.2 0x00B37FA0 PC1.1 0x00AF7438 PC1.0 0x00ADE3E0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicSunDamageWaterScale("fMagicSunDamageWaterScale", 0.2f);
// INIT PC1.2.1 0x009EEE00 XB1.2.1 0x829F3E98 PC1.2 0x009EEB20 PC1.1 0x009BB160 PC1.0 0x009ACE00 XB1.0 ?.
// DEST PC1.2.1 0x00A20670 XB1.2.1 0x82A1D2C0 PC1.2 0x00A20390 PC1.1 0x009F5CA0 PC1.0 0x009E4620 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37FA8 XB1.2.1 ? PC1.2 0x00B37FA8 PC1.1 0x00AF7614 PC1.0 0x00ADE650 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicSunDamageSunHiddenScale("fMagicSunDamageSunHiddenScale", 0.2f);
// INIT PC1.2.1 0x009EEE30 XB1.2.1 0x829F3ED8 PC1.2 0x009EEB50 PC1.1 0x009BB180 PC1.0 0x009ACE20 XB1.0 ?.
// DEST PC1.2.1 0x00A20680 XB1.2.1 0x82A1D2D0 PC1.2 0x00A203A0 PC1.1 0x009F5CB0 PC1.0 0x009E4630 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37FB0 XB1.2.1 ? PC1.2 0x00B37FB0 PC1.1 0x00AF73C4 PC1.0 0x00ADE4F8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicSunDamageMinWeather("fMagicSunDamageMinWeather", 0.0f);
// INIT PC1.2.1 0x009EEE60 XB1.2.1 0x829F3F18 PC1.2 0x009EEB80 PC1.1 0x009BB1A0 PC1.0 0x009ACE40 XB1.0 ?.
// DEST PC1.2.1 0x00A20690 XB1.2.1 0x82A1D2E0 PC1.2 0x00A203B0 PC1.1 0x009F5CC0 PC1.0 0x009E4640 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37FB8 XB1.2.1 ? PC1.2 0x00B37FB8 PC1.1 0x00AF74B8 PC1.0 0x00ADE5B0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicSunDamageScreenGlowMult("fMagicSunDamageScreenGlowMult", 3.0f);
// INIT PC1.2.1 0x009EEE90 XB1.2.1 0x829F3F58 PC1.2 0x009EEBB0 PC1.1 0x009BB1C0 PC1.0 0x009ACE60 XB1.0 ?.
// DEST PC1.2.1 0x00A206A0 XB1.2.1 0x82A1D2F0 PC1.2 0x00A203C0 PC1.1 0x009F5CD0 PC1.0 0x009E4650 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37FC0 XB1.2.1 ? PC1.2 0x00B37FC0 PC1.1 0x00AF7528 PC1.0 0x00ADE2E8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicSunDamageScreenGlowRateUp("fMagicSunDamageScreenGlowRateUp", 1.0f);
// INIT PC1.2.1 0x009EEEC0 XB1.2.1 0x829F3F98 PC1.2 0x009EEBE0 PC1.1 0x009BB1E0 PC1.0 0x009ACE80 XB1.0 ?.
// DEST PC1.2.1 0x00A206B0 XB1.2.1 0x82A1D300 PC1.2 0x00A203D0 PC1.1 0x009F5CE0 PC1.0 0x009E4660 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37FC8 XB1.2.1 ? PC1.2 0x00B37FC8 PC1.1 0x00AF7244 PC1.0 0x00ADE340 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicSunDamageScreenGlowRateDown("fMagicSunDamageScreenGlowRateDown", 1.0f);
// INIT PC1.2.1 0x009EEEF0 XB1.2.1 0x829F3FD8 PC1.2 0x009EEC10 PC1.1 0x009BB200 PC1.0 0x009ACEA0 XB1.0 ?.
// DEST PC1.2.1 0x00A206C0 XB1.2.1 0x82A1D310 PC1.2 0x00A203E0 PC1.1 0x009F5CF0 PC1.0 0x009E4670 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37FD0 XB1.2.1 ? PC1.2 0x00B37FD0 PC1.1 0x00AF71FC PC1.0 0x00ADE318 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicSunDamagePainTimer("fMagicSunDamagePainTimer", 1e+12f);
// INIT PC1.2.1 0x009EEF20 XB1.2.1 0x829F4018 PC1.2 0x009EEC40 PC1.1 0x009BB220 PC1.0 0x009ACEC0 XB1.0 ?.
// DEST PC1.2.1 0x00A206D0 XB1.2.1 0x82A1D320 PC1.2 0x00A203F0 PC1.1 0x009F5D00 PC1.0 0x009E4680 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37FD8 XB1.2.1 ? PC1.2 0x00B37FD8 PC1.1 0x00AF73CC PC1.0 0x00ADE570 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicSunDamagePainInitialDelay("fMagicSunDamagePainInitialDelay", 2.0f);
// INIT PC1.2.1 0x009EEF50 XB1.2.1 0x829F4058 PC1.2 0x009EEC70 PC1.1 0x009BB240 PC1.0 0x009ACEE0 XB1.0 ?.
// DEST PC1.2.1 0x00A206E0 XB1.2.1 0x82A1D330 PC1.2 0x00A20400 PC1.1 0x009F5D10 PC1.0 0x009E4690 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37FE0 XB1.2.1 ? PC1.2 0x00B37FE0 PC1.1 0x00AF7370 PC1.0 0x00ADE4C8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSpellmakingGoldMult("fSpellmakingGoldMult", 1.0f);
// INIT PC1.2.1 0x009EEF80 XB1.2.1 0x829F4098 PC1.2 0x009EECA0 PC1.1 0x009BB260 PC1.0 0x009ACF00 XB1.0 ?.
// DEST PC1.2.1 0x00A206F0 XB1.2.1 0x82A1D340 PC1.2 0x00A20410 PC1.1 0x009F5D20 PC1.0 0x009E46A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37FE8 XB1.2.1 ? PC1.2 0x00B37FE8 PC1.1 0x00AF7440 PC1.0 0x00ADE4A8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fEnchantmentGoldMult("fEnchantmentGoldMult", 1.0f);
// INIT PC1.2.1 0x009EEFB0 XB1.2.1 0x829F40D8 PC1.2 0x009EECD0 PC1.1 0x009BB280 PC1.0 0x009ACF20 XB1.0 ?.
// DEST PC1.2.1 0x00A20700 XB1.2.1 0x82A1D350 PC1.2 0x00A20420 PC1.1 0x009F5D30 PC1.0 0x009E46B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37FF0 XB1.2.1 ? PC1.2 0x00B37FF0 PC1.1 0x00AF732C PC1.0 0x00ADE438 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAlchemyGoldMult("fAlchemyGoldMult", 1.0f);
// INIT PC1.2.1 0x009EEFE0 XB1.2.1 0x829F4118 PC1.2 0x009EED00 PC1.1 0x009BB2A0 PC1.0 0x009ACF40 XB1.0 ?.
// DEST PC1.2.1 0x00A20710 XB1.2.1 0x82A1D360 PC1.2 0x00A20430 PC1.1 0x009F5D40 PC1.0 0x009E46C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37FF8 XB1.2.1 ? PC1.2 0x00B37FF8 PC1.1 0x00AF756C PC1.0 0x00ADE598 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fItemPointsMult("fItemPointsMult", 1.0f);
// INIT PC1.2.1 0x009EF010 XB1.2.1 0x829F4158 PC1.2 0x009EED30 PC1.1 0x009BB2C0 PC1.0 0x009ACF60 XB1.0 ?.
// DEST PC1.2.1 0x00A20720 XB1.2.1 0x82A1D370 PC1.2 0x00A20440 PC1.1 0x009F5D50 PC1.0 0x009E46D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38000 XB1.2.1 ? PC1.2 0x00B38000 PC1.1 0x00AF7538 PC1.0 0x00ADE638 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicPlayerMinimumInvisibility("fMagicPlayerMinimumInvisibility", 0.1f);
// INIT PC1.2.1 0x009EF040 XB1.2.1 0x829F4198 PC1.2 0x009EED60 PC1.1 0x009BB2E0 PC1.0 0x009ACF80 XB1.0 ?.
// DEST PC1.2.1 0x00A20730 XB1.2.1 0x82A1D380 PC1.2 0x00A20450 PC1.1 0x009F5D60 PC1.0 0x009E46E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38008 XB1.2.1 ? PC1.2 0x00B38008 PC1.1 0x00AF7228 PC1.0 0x00ADE6C8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iMagicLightMaxCount("iMagicLightMaxCount", 4);
// INIT PC1.2.1 0x009EF060 XB1.2.1 0x829F41D8 PC1.2 0x009EED80 PC1.1 0x009BB300 PC1.0 0x009ACFA0 XB1.0 ?.
// DEST PC1.2.1 0x00A20740 XB1.2.1 0x82A1D390 PC1.2 0x00A20460 PC1.1 0x009F5D70 PC1.0 0x009E46F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38010 XB1.2.1 ? PC1.2 0x00B38010 PC1.1 0x00AF7418 PC1.0 0x00ADE4D8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicLightForwardOffset("fMagicLightForwardOffset", 22.0f);
// INIT PC1.2.1 0x009EF090 XB1.2.1 0x829F4218 PC1.2 0x009EEDB0 PC1.1 0x009BB320 PC1.0 0x009ACFC0 XB1.0 ?.
// DEST PC1.2.1 0x00A20750 XB1.2.1 0x82A1D3A0 PC1.2 0x00A20470 PC1.1 0x009F5D80 PC1.0 0x009E4700 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38018 XB1.2.1 ? PC1.2 0x00B38018 PC1.1 0x00AF71D0 PC1.0 0x00ADE2F0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicLightHeightOffset("fMagicLightHeightOffset", 1e+01f);
// INIT PC1.2.1 0x009EF0C0 XB1.2.1 0x829F4258 PC1.2 0x009EEDE0 PC1.1 0x009BB340 PC1.0 0x009ACFE0 XB1.0 ?.
// DEST PC1.2.1 0x00A20760 XB1.2.1 0x82A1D3B0 PC1.2 0x00A20480 PC1.1 0x009F5D90 PC1.0 0x009E4710 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38020 XB1.2.1 ? PC1.2 0x00B38020 PC1.1 0x00AF72C0 PC1.0 0x00ADE428 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicLightRadiusBase("fMagicLightRadiusBase", 0.0f);
// INIT PC1.2.1 0x009EF0F0 XB1.2.1 0x829F4298 PC1.2 0x009EEE10 PC1.1 0x009BB360 PC1.0 0x009AD000 XB1.0 ?.
// DEST PC1.2.1 0x00A20770 XB1.2.1 0x82A1D3C0 PC1.2 0x00A20490 PC1.1 0x009F5DA0 PC1.0 0x009E4720 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38028 XB1.2.1 ? PC1.2 0x00B38028 PC1.1 0x00AF7648 PC1.0 0x00ADE720 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicTelekinesisMoveBase("fMagicTelekinesisMoveBase", 5e+01f);
// INIT PC1.2.1 0x009EF120 XB1.2.1 0x829F42D8 PC1.2 0x009EEE40 PC1.1 0x009BB380 PC1.0 0x009AD020 XB1.0 ?.
// DEST PC1.2.1 0x00A20780 XB1.2.1 0x82A1D3D0 PC1.2 0x00A204A0 PC1.1 0x009F5DB0 PC1.0 0x009E4730 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38030 XB1.2.1 ? PC1.2 0x00B38030 PC1.1 0x00AF7488 PC1.0 0x00ADE578 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicTelekinesisMoveAccelerate("fMagicTelekinesisMoveAccelerate", 4e+02f);
// INIT PC1.2.1 0x009EF150 XB1.2.1 0x829F4318 PC1.2 0x009EEE70 PC1.1 0x009BB3A0 PC1.0 0x009AD040 XB1.0 ?.
// DEST PC1.2.1 0x00A20790 XB1.2.1 0x82A1D3E0 PC1.2 0x00A204B0 PC1.1 0x009F5DC0 PC1.0 0x009E4740 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38038 XB1.2.1 ? PC1.2 0x00B38038 PC1.1 0x00AF7634 PC1.0 0x00ADE6F8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicTelekinesisMoveMax("fMagicTelekinesisMoveMax", 1e+03f);
// INIT PC1.2.1 0x009EF180 XB1.2.1 0x829F4358 PC1.2 0x009EEEA0 PC1.1 0x009BB3C0 PC1.0 0x009AD060 XB1.0 ?.
// DEST PC1.2.1 0x00A207A0 XB1.2.1 0x82A1D3F0 PC1.2 0x00A204C0 PC1.1 0x009F5DD0 PC1.0 0x009E4750 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38040 XB1.2.1 ? PC1.2 0x00B38040 PC1.1 0x00AF7264 PC1.0 0x00ADE360 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicTelekinesisDistanceMin("fMagicTelekinesisDistanceMin", 48.0f);
// INIT PC1.2.1 0x009EF1B0 XB1.2.1 0x829F4398 PC1.2 0x009EEED0 PC1.1 0x009BB3E0 PC1.0 0x009AD080 XB1.0 ?.
// DEST PC1.2.1 0x00A207B0 XB1.2.1 0x82A1D400 PC1.2 0x00A204D0 PC1.1 0x009F5DE0 PC1.0 0x009E4760 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38048 XB1.2.1 ? PC1.2 0x00B38048 PC1.1 0x00AF7498 PC1.0 0x00ADE3D8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicTelekinesisThrow("fMagicTelekinesisThrow", 1e+03f);
// INIT PC1.2.1 0x009EF1E0 XB1.2.1 0x829F43D8 PC1.2 0x009EEF00 PC1.1 0x009BB400 PC1.0 0x009AD0A0 XB1.0 ?.
// DEST PC1.2.1 0x00A207C0 XB1.2.1 0x82A1D410 PC1.2 0x00A204E0 PC1.1 0x009F5DF0 PC1.0 0x009E4770 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38050 XB1.2.1 ? PC1.2 0x00B38050 PC1.1 0x00AF7450 PC1.0 0x00ADE740 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicTelekinesisSpringDamping("fMagicTelekinesisSpringDamping", 0.5f);
// INIT PC1.2.1 0x009EF210 XB1.2.1 0x829F4418 PC1.2 0x009EEF30 PC1.1 0x009BB420 PC1.0 0x009AD0C0 XB1.0 ?.
// DEST PC1.2.1 0x00A207D0 XB1.2.1 0x82A1D420 PC1.2 0x00A204F0 PC1.1 0x009F5E00 PC1.0 0x009E4780 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38058 XB1.2.1 ? PC1.2 0x00B38058 PC1.1 0x00AF761C PC1.0 0x00ADE6E0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicTelekinesisSpringElasticity("fMagicTelekinesisSpringElasticity", 0.075f);
// INIT PC1.2.1 0x009EF240 XB1.2.1 0x829F4458 PC1.2 0x009EEF60 PC1.1 0x009BB440 PC1.0 0x009AD0E0 XB1.0 ?.
// DEST PC1.2.1 0x00A207E0 XB1.2.1 0x82A1D430 PC1.2 0x00A20500 PC1.1 0x009F5E10 PC1.0 0x009E4790 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38060 XB1.2.1 ? PC1.2 0x00B38060 PC1.1 0x00AF7500 PC1.0 0x00ADE588 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicTelekinesisObjectDamping("fMagicTelekinesisObjectDamping", 0.95f);
// INIT PC1.2.1 0x009EF270 XB1.2.1 0x829F4498 PC1.2 0x009EEF90 PC1.1 0x009BB460 PC1.0 0x009AD100 XB1.0 ?.
// DEST PC1.2.1 0x00A207F0 XB1.2.1 0x82A1D440 PC1.2 0x00A20510 PC1.1 0x009F5E20 PC1.0 0x009E47A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38068 XB1.2.1 ? PC1.2 0x00B38068 PC1.1 0x00AF7150 PC1.0 0x00ADE280 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicTelekinesisMaxForce("fMagicTelekinesisMaxForce", 1e+03f);
// INIT PC1.2.1 0x009EF2A0 XB1.2.1 0x829F44D8 PC1.2 0x009EEFC0 PC1.1 0x009BB480 PC1.0 0x009AD120 XB1.0 ?.
// DEST PC1.2.1 0x00A20800 XB1.2.1 0x82A1D450 PC1.2 0x00A20520 PC1.1 0x009F5E30 PC1.0 0x009E47B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38070 XB1.2.1 ? PC1.2 0x00B38070 PC1.1 0x00AF7358 PC1.0 0x00ADE498 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicTelekinesisComplexSpringDamping("fMagicTelekinesisComplexSpringDamping", 0.9f);
// INIT PC1.2.1 0x009EF2D0 XB1.2.1 0x829F4518 PC1.2 0x009EEFF0 PC1.1 0x009BB4A0 PC1.0 0x009AD140 XB1.0 ?.
// DEST PC1.2.1 0x00A20810 XB1.2.1 0x82A1D460 PC1.2 0x00A20530 PC1.1 0x009F5E40 PC1.0 0x009E47C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38078 XB1.2.1 ? PC1.2 0x00B38078 PC1.1 0x00AF720C PC1.0 0x00ADE410 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicTelekinesisComplexSpringElasticity("fMagicTelekinesisComplexSpringElasticity", 0.1f);
// INIT PC1.2.1 0x009EF300 XB1.2.1 0x829F4558 PC1.2 0x009EF020 PC1.1 0x009BB4C0 PC1.0 0x009AD160 XB1.0 ?.
// DEST PC1.2.1 0x00A20820 XB1.2.1 0x82A1D470 PC1.2 0x00A20540 PC1.1 0x009F5E50 PC1.0 0x009E47D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38080 XB1.2.1 ? PC1.2 0x00B38080 PC1.1 0x00AF75EC PC1.0 0x00ADE2C8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicTelekinesisComplexObjectDamping("fMagicTelekinesisComplexObjectDamping", 0.7f);
// INIT PC1.2.1 0x009EF330 XB1.2.1 0x829F4598 PC1.2 0x009EF050 PC1.1 0x009BB4E0 PC1.0 0x009AD180 XB1.0 ?.
// DEST PC1.2.1 0x00A20830 XB1.2.1 0x82A1D480 PC1.2 0x00A20550 PC1.1 0x009F5E60 PC1.0 0x009E47E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38088 XB1.2.1 ? PC1.2 0x00B38088 PC1.1 0x00AF71B8 PC1.0 0x00ADE288 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicTelekinesisComplexMaxForce("fMagicTelekinesisComplexMaxForce", 1e+03f);
// INIT PC1.2.1 0x009EF360 XB1.2.1 0x829F45D8 PC1.2 0x009EF080 PC1.1 0x009BB500 PC1.0 0x009AD1A0 XB1.0 ?.
// DEST PC1.2.1 0x00A20840 XB1.2.1 0x82A1D490 PC1.2 0x00A20560 PC1.1 0x009F5E70 PC1.0 0x009E47F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38090 XB1.2.1 ? PC1.2 0x00B38090 PC1.1 0x00AF73A4 PC1.0 0x00ADE4E8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicTelekinesisLiftPowerMult("fMagicTelekinesisLiftPowerMult", 0.5f);
// INIT PC1.2.1 0x009EF390 XB1.2.1 0x829F4618 PC1.2 0x009EF0B0 PC1.1 0x009BB520 PC1.0 0x009AD1C0 XB1.0 ?.
// DEST PC1.2.1 0x00A20850 XB1.2.1 0x82A1D4A0 PC1.2 0x00A20570 PC1.1 0x009F5E80 PC1.0 0x009E4800 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38098 XB1.2.1 ? PC1.2 0x00B38098 PC1.1 0x00AF7378 PC1.0 0x00ADE738 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicTelekinesiDistanceMult("fMagicTelekinesiDistanceMult", 1.0f);
// INIT PC1.2.1 0x009EF3C0 XB1.2.1 0x829F4658 PC1.2 0x009EF0E0 PC1.1 0x009BB540 PC1.0 0x009AD1E0 XB1.0 ?.
// DEST PC1.2.1 0x00A20860 XB1.2.1 0x82A1D4B0 PC1.2 0x00A20580 PC1.1 0x009F5E90 PC1.0 0x009E4810 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B380A0 XB1.2.1 ? PC1.2 0x00B380A0 PC1.1 0x00AF721C PC1.0 0x00ADE660 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicNightEyeAmbient("fMagicNightEyeAmbient", 0.75f);
// INIT PC1.2.1 0x009EF3F0 XB1.2.1 0x829F4698 PC1.2 0x009EF110 PC1.1 0x009BB560 PC1.0 0x009AD200 XB1.0 ?.
// DEST PC1.2.1 0x00A20870 XB1.2.1 0x82A1D4C0 PC1.2 0x00A20590 PC1.1 0x009F5EA0 PC1.0 0x009E4820 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B380A8 XB1.2.1 ? PC1.2 0x00B380A8 PC1.1 0x00AF7604 PC1.0 0x00ADE6D0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iMagicMaxPotionsNovice("iMagicMaxPotionsNovice", 5);
// INIT PC1.2.1 0x009EF410 XB1.2.1 0x829F46D8 PC1.2 0x009EF130 PC1.1 0x009BB580 PC1.0 0x009AD220 XB1.0 ?.
// DEST PC1.2.1 0x00A20880 XB1.2.1 0x82A1D4D0 PC1.2 0x00A205A0 PC1.1 0x009F5EB0 PC1.0 0x009E4830 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B380B0 XB1.2.1 ? PC1.2 0x00B380B0 PC1.1 0x00AF75AC PC1.0 0x00ADE690 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iMagicMaxPotionsApprentice("iMagicMaxPotionsApprentice", 5);
// INIT PC1.2.1 0x009EF430 XB1.2.1 0x829F4718 PC1.2 0x009EF150 PC1.1 0x009BB5A0 PC1.0 0x009AD240 XB1.0 ?.
// DEST PC1.2.1 0x00A20890 XB1.2.1 0x82A1D4E0 PC1.2 0x00A205B0 PC1.1 0x009F5EC0 PC1.0 0x009E4840 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B380B8 XB1.2.1 ? PC1.2 0x00B380B8 PC1.1 0x00AF7334 PC1.0 0x00ADE450 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iMagicMaxPotionsJourneyman("iMagicMaxPotionsJourneyman", 7);
// INIT PC1.2.1 0x009EF450 XB1.2.1 0x829F4758 PC1.2 0x009EF170 PC1.1 0x009BB5C0 PC1.0 0x009AD260 XB1.0 ?.
// DEST PC1.2.1 0x00A208A0 XB1.2.1 0x82A1D4F0 PC1.2 0x00A205C0 PC1.1 0x009F5ED0 PC1.0 0x009E4850 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B380C0 XB1.2.1 ? PC1.2 0x00B380C0 PC1.1 0x00AF7258 PC1.0 0x00ADE3A0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iMagicMaxPotionsExpert("iMagicMaxPotionsExpert", 7);
// INIT PC1.2.1 0x009EF470 XB1.2.1 0x829F4798 PC1.2 0x009EF190 PC1.1 0x009BB5E0 PC1.0 0x009AD280 XB1.0 ?.
// DEST PC1.2.1 0x00A208B0 XB1.2.1 0x82A1D500 PC1.2 0x00A205D0 PC1.1 0x009F5EE0 PC1.0 0x009E4860 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B380C8 XB1.2.1 ? PC1.2 0x00B380C8 PC1.1 0x00AF739C PC1.0 0x00ADE4F0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iMagicMaxPotionsMaster("iMagicMaxPotionsMaster", 10);
// INIT PC1.2.1 0x009EF490 XB1.2.1 0x829F47D8 PC1.2 0x009EF1B0 PC1.1 0x009BB600 PC1.0 0x009AD2A0 XB1.0 ?.
// DEST PC1.2.1 0x00A208C0 XB1.2.1 0x82A1D510 PC1.2 0x00A205E0 PC1.1 0x009F5EF0 PC1.0 0x009E4870 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B380D0 XB1.2.1 ? PC1.2 0x00B380D0 PC1.1 0x00AF7170 PC1.0 0x00ADE290 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicLevelMagnitudeMult("fMagicLevelMagnitudeMult", 0.25f);
// INIT PC1.2.1 0x009EF4C0 XB1.2.1 0x829F4818 PC1.2 0x009EF1E0 PC1.1 0x009BB620 PC1.0 0x009AD2C0 XB1.0 ?.
// DEST PC1.2.1 0x00A208D0 XB1.2.1 0x82A1D520 PC1.2 0x00A205F0 PC1.1 0x009F5F00 PC1.0 0x009E4880 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B380D8 XB1.2.1 0x82A730A4 PC1.2 0x00B380D8 PC1.1 0x00AF7470 PC1.0 0x00ADE400 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicDispelMagnitudeMult("fMagicDispelMagnitudeMult", 5.0f);
// INIT PC1.2.1 0x009EF4F0 XB1.2.1 0x829F4858 PC1.2 0x009EF210 PC1.1 0x009BB640 PC1.0 0x009AD2E0 XB1.0 ?.
// DEST PC1.2.1 0x00A208E0 XB1.2.1 0x82A1D530 PC1.2 0x00A20600 PC1.1 0x009F5F10 PC1.0 0x009E4890 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B380E0 XB1.2.1 ? PC1.2 0x00B380E0 PC1.1 0x00AF75DC PC1.0 0x00ADE710 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicCEEnchantMagOffset("fMagicCEEnchantMagOffset", 5.0f);
// INIT PC1.2.1 0x009EF520 XB1.2.1 0x829F4898 PC1.2 0x009EF240 PC1.1 0x009BB660 PC1.0 0x009AD300 XB1.0 ?.
// DEST PC1.2.1 0x00A208F0 XB1.2.1 0x82A1D540 PC1.2 0x00A20610 PC1.1 0x009F5F20 PC1.0 0x009E48A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B380E8 XB1.2.1 ? PC1.2 0x00B380E8 PC1.1 0x00AF731C PC1.0 0x00ADE708 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicDiseaseTransferBase("fMagicDiseaseTransferBase", 0.0f);
// INIT PC1.2.1 0x009EF550 XB1.2.1 0x829F48D8 PC1.2 0x009EF270 PC1.1 0x009BB680 PC1.0 0x009AD320 XB1.0 ?.
// DEST PC1.2.1 0x00A20900 XB1.2.1 0x82A1D550 PC1.2 0x00A20620 PC1.1 0x009F5F30 PC1.0 0x009E48B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B380F0 XB1.2.1 ? PC1.2 0x00B380F0 PC1.1 0x00AF74C8 PC1.0 0x00ADE490 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicDiseaseTransferMult("fMagicDiseaseTransferMult", 0.25f);
// INIT PC1.2.1 0x009EF580 XB1.2.1 0x829F4918 PC1.2 0x009EF2A0 PC1.1 0x009BB6A0 PC1.0 0x009AD340 XB1.0 ?.
// DEST PC1.2.1 0x00A20910 XB1.2.1 0x82A1D560 PC1.2 0x00A20630 PC1.1 0x009F5F40 PC1.0 0x009E48C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B380F8 XB1.2.1 ? PC1.2 0x00B380F8 PC1.1 0x00AF7188 PC1.0 0x00ADE5A8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicTrackingLimit("fMagicTrackingLimit", 3.0f);
// INIT PC1.2.1 0x009EF5B0 XB1.2.1 0x829F4958 PC1.2 0x009EF2D0 PC1.1 0x009BB6C0 PC1.0 0x009AD360 XB1.0 ?.
// DEST PC1.2.1 0x00A20920 XB1.2.1 0x82A1D570 PC1.2 0x00A20640 PC1.1 0x009F5F50 PC1.0 0x009E48D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38100 XB1.2.1 ? PC1.2 0x00B38100 PC1.1 0x00AF71C8 PC1.0 0x00ADE2F8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicTrackingLimitComplex("fMagicTrackingLimitComplex", 1.0f);
// INIT PC1.2.1 0x009EF5E0 XB1.2.1 0x829F4998 PC1.2 0x009EF300 PC1.1 0x009BB6E0 PC1.0 0x009AD380 XB1.0 ?.
// DEST PC1.2.1 0x00A20930 XB1.2.1 0x82A1D580 PC1.2 0x00A20650 PC1.1 0x009F5F60 PC1.0 0x009E48E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38108 XB1.2.1 ? PC1.2 0x00B38108 PC1.1 0x00AF71B0 PC1.0 0x00ADE2D8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicTrackingMultBall("fMagicTrackingMultBall", 1.0f);
// INIT PC1.2.1 0x009EF610 XB1.2.1 0x829F49D8 PC1.2 0x009EF330 PC1.1 0x009BB700 PC1.0 0x009AD3A0 XB1.0 ?.
// DEST PC1.2.1 0x00A20940 XB1.2.1 0x82A1D590 PC1.2 0x00A20660 PC1.1 0x009F5F70 PC1.0 0x009E48F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38110 XB1.2.1 ? PC1.2 0x00B38110 PC1.1 0x00AF74C0 PC1.0 0x00ADE430 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicTrackingMultBolt("fMagicTrackingMultBolt", 0.5f);
// INIT PC1.2.1 0x009EF640 XB1.2.1 0x829F4A18 PC1.2 0x009EF360 PC1.1 0x009BB720 PC1.0 0x009AD3C0 XB1.0 ?.
// DEST PC1.2.1 0x00A20950 XB1.2.1 0x82A1D5A0 PC1.2 0x00A20670 PC1.1 0x009F5F80 PC1.0 0x009E4900 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38118 XB1.2.1 ? PC1.2 0x00B38118 PC1.1 0x00AF7460 PC1.0 0x00ADE310 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicTrackingMultFog("fMagicTrackingMultFog", 1.0f);
// INIT PC1.2.1 0x009EF670 XB1.2.1 0x829F4A58 PC1.2 0x009EF390 PC1.1 0x009BB740 PC1.0 0x009AD3E0 XB1.0 ?.
// DEST PC1.2.1 0x00A20960 XB1.2.1 0x82A1D5B0 PC1.2 0x00A20680 PC1.1 0x009F5F90 PC1.0 0x009E4910 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38120 XB1.2.1 ? PC1.2 0x00B38120 PC1.1 0x00AF74D8 PC1.0 0x00ADE5C8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fShockBoltsLength("fShockBoltsLength", 1024.0f);
// INIT PC1.2.1 0x009EF6A0 XB1.2.1 0x829F4A98 PC1.2 0x009EF3C0 PC1.1 0x009BB760 PC1.0 0x009AD400 XB1.0 ?.
// DEST PC1.2.1 0x00A20970 XB1.2.1 0x82A1D5C0 PC1.2 0x00A20690 PC1.1 0x009F5FA0 PC1.0 0x009E4920 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38128 XB1.2.1 ? PC1.2 0x00B38128 PC1.1 0x00AF75F4 PC1.0 0x00ADE390 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fShockBoltsRadius("fShockBoltsRadius", 48.0f);
// INIT PC1.2.1 0x009EF6D0 XB1.2.1 0x829F4AD8 PC1.2 0x009EF3F0 PC1.1 0x009BB780 PC1.0 0x009AD420 XB1.0 ?.
// DEST PC1.2.1 0x00A20980 XB1.2.1 0x82A1D5D0 PC1.2 0x00A206A0 PC1.1 0x009F5FB0 PC1.0 0x009E4930 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38130 XB1.2.1 ? PC1.2 0x00B38130 PC1.1 0x00AF72A8 PC1.0 0x00ADE568 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fShockBoltsRadiusStrength("fShockBoltsRadiusStrength", 3.0f);
// INIT PC1.2.1 0x009EF700 XB1.2.1 0x829F4B18 PC1.2 0x009EF420 PC1.1 0x009BB7A0 PC1.0 0x009AD440 XB1.0 ?.
// DEST PC1.2.1 0x00A20990 XB1.2.1 0x82A1D5E0 PC1.2 0x00A206B0 PC1.1 0x009F5FC0 PC1.0 0x009E4940 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38138 XB1.2.1 ? PC1.2 0x00B38138 PC1.1 0x00AF71E8 PC1.0 0x00ADE408 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fShockBoltSmallWidth("fShockBoltSmallWidth", 3.0f);
// INIT PC1.2.1 0x009EF730 XB1.2.1 0x829F4B58 PC1.2 0x009EF450 PC1.1 0x009BB7C0 PC1.0 0x009AD460 XB1.0 ?.
// DEST PC1.2.1 0x00A209A0 XB1.2.1 0x82A1D5F0 PC1.2 0x00A206C0 PC1.1 0x009F5FD0 PC1.0 0x009E4950 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38140 XB1.2.1 ? PC1.2 0x00B38140 PC1.1 0x00AF758C PC1.0 0x00ADE630 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fShockBoltGrowWidth("fShockBoltGrowWidth", 1.0f);
// INIT PC1.2.1 0x009EF760 XB1.2.1 0x829F4B98 PC1.2 0x009EF480 PC1.1 0x009BB7E0 PC1.0 0x009AD480 XB1.0 ?.
// DEST PC1.2.1 0x00A209B0 XB1.2.1 0x82A1D600 PC1.2 0x00A206D0 PC1.1 0x009F5FE0 PC1.0 0x009E4960 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38148 XB1.2.1 ? PC1.2 0x00B38148 PC1.1 0x00AF74A0 PC1.0 0x00ADE468 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iShockNumBolts("iShockNumBolts", 8);
// INIT PC1.2.1 0x009EF780 XB1.2.1 0x829F4BD8 PC1.2 0x009EF4A0 PC1.1 0x009BB800 PC1.0 0x009AD4A0 XB1.0 ?.
// DEST PC1.2.1 0x00A209C0 XB1.2.1 0x82A1D610 PC1.2 0x00A206E0 PC1.1 0x009F5FF0 PC1.0 0x009E4970 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38150 XB1.2.1 ? PC1.2 0x00B38150 PC1.1 0x00AF74A8 PC1.0 0x00ADE600 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fShockCastVOffset("fShockCastVOffset", -5.0f);
// INIT PC1.2.1 0x009EF7B0 XB1.2.1 0x829F4C18 PC1.2 0x009EF4D0 PC1.1 0x009BB820 PC1.0 0x009AD4C0 XB1.0 ?.
// DEST PC1.2.1 0x00A209D0 XB1.2.1 0x82A1D620 PC1.2 0x00A206F0 PC1.1 0x009F6000 PC1.0 0x009E4980 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38158 XB1.2.1 ? PC1.2 0x00B38158 PC1.1 0x00AF7540 PC1.0 0x00ADE510 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fShockCoreColorR("fShockCoreColorR", 1.0f);
// INIT PC1.2.1 0x009EF7E0 XB1.2.1 0x829F4C58 PC1.2 0x009EF500 PC1.1 0x009BB840 PC1.0 0x009AD4E0 XB1.0 ?.
// DEST PC1.2.1 0x00A209E0 XB1.2.1 0x82A1D630 PC1.2 0x00A20700 PC1.1 0x009F6010 PC1.0 0x009E4990 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38160 XB1.2.1 ? PC1.2 0x00B38160 PC1.1 0x00AF7380 PC1.0 0x00ADE4D0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fShockCoreColorG("fShockCoreColorG", 1.0f);
// INIT PC1.2.1 0x009EF810 XB1.2.1 0x829F4C98 PC1.2 0x009EF530 PC1.1 0x009BB860 PC1.0 0x009AD500 XB1.0 ?.
// DEST PC1.2.1 0x00A209F0 XB1.2.1 0x82A1D640 PC1.2 0x00A20710 PC1.1 0x009F6020 PC1.0 0x009E49A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38168 XB1.2.1 ? PC1.2 0x00B38168 PC1.1 0x00AF73AC PC1.0 0x00ADE508 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fShockCoreColorB("fShockCoreColorB", 1.0f);
// INIT PC1.2.1 0x009EF840 XB1.2.1 0x829F4CD8 PC1.2 0x009EF560 PC1.1 0x009BB880 PC1.0 0x009AD520 XB1.0 ?.
// DEST PC1.2.1 0x00A20A00 XB1.2.1 0x82A1D650 PC1.2 0x00A20720 PC1.1 0x009F6030 PC1.0 0x009E49B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38170 XB1.2.1 ? PC1.2 0x00B38170 PC1.1 0x00AF7368 PC1.0 0x00ADE4B8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fShockGlowColorR("fShockGlowColorR", 0.0f);
// INIT PC1.2.1 0x009EF870 XB1.2.1 0x829F4D18 PC1.2 0x009EF590 PC1.1 0x009BB8A0 PC1.0 0x009AD540 XB1.0 ?.
// DEST PC1.2.1 0x00A20A10 XB1.2.1 0x82A1D660 PC1.2 0x00A20730 PC1.1 0x009F6040 PC1.0 0x009E49C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38178 XB1.2.1 ? PC1.2 0x00B38178 PC1.1 0x00AF72C8 PC1.0 0x00ADE688 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fShockGlowColorG("fShockGlowColorG", 0.6f);
// INIT PC1.2.1 0x009EF8A0 XB1.2.1 0x829F4D58 PC1.2 0x009EF5C0 PC1.1 0x009BB8C0 PC1.0 0x009AD560 XB1.0 ?.
// DEST PC1.2.1 0x00A20A20 XB1.2.1 0x82A1D670 PC1.2 0x00A20740 PC1.1 0x009F6050 PC1.0 0x009E49D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38180 XB1.2.1 ? PC1.2 0x00B38180 PC1.1 0x00AF766C PC1.0 0x00ADE718 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fShockGlowColorB("fShockGlowColorB", 1.0f);
// INIT PC1.2.1 0x009EF8D0 XB1.2.1 0x829F4D98 PC1.2 0x009EF5F0 PC1.1 0x009BB8E0 PC1.0 0x009AD580 XB1.0 ?.
// DEST PC1.2.1 0x00A20A30 XB1.2.1 0x82A1D680 PC1.2 0x00A20750 PC1.1 0x009F6060 PC1.0 0x009E49E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38188 XB1.2.1 ? PC1.2 0x00B38188 PC1.1 0x00AF7548 PC1.0 0x00ADE648 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iShockSegmentsPerBolt("iShockSegmentsPerBolt", 25);
// INIT PC1.2.1 0x009EF8F0 XB1.2.1 0x829F4DD8 PC1.2 0x009EF610 PC1.1 0x009BB900 PC1.0 0x009AD5A0 XB1.0 ?.
// DEST PC1.2.1 0x00A20A40 XB1.2.1 0x82A1D690 PC1.2 0x00A20760 PC1.1 0x009F6070 PC1.0 0x009E49F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38190 XB1.2.1 ? PC1.2 0x00B38190 PC1.1 0x00AF71E0 PC1.0 0x00ADE4C0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fShockSegmentLength("fShockSegmentLength", 32.0f);
// INIT PC1.2.1 0x009EF920 XB1.2.1 0x829F4E18 PC1.2 0x009EF640 PC1.1 0x009BB920 PC1.0 0x009AD5C0 XB1.0 ?.
// DEST PC1.2.1 0x00A20A50 XB1.2.1 0x82A1D6A0 PC1.2 0x00A20770 PC1.1 0x009F6080 PC1.0 0x009E4A00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38198 XB1.2.1 ? PC1.2 0x00B38198 PC1.1 0x00AF73B4 PC1.0 0x00ADE368 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fShockSegmentVariance("fShockSegmentVariance", 2e+01f);
// INIT PC1.2.1 0x009EF950 XB1.2.1 0x829F4E58 PC1.2 0x009EF670 PC1.1 0x009BB940 PC1.0 0x009AD5E0 XB1.0 ?.
// DEST PC1.2.1 0x00A20A60 XB1.2.1 0x82A1D6B0 PC1.2 0x00A20780 PC1.1 0x009F6090 PC1.0 0x009E4A10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B381A0 XB1.2.1 ? PC1.2 0x00B381A0 PC1.1 0x00AF7140 PC1.0 0x00ADE470 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iShockSubSegments("iShockSubSegments", 1);
// INIT PC1.2.1 0x009EF970 XB1.2.1 0x829F4E98 PC1.2 0x009EF690 PC1.1 0x009BB960 PC1.0 0x009AD600 XB1.0 ?.
// DEST PC1.2.1 0x00A20A70 XB1.2.1 0x82A1D6C0 PC1.2 0x00A20790 PC1.1 0x009F60A0 PC1.0 0x009E4A20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B381A8 XB1.2.1 ? PC1.2 0x00B381A8 PC1.1 0x00AF7478 PC1.0 0x00ADE520 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fShockSubSegmentVariance("fShockSubSegmentVariance", 0.0f);
// INIT PC1.2.1 0x009EF9A0 XB1.2.1 0x829F4ED8 PC1.2 0x009EF6C0 PC1.1 0x009BB980 PC1.0 0x009AD620 XB1.0 ?.
// DEST PC1.2.1 0x00A20A80 XB1.2.1 0x82A1D6D0 PC1.2 0x00A207A0 PC1.1 0x009F60B0 PC1.0 0x009E4A30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B381B0 XB1.2.1 ? PC1.2 0x00B381B0 PC1.1 0x00AF7230 PC1.0 0x00ADE380 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iShockBranchNumBolts("iShockBranchNumBolts", 3);
// INIT PC1.2.1 0x009EF9C0 XB1.2.1 0x829F4F18 PC1.2 0x009EF6E0 PC1.1 0x009BB9A0 PC1.0 0x009AD640 XB1.0 ?.
// DEST PC1.2.1 0x00A20A90 XB1.2.1 0x82A1D6E0 PC1.2 0x00A207B0 PC1.1 0x009F60C0 PC1.0 0x009E4A40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B381B8 XB1.2.1 ? PC1.2 0x00B381B8 PC1.1 0x00AF7468 PC1.0 0x00ADE730 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fShockBranchBoltsRadius("fShockBranchBoltsRadius", 24.0f);
// INIT PC1.2.1 0x009EF9F0 XB1.2.1 0x829F4F58 PC1.2 0x009EF710 PC1.1 0x009BB9C0 PC1.0 0x009AD660 XB1.0 ?.
// DEST PC1.2.1 0x00A20AA0 XB1.2.1 0x82A1D6F0 PC1.2 0x00A207C0 PC1.1 0x009F60D0 PC1.0 0x009E4A50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B381C0 XB1.2.1 ? PC1.2 0x00B381C0 PC1.1 0x00AF7160 PC1.0 0x00ADE270 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fShockBranchBoltsRadiusStrength("fShockBranchBoltsRadiusStrength", 3.0f);
// INIT PC1.2.1 0x009EFA20 XB1.2.1 0x829F4F98 PC1.2 0x009EF740 PC1.1 0x009BB9E0 PC1.0 0x009AD680 XB1.0 ?.
// DEST PC1.2.1 0x00A20AB0 XB1.2.1 0x82A1D700 PC1.2 0x00A207D0 PC1.1 0x009F60E0 PC1.0 0x009E4A60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B381C8 XB1.2.1 ? PC1.2 0x00B381C8 PC1.1 0x00AF72DC PC1.0 0x00ADE3E8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iShockBranchSegmentsPerBolt("iShockBranchSegmentsPerBolt", 50);
// INIT PC1.2.1 0x009EFA40 XB1.2.1 0x829F4FD8 PC1.2 0x009EF760 PC1.1 0x009BBA00 PC1.0 0x009AD6A0 XB1.0 ?.
// DEST PC1.2.1 0x00A20AC0 XB1.2.1 0x82A1D710 PC1.2 0x00A207E0 PC1.1 0x009F60F0 PC1.0 0x009E4A70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B381D0 XB1.2.1 ? PC1.2 0x00B381D0 PC1.1 0x00AF7408 PC1.0 0x00ADE618 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fShockBranchSegmentLength("fShockBranchSegmentLength", 32.0f);
// INIT PC1.2.1 0x009EFA70 XB1.2.1 0x829F5018 PC1.2 0x009EF790 PC1.1 0x009BBA20 PC1.0 0x009AD6C0 XB1.0 ?.
// DEST PC1.2.1 0x00A20AD0 XB1.2.1 0x82A1D720 PC1.2 0x00A207F0 PC1.1 0x009F6100 PC1.0 0x009E4A80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B381D8 XB1.2.1 ? PC1.2 0x00B381D8 PC1.1 0x00AF7360 PC1.0 0x00ADE4B0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fShockBranchSegmentVariance("fShockBranchSegmentVariance", 2e+01f);
// INIT PC1.2.1 0x009EFAA0 XB1.2.1 0x829F5058 PC1.2 0x009EF7C0 PC1.1 0x009BBA40 PC1.0 0x009AD6E0 XB1.0 ?.
// DEST PC1.2.1 0x00A20AE0 XB1.2.1 0x82A1D730 PC1.2 0x00A20800 PC1.1 0x009F6110 PC1.0 0x009E4A90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B381E0 XB1.2.1 ? PC1.2 0x00B381E0 PC1.1 0x00AF73BC PC1.0 0x00ADE680 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fShockBranchSubSegmentVariance("fSubSegmentVariance", 0.0f);
// INIT PC1.2.1 0x009EFAD0 XB1.2.1 0x829F5098 PC1.2 0x009EF7F0 PC1.1 0x009BBA60 PC1.0 0x009AD700 XB1.0 ?.
// DEST PC1.2.1 0x00A20AF0 XB1.2.1 0x82A1D740 PC1.2 0x00A20810 PC1.1 0x009F6120 PC1.0 0x009E4AA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B381E8 XB1.2.1 0x82A731B4 PC1.2 0x00B381E8 PC1.1 0x00AF75FC PC1.0 0x00ADE460 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fShockBranchLifetime("fShockBranchLifetime", 1.0f);
// INIT PC1.2.1 0x009EFB00 XB1.2.1 0x829F50D8 PC1.2 0x009EF820 PC1.1 0x009BBA80 PC1.0 0x009AD720 XB1.0 ?.
// DEST PC1.2.1 0x00A20B00 XB1.2.1 0x82A1D750 PC1.2 0x00A20820 PC1.1 0x009F6130 PC1.0 0x009E4AB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B381F0 XB1.2.1 ? PC1.2 0x00B381F0 PC1.1 0x00AF7158 PC1.0 0x00ADE6B0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iShockDebug("iShockDebug", 0);
// INIT PC1.2.1 0x009EFB20 XB1.2.1 0x829F5118 PC1.2 0x009EF840 PC1.1 0x009BBAA0 PC1.0 0x009AD740 XB1.0 ?.
// DEST PC1.2.1 0x00A20B10 XB1.2.1 0x82A1D760 PC1.2 0x00A20830 PC1.1 0x009F6140 PC1.0 0x009E4AC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B381F8 XB1.2.1 ? PC1.2 0x00B381F8 PC1.1 0x00AF727C PC1.0 0x00ADE608 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAbsorbBoltsRadius("fAbsorbBoltsRadius", 5.0f);
// INIT PC1.2.1 0x009EFB50 XB1.2.1 0x829F5158 PC1.2 0x009EF870 PC1.1 0x009BBAC0 PC1.0 0x009AD760 XB1.0 ?.
// DEST PC1.2.1 0x00A20B20 XB1.2.1 0x82A1D770 PC1.2 0x00A20840 PC1.1 0x009F6150 PC1.0 0x009E4AD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38200 XB1.2.1 ? PC1.2 0x00B38200 PC1.1 0x00AF72E4 PC1.0 0x00ADE5D8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAbsorbBoltsRadiusStrength("fAbsorbBoltsRadiusStrength", 3.0f);
// INIT PC1.2.1 0x009EFB80 XB1.2.1 0x829F5198 PC1.2 0x009EF8A0 PC1.1 0x009BBAE0 PC1.0 0x009AD780 XB1.0 ?.
// DEST PC1.2.1 0x00A20B30 XB1.2.1 0x82A1D780 PC1.2 0x00A20850 PC1.1 0x009F6160 PC1.0 0x009E4AE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38208 XB1.2.1 ? PC1.2 0x00B38208 PC1.1 0x00AF723C PC1.0 0x00ADE528 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAbsorbSegmentVariance("fAbsorbSegmentVariance", 7.0f);
// INIT PC1.2.1 0x009EFBB0 XB1.2.1 0x829F51D8 PC1.2 0x009EF8D0 PC1.1 0x009BBB00 PC1.0 0x009AD7A0 XB1.0 ?.
// DEST PC1.2.1 0x00A20B40 XB1.2.1 0x82A1D790 PC1.2 0x00A20860 PC1.1 0x009F6170 PC1.0 0x009E4AF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38210 XB1.2.1 ? PC1.2 0x00B38210 PC1.1 0x00AF7508 PC1.0 0x00ADE5E8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAbsorbTortuosityVariance("fAbsorbTortuosityVariance", 2.0f);
// INIT PC1.2.1 0x009EFBE0 XB1.2.1 0x829F5218 PC1.2 0x009EF900 PC1.1 0x009BBB20 PC1.0 0x009AD7C0 XB1.0 ?.
// DEST PC1.2.1 0x00A20B50 XB1.2.1 0x82A1D7A0 PC1.2 0x00A20870 PC1.1 0x009F6180 PC1.0 0x009E4B00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38218 XB1.2.1 ? PC1.2 0x00B38218 PC1.1 0x00AF72A0 PC1.0 0x00ADE3C0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAbsorbBoltSmallWidth("fAbsorbBoltSmallWidth", 7.0f);
// INIT PC1.2.1 0x009EFC10 XB1.2.1 0x829F5258 PC1.2 0x009EF930 PC1.1 0x009BBB40 PC1.0 0x009AD7E0 XB1.0 ?.
// DEST PC1.2.1 0x00A20B60 XB1.2.1 0x82A1D7B0 PC1.2 0x00A20880 PC1.1 0x009F6190 PC1.0 0x009E4B10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38220 XB1.2.1 ? PC1.2 0x00B38220 PC1.1 0x00AF73F8 PC1.0 0x00ADE2B8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAbsorbBoltGrowWidth("fAbsorbBoltGrowWidth", 0.0f);
// INIT PC1.2.1 0x009EFC40 XB1.2.1 0x829F5298 PC1.2 0x009EF960 PC1.1 0x009BBB60 PC1.0 0x009AD800 XB1.0 ?.
// DEST PC1.2.1 0x00A20B70 XB1.2.1 0x82A1D7C0 PC1.2 0x00A20890 PC1.1 0x009F61A0 PC1.0 0x009E4B20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38228 XB1.2.1 ? PC1.2 0x00B38228 PC1.1 0x00AF71F0 PC1.0 0x00ADE308 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iAbsorbNumBolts("iAbsorbNumBolts", 1);
// INIT PC1.2.1 0x009EFC60 XB1.2.1 0x829F52D8 PC1.2 0x009EF980 PC1.1 0x009BBB80 PC1.0 0x009AD820 XB1.0 ?.
// DEST PC1.2.1 0x00A20B80 XB1.2.1 0x82A1D7D0 PC1.2 0x00A208A0 PC1.1 0x009F61B0 PC1.0 0x009E4B30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38230 XB1.2.1 ? PC1.2 0x00B38230 PC1.1 0x00AF762C PC1.0 0x00ADE6E8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAbsorbCoreColorR("fAbsorbCoreColorR", 1.0f);
// INIT PC1.2.1 0x009EFC90 XB1.2.1 0x829F5318 PC1.2 0x009EF9B0 PC1.1 0x009BBBA0 PC1.0 0x009AD840 XB1.0 ?.
// DEST PC1.2.1 0x00A20B90 XB1.2.1 0x82A1D7E0 PC1.2 0x00A208B0 PC1.1 0x009F61C0 PC1.0 0x009E4B40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38238 XB1.2.1 ? PC1.2 0x00B38238 PC1.1 0x00AF74E0 PC1.0 0x00ADE440 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAbsorbCoreColorG("fAbsorbCoreColorG", 1.0f);
// INIT PC1.2.1 0x009EFCC0 XB1.2.1 0x829F5358 PC1.2 0x009EF9E0 PC1.1 0x009BBBC0 PC1.0 0x009AD860 XB1.0 ?.
// DEST PC1.2.1 0x00A20BA0 XB1.2.1 0x82A1D7F0 PC1.2 0x00A208C0 PC1.1 0x009F61D0 PC1.0 0x009E4B50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38240 XB1.2.1 ? PC1.2 0x00B38240 PC1.1 0x00AF7520 PC1.0 0x00ADE4A0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAbsorbCoreColorB("fAbsorbCoreColorB", 1.0f);
// INIT PC1.2.1 0x009EFCF0 XB1.2.1 0x829F5398 PC1.2 0x009EFA10 PC1.1 0x009BBBE0 PC1.0 0x009AD880 XB1.0 ?.
// DEST PC1.2.1 0x00A20BB0 XB1.2.1 0x82A1D800 PC1.2 0x00A208D0 PC1.1 0x009F61E0 PC1.0 0x009E4B60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38248 XB1.2.1 ? PC1.2 0x00B38248 PC1.1 0x00AF72D0 PC1.0 0x00ADE350 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAbsorbGlowColorR("fAbsorbGlowColorR", 0.0f);
// INIT PC1.2.1 0x009EFD20 XB1.2.1 0x829F53D8 PC1.2 0x009EFA40 PC1.1 0x009BBC00 PC1.0 0x009AD8A0 XB1.0 ?.
// DEST PC1.2.1 0x00A20BC0 XB1.2.1 0x82A1D810 PC1.2 0x00A208E0 PC1.1 0x009F61F0 PC1.0 0x009E4B70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38250 XB1.2.1 ? PC1.2 0x00B38250 PC1.1 0x00AF765C PC1.0 0x00ADE2D0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAbsorbGlowColorG("fAbsorbGlowColorG", 0.6f);
// INIT PC1.2.1 0x009EFD50 XB1.2.1 0x829F5418 PC1.2 0x009EFA70 PC1.1 0x009BBC20 PC1.0 0x009AD8C0 XB1.0 ?.
// DEST PC1.2.1 0x00A20BD0 XB1.2.1 0x82A1D820 PC1.2 0x00A208F0 PC1.1 0x009F6200 PC1.0 0x009E4B80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38258 XB1.2.1 ? PC1.2 0x00B38258 PC1.1 0x00AF72FC PC1.0 0x00ADE420 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAbsorbGlowColorB("fAbsorbGlowColorB", 1.0f);
// INIT PC1.2.1 0x009EFD80 XB1.2.1 0x829F5458 PC1.2 0x009EFAA0 PC1.1 0x009BBC40 PC1.0 0x009AD8E0 XB1.0 ?.
// DEST PC1.2.1 0x00A20BE0 XB1.2.1 0x82A1D830 PC1.2 0x00A20900 PC1.1 0x009F6210 PC1.0 0x009E4B90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38260 XB1.2.1 ? PC1.2 0x00B38260 PC1.1 0x00AF75BC PC1.0 0x00ADE6A0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAbsorbMoveSpeed("fAbsorbMoveSpeed", -5e+02f);
// INIT PC1.2.1 0x009EFDB0 XB1.2.1 0x829F5498 PC1.2 0x009EFAD0 PC1.1 0x009BBC60 PC1.0 0x009AD900 XB1.0 ?.
// DEST PC1.2.1 0x00A20BF0 XB1.2.1 0x82A1D840 PC1.2 0x00A20910 PC1.1 0x009F6220 PC1.0 0x009E4BA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38268 XB1.2.1 ? PC1.2 0x00B38268 PC1.1 0x00AF7190 PC1.0 0x00ADE3F0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAbsorbSegmentLength("fAbsorbSegmentLength", 1e+01f);
// INIT PC1.2.1 0x009EFDE0 XB1.2.1 0x829F54D8 PC1.2 0x009EFB00 PC1.1 0x009BBC80 PC1.0 0x009AD920 XB1.0 ?.
// DEST PC1.2.1 0x00A20C00 XB1.2.1 0x82A1D850 PC1.2 0x00A20920 PC1.1 0x009F6230 PC1.0 0x009E4BB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38270 XB1.2.1 ? PC1.2 0x00B38270 PC1.1 0x00AF7584 PC1.0 0x00ADE6D8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicCostScale("fMagicCostScale", 1.25f);
// INIT PC1.2.1 0x009EFE10 XB1.2.1 0x829F5518 PC1.2 0x009EFB30 PC1.1 0x009BBCA0 PC1.0 0x009AD940 XB1.0 ?.
// DEST PC1.2.1 0x00A20C10 XB1.2.1 0x82A1D860 PC1.2 0x00A20930 PC1.1 0x009F6240 PC1.0 0x009E4BC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38278 XB1.2.1 ? PC1.2 0x00B38278 PC1.1 0x00AF7324 PC1.0 0x00ADE3B0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fScrollCostMult("fScrollCostMult", 0.5f);
// INIT PC1.2.1 0x009EFE40 XB1.2.1 0x829F5558 PC1.2 0x009EFB60 PC1.1 0x009BBCC0 PC1.0 0x009AD960 XB1.0 ?.
// DEST PC1.2.1 0x00A20C20 XB1.2.1 0x82A1D870 PC1.2 0x00A20940 PC1.1 0x009F6250 PC1.0 0x009E4BD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38280 XB1.2.1 0x82A7324C PC1.2 0x00B38280 PC1.1 0x00AF7250 PC1.0 0x00ADE388 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iMaxPlayerSummonedCreatures("iMaxPlayerSummonedCreatures", 1);
// INIT PC1.2.1 0x009EFE60 XB1.2.1 0x829F5598 PC1.2 0x009EFB80 PC1.1 0x009BBCE0 PC1.0 0x009AD980 XB1.0 ?.
// DEST PC1.2.1 0x00A20C30 XB1.2.1 0x82A1D880 PC1.2 0x00A20950 PC1.1 0x009F6260 PC1.0 0x009E4BE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38288 XB1.2.1 ? PC1.2 0x00B38288 PC1.1 0x00AF72B8 PC1.0 0x00ADE370 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iMagnitudeLevelAffectsAll("iMagnitudeLevelAffectsAll", 25);
// INIT PC1.2.1 0x009EFE80 XB1.2.1 0x829F55D8 PC1.2 0x009EFBA0 PC1.1 0x009BBD00 PC1.0 0x009AD9A0 XB1.0 ?.
// DEST PC1.2.1 0x00A20C40 XB1.2.1 0x82A1D890 PC1.2 0x00A20960 PC1.1 0x009F6270 PC1.0 0x009E4BF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B38290 XB1.2.1 ? PC1.2 0x00B38290 PC1.1 0x00AF7420 PC1.0 0x00ADE2A8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fReflectedAbsorbChanceReduction("fReflectedAbsorbChanceReduction", 0.5f);

// Declarations of symbols defined elsewhere.
// GLOBAL PC1.2.1 0x00B37F30 XB1.2.1 ? PC1.2 0x00B37F30 PC1.1 0x00AF71A8 PC1.0 0x00ADE658 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagickaReturnBase;
// GLOBAL PC1.2.1 0x00B37F38 XB1.2.1 ? PC1.2 0x00B37F38 PC1.1 0x00AF7530 PC1.0 0x00ADE398 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagickaReturnMult;
// GLOBAL PC1.2.1 0x00B37F80 XB1.2.1 ? PC1.2 0x00B37F80 PC1.1 0x00AF74B0 PC1.0 0x00ADE5A0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fWortAlchmult;
// GLOBAL PC1.2.1 0x00B37F88 XB1.2.1 ? PC1.2 0x00B37F88 PC1.1 0x00AF7274 PC1.0 0x00ADE278 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fWortStrMult;
// GLOBAL PC1.2.1 0x00B380A8 XB1.2.1 ? PC1.2 0x00B380A8 PC1.1 0x00AF7604 PC1.0 0x00ADE6D0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iMagicMaxPotionsNovice;
// GLOBAL PC1.2.1 0x00B380B0 XB1.2.1 ? PC1.2 0x00B380B0 PC1.1 0x00AF75AC PC1.0 0x00ADE690 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iMagicMaxPotionsApprentice;
// GLOBAL PC1.2.1 0x00B380B8 XB1.2.1 ? PC1.2 0x00B380B8 PC1.1 0x00AF7334 PC1.0 0x00ADE450 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iMagicMaxPotionsJourneyman;
// GLOBAL PC1.2.1 0x00B380C0 XB1.2.1 ? PC1.2 0x00B380C0 PC1.1 0x00AF7258 PC1.0 0x00ADE3A0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iMagicMaxPotionsExpert;
// GLOBAL PC1.2.1 0x00B380C8 XB1.2.1 ? PC1.2 0x00B380C8 PC1.1 0x00AF739C PC1.0 0x00ADE4F0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iMagicMaxPotionsMaster;

// GLOBAL PC1.2.1 0x00B37560 XB1.2.1 ? PC1.2 0x00B37560 PC1.1 0x00AF6FA0 PC1.0 0x00ADD9C0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fFatigueJumpBase;
// GLOBAL PC1.2.1 0x00B37568 XB1.2.1 ? PC1.2 0x00B37568 PC1.1 0x00AF6A88 PC1.0 0x00ADDFC8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fFatigueJumpMult;
// GLOBAL PC1.2.1 0x00B37E38 XB1.2.1 ? PC1.2 0x00B37E38 PC1.1 0x00AF7178 PC1.0 0x00ADE2A0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicEnchantmentDrainBase;
// GLOBAL PC1.2.1 0x00B37E40 XB1.2.1 ? PC1.2 0x00B37E40 PC1.1 0x00AF75B4 PC1.0 0x00ADE698 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicEnchantmentDrainMult;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00548C00 XB1.2.1 ? PC1.2 0x00548CC0 PC1.1 0x0053CA20 PC1.0 0x0053D0A0 XB1.0 ?.
float MagicFormulas::AdjustMagicSpellCost(float afSpellCost, SInt32 aiCasterSkill, SInt32 aiCasterLuck)
{
    float fskill = GamePlayFormulas::GetLuckModifiedSkill(aiCasterSkill, aiCasterLuck) / 100.0f;
    float fcostBase = fMagicCasterSkillCostBase.uValue.f;
#ifdef VIBLIVION_OBSE
    if (OBSEHooks::IsUncapperActive() && (UInt32)aiCasterSkill > 100u)
    {
        const UInt32 uClamped = (UInt32)aiCasterSkill < 200u ? (UInt32)aiCasterSkill : 200u;
        fcostBase = (fcostBase * (float)(200u - uClamped)) / 100.0f;
    }
#endif
    float fSkillModifier = (1.0f - fskill) * fMagicCasterSkillCostMult.uValue.f + fcostBase;
    afSpellCost = fSkillModifier * afSpellCost;
    return afSpellCost;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00548D60 XB1.2.1 ? PC1.2 0x00548E20 PC1.1 0x0053CB80 PC1.0 0x0053D200 XB1.0 ?.
float MagicFormulas::CalcMagickaReturn(SInt32 aiWillpower, SInt32 aiStuntedMagicka, float afMaxMagicka)
{
    float result;
    if (aiStuntedMagicka > 0)
        result = 0.0f;
    else
        result = (aiWillpower * fMagickaReturnMult.uValue.f + fMagickaReturnBase.uValue.f) * (afMaxMagicka / 100.0f);
    return result;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00548EA0 XB1.2.1 ? PC1.2 0x00548F60 PC1.1 0x0053CCA0 PC1.0 0x0053D320 XB1.0 ?.
float MagicFormulas::GetWortcraftEffectStrength(float afAlchemyLuckModded)
{
    float fstrength = fWortAlchmult.uValue.f * afAlchemyLuckModded * fWortStrMult.uValue.f;
    return fstrength;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00548FB0 XB1.2.1 ? PC1.2 0x00549070 PC1.1 0x0053CDA0 PC1.0 0x0053D420 XB1.0 ?.
float MagicFormulas::CalcConstantEffectEnchantmentDrain(float afSpellCost)
{
    float fdrain = fMagicEnchantmentDrainMult.uValue.f * afSpellCost + fMagicEnchantmentDrainBase.uValue.f;
    return fdrain;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00548FD0 XB1.2.1 0x8229DB40 PC1.2 0x00549090 PC1.1 0x0053CDC0 PC1.0 0x0053D440 XB1.0 ?.
SInt32 MagicFormulas::GetMaxPotionCount(SInt32 aiAlchemySkill)
{
    switch (SkillLevel::GetSkillLevel(aiAlchemySkill))
    {
    case SkillLevel::APPRENTICE:
        return iMagicMaxPotionsApprentice.uValue.i;
    case SkillLevel::JOURNEYMAN:
        return iMagicMaxPotionsJourneyman.uValue.i;
    case SkillLevel::EXPERT:
        return iMagicMaxPotionsExpert.uValue.i;
    case SkillLevel::MASTER:
        return iMagicMaxPotionsMaster.uValue.i;
    }
    return iMagicMaxPotionsNovice.uValue.i;
}

// GLOBAL PC1.2.1 0x00B380E0 XB1.2.1 ? PC1.2 0x00B380E0 PC1.1 0x00AF75DC PC1.0 0x00ADE710 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicCEEnchantMagOffset;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00549060 XB1.2.1 ? PC1.2 0x00549120 PC1.1 0x0053CE50 PC1.0 0x0053D4D0 XB1.0 ?.
float MagicFormulas::CalcConstantEffectMagnitude(float afEffectBaseCost, float afConstantEffectEnchantFactor, SOUL_LEVEL aeSoulLevel, SInt32 aiAmountofEnchantment)
{
    float fresult = afEffectBaseCost * afConstantEffectEnchantFactor * aeSoulLevel + fMagicCEEnchantMagOffset.uValue.f + 0.5f;
    return FloatFloor(fresult);
}

// GLOBAL PC1.2.1 0x00B37F98 XB1.2.1 ? PC1.2 0x00B37F98 PC1.1 0x00AF7290 PC1.0 0x00ADE640 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicSunDamageBaseDamage;
// GLOBAL PC1.2.1 0x00B37FA0 XB1.2.1 ? PC1.2 0x00B37FA0 PC1.1 0x00AF7438 PC1.0 0x00ADE3E0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicSunDamageWaterScale;
// GLOBAL PC1.2.1 0x00B37FA8 XB1.2.1 ? PC1.2 0x00B37FA8 PC1.1 0x00AF7614 PC1.0 0x00ADE650 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicSunDamageSunHiddenScale;
// GLOBAL PC1.2.1 0x00B37FB0 XB1.2.1 ? PC1.2 0x00B37FB0 PC1.1 0x00AF73C4 PC1.0 0x00ADE4F8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicSunDamageMinWeather;

// Base magicka cost of an effect from its base cost, area, duration and magnitude.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00548B50 XB1.2.1 0x8229D808 PC1.2 0x00548C10 PC1.1 0x0053C990 PC1.0 0x0053D010 XB1.0 ?.
float MagicFormulas::GetMagicEffectCost(float afBaseEffectCost, SInt32 aiArea, SInt32 aiDuration, SInt32 aiMagnitude, bool abIsRangeTarget)
{
    float fArea = max(aiArea * fMagicAreaBaseCostMult.uValue.f, 1.0f);
    float fdurationModifier = !aiDuration ? 1.0f : (float)aiDuration;
    float fbaseCost = fdurationModifier * (fMagicDurMagBaseCostMult.uValue.f * afBaseEffectCost);
    float fmagnitudeModifier = !aiMagnitude ? 1.0f : pow((float)aiMagnitude, fMagicCostScale.uValue.f);
    float fCost = fbaseCost * fArea * fmagnitudeModifier;
    float fRange = abIsRangeTarget ? fMagicRangeTargetCostMult.uValue.f : 1.0f;
    return fRange * fCost;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00548EC0 XB1.2.1 ? PC1.2 0x00548F80 PC1.1 0x0053CCC0 PC1.0 0x0053D340 XB1.0 ?.
float MagicFormulas::CalcSunDamage(float afMagnitude, float afTimeOfDay, float afSunrise, float afSunset, bool abSunVisible, float afWeatherScale, bool abUnderWater)
{
    if (afTimeOfDay < afSunrise || afTimeOfDay > afSunset)
        return 0.0f;
    float ftimeMult;
    if (afTimeOfDay > 12)
        ftimeMult = (12.0f - afTimeOfDay) / (12.0f - afSunset);
    else
        ftimeMult = (12.0f - afTimeOfDay) / (12.0f - afSunrise);
    ftimeMult = (float)pow((double)ftimeMult, 4.0);
    ftimeMult = 1.0f - ftimeMult;
    float fweatherScale = fMagicSunDamageMinWeather.uValue.f + (1.0f - fMagicSunDamageMinWeather.uValue.f) * afWeatherScale;
    float fdirectSunDamageScale = !abSunVisible ? fMagicSunDamageSunHiddenScale.uValue.f : 1.0f;
    float fnoon = abUnderWater ? fMagicSunDamageWaterScale.uValue.f : 1.0f;
    float fdamage = fMagicSunDamageBaseDamage.uValue.f * afMagnitude * ftimeMult * fweatherScale * fnoon
 * fdirectSunDamageScale;
    return fdamage;
}

// GLOBAL PC1.2.1 0x00B37EA0 XB1.2.1 ? PC1.2 0x00B37EA0 PC1.1 0x00AF7448 PC1.0 0x00ADE550 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicExplosionPowerBase;
// GLOBAL PC1.2.1 0x00B37EA8 XB1.2.1 ? PC1.2 0x00B37EA8 PC1.1 0x00AF7490 PC1.0 0x00ADE590 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicExplosionPowerMult;
// GLOBAL PC1.2.1 0x00B37EB0 XB1.2.1 ? PC1.2 0x00B37EB0 PC1.1 0x00AF72B0 PC1.0 0x00ADE3D0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicExplosionAgilityMult;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00548CD0 XB1.2.1 0x8229D990 PC1.2 0x00548D90 PC1.1 0x0053CB10 PC1.0 0x0053D190 XB1.0 ?.
float MagicFormulas::CheckExplosionStrength(SInt32 aiPower, SInt32 aiRadius, float afDistance, SInt32 aiSkill, SInt32 aiLuck, float afFatigue)
{
    float fFalloff;
    if (aiRadius > 0)
    {
        float fdistanceRatio = afDistance / aiRadius;
        fdistanceRatio = fdistanceRatio * fdistanceRatio;
        fFalloff = 1.0f - fdistanceRatio;
    }
    else
        fFalloff = 1.0f;
    float fblastPower = fMagicExplosionPowerMult.uValue.f * fFalloff * aiPower + fMagicExplosionPowerBase.uValue.f;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 && !defined(XENON) // 1.0/1.1 and Xbox keep the float skill
    double dSkill = GamePlayFormulas::GetLuckModifiedSkill(aiSkill, aiLuck);
#else
    float dSkill = GamePlayFormulas::GetLuckModifiedSkill(aiSkill, aiLuck);
#endif
    float fmodAgility = GamePlayFormulas::CalcFatigueMult(afFatigue) * dSkill;
    float fResult = fblastPower - fMagicExplosionAgilityMult.uValue.f * fmodAgility;
    return fResult;
}


namespace SkillLevel { Value GetSkillLevel(SInt32 value); }

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00548DA0 XB1.2.1 ? PC1.2 0x00548E60 PC1.1 0x0053CBB0 PC1.0 0x0053D230 XB1.0 ?.
float MagicFormulas::CalcFatigueCasting(float afSpellCost)
{
    return fFatigueCastMult.uValue.f * afSpellCost + fFatigueCastBase.uValue.f;
}

// Defined in Oblivion/Interface/Interface.cpp.
extern SettingT<GameSettingCollection> sNo;
extern SettingT<GameSettingCollection> sFirstPersonSkeleton;
extern SettingT<GameSettingCollection> iPlayerCustomClass;

namespace SkillLevel { SInt32 GetSkillLevelMinimum(Value aeLevel); }

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00548DC0 XB1.2.1 ? PC1.2 0x00548E80 PC1.1 0x0053CBD0 PC1.0 0x0053D250 XB1.0 ?.
float MagicFormulas::GetMagicArmorModifier(SInt32 aiLightArmorSkill, SInt32 aiLightArmorSum, SInt32 aiHeavyArmorSkill, SInt32 aiHeavyArmorSum, SInt32 aiLuck)
{
    float ftotalArmorSum = (aiLightArmorSum + aiHeavyArmorSum) / 100.0f;
    if (ftotalArmorSum <= 0.0f)
        return 1.0f;
    SInt32 iskillThreshhold = SkillLevel::GetSkillLevelMinimum(SkillLevel::JOURNEYMAN);
    float flightArmorPart = aiLightArmorSkill >= iskillThreshhold ? 0.0f : (50 - min(aiLightArmorSkill, 100)) * 2 * (aiLightArmorSum / 100.0f);
    float fheavyArmorPart = aiHeavyArmorSkill >= iskillThreshhold ? 0.0f : (50 - min(aiHeavyArmorSkill, 100)) * 2 * (aiHeavyArmorSum / 100.0f);
    float fresult = 1.0f - (fMagicArmorPenaltyMax.uValue.f - fMagicArmorPenaltyMin.uValue.f) * (fheavyArmorPart + flightArmorPart) / 100.0f - fMagicArmorPenaltyMin.uValue.f;
    return fresult;
}

extern SettingT<GameSettingCollection> fMagicDiseaseTransferMult;
extern SettingT<GameSettingCollection> fMagicDiseaseTransferBase;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005490C0 XB1.2.1 ? PC1.2 0x00549180 PC1.1 0x0053CEA0 PC1.0 0x0053D520 XB1.0 ?.
float MagicFormulas::CalcDiseaseTransferChance(SInt32 aiResistance)
{
    if (aiResistance >= 100)
        aiResistance = 100;
    float fresult = (100 - aiResistance) * fMagicDiseaseTransferMult.uValue.f + fMagicDiseaseTransferBase.uValue.f;
    return fresult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00548B30 XB1.2.1 ? PC1.2 0x00548BF0 PC1.1 0x0053C970 PC1.0 0x0053CFF0 XB1.0 ?.
float MagicFormulas::GetMagicFatigueModifier(float afFatigue)
{
    return fMagicFatigueDrainMult.uValue.f * afFatigue + fMagicFatigueDrainBase.uValue.f;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00548C50 XB1.2.1 0x8229D918 PC1.2 0x00548D10 PC1.1 0x0053CA50 PC1.0 0x0053D0D0 XB1.0 ?.
SkillLevel::Value MagicFormulas::GetMagicSpellLevel(float afSpellCost)
{
    float fadjustedCost = afSpellCost * fMagicSpellLevelCostMult.uValue.f + fMagicSpellLevelCostBase.uValue.f;
    if (fadjustedCost < fMagicSpellLevelApprenticeMin.uValue.f)
        return SkillLevel::NOVICE;
    if (fadjustedCost < fMagicSpellLevelJourneymanMin.uValue.f)
        return SkillLevel::APPRENTICE;
    if (fadjustedCost < fMagicSpellLevelExpertMin.uValue.f)
        return SkillLevel::JOURNEYMAN;
    if (fadjustedCost < fMagicSpellLevelMasterMin.uValue.f)
        return SkillLevel::EXPERT;
    return SkillLevel::MASTER;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00548AD0 XB1.2.1 ? PC1.2 0x00548B90 PC1.1 0x0053CAC0 PC1.0 0x0053D140 XB1.0 ?.
float MagicFormulas::GetMagicTargetResistance(SInt32 aiCasterSkill, SInt32 aiCasterLuck, SInt32 aiTargetWillpower, float afTargetMagicTypeResistance, float afTargetEffectResistance)
{
    if (afTargetMagicTypeResistance >= 100.0f || afTargetEffectResistance >= 100.0f)
        return 0.0f;
    float ftypeResistance = afTargetMagicTypeResistance / 100.0f;
    float feffectResistance = afTargetEffectResistance / 100.0f;
    float fresistance = 1.0f - (ftypeResistance + (1.0f - ftypeResistance) * feffectResistance);
    return fresistance;
}

// Whether a command/calm effect of a magnitude affects an actor of a level.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00549020 XB1.2.1 0x8229DC00 PC1.2 0x005490E0 PC1.1 0x0053CE10 PC1.0 0x0053D490 XB1.0 ?.
bool MagicFormulas::CheckTargetLevelMagnitude(SInt32 aiTargetLevel, float afMagnitude)
{
    float fmagnitudeLevel = fMagicLevelMagnitudeMult.uValue.f * afMagnitude;
    if (fmagnitudeLevel >= iMagnitudeLevelAffectsAll.uValue.i)
        return true;
    return (SInt32)aiTargetLevel <= fmagnitudeLevel;
}

