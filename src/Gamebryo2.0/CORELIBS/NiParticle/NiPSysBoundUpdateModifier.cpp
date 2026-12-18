// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysBoundUpdateModifier.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiMeshPSysData.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysBoundUpdateModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysData.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"
#include <math.h>
#include <new>
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>

// INIT PC1.2.1 0x00A0F380 XB1.2.1 ? PC1.2 0x00A0B3A0 PC1.1 0x009E7F90 PC1.0 0x009D6960 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B419AC XB1.2.1 0x82A86390 PC1.2 0x00BA6330 PC1.1 0x00B666D8 PC1.0 0x00B4CA58 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysBoundUpdateModifier, NiPSysModifier);

// Name src: EXE. Args src: OR PDB. Locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiMeshPSysData::IsKindOf; +&; +::ms_RTTI).
// FUNCTION PC1.2.1 0x0075ACE0 XB1.2.1 0x82657138 PC1.2 0x00920320 PC1.1 0x007AE420 PC1.0 0x007AE4F0 XB1.0 ?.
void NiPSysBoundUpdateModifier::Update(NiTime fTime, NiPSysData* pkData)
{
    unsigned short usNumParticles = pkData->GetNumParticles();

    // Check for no particles    
    if (usNumParticles <= 0)
    {
        pkData->GetBound().SetCenter(NiPoint3::ZERO);
        pkData->GetBound().SetRadius(0.0f);

        // Reset the Update Count
        m_usUpdateCount = 0;
        return;

    }

    // Check for a Mesh Bound Update
    if (NiMeshPSysData::IsKindOf(&NiMeshPSysData::ms_RTTI, pkData))
    {
        UpdateMeshBounds(fTime, (NiMeshPSysData*)pkData);
        return;
    }

    // Check for Auto Setting the Update Skip
    if (m_sUpdateSkip == AUTO_SKIP_UPDATE)
    {
        SetUpdateSkip((pkData->GetMaxNumParticles() / 50) + 1);
    }

    // Set the Computed Skip based on the number of particles
    int iComputedSkip = NiMin(m_sUpdateSkip, (usNumParticles / 50) + 1);

    // A minimum of 1
    iComputedSkip = NiMax(iComputedSkip, 1);

    // compute the axis-aligned box containing the data
    const NiPoint3* pkVerts = pkData->GetVertices();
    
    float fMinX = pkVerts->x;
    float fMinY = pkVerts->y;
    float fMinZ = pkVerts->z;
    
    float fMaxX = fMinX;
    float fMaxY = fMinY;
    float fMaxZ = fMinZ;
    
    float* pkRadii = pkData->GetRadii();
    float* pkSizes = pkData->GetSizes();
    float fFinalSize;
    
    int i;
    for (i = m_usUpdateCount; i < usNumParticles; i += iComputedSkip) 
    {
        pkVerts = &pkData->GetVertices()[i];
        fFinalSize = pkRadii[i] * pkSizes[i];
        
        fMinX = NiMin(fMinX, pkVerts->x - fFinalSize);
        fMaxX = NiMax(fMaxX, pkVerts->x + fFinalSize);
        
        fMinY = NiMin(fMinY, pkVerts->y - fFinalSize);
        fMaxY = NiMax(fMaxY, pkVerts->y + fFinalSize);
        
        fMinZ = NiMin(fMinZ, pkVerts->z - fFinalSize);
        fMaxZ = NiMax(fMaxZ, pkVerts->z + fFinalSize);
    }
    
    NiPoint3 kMin(fMinX, fMinY, fMinZ);
    NiPoint3 kMax(fMaxX, fMaxY, fMaxZ);

    // Update the Skip Bounds
    m_pkSkipBounds[m_usUpdateCount].SetCenter(0.5f * (kMin + kMax));
    m_pkSkipBounds[m_usUpdateCount].SetRadius((kMax - kMin).Length() / 2.0f);
    
    // Zero the Unused bounds
    for (i = iComputedSkip; i < m_sUpdateSkip; i++)
    {
        m_pkSkipBounds[i].SetCenter(NiPoint3::ZERO);
        m_pkSkipBounds[i].SetRadius(0.0f);
    }

    // Merge the SkipBounds
    NiBound kTotal;
    kTotal.SetCenter(m_pkSkipBounds[m_usUpdateCount].GetCenter());
    kTotal.SetRadius(m_pkSkipBounds[m_usUpdateCount].GetRadius());

    for(i = 1; i < iComputedSkip; i++)
    {
        if (m_pkSkipBounds[i].GetRadius() != 0.0f)
            kTotal.Merge(&m_pkSkipBounds[i]);
    }

    // sphere center is the axis-aligned box center
    pkData->GetBound().SetCenter(kTotal.GetCenter());
    pkData->GetBound().SetRadius(kTotal.GetRadius());
    
    // Guarantee we have some type of bound    
    if (pkData->GetBound().GetRadius() == 0.0f)
    {
        pkData->GetBound().SetRadius(pkData->GetRadii()[0] *
            pkData->GetSizes()[0]);
    }
        
    if (++m_usUpdateCount >= iComputedSkip)
    {
        m_usUpdateCount = 0;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075AA90 XB1.2.1 0x82656E40 PC1.2 0x009200D0 PC1.1 0x007AE1C0 PC1.0 0x007AE290 XB1.0 ?.
void NiPSysBoundUpdateModifier::UpdateMeshBounds(NiTime fTime, NiMeshPSysData* pkMeshData)
{
    unsigned short usNumParticles = pkMeshData->GetNumParticles();

    NiNode* pkContainer = pkMeshData->GetContainerNode();

    // Check for Auto Setting the Update Skip
    if (m_sUpdateSkip == AUTO_SKIP_UPDATE)
    {
        SetUpdateSkip((pkMeshData->GetMaxNumParticles() / 20) + 1);
    }

    // Set the Computed Skip based on the number of particles
    int iComputedSkip = NiMin(m_sUpdateSkip, (usNumParticles / 20) + 1);

    // A minimum of 1
    iComputedSkip = NiMax(iComputedSkip, 1);
    
    NiBound kTotal = pkContainer->GetAt(0)->GetWorldBound();

    int i;
    for (i = m_usUpdateCount; i < usNumParticles; i += iComputedSkip) 
    {
        kTotal.Merge(&pkContainer->GetAt(i)->GetWorldBound());
    }

    // Update the Skip Bounds
    m_pkSkipBounds[m_usUpdateCount].SetCenter(kTotal.GetCenter());
    m_pkSkipBounds[m_usUpdateCount].SetRadius(kTotal.GetRadius());

    // Zero the Unused bounds
    for (i = iComputedSkip; i < m_sUpdateSkip; i++)
    {
        m_pkSkipBounds[i].SetCenter(NiPoint3::ZERO);
        m_pkSkipBounds[i].SetRadius(0.0f);
    }

    // Merge the SkipBounds
    for(i = 1; i < iComputedSkip; i++)
    {
        if (m_pkSkipBounds[i].GetRadius() != 0.0f)
            kTotal.Merge(&m_pkSkipBounds[i]);
    }

    // Guarantee we have some type of bound    
    if (kTotal.GetRadius() == 0.0f)
    {
        kTotal.SetRadius(pkMeshData->GetRadii()[0] *
            pkMeshData->GetSizes()[0]);
    }

    // Update the Container Nodes World Bound
    pkContainer->SetWorldBound(kTotal);
    
    if (++m_usUpdateCount >= iComputedSkip)
    {
        m_usUpdateCount = 0;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075AC80 XB1.2.1 0x826570C0 PC1.2 0x009202C0 PC1.1 0x007AE3C0 PC1.0 0x007AE490 XB1.0 ?.
NiObject* NiPSysBoundUpdateModifier::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysBoundUpdateModifier* pkClone = new NiPSysBoundUpdateModifier;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075A9E0 XB1.2.1 0x82656B60 PC1.2 0x00920020 PC1.1 0x007AE110 PC1.0 0x007AE1E0 XB1.0 ?.
NiObject* NiPSysBoundUpdateModifier::CreateObject()
{
    return new NiPSysBoundUpdateModifier;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiPSysBoundUpdateModifier::CopyMembers(
    NiPSysBoundUpdateModifier* dest, NiCloningProcess& cloning)
{
    NiPSysModifier::CopyMembers(dest, cloning);
    dest->SetUpdateSkip(m_sUpdateSkip);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075B100 XB1.2.1 0x82657508 PC1.2 0x00920740 PC1.1 0x007AE7D0 PC1.0 0x007AE8A0 XB1.0 ?.
void NiPSysBoundUpdateModifier::LoadBinary(NiStream& kStream)
{
    NiPSysModifier::LoadBinary(kStream);

    // Update Skip didn't previously allow for a AUTO_SKIP_UPDATE value
    if (kStream.GetFileVersion() <= NiStream::GetVersion(10, 1, 0, 100))
    {
        unsigned short usUpdateSkip;
        NiStreamLoadBinary(kStream, usUpdateSkip);

        SetUpdateSkip(usUpdateSkip);
    }
    else
    {
        NiStreamLoadBinary(kStream, m_sUpdateSkip);
        SetUpdateSkip(m_sUpdateSkip);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075B180 XB1.2.1 0x826575B0 PC1.2 0x009207C0 PC1.1 0x007AE850 PC1.0 0x007AE920 XB1.0 ?.
void NiPSysBoundUpdateModifier::SaveBinary(NiStream& kStream)
{
    NiPSysModifier::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_sUpdateSkip);
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiPSysBoundUpdateModifier::~NiPSysBoundUpdateModifier()
{
    operator delete(m_pkSkipBounds);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075AA20 XB1.2.1 0x82656BD8 PC1.2 0x00920060 PC1.1 0x007AE150 PC1.0 0x007AE220 XB1.0 ?.
bool NiPSysBoundUpdateModifier::IsEqual(NiObject* pkObject)
{
    if (!NiPSysModifier::IsEqual(pkObject))
    {
        return false;
    }

    NiPSysBoundUpdateModifier* pkDest = (NiPSysBoundUpdateModifier*) pkObject;

    if (pkDest->m_sUpdateSkip != m_sUpdateSkip)
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0075B1C0 XB1.2.1 0x82657610 PC1.2 0x00920800 PC1.1 0x007AE890 PC1.0 0x007AE960 XB1.0 ?.
void NiPSysBoundUpdateModifier::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysModifier::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysBoundUpdateModifier::ms_RTTI
        .GetName()));

    pkStrings->Add(NiGetViewerString("Update Skip", m_sUpdateSkip));
}

// FUNCTION PC1.2.1 0x0075AA50 XB1.2.1 0x82656DD8 PC1.2 0x00920090 PC1.1 0x007AE180 PC1.0 0x007AE250 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EC2C0 XB1.2.1 ? PC1.2 F0x0091C400 PC1.1 F0x00770820 PC1.0 F0x007AF4B0 XB1.0 ?.
bool NiPSysBoundUpdateModifier::RegisterStreamables(NiStream& kStream)
{
    return NiPSysModifier::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0074E220 XB1.2.1 ? PC1.2 F0x0091ACC0 PC1.1 F0x00770810 PC1.0 F0x00763720 XB1.0 ?.
void NiPSysBoundUpdateModifier::LinkObject(NiStream& kStream)
{
    NiPSysModifier::LinkObject(kStream);
}
