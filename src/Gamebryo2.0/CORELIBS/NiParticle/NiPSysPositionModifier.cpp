// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysPositionModifier.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysData.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysPositionModifier.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>

// INIT PC1.2.1 0x00A0CAE0 XB1.2.1 ? PC1.2 0x00A08B00 PC1.1 0x009E56F0 PC1.0 0x009D40C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40FD0 XB1.2.1 0x82A862C0 PC1.2 0x00BA5954 PC1.1 0x00B65CA8 PC1.0 0x00B4C028 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysPositionModifier, NiPSysModifier);

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiPSysPositionModifier::NiPSysPositionModifier() throw()
{
}

// Name src: EXE. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007555F0 XB1.2.1 0x82651068 PC1.2 0x0091ABE0 PC1.1 0x007A9040 PC1.0 0x007A9100 XB1.0 ?.
void NiPSysPositionModifier::Update(NiTime fTime, NiPSysData* pkData)
{
    // Actually add any particles created by previous modifiers so their
    // positions can be updated.
    pkData->ResolveAddedParticles();

    NiParticleInfo* pkParticles = pkData->GetParticleInfo();

    for (unsigned short us = 0; us < pkData->GetNumParticles(); us++)
    {
        NiParticleInfo* pkCurrentParticle = &pkParticles[us];

        // Update position based on velocity.
        NiPoint3 kDeltaPosition = pkCurrentParticle->m_kVelocity * 
            (fTime - pkCurrentParticle->m_fLastUpdate);
        pkData->GetVertices()[us] += kDeltaPosition;

        // Set last update time.
        pkCurrentParticle->m_fLastUpdate = fTime;
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiPSysPositionModifier::CopyMembers(NiPSysPositionModifier* pkDest, NiCloningProcess& kCloning)
{
    NiPSysModifier::CopyMembers(pkDest, kCloning);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007556F0 XB1.2.1 0x82651140 PC1.2 0x0091ACF0 PC1.1 0x007A9120 PC1.0 0x007A91E0 XB1.0 ?.
NiObject* NiPSysPositionModifier::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysPositionModifier* pkClone = new NiPSysPositionModifier;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00755690 XB1.2.1 0x82650FD8 PC1.2 0x0091AC80 PC1.1 0x007A90C0 PC1.0 0x007A9180 XB1.0 ?.
NiObject* NiPSysPositionModifier::CreateObject()
{
    return new NiPSysPositionModifier;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007556C0 XB1.2.1 0x82651040 PC1.2 0x0091ACB0 PC1.1 0x007A90F0 PC1.0 0x007A91B0 XB1.0 ?.
void NiPSysPositionModifier::LoadBinary(NiStream& kStream)
{
    NiPSysModifier::LoadBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007556D0 XB1.2.1 0x82651048 PC1.2 0x0091ACD0 PC1.1 0x007A9100 PC1.0 0x007A91C0 XB1.0 ?.
void NiPSysPositionModifier::SaveBinary(NiStream& kStream)
{
    NiPSysModifier::SaveBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007556E0 XB1.2.1 0x82651050 PC1.2 0x0091ACE0 PC1.1 0x007A9110 PC1.0 0x007A91D0 XB1.0 ?.
bool NiPSysPositionModifier::IsEqual(NiObject* pkObject)
{
    return NiPSysModifier::IsEqual(pkObject);
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00755740 XB1.2.1 0x826511A0 PC1.2 0x0091AD40 PC1.1 0x007A9170 PC1.0 0x007A9230 XB1.0 ?.
void NiPSysPositionModifier::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysModifier::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysPositionModifier::ms_RTTI
        .GetName()));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0074E220 XB1.2.1 ? PC1.2 0x0091ACC0 PC1.1 F0x00770810 PC1.0 F0x00763720 XB1.0 ?.
void NiPSysPositionModifier::LinkObject(NiStream& kStream)
{
    NiPSysModifier::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EC2C0 XB1.2.1 ? PC1.2 F0x0091C400 PC1.1 F0x00770820 PC1.0 F0x007AF4B0 XB1.0 ?.
bool NiPSysPositionModifier::RegisterStreamables(NiStream& kStream)
{
    return NiPSysModifier::RegisterStreamables(kStream);
}

// FUNCTION PC1.2.1 F0x00752C20 XB1.2.1 ? PC1.2 F0x00918240 PC1.1 F0x007A6AF0 PC1.0 F0x007A6C40 XB1.0 ?.
NiPSysPositionModifier::~NiPSysPositionModifier()
{
}
