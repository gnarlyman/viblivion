// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Audio/TESGameSoundHandle.cpp).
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
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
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
#include "Oblivion/AI/LowProcess.h"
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
#include "Oblivion/Interface/Menus/HUDInfoMenu.h"
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/InventoryMenu.h"
#include "Oblivion/Interface/Menus/MagicMenu.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/StatsMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/DetectLifeEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Magic/ValueModifierEffect.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatExtraData.h"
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
#include "TESShared/Magic/MagicItemForm.h"
#include "TESShared/Magic/MagicItemObject.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/RegionSystem/TESRegionDataMap.h"
#include "TESShared/RegionSystem/TESRegionDataSound.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/RegionSystem/TESRegionPointList.h"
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
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQualityForm.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESQuestStage.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESSigilStone.h"
#include "TESShared/TESSkill.h"
#include "TESShared/TESSoulGem.h"
#include "TESShared/TESSound.h"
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
#include "xmmintrin.h"

// GLOBAL PC1.2.1 0x00B3C214 XB1.2.1 0x82AF16C0 PC1.2 0x00B3C214 PC1.1 0x00B00384 PC1.0 0x00AE67D4 XB1.0 ?. Name src: OR PDB
AudioManager* TESGameSoundHandle::m_pAudioManager;

#ifdef VIBLIVION
static SettingT<INISettingCollection> s_bSilentVoiceFallback("bSilentVoiceFallback:Audio", true);
static SettingT<INISettingCollection> s_fSilentVoiceMinSeconds("fSilentVoiceMinSeconds:Audio", 3.0f);
static SettingT<INISettingCollection> s_fSilentVoiceMaxSeconds("fSilentVoiceMaxSeconds:Audio", 8.0f);
static SettingT<INISettingCollection> s_fSilentVoiceSecondsPerChar("fSilentVoiceSecondsPerChar:Audio", 0.065f);

namespace
{
    enum { kSilentVoiceBaseID = -1000, kSilentVoiceSlotCount = 32 };

    struct SilentVoiceSlot
    {
        SInt32 id;
        DWORD startTick;
        UInt32 durationMs;
        UInt32 elapsedBeforePauseMs;
        bool active;
        bool paused;
    };

    static SRWLOCK s_silentVoiceLock = SRWLOCK_INIT;
    static SilentVoiceSlot s_silentVoiceSlots[kSilentVoiceSlotCount];
    static SInt32 s_nextSilentVoiceID = kSilentVoiceBaseID;
    static UInt32 s_nextSilentVoiceCursor = 0;

    static bool IsSilentVoiceID(SInt32 aiID)
    {
        return aiID <= kSilentVoiceBaseID;
    }

    static SilentVoiceSlot* FindSilentSlot(SInt32 aiID)
    {
        for (UInt32 i = 0; i < kSilentVoiceSlotCount; ++i)
        {
            if (s_silentVoiceSlots[i].id == aiID)
                return &s_silentVoiceSlots[i];
        }
        return 0;
    }

    static UInt32 GetSlotElapsedMs(const SilentVoiceSlot& slot, DWORD nowTick)
    {
        if (slot.paused)
            return slot.elapsedBeforePauseMs;
        return slot.elapsedBeforePauseMs + (UInt32)(DWORD)(nowTick - slot.startTick);
    }

    static SInt32 AllocSilentVoiceSlot(UInt32 auiDurationMs)
    {
        AcquireSRWLockExclusive(&s_silentVoiceLock);
        if (s_nextSilentVoiceID > kSilentVoiceBaseID || s_nextSilentVoiceID < -2000000000)
            s_nextSilentVoiceID = kSilentVoiceBaseID;
        SInt32 id = s_nextSilentVoiceID--;
        DWORD nowTick = GetTickCount();
        UInt32 chosen = s_nextSilentVoiceCursor % kSilentVoiceSlotCount;
        for (UInt32 i = 0; i < kSilentVoiceSlotCount; ++i)
        {
            UInt32 idx = (s_nextSilentVoiceCursor + i) % kSilentVoiceSlotCount;
            if (!s_silentVoiceSlots[idx].active || GetSlotElapsedMs(s_silentVoiceSlots[idx], nowTick) >= s_silentVoiceSlots[idx].durationMs)
            {
                chosen = idx;
                break;
            }
        }
        s_nextSilentVoiceCursor = (chosen + 1) % kSilentVoiceSlotCount;
        SilentVoiceSlot& slot = s_silentVoiceSlots[chosen];
        slot.id = id;
        slot.startTick = nowTick;
        slot.durationMs = auiDurationMs ? auiDurationMs : 1;
        slot.elapsedBeforePauseMs = 0;
        slot.active = true;
        slot.paused = false;
        ReleaseSRWLockExclusive(&s_silentVoiceLock);
        return id;
    }

    static bool QuerySilentVoicePlaying(SInt32 aiID)
    {
        AcquireSRWLockExclusive(&s_silentVoiceLock);
        SilentVoiceSlot* slot = FindSilentSlot(aiID);
        bool playing = false;
        if (slot && slot->active)
        {
            DWORD nowTick = GetTickCount();
            if (GetSlotElapsedMs(*slot, nowTick) < slot->durationMs)
                playing = true;
            else
                slot->active = false;
        }
        ReleaseSRWLockExclusive(&s_silentVoiceLock);
        return playing;
    }

    static UInt32 QuerySilentVoiceDuration(SInt32 aiID)
    {
        AcquireSRWLockShared(&s_silentVoiceLock);
        SilentVoiceSlot* slot = FindSilentSlot(aiID);
        UInt32 dur = slot ? slot->durationMs : 0;
        ReleaseSRWLockShared(&s_silentVoiceLock);
        return dur;
    }

    static void StopSilentVoice(SInt32 aiID)
    {
        AcquireSRWLockExclusive(&s_silentVoiceLock);
        SilentVoiceSlot* slot = FindSilentSlot(aiID);
        if (slot)
            slot->active = false;
        ReleaseSRWLockExclusive(&s_silentVoiceLock);
    }

    static void PauseSilentVoice(SInt32 aiID)
    {
        AcquireSRWLockExclusive(&s_silentVoiceLock);
        SilentVoiceSlot* slot = FindSilentSlot(aiID);
        if (slot && slot->active && !slot->paused)
        {
            slot->elapsedBeforePauseMs = GetSlotElapsedMs(*slot, GetTickCount());
            slot->paused = true;
        }
        ReleaseSRWLockExclusive(&s_silentVoiceLock);
    }

    static void ResumeSilentVoice(SInt32 aiID)
    {
        AcquireSRWLockExclusive(&s_silentVoiceLock);
        SilentVoiceSlot* slot = FindSilentSlot(aiID);
        if (slot && slot->active && slot->paused)
        {
            slot->startTick = GetTickCount();
            slot->paused = false;
        }
        ReleaseSRWLockExclusive(&s_silentVoiceLock);
    }
}

bool TESGameSoundHandle::IsSilentVoiceEnabled()
{
    return s_bSilentVoiceFallback.uValue.b;
}

float TESGameSoundHandle::ComputeSilentVoiceDuration(SInt32 aiTextLength)
{
    float minSec = s_fSilentVoiceMinSeconds.uValue.f;
    float maxSec = s_fSilentVoiceMaxSeconds.uValue.f;
    float perChar = s_fSilentVoiceSecondsPerChar.uValue.f;
    if (minSec < 0.5f)
        minSec = 0.5f;
    if (maxSec < minSec)
        maxSec = minSec;
    if (perChar < 0.0f)
        perChar = 0.0f;
    float len = aiTextLength > 0 ? (float)aiTextLength : 0.0f;
    float dur = 1.5f + len * perChar;
    if (dur < minSec)
        dur = minSec;
    if (dur > maxSec)
        dur = maxSec;
    return dur;
}

TESGameSoundHandle* TESGameSoundHandle::CreateSilentVoice(float afDurationSeconds)
{
    UInt32 durMs = afDurationSeconds > 0.0f ? (UInt32)(afDurationSeconds * 1000.0f + 0.5f) : 1000;
    return new TESGameSoundHandle(AllocSilentVoiceSlot(durMs));
}
#endif

#ifndef XENON
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006B7190 XB1.2.1 - PC1.2 0x006B6B70 PC1.1 0x0069DE90 PC1.0 0x0069DE90 XB1.0 -.
HRESULT TESGameSoundHandle::Play(bool abLoopPlayback)
{
#ifdef VIBLIVION
    if (IsSilentVoiceID(m_iSoundID))
    {
        ResumeSilentVoice(m_iSoundID);
        return 0;
    }
#endif
    if (TESGameSoundHandle::m_pAudioManager)
        return TESGameSoundHandle::m_pAudioManager->Play(m_iSoundID, abLoopPlayback);
    return 0x80004005;
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006B71C0 XB1.2.1 0x82472F18 PC1.2 0x006B6BA0 PC1.1 0x0069DEC0 PC1.0 0x0069DEC0 XB1.0 ?.
HRESULT TESGameSoundHandle::Play(SInt32 aiPlayFlags)
{
#ifdef VIBLIVION
    if (IsSilentVoiceID(m_iSoundID))
    {
        ResumeSilentVoice(m_iSoundID);
        return 0;
    }
#endif
    if (TESGameSoundHandle::m_pAudioManager)
        return TESGameSoundHandle::m_pAudioManager->Play(m_iSoundID, aiPlayFlags);
    return 0x80004005;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006B72E0 XB1.2.1 ? PC1.2 0x006B6CC0 PC1.1 0x0069DFE0 PC1.0 0x0069DFE0 XB1.0 ?.
float TESGameSoundHandle::GetVolume()
{
    float fVolume;
    if (TESGameSoundHandle::m_pAudioManager)
        fVolume = TESGameSoundHandle::m_pAudioManager->GetVolume(m_iSoundID);
    else
        fVolume = 0.0f;
    return fVolume;
}

#ifndef XENON
// FUNCTION PC1.2.1 0x006B73E0 XB1.2.1 - PC1.2 0x006B6DC0 PC1.1 0x0069DE60 PC1.0 0x0069DE60 XB1.0 -.
TESGameSoundHandle::~TESGameSoundHandle()
{
#ifdef VIBLIVION
    if (IsSilentVoiceID(m_iSoundID))
        StopSilentVoice(m_iSoundID);
#endif
    if (pDataHandler && !pDataHandler->GetClearingData() && Interface::IsSoundHandle(this))
    {
        Interface::HideText();
        Interface::SetSoundHandle(0);
    }
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006B71F0 XB1.2.1 0x82472F98 PC1.2 0x006B6BD0 PC1.1 0x0069DEF0 PC1.0 0x0069DEF0 XB1.0 ?.
HRESULT TESGameSoundHandle::PlayAfter(UInt32 aiDelay, SInt32 aiPlayFlags)
{
#ifdef VIBLIVION
    if (IsSilentVoiceID(m_iSoundID))
    {
        ResumeSilentVoice(m_iSoundID);
        return 0;
    }
#endif
    if (TESGameSoundHandle::m_pAudioManager)
        return TESGameSoundHandle::m_pAudioManager->PlayAfter(m_iSoundID, aiDelay, aiPlayFlags);
    return 0x80004005;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006B7220 XB1.2.1 0x82473018 PC1.2 0x006B6C00 PC1.1 0x0069DF20 PC1.0 0x0069DF20 XB1.0 ?.
HRESULT TESGameSoundHandle::Pause()
{
#ifdef VIBLIVION
    if (IsSilentVoiceID(m_iSoundID))
    {
        PauseSilentVoice(m_iSoundID);
        return 0;
    }
#endif
    if (TESGameSoundHandle::m_pAudioManager)
        return TESGameSoundHandle::m_pAudioManager->Pause(m_iSoundID);
    return 0x80004005;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006B7240 XB1.2.1 0x82473098 PC1.2 0x006B6C20 PC1.1 0x0069DF40 PC1.0 0x0069DF40 XB1.0 ?.
HRESULT TESGameSoundHandle::Stop()
{
#ifdef VIBLIVION
    if (IsSilentVoiceID(m_iSoundID))
    {
        StopSilentVoice(m_iSoundID);
        return 0;
    }
#endif
    if (TESGameSoundHandle::m_pAudioManager)
        return TESGameSoundHandle::m_pAudioManager->Stop(m_iSoundID);
    return 0x80004005;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x006B7180 XB1.2.1 ? PC1.2 0x006B6B60 PC1.1 0x0069DE50 PC1.0 0x0069DE50 XB1.0 ?.
TESGameSoundHandle::TESGameSoundHandle(SInt32 aiID)
{
    m_iSoundID = aiID;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006B7260 XB1.2.1 0x82473118 PC1.2 0x006B6C40 PC1.1 0x0069DF60 PC1.0 0x0069DF60 XB1.0 ?.
bool TESGameSoundHandle::IsPlaying()
{
#ifdef VIBLIVION
    if (IsSilentVoiceID(m_iSoundID))
        return QuerySilentVoicePlaying(m_iSoundID);
#endif
    if (TESGameSoundHandle::m_pAudioManager)
        return TESGameSoundHandle::m_pAudioManager->IsPlaying(m_iSoundID);
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006B72B0 XB1.2.1 0x824731A8 PC1.2 0x006B6C90 PC1.1 0x0069DFB0 PC1.0 0x0069DFB0 XB1.0 ?.
HRESULT TESGameSoundHandle::SetStaticAttenuation(UInt16 aiStaticAttenutation)
{
#ifdef VIBLIVION
    if (IsSilentVoiceID(m_iSoundID))
        return 0;
#endif
    if (TESGameSoundHandle::m_pAudioManager)
        return TESGameSoundHandle::m_pAudioManager->SetStaticAttenuation(m_iSoundID, aiStaticAttenutation);
    return 0x80004005;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006B7310 XB1.2.1 0x82473238 PC1.2 0x006B6CF0 PC1.1 0x0069E000 PC1.0 0x0069E000 XB1.0 ?.
HRESULT TESGameSoundHandle::SetFrequency(float afNewFrequency)
{
#ifdef VIBLIVION
    if (IsSilentVoiceID(m_iSoundID))
        return 0;
#endif
    if (TESGameSoundHandle::m_pAudioManager)
        return TESGameSoundHandle::m_pAudioManager->SetFrequency(m_iSoundID, afNewFrequency);
    return 0x80004005;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006B7340 XB1.2.1 0x824732D0 PC1.2 0x006B6D20 PC1.1 0x0069E030 PC1.0 0x0069E030 XB1.0 ?.
UInt32 TESGameSoundHandle::GetDuration()
{
#ifdef VIBLIVION
    if (IsSilentVoiceID(m_iSoundID))
        return QuerySilentVoiceDuration(m_iSoundID);
#endif
    if (TESGameSoundHandle::m_pAudioManager)
        return TESGameSoundHandle::m_pAudioManager->GetDuration(m_iSoundID);
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006B7360 XB1.2.1 0x82473348 PC1.2 0x006B6D40 PC1.1 0x0069E050 PC1.0 0x0069E050 XB1.0 ?.
HRESULT TESGameSoundHandle::SetPosition(float afX, float afY, float afZ)
{
#ifdef VIBLIVION
    if (IsSilentVoiceID(m_iSoundID))
        return 0;
#endif
    if (TESGameSoundHandle::m_pAudioManager)
        return TESGameSoundHandle::m_pAudioManager->SetSoundPosition(m_iSoundID, afX, afY, afZ);
    return 0x80004005;
}

#ifndef XENON
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006B73A0 XB1.2.1 - PC1.2 0x006B6D80 PC1.1 0x0069E080 PC1.0 0x0069E080 XB1.0 -.
bool TESGameSoundHandle::IsValid()
{
#ifdef VIBLIVION
    if (IsSilentVoiceID(m_iSoundID))
        return QuerySilentVoicePlaying(m_iSoundID);
#endif
    if (TESGameSoundHandle::m_pAudioManager)
        return TESGameSoundHandle::m_pAudioManager->IsValid(m_iSoundID);
    return false;
}
#endif

#ifndef XENON
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006B7280 XB1.2.1 - PC1.2 0x006B6C60 PC1.1 0x0069DF80 PC1.0 0x0069DF80 XB1.0 -.
HRESULT TESGameSoundHandle::SetVolume(float aiNewVolume)
{
#ifdef VIBLIVION
    if (IsSilentVoiceID(m_iSoundID))
        return 0;
#endif
    if (TESGameSoundHandle::m_pAudioManager)
        return TESGameSoundHandle::m_pAudioManager->SetVolumeF(m_iSoundID, aiNewVolume);
    return 0x80004005;
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006B73C0 XB1.2.1 ? PC1.2 0x006B6DA0 PC1.1 0x0069E0A0 PC1.0 0x0069E0A0 XB1.0 ?.
HRESULT TESGameSoundHandle::Release()
{
#ifdef VIBLIVION
    if (IsSilentVoiceID(m_iSoundID))
    {
        StopSilentVoice(m_iSoundID);
        return 0;
    }
#endif
    if (TESGameSoundHandle::m_pAudioManager)
        return TESGameSoundHandle::m_pAudioManager->DeleteTESGameSound(m_iSoundID);
    return 0x80004005;
}
