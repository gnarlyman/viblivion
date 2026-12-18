// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiParticleInfo.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleInfo.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0075F780 XB1.2.1 ? PC1.2 0x00924D40 PC1.1 0x00812450 PC1.0 0x008123A0 XB1.0 ?.
NiParticleInfo::NiParticleInfo() throw()
    : m_kVelocity(NiPoint3::ZERO), m_fAge(0.0f), m_fLifeSpan(0.0f),
      m_fLastUpdate(0.0f), m_usGeneration(0), m_usCode(0)
{
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0075F840 XB1.2.1 0x8265ACC0 PC1.2 0x00924E00 PC1.1 0x00812500 PC1.0 0x00812450 XB1.0 ?.
void NiParticleInfo::LoadBinary(NiStream& kStream)
{
    m_kVelocity.LoadBinary(kStream);
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 3, 0, 5))
    {
        // The rotation axis is no longer a member of NiParticleInfo, so
        // this value is ignored.
        NiPoint3 kRotationAxis;
        kRotationAxis.LoadBinary(kStream);
    }

    NiStreamLoadBinary(kStream, m_fAge);
    NiStreamLoadBinary(kStream, m_fLifeSpan);

    float fLastUpdateLoad = 0.0f;
    NiStreamLoadBinary(kStream, fLastUpdateLoad);
    m_fLastUpdate = fLastUpdateLoad;

    NiStreamLoadBinary(kStream, m_usGeneration);
    NiStreamLoadBinary(kStream, m_usCode);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0075F910 XB1.2.1 0x8265ADC0 PC1.2 0x00924ED0 PC1.1 0x008125D0 PC1.0 0x00812520 XB1.0 ?.
void NiParticleInfo::SaveBinary(NiStream& kStream)
{
    m_kVelocity.SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_fAge);
    NiStreamSaveBinary(kStream, m_fLifeSpan);

    float fLastUpdateSave = NiTimeToFloat(m_fLastUpdate);
    NiStreamSaveBinary(kStream, fLastUpdateSave);

    NiStreamSaveBinary(kStream, m_usGeneration);
    NiStreamSaveBinary(kStream, m_usCode);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (-{; -}).
// FUNCTION PC1.2.1 0x0075F7C0 XB1.2.1 ? PC1.2 0x00924D80 PC1.1 0x00812480 PC1.0 0x008123D0 XB1.0 ?.
bool NiParticleInfo::IsEqual(const NiParticleInfo& kData)
{
    if (m_kVelocity != kData.m_kVelocity ||
        m_fAge != kData.m_fAge || m_fLifeSpan != kData.m_fLifeSpan ||
        m_fLastUpdate != kData.m_fLastUpdate ||
        m_usGeneration != kData.m_usGeneration || m_usCode != kData.m_usCode)
        return false;
    return true;
}
