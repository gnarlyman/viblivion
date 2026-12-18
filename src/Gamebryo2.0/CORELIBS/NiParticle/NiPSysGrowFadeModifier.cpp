// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysGrowFadeModifier.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleInfo.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysData.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysGrowFadeModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>

// INIT PC1.2.1 0x00A0D5D0 XB1.2.1 ? PC1.2 0x00A095F0 PC1.1 0x009E61E0 PC1.0 0x009D4BB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B4128C XB1.2.1 0x82A86300 PC1.2 0x00BA5C10 PC1.1 0x00B65F6C PC1.0 0x00B4C2EC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysGrowFadeModifier, NiPSysModifier);

// Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00756CA0 XB1.2.1 0x82652A80 PC1.2 0x0091C2C0 PC1.1 0x007AA480 PC1.0 0x007AA5C0 XB1.0 ?.
void NiPSysGrowFadeModifier::Update(NiTime fTime, NiPSysData* pkData)
{
    for (unsigned short us = 0; us < pkData->GetNumParticles(); us++)
    {
        NiParticleInfo* pkCurrentParticle =
            &pkData->GetParticleInfo()[us];

        float fGrow = 1.0f;
        if (pkCurrentParticle->m_usGeneration == m_usGrowGeneration &&
            pkCurrentParticle->m_fAge < m_fGrowTime &&
            m_fGrowTime != 0)
        {
            fGrow = pkCurrentParticle->m_fAge / m_fGrowTime;
        }

        float fFade = 1.0f;
        float fTimeLeft = pkCurrentParticle->m_fLifeSpan - 
            pkCurrentParticle->m_fAge;
        if (pkCurrentParticle->m_usGeneration == m_usFadeGeneration &&
            fTimeLeft < m_fFadeTime &&
            m_fFadeTime != 0)
        {
            fFade = fTimeLeft / m_fFadeTime;
        }

        float fScale = (fFade > fGrow ? fGrow : fFade);
        if (fScale < ms_fEpsilon)
        {
            fScale = ms_fEpsilon;
        }
        pkData->GetSizes()[us] = fScale;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00756E40 XB1.2.1 0x82652B58 PC1.2 0x0091C470 PC1.1 0x007AA600 PC1.0 0x007AA740 XB1.0 ?.
NiObject* NiPSysGrowFadeModifier::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysGrowFadeModifier* pkClone = new NiPSysGrowFadeModifier;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiPSysGrowFadeModifier::CopyMembers(NiPSysGrowFadeModifier* dest,
    NiCloningProcess& cloning)
{
    NiPSysModifier::CopyMembers(dest, cloning);
    dest->m_fGrowTime = m_fGrowTime;
    dest->m_usGrowGeneration = m_usGrowGeneration;
    dest->m_fFadeTime = m_fFadeTime;
    dest->m_usFadeGeneration = m_usFadeGeneration;
    
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00756DA0 XB1.2.1 0x82652960 PC1.2 0x0091C3C0 PC1.1 0x007AA560 PC1.0 0x007AA6A0 XB1.0 ?.
NiObject* NiPSysGrowFadeModifier::CreateObject()
{
    return new NiPSysGrowFadeModifier;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00756EB0 XB1.2.1 0x82652BF0 PC1.2 0x0091C4E0 PC1.1 0x007AA670 PC1.0 0x007AA7B0 XB1.0 ?.
void NiPSysGrowFadeModifier::LoadBinary(NiStream& kStream)
{
    NiPSysModifier::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_fGrowTime);
    NiStreamLoadBinary(kStream, m_usGrowGeneration);

    NiStreamLoadBinary(kStream, m_fFadeTime);
    NiStreamLoadBinary(kStream, m_usFadeGeneration);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00756F50 XB1.2.1 0x82652CA8 PC1.2 0x0091C580 PC1.1 0x007AA710 PC1.0 0x007AA850 XB1.0 ?.
void NiPSysGrowFadeModifier::SaveBinary(NiStream& kStream)
{
    NiPSysModifier::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_fGrowTime);
    NiStreamSaveBinary(kStream, m_usGrowGeneration);

    NiStreamSaveBinary(kStream, m_fFadeTime);
    NiStreamSaveBinary(kStream, m_usFadeGeneration);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00756DE0 XB1.2.1 0x826529E0 PC1.2 0x0091C410 PC1.1 0x007AA5A0 PC1.0 0x007AA6E0 XB1.0 ?.
bool NiPSysGrowFadeModifier::IsEqual(NiObject* pkObject)
{
    if (!NiPSysModifier::IsEqual(pkObject))
    {
        return false;
    }

    NiPSysGrowFadeModifier* pkDest = (NiPSysGrowFadeModifier*) pkObject;

    if (m_fGrowTime != pkDest->m_fGrowTime ||
        m_usGrowGeneration != pkDest->m_usGrowGeneration ||
        m_fFadeTime != pkDest->m_fFadeTime ||
        m_usFadeGeneration != pkDest->m_usFadeGeneration)
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00756FF0 XB1.2.1 0x82652D60 PC1.2 0x0091C620 PC1.1 0x007AA7B0 PC1.0 0x007AA8F0 XB1.0 ?.
void NiPSysGrowFadeModifier::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysModifier::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysGrowFadeModifier::ms_RTTI
        .GetName()));

    pkStrings->Add(NiGetViewerString("Grow Time", m_fGrowTime));
    pkStrings->Add(NiGetViewerString("Grow Generation", m_usGrowGeneration));
    pkStrings->Add(NiGetViewerString("Fade Time", m_fFadeTime));
    pkStrings->Add(NiGetViewerString("Fade Generation", m_usFadeGeneration));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0074E220 XB1.2.1 ? PC1.2 F0x0091ACC0 PC1.1 F0x00770810 PC1.0 F0x00763720 XB1.0 ?.
void NiPSysGrowFadeModifier::LinkObject(NiStream& kStream)
{
    NiPSysModifier::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EC2C0 XB1.2.1 ? PC1.2 0x0091C400 PC1.1 F0x00770820 PC1.0 F0x007AF4B0 XB1.0 ?.
bool NiPSysGrowFadeModifier::RegisterStreamables(NiStream& kStream)
{
    return NiPSysModifier::RegisterStreamables(kStream);
}

// FUNCTION PC1.2.1 F0x00752C20 XB1.2.1 ? PC1.2 F0x00918240 PC1.1 F0x007A6AF0 PC1.0 F0x007A6C40 XB1.0 ?.
NiPSysGrowFadeModifier::~NiPSysGrowFadeModifier()
{
}
