// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysColorModifier.cpp).
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiColorData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiColorKey.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysColorModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysData.h"
#include <new>
#include "SDK/BSMemory/MemoryHeap.h"

// INIT PC1.2.1 0x00A0F060 XB1.2.1 ? PC1.2 0x00A0B080 PC1.1 0x009E7C70 PC1.0 0x009D6640 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B418EC XB1.2.1 0x82A86380 PC1.2 0x00BA6270 PC1.1 0x00B66610 PC1.0 0x00B4C990 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysColorModifier, NiPSysModifier);

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiPSysColorModifier::NiPSysColorModifier()
    : m_spColorData(0), m_fLoKeyTime(0.0f), m_fHiKeyTime(0.0f) {}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiPSysColorModifier::~NiPSysColorModifier() {}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiPSysColorModifier::ResetKeyTimeExtrema()
{
    m_fLoKeyTime = 0.0f;
    m_fHiKeyTime = 0.0f;

    if (m_spColorData)
    {
        unsigned int uiNumKeys;
        NiAnimationKey::KeyType eType;
        unsigned char ucSize;
        NiColorKey* pkKeys = m_spColorData->GetAnim(uiNumKeys, eType, 
            ucSize);

        if (uiNumKeys)
        {
            m_fLoKeyTime = pkKeys->GetKeyAt(0, ucSize)->GetTime();
            m_fHiKeyTime = pkKeys->GetKeyAt(uiNumKeys-1, ucSize)->GetTime();
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075A3F0 XB1.2.1 0x82656450 PC1.2 0x0091FA10 PC1.1 0x007ADAE0 PC1.0 0x007ADB90 XB1.0 ?.
void NiPSysColorModifier::SetColorData(NiColorData* pkColorData)
{
    m_spColorData = pkColorData;
    ResetKeyTimeExtrema();
}

// Name src: EXE. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075A250 XB1.2.1 0x82656230 PC1.2 0x0091F890 PC1.1 0x007AD950 PC1.0 0x007ADA20 XB1.0 ?.
void NiPSysColorModifier::Update(NiTime fTime, NiPSysData* pkData)
{
    NiParticleInfo* pkCurrentParticle = pkData->GetParticleInfo();
    NiColorA* pkColor = pkData->GetColors();
    if (!pkColor)
        return;

    unsigned short usNumParticles = pkData->GetNumParticles();
    float fScaledAge;
    unsigned int uiNumKeys, uiLastIdx = 0;
    NiAnimationKey::KeyType eType;
    unsigned char ucSize;
    NiColorKey* pkKeys = m_spColorData->GetAnim(uiNumKeys,
        eType, ucSize);

    for (unsigned short us = 0; us < usNumParticles;
        us++, pkCurrentParticle++)
    {
        fScaledAge = pkCurrentParticle->m_fAge / 
            pkCurrentParticle->m_fLifeSpan;

        // clamp within keyframe range
        fScaledAge = NiMax(fScaledAge, m_fLoKeyTime);
        fScaledAge = NiMin(fScaledAge, m_fHiKeyTime);
        
        uiLastIdx = 0;
        NiColorA kColor = NiColorKey::GenInterp(fScaledAge, pkKeys, eType,
            uiNumKeys, uiLastIdx, ucSize);

        pkColor[us] = kColor;
    }

}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075A4A0 XB1.2.1 0x82656608 PC1.2 0x0091FAC0 PC1.1 0x007ADBC0 PC1.0 0x007ADC70 XB1.0 ?.
NiObject* NiPSysColorModifier::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysColorModifier* pkClone = new NiPSysColorModifier;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiPSysColorModifier::CopyMembers(NiPSysColorModifier* dest,
    NiCloningProcess& cloning)
{
    NiPSysModifier::CopyMembers(dest, cloning);
    dest->SetColorData(m_spColorData);
    
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075A360 XB1.2.1 0x826564E8 PC1.2 0x0091F9A0 PC1.1 0x007ADA50 PC1.0 0x007ADB20 XB1.0 ?.
NiObject* NiPSysColorModifier::CreateObject()
{
    return new NiPSysColorModifier;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075A470 XB1.2.1 0x82656568 PC1.2 0x0091FA90 PC1.1 0x007ADB90 PC1.0 0x007ADC40 XB1.0 ?.
void NiPSysColorModifier::LinkObject(NiStream& kStream)
{
    NiPSysModifier::LinkObject(kStream);

    SetColorData((NiColorData*) kStream.GetObjectFromLinkID());
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075A3C0 XB1.2.1 0x826563D8 PC1.2 0x0091F9E0 PC1.1 0x007ADAB0 PC1.0 0x007ADB60 XB1.0 ?.
bool NiPSysColorModifier::IsEqual(NiObject* pkObject)
{
    if (!NiPSysModifier::IsEqual(pkObject))
    {
        return false;
    }

    NiPSysColorModifier* pkDest = (NiPSysColorModifier*) pkObject;

    if (!m_spColorData->IsEqual(pkDest->m_spColorData))
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0075A500 XB1.2.1 0x82656688 PC1.2 0x0091FB20 PC1.1 0x007ADC20 PC1.0 0x007ADCD0 XB1.0 ?.
void NiPSysColorModifier::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysModifier::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysColorModifier::ms_RTTI.GetName()));
    m_spColorData->GetViewerStrings(pkStrings);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0075A220 XB1.2.1 ? PC1.2 F0x0091F860 PC1.1 F0x007ADC80 PC1.0 F0x007ADD30 XB1.0 ?.
void NiPSysColorModifier::LoadBinary(NiStream& kStream)
{
    NiPSysModifier::LoadBinary(kStream);
    kStream.ReadLinkID();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0075A6E0 XB1.2.1 0x82656318 PC1.2 0x0091FD00 PC1.1 F0x007ADE60 PC1.0 0x007ADF10 XB1.0 ?.
bool NiPSysColorModifier::RegisterStreamables(NiStream& kStream)
{
    if (!NiPSysModifier::RegisterStreamables(kStream))
    {
        return false;
    }

    if (m_spColorData)
    {
        m_spColorData->RegisterStreamables(kStream);
    }

    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075A3A0 XB1.2.1 0x82656388 PC1.2 0x0091FD30 PC1.1 0x007ADA90 PC1.0 0x007ADF40 XB1.0 ?.
void NiPSysColorModifier::SaveBinary(NiStream& kStream)
{
    NiPSysModifier::SaveBinary(kStream);

    kStream.SaveLinkID(m_spColorData);
}
