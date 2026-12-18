// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysMeshUpdateModifier.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiMeshParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiMeshPSysData.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysData.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysMeshUpdateModifier.h"
#include <math.h>
#include <new>
#include "SDK/BSMemory/MemoryHeap.h"

// Name & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0074D790 XB1.2.1 0x82641B78 PC1.2 0x00912C70 PC1.1 0x00762C20 PC1.0 0x00762D50 XB1.0 ?.
template <>
inline NiPointer<NiAVObject> NiTArray<NiPointer<NiAVObject> >::RemoveEnd() throw()
{
    if (m_usSize == 0)
        return 0;
    m_usSize--;
    NiPointer<NiAVObject> element = m_pBase[m_usSize];
    m_pBase[m_usSize] = NiPointer<NiAVObject>(0);
    if (element != NiPointer<NiAVObject>(0))
        m_usESize--;
    return element;
}

// INIT PC1.2.1 0x00A0B370 XB1.2.1 ? PC1.2 0x00A07390 PC1.1 0x009DE770 PC1.0 0x009CD120 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40A28 XB1.2.1 0x82A8607C PC1.2 0x00BA53AC PC1.1 0x00B63780 PC1.0 0x00B49B00 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysMeshUpdateModifier, NiPSysModifier);

namespace
{

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAngleAxis(NiMatrix3& matrix, float angle, const NiPoint3& axis)
    {
        float sine = static_cast<float>(sin(angle));
        float cosine = static_cast<float>(cos(angle));
        float oneMinusCosine = 1.0f - cosine;
        matrix.SetEntry(0, 0, axis.x * axis.x * oneMinusCosine + cosine);
        matrix.SetEntry(0, 1, axis.x * axis.y * oneMinusCosine -
            axis.z * sine);
        matrix.SetEntry(0, 2, axis.x * axis.z * oneMinusCosine +
            axis.y * sine);
        matrix.SetEntry(1, 0, axis.y * axis.x * oneMinusCosine +
            axis.z * sine);
        matrix.SetEntry(1, 1, axis.y * axis.y * oneMinusCosine + cosine);
        matrix.SetEntry(1, 2, axis.y * axis.z * oneMinusCosine -
            axis.x * sine);
        matrix.SetEntry(2, 0, axis.z * axis.x * oneMinusCosine -
            axis.y * sine);
        matrix.SetEntry(2, 1, axis.z * axis.y * oneMinusCosine +
            axis.x * sine);
        matrix.SetEntry(2, 2, axis.z * axis.z * oneMinusCosine + cosine);
    }
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiPSysMeshUpdateModifier::NiPSysMeshUpdateModifier()
{
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0074D550 XB1.2.1 ? PC1.2 0x00912A30 PC1.1 0x00762A00 PC1.0 0x00762B30 XB1.0 ?.
void NiPSysMeshUpdateModifier::Update(NiTime fTime, NiPSysData* pkData)
{
    assert(NiMeshPSysData::IsKindOf(&NiMeshPSysData::ms_RTTI, pkData));
    NiMeshPSysData* pkMeshData = (NiMeshPSysData*) pkData;

    float* pfRotationAngles = pkData->GetRotationAngles();
    NiPoint3* pkRotationAxes = pkData->GetRotationAxes();
    for (UInt16 us = 0; us < pkData->GetNumParticles(); ++us)
    {
        NiParticleInfo* pkCurrentParticle = &pkData->GetParticleInfo()[us];
        NiAVObject* pkParticleMesh = pkMeshData->GetContainerNode()->GetAt(us);
        pkParticleMesh->SetTranslate(pkData->GetVertices()[us]);
        if (pfRotationAngles && pkRotationAxes)
        {
            NiMatrix3 kRotate;
            kRotate.MakeRotation(pfRotationAngles[us], pkRotationAxes[us].x, pkRotationAxes[us].y, pkRotationAxes[us].z);
            pkParticleMesh->SetRotate(kRotate);
        }
        float scale = pkData->GetSizes()[us] * pkData->GetRadii()[us];
        pkParticleMesh->SetScale(scale);
        pkParticleMesh->UpdateDownwardPass(pkCurrentParticle->m_fAge, true);
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPointer<NiAVObject> PullFromPool(NiMeshPSysData* pkMeshData, unsigned int uiGen)
{
    if (uiGen >= pkMeshData->m_kPools.GetSize())
        return 0;
    if (!pkMeshData->m_kPools.GetAt(uiGen))
        return 0;
    return pkMeshData->m_kPools.GetAt(uiGen)->RemoveEnd();
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0074D9E0 XB1.2.1 0x826424C8 PC1.2 0x00912EC0 PC1.1 0x00762E50 PC1.0 0x00762F80 XB1.0 ?.
void NiPSysMeshUpdateModifier::Initialize(NiPSysData* pkData, UInt16 usNewParticle)
{
    assert(NiMeshPSysData::IsKindOf(&NiMeshPSysData::ms_RTTI, pkData));
    NiMeshPSysData* pkMeshData = (NiMeshPSysData*) pkData;

    NiParticleInfo* pkCurrentParticle = &pkMeshData->GetParticleInfo()
        [usNewParticle];

    unsigned short usGen = pkCurrentParticle->m_usGeneration;
    if (usGen >= m_kMeshes.GetSize())
    {
        usGen = m_kMeshes.GetSize() - 1;
    }

    // Try to pull from the pool
    NiPointer<NiAVObject> spClonedMesh = PullFromPool(pkMeshData, usGen);

    if (!spClonedMesh)
        spClonedMesh = (NiAVObject*) m_kMeshes.GetAt(usGen)->Clone();

    spClonedMesh->SetAppCulled(true);
    NiTimeController::StartAnimations(spClonedMesh, 0.0f);
    pkMeshData->SetMeshAt(usNewParticle, spClonedMesh);

    spClonedMesh->UpdatePropertiesDownward(m_pkTarget->GetPropertyStateP());
    NiPointer<NiDynamicEffectState> spEffects = m_pkTarget->GetEffectState();
    spClonedMesh->UpdateEffectsDownward(spEffects);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074DDE0 XB1.2.1 0x82642868 PC1.2 0x009132C0 PC1.1 0x00763230 PC1.0 0x00763360 XB1.0 ?.
NiObject* NiPSysMeshUpdateModifier::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysMeshUpdateModifier* pkClone = new NiPSysMeshUpdateModifier;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074DB50 XB1.2.1 0x82642678 PC1.2 0x00913030 PC1.1 0x00762FC0 PC1.0 0x007630F0 XB1.0 ?.
void NiPSysMeshUpdateModifier::CopyMembers(NiPSysMeshUpdateModifier* pkDest, NiCloningProcess& kCloning)
{
    NiPSysModifier::CopyMembers(pkDest, kCloning);

    for (unsigned int ui = 0; ui < m_kMeshes.GetSize(); ui++)
    {
        NiAVObject* pkMesh = m_kMeshes.GetAt(ui);
        if (pkMesh)
        {
            NiAVObject* pkClone = (NiAVObject*) pkMesh->CreateClone(
                kCloning);
            assert(pkClone);
            pkDest->SetMeshAt(ui, pkClone);
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074D680 XB1.2.1 0x826419E8 PC1.2 0x00912B60 PC1.1 0x00762B10 PC1.0 0x00762C40 XB1.0 ?.
void NiPSysMeshUpdateModifier::ProcessClone(NiCloningProcess& kCloning)
{
    NiPSysModifier::ProcessClone(kCloning);

    for (unsigned int ui = 0; ui < m_kMeshes.GetSize(); ui++)
    {
        NiAVObject* pkMesh = m_kMeshes.GetAt(ui);
        if (pkMesh)
        {
            pkMesh->ProcessClone(kCloning);
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (ORDER_POSTPOSUPDATE -> 0x1964).
// FUNCTION PC1.2.1 0x0074D520 XB1.2.1 0x826419A0 PC1.2 0x00912A00 PC1.1 0x007629D0 PC1.0 0x00762B00 XB1.0 ?.
void NiPSysMeshUpdateModifier::LoadBinary(NiStream& kStream)
{
    NiPSysModifier::LoadBinary(kStream);
    m_uiOrder = 0x1964;
    kStream.ReadMultipleLinkIDs();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074DC20 XB1.2.1 0x82641E78 PC1.2 0x00913100 PC1.1 0x00763080 PC1.0 0x007631B0 XB1.0 ?.
void NiPSysMeshUpdateModifier::LinkObject(NiStream& kStream)
{
    NiPSysModifier::LinkObject(kStream);

    unsigned int uiSize = kStream.GetNumberOfLinkIDs();
    m_kMeshes.SetSize(uiSize);
    for (unsigned int ui = 0; ui < uiSize; ui++)
    {
        NiAVObject* pkMesh = (NiAVObject*) kStream.GetObjectFromLinkID();
        m_kMeshes.SetAt(ui, pkMesh);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074D6C0 XB1.2.1 0x82641A58 PC1.2 0x00912BA0 PC1.1 0x00762B50 PC1.0 0x00762C80 XB1.0 ?.
bool NiPSysMeshUpdateModifier::RegisterStreamables(NiStream& kStream)
{
    if (!NiPSysModifier::RegisterStreamables(kStream))
    {
        return false;
    }

    for (unsigned int ui = 0; ui < m_kMeshes.GetSize(); ui++)
    {
        NiAVObject* pkMesh = m_kMeshes.GetAt(ui);
        if (pkMesh)
        {
            pkMesh->RegisterStreamables(kStream);
        }
    }

    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074DCB0 XB1.2.1 0x82641F60 PC1.2 0x00913190 PC1.1 0x00763110 PC1.0 0x00763240 XB1.0 ?.
void NiPSysMeshUpdateModifier::SaveBinary(NiStream& kStream)
{
    NiPSysModifier::SaveBinary(kStream);

    unsigned int uiSize = m_kMeshes.GetSize();
    NiStreamSaveBinary(kStream, uiSize);
    for (unsigned int ui = 0; ui < uiSize; ui++)
    {
        NiAVObject* pkMesh = m_kMeshes.GetAt(ui);
        kStream.SaveLinkID(pkMesh);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074D710 XB1.2.1 0x82641FF8 PC1.2 0x00912BF0 PC1.1 0x00762BA0 PC1.0 0x00762CD0 XB1.0 ?.
bool NiPSysMeshUpdateModifier::IsEqual(NiObject* pkObject)
{
    if (!NiPSysModifier::IsEqual(pkObject))
    {
        return false;
    }

    NiPSysMeshUpdateModifier* pkDest = (NiPSysMeshUpdateModifier*) pkObject;

    if (m_kMeshes.GetSize() != pkDest->m_kMeshes.GetSize())
    {
        return false;
    }

    for (unsigned int ui = 0; ui < m_kMeshes.GetSize(); ui++)
    {
        NiAVObject* pkMesh1 = m_kMeshes.GetAt(ui);
        NiAVObject* pkMesh2 = pkDest->GetMeshAt(ui);
        if ((pkMesh1 && !pkMesh2) || (!pkMesh1 && pkMesh2) ||
            (pkMesh1 && pkMesh2 && !pkMesh1->IsEqual(pkMesh2)))
        {
            return false;
        }
    }

    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0074DD20 XB1.2.1 0x82642748 PC1.2 0x00913200 PC1.1 0x00763180 PC1.0 0x007632B0 XB1.0 ?.
void NiPSysMeshUpdateModifier::PostLinkObject(NiStream& kStream)
{
    NiPSysModifier::PostLinkObject(kStream);

    // Specify the number of pools
    if(kStream.GetFileVersion() <= NiStream::GetVersion(10,1,0,0))
    {
        assert(NiMeshParticleSystem::IsKindOf(&NiMeshParticleSystem::ms_RTTI, m_pkTarget));

        NiGeometryData* pkData = m_pkTarget->GetModelData();

        assert(pkData);
        assert(NiMeshPSysData::IsKindOf(&NiMeshPSysData::ms_RTTI, pkData));

        ((NiMeshPSysData*)pkData)->SetNumGenerations(m_kMeshes.GetSize());
    }
    else
    {
        assert(NiMeshParticleSystem::IsKindOf(&NiMeshParticleSystem::ms_RTTI, m_pkTarget));

        NiGeometryData* pkData = m_pkTarget->GetModelData();

        assert(pkData);
        assert(NiMeshPSysData::IsKindOf(&NiMeshPSysData::ms_RTTI, pkData));

        NiMeshPSysData* pkMeshData = (NiMeshPSysData*)pkData;

        if (pkMeshData->GetFillPoolsOnLoad())
        {
            // Fill the Pools for each generation
            unsigned int uiGen;
            for (uiGen = 0; uiGen < pkMeshData->GetNumGenerations(); uiGen++)
            {
                // Make sure we have a mesh to put in that pool
                if ((uiGen < m_kMeshes.GetAllocatedSize()) &&
                    m_kMeshes.GetAt(uiGen))
                {
                    pkMeshData->FillPool(uiGen, m_kMeshes.GetAt(uiGen));
                }
            }
        }
    }
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0074DE50 XB1.2.1 0x826427F0 PC1.2 0x00913330 PC1.1 0x007632A0 PC1.0 0x007633D0 XB1.0 ?.
void NiPSysMeshUpdateModifier::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysModifier::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysMeshUpdateModifier::ms_RTTI
        .GetName()));
}

// FUNCTION PC1.2.1 0x0074DDA0 XB1.2.1 ? PC1.2 0x00913280 PC1.1 0x00763200 PC1.0 0x00763330 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074DBD0 XB1.2.1 0x82641E00 PC1.2 0x009130B0 PC1.1 0x00763030 PC1.0 0x00763160 XB1.0 ?.
NiObject* NiPSysMeshUpdateModifier::CreateObject()
{
    return new NiPSysMeshUpdateModifier;
}
