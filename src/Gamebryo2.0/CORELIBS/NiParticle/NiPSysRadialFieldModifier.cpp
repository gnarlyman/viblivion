// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysRadialFieldModifier.cpp).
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
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysRadialFieldModifier.h"
#include <math.h>
#include <new>
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>

// INIT PC1.2.1 0x00A0C950 XB1.2.1 ? PC1.2 0x00A08970 PC1.1 0x009E5560 PC1.0 0x009D3F30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40F84 XB1.2.1 0x82A862B8 PC1.2 0x00BA5908 PC1.1 0x00B65C44 PC1.0 0x00B4BFC4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysRadialFieldModifier, NiPSysFieldModifier);

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiPSysRadialFieldModifier::NiPSysRadialFieldModifier()
    : m_fRadialType(0.0f) {}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiPSysRadialFieldModifier::CopyMembers(NiPSysRadialFieldModifier* pkDest, NiCloningProcess& kCloning)
{
    NiPSysFieldModifier::CopyMembers(pkDest, kCloning);
}

// Name src: EXE. Args src: OR PDB. Locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+const; +&).
// FUNCTION PC1.2.1 0x007551D0 XB1.2.1 0x82650CA0 PC1.2 0x0091A7C0 PC1.1 0x007A8CA0 PC1.0 0x007A8D60 XB1.0 ?.
void NiPSysRadialFieldModifier::Update(NiTime fTime, NiPSysData* pkData)
{

    // Check for a zero Magnitude, No Particles, or No Radial Object
    if ((m_fMagnitude == 0.0f) || (pkData->GetNumParticles() == 0) ||
        !m_pkFieldObj)
    {
        return;
    }

    // Check for optimized update path
    if (!m_bUseMaxDistance && 
        ((m_fAttenuation == 0.0f) || (m_fRadialType == 0.0f)))
    {
        UpdateNoAttenuationNoDirNoDist(fTime, pkData);
        return;
    }

    // Find the transform from Radial Space to Particle Space
    NiTransform kRadial = m_pkFieldObj->GetWorldTransform();
    NiTransform kPSys = m_pkTarget->GetWorldTransform();
    NiTransform kInvPSys;
    kPSys.Invert(kInvPSys);
    NiTransform kRadialToPSys = kInvPSys * kRadial;

    const NiPoint3& kPosition = kRadialToPSys.m_Translate;

    // Compute the Half atttenuation modified by the Radial Type
    float fHalfAttenuation = m_fAttenuation * 0.5f;

        //
        //  kDirection * (m_fMagnitude * fDeltaT / NiPow(fDistance, m_fAttenuation));
        //

    for (unsigned short us = 0; us < pkData->GetNumParticles(); us++)
    {
        NiParticleInfo* pkCurrentParticle = &pkData
            ->GetParticleInfo()[us];
        float fDeltaT = (fTime - pkCurrentParticle->m_fLastUpdate);

        /********

        //          The Algorithm according to Maya 

        if (fDeltaT != 0.0f)
        {
        NiPoint3 kParticlePosition = pkData->GetVertices()[us];

        NiPoint3 kDirection = kParticlePosition - kPosition;
        float fDistance = kDirection.Unitize();

        if (!m_bUseMaxDistance || (fDistance <= m_fMaxDistance))
        {
        NiPoint3 kDeltaV;

        if ((m_fAttenuation == 0.0f) || (fDistance == 0.0f))
        {
        kDeltaV = kDirection * (m_fMagnitude * fDeltaT);
        }
        else
        {

        // Since kDirection already has the distance we don't need to
        // determine and multipy by the distance.
        kDeltaV = kDirection * (-m_fMagnitude * fDeltaT * 
        NiPow(1 - fDistance / m_fMaxDistance , m_fAttenuation));
        }

        pkCurrentParticle->m_kVelocity += kDeltaV;
        }
        }
        }
        ********/

        // The Observed Algorthim
        if (fDeltaT != 0.0f)
        {
            NiPoint3 kParticlePosition = pkData->GetVertices()[us];

            NiPoint3 kDirection = kParticlePosition - kPosition;
            float fDistanceSqr = kDirection.SqrLength();

            if (!m_bUseMaxDistance || (fDistanceSqr <= m_fMaxDistanceSqr))
            {
                NiPoint3 kDeltaV;

                if ((m_fAttenuation == 0.0f) || (fDistanceSqr == 0.0f))
                {
                    kDeltaV = kDirection * (m_fMagnitude * fDeltaT);
                }
                else
                {
                    // Since kDirection already has the distance we don't need to
                    // determine and multipy by the distance.
                    kDeltaV = kDirection * (m_fMagnitude * fDeltaT / 
                        NiMax(1.0f, NiPow(fDistanceSqr, fHalfAttenuation) *
                        m_fRadialType));
                }

                pkCurrentParticle->m_kVelocity += kDeltaV;
            }
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00755180 XB1.2.1 0x82650A30 PC1.2 0x0091A770 PC1.1 0x007A8C40 PC1.0 0x007A8CA0 XB1.0 ?.
NiObject* NiPSysRadialFieldModifier::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysRadialFieldModifier* pkClone = new NiPSysRadialFieldModifier;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00755030 XB1.2.1 0x82650A98 PC1.2 0x0091A620 PC1.1 0x007A8AE0 PC1.0 0x007A8B40 XB1.0 ?.
void NiPSysRadialFieldModifier::UpdateNoAttenuationNoDirNoDist(NiTime fTime, NiPSysData* pkData)
{
    // Find the transform from Radial Space to Particle Space
    NiTransform kRadial = m_pkFieldObj->GetWorldTransform();
    NiTransform kPSys = m_pkTarget->GetWorldTransform();
    NiTransform kInvPSys;
    kPSys.Invert(kInvPSys);
    NiTransform kRadialToPSys = kInvPSys * kRadial;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    // 1.2 change: the field position is referenced in place instead of copied (as Update already did).
    const NiPoint3& kPosition = kRadialToPSys.m_Translate;
#else
    NiPoint3 kPosition = kRadialToPSys.m_Translate;
#endif
    float fMagnitude = m_fMagnitude;
    NiPoint3* pkParticlePosition = pkData->GetVertices();
    for (UInt16 i = 0; i < pkData->GetNumParticles(); ++i)
    {
        NiParticleInfo* particle = &pkData->GetParticleInfo()[i];
        float fDeltaT = fTime - particle->m_fLastUpdate;
        if (fDeltaT != 0.0f)
        {
            particle->m_kVelocity += (*pkParticlePosition++ - kPosition) *
                (fMagnitude * fDeltaT);
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00754FE0 XB1.2.1 0x82650980 PC1.2 0x0091A5C0 PC1.1 0x007A8A80 PC1.0 0x007A8AF0 XB1.0 ?.
NiObject* NiPSysRadialFieldModifier::CreateObject()
{
    return new NiPSysRadialFieldModifier;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007554D0 XB1.2.1 0x82650BE0 PC1.2 0x0091AAC0 PC1.1 0x007A8F60 PC1.0 0x007A9020 XB1.0 ?.
void NiPSysRadialFieldModifier::LoadBinary(NiStream& kStream)
{
    NiPSysFieldModifier::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_fRadialType);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00755510 XB1.2.1 ? PC1.2 0x0091AB00 PC1.1 F0x007A7FB0 PC1.0 F0x007A8100 XB1.0 ?.
void NiPSysRadialFieldModifier::SaveBinary(NiStream& kStream)
{
    NiPSysFieldModifier::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_fRadialType);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00755010 XB1.2.1 0x826509F0 PC1.2 0x0091A600 PC1.1 0x007A8AC0 PC1.0 0x007A8B20 XB1.0 ?.
bool NiPSysRadialFieldModifier::IsEqual(NiObject* pkObject)
{
    if (!NiPSysFieldModifier::IsEqual(pkObject))
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00755550 XB1.2.1 0x82650F30 PC1.2 0x0091AB40 PC1.1 0x007A8FA0 PC1.0 0x007A9060 XB1.0 ?.
void NiPSysRadialFieldModifier::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysFieldModifier::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysRadialFieldModifier::ms_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("RadialType", m_fRadialType));

}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 F0x00753800 XB1.2.1 ? PC1.2 F0x00919740 PC1.1 F0x007A73A0 PC1.0 0x007A8D00 XB1.0 ?.
void NiPSysRadialFieldModifier::ProcessClone(NiCloningProcess& kCloning)
{
    NiPSysModifier::ProcessClone(kCloning);

    NiObject* pkClone = NULL;
    bool bCloned = kCloning.m_pkCloneMap->GetAt(this, pkClone);
    NiPSysRadialFieldModifier* pkDest = (NiPSysRadialFieldModifier*) pkClone;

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
// FUNCTION PC1.2.1 F0x007533F0 XB1.2.1 ? PC1.2 0x0091A5F0 PC1.1 F0x007AAB60 PC1.0 F0x007AFA40 XB1.0 ?.
void NiPSysRadialFieldModifier::LinkObject(NiStream& kStream)
{
    NiPSysFieldModifier::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00753050 XB1.2.1 ? PC1.2 F0x008E6380 PC1.1 0x007A8AB0 PC1.0 F0x0075F5C0 XB1.0 ?.
bool NiPSysRadialFieldModifier::RegisterStreamables(NiStream& kStream)
{
    return NiPSysFieldModifier::RegisterStreamables(kStream);
}

// FUNCTION PC1.2.1 F0x00752C20 XB1.2.1 ? PC1.2 F0x00918240 PC1.1 F0x007A6AF0 PC1.0 F0x007A6C40 XB1.0 ?.
NiPSysRadialFieldModifier::~NiPSysRadialFieldModifier()
{
}
