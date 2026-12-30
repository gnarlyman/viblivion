// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESPathGridPoint.cpp).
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
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include <hkinternal/collide/mopp/code/hkMoppCode.h>
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/GlobalFunc.h"

// Defined in TESShared/GlobalFunc.cpp.
class TESPathGridPoint;

UInt32 TESPathGridPoint::iGridPointCount;

// Declarations of code that stayed in its original file.

class NiAVObject;
class TESObjectREFR;

// Builds a box of the given extents in a colour.

// FUNCTION PC1.2.1 0x004E7DF0 XB1.2.1 0x82229300 PC1.2 0x004E7C60 PC1.1 0x004DDC80 PC1.0 0x004DDEA0 XB1.0 ?.
TESPathGridPoint::TESPathGridPoint()
{
    PointCoord = NiPoint3::ZERO;
    pPointNode = 0;
#ifndef VIBLIVION
    if (iGridPointCount == 0)
    {
        spNormalPointTri = MakeTriPoint(30.0f, NiColorA(1.0f, 0.0f, 0.0f, 0.0f));
        spNormalPointTri->Update(0.0f, true);
        spPreferredPointTri = MakeTriPoint(30.0f, NiColorA(0.0f, 0.0f, 1.0f, 0.0f));
        spPreferredPointTri->Update(0.0f, true);
    }
    iGridPointCount++;
#endif
}

// FUNCTION PC1.2.1 0x004E8200 XB1.2.1 0x82229438 PC1.2 0x004E8070 PC1.1 0x004DDFC0 PC1.0 0x004DE1E0 XB1.0 ?.
TESPathGridPoint::~TESPathGridPoint()
{
    ConnectList.RemoveAll();
    ClearPoint3D();
#ifndef VIBLIVION
    if (--iGridPointCount == 0)
    {
        spNormalPointTri = 0;
        spPreferredPointTri = 0;
    }
#endif
}

#ifdef VIBLIVION
void TESPathGridPoint::Shutdown()
{
    spNormalPointTri = 0;
    spPreferredPointTri = 0;
    iGridPointCount = 0;
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E7F80 XB1.2.1 ? PC1.2 0x004E7DF0 PC1.1 0x004DDE00 PC1.0 0x004DE020 XB1.0 ?.
bool TESPathGridPoint::IsConnectedTo(TESPathGridPoint* apPoint)
{
    bool bResult = false;
    if (apPoint)
    {
        for (BSSimpleList<TESPathGridPoint*>* pNode = &ConnectList; pNode; pNode = pNode->m_pkNext)
        {
            if (pNode->m_item == apPoint)
            {
                bResult = true;
                break;
            }
        }
    }
    return bResult;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004E7FB0 XB1.2.1 0x822294C0 PC1.2 0x004E7E20 PC1.1 0x004DDE30 PC1.0 0x004DE050 XB1.0 ?.
void TESPathGridPoint::BreakInterGridConnection(const NiPoint3& aCoord)
{
    BSSimpleList<TESPathGridPoint*>* plastlist = 0;
    BSSimpleList<TESPathGridPoint*>* plist = &ConnectList;
    while (plist)
    {
        if (plist->IsEmpty())
            break;
        TESPathGridPoint* pconpoint = plist->m_item;
        if (CloseEnough(&pconpoint->PointCoord, &aCoord, 2.0f))
        {
            pconpoint->ConnectList.Remove(this);
            if (plastlist)
            {
                plastlist->Remove(pconpoint);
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

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004E8040 XB1.2.1 ? PC1.2 0x004E7EB0 PC1.1 0x004DDC10 PC1.0 0x004DDE30 XB1.0 ?.
bool TESPathGridPoint::IsPreferredPoint()
{
    return (FastFloatToInt(PointCoord.z) & 1) ? true : false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004E8060 XB1.2.1 ? PC1.2 0x004E7ED0 PC1.1 0x004DDC30 PC1.0 0x004DDE50 XB1.0 ?.
void TESPathGridPoint::SetPreferredPoint(bool abVal)
{
    SInt32 iz = FastFloatToInt(PointCoord.z);
    if (abVal)
        iz |= 1;
    else
        iz &= ~1;
    PointCoord.z = (float)iz;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004E80B0 XB1.2.1 0x82229600 PC1.2 0x004E7F20 PC1.1 0x004DDEC0 PC1.0 0x004DE0E0 XB1.0 ?.
void TESPathGridPoint::GetConnectedPoints(float afRadius, BSSimpleList<TESPathGridPoint*>* apList)
{
    if (!apList)
        return;
    apList->Append(this);
    BSSimpleList<TESPathGridPoint*>* plist = &ConnectList;
    while (plist)
    {
        if (plist->IsEmpty())
            break;
        TESPathGridPoint* ppoint = plist->m_item;
        if (ppoint && !apList->IsInList(ppoint))
        {
            NiPoint3 distance = apList->m_item->PointCoord - ppoint->PointCoord;
            if (distance.Length() <= afRadius)
                ppoint->GetConnectedPoints(afRadius, apList);
        }
        plist = plist->m_pkNext;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E82E0 XB1.2.1 0x82229720 PC1.2 0x004E8150 PC1.1 0x004DE080 PC1.0 0x004DE2A0 XB1.0 ?.
void TESPathGridPoint::DrawPoint(TESPathGrid* apParentGrid, bool abDrawAllConnect)
{
    if (!apParentGrid)
        return;
    if (pPointNode)
        ClearPoint3D();
    pPointNode = new NiNode(0);
    pPointNode->SetTranslate(PointCoord + NiPoint3(0.0f, 0.0f, 5.0f));
#ifdef VIBLIVION
    if (!spNormalPointTri)
    {
        spNormalPointTri = MakeTriPoint(30.0f, NiColorA(1.0f, 0.0f, 0.0f, 0.0f));
        spNormalPointTri->Update(0.0f, true);
    }
    if (!spPreferredPointTri)
    {
        spPreferredPointTri = MakeTriPoint(30.0f, NiColorA(0.0f, 0.0f, 1.0f, 0.0f));
        spPreferredPointTri->Update(0.0f, true);
    }
#endif
    NiTriShape* ppt = NiDynamicCast(NiTriShape, ((FastFloatToInt(PointCoord.z) & 1) ? (NiTriShape*)spPreferredPointTri : (NiTriShape*)spNormalPointTri)->Clone());
    pPointNode->SetAt(0, ppt);
    BSSimpleList<TESPathGridPoint*>* plist = &ConnectList;
    if (!ConnectList.IsEmpty())
    {
        BSSimpleList<TESPathGridPoint*> higherlist;
        UInt32 idrawcount;
        if (abDrawAllConnect)
            idrawcount = plist->ItemsInList();
        else
        {
            idrawcount = 0;
            SInt32 imyindex = apParentGrid->GetPointIndex(this);
            if (plist)
            {
                do
                {
                    if (plist->IsEmpty())
                        break;
                    TESPathGridPoint* ppoint = plist->m_item;
                    if (apParentGrid->GetPointIndex(ppoint) > imyindex)
                    {
                        idrawcount++;
                        higherlist.AddHead(ppoint);
                    }
                } while ((plist = plist->m_pkNext) != 0);
            }
            plist = &higherlist;
        }
        if (idrawcount)
        {
            UInt32 uiVerts = idrawcount * 2;
            NiPoint3* plineverts = new NiPoint3[uiVerts];
            NiColorA* plineclrs = new NiColorA[uiVerts];
            UInt8* plineconn = new UInt8[uiVerts];
            if (plist)
            {
                UInt8* pFlag = plineconn;
                NiPoint3* pVert = plineverts;
                NiColorA* pColor = plineclrs;
                do
                {
                    if (plist->IsEmpty())
                        break;
                    TESPathGridPoint* ppoint = plist->m_item;
                    *pVert++ = NiPoint3::ZERO;
                    *pFlag++ = 1;
                    *pColor++ = NiColorA(1.0f, 1.0f, 0.0f, 1.0f);
                    NiPoint3 kDelta = ppoint->PointCoord - PointCoord;
                    *pVert++ = kDelta;
                    *pFlag++ = 0;
                    *pColor++ = NiColorA(1.0f, 1.0f, 0.0f, 1.0f);
                } while ((plist = plist->m_pkNext) != 0);
            }
            NiLines* plines = new NiLines((UInt16)uiVerts, plineverts, plineclrs, 0, 0, NiGeometryData::NBT_METHOD_NONE, plineconn);
            pPointNode->SetAt(1, plines);
        }
        higherlist.RemoveAll();
    }
    if (IsDisabled())
    {
        NiWireframeProperty* pwire = new NiWireframeProperty;
        pwire->SetWireframe(true);
        pPointNode->AttachProperty(pwire);
    }
    NiNode* pParent = (NiNode*)((TESObjectREFR*)apParentGrid)->TESObjectREFR::GetObjectReference();
    if (pParent)
        ((NiNode*)((TESObjectREFR*)apParentGrid)->TESObjectREFR::GetObjectReference())->AttachChild(pPointNode, true);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004BEF40 XB1.2.1 ? PC1.2 F0x004E7C30 PC1.1 F0x004B5C10 PC1.0 F0x004DDE10 XB1.0 ?.
const NiPoint3& TESPathGridPoint::GetCoord()
{
    return PointCoord;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004E7DE0 XB1.2.1 ? PC1.2 F0x006D06E0 PC1.1 F0x004B5C20 PC1.0 F0x004DDE20 XB1.0 ?.
BSSimpleList<TESPathGridPoint*>* TESPathGridPoint::GetConnections()
{
    return &ConnectList;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004E8190 XB1.2.1 0x82229BC8 PC1.2 0x004E8000 PC1.1 0x004DDF50 PC1.0 0x004DE170 XB1.0 ?.
void TESPathGridPoint::ClearPoint3D()
{
    if (pPointNode)
    {
        pPointNode->RemoveAllChildren();
        NiNode* pparent = pPointNode->GetParent();
        if (pparent)
            pparent->DetachChild(pPointNode);
        pPointNode = 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x004BEF50 XB1.2.1 ? PC1.2 F0x004E7C40 PC1.1 F0x004DDBF0 PC1.0 F0x005104C0 XB1.0 ?.
void TESPathGridPoint::SetCoord(const NiPoint3& aCoord)
{
    PointCoord = aCoord;
}

// INIT PC1.2.1 0x009E3380 XB1.2.1 ? PC1.2 0x009E30A0 PC1.1 0x009ADD10 PC1.0 0x009A2870 XB1.0 ?.
// DEST PC1.2.1 0x00A1BD00 XB1.2.1 ? PC1.2 0x00A1BA20 PC1.1 0x009F1F30 PC1.0 0x009E08B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36084 XB1.2.1 ? PC1.2 0x00B36084 PC1.1 0x00AF38C0 PC1.0 0x00ADB5B0 XB1.0 ?. Name src: OR PDB
NiPointer<NiTriShape> TESPathGridPoint::spNormalPointTri;

// INIT PC1.2.1 0x009E3390 XB1.2.1 ? PC1.2 0x009E30B0 PC1.1 0x009ADD20 PC1.0 0x009A2880 XB1.0 ?.
// DEST PC1.2.1 0x00A1BD30 XB1.2.1 ? PC1.2 0x00A1BA50 PC1.1 0x009F1F60 PC1.0 0x009E08E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36088 XB1.2.1 ? PC1.2 0x00B36088 PC1.1 0x00AF38AC PC1.0 0x00ADB5AC XB1.0 ?. Name src: OR PDB
NiPointer<NiTriShape> TESPathGridPoint::spPreferredPointTri;
