// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Package.cpp).
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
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
#include "Oblivion/AI/FleePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/AI/SpectatorPackage.h"
#include "Oblivion/AI/TrespassPackage.h"
#include "Oblivion/Misc/calendar.h"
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
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathHigh.h"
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
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"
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

// GLOBAL PC1.2.1 0x00B12988 XB1.2.1 ? PC1.2 0x00B12988 PC1.1 0x00AD35D0 PC1.0 0x00ABDFE0 XB1.0 ?. Name src: OR PDB
char* PackageTypeNames[33] = { const_cast<char*>("Find"), const_cast<char*>("Follow"), const_cast<char*>("Escort"), const_cast<char*>("Eat"), const_cast<char*>("Sleep"), const_cast<char*>("Wander"), const_cast<char*>("Travel"), const_cast<char*>("Accompany"), const_cast<char*>("Use Item At"), const_cast<char*>("Ambush"), const_cast<char*>("Flee not Combat"), const_cast<char*>("Cast Magic"), const_cast<char*>("Combat"), const_cast<char*>("CombatLow"), const_cast<char*>("Activate"), const_cast<char*>("Alarm"), const_cast<char*>("Flee"), const_cast<char*>("Trespass"), const_cast<char*>("Dialogue"), const_cast<char*>("Spectator"), const_cast<char*>("ReactToDead"), const_cast<char*>("GetUp from Chair/Bed"), const_cast<char*>("Mount Horse"), const_cast<char*>("Dis-mount Horse"), const_cast<char*>("Do Nothing"), const_cast<char*>("Cast Target Spell"), const_cast<char*>("Cast Touch Spell"), const_cast<char*>("Vampire Feed"), const_cast<char*>("Surface"), const_cast<char*>("Search for Attacker"), const_cast<char*>("Clear Mount Position"), const_cast<char*>("Summon Creature Defend"), const_cast<char*>("Movement Blocked") };


// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00568240 XB1.2.1 0x822C1F20 PC1.2 0x005681B0 PC1.1 0x0055B5C0 PC1.0 0x0055BC10 XB1.0 ?.
PACKAGE_OBJECT_TYPE TESPackage::GetObjectTypeFromForm(TESForm* apForm)
{
    PACKAGE_OBJECT_TYPE aeType = POTYPE_NONE;
    if (apForm)
    {
        switch (apForm->GetFormType())
        {
        case ACTI_ID: aeType = POTYPE_ACTI; break;
        case APPA_ID: aeType = POTYPE_APPA; break;
        case BOOK_ID: aeType = POTYPE_BOOK; break;
        case CONT_ID: aeType = POTYPE_CONT; break;
        case DOOR_ID: aeType = POTYPE_DOOR; break;
        case LIGH_ID: aeType = POTYPE_LIGH; break;
        case MISC_ID: aeType = POTYPE_MISC; break;
        case FLOR_ID: aeType = POTYPE_FLOR; break;
        case FURN_ID: aeType = POTYPE_FURN; break;
        case NPC__ID: aeType = POTYPE_NPC; break;
        case CREA_ID: aeType = POTYPE_CREA; break;
        case SLGM_ID: aeType = POTYPE_SLGM; break;
        case KEYM_ID: aeType = POTYPE_KEYM; break;
        case ALCH_ID: aeType = ((AlchemyItem*)apForm)->IsFood() ? POTYPE_FOOD : POTYPE_ALCH; break;
        case INGR_ID: aeType = (((IngredientItem*)apForm)->data.iFlags & 2) ? POTYPE_FOOD : POTYPE_INGR; break;
        case CLOT_ID: aeType = POTYPE_CLOT; break;
        case ARMO_ID: aeType = POTYPE_ARMO; break;
        case WEAP_ID:
        {
            UInt8 type = (UInt8)((TESObjectWEAP*)apForm)->GetWeaponType();
            if (type == WEAPON_MARKSMAN_BOW || type == WEAPON_STAFF)
                aeType = POTYPE_WEAP_RANGED;
            else
                aeType = POTYPE_WEAP_MELEE;
            break;
        }
        case AMMO_ID: aeType = POTYPE_ARMO; break;
        case SPEL_ID: aeType = POTYPE_SPELL; break;
        }
    }
    return aeType;
}

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009FA4A0 XB1.2.1 0x82A06A88 PC1.2 0x009FA1C0 PC1.1 0x009C6CA0 PC1.0 0x009B8230 XB1.0 ?.
// DEST PC1.2.1 0x00A23FC0 XB1.2.1 0x82A208C8 PC1.2 0x00A23CE0 PC1.1 0x009F92D0 PC1.0 0x009E7C50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A3C8 XB1.2.1 ? PC1.2 0x00B3A3C8 PC1.1 0x00AFA074 PC1.0 0x00AE0EF8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fTargetSearchRadius("fTargetSearchRadius", 2e+04f);
// INIT PC1.2.1 0x009FA4D0 XB1.2.1 0x82A06AC8 PC1.2 0x009FA1F0 PC1.1 0x009C6CC0 PC1.0 0x009B8250 XB1.0 ?.
// DEST PC1.2.1 0x00A23FD0 XB1.2.1 0x82A208D8 PC1.2 0x00A23CF0 PC1.1 0x009F92E0 PC1.0 0x009E7C60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A3D0 XB1.2.1 ? PC1.2 0x00B3A3D0 PC1.1 0x00AFA054 PC1.0 0x00AE0ED8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sCrimeTypeSteal("sCrimeTypeSteal", "Steal");
// INIT PC1.2.1 0x009FA4F0 XB1.2.1 0x82A06B08 PC1.2 0x009FA210 PC1.1 0x009C6CE0 PC1.0 0x009B8270 XB1.0 ?.
// DEST PC1.2.1 0x00A23FE0 XB1.2.1 0x82A208E8 PC1.2 0x00A23D00 PC1.1 0x009F92F0 PC1.0 0x009E7C70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A3D8 XB1.2.1 ? PC1.2 0x00B3A3D8 PC1.1 0x00AFA04C PC1.0 0x00AE0ED0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sCrimeTypePickpocket("sCrimeTypePickpocket", "Pickpocket");
// INIT PC1.2.1 0x009FA510 XB1.2.1 0x82A06B48 PC1.2 0x009FA230 PC1.1 0x009C6D00 PC1.0 0x009B8290 XB1.0 ?.
// DEST PC1.2.1 0x00A23FF0 XB1.2.1 0x82A208F8 PC1.2 0x00A23D10 PC1.1 0x009F9300 PC1.0 0x009E7C80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A3E0 XB1.2.1 ? PC1.2 0x00B3A3E0 PC1.1 0x00AFA088 PC1.0 0x00AE0F0C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sCrimeTypeTrespass("sCrimeTypeTrespass", "Trespass");
// INIT PC1.2.1 0x009FA530 XB1.2.1 0x82A06B88 PC1.2 0x009FA250 PC1.1 0x009C6D20 PC1.0 0x009B82B0 XB1.0 ?.
// DEST PC1.2.1 0x00A24000 XB1.2.1 0x82A20908 PC1.2 0x00A23D20 PC1.1 0x009F9310 PC1.0 0x009E7C90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A3E8 XB1.2.1 ? PC1.2 0x00B3A3E8 PC1.1 0x00AFA01C PC1.0 0x00AE0EA0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sCrimeTypeAttack("sCrimeTypeAttack", "Attack");
// INIT PC1.2.1 0x009FA550 XB1.2.1 0x82A06BC8 PC1.2 0x009FA270 PC1.1 0x009C6D40 PC1.0 0x009B82D0 XB1.0 ?.
// DEST PC1.2.1 0x00A24010 XB1.2.1 0x82A20918 PC1.2 0x00A23D30 PC1.1 0x009F9320 PC1.0 0x009E7CA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A3F0 XB1.2.1 ? PC1.2 0x00B3A3F0 PC1.1 0x00AFA05C PC1.0 0x00AE0EE0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sCrimeTypeMurder("sCrimeTypeMurder", "Murder");
// INIT PC1.2.1 0x009FA570 XB1.2.1 0x82A06C08 PC1.2 0x009FA290 PC1.1 0x009C6D60 PC1.0 0x009B82F0 XB1.0 ?.
// DEST PC1.2.1 0x00A24020 XB1.2.1 0x82A20928 PC1.2 0x00A23D40 PC1.1 0x009F9330 PC1.0 0x009E7CB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A3F8 XB1.2.1 ? PC1.2 0x00B3A3F8 PC1.1 0x00AFA090 PC1.0 0x00AE0F14 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sCrimeTypeStealHorse("sCrimeTypeStealHorse", "Steal Horse");

// FUNCTION PC1.2.1 0x00568E90 XB1.2.1 0x822BE350 PC1.2 0x00568E00 PC1.1 0x0055C660 PC1.0 0x0055CCB0 XB1.0 ?.

// FUNCTION PC1.2.1 0x006072C0 XB1.2.1 0x823966B0 PC1.2 0x00607100 PC1.1 0x005F7540 PC1.0 0x005F7630 XB1.0 ?.

// FUNCTION PC1.2.1 0x00626780 XB1.2.1 0x823BD540 PC1.2 0x00626510 PC1.1 0x00615270 PC1.0 0x00615410 XB1.0 ?.

// FUNCTION PC1.2.1 0x00627660 XB1.2.1 0x823BEA58 PC1.2 0x006273F0 PC1.1 0x00616B50 PC1.0 0x00616CF0 XB1.0 ?.

// FUNCTION PC1.2.1 0x0067C2E0 XB1.2.1 0x82431A08 PC1.2 0x0067BCC0 PC1.1 0x00666890 PC1.0 0x006669A0 XB1.0 ?.

// FUNCTION PC1.2.1 0x0067D370 XB1.2.1 0x824327C0 PC1.2 0x0067CD50 PC1.1 0x00667370 PC1.0 0x00667480 XB1.0 ?.

// FUNCTION PC1.2.1 0x0061F8D0 XB1.2.1 0x823A5940 PC1.2 0x0061F650 PC1.1 0x0060CE90 PC1.0 0x0060D020 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00566110 XB1.2.1 0x822C1E80 PC1.2 0x00566080 PC1.1 0x0055B540 PC1.0 0x0055BB90 XB1.0 ?.
void TESPackage::LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags)
{
    TESForm::LoadGame(aiFlags, aiCurrentFlags);
    if (aiFlags & CHANGE_PACKAGE_NEVER_RUN)
        PackData.iPackFlags |= 0x8000;
    if (aiFlags & CHANGE_PACKAGE_WAITING)
        PackData.iPackFlags |= 0x10000;
}

// FUNCTION PC1.2.1 0x00568E10 XB1.2.1 0x822BE2E0 PC1.2 0x00568D80 PC1.1 0x0055C4C0 PC1.0 0x0055CB10 XB1.0 ?.
TESPackage::TESPackage()
{
    SetFormType(PACK_ID);
    TESPackage::InitializeData();
}

// FUNCTION PC1.2.1 0x00568640 XB1.2.1 0x822BE3B0 PC1.2 0x005685B0 PC1.1 0x0055C580 PC1.0 0x0055CBD0 XB1.0 ?.
TESPackage::~TESPackage()
{
    bool closing = pDataHandler->GetClearingData();
    if (!closing)
        g_processManager.NullOutActorsPackage(this);
    {
        extern void G156_OnPackageDeleted(TESPackage* p, bool abClosing);
        G156_OnPackageDeleted(this, closing);
    }
    UInt32 formID = GetFormID();
    if (pDataHandler->IsFormIDCreated(formID))
        PackData.iPackFlags &= ~0x800;
    delete pPackLoc;
    delete pPackTarg;
    packConditions.ClearAllConditionItems();
    TESForm::ClearData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00568730 XB1.2.1 0x822BE450 PC1.2 0x005686A0 PC1.1 0x0055B9B0 PC1.0 0x0055C000 XB1.0 ?.
void TESPackage::InitializeData()
{
    PackData.iPackFlags = 0;
    PackData.cPackType = 0;
    pPackLoc = 0;
    pPackTarg = 0;
    SetPackageSchedule(0);
    ePROCEDURE_TYPE = PACKAGE_PROCEDURE_NONE;
    UInt32 formID = GetFormID();
    if (pDataHandler->IsFormIDCreated(formID))
        PackData.iPackFlags &= ~0x800;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00566190 XB1.2.1 0x822BE4B0 PC1.2 0x00566100 PC1.1 0x0055B9F0 PC1.0 0x0055C040 XB1.0 ?.
void TESPackage::ClearData()
{
    delete pPackLoc;
    delete pPackTarg;
    packConditions.ClearAllConditionItems();
    TESForm::ClearData();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00566380 XB1.2.1 0x822BE930 PC1.2 0x005662F0 PC1.1 0x0055BBD0 PC1.0 0x0055C220 XB1.0 ?.
void TESPackage::Copy(TESForm* apCopy)
{
    TESPackage* pcopy = dynamic_cast<TESPackage*>(apCopy);
    if (pcopy)
    {
        CopyAllComponents(pcopy);
        SetPackageLocation(pcopy->pPackLoc);
        SetPackageTarget(pcopy->pPackTarg);
        SetPackageSchedule(&pcopy->packSched);
        PackData.iPackFlags = pcopy->PackData.iPackFlags;
        SetPackageConditions(&pcopy->packConditions);
        SetPackType((PTYPE)((SInt8)pcopy->GetPackType()));
        ePROCEDURE_TYPE = pcopy->ePROCEDURE_TYPE;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00566400 XB1.2.1 0x822BEA58 PC1.2 0x00566370 PC1.1 0x005599F0 PC1.0 0x0055A040 XB1.0 ?.
bool TESPackage::Compare(TESForm* apCompare)
{
    TESPackage* pcomp = dynamic_cast<TESPackage*>(apCompare);
    if (!pcomp)
        return true;
    if (CompareAllComponents(pcomp))
        return true;
    if (PackData.cPackType != pcomp->PackData.cPackType)
        return true;
    if (PackData.iPackFlags != pcomp->PackData.iPackFlags)
        return true;
    PackageLocation* ourLocation = pPackLoc;
    if (ourLocation)
    {
        PackageLocation* theirLocation = pcomp->pPackLoc;
        if (ourLocation->Compare(theirLocation))
            return true;
    }
    else if (pcomp->GetPackageLocation())
        return true;
    PackageTarget* ourTarget = pPackTarg;
    if (ourTarget)
    {
        PackageTarget* theirTarget = pcomp->pPackTarg;
        if (ourTarget->Compare(theirTarget))
            return true;
    }
    else if (pcomp->GetPackageTarget())
        return true;
    PackageSchedule* ourTime = &packSched;
    if (ourTime)
    {
        PackageSchedule* theirTime = &pcomp->packSched;
        if (ourTime->Compare(theirTime))
            return true;
    }
    else if (&pcomp->packSched)
        return true;
    TESCondition* ourConditions = &packConditions;
    if (ourConditions)
    {
        TESCondition* theirConditions = &pcomp->packConditions;
        if (ourConditions->Compare(theirConditions))
            return true;
    }
    else if (&pcomp->packConditions)
        return true;
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005664D0 XB1.2.1 0x822BEC38 PC1.2 0x00566440 PC1.1 0x00559AD0 PC1.0 0x0055A120 XB1.0 ?.
void TESPackage::Save()
{
    StartForm();
    AddChunk(PKDT_ID, &PackData.iPackFlags, 8);
    if (pPackLoc)
        this->pPackLoc->Save();
    PackageSchedule* schedule = &packSched;
    if (schedule)
        schedule->Save();
    if (pPackTarg)
        this->pPackTarg->Save();
    TESCondition* list = &packConditions;
    if (list)
        list->Save();
    CloseForm();
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00566530 XB1.2.1 0x822BED90 PC1.2 0x005664A0 PC1.1 0x0055BC50 PC1.0 0x0055C2A0 XB1.0 ?.
bool TESPackage::Load(TESFile* apFile)
{
    if ((UInt8)apFile->GetTESForm() != PACK_ID)
        return false;
    LoadForm(apFile);
    do
    {
        switch ((SInt32)apFile->GetTESChunk())
        {
        case 'TDKP':
            {
                UInt32 size = apFile->GetChunkSize();
                if (size == 4)
                {
                    OLD_PACKAGE_DATA PData;
                    memset(&PData, 0, sizeof(PData));
                    apFile->GetChunkData(&PData, size);
                    PackData.iPackFlags = PData.sPackFlags;
                    SetPackType((PTYPE)PData.cPackType);
                }
                else if (size == 8)
                {
                    PACKAGE_DATA PData;
                    memset(&PData, 0, sizeof(PData));
                    apFile->GetChunkData(&PData, 8);
                    PackData.iPackFlags = PData.iPackFlags;
                    SetPackType((PTYPE)PData.cPackType);
                }
                else
                {
                    Warning("File '%s' contains package data of unrecognized type.", apFile->GetFilename());
                    PackData.iPackFlags = 0;
                    SetPackType(PTYPE_EXPLORE);
                }
            }
            break;
        case 'DIDE':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0x200);
                SetFormEditorID(pMessage);
            }
            break;
        case 'TDLP':
            {
                PACK_LOC_FILE PLData;
                memset(&PLData, 0, sizeof(PLData));
                apFile->GetChunkData(&PLData, sizeof(PLData));
                PackageLocation packLocation(&PLData);
                SetPackageLocation(&packLocation);
            }
            break;
        case 'TDSP':
            {
                PACK_SCHED_DATA PSData;
                memset(&PSData, 0, sizeof(PSData));
                apFile->GetChunkData(&PSData, sizeof(PSData));
                PackageSchedule packSchedule(&PSData);
                SetPackageSchedule(&packSchedule);
            }
            break;
        case 'TDTP':
            {
                PACK_TARG_FILE PTData;
                memset(&PTData, 0, sizeof(PTData));
                apFile->GetChunkData(&PTData, sizeof(PTData));
                PackageTarget packTarget(&PTData);
                SetPackageTarget(&packTarget);
            }
            break;
        case 'ADTC':
        case 'TDTC':
            packConditions.Load(apFile);
            break;
        }
    } while (apFile->NextChunk());
    SetInitialized(0);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005667F0 XB1.2.1 0x822BF168 PC1.2 0x00566760 PC1.1 0x00559B30 PC1.0 0x0055A180 XB1.0 ?.
void TESPackage::InitItem()
{
    if (GetInitialized())
        return;
    if (GetPackageLocation())
        this->pPackLoc->InitItem(this);
    if (GetPackageTarget())
        this->pPackTarg->InitItem(this);
    TESCondition* list = &packConditions;
    if (list)
        list->InitItem(this);
    SetInitialized(1);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005660A0 XB1.2.1 ? PC1.2 0x00566010 PC1.1 0x00559B70 PC1.0 0x0055A1C0 XB1.0 ?.
bool TESPackage::GetIsCreated()
{
    if (PackData.iPackFlags & 0x800)
        return true;
    return false;
}

// Whether package flag 0x8000 is set.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005660E0 XB1.2.1 ? PC1.2 0x00566050 PC1.1 0x00559C00 PC1.0 0x0055A250 XB1.0 ?.
bool TESPackage::IsNeverToRun()
{
    return (PackData.iPackFlags & 0x8000) ? true : false;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00567D20 XB1.2.1 0x822C1938 PC1.2 0x00567C90 PC1.1 0x0055B020 PC1.0 0x0055B670 XB1.0 ?.
UInt16 TESPackage::GetSaveSize()
{
    UInt16 isize = 0;
    if (pSaveLoadGame->UseSaveGameBlocks())
        isize = 6;
    isize += 9;
    if (pPackLoc)
        isize += this->pPackLoc->GetSaveSize();
    if (pPackTarg)
        isize += this->pPackTarg->GetSaveSize();
    isize += 4;
    LOG_SAVE_SIZE(isize, 0xE9D, "..\\TES Shared\\Package.cpp");
    return isize;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00567E00 XB1.2.1 0x822C1A40 PC1.2 0x00567D70 PC1.1 0x0055B0E0 PC1.0 0x0055B730 XB1.0 ?.
void TESPackage::SaveGame()
{
    SAVE_BLOCK_BEGIN_LOG();
    pSaveLoadGame->SaveGameData(&PackData.iPackFlags, 8);
    UInt8 clocationtarget = 0;
    if (pPackLoc)
        clocationtarget = 1;
    if (pPackTarg)
        clocationtarget |= 2;
    SaveGameData(&clocationtarget, 1);
    if (this->pPackLoc)
        pPackLoc->SaveGame();
    if (this->pPackTarg)
        pPackTarg->SaveGame();
    pSaveLoadGame->SaveGameData(&ePROCEDURE_TYPE, 4);
    SAVE_BLOCK_END(0xEBA, "..\\TES Shared\\Package.cpp");
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00567F70 XB1.2.1 0x822C1BD0 PC1.2 0x00567EE0 PC1.1 0x0055B260 PC1.0 0x0055B8B0 XB1.0 ?.
void TESPackage::LoadGame()
{
    LOAD_BLOCK_BEGIN(0xEC0, "..\\TES Shared\\Package.cpp");
    pSaveLoadGame->LoadGameData(&PackData.iPackFlags, 8);
    UInt8 clocationtarget;
    LoadGameData(&clocationtarget, 1);
    if (clocationtarget & 1)
    {
        pPackLoc = new PackageLocation;
        this->pPackLoc->LoadGame();
    }
    if (clocationtarget & 2)
    {
        pPackTarg = new PackageTarget;
        this->pPackTarg->LoadGame();
    }
    pSaveLoadGame->LoadGameData(&ePROCEDURE_TYPE, 4);
    LOAD_BLOCK_END(0xED7, "..\\TES Shared\\Package.cpp");
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005660F0 XB1.2.1 0x822C1E00 PC1.2 0x00566060 PC1.1 0x0055B520 PC1.0 0x0055BB70 XB1.0 ?.
void TESPackage::InitLoadGame()
{
    if (pPackLoc)
        this->pPackLoc->InitLoadGame();
    if (pPackTarg)
        this->pPackTarg->InitLoadGame();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00566150 XB1.2.1 0x822C1EE8 PC1.2 0x005660C0 PC1.1 0x0055B580 PC1.0 0x0055BBD0 XB1.0 ?.
void TESPackage::Revert(UInt32 aiFlags)
{
    TESForm::Revert(aiFlags);
    if (aiFlags & CHANGE_PACKAGE_NEVER_RUN)
        PackData.iPackFlags &= ~0x8000;
    if (aiFlags & CHANGE_PACKAGE_WAITING)
        PackData.iPackFlags &= ~0x10000;
}

// GLOBAL PC1.2.1 0x00B372C8 XB1.2.1 0x82A72294 PC1.2 0x00B372C8 PC1.1 0x00AF6598 PC1.0 0x00ADD720 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIUpdateMovementRestrictionsDistance;

// Name src: OR PDB. Args & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x00565F80 XB1.2.1 ? PC1.2 0x00565EF0 PC1.1 0x005598F0 PC1.0 0x00559F40 XB1.0 ?.
void TESPackage::SetPackageSchedule(PackageSchedule* apPackSched)
{
    if (apPackSched)
    {
        packSched.Copy(apPackSched);
        return;
    }
    PackageSchedule temp;
    packSched.Copy(&temp);
}

// Name src: OR PDB. Args & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x00566010 XB1.2.1 ? PC1.2 0x00565F80 PC1.1 0x00559970 PC1.0 0x00559FC0 XB1.0 ?.
void TESPackage::SetPackageConditions(TESCondition* apPackCond)
{
    if (apPackCond)
    {
        packConditions.Copy(apPackCond);
        return;
    }
    TESCondition temp;
    this->packConditions.Copy(&temp);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00565E00 XB1.2.1 0x822BE730 PC1.2 0x00565D70 PC1.1 0x00559790 PC1.0 0x00559DE0 XB1.0 ?.
void TESPackage::SetPackageLocation(PackageLocation* apPackLoc)
{
    PackageLocation* newLocation = apPackLoc;
    if (newLocation)
    {
        if (!pPackLoc)
            this->pPackLoc = new PackageLocation;
        pPackLoc->Copy(newLocation, false);
    }
    else
    {
        delete pPackLoc;
        pPackLoc = 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00565EC0 XB1.2.1 0x822BE7E8 PC1.2 0x00565E30 PC1.1 0x00559840 PC1.0 0x00559E90 XB1.0 ?.
void TESPackage::SetPackageTarget(PackageTarget* apPackTarg)
{
    PackageTarget* newTarget = apPackTarg;
    if (newTarget)
    {
        if (!GetPackageTarget())
            this->pPackTarg = new PackageTarget;
        pPackTarg->Copy(newTarget);
    }
    else
    {
        delete pPackTarg;
        pPackTarg = 0;
    }
}

// GLOBAL PC1.2.1 0x00B36F70 XB1.2.1 0x82A71F3C PC1.2 0x00B36F70 PC1.1 0x00AF6038 PC1.0 0x00ADD1C0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fCombatBetweenAdvanceTimer;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BF150 XB1.2.1 ? PC1.2 0x00565D00 PC1.1 0x00559720 PC1.0 0x00559D70 XB1.0 ?.
bool TESPackage::GetLockDoorsAtStart()
{
    return (((UInt8)PackData.iPackFlags >> 3) & 1) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00565DA0 XB1.2.1 ? PC1.2 0x00565D10 PC1.1 0x00559730 PC1.0 0x00559D80 XB1.0 ?.
bool TESPackage::GetUnlockDoorsAtStart()
{
    return (((UInt8)PackData.iPackFlags >> 6) & 1) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00565DB0 XB1.2.1 ? PC1.2 0x00565D20 PC1.1 0x00559740 PC1.0 0x00559D90 XB1.0 ?.
bool TESPackage::GetLockDoorsAtEnd()
{
    bool result = ((UInt8)PackData.iPackFlags >> 4) & 1;
    return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00565DC0 XB1.2.1 ? PC1.2 0x00565D30 PC1.1 0x00559750 PC1.0 0x00559DA0 XB1.0 ?.
bool TESPackage::GetUnlockDoorsAtEnd()
{
    return (UInt8)PackData.iPackFlags >> 7;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00565DD0 XB1.2.1 ? PC1.2 0x00565D40 PC1.1 0x00559760 PC1.0 0x00559DB0 XB1.0 ?.
bool TESPackage::GetLockDoorsAtLocation()
{
    return (((UInt8)PackData.iPackFlags >> 5) & 1) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00565DE0 XB1.2.1 ? PC1.2 0x00565D50 PC1.1 0x00559770 PC1.0 0x00559DC0 XB1.0 ?.
bool TESPackage::GetUnlockDoorsAtLocation()
{
    return ((PackData.iPackFlags >> 8) & 1) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00565DF0 XB1.2.1 ? PC1.2 0x00565D60 PC1.1 0x00559780 PC1.0 0x00559DD0 XB1.0 ?.
bool TESPackage::GetOncePerDay()
{
    bool result = (PackData.iPackFlags >> 10) & 1;
    return result;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005661E0 XB1.2.1 0x822BE568 PC1.2 0x00566150 PC1.1 0x0055BA40 PC1.0 0x0055C090 XB1.0 ?.
void TESPackage::SetPackType(PTYPE aeType)
{
    SInt32 newType = aeType;
    if (newType == (SInt8)PackData.cPackType)
        return;
    if (newType >= 3)
    {
        if (newType > 6)
        {
            if (newType == 7)
                SetPackageLocation(0);
        }
        else
            SetPackageTarget(0);
    }
    switch (newType)
    {
    case 2:
        {
            PackageTarget* t = pPackTarg;
            if (!t)
                this->pPackTarg = new PackageTarget();
        }
        if (!GetPackageLocation())
            this->pPackLoc = new PackageLocation();
        break;
    case 0: case 1: case 7: case 8: case 9:
        if (!GetPackageTarget())
            pPackTarg = new PackageTarget();
        break;
    case 5: case 6:
        if (!GetPackageLocation())
            pPackLoc = new PackageLocation();
        break;
    }
    PackData.cPackType = newType;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00566830 XB1.2.1 ? PC1.2 0x005667A0 PC1.1 0x00559B80 PC1.0 0x0055A1D0 XB1.0 ?.
void TESPackage::SetIsCreated(bool abVal)
{
    if (!pDataHandler->IsFormIDCreated(GetFormID()))
        return;
    if (abVal)
        PackData.iPackFlags |= 0x800;
    else
        PackData.iPackFlags &= ~0x800;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005660B0 XB1.2.1 ? PC1.2 0x00566020 PC1.1 0x00559BC0 PC1.0 0x0055A210 XB1.0 ?.
bool TESPackage::IsScriptPackage()
{
    return ((PackData.iPackFlags >> 14) & 1) ? true : false;
}

// Sets or clears package flag 0x4000.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005660C0 XB1.2.1 ? PC1.2 0x00566030 PC1.1 0x00559BD0 PC1.0 0x0055A220 XB1.0 ?.
void TESPackage::SetScriptPackage(bool abVal)
{
    if (abVal)
        PackData.iPackFlags |= 0x4000;
    else
        PackData.iPackFlags &= ~0x4000;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00566870 XB1.2.1 0x822BF268 PC1.2 0x005667E0 PC1.1 0x00559C10 PC1.0 0x0055A260 XB1.0 ?.
void TESPackage::SetNeverRun(TESObjectREFR* pref, bool abVal)
{
    if (GetPackageTarget() && (TESForm*)GetPackageTarget()->GetTargReference() == pref)
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
        // 1.0/1.1 read iFormID in each arm after the flag store (no id local).
        if (abVal)
        {
            PackData.iPackFlags |= 0x8000;
            if (!pDataHandler->IsFormIDCreated(GetFormID()))
                AddChange(CHANGE_PACKAGE_NEVER_RUN);
        }
        else
        {
            PackData.iPackFlags &= ~0x8000;
            if (!pDataHandler->IsFormIDCreated(GetFormID()))
                RemoveChange(CHANGE_PACKAGE_NEVER_RUN);
        }
#else
        UInt32 uiFormID = GetFormID();
        if (abVal)
        {
            PackData.iPackFlags |= 0x8000;
            if (!pDataHandler->IsFormIDCreated(uiFormID))
                AddChange(CHANGE_PACKAGE_NEVER_RUN);
        }
        else
        {
            PackData.iPackFlags &= ~0x8000;
            if (!pDataHandler->IsFormIDCreated(uiFormID))
                RemoveChange(CHANGE_PACKAGE_NEVER_RUN);
        }
#endif
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005668E0 XB1.2.1 0x822BF2D8 PC1.2 0x00566850 PC1.1 0x00559C90 PC1.0 0x0055A2E0 XB1.0 ?.
void TESPackage::SetWaiting(bool abVal)
{
    if (abVal)
    {
        PackData.iPackFlags |= 0x10000;
        if (!pDataHandler->IsFormIDCreated(GetFormID()))
            AddChange(CHANGE_PACKAGE_WAITING);
    }
    else
    {
        PackData.iPackFlags &= 0xFFFEFFFF;
        if (!pDataHandler->IsFormIDCreated(GetFormID()))
            RemoveChange(CHANGE_PACKAGE_WAITING);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00566940 XB1.2.1 0x822BF350 PC1.2 0x005668B0 PC1.1 0x00559D00 PC1.0 0x0055A350 XB1.0 ?.
TESWorldSpace* TESPackage::GetLocationWorld(Actor* apActor)
{
    TESWorldSpace* pretworld = 0;
    PackageLocation* ploc = pPackLoc;
    if (ploc && ploc->GetLocType() != PLT_CURRLOC)
    {
        switch (ploc->GetLocType())
        {
        case PLT_CELL:
            if (ploc->GetLocCell())
            {
                pretworld = ploc->GetLocCell()->GetWorldSpace();
            }
            break;
        case PLT_REFERENCE:
            if (ploc->GetLocReference())
            {
                pretworld = ploc->GetLocReference()->GetWorldSpace();
            }
            break;
        case PLT_EDITORLOC:
            if (apActor)
            {
                pretworld = ((Actor*)apActor)->GetEditorLocationWorld();
            }
            break;
        case PLT_OBJECT:
        case PLT_TYPE:
        {
            if (apActor && ((Actor*)apActor)->GetCurrentAIProcess() && ((Actor*)apActor)->GetCurrentAIProcess()->GetPackageThatIsRunning() == this)
            {
                TESObjectREFR* pref = ((Actor*)apActor)->GetCurrentAIProcess()->GetGenericLocation();
                if (pref)
                    pretworld = pref->GetWorldSpace();
                else
                    pretworld = apActor->GetWorldSpace();
            }
            break;
        }
            break;
        }
    }
    else if (apActor)
        pretworld = apActor->GetPackageStartLocationWorld();
    return pretworld;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00566A40 XB1.2.1 0x822BF4F8 PC1.2 0x005669B0 PC1.1 0x00559E00 PC1.0 0x0055A450 XB1.0 ?.
TESObjectCELL* TESPackage::GetLocationCell(Actor* apActor)
{
    TESObjectCELL* pRetCell = 0;
    PackageLocation* pLoc = pPackLoc;
    if (pLoc && pLoc->GetLocType() != PLT_CURRLOC)
    {
        switch (pLoc->GetLocType())
        {
        case PLT_CELL:
            pRetCell = pLoc->GetLocCell();
            break;
        case PLT_REFERENCE:
            if (pLoc->GetLocReference())
            {
                pRetCell = pLoc->GetLocReference()->GetParentCell();
            }
            break;
        case PLT_EDITORLOC:
            if (apActor)
            {
                pRetCell = ((Actor*)apActor)->GetEditorLocationInteriorCell();
            }
            break;
        case PLT_OBJECT:
        case PLT_TYPE:
        {
            if (apActor && ((Actor*)apActor)->GetCurrentAIProcess() && ((Actor*)apActor)->GetCurrentAIProcess()->GetPackageThatIsRunning() == this)
            {
                TESObjectREFR* pref = ((Actor*)apActor)->GetCurrentAIProcess()->GetGenericLocation();
                if (pref)
                    pRetCell = pref->GetParentCell();
                else
                    pRetCell = apActor->GetParentCell();
            }
            break;
        }
        }
    }
    else if (apActor)
        pRetCell = apActor->GetPackageStartLocationInteriorCell();
    return pRetCell;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00566B30 XB1.2.1 0x822BF698 PC1.2 0x00566AA0 PC1.1 0x00559EF0 PC1.0 0x0055A540 XB1.0 ?.
const NiPoint3 TESPackage::GetLocationCoord(Actor* apActor)
{
    NiPoint3 locPt = NiPoint3::ZERO;
    PackageLocation* pLoc = pPackLoc;
    if (!pLoc || pLoc->GetLocType() == PLT_CURRLOC)
    {
        if (apActor)
            locPt = apActor->GetPackageStartLocationCoord();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        return locPt;
#endif
    }
#if OBLIVION_VERSION < OBLIVION_1_2_0214  // 1.0/1.1 share the one return
    else
#endif
    switch (pLoc->GetLocType())
    {
    case PLT_CELL:
    {
        TESObjectCELL* pcell = pLoc->GetLocCell();
        if (!pcell)
            break;
        TESObjectREFR* pMarker = pcell->GetFirstRefr();
        if (pMarker)
        {
            locPt = pMarker->GetLocationOnReference();
            break;
        }
        if (pcell->GetInterior())
            break;
        locPt.x = (float)(pLoc->GetLocCell()->GetDataX() << 12);
        locPt.y = (float)(pLoc->GetLocCell()->GetDataY() << 12);
        locPt.z = 0.0f;
        break;
    }
    case PLT_REFERENCE:
    {
        TESObjectREFR* pref = pLoc->GetLocReference();
        if (!pref)
            break;
        if (pLoc->GetLocReference()->IsHorse())
        {
            TESObjectREFR* pObj = pLoc->GetLocReference();
            if (pObj)
            {
                Creature* phorse = (Creature*)pObj;
                locPt = phorse->GetEntryPoint();
                break;
            }
        }
        pref = pLoc->GetLocReference();
        locPt = pref->GetLocationOnReference();
        break;
    }
    case PLT_EDITORLOC:
        if (apActor)
            locPt = apActor->GetStartingLocation();
        break;
    case PLT_OBJECT:
    case PLT_TYPE:
    {
        if (apActor && apActor->GetCurrentAIProcess() && apActor->GetCurrentAIProcess()->GetPackageThatIsRunning() == this)
        {
            TESObjectREFR* pTarget = apActor->GetCurrentAIProcess()->GetGenericLocation();
            if (pTarget)
                locPt = pTarget->GetLocationOnReference();
            else
                locPt = apActor->GetLocationOnReference();
        }
        break;
    }
    }
    return locPt;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00566D00 XB1.2.1 0x822BF978 PC1.2 0x00566C70 PC1.1 0x0055A0B0 PC1.0 0x0055A700 XB1.0 ?.
TESObjectREFR* TESPackage::GetLocationReference(Actor* apActor)
{
    PackageLocation* pLoc = pPackLoc;
    TESObjectREFR* pResult = 0;
    if (!pLoc || pLoc->GetLocType() == PLT_CURRLOC)
    {
        if (apActor)
            pResult = apActor;
        return pResult;
    }
    switch (pLoc->GetLocType())
    {
    case PLT_REFERENCE:
        if (pLoc->GetLocReference())
            pResult = pLoc->GetLocReference();
        break;
    case PLT_OBJECT:
    case PLT_TYPE:
    {
        if (apActor && apActor->GetCurrentAIProcess() && apActor->GetCurrentAIProcess()->GetPackageThatIsRunning() == this)
        {
            TESObjectREFR* pTarget = apActor->GetCurrentAIProcess()->GetGenericLocation();
            if (pTarget)
                pResult = pTarget;
            else
                pResult = apActor;
        }
        break;
    }
    case PLT_EDITORLOC:
        if (apActor)
            pResult = apActor;
        break;
    }
    return pResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00566DB0 XB1.2.1 0x822BFA70 PC1.2 0x00566D20 PC1.1 0x0055A160 PC1.0 0x0055A7B0 XB1.0 ?.
UInt32 TESPackage::GetLocationRadius()
{
    PackageLocation* pLoc = pPackLoc;
    if (pLoc)
        return pLoc->GetRadius();
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00567280 XB1.2.1 ? PC1.2 0x005671F0 PC1.1 0x0055A5E0 PC1.0 0x0055AC30 XB1.0 ?.
bool TESPackage::HasActorCompletedPackage(Actor* apActor)
{
    bool bResult = false;
    if (apActor)
    {
        BaseProcess* pProcess = apActor->GetCurrentAIProcess();
        if (pProcess)
            bResult = pProcess->GetCurrentActionComplete();
    }
    return bResult;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00567770 XB1.2.1 0x822C1130 PC1.2 0x005676E0 PC1.1 0x0055AAB0 PC1.0 0x0055B100 XB1.0 ?.
bool TESPackage::IsInterruptPackage()
{
    bool bflag = false;
    switch ((SInt8)PackData.cPackType)
    {
    case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20:
    case 22: case 23: case 24: case 27: case 28: case 30: case 32:
        bflag = true;
        break;
    }
    return bflag;
}

// Folded with other empty list constructors.
// FUNCTION PC1.2.1 F0x00434920 XB1.2.1 ? PC1.2 F0x00568E90 PC1.1 F0x0055C6E0 PC1.0 F0x0055CD30 XB1.0 ?.
PackageList::PackageList()
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00567B80 XB1.2.1 ? PC1.2 0x00567AF0 PC1.1 0x0055AE80 PC1.0 0x0055B4D0 XB1.0 ?.
SInt32 TESPackage::ComparePackageSchedule(PackageSchedule* apSchedule)
{
    PackageSchedule* pSchedule = &packSched;
    if ((pSchedule->GetStartMonth() == PSM_NONE && apSchedule->GetStartMonth() == PSM_NONE) || pSchedule->GetStartMonth() == apSchedule->GetStartMonth())
    {
        if ((pSchedule->GetStartDate() == 0 && apSchedule->GetStartDate() == -1) || pSchedule->GetStartDate() == apSchedule->GetStartDate())
        {
            if ((pSchedule->GetStartDayOfWeek() == PSD_NONE && apSchedule->GetStartDayOfWeek() == PSD_NONE) || pSchedule->GetStartDayOfWeek() == apSchedule->GetStartDayOfWeek())
            {
                if ((pSchedule->GetStartTime() == -1 && apSchedule->GetStartTime() == -1) || pSchedule->GetStartTime() == apSchedule->GetStartTime())
                {
                    return 0;
                }
                else
                {
                    if (pSchedule->GetStartTime() == -1 || (apSchedule->GetStartTime() != -1 && pSchedule->GetStartTime() >= apSchedule->GetStartTime()))
                        return 1;
                    else
                        return -1;
                }
            }
            else
            {
                if (pSchedule->GetStartDayOfWeek() == PSD_NONE || (apSchedule->GetStartDayOfWeek() != PSD_NONE && pSchedule->GetStartDayOfWeek() >= apSchedule->GetStartDayOfWeek()))
                    return 1;
                else
                    return -1;
            }
        }
        else
        {
            if (pSchedule->GetStartDate() == -1 || (apSchedule->GetStartDate() != -1 && pSchedule->GetStartDate() >= apSchedule->GetStartDate()))
                return 1;
            else
                return -1;
        }
    }
    else
    {
        if (pSchedule->GetStartMonth() == PSM_NONE || (apSchedule->GetStartMonth() != PSM_NONE && pSchedule->GetStartMonth() >= apSchedule->GetStartMonth()))
            return 1;
        else
            return -1;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00567C00 XB1.2.1 0x822C1700 PC1.2 0x00567B70 PC1.1 0x0055AF00 PC1.0 0x0055B550 XB1.0 ?.
bool TESPackage::IsitDayofTheWeek(bool bTestPreviousDay)
{
    char cday = (SInt8)appCalendar.GetDayOfTheWeek();
    if (bTestPreviousDay)
    {
        cday = cday - 1;
        if (cday < 0)
            cday = 6;
    }
    bool abflag = false;
    switch (packSched.GetStartDayOfWeek())
    {
    case PSD_SUNDAY:
        if (cday == 0)
            abflag = true;
        break;
    case PSD_MONDAY:
        if (cday == 1)
            abflag = true;
        break;
    case PSD_TUESDAY:
        if (cday == 2)
            abflag = true;
        break;
    case PSD_WEDNESDAY:
        if (cday == 3)
            abflag = true;
        break;
    case PSD_THURSDAY:
        if (cday == 4)
            abflag = true;
        break;
    case PSD_FRIDAY:
        if (cday == 5)
            abflag = true;
        break;
    case PSD_SATURDAY:
        if (cday == 6)
            abflag = true;
        break;
    case PSD_WEEKDAY:
        abflag = true;
        if (cday == 0 || cday == 6)
            abflag = false;
        break;
    case PSD_WEEKEND:
        if (cday == 0 || cday == 6)
            abflag = true;
        break;
    case PSD_MWF:
        if (cday == 1 || cday == 3 || cday == 5)
            abflag = true;
        break;
    case PSD_TT:
        if (cday == 2 || cday == 4)
            abflag = true;
        break;
    }
    return abflag;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00567CA0 XB1.2.1 0x822C1870 PC1.2 0x00567C10 PC1.1 0x0055AFA0 PC1.0 0x0055B5F0 XB1.0 ?.
bool TESPackage::IsTargetAnActor()
{
    bool bflag = false;
    PackageTarget* pTarget = pPackTarg;
    if (!pTarget)
        return false;
    switch (pTarget->GetTargType())
    {
    case PTT_REFERENCE:
        if (pTarget->GetTargReference() && pTarget->GetTargReference()->IsActor())
            bflag = true;
        break;
    case PTT_OBJECT:
        {
            UInt8 etype = pTarget->GetTargObject()->GetFormType();
            if (etype == 0x23 || etype == 0x24)
                bflag = true;
            break;
        }
    case PTT_TYPE:
        {
            SInt32 objectType = pTarget->GetTargObjectType();
            if (objectType >= 0xF && objectType <= 0x10)
                bflag = true;
            break;
        }
    }
    return bflag;
}

// GLOBAL PC1.2.1 0x00B36A80 XB1.2.1 0x82A71A4C PC1.2 0x00B36A80 PC1.1 0x00AF5E68 PC1.0 0x00ADCCD8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iNumberActorsAllowedToFollowPlayer;
// GLOBAL PC1.2.1 0x00B394E8 XB1.2.1 ? PC1.2 0x00B394E8 PC1.1 0x00AF8440 PC1.0 0x00ADF2C8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNoMoreFollowers;
// Reference found by the package target search.
// GLOBAL PC1.2.1 0x00B3A3C4 XB1.2.1 ? PC1.2 0x00B3A3C4 PC1.1 0x00AFA018 PC1.0 0x00AE0E9C XB1.0 ?. Name src: OR PDB
TESObjectREFR* pTempTarget;
// Picks the package target of an actor and makes it the current target.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00568BB0 XB1.2.1 0x822C0CD0 PC1.2 0x00568B20 PC1.1 0x0055C2C0 PC1.0 0x0055C910 XB1.0 ?.
void TESPackage::SetEscortTargetForPackage(Actor* apActor)
{
    if (!pPackTarg)
        return;
    TESObjectREFR* pTarget = 0;
    switch (this->pPackTarg->GetTargType())
    {
    case PTT_REFERENCE:
        pTarget = pPackTarg->GetTargReference();
        if (!pTarget)
            break;
        if (pTarget->GetDelete())
        {
            ExtraDataList* pExtra = pTarget->GetExtra();
            if (pExtra)
                pTarget = pExtra->GetReferencePointer();
        }
        break;
    case PTT_OBJECT:
    {
        TESForm* ptargetObject = 0;
        if (pPackTarg->GetTargObject() && pPackTarg->GetTargObject()->IsBoundObject())
            ptargetObject = pPackTarg->GetTargObject();
        if (pPlayer && ptargetObject == pPlayer->GetObjectReference())
        {
            pTarget = pPlayer;
            break;
        }
        pDataHandler->EnumReferencesCloseToPoint(apActor->GetParentCell(), apActor->GetLocationOnReference(), fTargetSearchRadius.uValue.f, apActor->GetLocationOnReference(), fTargetSearchRadius.uValue.f, TESPackage::EvaluateEscortReference, (intptr_t)ptargetObject);
        pTarget = pTempTarget;
        pTempTarget = 0;
        break;
    }
    case PTT_TYPE:
    {
        pPackTarg->GetTargObjectType();
        pDataHandler->EnumReferencesCloseToPoint(apActor->GetParentCell(), apActor->GetLocationOnReference(), fTargetSearchRadius.uValue.f, apActor->GetLocationOnReference(), fTargetSearchRadius.uValue.f, TESPackage::EvaluateEscortReference, (intptr_t)pTarget);
        pTarget = pTempTarget;
        pTempTarget = 0;
        break;
    }
    }
    if (pTarget && pTarget->IsActor() && !GetIsCreated())
    {
        SInt8 etype = PackData.cPackType;
        if (etype == 1 || etype == 7)
        {
            pPlayer->GetExtra()->GetFollowerExtra();
            if (pTarget == pPlayer && apActor->GetCurrentAIProcess()->GetCommandingActor() != pPlayer
                && !pPlayer->IsPlayerFollower(apActor)
                && pPlayer->GetNumberOfFollowers() > iNumberActorsAllowedToFollowPlayer.uValue.i)
            {
                apActor->GetCurrentAIProcess()->AddToProcedureIndexRunning(apActor, -1);
                Interface::ShowText(sNoMoreFollowers.uValue.str, 0, 1, -1.0f);
                apActor->SetCurrentTarget(pTarget);
                return;
            }
            pTarget->GetExtra()->AddFollower(apActor);
        }
        else if (etype == 2)
        {
            apActor->GetExtra()->AddFollower((Actor*)pTarget);
            apActor->SetCurrentTarget(pTarget);
            return;
        }
    }
    apActor->SetCurrentTarget(pTarget);
}

// Search callback matching a package target.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00567730 XB1.2.1 0x822C10B8 PC1.2 0x005676A0 PC1.1 0x0055AA70 PC1.0 0x0055B0C0 XB1.0 ?.
bool TESPackage::EvaluateEscortReference(TESObjectREFR* apRef, intptr_t aiEnumData)
{
    if (aiEnumData && apRef->GetObjectReference() == (TESForm*)aiEnumData && !apRef->GetDelete())
    {
        pTempTarget = apRef;
        return true;
    }
    return false;
}

// GLOBAL PC1.2.1 0x00B36B28 XB1.2.1 0x82A71AF4 PC1.2 0x00B36B28 PC1.1 0x00AF5A7C PC1.0 0x00ADD0B0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iAIDistanceRadiusMinLocation;

// Distance at which the package location or target counts as reached.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005677B0 XB1.2.1 0x822C11C0 PC1.2 0x00567720 PC1.1 0x0055AAF0 PC1.0 0x0055B140 XB1.0 ?.
float TESPackage::GetRadiusofPackage(Actor* apActor, SInt32 aType)
{
    Actor* pActor = (Actor*)apActor;
    SInt32 iRadius = 0;
    switch (aType)
    {
    case 1:
    {
        iRadius = GetLocationRadius();
        if (iRadius)
            break;
        if (this->pPackLoc)
        {
            TESObjectREFR* pRef = pPackLoc->GetLocReference();
            if (pRef)
            {
                if (pRef == pActor->GetHorse())
                    { iRadius = 10; break; }
                if (pRef->IsFurniture())
                    { iRadius = 10; break; }
                if (pRef->IsActor())
                {
                    if (pRef->GetSitSleepState() == SIT_SLEEP_IS_SLEEPING)
                        { iRadius = 90; break; }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                    iRadius = (SInt32)((SInt32)TESModel::GetModelBoundSize(pRef->GetObjectReference()) + 20.0f);
#else
                    iRadius = (SInt32)((SInt32)TESModel::GetModelBoundSize(pRef->GetObjectReference()) + 20.0);
#endif
                }
                else
                {
                    if (pRef->GetObjectReference() == pXMarkerHeading || pRef->GetObjectReference() == pXMarker)
                        { iRadius = 20; break; }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                    iRadius = (SInt32)((SInt32)TESModel::GetModelBoundSize(pRef->GetObjectReference()) + 20.0f);
#else
                    iRadius = (SInt32)((SInt32)TESModel::GetModelBoundSize(pRef->GetObjectReference()) + 20.0);
#endif
                }
                if (iRadius < 0)
                    iRadius = 0;
            }
            else if (pPackLoc->GetLocType() == PLT_EDITORLOC)
                { iRadius = 10; break; }
        }
        if (!iRadius)
            iRadius = iAIDistanceRadiusMinLocation.uValue.i;
        break;
    }
    case 2:
    {
        TESObjectREFR* ptargref = pActor->GetCurrentTarget();
        if (!ptargref)
            { iRadius = iAIDistanceRadiusMinLocation.uValue.i; break; }
        ((float*)&ptargref->GetLocationOnReference());
        if (ptargref->IsFurniture())
            { iRadius = 10; break; }
        if (ptargref->GetObjectReference() == pXMarkerHeading || ptargref->GetObjectReference() == pXMarker)
            { iRadius = 20; break; }
        if (pPackTarg && pPackTarg->GetTargReference())
        {
            iRadius = this->pPackTarg->GetTargValue();
            if (iRadius)
                break;
        }
        if (ptargref->IsActor())
            { iRadius = iAIDistanceRadiusMinLocation.uValue.i; break; }
        iRadius = (SInt32)TESModel::GetModelBoundSize(ptargref->GetObjectReference());
        UInt32 eType = ptargref->GetObjectReference()->GetFormType();
        if (eType != 0x12 && eType != 0x17 && eType != 0x1C)
        {
            iRadius = (SInt32)(pActor->GetReach() + iRadius);
            float factz = pActor->GetEyeLevel();
            float fitemz = ptargref->GetLocationOnReference().z;
            if (factz > fitemz)
            {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                if (factz - fitemz < pActor->GetBoundMax().z * 0.5f)
                    iRadius = (SInt32)(pActor->GetBoundMax().z * 0.5f + iRadius);
#else
                if (factz - fitemz < pActor->GetBoundMax().z * 0.5)
                    iRadius = (SInt32)(pActor->GetBoundMax().z * 0.5 + iRadius);
#endif
            }
        }
        if (iRadius)
            break;
        { iRadius = iAIDistanceRadiusMinLocation.uValue.i; break; }
    }
    case 3:
    {
        iRadius = GetLocationRadius();
        if (!iRadius && this->pPackLoc)
        {
            TESObjectREFR* pRef = pPackLoc->GetLocReference();
            if (pRef)
            {
                if (pRef->IsFurniture())
                    { iRadius = 10; break; }
                iRadius = (SInt32)TESModel::GetModelBoundSize(pRef->GetObjectReference());
            }
        }
        if (!iRadius || iRadius < 0)
            iRadius = iAIDistanceRadiusMinLocation.uValue.i;
        break;
    }
    default:
        break;
    }
    return (float)iRadius;
}

// GLOBAL PC1.2.1 0x00B3A470 XB1.2.1 ? PC1.2 0x00B3A470 PC1.1 0x00AFA290 PC1.0 0x00AE1008 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPathPointZDistanceAllowance;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00566DC0 XB1.2.1 0x822BFAA8 PC1.2 0x00566D30 PC1.1 0x0055A170 PC1.0 0x0055A7C0 XB1.0 ?.
bool TESPackage::IsActorAtLocation(Actor* apActor, bool bignoredistance, float afOtherRadius)
{
    if (!apActor)
        return false;
    if (GetPackageLocation() && GetPackageLocation()->GetLocType() == PLT_EDITORLOC && !apActor->HasEditorLocation())
        return true;
    TESWorldSpace* pWorld = GetLocationWorld(apActor);
    TESObjectCELL* plocintcell = GetLocationCell(apActor);
    if (plocintcell && !plocintcell->GetInterior())
        plocintcell = 0;
    TESWorldSpace* pactorworld = apActor->GetWorldSpace();
    TESObjectCELL* pactorintcell = apActor->GetParentCell();
    if (pactorintcell && !pactorintcell->GetInterior())
        pactorintcell = 0;
    bool bsamespace = false;
    if (pactorintcell || plocintcell)
    {
        if (pactorintcell == plocintcell)
        {
            bsamespace = true;
            if (pPackLoc && pPackLoc->GetLocType() == PLT_CELL)
                return true;
        }
    }
    else if (pactorworld == pWorld)
        bsamespace = true;
    if (!bsamespace)
        return false;
    SInt32 iRadius = GetLocationRadius();
    if (bignoredistance)
        iRadius = 0;
    else if (afOtherRadius != -1.0f)
        iRadius = (SInt32)afOtherRadius;
    bool bFixed = false;
    NiPoint3 loccoord = TESPackage::GetLocationCoord(apActor);
    TESObjectREFR* pRef = 0;
    if (GetPackageLocation())
        pRef = GetPackageLocation()->GetLocReference();
    if (!iRadius)
    {
        if (GetPackageLocation())
        {
            if (pRef)
            {
                if (pRef == apActor->GetHorse() && apActor->GetCurrentAIProcess())
                {
                    Creature* phorse = apActor->GetHorse();
                    NiPoint3 entryPoint = phorse->GetEntryPoint();
                    if (!apActor->GetCurrentAIProcess()->GetProcessLevel())
                        loccoord = entryPoint;
                    iRadius = 10;
                    bFixed = true;
                }
                else if (pRef->IsFurniture() && apActor->GetCurrentAIProcess() && apActor->GetCurrentAIProcess()->GetFurnitureMarker())
                {
                    if (!apActor->GetCurrentAIProcess()->GetProcessLevel())
                        loccoord = *(NiPoint3*)apActor->GetCurrentAIProcess()->GetFurnitureMarker();
                    iRadius = 20;
                    bFixed = true;
                }
                else if (pRef->GetObjectReference() == pXMarkerHeading || pRef->GetObjectReference() == pXMarker)
                {
                    iRadius = 20;
                    bFixed = true;
                }
                else if (pRef->IsActor())
                {
                    if (pRef->GetSitSleepState() == SIT_SLEEP_IS_SLEEPING)
                    {
                        iRadius = 90;
                        bFixed = true;
                    }
                    else
                    {
                        iRadius = (SInt32)((SInt32)TESModel::GetModelBoundSize(pRef->GetObjectReference()) + 20.0f);
                    }
                }
                else
                {
                    float ffudge = 20.0f;
                    ENUM_FORM_ID eType = (ENUM_FORM_ID)pRef->GetObjectReference()->GetFormType();
                    if (eType == ACTI_ID || eType == CONT_ID || eType == STAT_ID)
                        ffudge = 0.0f;
                    iRadius = (SInt32)((SInt32)TESModel::GetModelBoundSize(pRef->GetObjectReference()) + ffudge);
                    if (iRadius < 0)
                        iRadius = 0;
                }
            }
            else
            {
                if (pPackLoc->GetLocType() == PLT_EDITORLOC)
                {
                    bFixed = true;
                    iRadius = 10;
                }
            }
        }
        if (!iRadius)
            iRadius = iAIDistanceRadiusMinLocation.uValue.i;
    }
    bool bResult = false;
    if (PackData.cPackType == 5 && pactorintcell)
    {
        if (fabs(apActor->GetLocationOnReference().z - TESPackage::GetLocationCoord(apActor).z) > 100.0f)
            return false;
    }
    bool bCombat = false;
    if (apActor->IsInCombat(true) && apActor->GetCombatController())
        bCombat = apActor->GetCombatController()->IsTargetMovingAway();
    if (PathHigh::IsActorAtPoint(apActor, loccoord, (float)iRadius, !bFixed) && !bCombat)
        bResult = true;
    else if (pRef && pRef->IsFurniture() && apActor->GetCurrentAIProcess() && apActor->GetCurrentAIProcess()->GetFurnitureMarker())
    {
        NiPoint3 dist = loccoord - apActor->GetLocationOnReference();
        if ((dist.Length() < 100.0f && apActor->GetSitSleepState() == SIT_SLEEP_IS_SITTING) ||
            apActor->GetSitSleepState() == SIT_SLEEP_IS_SLEEPING)
            bResult = true;
    }
    return bResult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005687D0 XB1.2.1 0x822C0150 PC1.2 0x00568740 PC1.1 0x0055BF00 PC1.0 0x0055C550 XB1.0 ?.
bool TESPackage::IsActorAtRefTarget(Actor* apActor)
{
    if (!apActor || !apActor->GetCurrentTarget())
        return false;
    bool bexactpos = false;
    TESObjectREFR* ptargref = apActor->GetCurrentTarget();
    NiPoint3 targloc = ptargref->GetLocationOnReference();
    if (ptargref->GetTeleport())
        targloc = ptargref->GetLinkedDoorTeleportPosition();
    TESWorldSpace* ptargworld = ptargref->GetWorldSpace();
    TESObjectCELL* ptargintcell = ptargref->GetParentCell();
    if (ptargintcell && !ptargintcell->GetInterior())
        ptargintcell = 0;
    TESWorldSpace* pactorworld = apActor->GetWorldSpace();
    TESObjectCELL* pactorintcell = apActor->GetParentCell();
    if (pactorintcell && !pactorintcell->GetInterior())
        pactorintcell = 0;
    bool bsamespace = false;
    if (pactorintcell || ptargintcell)
    {
        if (pactorintcell == ptargintcell)
            bsamespace = true;
    }
    else if (pactorworld == ptargworld)
        bsamespace = true;
    if (!bsamespace)
        return false;
    SInt32 iRadius = (SInt32)TESPackage::GetRadiusofPackage(apActor, 2);
    bool bResult = false;
    NiPoint3 kDelta = targloc - apActor->GetLocationOnReference();
    if (ptargref->IsFurniture() && apActor->GetCurrentAIProcess() && apActor->GetCurrentAIProcess()->GetFurnitureMarker())
    {
        if (!apActor->GetCurrentAIProcess()->GetProcessLevel())
            targloc = *(NiPoint3*)apActor->GetCurrentAIProcess()->GetFurnitureMarker();
        iRadius = 10;
        bexactpos = true;
    }
    else if (ptargref->IsActor())
    {
        if (ptargref->GetSitSleepState() == SIT_SLEEP_IS_SLEEPING)
        {
            iRadius = 90;
            bexactpos = true;
        }
        else if (apActor->GetSitSleepState() == SIT_SLEEP_IS_SITTING)
        {
            iRadius = 200;
            bexactpos = true;
        }
        else if ((float)iRadius <= 0.0f)
            iRadius = (SInt32)((SInt32)TESModel::GetModelBoundSize(ptargref->GetObjectReference()) + 20.0f);
    }
    else if (ptargref->GetObjectReference() == pXMarkerHeading || ptargref->GetObjectReference() == pXMarker)
    {
        iRadius = 20;
        bexactpos = true;
    }
    float fZ = fabs(kDelta.z);
    if (fZ < fPathPointZDistanceAllowance.uValue.f)
        kDelta.z = 0.0f;
    bool bCombat = false;
    if (apActor->IsInCombat(true) && apActor->GetCombatController())
        bCombat = apActor->GetCombatController()->IsTargetMovingAway();
    if (PathHigh::IsActorAtPoint(apActor, targloc, (float)iRadius, !bexactpos) && !bCombat)
        bResult = true;
    else if (ptargref->IsFurniture() && apActor->GetCurrentAIProcess() && apActor->GetCurrentAIProcess()->GetFurnitureMarker())
    {
        NiPoint3 dist2 = targloc - apActor->GetLocationOnReference();
        if ((dist2.Length() < 100.0f && apActor->GetSitSleepState() == SIT_SLEEP_IS_SITTING) ||
            apActor->GetSitSleepState() == SIT_SLEEP_IS_SLEEPING)
            bResult = true;
    }
    if (Interface::GetTargetREFR() == apActor)
    {
        char message[300];
        sprintf(message, "radius %.02f distance %.02f", iRadius, kDelta.Length());
        OutputDebugStringA(message);
    }
    return bResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005672A0 XB1.2.1 0x822C0690 PC1.2 0x00567210 PC1.1 0x0055A600 PC1.0 0x0055AC50 XB1.0 ?.
void TESPackage::CalculateProcedureType()
{
    switch ((SInt8)PackData.cPackType)
    {
    case 5: ePROCEDURE_TYPE = PACKAGE_PROCEDURE_EXPLORE_WANDER; break;
    case 6: ePROCEDURE_TYPE = PACKAGE_PROCEDURE_EXPLORE_TRAVEL; break;
    case 0:
        if (!pPackTarg)
        {
            if (GetLocationRadius())
                ePROCEDURE_TYPE = PACKAGE_PROCEDURE_EXPLORE_WANDER;
            else
                ePROCEDURE_TYPE = PACKAGE_PROCEDURE_EXPLORE_TRAVEL;
            break;
        }
        if (!this->pPackTarg->GetTargReference() && !this->pPackTarg->GetTargObject() && !this->pPackTarg->GetTargObjectType())
            break;
        {
            bool bflag = false;
            PACK_TARG_TYPE etype = pPackTarg->GetTargType();
            switch (etype)
            {
            case 0:
                switch (pPackTarg->GetTargReference()->GetObjectReference()->GetFormType())
                {
                case ACTI_ID: case CONT_ID: case DOOR_ID: case STAT_ID: case TREE_ID: case FLOR_ID: case FURN_ID: case CREA_ID:
                    bflag = true;
                    break;
                case NPC__ID:
                    ePROCEDURE_TYPE = PACKAGE_PROCEDURE_EXPLORE_NPC;
                    return;
                }
                break;
            case 1:
                switch (pPackTarg->GetTargObject()->GetFormType())
                {
                case ACTI_ID: case DOOR_ID: case STAT_ID: case TREE_ID: case FLOR_ID: case FURN_ID: case CREA_ID:
                    ePROCEDURE_TYPE = PACKAGE_PROCEDURE_EXPLORE_AQUIRE_GENERIC;
                    return;
                case NPC__ID:
                    ePROCEDURE_TYPE = PACKAGE_PROCEDURE_EXPLORE_NPC;
                    return;
                default:
                    ePROCEDURE_TYPE = PACKAGE_PROCEDURE_EXPLORE_AQUIRE_GENERIC;
                    return;
                }
                break;
            case 2:
                switch (pPackTarg->GetTargObjectType())
                {
                case POTYPE_ACTI: case POTYPE_DOOR: case POTYPE_FLOR: case POTYPE_FURN: case POTYPE_CREA:
                    bflag = true;
                    break;
                case POTYPE_NPC:
                    ePROCEDURE_TYPE = PACKAGE_PROCEDURE_EXPLORE_NPC;
                    return;
                default:
                    ePROCEDURE_TYPE = PACKAGE_PROCEDURE_EXPLORE_AQUIRE_GENERIC;
                    return;
                }
                break;
            }
            if (bflag)
                ePROCEDURE_TYPE = PACKAGE_PROCEDURE_EXPLORE_ACTIVATE;
            else
                ePROCEDURE_TYPE = PACKAGE_PROCEDURE_EXPLORE_AQUIRE;
        }
        break;
    case 3: ePROCEDURE_TYPE = PACKAGE_PROCEDURE_EAT; break;
    case 4: ePROCEDURE_TYPE = PACKAGE_PROCEDURE_SLEEP; break;
    case 1:
        if (pPackTarg && (pPackTarg->GetTargReference() || pPackTarg->GetTargObject() || pPackTarg->GetTargObjectType()))
            ePROCEDURE_TYPE = PACKAGE_PROCEDURE_FOLLOW_WITHOUT_ESCORT;
        else
            ePROCEDURE_TYPE = PACKAGE_PROCEDURE_NONE;
        break;
    case 2:
        if (!pPackTarg || (!pPackTarg->GetTargReference() && !pPackTarg->GetTargObject() && !pPackTarg->GetTargObjectType()))
        {
            ePROCEDURE_TYPE = PACKAGE_PROCEDURE_NONE;
            break;
        }
        {
            bool bActor = false;
            switch (pPackTarg->GetTargType())
            {
            case PTT_REFERENCE:
                bActor = pPackTarg->GetTargReference()->GetObjectReference()->GetFormType() == NPC__ID
                    || pPackTarg->GetTargReference()->GetObjectReference()->GetFormType() == CREA_ID;
                break;
            case PTT_OBJECT:
                bActor = pPackTarg->GetTargObject()->GetFormType() == NPC__ID || pPackTarg->GetTargObject()->GetFormType() == CREA_ID;
                break;
            case PTT_TYPE:
                bActor = pPackTarg->GetTargObjectType() == POTYPE_NPC || pPackTarg->GetTargObjectType() == POTYPE_CREA;
                break;
            }
            if (bActor)
                ePROCEDURE_TYPE = PACKAGE_PROCEDURE_ESCORT_ACTOR;
            else
                ePROCEDURE_TYPE = PACKAGE_PROCEDURE_ESCORT_OBJECT;
        }
        break;
    case 0xC: ePROCEDURE_TYPE = PACKAGE_PROCEDURE_COMBAT; break;
    case 0x12: ePROCEDURE_TYPE = PACKAGE_PROCEDURE_DIALOGUE; break;
    case 0xE: ePROCEDURE_TYPE = PACKAGE_PROCEDURE_ACTIVATE; break;
    case 0xF: ePROCEDURE_TYPE = PACKAGE_PROCEDURE_ALARM; break;
    case 0x11: ePROCEDURE_TYPE = PACKAGE_PROCEDURE_TRESPASS; break;
    case 0x15: ePROCEDURE_TYPE = PACKAGE_PROCEDURE_GET_UP; break;
    case 0x18: ePROCEDURE_TYPE = PACKAGE_PROCEDURE_DO_NOTHING; break;
    case 0x17: ePROCEDURE_TYPE = PACKAGE_PROCEDURE_DISMOUNT_HORSE; break;
    case 0x16: ePROCEDURE_TYPE = PACKAGE_PROCEDURE_MOUNT_HORSE; break;
    case 0x19: ePROCEDURE_TYPE = PACKAGE_PROCEDURE_CAST_TARGET_SPELL; break;
    case 0x1A: ePROCEDURE_TYPE = PACKAGE_PROCEDURE_CAST_TOUCH_SPELL; break;
    case 7: ePROCEDURE_TYPE = PACKAGE_PROCEDURE_ACCOMPANY; break;
    case 8: ePROCEDURE_TYPE = PACKAGE_PROCEDURE_USEITEMAT; break;
    case 9: ePROCEDURE_TYPE = PACKAGE_PROCEDURE_AMBUSH; break;
    case 0x1C: ePROCEDURE_TYPE = PACKAGE_PROCEDURE_SURFACE; break;
    case 0xA: ePROCEDURE_TYPE = PACKAGE_PROCEDURE_FLEE_NON_COMBAT; break;
    case 0xB: ePROCEDURE_TYPE = PACKAGE_PROCEDURE_CASTING; break;
    case 0x13: ePROCEDURE_TYPE = PACKAGE_PROCEDURE_OBSERVE_COMBAT; break;
    case 0x1D: ePROCEDURE_TYPE = PACKAGE_PROCEDURE_SEARCH; break;
    case 0x1E: ePROCEDURE_TYPE = PACKAGE_PROCEDURE_CLEAR_MOUNT_POSITION; break;
    case 0x1F: ePROCEDURE_TYPE = PACKAGE_PROCEDURE_SUMMON_CREATURE_DEFEND; break;
    case 0x20: ePROCEDURE_TYPE = PACKAGE_PROCEDURE_MOVEMENT_BLOCKED; break;
    default: ePROCEDURE_TYPE = PACKAGE_PROCEDURE_NONE; break;
    }
    if (ePROCEDURE_TYPE == PACKAGE_PROCEDURE_NONE)
    {
        char message[MAX_PATH];
        sprintf(message, "Package '%s' is not a valid package because it is missing necessary Target Or Location Info.", GetFormEditorID());
        Warning(message);
    }
}

// Whether an item passes a menu category filter. Only the alchemy and effect-based filters are recovered.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00568370 XB1.2.1 0x822C21E8 PC1.2 0x005682E0 PC1.1 0x0055B6F0 PC1.0 0x0055BD40 XB1.0 ?.
bool TESPackage::FormMatchesPackageObjectType(TESForm* apForm, PACKAGE_OBJECT_TYPE aeType)
{
    bool bretval = false;
    if (apForm && aeType)
    {
        switch (apForm->GetFormType())
        {
        case ACTI_ID: if (aeType == POTYPE_ACTI) bretval = true; break;
        case APPA_ID: if (aeType == POTYPE_APPA) bretval = true; break;
        case BOOK_ID: if (aeType == POTYPE_BOOK) bretval = true; break;
        case CONT_ID: if (aeType == POTYPE_CONT) bretval = true; break;
        case DOOR_ID: if (aeType == POTYPE_DOOR) bretval = true; break;
        case LIGH_ID: if (aeType == POTYPE_LIGH) bretval = true; break;
        case MISC_ID: if (aeType == POTYPE_MISC) bretval = true; break;
        case FLOR_ID: if (aeType == POTYPE_FLOR) bretval = true; break;
        case FURN_ID: if (aeType == POTYPE_FURN) bretval = true; break;
        case NPC__ID: if (aeType == POTYPE_NPC) bretval = true; break;
        case CREA_ID: if (aeType == POTYPE_CREA) bretval = true; break;
        case SLGM_ID: if (aeType == POTYPE_SLGM) bretval = true; break;
        case KEYM_ID: if (aeType == POTYPE_KEYM) bretval = true; break;
        case ALCH_ID:
            if (aeType == POTYPE_ALCH || (aeType == POTYPE_FOOD && ((AlchemyItem*)apForm)->IsFood()))
                bretval = true;
            break;
        case INGR_ID:
            if (aeType == POTYPE_INGR || (aeType == POTYPE_FOOD && ((IngredientItem*)apForm)->IsFood()))
                bretval = true;
            break;
        case CLOT_ID:
            if (aeType == POTYPE_CLOT || aeType == POTYPE_WEAR)
                bretval = true;
            break;
        case ARMO_ID:
            switch (aeType)
            {
            case POTYPE_ARMO:
            case POTYPE_COMBATWEAR:
            case POTYPE_WEAR:
                bretval = true;
                break;
            }
            break;
        case WEAP_ID:
            switch (aeType)
            {
            case 0xD:
            case 0x15:
            case 0x16:
                bretval = true;
                break;
            case 0x18:
            case 0x19:
                switch ((SInt8)((TESObjectWEAP*)apForm)->GetWeaponType())
                {
                case WEAPON_BLADE_ONE_HAND: case WEAPON_BLADE_TWO_HAND: case WEAPON_BLUNT_ONE_HAND: case WEAPON_BLUNT_TWO_HAND:
                    if (aeType == POTYPE_WEAP_MELEE) bretval = true;
                    break;
                case WEAPON_STAFF: case WEAPON_MARKSMAN_BOW:
                    if (aeType == POTYPE_WEAP_RANGED) bretval = true;
                    break;
                }
                break;
            }
            break;
        case AMMO_ID:
            switch (aeType)
            {
            case POTYPE_AMMO:
            case POTYPE_COMBATWEAR:
            case POTYPE_WEAR:
                bretval = true;
                break;
            }
            break;
        case SPEL_ID:
            switch (aeType)
            {
            case 0x1A:
                bretval = true;
                break;
            case 0x1B:
            case 0x1C:
            case 0x1D:
                switch (aeType)
                {
                case POTYPE_SPELL_RANGED:
                    if (((MagicItemForm*)apForm)->HasTargetEffect())
                        bretval = true;
                    break;
                case POTYPE_SPELL_TOUCH:
                    if (((MagicItemForm*)apForm)->HasTouchEffect())
                        bretval = true;
                    break;
                case POTYPE_SPELL_SELF:
                    if (((MagicItemForm*)apForm)->HasSelfEffect())
                        bretval = true;
                    break;
                }
                break;
            case 0x1E:
            case 0x1F:
            case 0x20:
            case 0x21:
            case 0x22:
            case 0x23:
                switch (((MagicItemForm*)apForm)->GetAssociatedSkill())
                {
                case ActorValue::ALTERATION: if (aeType == POTYPE_SPELL_ALTERATION) bretval = true; break;
                case ActorValue::CONJURATION: if (aeType == POTYPE_SPELL_CONJURATION) bretval = true; break;
                case ActorValue::DESTRUCTION: if (aeType == POTYPE_SPELL_DESTRUCTION) bretval = true; break;
                case ActorValue::ILLUSION: if (aeType == POTYPE_SPELL_ILLUSION) bretval = true; break;
                case ActorValue::MYSTICISM: if (aeType == POTYPE_SPELL_MYSTICISM) bretval = true; break;
                case ActorValue::RESTORATION: if (aeType == POTYPE_SPELL_RESTORATION) bretval = true; break;
                }
                break;
            }
            break;
        }
    }
    return bretval;
}
