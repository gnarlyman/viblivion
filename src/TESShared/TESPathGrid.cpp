// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESPathGrid.cpp).
#include "OblivionVersion.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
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
#include "Oblivion/Pathfinding/PathHigh.h"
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
#include "TESShared/DistantLODLoader.h"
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
#include <time.h>
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>
#include "BSShared/BSAssert.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
#include <hkinternal/collide/mopp/code/hkMoppCode.h>
#include "SDK/zlib/zlib121/zlib.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/XGameSetting.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESLevSpell.h"
#include "TESShared/GlobalFunc.h"

// GLOBAL PC1.2.1 0x00B35F80 XB1.2.1 ? PC1.2 0x00B35F80 PC1.1 0x00AF37C0 PC1.0 0x00ADB540 XB1.0 ?. Name src: OR PDB
UInt32 TESPathGrid::iGridCount;

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 TESPathGrid::GetKeyForGridCoord(SInt32 aiX, SInt32 aiY)
{
    UInt32 uiKey = 0;
    if (aiX < 0x7FFF && aiX > -0x8000 && aiY < 0x7FFF && aiY > -0x8000)
        uiKey = (aiX << 16) | (UInt16)aiY;
    return uiKey;
}

// Defined in TESShared/GlobalFunc.cpp.
NiTriShape* MakeTriPoint(float afDrawSize, const NiColorA& aColor);
class TESPathGridPoint;

// Guards the path grid data.

// Root node of the path grid debug geometry.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline SInt32 TESPathGrid::FindIndex(TESPathGridPoint* apPoint)
{
    SInt32 iIndex = -1;
    if (pPointArray && apPoint)
    {
        for (SInt32 i = 0; i < sNumPoints; i++)
        {
            if (pPointArray->m_pBase[i] == apPoint)
            {
                iIndex = i;
                break;
            }
        }
    }
    return iIndex;
}

// Number of live path grids.

// Shared vertex color property of the path grid lines.

// FUNCTION PC1.2.1 0x004E6070 XB1.2.1 0x82225170 PC1.2 0x004E5EC0 PC1.1 0x004DD2F0 PC1.0 0x004DD510 XB1.0 ?.
TESPathGrid::TESPathGrid()
{
    SetFormType(PGRD_ID);
    InitializeData();
    TESPathGrid::iGridCount++;
}

// FUNCTION PC1.2.1 0x004E7820 XB1.2.1 0x822252E0 PC1.2 0x004E7670 PC1.1 0x004DD6F0 PC1.0 0x004DD910 XB1.0 ?.
TESPathGrid::~TESPathGrid()
{
    ClearGrid3D();
    ClearPointArray();
    ClearInterGridConnectionList();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    ClearLinkedPointMap();
#endif
    ClearGridPointMap();
    TESForm::ClearData();
    if (--TESPathGrid::iGridCount == 0)
    {
        TESPathGrid::spRootDrawNode = 0;
        TESPathGrid::spVCProperty = 0;
    }
}

#ifdef VIBLIVION
void TESPathGrid::Shutdown()
{
    TESPathGrid::spRootDrawNode = 0;
    TESPathGrid::spVCProperty = 0;
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004E4BD0 XB1.2.1 0x822253C8 PC1.2 0x004E4B20 PC1.1 0x004DAB80 PC1.0 0x004DAD30 XB1.0 ?.
void TESPathGrid::InitializeData()
{
    sp3Dnode = 0;
    pParentCell = 0;
    pPointArray = 0;
    sNumPoints = 0;
    TESForm::InitializeData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004E74B0 XB1.2.1 0x82225428 PC1.2 0x004E7300 PC1.1 0x004DD420 PC1.0 0x004DD640 XB1.0 ?.
void TESPathGrid::ClearData()
{
    ClearGrid3D();
    ClearPointArray();
    ClearInterGridConnectionList();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    ClearLinkedPointMap();
#endif
    ClearGridPointMap();
    TESForm::ClearData();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E4940 XB1.2.1 0x82225780 PC1.2 0x004E4940 PC1.1 0x004DAA60 PC1.0 0x004DAC10 XB1.0 ?.
TESForm* TESPathGrid::CreateDuplicateForm(bool abCreateEditorID, NiTPointerMap<TESForm*, TESForm*>* apCopyMap)
{
    return dynamic_cast<TESPathGrid*>(TESForm::CreateDuplicateForm(false, apCopyMap));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E7950 XB1.2.1 0x822257D8 PC1.2 0x004E77A0 PC1.1 0x004DD810 PC1.0 0x004DDA30 XB1.0 ?.
void TESPathGrid::Copy(TESForm* apCopy)
{
    TESPathGrid* pcopygrid = dynamic_cast<TESPathGrid*>(apCopy);
    if (!pcopygrid)
        return;
    bool loaded = pcopygrid->IsLoaded();
    if (!loaded)
        pcopygrid->LoadGrid();
    NiTArray<TESPathGridPoint*>* pcopyarray = pcopygrid->pPointArray;
    if (pcopyarray)
    {
        pcopyarray->Compact();
        sNumPoints = pcopygrid->GetPointCount();
        pPointArray = new NiTArray<TESPathGridPoint*>(0, 1);
        pPointArray->SetSize(pcopyarray->GetSize());
        UInt32 i;
        for (i = 0; i < pcopyarray->GetSize(); i++)
        {
            TESPathGridPoint* pcopypoint = pcopyarray->GetAt(i);
            if (pcopypoint)
            {
                TESPathGridPoint* ppoint = new TESPathGridPoint;
                ppoint->SetCoord(pcopypoint->GetCoord());
                pPointArray->SetAt(i, ppoint);
            }
        }
        for (i = 0; i < pcopyarray->GetSize(); i++)
        {
            TESPathGridPoint* pcopypoint = pcopyarray->GetAt(i);
            if (pcopypoint)
            {
                TESPathGridPoint* ppoint = pPointArray->GetAt(i);
                ppoint->GetConnections()->RemoveAll();
                for (BSSimpleList<TESPathGridPoint*>* pcopyconn = pcopypoint->GetConnections();
                    pcopyconn && !pcopyconn->IsEmpty(); pcopyconn = pcopyconn->m_pkNext)
                {
                    TESPathGridPoint* pconnpoint = pcopyconn->m_item;
                    SInt32 index = pcopygrid->FindIndex(pconnpoint);
                    if (index < 0)
                        continue;
                    TESPathGridPoint* linked = pPointArray->GetAt(index);
                    if (linked && linked != ppoint)
                    {
                        BSSimpleList<TESPathGridPoint*>* tail = ppoint->GetConnections();
                        BSSimpleList<TESPathGridPoint*>** next = &tail->m_pkNext;
                        if (*next)
                        {
                            do
                            {
                                tail = *next;
                                next = &tail->m_pkNext;
                            } while (*next);
                        }
                        if (tail->m_item)
                            tail->m_pkNext = new BSSimpleList<TESPathGridPoint*>(linked);
                        else
                            tail->m_item = linked;
                    }
                }
                pPointArray->SetAt(i, ppoint);
            }
        }
    }
    ClearInterGridConnectionList();
    BSSimpleList<INTERGRID_CONNECTION*>* piglist = &pcopygrid->InterGridConnections;
    for (; piglist && (!piglist->IsEmpty()); piglist = piglist->m_pkNext)
    {
        INTERGRID_CONNECTION* pcopycon = piglist->m_item;
        INTERGRID_CONNECTION* pcon = (INTERGRID_CONNECTION*)FormHeap_Allocate(sizeof(INTERGRID_CONNECTION));
        *pcon = *pcopycon;
        (&InterGridConnections)->AddTail(pcon);
    }
    if (!loaded)
        pcopygrid->UnLoadGrid();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004E61C0 XB1.2.1 0x82225BE0 PC1.2 0x004E6010 PC1.1 0x004DBF90 PC1.0 0x004DC1B0 XB1.0 ?.
void TESPathGrid::Save()
{
    if (!IsLoaded())
        return;
    pPointArray->Compact();
    if (!pPointArray->m_usSize)
        return;
    StartForm();
    GRID_DATA gdata;
    gdata.sNumPoints = pPointArray->m_usSize;
    AddChunk(DATA_ID, &gdata, 2);
    PT_DATA* pptdata = new PT_DATA[gdata.sNumPoints];
    UInt32 totalconnections = 0;
    SInt32 i;
    for (i = 0; i < gdata.sNumPoints; i++)
    {
        PT_DATA* record = &pptdata[i];
        TESPathGridPoint* ppoint = pPointArray->m_pBase[i];
        UInt32 iindex = (ppoint->GetConnections())->ItemsInList();
        totalconnections += (UInt8)iindex;
        record->iNumConnections = (UInt8)iindex;
        record->PointCoord = ppoint->GetCoord();
    }
    AddChunk(PGRP_ID, pptdata, gdata.sNumPoints * sizeof(PT_DATA));
    delete[] pptdata;

    if (totalconnections)
    {
        UInt16* pcondata = new UInt16[totalconnections];
        SInt32 ipointindex = 0;
        for (i = 0; i < gdata.sNumPoints; i++)
        {
            for (BSSimpleList<TESPathGridPoint*>* pconlist = pPointArray->m_pBase[i]->GetConnections();
                pconlist && (!pconlist->IsEmpty()); pconlist = pconlist->m_pkNext)
            {
                SInt32 index = FindIndex(pconlist->m_item);
                if (index < 0 || index > 0xFFFF)
                    index = 0xFFFF;
                pcondata[ipointindex++] = index;
            }
        }
        AddChunk(PGRC_ID, pcondata, totalconnections * 2);
        delete[] pcondata;
    }

    BSSimpleList<INTERGRID_CONNECTION*>* pgridconnectlist = &InterGridConnections;
    SInt32 edgeCount = pgridconnectlist ? pgridconnectlist->ItemsInList() : 0;
    if (edgeCount)
    {
        UInt32 isize = edgeCount * sizeof(INTERGRID_CONNECTION);
        INTERGRID_CONNECTION* data = (INTERGRID_CONNECTION*)g_formHeap.AllocateMemory(isize, 1);
        INTERGRID_CONNECTION* pgridconnect = data;
        for (SInt32 j = 0; j < edgeCount; j++)
        {
            if (pgridconnectlist)
                *pgridconnect = *pgridconnectlist->m_item;
            pgridconnectlist = pgridconnectlist->m_pkNext;
            pgridconnect++;
        }
        AddChunk(PGRI_ID, data, isize);
        g_formHeap.FreeIfNotNull(data);
    }

    NiTPointerMap<TESObjectREFR*, BSSimpleList<TESPathGridPoint*>*>* map = &LinkedPoints;
    NiTMapIterator iter = map->GetFirstPos();
    while (iter)
    {
        TESObjectREFR* pref;
        BSSimpleList<TESPathGridPoint*>* plist;
        map->GetNext(iter, pref, plist);
        if (!pref || !plist || (plist->IsEmpty()))
            continue;
        UInt32 isize = (plist->ItemsInList() + 1) * 4;
        SInt32* data = (SInt32*)g_formHeap.AllocateMemory(isize, 1);
        data[0] = pref->GetFormID();
        SInt32* out = data + 1;
        for (; plist && (!plist->IsEmpty()); plist = plist->m_pkNext)
        {
            *out = FindIndex(plist->m_item);
            out++;
        }
        AddChunk(PGRL_ID, data, isize);
        g_formHeap.FreeIfNotNull(data);
    }
    CloseForm();
    CompressSaveBuffer();
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004E74E0 XB1.2.1 0x82226198 PC1.2 0x004E7330 PC1.1 0x004DD450 PC1.0 0x004DD670 XB1.0 ?.
bool TESPathGrid::Load(TESFile* apFile)
{
    if ((UInt8)apFile->GetTESForm() != PGRD_ID)
        return false;
    UInt32 iid = GetFormID();
    LoadForm(apFile);
    if (iid && iid != this->GetFormID())
        Warning("Potentially duplicate PathGrid (%08x) encountered in file %s.", GetFormID(), apFile->GetFilename());
    bool bloaddata = false;
    if (apFile->GetActive() || TESObjectCELL::GetLoadingTempData())
        bloaddata = true;
    bool bsuccess = true;
    do
    {
        switch ((SInt32)apFile->GetTESChunk())
        {
        case 'DIDE':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0x200);
                SetFormEditorID(pMessage);
            }
            break;
        case 'ATAD':
            {
                UInt16 count;
                apFile->GetChunkData(&count, 2);
#ifdef XENON  // records are little-endian
                NiEndian::Swap16((char*)&count, 1);
#endif
                sNumPoints = count;
            }
            break;
        case 'PRGP':
        case 'RRGP':
        case 'IRGP':
        case 'LRGP':
            if (bloaddata)
                bsuccess = LoadPointsAndConnections(apFile);
            break;
        }
    } while (apFile->NextChunk());
    if (GetDelete())
        sNumPoints = 0;
    return bsuccess;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E4C20 XB1.2.1 0x82225478 PC1.2 0x004E4B70 PC1.1 0x004DA990 PC1.0 0x004DAB40 XB1.0 ?.
bool TESPathGrid::SavesBefore(TESForm* apForm)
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
            case 0x36:
                bretval = false;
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

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004E4970 XB1.2.1 ? PC1.2 0x004E49B0 PC1.1 0x004DAAD0 PC1.0 0x004DAC80 XB1.0 ?.
UInt16 TESPathGrid::GetPointCount()
{
    return sNumPoints;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004E6CA0 XB1.2.1 0x82226ED8 PC1.2 0x004E6AF0 PC1.1 0x004DCAC0 PC1.0 0x004DCCE0 XB1.0 ?.
void TESPathGrid::ClearPointArray()
{
    if (IsLoaded())
    {
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        TESPathGrid::PointArrayCrit.Lock();
#endif
        UnLinkInterGridConnections();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        ClearLinkedPointMap();
#endif
        SInt32 count = pPointArray->m_usSize;
        for (SInt32 i = 0; i < count; i++)
        {
            TESPathGridPoint* ppoint = pPointArray->GetAt(i);
            if (ppoint)
                delete ppoint;
            pPointArray->SetAt(i, 0);
        }
        if (IsLoaded())
            delete pPointArray;
        pPointArray = 0;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        TESPathGrid::PointArrayCrit.Unlock();
#endif
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004E4ED0 XB1.2.1 0x82227C90 PC1.2 0x004E4D20 PC1.1 0x004DAC80 PC1.0 0x004DAEC0 XB1.0 ?.
void TESPathGrid::ClearInterGridConnectionList()
{
    while (InterGridConnections.m_pkNext || InterGridConnections.m_item)
    {
        delete InterGridConnections.m_item;
        if (InterGridConnections.m_pkNext)
        {
            BSSimpleList<INTERGRID_CONNECTION*>* node = InterGridConnections.m_pkNext;
            InterGridConnections.m_pkNext = node->m_pkNext;
            InterGridConnections.m_item = node->m_item;
            delete node;
        }
        else
            InterGridConnections.m_item = 0;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004E5280 XB1.2.1 0x822273D0 PC1.2 0x004E50D0 PC1.1 0x004DB040 PC1.0 0x004DB280 XB1.0 ?.
void TESPathGrid::ClearGridPointMap()
{
    NiTPointerMap<UInt32, BSSimpleList<TESPathGridPoint*>*>* map = &GridPointMap;
    {
        UInt32 key;
        BSSimpleList<TESPathGridPoint*>* ppointlist;
        void* iter = map->GetFirstPos();
        while (iter)
        {
            ppointlist = 0;
            map->GetNext(iter, key, ppointlist);
            BSSimpleList<TESPathGridPoint*>* current = ppointlist;
            if (current)
            {
                while (current->m_pkNext)
                {
                    BSSimpleList<TESPathGridPoint*>* node = current->m_pkNext;
                    BSSimpleList<TESPathGridPoint*>* next = node->m_pkNext;
                    delete node;
                    current->m_pkNext = next;
                }
                current->m_item = 0;
                delete current;
            }
        }
    }
    map->RemoveAll();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004E5040 XB1.2.1 0x82227910 PC1.2 0x004E4E90 PC1.1 0x004DADF0 PC1.0 0x004DB030 XB1.0 ?.
void TESPathGrid::ClearLinkedPointMap()
{
    NiTPointerMap<TESObjectREFR*, BSSimpleList<TESPathGridPoint*>*>* map = &LinkedPoints;
    {
        TESObjectREFR* key;
        BSSimpleList<TESPathGridPoint*>* list;
        void* position = map->GetFirstPos();
        while (position)
        {
            list = 0;
            map->GetNext(position, key, list);
            BSSimpleList<TESPathGridPoint*>* current = list;
            if (current)
            {
                while (current->m_pkNext)
                {
                    BSSimpleList<TESPathGridPoint*>* node = current->m_pkNext;
                    BSSimpleList<TESPathGridPoint*>* next = node->m_pkNext;
                    delete node;
                    current->m_pkNext = next;
                }
                current->m_item = 0;
                delete current;
            }
        }
    }
    map->RemoveAll();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004E5400 XB1.2.1 0x822284A0 PC1.2 0x004E5250 PC1.1 0x004DB2D0 PC1.0 0x004DB510 XB1.0 ?.
void TESPathGrid::ClearGrid3D()
{
    if (!sp3Dnode)
        return;
    for (SInt32 i = 0; i < sNumPoints; i++)
    {
        TESPathGridPoint* ppoint = pPointArray->m_pBase[i];
        if (ppoint)
            ppoint->ClearPoint3D();
    }
    if (TESPathGrid::spRootDrawNode)
    {
        TESPathGrid::spRootDrawNode->DetachChild(sp3Dnode);
        TESPathGrid::spRootDrawNode->UpdateProperties();
        TESPathGrid::spRootDrawNode->UpdateEffects();
        TESPathGrid::spRootDrawNode->Update(0.0f, false);
    }
    sp3Dnode = 0;
}

// Detaches the debug geometry from the root draw node.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004E54D0 XB1.2.1 ? PC1.2 0x004E5320 PC1.1 0x004DB3A0 PC1.0 0x004DB5E0 XB1.0 ?.
void TESPathGrid::HideGrid()
{
    if (sp3Dnode && TESPathGrid::spRootDrawNode)
    {
        TESPathGrid::spRootDrawNode->DetachChild(sp3Dnode);
        TESPathGrid::spRootDrawNode->UpdateProperties();
        TESPathGrid::spRootDrawNode->UpdateEffects();
        TESPathGrid::spRootDrawNode->Update(0.0f, false);
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004E55A0 XB1.2.1 ? PC1.2 0x004E53F0 PC1.1 0x004DB460 PC1.0 0x004DB6A0 XB1.0 ?.
void TESPathGrid::ClearAStarNodeData()
{
    if (IsLoaded())
    {
        for (UInt32 i = 0; i < sNumPoints; i++)
        {
            TESPathGridPoint* ppoint = pPointArray->m_pBase[i];
            if (ppoint)
                ppoint->ClearAStarData();
        }
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004E5A40 XB1.2.1 0x82228BE0 PC1.2 0x004E5890 PC1.1 0x004DB8E0 PC1.0 0x004DBB20 XB1.0 ?.
UInt16 TESPathGrid::GetSaveSize()
{
    UInt16 isize = 0;
    if (pSaveLoadGame->UseSaveGameBlocks())
        isize = 6;
    isize += 2;
#if OBLIVION_VERSION >= OBLIVION_1_1_425
    // 1.0 walks the point array without the loaded check.
    if (IsLoaded())
#endif
    {
        for (UInt32 i = 0; i < pPointArray->m_usSize; i++)
        {
            TESPathGridPoint* ppoint = pPointArray->m_pBase[i];
            if (ppoint && ppoint->IsDisabled())
                isize += 2;
        }
    }
    LOG_SAVE_SIZE(isize, OBLIVION_SRC_LINE(0xD3E, 0xD2D, 0xD29), "..\\TES Shared\\TESPathGrid.cpp");
    return isize;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004E5B10 XB1.2.1 0x82228CE0 PC1.2 0x004E5960 PC1.1 0x004DB9B0 PC1.0 0x004DBBF0 XB1.0 ?.
void TESPathGrid::SaveGame()
{
    SAVE_BLOCK_BEGIN_LOG();
    UInt16 icount = 0;
    UInt16* pcount = (UInt16*)pSaveLoadGame->GetBufferPointer();
    pSaveLoadGame->SaveGameData(&icount, 2);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
#if OBLIVION_VERSION >= OBLIVION_1_1_425
    if (IsLoaded())
#endif
    for (UInt32 i = 0; i < pPointArray->m_usSize; i++)
    {
        TESPathGridPoint* ppoint = pPointArray->m_pBase[i];
        if (ppoint && ppoint->IsDisabled())
        {
            UInt16 iindex = i;
            pSaveLoadGame->SaveGameData(&iindex, 2);
            ++icount;
        }
    }
#else
    if (IsLoaded())
    {
        for (UInt32 i = 0; i < pPointArray->m_usSize; i++)
        {
            TESPathGridPoint* ppoint = pPointArray->m_pBase[i];
            if (ppoint && ppoint->IsDisabled())
            {
                UInt16 iindex = (UInt16)i;
                pSaveLoadGame->SaveGameData(&iindex, 2);
                ++icount;
            }
        }
    }
#endif
#ifdef XENON  // saves are little-endian
    *pcount = SwapSaveUInt16((UInt16)icount);
#else
    *pcount = (UInt16)icount;
#endif
    SAVE_BLOCK_END(OBLIVION_SRC_LINE(0xD5D, 0xD4C, 0xD44), "..\\TES Shared\\TESPathGrid.cpp");
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004E5CC0 XB1.2.1 0x82228E98 PC1.2 0x004E5B10 PC1.1 0x004DBB60 PC1.0 0x004DBD90 XB1.0 ?.
void TESPathGrid::LoadGame()
{
    LOAD_BLOCK_BEGIN_OUTER(OBLIVION_SRC_LINE(0xD63, 0xD52, 0xD4A), "..\\TES Shared\\TESPathGrid.cpp");
    UInt16 icount;
    pSaveLoadGame->LoadGameData(&icount, 2);
    for (UInt32 i = 0; i < icount; i++)
    {
        UInt16 iindex;
        pSaveLoadGame->LoadGameData(&iindex, 2);
        if (pPointArray && iindex < pPointArray->m_usSize)
        {
            TESPathGridPoint* ppoint = pPointArray->m_pBase[iindex];
            if (ppoint)
                ppoint->SetDisabled(1);
        }
    }
    LOAD_BLOCK_END(OBLIVION_SRC_LINE(0xD75, 0xD64, 0xD5C), "..\\TES Shared\\TESPathGrid.cpp");
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004E5F10 XB1.2.1 ? PC1.2 0x004E5D60 PC1.1 0x004DBDB0 PC1.0 0x004DBFE0 XB1.0 ?.
void TESPathGrid::Revert()
{
#if OBLIVION_VERSION >= OBLIVION_1_1_425
    if (IsLoaded()) // 1.1 addition
#endif
    {
        for (UInt32 i = 0; i < pPointArray->m_usSize; i++)
        {
            TESPathGridPoint* ppoint = pPointArray->m_pBase[i];
            if (ppoint)
                ppoint->SetDisabled(0);
        }
    }
}

// FUNCTION PC1.2.1 0x004E4B70 XB1.2.1 0x82229108 PC1.2 0x004E4AC0 PC1.1 0x004DBF10 PC1.0 0x004DC130 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, TESObjectREFR *, BSSimpleList<TESPathGridPoint * > * >;

// FUNCTION PC1.2.1 0x004E4BA0 XB1.2.1 0x82229090 PC1.2 0x004E4AF0 PC1.1 0x004DBF50 PC1.0 0x004DC170 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, unsigned int, BSSimpleList<TESPathGridPoint * > * >;

// FUNCTION PC1.2.1 0x004E5F50 XB1.2.1 0x82229298 PC1.2 0x004E5DA0 PC1.1 0x004DBE10 PC1.0 0x004DC030 XB1.0 ?.
template <>
NiTPointerMap<TESObjectREFR*, BSSimpleList<TESPathGridPoint*>*>::~NiTPointerMap()
{
    this->RemoveAll();
}

// FUNCTION PC1.2.1 0x004E6030 XB1.2.1 0x822291D0 PC1.2 0x004E5E80 PC1.1 0x004DD2B0 PC1.0 0x004DD4D0 XB1.0 ?.
template class NiTPointerMap<TESObjectREFR *, BSSimpleList<TESPathGridPoint * > * >;

// FUNCTION PC1.2.1 0x004E5FC0 XB1.2.1 0x82229230 PC1.2 0x004E5E10 PC1.1 0x004DBEA0 PC1.0 0x004DC0C0 XB1.0 ?.
template <>
NiTPointerMap<UInt32, BSSimpleList<TESPathGridPoint*>*>::~NiTPointerMap()
{
    this->RemoveAll();
}

// FUNCTION PC1.2.1 0x004E6050 XB1.2.1 0x82229170 PC1.2 0x004E5EA0 PC1.1 0x004DD2D0 PC1.0 0x004DD4F0 XB1.0 ?.
template class NiTPointerMap<unsigned int, BSSimpleList<TESPathGridPoint * > * >;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E5170 XB1.2.1 0x82227AC0 PC1.2 0x004E4FC0 PC1.1 0x004DAF40 PC1.0 0x004DB180 XB1.0 ?.
void TESPathGrid::EnableLinkedPoints(TESObjectREFR* apRef, bool abEnable)
{
    BSSimpleList<TESPathGridPoint*>* plist = 0;
    if (LinkedPoints.GetAt(apRef, plist))
    {
        bool bmodifiedPoint = false;
        for (BSSimpleList<TESPathGridPoint*>* pNode = plist; pNode && !pNode->IsEmpty(); pNode = pNode->m_pkNext)
        {
            pNode->m_item->SetDisabled(!abEnable);
            bmodifiedPoint = true;
        }
        if (!abEnable && bmodifiedPoint)
            ((TESForm*)pParentCell)->AddChange(0x1000000);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004E51F0 XB1.2.1 0x82227BB8 PC1.2 0x004E5040 PC1.1 0x004DAFB0 PC1.0 0x004DB1F0 XB1.0 ?.
void TESPathGrid::EnableLinkedPointsAll(TESObjectREFR* apRef, bool abEnable)
{
    if (tes->GetInterior())
    {
        TESPathGrid* pgrid = tes->GetInterior()->GetPathGrid();
        if (pgrid)
            pgrid->EnableLinkedPoints(apRef, abEnable);
        return;
    }
    UInt32 iside = uGridsToLoad.uValue.u;
    for (UInt32 x = 0; x < iside; x++)
    {
        for (UInt32 y = 0; y < iside; y++)
        {
            GridCell* pgridcell = tes->GetGridCell(x, y);
            if (pgridcell && pgridcell->pCell)
            {
                TESPathGrid* pgrid = pgridcell->pCell->GetPathGrid();
                if (pgrid)
                    pgrid->EnableLinkedPoints(apRef, abEnable);
            }
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E55E0 XB1.2.1 ? PC1.2 0x004E5430 PC1.1 0x004DB4A0 PC1.0 0x004DB6E0 XB1.0 ?.
TESPathGridPoint* TESPathGrid::GetClosestInterGridConnection(const NiPoint3& aCoord)
{
    TESPathGridPoint* pretpoint = 0;
    if (IsLoaded())
    {
        SInt32 icoordcellx = FastFloatToInt(aCoord.x);
        SInt32 icoordcelly = FastFloatToInt(aCoord.y);
        SInt32 icellx = ((TESObjectCELL*)pParentCell)->GetDataX();
        SInt32 icelly = ((TESObjectCELL*)pParentCell)->GetDataY();
        if ((icoordcellx >> 12) != icellx || (icoordcelly >> 12) != icelly)
        {
            float fbest = FLT_MAX;
            for (BSSimpleList<INTERGRID_CONNECTION*>* plist = &InterGridConnections; plist; plist = plist->m_pkNext)
            {
                if (plist->IsEmpty())
                    break;
                INTERGRID_CONNECTION* pconn = plist->m_item;
                TESPathGridPoint* ppoint = pPointArray->m_pBase[pconn->sPointIndex];
                if (ppoint && !ppoint->IsDisabled())
                {
                    NiPoint3 kDiff = pconn->ConnectionCoord - aCoord;
                    float flen = kDiff.SqrLength();
                    if (flen < fbest)
                    {
                        fbest = flen;
                        pretpoint = ppoint;
                    }
                }
            }
        }
    }
    return pretpoint;
}

// Defined in GlobalFunc.cpp.
bool CloseEnough(const NiPoint3* apA, const NiPoint3* apB, float afTolerance);

// Name src: inferred.
// FUNCTION PC1.2.1 0x004E4E90 XB1.2.1 ? PC1.2 0x004E4CE0 PC1.1 0x004DAC40 PC1.0 0x004DAE80 XB1.0 ?.
SInt32 TESPathGrid::GetPointIndex(TESPathGridPoint* apPoint)
{
    NiTArray<TESPathGridPoint*>* pArray = pPointArray;
    SInt32 iResult = -1;
    if (pArray)
    {
        if (apPoint)
        {
            SInt32 iCount;
            SInt32 i = 0;
            iCount = sNumPoints;
            if (iCount > 0)
            {
                TESPathGridPoint** ppData = pArray->m_pBase;
                do
                {
                    if (*ppData == apPoint)
                    {
                        iResult = i;
                        break;
                    }
                    i++;
                    ppData++;
                } while (i < iCount);
            }
        }
    }
    return iResult;
}

// Entry of a list of the five lowest keys.
// Type location src: inferred.
// CLASS CLOSE_POINT. Name src: OR PDB
struct CLOSE_POINT
{
    // FUNCTION PC1.2.1 0x004E4990 XB1.2.1 ? PC1.2 0x004E49D0 PC1.1 0x004DAAF0 PC1.0 0x004DACA0 XB1.0 ?.
    CLOSE_POINT();

    TESPathGridPoint* pPoint;        // 00. Name src: OR PDB
    float fCost;                     // 04. Name src: OR PDB
};

// Inserts an item into a list of five (item, key) entries ordered by key, shifting the larger ones down.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004E49B0 XB1.2.1 ? PC1.2 0x004E49F0 PC1.1 0x004DAB00 PC1.0 0x004DACB0 XB1.0 ?.
void AddClosePoint(CLOSE_POINT* apList, TESPathGridPoint* apItem, float afKey)
{
    if (apList && apItem)
    {
        for (SInt32 i = 0; i < 5; i++)
        {
            if (afKey < apList[i].fCost)
            {
                TESPathGridPoint* pOldItem = apList[i].pPoint;
                float fOldKey = apList[i].fCost;
                apList[i].pPoint = apItem;
                apList[i].fCost = afKey;
                afKey = fOldKey;
                apItem = pOldItem;
            }
            if (!apItem)
                break;
        }
    }
}

// GLOBAL PC1.2.1 0x00A32048 XB1.2.1 0x82082DBC PC1.2 0x00A32070 PC1.1 0x00A0BE80 PC1.0 0x009FB12C XB1.0 ?. Name src: inferred
extern const float g_fFloatMax;
extern SettingT<GameSettingCollection> fPathPointStartCheckDistance;

// Finds the point of the nine grid cells around a position cheapest to reach for the actor, ignoring disabled,
// unconnected and excluded points; with abCheckStart, when the best point is too far from the start, the first of
// the five cheapest points in range with a clear line to the start wins instead (apFound set).
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E5730 XB1.2.1 0x822287E8 PC1.2 0x004E5580 PC1.1 0x004DB5D0 PC1.0 0x004DB810 XB1.0 ?.
TESPathGridPoint* TESPathGrid::GetLowestCostPoint(TESPathGridPoint* apTestPoint, Actor* apActor, bool abOnlyReachable, BSSimpleList<TESPathGridPoint*>* apExcludePoints, bool* abOutReachable)
{
    TESPathGridPoint* pretpoint = 0;
    *abOutReachable = false;
    if (apTestPoint && apActor && IsLoaded())
    {
        BSSimpleList<TESPathGridPoint*>* apExclude = apExcludePoints;
        float fbest = 3.402823466e+38f;
        CLOSE_POINT pclosepoints[5];
        NiPoint3 ptcoord = apTestPoint->GetCoord();
        SInt32 iX = FastFloatToInt(ptcoord.x) >> 9;
        SInt32 iY = FastFloatToInt(ptcoord.y) >> 9;
        for (SInt32 iDX = -1; iDX <= 1; iDX++)
        {
            for (SInt32 idy = -1; idy <= 1; idy++)
            {
                SInt32 isectionx = iX + iDX;
                SInt32 isectiony = iY + idy;
                UInt32 uiKey = 0;
                // 1.0/1.1: signed range checks
                if (isectionx < 0x7FFF && isectionx > -0x8000 && isectiony < 0x7FFF && isectiony > -0x8000)
                    uiKey = (isectionx << 16) | (UInt16)isectiony;
                BSSimpleList<TESPathGridPoint*>* ppointlist = 0;
                GridPointMap.GetAt(uiKey, ppointlist);
                for (; ppointlist; ppointlist = ppointlist->m_pkNext)
                {
                    TESPathGridPoint* ppoint = ppointlist->m_item;
                    if (!ppoint || ppoint->IsDisabled())
                        continue;
                    BSSimpleList<TESPathGridPoint*>* pConnections = ppoint->GetConnections();
                    if (pConnections->IsEmpty())
                        continue;
                    BSSimpleList<TESPathGridPoint*>* pExcluded = apExclude;
                    while (pExcluded && pExcluded->m_item != ppoint)
                        pExcluded = pExcluded->m_pkNext;
                    if (pExcluded)
                        continue;
                    bool bpref = ppoint->IsPreferredPoint();
                    ppoint->SetPreferredPoint(false);
                    float fcost = AStarNode::CalcCost(apTestPoint, ppoint, apActor);
                    ppoint->SetPreferredPoint(bpref);
                    if (fcost < fbest)
                    {
                        fbest = fcost;
                        pretpoint = ppoint;
                    }
                    if (abOnlyReachable && LengthCheck(&apTestPoint->GetCoord(), ppoint->GetCoord(), fPathPointStartCheckDistance.uValue.f) < 0)
                        AddClosePoint(pclosepoints, ppoint, fcost);
                }
            }
        }
        if (pretpoint && abOnlyReachable && LengthCheck(&pretpoint->GetCoord(), apTestPoint->GetCoord(), fPathPointStartCheckDistance.uValue.f) < 0)
        {
            NiPoint3 testpoint = apTestPoint->GetCoord();
            for (SInt32 i = 0; i < 5; i++)
            {
                TESPathGridPoint* pRanked = pclosepoints[i].pPoint;
                if (!pRanked)
                    break;
                if (PathHigh::CheckPathPointReachableFast(apActor, testpoint, pRanked->GetCoord()))
                {
                    *abOutReachable = true;
                    pretpoint = pclosepoints[i].pPoint;
                    break;
                }
            }
        }
    }
    return pretpoint;
}

// Whether the point already has an inter-grid connection to the position.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004E4F70 XB1.2.1 0x82227080 PC1.2 0x004E4DC0 PC1.1 0x004DAD20 PC1.0 0x004DAF60 XB1.0 ?.
bool TESPathGrid::HasInterGridConnection(TESPathGridPoint* apPoint, const NiPoint3& apPos)
{
    bool bResult = false;
    if (IsLoaded())
    {
        if (apPoint)
        {
            BSSimpleList<void*>* pNode = (BSSimpleList<void*>*)&InterGridConnections;
            if (pNode)
            {
                do
                {
                    if (pNode->IsEmpty())
                        break;
                    INTERGRID_CONNECTION* pConnection = (INTERGRID_CONNECTION*)pNode->m_item;
                    if (pPointArray->m_pBase[pConnection->sPointIndex] == apPoint && CloseEnough(&pConnection->ConnectionCoord, &apPos, 2.0f))
                    {
                        bResult = true;
                        break;
                    }
                    pNode = pNode->m_pkNext;
                } while (pNode);
            }
        }
    }
    return bResult;
}

// Adds an inter-grid connection from the point to the position unless it exists.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004E4FE0 XB1.2.1 0x822271E0 PC1.2 0x004E4E30 PC1.1 0x004DAD90 PC1.0 0x004DAFD0 XB1.0 ?.
void TESPathGrid::AddInterGridConnection(TESPathGridPoint* apPoint, const NiPoint3& apPos)
{
    if (HasInterGridConnection(apPoint, apPos))
        return;
    SInt32 iIndex = GetPointIndex(apPoint);
    if (iIndex == -1)
        return;
    INTERGRID_CONNECTION* pConnection = (INTERGRID_CONNECTION*)FormHeap_Allocate(sizeof(INTERGRID_CONNECTION));
    pConnection->sPointIndex = (UInt16)iIndex;
    pConnection->ConnectionCoord = apPos;
    ((BSSimpleList<void*>*)&InterGridConnections)->AddHead(pConnection);
}

// Packs the 512-unit grid square of a position into a map key; 0 when out of range.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004E5320 XB1.2.1 0x82227D98 PC1.2 0x004E5170 PC1.1 0x004DB100 PC1.0 0x004DB340 XB1.0 ?.
UInt32 TESPathGrid::GetKeyForWorldCoord(const NiPoint3& apPos)
{
    SInt32 iX = FastFloatToInt(apPos.x);
    SInt32 iY = FastFloatToInt(apPos.y);
    iX >>= 9;
    iY >>= 9;
    return GetKeyForGridCoord(iX, iY);
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline BSSimpleList<TESPathGridPoint*>* GetGridPointList(NiTPointerMap<UInt32, BSSimpleList<TESPathGridPoint*>*>* apMap, UInt32 auiKey)
{
    BSSimpleList<TESPathGridPoint*>* pList = 0;
    apMap->GetAt(auiKey, pList);
    return pList;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E6D60 XB1.2.1 ? PC1.2 0x004E6BB0 PC1.1 0x004DCB50 PC1.0 0x004DCD70 XB1.0 ?.
TESPathGridPoint* TESPathGrid::GetPointFromCoord(const NiPoint3& aPointCoord)
{
    TESPathGridPoint* pResult = 0;
    if (IsLoaded())
    {
        BSSimpleList<TESPathGridPoint*>* plist = GetPointListForCoord(aPointCoord);
        if (plist)
        {
            for (BSSimpleList<TESPathGridPoint*>* pIter = plist; pIter; pIter = pIter->m_pkNext)
            {
                if (pIter->IsEmpty())
                    break;
                TESPathGridPoint* ptestpoint = pIter->m_item;
                if (CloseEnough(&ptestpoint->GetCoord(), &aPointCoord, 2.0f))
                {
                    pResult = ptestpoint;
                    break;
                }
            }
        }
    }
    return pResult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E50E0 XB1.2.1 0x822279E0 PC1.2 0x004E4F30 PC1.1 0x004DAEB0 PC1.0 0x004DB0F0 XB1.0 ?.
void TESPathGrid::AddLinkedPoint(TESObjectREFR* apRef, TESPathGridPoint* apPoint)
{
    if (!apRef || !apPoint)
        return;
    BSSimpleList<TESPathGridPoint*>* plist;
    BSSimpleList<TESPathGridPoint*>* pFound = 0;
    if (!LinkedPoints.GetAt(apRef, pFound) || (plist = pFound) == 0)
    {
        plist = new BSSimpleList<TESPathGridPoint*>;
        LinkedPoints.SetAt(apRef, plist);
    }
    if (!plist->IsInList(apPoint))
        plist->AddHead(apPoint);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline BSSimpleList<TESPathGridPoint*>* TESPathGrid::GetPointListForCoord(const NiPoint3& apCoord)
{
    UInt32 uiKey = GetKeyForWorldCoord(apCoord);
    BSSimpleList<TESPathGridPoint*>* pList = 0;
    GridPointMap.GetAt(uiKey, pList);
    return pList;
}

// Files a point under its 512-unit grid square.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E5380 XB1.2.1 0x82234DF8 PC1.2 0x004E51D0 PC1.1 0x004DB160 PC1.0 0x004DB3A0 XB1.0 ?.
void TESPathGrid::AddPointToGridPointMap(TESPathGridPoint* apPoint)
{
    if (apPoint)
    {
        UInt32 uiKey = GetKeyForWorldCoord(apPoint->GetCoord());
        NiTPointerMap<UInt32, BSSimpleList<TESPathGridPoint*>*>* pMap = &GridPointMap;
        BSSimpleList<TESPathGridPoint*>* ppointlist = 0;
        pMap->GetAt(uiKey, ppointlist);
        if (!ppointlist)
        {
            ppointlist = new BSSimpleList<TESPathGridPoint*>;
            pMap->SetAt(uiKey, ppointlist);
        }
        ppointlist->AddHead(apPoint);
    }
}

// GLOBAL PC1.2.1 0x00B35F84 XB1.2.1 0x82AF13E7 PC1.2 0x00B35F84 PC1.1 0x00AF37C4 PC1.0 0x00ADB544 XB1.0 ?. Name src: OR PDB
bool TESPathGrid::bDrawGrids;

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004E7610 XB1.2.1 0x82226CF8 PC1.2 0x004E7460 PC1.1 0x004DD580 PC1.0 0x004DD7A0 XB1.0 ?.
bool TESPathGrid::LoadGrid()
{
    if (IsLoaded())
    {
        LinkInterGridConnections();
        if (TESPathGrid::bDrawGrids)
            DrawGrid();
        return true;
    }
    TESFile* pfile = GetFile(-1)->GetThreadSafeFile();
    if (!pfile)
        return false;
    if (!pfile->FindForm(this))
        return false;
    bool bsuccess = LoadPointsAndConnections(pfile);
    if (bsuccess)
    {
        LinkInterGridConnections();
        if (TESPathGrid::bDrawGrids)
            DrawGrid();
    }
    return bsuccess;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004E7690 XB1.2.1 0x82226E00 PC1.2 0x004E74E0 PC1.1 0x004DD600 PC1.0 0x004DD820 XB1.0 ?.
void TESPathGrid::UnLoadGrid()
{
    if (!IsLoaded())
        return;
    ClearGrid3D();
    if (GetFile(-1) && GetFile(0)->GetActive())
        return;
    ClearPointArray();
    ClearGridPointMap();
}

// Finds the path grid point at a position, looking in the cells that touch it.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E6DF0 XB1.2.1 ? PC1.2 0x004E6C40 PC1.1 0x004DCBE0 PC1.0 0x004DCE00 XB1.0 ?.
TESPathGridPoint* TESPathGrid::GetPointFromCoordWorld(const NiPoint3* aPointCoord, TESWorldSpace* apWorld, TESPathGrid** apOutParentGrid, TESPathGrid* apNotGrid)
{
    TESPathGridPoint* pretpoint = 0;
    *apOutParentGrid = 0;
    if (!apWorld)
        apWorld = tes->GetWorldSpace();
    float fX = aPointCoord->x;
    int iworldx = FastFloatToInt(fX);
    float fY = aPointCoord->y;
    int iworldy = FastFloatToInt(fY);
    int iEdgeX = 0;
    int iEdgeY = 0;
    if ((iworldx % 4096) == 0)
        iEdgeX = 1;
    if ((iworldy % 4096) == 0)
        iEdgeY = 1;
    int icelly = iworldy >> 12;
    int icellx = iworldx >> 12;
    for (int idx = 0; idx <= iEdgeX; idx++)
    {
        for (int idy = 0; idy <= iEdgeY; idy++)
        {
            TESObjectCELL* pcell = apWorld->GetCellFromCellCoord(icellx - idx, icelly - idy);
            if (pcell)
            {
                TESPathGrid* pgrid = pcell->GetPathGrid();
                if (pgrid && pgrid != apNotGrid)
                {
                    pretpoint = pgrid->GetPointFromCoord(*aPointCoord);
                    if (pretpoint)
                    {
                        *apOutParentGrid = pgrid;
                        break;
                    }
                }
            }
        }
        if (pretpoint)
            break;
    }
    return pretpoint;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004E6F30 XB1.2.1 0x82227468 PC1.2 0x004E6D80 PC1.1 0x004DCD20 PC1.0 0x004DCF40 XB1.0 ?.
void TESPathGrid::LinkInterGridConnections()
{
    if (!IsLoaded())
        return;
    if (!((TESObjectCELL*)pParentCell)->GetWorldSpace())
        return;
    BSSimpleList<INTERGRID_CONNECTION*>* plist = &InterGridConnections;
    BSSimpleList<INTERGRID_CONNECTION*>* plastlist = 0;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    TESPathGrid::PointArrayCrit.Lock();
#endif
    while (plist && !plist->IsEmpty())
    {
        INTERGRID_CONNECTION* pconn = plist->m_item;
        if (pconn->sPointIndex < sNumPoints)
        {
            TESPathGridPoint* ppoint = pPointArray->GetAt(pconn->sPointIndex);
            TESPathGrid* pconngrid = 0;
            TESPathGridPoint* pconnpoint = TESPathGrid::GetPointFromCoordWorld(&pconn->ConnectionCoord, ((TESObjectCELL*)pParentCell)->GetWorldSpace(), &pconngrid, this);
            if (pconnpoint && pconnpoint != ppoint && pconngrid)
            {
                if (!ppoint->IsConnectedTo(pconnpoint))
                    ppoint->GetConnections()->AddHead(pconnpoint);
                if (!pconnpoint->IsConnectedTo(ppoint))
                {
                    pconnpoint->GetConnections()->AddHead(ppoint);
                    pconngrid->AddInterGridConnection(pconnpoint, ppoint->GetCoord());
                }
            }
            plastlist = plist;
            plist = plist->m_pkNext;
        }
        else
        {
            if (plastlist)
            {
                plastlist->Remove(pconn);
                plist = plastlist->m_pkNext;
            }
            else
            {
                InterGridConnections.RemoveHead();
                plist = &InterGridConnections;
            }
            delete pconn;
        }
    }
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    TESPathGrid::PointArrayCrit.Unlock();
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004E7D10 XB1.2.1 0x82227E80 PC1.2 0x004E7B60 PC1.1 0x004DD650 PC1.0 0x004DD870 XB1.0 ?.
void TESPathGrid::ToggleDrawnGrids()
{
    TESPathGrid::SetDrawGridsFlag(!TESPathGrid::bDrawGrids);
    if (tes->GetInterior())
    {
        TESPathGrid* pPathGrid = tes->GetInterior()->GetPathGrid();
        if (pPathGrid)
        {
            if (TESPathGrid::bDrawGrids)
                pPathGrid->DrawGrid();
            else
                pPathGrid->ClearGrid3D();
        }
        return;
    }
    for (int x = 0; x < uGridsToLoad.UInt(); x++)
    {
        for (int y = 0; y < uGridsToLoad.UInt(); y++)
        {
            TESObjectCELL* pCell = tes->GetGridCell(x, y)->pCell;
            if (pCell)
            {
                TESPathGrid* pPathGrid = pCell->GetPathGrid();
                if (pPathGrid)
                {
                    if (TESPathGrid::bDrawGrids)
                        pPathGrid->DrawGrid();
                    else
                        pPathGrid->ClearGrid3D();
                }
            }
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004E4980 XB1.2.1 ? PC1.2 0x004E49C0 PC1.1 0x004DAAE0 PC1.0 0x004DAC90 XB1.0 ?.
bool TESPathGrid::GetDrawGridsFlag()
{
    return TESPathGrid::bDrawGrids;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E76D0 XB1.2.1 0x82227F68 PC1.2 0x004E7520 PC1.1 0x004DCE60 PC1.0 0x004DD080 XB1.0 ?.
void TESPathGrid::SetDrawGridsFlag(bool abVal)
{
    if (TESPathGrid::bDrawGrids == abVal)
        return;
    TESPathGrid::bDrawGrids = abVal;
    if (abVal)
    {
        TESPathGrid::spRootDrawNode = new NiNode(0);
        TESPathGrid::spRootDrawNode->AttachProperty(TESPathGrid::GetVertexColorProperty());
        tes->GetRoot()->AttachChild(TESPathGrid::spRootDrawNode, true);
    }
    else
    {
        tes->GetRoot()->DetachChild(TESPathGrid::spRootDrawNode);
        TESPathGrid::spRootDrawNode->RemoveAllChildren();
        TESPathGrid::spRootDrawNode = 0;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004E70B0 XB1.2.1 0x82228088 PC1.2 0x004E6F00 PC1.1 0x004DB1E0 PC1.0 0x004DB420 XB1.0 ?.
NiVertexColorProperty* TESPathGrid::GetVertexColorProperty()
{
    if (!TESPathGrid::spVCProperty)
    {
        TESPathGrid::spVCProperty = new NiVertexColorProperty;
        TESPathGrid::spVCProperty->SetSourceMode(NiVertexColorProperty::SOURCE_EMISSIVE);
        TESPathGrid::spVCProperty->SetLightingMode(NiVertexColorProperty::LIGHTING_E);
    }
    return TESPathGrid::spVCProperty;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004E5550 XB1.2.1 ? PC1.2 0x004E53A0 PC1.1 0x004DB410 PC1.0 0x004DB650 XB1.0 ?.
void TESPathGrid::ShowGrid()
{
    if (sp3Dnode && TESPathGrid::spRootDrawNode)
    {
        TESPathGrid::spRootDrawNode->AttachChild(sp3Dnode, true);
        TESPathGrid::spRootDrawNode->UpdateProperties();
        TESPathGrid::spRootDrawNode->UpdateEffects();
        TESPathGrid::spRootDrawNode->Update(0.0f, false);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004E4F20 XB1.2.1 ? PC1.2 0x004E4D70 PC1.1 0x004DACD0 PC1.0 0x004DAF10 XB1.0 ?.
void TESPathGrid::UnLinkInterGridConnections()
{
    if (IsLoaded())
    {
        BSSimpleList<INTERGRID_CONNECTION*>* pNode = &InterGridConnections;
        while (pNode && (pNode->m_pkNext || pNode->m_item))
        {
            INTERGRID_CONNECTION* pConnection = pNode->m_item;
            if (pConnection->sPointIndex < sNumPoints)
            {
                TESPathGridPoint* pPoint = pPointArray->m_pBase[pConnection->sPointIndex];
                if (pPoint)
                    pPoint->BreakInterGridConnection(pConnection->ConnectionCoord);
            }
            pNode = pNode->m_pkNext;
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004E5A10 XB1.2.1 0x82228B68 PC1.2 0x004E5860 PC1.1 0x004DB8B0 PC1.0 0x004DBAF0 XB1.0 ?.
TESPathGridPoint* TESPathGrid::GetRandomPoint()
{
    TESPathGridPoint* pPoint = 0;
    NiTArray<TESPathGridPoint*>* pArray = pPointArray;
    if (pArray)
    {
        UInt32 icount = pArray->m_usSize;
        UInt32 iindex = (UInt32)Random() % icount;
        pPoint = pPointArray->m_pBase[iindex];
    }
    return pPoint;
}

// Declarations of code that stayed in its original file.
NiTriShape* MakeTriPoint(float afDrawSize, const NiColorA& aColor);

void* FormHeapAllocate(UInt32 size);

// Saved point of a path grid (PGRP).
// Type location src: inferred.
struct PathGridPointData
{
    NiPoint3 kPos;                  // 00. Name src: inferred
    UInt8 ucConnections;            // 0C. Name src: inferred
    UInt8 pad0D[3];                 // 0D. Name src: inferred
};

// Reads the points (PGRP), their connections (PGRR), the links to other cells (PGRI) and the points linked to
// references (PGRL) of the path grid; points under water are wade nodes. Returns whether points were read.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E65B0 XB1.2.1 0x82226358 PC1.2 0x004E6400 PC1.1 0x004DC3C0 PC1.0 0x004DC5E0 XB1.0 ?.
bool TESPathGrid::LoadPointsAndConnections(TESFile* apFile)
{
    bool bsuccess = false;
    if (apFile && sNumPoints)
    {    PathGridPointData* pPoints = 0;
    UInt16* pConnections = 0;
    UInt32 itotalconnect = 0;
    if (!GetPointArray())
        pPointArray = new NiTArray<TESPathGridPoint*>(0, 1);
    float fwaterheight = -FLT_MAX;
    TESObjectCELL* pParent = (TESObjectCELL*)pParentCell;
    if (pParent && pParent->HasWater())
        fwaterheight = pParent->GetWaterHeight();
    TESWorldSpace* pworld = 0;
    TESObjectCELL* pgridint = (TESObjectCELL*)pParentCell;
    if (pgridint && !pgridint->GetInterior())
    {
        pworld = pgridint->GetWorldSpace();
        pgridint = 0;
    }
    char cellname[0x104];
    cellname[0] = 0;
    CHUNK_ID chunkid;
    do
    {
        chunkid = (CHUNK_ID)apFile->GetTESChunk();
        if (!chunkid)
            break;
        switch (chunkid)
        {
        case 'LRGP':
        {
            UInt32 iconnsize = apFile->GetChunkSize();
            if (!iconnsize)
                break;
            UInt32* pindexarray = (UInt32*)FormHeapAllocate(iconnsize);
            apFile->GetChunkData(pindexarray, 0);
            UInt32 icount = iconnsize >> 2;
            UInt32 irefid;
            if (icount)
            {
                irefid = pindexarray[0];
                SInt32 i = 1;
                TESForm::AddCompileIndex(irefid, apFile);
                TESObjectREFR* pref = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(irefid));
                if (pref)
                {
                    for (; i < icount; )
                    {
                        UInt32 ipointindex = pindexarray[i++];
                        TESPathGridPoint* ppoint;
                        if (pPointArray && ipointindex < sNumPoints && (ppoint = pPointArray->GetAt(ipointindex)) != 0)
                            AddLinkedPoint(pref, ppoint);
                    }
                }
                else
                {
                    if (!cellname[0])
                    {
                        if (!pParentCell)
                            _snprintf(cellname, 0x104, "UNKNOWN");
                        else if (!pParentCell->GetInterior())
                        {
                            TESWorldSpace* pgridworld = pParentCell->GetWorldSpace();
                            TESObjectCELL* pCell = pParentCell;
                            if (pgridworld)
                                _snprintf(cellname, 0x104, "%s (%d, %d) in world %s", pCell->GetFormEditorID(), pCell->GetDataX(),
                                    pCell->GetDataY(), pgridworld->GetFormEditorID());
                            else
                                _snprintf(cellname, 0x104, "%s (%d, %d)", pCell->GetFormEditorID(), pCell->GetDataX(), pCell->GetDataY());
                        }
                        else
                            _snprintf(cellname, 0x104, "%s", pParentCell->GetFormEditorID());
                    }
                    Warning("Could not find reference (%08X) for linked points in pathgrid for cell %s.", irefid,
                        cellname);
                }
            }
            g_formHeap.FreeIfNotNull(pindexarray);
            break;
        }
        case 'IRGP':
        {
            UInt32 iconnsize = apFile->GetChunkSize();
            UInt32 uiStride = sizeof(INTERGRID_CONNECTION);
            if (iconnsize % uiStride)
                break;
            UInt32 iintergridcount = iconnsize / uiStride;
            INTERGRID_CONNECTION* pIntergridConnection = (INTERGRID_CONNECTION*)g_formHeap.AllocateMemory(iintergridcount * sizeof(INTERGRID_CONNECTION), 1);
            apFile->GetChunkData(pIntergridConnection, iintergridcount * sizeof(INTERGRID_CONNECTION));
            for (SInt32 i = 0; i < iintergridcount; i++)
            {
                INTERGRID_CONNECTION* pgridconnect = (INTERGRID_CONNECTION*)FormHeap_Allocate(sizeof(INTERGRID_CONNECTION));
                *pgridconnect = pIntergridConnection[i];
                (&InterGridConnections)->AddHead(pgridconnect);
            }
            g_formHeap.FreeIfNotNull(pIntergridConnection);
            break;
        }
        case 'PRGP':
        {
            GetPointArray()->SetSize(sNumPoints);
            pPoints = new PathGridPointData[sNumPoints];
            apFile->GetChunkData(pPoints, sNumPoints * sizeof(PathGridPointData));
            for (SInt32 i = 0; i < sNumPoints; i++)
            {
                PathGridPointData* pptdata = &pPoints[i];
                TESPathGridPoint* ppoint = new TESPathGridPoint();
                ppoint->SetCoord(pptdata->kPos);
                GetPointArray()->SetAt(i, ppoint);
                if (pptdata->kPos.z < fwaterheight)
                    ppoint->SetWadeNode(true);
                bool bspace = false;
                if (pgridint)
                {
                    if (pgridint->GetSubSpaceForPoint(pptdata->kPos))
                        bspace = true;
                }
                else if (pworld && pworld->GetSubSpaceForPoint(pptdata->kPos))
                    bspace = true;
                ppoint->SetSpaceNode(bspace);
                AddPointToGridPointMap(ppoint);
                itotalconnect += pptdata->ucConnections;
            }
            if (!itotalconnect)
                bsuccess = true;
            break;
        }
        case 'RRGP':
        {
            if (!pPoints)
                break;
            pConnections = new UInt16[itotalconnect];
            UInt32 uiIndex = 0;
            if (apFile->GetChunkSize() != itotalconnect * sizeof(UInt16))
            {
                if (!cellname[0])
                {
                    if (!pParentCell)
                        _snprintf(cellname, 0x104, "UNKNOWN");
                    else if (!pParentCell->GetInterior())
                    {
                        TESWorldSpace* pgridworld = pParentCell->GetWorldSpace();
                        TESObjectCELL* pCell = pParentCell;
                        if (pgridworld)
                            _snprintf(cellname, 0x104, "%s (%d, %d) in world %s", pCell->GetFormEditorID(), pCell->GetDataX(),
                                pCell->GetDataY(), pgridworld->GetFormEditorID());
                        else
                            _snprintf(cellname, 0x104, "%s (%d, %d)", pCell->GetFormEditorID(), pCell->GetDataX(), pCell->GetDataY());
                    }
                    else
                        _snprintf(cellname, 0x104, "%s", pParentCell->GetFormEditorID());
                }
                Warning("PathGrid (%08X) in cell %s found different connection data than it was expecting:\r\n\tExpected: %i\t Found: %i",
                    GetFormID(), cellname, itotalconnect, apFile->GetChunkSize() >> 1);
            }
            else
                apFile->GetChunkData(pConnections, itotalconnect * sizeof(UInt16));
            for (SInt32 i = 0; i < sNumPoints; i++)
            {
                TESPathGridPoint* ppoint = pPointArray->GetAt(i);
                for (; pPoints[i].ucConnections > 0; pPoints[i].ucConnections--, uiIndex++)
                {
                    UInt16 usOther = pConnections[uiIndex];
                    if (usOther < sNumPoints)
                    {
                        TESPathGridPoint* pconpoint = pPointArray->GetAt(usOther);
                        if (ppoint != pconpoint && pconpoint)
                            ppoint->GetConnections()->AddHead(pconpoint);
                    }
                }
            }
            bsuccess = true;
            break;
        }
        }
    } while (apFile->NextChunk());
    delete[] pPoints;
    delete[] pConnections;
    }
    return bsuccess;
}

class NiAVObject;
class TESObjectREFR;

NiTriShape* MakeTriPoint(float afDrawSize, const NiColorA& aColor);
NiLines* MakeLine(const NiPoint3& aStart, const NiColorA& aStartColor, const NiPoint3& aEnd, const NiColorA& aEndColor);
// Builds a box of the given extents in a colour.

// GLOBAL PC1.2.1 0x00A32048 XB1.2.1 0x82082DBC PC1.2 0x00A32070 PC1.1 0x00A0BE80 PC1.0 0x009FB12C XB1.0 ?. Name src: inferred
extern const float g_fFloatMax;
// FUNCTION PC1.2.1 0x004E4990 XB1.2.1 ? PC1.2 0x004E49D0 PC1.1 0x004DAAF0 PC1.0 0x004DACA0 XB1.0 ?.
CLOSE_POINT::CLOSE_POINT()
{
    pPoint = 0;
    fCost = 3.402823466e+38f;
}

// Rebuilds the debug geometry of the path grid: every point, and for each linked reference a marker at the
// reference with a line and a wireframe box to each of its linked points; then attaches it to the debug root.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004E71A0 XB1.2.1 0x82228140 PC1.2 0x004E6FF0 PC1.1 0x004DCFA0 PC1.0 0x004DD1C0 XB1.0 ?.
void TESPathGrid::DrawGrid()
{
    if (sp3Dnode)
        ClearGrid3D();
    sp3Dnode = new NiNode(0);
    for (SInt32 i = 0; i < sNumPoints; i++)
    {
        TESPathGridPoint* ppoint = GetPointArray()->GetAt(i);
        if (ppoint)
            ppoint->DrawPoint(this, true);
    }
    void* iter = LinkedPoints.GetFirstPos();
    while (iter)
    {
        TESObjectREFR* pKey;
        BSSimpleList<TESPathGridPoint*>* plist;
        LinkedPoints.GetNext(iter, pKey, plist);
        TESObjectREFR* pref = (TESObjectREFR*)pKey;
        if (!pref)
            continue;
        NiColorA linkedcolor(1.0f, 0.0f, 1.0f, 0.0f);
        NiTriShape* pTriPoint = MakeTriPoint(10.0f, linkedcolor);
        pTriPoint->SetTranslate(pref->GetLocationOnReference());
        sp3Dnode->AttachChild(pTriPoint, true);
        for (; plist && !plist->IsEmpty(); plist = plist->m_pkNext)
        {
            TESConnectedPoint* ppoint = (TESConnectedPoint*)plist->m_item;
            NiLines*pline = MakeLine(pref->GetLocationOnReference(), linkedcolor, ppoint->GetCoord(), linkedcolor);
            sp3Dnode->AttachChild(pline, true);
            NiAVObject* pTriBox = MakeTriBox(65.0f, 65.0f, 65.0f, linkedcolor);
            NiWireframeProperty* pwire = new NiWireframeProperty;
            pwire->SetWireframe(true);
            pTriBox->AttachProperty(pwire);
            sp3Dnode->AttachChild(pTriBox, true);
            pTriBox->SetTranslate(ppoint->GetCoord());
        }
    }
    sp3Dnode->UpdateProperties();
    TESPathGrid::spRootDrawNode->AttachChild(sp3Dnode, true);
    TESPathGrid::spRootDrawNode->UpdateProperties();
    TESPathGrid::spRootDrawNode->Update(0.0f, false);
}

// FUNCTION PC1.2.1 0x004E4B30 XB1.2.1 ? PC1.2 0x004E4A80 PC1.1 0x004DBDF0 PC1.0 0x004DC010 XB1.0 ?.
// FUNCTION PC1.2.1 0x004E4B50 XB1.2.1 ? PC1.2 0x004E4AA0 PC1.1 0x004DBE80 PC1.0 0x004DC0A0 XB1.0 ?.

// FUNCTION PC1.2.1 0x004E7DC0 XB1.2.1 0x82225280 PC1.2 0x004E7C10 PC1.1 0x004DDBD0 PC1.0 0x004DDDF0 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x004BF110 XB1.2.1 ? PC1.2 F0x004E4970 PC1.1 F0x004DAA90 PC1.0 F0x004DAC40 XB1.0 ?.
void TESPathGrid::SetAltered(bool abVal)
{
    TESForm::SetAltered(abVal);
    if (abVal && ((TESForm*)pParentCell))
        ((TESForm*)pParentCell)->SetAltered(true);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x004E4D00 XB1.2.1 ? PC1.2 F0x004C0070 PC1.1 F0x004B6410 PC1.0 F0x004B6540 XB1.0 ?.
bool TESPathGrid::SavesBefore(FORM* apGroupFORM)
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
                if (pformcell && ((TESForm*)pParentCell) == pformcell)
                    return false;
            }
            break;
        default:
            return ((TESForm*)pParentCell)->SavesBefore(apGroupFORM);
        }
    }
    return bretval;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x004E4D70 XB1.2.1 ? PC1.2 F0x004C00E0 PC1.1 F0x004DABC0 PC1.0 F0x004DAD70 XB1.0 ?.
bool TESPathGrid::BelongsInGroup(FORM* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly)
{
    bool bretval = false;
    if (apGroupFORM && apGroupFORM->form == formEnumString[2].iFormString)
    {
        TESForm* pparentcell = (TESForm*)pParentCell;
        switch (apGroupFORM->iFormID)
        {
        case 6:
            if (!abAllowParentGroups)
                return false;
            // fall through
        case 8:
        case 9:
        case 10:
            if (pparentcell->FormIDMatchesWithoutIndex(apGroupFORM->flags))
            {
                switch (apGroupFORM->iFormID)
                {
                case 8:
                case 10:
                    return false;
                }
                return true;
            }
            break;
        default:
            if (abAllowParentGroups)
                bretval = pparentcell->BelongsInGroup(apGroupFORM, abAllowParentGroups, abCurrentOnly);
            break;
        }
    }
    return bretval;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004E4D70 XB1.2.1 0x822255F0 PC1.2 0x004C00E0 PC1.1 0x004DABC0 PC1.0 0x004DAD70 XB1.0 ?.
bool TESObjectLAND::BelongsInGroup(FORM* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly)
{
    bool bretval = false;
    if (apGroupFORM && apGroupFORM->form == formEnumString[2].iFormString)
    {
        TESForm* pparentcell = pParentCell;
        switch (apGroupFORM->iFormID)
        {
        case 6:
            if (!abAllowParentGroups)
            {
                bretval = false;
                break;
            }
            // fall through
        case 8:
        case 9:
        case 10:
            if (pparentcell->FormIDMatchesWithoutIndex(apGroupFORM->flags))
            {
                switch (apGroupFORM->iFormID)
                {
                case 8:
                case 10:
                    bretval = false;
                    break;
                default:
                    bretval = true;
                    break;
                }
            }
            break;
        default:
            if (abAllowParentGroups)
                bretval = pparentcell->BelongsInGroup(apGroupFORM, abAllowParentGroups, abCurrentOnly);
            break;
        }
    }
    return bretval;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x004E4E00 XB1.2.1 ? PC1.2 F0x004E4C50 PC1.1 F0x004B6480 PC1.0 0x004DADF0 XB1.0 ?.
void TESPathGrid::CreateGroupData(FORM* apOutGroupFORM, FORM_GROUP* apParentGroup)
{
    if (!apOutGroupFORM)
        return;
    FORM* parentGroup = &apParentGroup->GroupData;
    apOutGroupFORM->form = 0;
    if (!parentGroup)
        return;
    TESObjectCELL* pparentcell = static_cast<TESObjectCELL*>(((TESForm*)pParentCell));
    UInt32 iparentID = pparentcell->GetFormID();
    switch (parentGroup->iFormID)
    {
    case 3:
    case 5:
        if (parentGroup->flags == pparentcell->GetGroupSubBlockKey())
        {
            apOutGroupFORM->form = formEnumString[GRUP_ID].iFormString;
            apOutGroupFORM->iFormID = 6;
            apOutGroupFORM->flags = iparentID;
            apOutGroupFORM->length = 0;
            apOutGroupFORM->iVersionControl = 0;
        }
        break;
    case 6:
        if (parentGroup->flags == iparentID)
        {
            apOutGroupFORM->form = formEnumString[GRUP_ID].iFormString;
            apOutGroupFORM->iFormID = 9;
            apOutGroupFORM->flags = ((TESForm*)pParentCell)->GetFormID();
            apOutGroupFORM->length = 0;
            apOutGroupFORM->iVersionControl = 0;
        }
        break;
    }
}

// Shared with TESPathGrid.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E4E00 XB1.2.1 0x822256B8 PC1.2 0x004E4C50 PC1.1 0x004B6480 PC1.0 0x004B65B0 XB1.0 ?.
void TESObjectLAND::CreateGroupData(FORM* apOutGroupFORM, FORM_GROUP* apParentGroup)
{
    if (!apOutGroupFORM)
        return;
    FORM* parentGroup = &apParentGroup->GroupData;
    apOutGroupFORM->form = 0;
    if (!parentGroup)
        BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESLand.cpp", 2609);
    else
    {
    TESObjectCELL* pparentcell = static_cast<TESObjectCELL*>(pParentCell);
    UInt32 iparentID = pparentcell->GetFormID();
    switch (parentGroup->iFormID)
    {
    case 3:
    case 5:
        if (parentGroup->flags == pparentcell->GetGroupSubBlockKey())
        {
            apOutGroupFORM->form = formEnumString[GRUP_ID].iFormString;
            apOutGroupFORM->iFormID = 6;
            apOutGroupFORM->flags = iparentID;
            apOutGroupFORM->length = 0;
            apOutGroupFORM->iVersionControl = 0;
        }
        break;
    case 6:
        if (parentGroup->flags == iparentID)
        {
            apOutGroupFORM->form = formEnumString[GRUP_ID].iFormString;
            apOutGroupFORM->iFormID = 9;
            apOutGroupFORM->flags = pParentCell->GetFormID();
            apOutGroupFORM->length = 0;
            apOutGroupFORM->iVersionControl = 0;
        }
        break;
    }
    }
    BS_ASSERT_LINE(apOutGroupFORM->form, "C:\\Projects\\tes4\\TES Shared\\TESLand.cpp", 2663);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004BF110 XB1.2.1 0x82225B78 PC1.2 0x004E4970 PC1.1 0x004DAA90 PC1.0 0x004DAC40 XB1.0 ?.
void TESObjectLAND::SetAltered(bool abVal)
{
    TESForm::SetAltered(abVal);
    if (abVal && pParentCell)
        pParentCell->SetAltered(true);
}

// INIT PC1.2.1 0x009E3340 XB1.2.1 ? PC1.2 0x009E3060 PC1.1 0x009ADA30 PC1.0 0x009A2850 XB1.0 ?.
// DEST PC1.2.1 0x00A1BC90 XB1.2.1 ? PC1.2 0x00A1B9B0 PC1.1 0x009F1ED0 PC1.0 0x009E0850 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35F88 XB1.2.1 0x82AF2198 PC1.2 0x00B35F88 PC1.1 0x00AF3804 PC1.0 0x00ADB584 XB1.0 ?. Name src: OR PDB
NiPointer<NiNode> TESPathGrid::spRootDrawNode;

// INIT PC1.2.1 0x009E3350 XB1.2.1 ? PC1.2 0x009E3070 PC1.1 0x009ADA40 PC1.0 0x009A2860 XB1.0 ?.
// DEST PC1.2.1 0x00A1BCD0 XB1.2.1 ? PC1.2 0x00A1B9F0 PC1.1 0x009F1F00 PC1.0 0x009E0880 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35F8C XB1.2.1 ? PC1.2 0x00B35F8C PC1.1 0x00AF37F0 PC1.0 0x00ADB570 XB1.0 ?. Name src: OR PDB
NiPointer<NiVertexColorProperty> TESPathGrid::spVCProperty;

// Guards the path grid data.
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// INIT PC1.2.1 0x009E3360 XB1.2.1 ? PC1.2 0x009E3080 PC1.1 - PC1.0 - XB1.0 ?.
// DEST PC1.2.1 0x00A1BCC0 XB1.2.1 ? PC1.2 0x00A1B9E0 PC1.1 - PC1.0 - XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36000 XB1.2.1 ? PC1.2 0x00B36000 PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
NiCriticalSection TESPathGrid::PointArrayCrit;
#endif

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x004E4A10 XB1.2.1 0x8261E5C8 PC1.2 0x008A81B0 PC1.1 0x0042AED0 PC1.0 0x00404F60 XB1.0 ?.
template void NiTArray<unsigned int>::SetSize(unsigned int size);

// FUNCTION PC1.2.1 0x004E4B00 XB1.2.1 0x825A9C00 PC1.2 0x004E4A50 PC1.1 0x004DAB50 PC1.0 0x004DAD00 XB1.0 ?.
template class NiTArray<TESPathGridPoint * >;
