// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiParticleMeshes.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiParticleMeshes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiParticleMeshesData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiParticles.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <math.h>

// INIT PC1.2.1 0x00A0A730 XB1.2.1 ? PC1.2 0x00A067D0 PC1.1 0x009EA890 PC1.0 0x009D9240 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B401E4 XB1.2.1 0x82A85A68 PC1.2 0x00BA5108 PC1.1 0x00B671BC PC1.0 0x00B4D534 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiParticleMeshes, NiParticles);

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiParticleMeshes::NiParticleMeshes()
{
    m_bUpdateControllers = true;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiParticleMeshes::CopyMembers(NiParticleMeshes* pkDest, NiCloningProcess& kCloning)
{
    NiParticles::CopyMembers(pkDest, kCloning);
}

// Name & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00740720 XB1.2.1 0x8263B548 PC1.2 0x0090CAC0 PC1.1 0x007E5F80 PC1.0 0x007E5DA0 XB1.0 ?.
void NiParticleMeshes::UpdateWorldData()
{
    NiParticles::UpdateWorldData();
    NiParticleMeshesData* pkData =
        static_cast<NiParticleMeshesData*>(m_spModelData.m_pObject);
    NiNode* pkParticlesContainer = pkData->GetContainerNode();
    pkData->UpdateParticles();
    pkParticlesContainer->SetRotate(m_kWorld.m_Rotate);
    pkParticlesContainer->SetTranslate(m_kWorld.m_Translate);
    pkParticlesContainer->m_kLocal.m_fScale =
        static_cast<float>(fabs(m_kWorld.m_fScale));
    pkParticlesContainer->UpdateDownwardPass(m_fTime, false);
    if (pkData->GetNeedPropertyEffectUpdate())
    {
        UpdateProperties();
        UpdateEffects();
        pkData->SetNeedPropertyEffectUpdate(false);
    }
}

// Name src: Gamebryo 2.3.0.1. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00740630 XB1.2.1 0x8263B440 PC1.2 0x0090CA00 PC1.1 0x007E5E90 PC1.0 0x007E5D00 XB1.0 ?.
void NiParticleMeshes::UpdateDownwardPass(NiTime fTime, bool bUpdateControllers)
{
    m_fTime = fTime;
    m_bUpdateControllers = bUpdateControllers;
    NiParticles::UpdateDownwardPass(fTime, bUpdateControllers);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00740660 XB1.2.1 0x8263B450 PC1.2 0x0090CA30 PC1.1 0x007E5EB0 PC1.0 0x007E5D20 XB1.0 ?.
void NiParticleMeshes::UpdateSelectedDownwardPass(NiTime fTime)
{
    // NOTE: When changing UpdateDownwardPass, UpdateSelectedDownwardPass,
    // or UpdateRigidDownwardPass, remember to make equivalent changes
    // the all of these functions.

    m_fTime = fTime;

    NiParticles::UpdateSelectedDownwardPass(fTime);

}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x00740660 XB1.2.1 ? PC1.2 F0x0090CA30 PC1.1 F0x007E5EB0 PC1.0 F0x007E5D20 XB1.0 ?.
void NiParticleMeshes::UpdateRigidDownwardPass(NiTime fTime)
{
    m_fTime = fTime;

    NiParticles::UpdateRigidDownwardPass(fTime);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007407C0 XB1.2.1 0x8263B5F0 PC1.2 0x0090CB60 PC1.1 0x007E6010 PC1.0 0x007E5E30 XB1.0 ?.
void NiParticleMeshes::SetSelectiveUpdateFlags(bool& bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool& bRigid)
{
    NiGeometry::SetSelectiveUpdateFlags(bSelectiveUpdate, 
        true, bRigid);

    NiNode* pkParticlesContainer = 
        (NiSmartPointerCast(NiParticleMeshesData,m_spModelData))->
        GetContainerNode();

    pkParticlesContainer->SetSelectiveUpdateFlags(bSelectiveUpdate, 
        true, bRigid);

    bRigid = false;
    pkParticlesContainer->SetSelectiveUpdateRigid(bRigid);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00740800 XB1.2.1 0x8263B658 PC1.2 0x0090CBA0 PC1.1 0x007E6050 PC1.0 0x007E5E70 XB1.0 ?.
void NiParticleMeshes::UpdatePropertiesDownward(NiPropertyState* pkParentState)
{
    NiParticles::UpdatePropertiesDownward(pkParentState);

    NiNode* pkParticlesContainer = 
        (NiSmartPointerCast(NiParticleMeshesData,m_spModelData))->
        GetContainerNode();

    pkParticlesContainer->UpdatePropertiesDownward(m_spPropertyState);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00740830 XB1.2.1 0x8263B6A0 PC1.2 0x0090CBD0 PC1.1 0x007E6080 PC1.0 0x007E5EA0 XB1.0 ?.
void NiParticleMeshes::UpdateEffectsDownward(NiDynamicEffectState* pkParentState)
{
    NiParticles::UpdateEffectsDownward(pkParentState);

    NiNode* pkParticlesContainer = 
        (NiSmartPointerCast(NiParticleMeshesData,m_spModelData))->
        GetContainerNode();

    pkParticlesContainer->UpdateEffectsDownward(m_spEffectState);
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00740860 XB1.2.1 0x8263B6E8 PC1.2 0x0090CC00 PC1.1 0x007E60B0 PC1.0 0x007E5ED0 XB1.0 ?.
void NiParticleMeshes::OnVisible(NiCullingProcess& kCuller)
{
    NiNode* pkParticlesContainer =
        static_cast<NiParticleMeshesData*>(m_spModelData.m_pObject)->
        GetContainerNode();
    pkParticlesContainer->OnVisible(kCuller);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00740870 XB1.2.1 0x8263B700 PC1.2 0x0090CC10 PC1.1 0x007E60C0 PC1.0 0x007E5EE0 XB1.0 ?.
void NiParticleMeshes::PurgeRendererData(NiRenderer* pkRenderer)
{
    NiParticles::PurgeRendererData(pkRenderer);

    NiParticleMeshesData* pkPMData = 
        NiSmartPointerCast(NiParticleMeshesData, m_spModelData);

    if (pkPMData && pkPMData->GetContainerNode())
        pkPMData->GetContainerNode()->PurgeRendererData(pkRenderer);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007408A0 XB1.2.1 0x8263B4E0 PC1.2 0x0090CC40 PC1.1 0x007E60F0 PC1.0 0x007E5F10 XB1.0 ?.
NiObject* NiParticleMeshes::CreateClone(NiCloningProcess& kCloning)
{
    NiParticleMeshes* pkParticles = new NiParticleMeshes;
    CopyMembers(pkParticles, kCloning);
    return pkParticles;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiParticleMeshes::~NiParticleMeshes()
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00740680 XB1.2.1 0x8263B458 PC1.2 0x0090CA50 PC1.1 0x007E5EC0 PC1.0 0x007E5D30 XB1.0 ?.
NiObject* NiParticleMeshes::CreateObject()
{
    return new NiParticleMeshes;
}

// Name src: EXE. Args src: OR PDB. Body src: Gamebryo 1.2.2.6 (m_RTTI -> ms_RTTI).
// FUNCTION PC1.2.1 0x00740930 XB1.2.1 0x8263B768 PC1.2 0x0090CCD0 PC1.1 0x007E6170 PC1.0 0x007E5F90 XB1.0 ?.
void NiParticleMeshes::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiParticles::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiParticles::ms_RTTI.GetName()));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00719AA0 XB1.2.1 ? PC1.2 F0x008E54C0 PC1.1 F0x007E5F20 PC1.0 F0x0072C050 XB1.0 ?.
void NiParticleMeshes::LoadBinary(NiStream& kStream)
{
    NiParticles::LoadBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00719AB0 XB1.2.1 ? PC1.2 F0x008E2F50 PC1.1 F0x007E5F30 PC1.0 F0x0072C060 XB1.0 ?.
void NiParticleMeshes::LinkObject(NiStream& kStream)
{
    NiParticles::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00719AC0 XB1.2.1 ? PC1.2 F0x008E2F60 PC1.1 F0x007E5F40 PC1.0 F0x0072C070 XB1.0 ?.
bool NiParticleMeshes::RegisterStreamables(NiStream& kStream)
{
    return NiParticles::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00717620 XB1.2.1 ? PC1.2 F0x008E54D0 PC1.1 F0x007E5F50 PC1.0 F0x0072C080 XB1.0 ?.
void NiParticleMeshes::SaveBinary(NiStream& kStream)
{
    NiParticles::SaveBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x007406F0 XB1.2.1 ? PC1.2 F0x008E2F70 PC1.1 F0x007E5F60 PC1.0 F0x0072C090 XB1.0 ?.
bool NiParticleMeshes::IsEqual(NiObject* pkObject)
{
    return NiParticles::IsEqual(pkObject);
}

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 ? PC1.0 0x007E5D90 XB1.0 ?.
