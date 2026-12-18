// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysTurbulenceFieldModifier.cpp).
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysData.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysFieldModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysTurbulenceFieldModifier.h"
#include <math.h>
#include <new>
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdlib.h>
#include <string.h>

// INIT PC1.2.1 0x00A0C4A0 XB1.2.1 ? PC1.2 0x00A084C0 PC1.1 0x009E50B0 PC1.0 0x009D3A80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40E5C XB1.2.1 0x82A862A0 PC1.2 0x00BA57E0 PC1.1 0x00B65B18 PC1.0 0x00B4BE98 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysTurbulenceFieldModifier, NiPSysFieldModifier);

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x8264F5C0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
NiPSysTurbulenceFieldModifier::NiPSysTurbulenceFieldModifier()
    : m_fFrequency(0.0f)
{
    m_fLastUpdateTime = -NI_INFINITY;
    m_fFrequencyUpdateTime = 10000.0f;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline void SetTurbulenceFrequency(
    NiPSysTurbulenceFieldModifier* modifier, float frequency)
{
    modifier->SetFrequency(frequency);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysTurbulenceFieldModifier::CopyMembers(NiPSysTurbulenceFieldModifier* pkDest, NiCloningProcess& kCloning)
{
    NiPSysFieldModifier::CopyMembers(pkDest, kCloning);
    SetTurbulenceFrequency(pkDest, m_fFrequency);
}

// Name src: EXE. Args src: OR PDB. Locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+const; +&).
// FUNCTION PC1.2.1 0x007541D0 XB1.2.1 0x8264FA18 PC1.2 0x009197A0 PC1.1 0x007A7CF0 PC1.0 0x007A7E40 XB1.0 ?.
void NiPSysTurbulenceFieldModifier::Update(NiTime fTime, NiPSysData* pkData)
{

    // Check for the Next Update Time
    if ((fTime >= m_fLastUpdateTime) &&
        (fTime < (m_fLastUpdateTime + m_fFrequencyUpdateTime)))
        return;

    // Update the last time
    m_fLastUpdateTime = fTime;

    // Check for a zero Magnitude, No Particles, or No Turbulence Object
    if ((m_fMagnitude == 0.0f) || (pkData->GetNumParticles() == 0) ||
        !m_pkFieldObj)
    {
        return;
    }

    // Check for optimized update conditions
    if (m_fAttenuation == 0.0f)
    {
        if (m_bUseMaxDistance)
        {
            UpateNoAttenuation(fTime, pkData);
        }
        else
        {
            UpateNoAttenuationNoDistance(fTime, pkData);
        }

        return;
    }

    // Find the transform from Turbulence Space to Particle Space
    NiTransform kTurbulence = m_pkFieldObj->GetWorldTransform();
    NiTransform kPSys = m_pkTarget->GetWorldTransform();
    NiTransform kInvPSys;
    kPSys.Invert(kInvPSys);
    NiTransform kTurbulenceToPSys = kInvPSys * kTurbulence;

    const NiPoint3& kPosition = kTurbulenceToPSys.m_Translate;
    NiPoint3 kParticlePosition;
    NiPoint3 kDeltaV;
    float fDistance;

    //
    //  Magnitude / (1.0 + (Distance * Attenuation))
    //

    for (unsigned short us = 0; us < pkData->GetNumParticles(); us++)
    {
        NiParticleInfo* pkCurrentParticle = &pkData->GetParticleInfo()[us];
        
        kParticlePosition = pkData->GetVertices()[us];
        fDistance = (kParticlePosition - kPosition).Length();
        
        if (!m_bUseMaxDistance || (fDistance <= m_fMaxDistance))
        {
            kDeltaV.x = NiSymmetricRandom();
            kDeltaV.y = NiSymmetricRandom();
            kDeltaV.z = NiSymmetricRandom();

            kDeltaV *= m_fMagnitude / (1.0f + fDistance * m_fAttenuation);
            
            pkCurrentParticle->m_kVelocity += kDeltaV;
        }
    }
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (+const; +&).
// FUNCTION PC1.2.1 0x00753F80 XB1.2.1 0x8264F788 PC1.2 0x009194F0 PC1.1 0x007A7AD0 PC1.0 0x007A7C20 XB1.0 ?.
void NiPSysTurbulenceFieldModifier::UpateNoAttenuation(NiTime fTime, NiPSysData* pkData)
{
    // Find the transform from Turbulence Space to Particle Space
    NiTransform kTurbulence = m_pkFieldObj->GetWorldTransform();
    NiTransform kPSys = m_pkTarget->GetWorldTransform();
    NiTransform kInvPSys;
    kPSys.Invert(kInvPSys);
    NiTransform kTurbulenceToPSys = kInvPSys * kTurbulence;

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    // 1.2 change: the field position is referenced in place instead of copied (as Update already did).
    const NiPoint3& kPosition = kTurbulenceToPSys.m_Translate;
#else
    NiPoint3 kPosition = kTurbulenceToPSys.m_Translate;
#endif
    NiPoint3 kParticlePosition;
    NiPoint3 kDeltaV;

    // Check each Particle
    for (unsigned short us = 0; us < pkData->GetNumParticles(); us++)
    {
        // Get the current particle
        NiParticleInfo* pkCurrentParticle = &pkData->GetParticleInfo()[us];
        kParticlePosition = pkData->GetVertices()[us];
        
        if ((kParticlePosition - kPosition).SqrLength() <= m_fMaxDistanceSqr)
        {
            // Create a random turbulence
            kDeltaV.x = NiSymmetricRandom();
            kDeltaV.y = NiSymmetricRandom();
            kDeltaV.z = NiSymmetricRandom();
            
            // Apply the random turbulence by the magnitude
            pkCurrentParticle->m_kVelocity += kDeltaV * m_fMagnitude;
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00754140 XB1.2.1 0x8264F8F0 PC1.2 0x009196B0 PC1.1 0x007A7C70 PC1.0 0x007A7DC0 XB1.0 ?.
NiObject* NiPSysTurbulenceFieldModifier::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysTurbulenceFieldModifier* pkClone = new NiPSysTurbulenceFieldModifier;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline float InlineSymmetricRandom()
{
    int value = rand();
    return static_cast<float>((static_cast<double>(value) + value) /
        32767.0 - 1.0);
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00753E20 XB1.2.1 0x8264F6E0 PC1.2 0x00919390 PC1.1 0x007A7990 PC1.0 0x007A7AE0 XB1.0 ?.
void NiPSysTurbulenceFieldModifier::UpateNoAttenuationNoDistance(NiTime fTime, NiPSysData* pkData)
{
    NiPoint3 kDeltaV;

    // Check each Particle
    for (unsigned short us = 0; us < pkData->GetNumParticles(); us++)
    {
        // Get the current particle
        NiParticleInfo* pkCurrentParticle = &pkData->GetParticleInfo()[us];

        // Create a random turbulence
        kDeltaV.x = NiSymmetricRandom();
        kDeltaV.y = NiSymmetricRandom();
        kDeltaV.z = NiSymmetricRandom();
        
        // Apply the randome turbulence by teh magnitude
        pkCurrentParticle->m_kVelocity += kDeltaV * m_fMagnitude;
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00753F10 XB1.2.1 0x8264F628 PC1.2 0x00919480 PC1.1 0x007A7A60 PC1.0 0x007A7BB0 XB1.0 ?.
NiObject* NiPSysTurbulenceFieldModifier::CreateObject()
{
    return new NiPSysTurbulenceFieldModifier;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00754450 XB1.2.1 0x8264F980 PC1.2 0x00919A20 PC1.1 0x007A7F50 PC1.0 0x007A80A0 XB1.0 ?.
void NiPSysTurbulenceFieldModifier::LoadBinary(NiStream& kStream)
{
    NiPSysFieldModifier::LoadBinary(kStream);

    // Load the Frequency
    NiStreamLoadBinary(kStream, m_fFrequency);

    // Set the Frequency Update Time
    // Check for near zero frequency
    if (m_fFrequency < 0.0001f)
    {
        m_fFrequencyUpdateTime = 1.0f / 0.0001f;
    }
    else
    {
        m_fFrequencyUpdateTime = 1.0f / m_fFrequency;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00753F50 XB1.2.1 0x8264F670 PC1.2 0x009194C0 PC1.1 0x007A7AA0 PC1.0 0x007A7BF0 XB1.0 ?.
bool NiPSysTurbulenceFieldModifier::IsEqual(NiObject* pkObject)
{
    if (!NiPSysFieldModifier::IsEqual(pkObject))
    {
        return false;
    }

    NiPSysTurbulenceFieldModifier* pkDest = (NiPSysTurbulenceFieldModifier*) pkObject;

    if (pkDest->m_fFrequency != m_fFrequency)
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007544B0 XB1.2.1 0x8264FC28 PC1.2 0x00919A80 PC1.1 0x007A7FF0 PC1.0 0x007A8140 XB1.0 ?.
void NiPSysTurbulenceFieldModifier::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysFieldModifier::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(
        NiPSysTurbulenceFieldModifier::ms_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("Frequency", m_fFrequency));

}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00755510 XB1.2.1 0x82650C40 PC1.2 F0x0091AB00 PC1.1 0x007A7FB0 PC1.0 0x007A8100 XB1.0 ?.
void NiPSysTurbulenceFieldModifier::SaveBinary(NiStream& kStream)
{
    NiPSysFieldModifier::SaveBinary(kStream);

    // Save Spread
    NiStreamSaveBinary(kStream, m_fFrequency);
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 F0x00753800 XB1.2.1 ? PC1.2 0x00919740 PC1.1 F0x007A73A0 PC1.0 F0x007A8D00 XB1.0 ?.
void NiPSysTurbulenceFieldModifier::ProcessClone(NiCloningProcess& kCloning)
{
    NiPSysModifier::ProcessClone(kCloning);

    NiObject* pkClone = NULL;
    bool bCloned = kCloning.m_pkCloneMap->GetAt(this, pkClone);
    NiPSysTurbulenceFieldModifier* pkDest = 
        (NiPSysTurbulenceFieldModifier*) pkClone;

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
// FUNCTION PC1.2.1 F0x007533F0 XB1.2.1 ? PC1.2 F0x0091A5F0 PC1.1 F0x007AAB60 PC1.0 F0x007AFA40 XB1.0 ?.
void NiPSysTurbulenceFieldModifier::LinkObject(NiStream& kStream)
{
    NiPSysFieldModifier::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00753050 XB1.2.1 ? PC1.2 F0x008E6380 PC1.1 F0x007A8AB0 PC1.0 F0x0075F5C0 XB1.0 ?.
bool NiPSysTurbulenceFieldModifier::RegisterStreamables(NiStream& kStream)
{
    return NiPSysFieldModifier::RegisterStreamables(kStream);
}

// FUNCTION PC1.2.1 F0x00752C20 XB1.2.1 ? PC1.2 F0x00918240 PC1.1 F0x007A6AF0 PC1.0 F0x007A6C40 XB1.0 ?.
NiPSysTurbulenceFieldModifier::~NiPSysTurbulenceFieldModifier()
{
}
