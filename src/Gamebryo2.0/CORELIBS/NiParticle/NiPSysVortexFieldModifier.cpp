// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysVortexFieldModifier.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysData.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysFieldModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysVortexFieldModifier.h"
#include <math.h>
#include <new>
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>

// INIT PC1.2.1 0x00A0C180 XB1.2.1 ? PC1.2 0x00A081A0 PC1.1 0x009E4D90 PC1.0 0x009D3760 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40D88 XB1.2.1 ? PC1.2 0x00BA570C PC1.1 0x00B65A50 PC1.0 0x00B4BDD0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysVortexFieldModifier, NiPSysFieldModifier);

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x8264E838 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
NiPSysVortexFieldModifier::NiPSysVortexFieldModifier()
{
    m_kDirection = NiPoint3::ZERO;
}

// Name src: EXE. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00753890 XB1.2.1 0x8264EEE8 PC1.2 0x00918E00 PC1.1 0x007A7400 PC1.0 0x007A7520 XB1.0 ?.
void NiPSysVortexFieldModifier::Update(NiTime fTime, NiPSysData* pkData)
{

    // Check for a zero Magnitude, No Particles, or No Vortex Object
    if ((m_fMagnitude == 0.0f) || (pkData->GetNumParticles() == 0) ||
        (m_kDirection == NiPoint3::ZERO) || !m_pkFieldObj)
    {
        return;
    }

    // Check for optimized update path
    if (m_fAttenuation == 0.0f)
    {
        if(m_bUseMaxDistance)
            UpdateNoAttenuation(fTime, pkData);
        else
            UpdateNoAttenuationNoDist(fTime, pkData);
        return;
    }

    // Find the transform from Vortex Space to Particle Space
    NiTransform kVortex = m_pkFieldObj->GetWorldTransform();
    NiTransform kPSys = m_pkTarget->GetWorldTransform();
    NiTransform kInvPSys;
    kPSys.Invert(kInvPSys);
    NiTransform kVortexToPSys = kInvPSys * kVortex;

    NiPoint3 kPosition = kVortexToPSys.m_Translate;

    // Compute the Vortex direction
    NiPoint3 kDirection = kVortexToPSys.m_Rotate * m_kDirection;
    kDirection.Unitize();

    for (unsigned short us = 0; us < pkData->GetNumParticles(); us++)
    {
        NiParticleInfo* pkCurrentParticle = &pkData
            ->GetParticleInfo()[us];
        float fDeltaT = (fTime - pkCurrentParticle->m_fLastUpdate);

        if (fDeltaT != 0.0f)
        {
            NiPoint3 kParticlePosition = pkData->GetVertices()[us];
            float fDistance = (kParticlePosition - kPosition).Length();
        
            if ((fDistance != 0.0f) &&
               (!m_bUseMaxDistance || (fDistance <= m_fMaxDistance)))
            {
                NiPoint3 kDeltaV = VortexDirection(kPosition, kDirection, 
                    kParticlePosition);

                if (m_fAttenuation == 0.0f)
                {
                    kDeltaV *= m_fMagnitude * fDeltaT;
                }
                else
                {
                    kDeltaV *= m_fMagnitude * fDeltaT / 
                        NiPow(fDistance, m_fAttenuation);
                }

                pkCurrentParticle->m_kVelocity += kDeltaV;
            }
        }
    }
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00753400 XB1.2.1 ? PC1.2 0x00918A00 PC1.1 0x007A6FD0 PC1.0 0x007A7120 XB1.0 ?.
void NiPSysVortexFieldModifier::UpdateNoAttenuation(NiTime fTime,
    NiPSysData* pkData)
{
    // Find the transform from Vortex Space to Particle Space
    NiTransform kVortex = m_pkFieldObj->GetWorldTransform();
    NiTransform kPSys = m_pkTarget->GetWorldTransform();
    NiTransform kInvPSys;
    kPSys.Invert(kInvPSys);
    NiTransform kVortexToPSys = kInvPSys * kVortex;

    NiPoint3 kPosition = kVortexToPSys.m_Translate;

    // Compute the Vortex direction
    NiPoint3 kDirection = kVortexToPSys.m_Rotate * m_kDirection;
    kDirection.Unitize();

    float fMaxDistanceSqr = m_fMaxDistance * m_fMaxDistance;

    for (unsigned short us = 0; us < pkData->GetNumParticles(); us++)
    {
        NiParticleInfo* pkCurrentParticle = &pkData
            ->GetParticleInfo()[us];
        float fDeltaT = (fTime - pkCurrentParticle->m_fLastUpdate);

        if (fDeltaT != 0.0f)
        {
            NiPoint3 kParticlePosition = pkData->GetVertices()[us];
            float fDistanceSqr = (kParticlePosition - kPosition).Length();
        
            if ((fDistanceSqr != 0.0f) &&
               (fDistanceSqr <= fMaxDistanceSqr))
            {
                NiPoint3 kDeltaV = VortexDirection(kPosition, kDirection, 
                    kParticlePosition);

                kDeltaV *= m_fMagnitude * fDeltaT;

                pkCurrentParticle->m_kVelocity += kDeltaV;
            }
        }
    }
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00753610 XB1.2.1 ? PC1.2 0x00918C10 PC1.1 0x007A71B0 PC1.0 0x007A7300 XB1.0 ?.
void NiPSysVortexFieldModifier::UpdateNoAttenuationNoDist(NiTime fTime,
    NiPSysData* pkData)
{
    // Find the transform from Vortex Space to Particle Space
    NiTransform kVortex = m_pkFieldObj->GetWorldTransform();
    NiTransform kPSys = m_pkTarget->GetWorldTransform();
    NiTransform kInvPSys;
    kPSys.Invert(kInvPSys);
    NiTransform kVortexToPSys = kInvPSys * kVortex;

    NiPoint3 kPosition = kVortexToPSys.m_Translate;

    // Compute the Vortex direction
    NiPoint3 kDirection = kVortexToPSys.m_Rotate * m_kDirection;
    kDirection.Unitize();

    for (unsigned short us = 0; us < pkData->GetNumParticles(); us++)
    {
        NiParticleInfo* pkCurrentParticle = &pkData
            ->GetParticleInfo()[us];
        float fDeltaT = (fTime - pkCurrentParticle->m_fLastUpdate);

        if (fDeltaT != 0.0f)
        {
            NiPoint3 kParticlePosition = pkData->GetVertices()[us];

            NiPoint3 kDeltaV = VortexDirection(kPosition, kDirection, 
                kParticlePosition);

            kDeltaV *= m_fMagnitude * fDeltaT;

            pkCurrentParticle->m_kVelocity += kDeltaV;
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00753790 XB1.2.1 0x8264EA40 PC1.2 0x00918D90 PC1.1 0x007A7330 PC1.0 0x007A7480 XB1.0 ?.
NiObject* NiPSysVortexFieldModifier::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysVortexFieldModifier* pkClone = new NiPSysVortexFieldModifier;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiPSysVortexFieldModifier::CopyMembers(NiPSysVortexFieldModifier* dest,
    NiCloningProcess& cloning)
{
    NiPSysFieldModifier::CopyMembers(dest, cloning);
    dest->m_kDirection = m_kDirection;
    
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00753390 XB1.2.1 ? PC1.2 0x009189A0 PC1.1 0x007A6F60 PC1.0 0x007A70B0 XB1.0 ?.
NiObject* NiPSysVortexFieldModifier::CreateObject()
{
    return new NiPSysVortexFieldModifier;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007533D0 XB1.2.1 0x8264E8E0 PC1.2 0x009189E0 PC1.1 0x007A6FB0 PC1.0 0x007A7100 XB1.0 ?.
void NiPSysVortexFieldModifier::LoadBinary(NiStream& kStream)
{
    NiPSysFieldModifier::LoadBinary(kStream);

    // Load Direction
    m_kDirection.LoadBinary(kStream);
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00753B10 XB1.2.1 0x8264F1B8 PC1.2 0x00919080 PC1.1 0x007A7670 PC1.0 0x007A7790 XB1.0 ?.
void NiPSysVortexFieldModifier::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysFieldModifier::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysVortexFieldModifier::ms_RTTI.GetName()));

    pkStrings->Add(m_kDirection.GetViewerString("Direction"));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x007573A0 XB1.2.1 ? PC1.2 F0x0091C9B0 PC1.1 F0x007AAB70 PC1.0 F0x007AAC80 XB1.0 ?.
void NiPSysVortexFieldModifier::SaveBinary(NiStream& kStream)
{
    NiPSysFieldModifier::SaveBinary(kStream);

    // Save Direction
    m_kDirection.SaveBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x00753860 XB1.2.1 ? PC1.2 F0x0091CB70 PC1.1 F0x007AAD20 PC1.0 0x007A74F0 XB1.0 ?.
bool NiPSysVortexFieldModifier::IsEqual(NiObject* pkObject)
{
    if (!NiPSysFieldModifier::IsEqual(pkObject)) return false;
    return !(static_cast<NiPSysVortexFieldModifier*>(pkObject)->m_kDirection !=
        m_kDirection);
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 F0x00753800 XB1.2.1 ? PC1.2 F0x00919740 PC1.1 0x007A73A0 PC1.0 F0x007A8D00 XB1.0 ?.
void NiPSysVortexFieldModifier::ProcessClone(NiCloningProcess& kCloning)
{
    NiPSysModifier::ProcessClone(kCloning);

    NiObject* pkClone = NULL;
    bool bCloned = kCloning.m_pkCloneMap->GetAt(this, pkClone);
    NiPSysVortexFieldModifier* pkDest = (NiPSysVortexFieldModifier*) pkClone;

    if (m_pkFieldObj)
    {
        bCloned = kCloning.m_pkCloneMap->GetAt(m_pkFieldObj, pkClone);
        if (bCloned)
        {
            pkDest->m_pkFieldObj = (NiAVObject*) pkClone;
        }
        else
        {
            pkDest->m_pkFieldObj = m_pkFieldObj;
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00753050 XB1.2.1 ? PC1.2 F0x008E6380 PC1.1 F0x007A8AB0 PC1.0 F0x0075F5C0 XB1.0 ?.
bool NiPSysVortexFieldModifier::RegisterStreamables(NiStream& kStream)
{
    return NiPSysFieldModifier::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007533F0 XB1.2.1 ? PC1.2 F0x0091A5F0 PC1.1 F0x007AAB60 PC1.0 F0x007AFA40 XB1.0 ?.
void NiPSysVortexFieldModifier::LinkObject(NiStream& kStream)
{
    NiPSysFieldModifier::LinkObject(kStream);
}

// FUNCTION PC1.2.1 F0x00752C20 XB1.2.1 ? PC1.2 F0x00918240 PC1.1 F0x007A6AF0 PC1.0 F0x007A6C40 XB1.0 ?.
NiPSysVortexFieldModifier::~NiPSysVortexFieldModifier()
{
}
