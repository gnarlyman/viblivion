// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiParticleInfo.h).
#ifndef GAMEBRYO_NIPARTICLEINFO_H
#define GAMEBRYO_NIPARTICLEINFO_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTime.h"
#include "Types.h"

class NiStream;

// Type location src: OR PDB.
// CLASS NiParticleInfo. Name src: Gamebryo 1.2.2.6
class NiParticleInfo
{
public:
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0075F780 XB1.2.1 ? PC1.2 0x00924D40 PC1.1 0x00812450 PC1.0 0x008123A0 XB1.0 ?.
    NiParticleInfo() throw();
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0075F840 XB1.2.1 0x8265ACC0 PC1.2 0x00924E00 PC1.1 0x00812500 PC1.0 0x00812450 XB1.0 ?.
    void LoadBinary(NiStream& kStream);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0075F910 XB1.2.1 0x8265ADC0 PC1.2 0x00924ED0 PC1.1 0x008125D0 PC1.0 0x00812520 XB1.0 ?.
    void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (-{; -}).
    // FUNCTION PC1.2.1 0x0075F7C0 XB1.2.1 ? PC1.2 0x00924D80 PC1.1 0x00812480 PC1.0 0x008123D0 XB1.0 ?.
    bool IsEqual(const NiParticleInfo& kData);

    NiPoint3 m_kVelocity;       // 00. Name src: Gamebryo 1.2.2.6
    float m_fAge;               // 0C. Name src: Gamebryo 1.2.2.6
    float m_fLifeSpan;          // 10. Name src: Gamebryo 1.2.2.6
    NiTime m_fLastUpdate;       // 14. Name src: Gamebryo 1.2.2.6
    UInt16 m_usGeneration;      // 18. Name src: Gamebryo 1.2.2.6
    UInt16 m_usCode;            // 1A. Name src: Gamebryo 1.2.2.6
};

#endif
