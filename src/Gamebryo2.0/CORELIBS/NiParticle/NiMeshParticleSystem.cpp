// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiMeshParticleSystem.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCullingProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShaderFactory.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShader.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiMeshParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiMeshPSysData.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysMeshEmitter.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysMeshUpdateModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysUpdateCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiMessageBox.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "Types.h"

// INIT PC1.2.1 0x00A0B690 XB1.2.1 ? PC1.2 0x00A076B0 PC1.1 0x009DEA90 PC1.0 0x009CD440 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40B1C XB1.2.1 0x82A860CC PC1.2 0x00BA54A0 PC1.1 0x00B63850 PC1.0 0x00B49BD0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiMeshParticleSystem, NiParticleSystem);

// FUNCTION PC1.2.1 F0x0074ECF0 XB1.2.1 ? PC1.2 F0x0090F550 PC1.1 F0x00730220 PC1.0 F0x00730430 XB1.0 ?.
NiMeshParticleSystem::NiMeshParticleSystem() throw()
    : m_fTime(0.0f), m_bUpdateControllers(true)
{
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0074E790 XB1.2.1 0x82648318 PC1.2 0x00913C60 PC1.1 0x00763B00 PC1.0 0x00763C40 XB1.0 ?.
void NiMeshParticleSystem::SetModelData(NiGeometryData* pkModelData)
{
    // The model data must be of type NiMeshPSysData.
    assert(NiMeshPSysData::IsKindOf(&NiMeshPSysData::ms_RTTI, pkModelData));
    NiParticleSystem::SetModelData(pkModelData);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiPSysUpdateCtlr::IsKindOf; +&; +::ms_RTTI).
// FUNCTION PC1.2.1 0x0074E8B0 XB1.2.1 0x82648450 PC1.2 0x00913D80 PC1.1 0x00763C10 PC1.0 0x00763D50 XB1.0 ?.
void NiMeshParticleSystem::UpdateDownwardPass(NiTime fTime, bool bUpdateControllers)
{
    NiPSysUpdateCtlr* pkUpdateController = NULL;

    if (bUpdateControllers)
    {
        // Update the Proprety Controllers
        NiTListIterator kPos = m_kPropertyList.GetHeadPos();
        while (kPos)
        {
            NiProperty* pkProperty = m_kPropertyList.GetNext(kPos);
            if (pkProperty && pkProperty->GetControllers())
                pkProperty->Update(fTime);
        }

        // Update all of the controllers except the update controller
        NiTimeController* pkControl = GetControllers();
        for (/**/; pkControl; pkControl = pkControl->GetNext())
        {
            if (NiPSysUpdateCtlr::IsKindOf(&NiPSysUpdateCtlr::ms_RTTI, pkControl))
                pkUpdateController = (NiPSysUpdateCtlr*)pkControl;
            else
                pkControl->Update(fTime);
        }

        // Only Update the World Location of the Particle System. It is going to 
        // be used by the modifiers etc
        UpdateWorldData();

        // Call the Update Controller for the Particle System
        if (pkUpdateController)
        {
            pkUpdateController->Update(fTime);
        }
    }
    else
    {
        // Only Update the World Location of the Particle System. It is going to 
        // be used by the modifiers etc
        UpdateWorldData();
    }

    // Update the World Bounds
    UpdateWorldBound();

    m_fTime = fTime;
    m_bUpdateControllers = bUpdateControllers;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074E7A0 XB1.2.1 0x82648320 PC1.2 0x00913C70 PC1.1 0x00763B10 PC1.0 0x00763C50 XB1.0 ?.
void NiMeshParticleSystem::UpdateSelectedDownwardPass(NiTime fTime)
{
    NiParticleSystem::UpdateSelectedDownwardPass(fTime);

    m_fTime = fTime;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiMeshParticleSystem::UpdateRigidDownwardPass(NiTime fTime)
{
    NiParticleSystem::UpdateRigidDownwardPass(fTime);
    m_fTime = fTime;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiMeshPSysData::IsKindOf; +&; +::ms_RTTI).
// FUNCTION PC1.2.1 0x0074E980 XB1.2.1 0x826485A0 PC1.2 0x00913E50 PC1.1 0x00763CC0 PC1.0 0x00763E00 XB1.0 ?.
void NiMeshParticleSystem::UpdatePropertiesDownward(NiPropertyState* pkParentState)
{
    NiParticleSystem::UpdatePropertiesDownward(pkParentState);

    assert(NiMeshPSysData::IsKindOf(&NiMeshPSysData::ms_RTTI, m_spModelData));
    NiMeshPSysData* pkData = NiSmartPointerCast(NiMeshPSysData,
        m_spModelData);

    pkData->GetContainerNode()->UpdatePropertiesDownward(
        m_spPropertyState);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiMeshPSysData::IsKindOf; +&; +::ms_RTTI).
// FUNCTION PC1.2.1 0x0074E9B0 XB1.2.1 0x826485E8 PC1.2 0x00913E80 PC1.1 0x00763CF0 PC1.0 0x00763E30 XB1.0 ?.
void NiMeshParticleSystem::UpdateEffectsDownward(NiDynamicEffectState* pkParentState)
{
    NiParticleSystem::UpdateEffectsDownward(pkParentState);

    assert(NiMeshPSysData::IsKindOf(&NiMeshPSysData::ms_RTTI, m_spModelData));
    NiMeshPSysData* pkData = NiSmartPointerCast(NiMeshPSysData,
        m_spModelData);

    pkData->GetContainerNode()->UpdateEffectsDownward(m_spEffectState);
}

// Name & args & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0074E9E0 XB1.2.1 0x82648630 PC1.2 0x00913EB0 PC1.1 0x00763D20 PC1.0 0x00763E60 XB1.0 ?.
void NiMeshParticleSystem::OnVisible(NiCullingProcess& kCuller)
{
    assert(NiMeshPSysData::IsKindOf(&NiMeshPSysData::ms_RTTI, m_spModelData));
    NiMeshPSysData* pkData = NiSmartPointerCast(NiMeshPSysData,
        m_spModelData);

    pkData->GetContainerNode()->OnVisible(kCuller);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiMeshPSysData::IsKindOf; +&; +::ms_RTTI).
// FUNCTION PC1.2.1 0x0074E9F0 XB1.2.1 0x82648648 PC1.2 0x00913EC0 PC1.1 0x00763D30 PC1.0 0x00763E70 XB1.0 ?.
void NiMeshParticleSystem::SetSelectiveUpdateFlags(bool& bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool& bRigid)
{
    NiParticleSystem::SetSelectiveUpdateFlags(bSelectiveUpdate, true,
        bRigid);

    assert(NiMeshPSysData::IsKindOf(&NiMeshPSysData::ms_RTTI, m_spModelData));
    NiMeshPSysData* pkData = NiSmartPointerCast(NiMeshPSysData,
        m_spModelData);

    pkData->GetContainerNode()->SetSelectiveUpdateFlags(bSelectiveUpdate,
        true, bRigid);

    bRigid = false;
    pkData->GetContainerNode()->SetSelectiveUpdateRigid(bRigid);
}

// Name & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0074EA30 XB1.2.1 0x826486B0 PC1.2 0x00913F00 PC1.1 0x00763D70 PC1.0 0x00763EB0 XB1.0 ?.
void NiMeshParticleSystem::UpdateWorldData()
{
    NiParticleSystem::UpdateWorldData();
    NiMeshPSysData* pkData =
        static_cast<NiMeshPSysData*>(m_spModelData.m_pObject);
    pkData->GetContainerNode()->m_kLocal.m_Rotate =
        m_kWorld.m_Rotate;
    pkData->GetContainerNode()->m_kLocal.m_Translate =
        m_kWorld.m_Translate;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    pkData->GetContainerNode()->m_kLocal.m_fScale =
        static_cast<float>(fabs(m_kWorld.m_fScale));
    pkData->GetContainerNode()->UpdateWorldData();
#else
    NiNode* container = pkData->GetContainerNode();
    container->m_kLocal.m_fScale =
        static_cast<float>(fabs(m_kWorld.m_fScale));
    container->UpdateWorldData();
#endif
}

// Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiMeshPSysData::IsKindOf; +&; +::ms_RTTI).
// FUNCTION PC1.2.1 0x0074EAA0 XB1.2.1 0x82648740 PC1.2 0x00913F70 PC1.1 0x00763DE0 PC1.0 0x00763F20 XB1.0 ?.
void NiMeshParticleSystem::UpdateWorldBound()
{
    NiParticleSystem::UpdateWorldBound();

    assert(NiMeshPSysData::IsKindOf(&NiMeshPSysData::ms_RTTI, m_spModelData));
    NiMeshPSysData* pkData = NiSmartPointerCast(NiMeshPSysData,
        m_spModelData);

    m_kWorldBound = pkData->GetContainerNode()->GetWorldBound();
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0074EAD0 XB1.2.1 0x826487B0 PC1.2 0x00913FA0 PC1.1 0x00763E20 PC1.0 0x00763F60 XB1.0 ?.
void NiMeshParticleSystem::PurgeRendererData(NiRenderer* pkRenderer)
{
    NiParticleSystem::PurgeRendererData(pkRenderer);

    assert(NiMeshPSysData::IsKindOf(&NiMeshPSysData::ms_RTTI, m_spModelData));
    NiMeshPSysData* pkData = NiSmartPointerCast(NiMeshPSysData,
        m_spModelData);

    if (pkData && pkData->GetContainerNode())
        pkData->GetContainerNode()->PurgeRendererData(pkRenderer);

    // Purge any meshes on mesh-related modifiers
    NiTListIterator kIter = m_kModifierList.GetHeadPos();
    while (kIter)
    {
        NiPSysModifier* pkModifier = m_kModifierList.GetNext(kIter);

        // This should be in a "virtual NiPSysModifier::PurgeRendererData"
        if (NiPSysMeshEmitter::IsKindOf(&NiPSysMeshEmitter::ms_RTTI, pkModifier))
        {
            NiPSysMeshEmitter* pkPSME = (NiPSysMeshEmitter*)pkModifier;
                NiGeometry* GetGeometryEmitter(unsigned int uiWhichEmitter);
            unsigned int uiNumGeoms = pkPSME->GetGeometryEmitterCount();
            for (unsigned int i = 0; i < uiNumGeoms; i++)
            {
                NiGeometry* pkGeom = pkPSME->GetGeometryEmitter(i);
                if (pkGeom)
                    pkGeom->PurgeRendererData(pkRenderer);
            }
        }
        else if (NiPSysMeshUpdateModifier::IsKindOf(&NiPSysMeshUpdateModifier::ms_RTTI, pkModifier))
        {
            NiPSysMeshUpdateModifier* pkPSMUM = 
                (NiPSysMeshUpdateModifier*)pkModifier;
            unsigned int uiNumGeoms = pkPSMUM->GetMeshCount();
            for (unsigned int i = 0; i < uiNumGeoms; i++)
            {
                NiAVObject* pkMesh = pkPSMUM->GetMeshAt(i);
                if (pkMesh)
                    pkMesh->PurgeRendererData(pkRenderer);
            }
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074EC40 XB1.2.1 0x82648928 PC1.2 0x00914110 PC1.1 0x00763F80 PC1.0 0x007640C0 XB1.0 ?.
NiObject* NiMeshParticleSystem::CreateClone(NiCloningProcess& kCloning)
{
    NiMeshParticleSystem* pkClone = new NiMeshParticleSystem;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiMeshParticleSystem::CopyMembers(NiMeshParticleSystem* destination,
    NiCloningProcess& cloning)
{
    NiParticleSystem::CopyMembers(destination, cloning);
    destination->m_fTime = m_fTime;
    destination->m_bUpdateControllers = m_bUpdateControllers;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074ECB0 XB1.2.1 0x826489A8 PC1.2 0x00914180 PC1.1 0x00763FF0 PC1.0 0x00764130 XB1.0 ?.
NiObject* NiMeshParticleSystem::CreateObject()
{
    return new NiMeshParticleSystem;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x0074E7C0 XB1.2.1 0x82648380 PC1.2 0x00913C90 PC1.1 0x00763B30 PC1.0 0x00763C70 XB1.0 ?.
void NiMeshParticleSystem::LoadBinary(NiStream& kStream)
{
    const char* pname = kStream.GetFileName();
    if (!pname ||
        (_stricmp(pname, "Meshes\\Sky\\RainHeavy.NIF") != 0 &&
        _stricmp(pname, "Meshes\\Sky\\RainLight.NIF") != 0))
    {
        char string[260];
        const char* pdude = kStream.m_BSStreamHeader.pAuthor[0] ?
            kStream.m_BSStreamHeader.pAuthor : "Please";
        sprintf(string,
            "File %s contains a mesh particle system! %s remove it.",
            pname, pdude);
        NiMessageBox(string, "Unsupported Object", 0);
    }
    NiParticleSystem::LoadBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074E870 XB1.2.1 0x82648360 PC1.2 0x00913D40 PC1.1 0x00763BD0 PC1.0 0x00763D10 XB1.0 ?.
void NiMeshParticleSystem::LinkObject(NiStream& kStream)
{
    NiParticleSystem::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074E880 XB1.2.1 0x82648368 PC1.2 0x00913D50 PC1.1 0x00763BE0 PC1.0 0x00763D20 XB1.0 ?.
bool NiMeshParticleSystem::RegisterStreamables(NiStream& kStream)
{
    return NiParticleSystem::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074E890 XB1.2.1 0x82648370 PC1.2 0x00913D60 PC1.1 0x00763BF0 PC1.0 0x00763D30 XB1.0 ?.
void NiMeshParticleSystem::SaveBinary(NiStream& kStream)
{
    NiParticleSystem::SaveBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074E8A0 XB1.2.1 0x82648378 PC1.2 0x00913D70 PC1.1 0x00763C00 PC1.0 0x00763D40 XB1.0 ?.
bool NiMeshParticleSystem::IsEqual(NiObject* pkObject)
{
    return NiParticleSystem::IsEqual(pkObject);
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0074EBE0 XB1.2.1 0x82648A20 PC1.2 0x009140B0 PC1.1 0x00764030 PC1.0 0x00764170 XB1.0 ?.
void NiMeshParticleSystem::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiParticleSystem::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiMeshParticleSystem::ms_RTTI.GetName()));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009DAE90 XB1.2.1 ? PC1.2 0x009DABB0 PC1.1 0x0099DFF0 PC1.0 0x0099B110 XB1.0 ?.

