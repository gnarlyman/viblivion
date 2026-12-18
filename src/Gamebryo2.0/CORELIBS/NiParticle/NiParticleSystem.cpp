// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.cpp).
#include <assert.h>
#include "BSHavok/bhkBinaryAction.h"
#include "BSHavok/bhkConstraint.h"
#include "BSHavok/bhkListShape.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkTransformShape.h"
#include "BSHavok/bhkWorldObject.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiMultiTargetTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCullingProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiParallelUpdateTaskManager.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiParticles.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiParticlesData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShaderFactory.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShader.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysData.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifierCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysUpdateTask.h"
#include <hkcollide/shape/List/hkListShape.h>
#include <hkcollide/shape/Transform/hkTransformShape.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/world/hkWorldObject.h>
#include "Oblivion/AI/Actor.h"
#include <stdio.h>
#include <string.h>
#include "TESShared/Animation.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/TESObjectREFR.h"
#include "Types.h"
#ifndef XENON
#include <windows.h>
#include <commctrl.h>
#endif

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A0ABA0 XB1.2.1 ? PC1.2 0x00A06BC0 PC1.1 0x009DD290 PC1.0 0x009CBC40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40864 XB1.2.1 0x82A8606C PC1.2 0x00BA51E8 PC1.1 0x00B62B18 PC1.0 0x00B48E98 XB1.0 ? NiParticleSystem::ms_RTTI. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiParticleSystem, NiParticles);

// FUNCTION PC1.2.1 0x00749CA0 XB1.2.1 ? PC1.2 0x0090F2B0 PC1.1 0x0072FB80 PC1.0 0x0072FDC0 XB1.0 ?.
template <>
inline NiTStringTemplateMap<NiTPointerMap<char const *, NiPSysModifier * >, NiPSysModifier * >::~NiTStringTemplateMap()
{
    if (m_bCopy)
    {
        for (UInt32 i = 0; i < m_uiHashSize; i++)
        {
            NiTMapItem<const char*, NiPSysModifier * >* pkItem = m_ppkHashTable[i];
            while (pkItem)
            {
                NiTMapItem<const char*, NiPSysModifier * >* save = pkItem;
                pkItem = pkItem->m_pkNext;
                delete[] (char*)save->m_key;
            }
        }
    }
}

bool NiParticleSystem::ms_bParallelUpdateEnabled;

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool GetParallelParticleUpdateEnabled()
{
    return NiParticleSystem::ms_bParallelUpdateEnabled;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool IsParallelParticleUpdateActive()
{
    return NiParallelUpdateTaskManager::Get() &&
        NiParallelUpdateTaskManager::Get()->IsActive();
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool IsModifierControllerRTTI(const NiRTTI* rtti)
{
    while (rtti)
    {
        if (rtti == &NiPSysModifierCtlr::ms_RTTI)
            return true;
        rtti = rtti->GetBaseRTTI();
    }
    return false;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00749EE0 XB1.2.1 0x82641128 PC1.2 0x0090F5A0 PC1.1 0x00730260 PC1.0 0x00730470 XB1.0 ?.
NiParticleSystem::NiParticleSystem() throw() : m_bWorldSpace(true),
    m_fLastTime(-NI_INFINITY), m_bResetSystem(false)
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007492B0 XB1.2.1 0x826400B8 PC1.2 0x0090E950 PC1.1 0x0072F560 PC1.0 0x0072F810 XB1.0 ?.
void NiParticleSystem::UpdateDownwardPass(NiTime fTime, bool bUpdateControllers)
{
    UpdateWorldData();

    NiParticles::UpdateDownwardPass(fTime, bUpdateControllers);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007492E0 XB1.2.1 0x826402E0 PC1.2 0x0090E980 PC1.1 0x0072F580 PC1.0 0x0072F830 XB1.0 ?.
void NiParticleSystem::UpdateSelectedDownwardPass(NiTime fTime)
{
    if (GetSelectiveUpdateTransforms())
    {
        UpdateWorldData();
    }

    NiParticles::UpdateSelectedDownwardPass(fTime);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x007492E0 XB1.2.1 ? PC1.2 F0x0090E980 PC1.1 F0x0072F580 PC1.0 F0x0072F830 XB1.0 ?.
void NiParticleSystem::UpdateRigidDownwardPass(NiTime fTime)
{
    UpdateSelectedDownwardPass(fTime);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00749F90 XB1.2.1 0x826411D8 PC1.2 0x0090F650 PC1.1 0x00730310 PC1.0 0x00730520 XB1.0 ?.
NiObject* NiParticleSystem::CreateClone(NiCloningProcess& kCloning)
{
    NiParticleSystem* pkClone = new NiParticleSystem;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x00749A70 XB1.2.1 0x82640C90 PC1.2 0x0090F080 PC1.1 0x0072FE80 PC1.0 0x00730090 XB1.0 ?.
void NiParticleSystem::CopyMembers(NiParticleSystem* pkDest, NiCloningProcess& kCloning)
{
    NiParticles::CopyMembers(pkDest, kCloning);

    pkDest->m_bWorldSpace = m_bWorldSpace;

    NiTListIterator kIter = m_kModifierList.GetHeadPos();
    while (kIter)
    {
        NiPSysModifier* pkModifier = m_kModifierList.GetNext(kIter);
        pkDest->m_kModifierList.AddTail(NiPointer<NiPSysModifier>(
            (NiPSysModifier*)pkModifier->CreateClone(kCloning)));
    }

    pkDest->m_fLastTime = m_fLastTime;

    pkDest->m_spModelData = (NiPSysData*) m_spModelData->CreateClone(
        kCloning);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00749B70 XB1.2.1 0x82640DF8 PC1.2 0x0090F180 PC1.1 0x0072FF70 PC1.0 0x00730180 XB1.0 ?.
void NiParticleSystem::LoadBinary(NiStream& kStream)
{
    NiParticles::LoadBinary(kStream);

    NiBool bWorldSpace;
    NiStreamLoadBinary(kStream, bWorldSpace);
    m_bWorldSpace = (bWorldSpace != 0);

    kStream.ReadMultipleLinkIDs();  // m_kModifierList
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00749BC0 XB1.2.1 0x82640E78 PC1.2 0x0090F1D0 PC1.1 0x0072FFC0 PC1.0 0x007301D0 XB1.0 ?.
void NiParticleSystem::LinkObject(NiStream& kStream)
{
    NiParticles::LinkObject(kStream);

    unsigned int uiNumModifiers = kStream.GetNumberOfLinkIDs();
    for (unsigned int ui = 0; ui < uiNumModifiers; ui++)
    {
        NiPSysModifier* pkModifier = (NiPSysModifier*)
            kStream.GetObjectFromLinkID();
        AddModifier(pkModifier);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007496D0 XB1.2.1 0x82640578 PC1.2 0x0090ED70 PC1.1 0x0072FA50 PC1.0 0x0072FC90 XB1.0 ?.
bool NiParticleSystem::RegisterStreamables(NiStream& kStream)
{
    if (!NiParticles::RegisterStreamables(kStream))
    {
        return false;
    }

    NiTListIterator kIter = m_kModifierList.GetHeadPos();
    while (kIter)
    {
        NiPSysModifier* pkModifier = m_kModifierList.GetNext(kIter);
        pkModifier->RegisterStreamables(kStream);
    }

    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00749C00 XB1.2.1 0x82640ED0 PC1.2 0x0090F210 PC1.1 0x00730000 PC1.0 0x00730210 XB1.0 ?.
void NiParticleSystem::SaveBinary(NiStream& kStream)
{
    NiParticles::SaveBinary(kStream);

    NiBool bWorldSpace = m_bWorldSpace;
    NiStreamSaveBinary(kStream, bWorldSpace);

    NiStreamSaveBinary(kStream, m_kModifierList.GetSize());
    NiTListIterator kIter = m_kModifierList.GetHeadPos();
    while (kIter)
    {
        NiPSysModifier* pkModifier = m_kModifierList.GetNext(kIter);
        kStream.SaveLinkID(pkModifier);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00749710 XB1.2.1 0x82640750 PC1.2 0x0090EDB0 PC1.1 0x0072FA90 PC1.0 0x0072FCD0 XB1.0 ?.
bool NiParticleSystem::IsEqual(NiObject* pkObject)
{
    if (!NiParticles::IsEqual(pkObject))
    {
        return false;
    }

    NiParticleSystem* pkDest = (NiParticleSystem*) pkObject;

    if (m_bWorldSpace != pkDest->m_bWorldSpace)
    {
        return false;
    }

    NiTListIterator kListIter = m_kModifierList.GetHeadPos();
    while (kListIter)
    {
        NiPSysModifier* pkModifier = m_kModifierList.GetNext(kListIter);
        NiPSysModifier* pkDestModifier = pkDest->GetModifierByName(
            pkModifier->GetName());
        if (!pkModifier->IsEqual(pkDestModifier))
        {
            return false;
        }
    }

    NiTMapIterator kMapIter = m_kNameToModifierMap.GetFirstPos();
    while (kMapIter)
    {
        const char* pcName;
        NiPSysModifier* pkModifier;
        m_kNameToModifierMap.GetNext(kMapIter, pcName, pkModifier);

        NiPSysModifier* pkDestModifier;
        bool bFound = pkDest->m_kNameToModifierMap.GetAt(pcName,
            pkDestModifier);
        if (!bFound || !pkModifier->IsEqual(pkDestModifier))
        {
            return false;
        }
    }

    return true;
}

// Name src: Gamebryo 1.2.2.6. Same-TU body gives AddModifier the callee summary (no temp reload).
// FUNCTION PC1.2.1 0x00749800 XB1.2.1 ? PC1.2 F0x007E43F0 PC1.1 F0x006A03C0 PC1.0 F0x0086A3A0 XB1.0 ?.
void NiTPointerListBase<NiTPointerAllocator<unsigned int>, NiPointer<NiPSysModifier> >::AddHead(
    const NiPointer<NiPSysModifier>& modifier)
{
    Node* pkNode = (Node*)NewItem();
    pkNode->m_pkData = modifier;
    pkNode->m_pkPrev = 0;
    pkNode->m_pkNext = m_pkHead;
    if (m_pkHead)
        m_pkHead->m_pkPrev = pkNode;
    else
        m_pkTail = pkNode;
    m_pkHead = pkNode;
    m_uiCount++;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x007C16B0 XB1.2.1 ? PC1.2 F0x007D5470 PC1.1 F0x006A0450 PC1.0 F0x006CD4C0 XB1.0 ?.
void NiTPointerListBase<NiTPointerAllocator<unsigned int>, NiPointer<NiPSysModifier> >::AddTail(
    const NiPointer<NiPSysModifier>& modifier)
{
    Node* pkNode = (Node*)NewItem();
    pkNode->m_pkData = modifier;
    pkNode->m_pkNext = 0;
    pkNode->m_pkPrev = m_pkTail;
    if (m_pkTail)
        m_pkTail->m_pkNext = pkNode;
    else
        m_pkHead = pkNode;
    m_pkTail = pkNode;
    m_uiCount++;
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00749990 XB1.2.1 0x82640AC0 PC1.2 0x0090EFA0 PC1.1 0x0072FDA0 PC1.0 0x0072FFB0 XB1.0 ?.
void NiParticleSystem::AddModifier(NiPSysModifier* pkModifier)
{
    assert(pkModifier && pkModifier->GetName());

    // Insert the modifier into the list in the proper order.
    bool bInserted = false;
    NiTListIterator kIter = m_kModifierList.GetHeadPos();
    if (!kIter)
    {
        m_kModifierList.AddHead(NiPointer<NiPSysModifier>(pkModifier));
        bInserted = true;
    }
    while (kIter)
    {
        NiPSysModifier* pkCurModifier = m_kModifierList.Get(kIter);
        if (pkCurModifier->GetOrder() > pkModifier->GetOrder())
        {
            m_kModifierList.InsertBefore((NiPSysModifierList::Node*)kIter, NiPointer<NiPSysModifier>(pkModifier));
            bInserted = true;
            break;
        }
        kIter = m_kModifierList.GetNextPos(kIter);
    }
    if (!bInserted)
    {
        m_kModifierList.AddTail(NiPointer<NiPSysModifier>(pkModifier));
    }

    // Add name to map.
    m_kNameToModifierMap.SetAt(pkModifier->GetName(), pkModifier);
    pkModifier->SetTarget(this);
}

// GLOBAL PC1.2.1 0x00B40820 XB1.2.1 ? PC1.2 0x00BA51A4 PC1.1 0x00B62ACC PC1.0 0x00B48E4C XB1.0 ?. Name src: OR PDB
UInt32 NiParticleSystem::iMainThreadID;

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x007493D0 XB1.2.1 0x82640188 PC1.2 0x0090EA70 PC1.1 0x0072F720 PC1.0 0x0072F960 XB1.0 ?.
void NiParticleSystem::UpdateSystem(NiTime fTime)
{
    if (GetParallelParticleUpdateEnabled() &&
        IsParallelParticleUpdateActive() &&
        m_spModelData->GetBound().m_fRadius > 0.0f &&
        GetCurrentThreadId() == NiParticleSystem::iMainThreadID)
    {

        NiPSysUpdateTask* pkTask = NiPSysUpdateTask::GetFreeObject();
        if (pkTask)
        {
            pkTask->Init(this, fTime);
            if (NiParallelUpdateTaskManager::ms_pkManager->AddTask(pkTask,
                NiTaskManager::IMMEDIATE))
            {
                return;
            }

            // Failed to add task, clean up task and fall through
            pkTask->Clear();
        }
    }

    Do_UpdateSystem(fTime);
}

// Name & args & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x007498F0 XB1.2.1 0x826409E8 PC1.2 0x0090EF00 PC1.1 0x0072FD00 PC1.0 0x0072FF10 XB1.0 ?.
void NiParticleSystem::Do_UpdateSystem(NiTime fTime)
{
    ((void)0);

    // Get particle data.
    NiPSysData* pkData = NiSmartPointerCast(NiPSysData, m_spModelData);

    // Actually add any particles that were created by modifiers last frame.
    pkData->ResolveAddedParticles();

    // Reset particle system if the last time is greater than the current
    // time.
    if (m_bResetSystem || m_fLastTime > fTime)
    {
        PerformSystemReset();
        m_bResetSystem = false;
    }

    // Initialize the last time.
    if (m_fLastTime == -NI_INFINITY)
    {
        m_fLastTime = fTime;
    }

    // Update modifiers.
    NiTListIterator kIter = m_kModifierList.GetHeadPos();
    while (kIter)
    {
        NiPSysModifier* pkModifier = m_kModifierList.GetNext(kIter);
        pkModifier->UpdateModifier(fTime, pkData);

        ((void)0);
    }

    // Mark geometry as changed.
    pkData->MarkAsChanged(NiGeometryData::VERTEX_MASK |
        NiGeometryData::NORMAL_MASK | NiGeometryData::COLOR_MASK);

    m_fLastTime = fTime;

    ((void)0);
}

// Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x00749470 XB1.2.1 0x82640668 PC1.2 0x0090EB10 PC1.1 0x0072F7B0 PC1.0 0x0072F9F0 XB1.0 ?.
void NiParticleSystem::PerformSystemReset()
{
    // Remove all particles in system and reset the last time.
    NiPSysData* pkData = NiSmartPointerCast(NiPSysData, m_spModelData);
    pkData->ClearAllParticles();
    m_fLastTime = -NI_INFINITY;

    // Notify modifiers of reset.
    NiTListIterator kIter = m_kModifierList.GetHeadPos();
    while (kIter)
    {
        NiPSysModifier* pkModifier = m_kModifierList.GetNext(kIter);
        pkModifier->HandleReset();
    }

    // Notify modifier controllers of reset.
    NiTimeController* pkCtlr = m_spControllers;
    while (pkCtlr)
    {
        NiPSysModifierCtlr* pkModifierCtlr = (NiPSysModifierCtlr*)(NiObject::IsKindOf(&NiPSysModifierCtlr::ms_RTTI, pkCtlr) ? pkCtlr : 0);
        if (pkModifierCtlr)
        {
            pkModifierCtlr->HandleReset();
        }

        pkCtlr = pkCtlr->GetNext();
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiPSysData::IsKindOf; +&; +::ms_RTTI).
// FUNCTION PC1.2.1 0x00749510 XB1.2.1 0x82640288 PC1.2 0x0090EBB0 PC1.1 0x0072F840 PC1.0 0x0072FA80 XB1.0 ?.
void NiParticleSystem::InitializeNewParticle(UInt16 usNewParticle)
{
    // Get the data object.
    assert(NiPSysData::IsKindOf(&NiPSysData::ms_RTTI, m_spModelData));
    NiPSysData* pkData = NiSmartPointerCast(NiPSysData, m_spModelData);

    // Initialize new particle with modifiers.
    NiTListIterator kIter = m_kModifierList.GetHeadPos();
    while (kIter)
    {
        NiPSysModifier* pkModifier = m_kModifierList.GetNext(kIter);
        pkModifier->Initialize(pkData, usNewParticle);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00749310 XB1.2.1 0x82640118 PC1.2 0x0090E9B0 PC1.1 0x0072F5B0 PC1.0 0x0072F860 XB1.0 ?.
void NiParticleSystem::UpdateWorldData()
{
    NiParticles::UpdateWorldData();

    if (m_bWorldSpace)
    {
        m_kWorld.m_Translate = NiPoint3::ZERO;
        m_kWorld.m_Rotate = NiMatrix3::IDENTITY;
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00749550 XB1.2.1 0x82640348 PC1.2 0x0090EBF0 PC1.1 0x0072F870 PC1.0 0x0072FAB0 XB1.0 ?.
void NiParticleSystem::UpdateWorldBound()
{
    NiParticles::UpdateWorldBound();

    if (m_bWorldSpace)
    {
        m_kWorldBound = m_spModelData->GetBound();
        m_kWorldBound.SetCenterAndRadius(m_kWorld.m_fScale *
            m_kWorldBound.GetCenter(), m_kWorld.m_fScale *
            m_kWorldBound.GetRadius());
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00749360 XB1.2.1 0x826403F8 PC1.2 0x0090EA00 PC1.1 0x0072F600 PC1.0 0x0072F8B0 XB1.0 ?.
void NiParticleSystem::SetSelectiveUpdateFlags(bool& bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool& bRigid)
{
    bSelectiveUpdate = true;
    bSelectiveUpdateTransforms = true;
    bRigid = false;
    SetSelectiveUpdate(bSelectiveUpdate);
    SetSelectiveUpdateTransforms(bSelectiveUpdateTransforms);
    SetSelectiveUpdatePropertyControllers(true);
    SetSelectiveUpdateRigid(bRigid);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007495E0 XB1.2.1 0x82640460 PC1.2 0x0090EC80 PC1.1 0x0072F900 PC1.0 0x0072FB40 XB1.0 ?.
void NiParticleSystem::ProcessClone(NiCloningProcess& kCloning)
{
    NiParticles::ProcessClone(kCloning);

    NiObject* pkClone;
    bool bCloned = kCloning.m_pkCloneMap->GetAt(this, pkClone);
    assert(bCloned);
    NiParticleSystem* pkDest = (NiParticleSystem*) pkClone;

    NiTMapIterator kMapIter = m_kNameToModifierMap.GetFirstPos();
    while (kMapIter)
    {
        const char* pcName;
        NiPSysModifier* pkModifier;
        m_kNameToModifierMap.GetNext(kMapIter, pcName, pkModifier);

        bCloned = kCloning.m_pkCloneMap->GetAt(pkModifier, pkClone);
        assert(bCloned);

        pkDest->m_kNameToModifierMap.SetAt(pcName,
            (NiPSysModifier*) pkClone);
    }

    NiTListIterator kListIter = m_kModifierList.GetHeadPos();
    while (kListIter)
    {
        NiPSysModifier* pkModifier = m_kModifierList.GetNext(kListIter);
        pkModifier->ProcessClone(kCloning);
    }

    m_spModelData->ProcessClone(kCloning);
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00749D70 XB1.2.1 0x82640FA0 PC1.2 0x0090F3E0 PC1.1 0x00730090 PC1.0 0x007302A0 XB1.0 ?.
void NiParticleSystem::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiParticles::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiParticleSystem::ms_RTTI.GetName()));
    pkStrings->Add(NiGetViewerString("World Space", m_bWorldSpace));
    pkStrings->Add(ViewerStringUInt("NumMods", m_kModifierList.GetSize()));
    pkStrings->Add(ViewerStringUShort("NumParticles",
        GetNumParticles()));
    pkStrings->Add(ViewerStringUShort("MaxParticles",
        GetMaxNumParticles()));
}

// FUNCTION PC1.2.1 0x0074ECF0 XB1.2.1 0x82648A98 PC1.2 0x0090F550 PC1.1 0x00730220 PC1.0 0x00730430 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00749FE0 XB1.2.1 0x82641228 PC1.2 0x0090F6A0 PC1.1 0x00730360 PC1.0 0x00730570 XB1.0 ?.
NiObject* NiParticleSystem::CreateObject()
{
    return new NiParticleSystem;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x007C6A20 XB1.2.1 0x82640970 PC1.2 0x007D5500 PC1.1 0x008655B0 PC1.0 0x00506FE0 XB1.0 ?.
NiTListBase<NiTPointerAllocator<unsigned int>, NiPointer<NiPSysModifier> >::Node*
NiTPointerListBase<NiTPointerAllocator<unsigned int>, NiPointer<NiPSysModifier> >::InsertBefore(
    Node* node, const NiPointer<NiPSysModifier>& modifier)
{
    Node* pkNew = (Node*)NewItem();
    pkNew->m_pkData = modifier;
    pkNew->m_pkNext = node;
    pkNew->m_pkPrev = node->m_pkPrev;
    if (node->m_pkPrev)
        node->m_pkPrev->m_pkNext = pkNew;
    else
        m_pkHead = pkNew;
    node->m_pkPrev = pkNew;
    m_uiCount++;
    return pkNew;
}

typedef NiTPointerListBase<NiTPointerAllocator<unsigned int>, NiPointer<NiPSysModifier> > NiPSysModifierListBase;

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x004F0F60 XB1.2.1 ? PC1.2 F0x008A2AF0 PC1.1 F0x0085B0D0 PC1.0 F0x004F1FE0 XB1.0 ?.
void* NiPSysModifierListBase::NewItem()
{
    return ((NiTPointerAllocator<unsigned int>*)&m_uiCount)->Allocate();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x007C3190 XB1.2.1 ? PC1.2 F0x006B90A0 PC1.1 F0x0086C870 PC1.0 F0x0086A430 XB1.0 ?.
void NiPSysModifierListBase::DeleteItem(void* item)
{
    Node* node = static_cast<Node*>(item);
    node->m_pkData = 0;
    ((NiTPointerAllocator<unsigned int>*)&m_uiCount)->Deallocate(node);
}

// Name src: inferred.
// FUNCTION PC1.2.1 F0x00573880 XB1.2.1 ? PC1.2 F0x0057D1F0 PC1.1 F0x00570F30 PC1.0 F0x00564B40 XB1.0 ?.
void NiTListBase<NiTPointerAllocator<unsigned int>, NiPointer<NiPSysModifier> >::FreeAllNodes()
{
    Node* current = m_pkHead;
    while (current)
    {
        Node* item = current;
        current = current->m_pkNext;
        DeleteItem(item);
    }
    m_uiCount = 0;
    m_pkHead = 0;
    m_pkTail = 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0072FCB0 PC1.0 0x0072FEC0 XB1.0 ?.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007498C0 XB1.2.1 ? PC1.2 0x0090EED0 PC1.1 0x0072FCD0 PC1.0 0x0072FEE0 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00749D10 XB1.2.1 ? PC1.2 0x0090F380 PC1.1 0x0072FC70 PC1.0 0x0072FE80 XB1.0 ?.
template class NiTPointerMap<char const *,NiPSysModifier *>;

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00749890 XB1.2.1 ? PC1.2 0x0090EEA0 PC1.1 0x0072FC30 PC1.0 0x0072FE40 XB1.0 ?.
template class NiTStringPointerMap<NiPSysModifier * >;

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00749D50 XB1.2.1 ? PC1.2 0x0090F3C0 PC1.1 0x007A7750 PC1.0 0x007A8760 XB1.0 ?.
template class NiTStringTemplateMap<NiTPointerMap<char const *, NiPSysModifier * >, NiPSysModifier * >;

template class NiTStringPointerMap<NiPSysModifier * >;

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x004954B0 XB1.2.1 ? PC1.2 0x004953C0 PC1.1 0x0048D970 PC1.0 0x0048DD20 XB1.0 ?.
extern NiPSysModifier* (NiParticleSystem::* const g_pfnNiParticleSystemGetModifierAt)(unsigned int);
NiPSysModifier* (NiParticleSystem::* const g_pfnNiParticleSystemGetModifierAt)(unsigned int) = &NiParticleSystem::GetModifierAt;


// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x007226F0 XB1.2.1 ? PC1.2 F0x008EE010 PC1.1 F0x0072F550 PC1.0 F0x0072F800 XB1.0 ?.
void NiParticleSystem::SetModelData(NiGeometryData* pkModelData)
{
    NiParticles::SetModelData(pkModelData);
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiParticleSystem::FindMinBeginKeyTimeRecursive(NiAVObject* pkObject,
    float& fMinTime)
{
    if (NiParticleSystem::IsKindOf(&NiParticleSystem::ms_RTTI, pkObject))
    {
        NiTimeController* pkCtlr = pkObject->GetControllers();
        while(pkCtlr)
        {
            if (NiPSysModifierCtlr::IsKindOf(&NiPSysModifierCtlr::ms_RTTI, pkCtlr) &&
                pkCtlr->GetBeginKeyTime() < fMinTime)
            {
                fMinTime = pkCtlr->GetBeginKeyTime();
            }

            pkCtlr = pkCtlr->GetNext();
        }
    }
    else if (NiNode::IsKindOf(&NiNode::ms_RTTI, pkObject))
    {
        NiNode* pkNode = (NiNode*) pkObject;
        for (unsigned int ui = 0; ui < pkNode->GetArrayCount(); ui++)
        {
            NiAVObject* pkChild = pkNode->GetAt(ui);
            if (pkChild)
            {
                FindMinBeginKeyTimeRecursive(pkChild, fMinTime);
            }
        }
    }
}

// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x007301F0 PC1.0 0x00730400 XB1.0 ?.
