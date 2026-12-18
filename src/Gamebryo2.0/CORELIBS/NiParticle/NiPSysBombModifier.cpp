// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysBombModifier.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysBombModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysData.h"
#include <math.h>
#include <new>
#include "SDK/BSMemory/MemoryHeap.h"

// INIT PC1.2.1 0x00A0F510 XB1.2.1 ? PC1.2 0x00A0B530 PC1.1 0x009E8120 PC1.0 0x009D6AF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B41A28 XB1.2.1 0x82A86398 PC1.2 0x00BA63AC PC1.1 0x00B6673C PC1.0 0x00B4CABC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysBombModifier, NiPSysModifier);

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x826576B8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
NiPSysBombModifier::NiPSysBombModifier()
    : m_pkBombObj(0), m_kBombAxis(NiPoint3::UNIT_X), m_fDecay(0.0f),
      m_fDeltaV(0.0f), m_eDecayType(NONE),
      m_eSymmType(SPHERICAL)
{
}

// Name src: EXE. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075B2C0 XB1.2.1 0x826578D0 PC1.2 0x00920900 PC1.1 0x007AE990 PC1.0 0x007AEA60 XB1.0 ?.
void NiPSysBombModifier::Update(NiTime fTime, NiPSysData* pkData)
{
    NiPoint3 kPosition = NiPoint3::ZERO;
    NiPoint3 kDirection = m_kBombAxis;
    if (pkData->GetNumParticles() > 0 && m_pkBombObj)
    {
        NiTransform kBomb = m_pkBombObj->GetWorldTransform();
        NiTransform kPSys = m_pkTarget->GetWorldTransform();
        NiTransform kInvPSys;
        kPSys.Invert(kInvPSys);
        NiTransform kBombToPSys = kInvPSys * kBomb;

        kPosition = kBombToPSys.m_Translate;
        kDirection = kBombToPSys.m_Rotate * m_kBombAxis;
        kDirection.Unitize();
    }

    for (unsigned short us = 0; us < pkData->GetNumParticles(); us++)
    {
        NiParticleInfo* pkCurrentParticle = &pkData->GetParticleInfo()[us];

        NiTime fStart = pkCurrentParticle->m_fLastUpdate;
        NiTime fEnd = fTime;

        if (fEnd > fStart)
        {
            float fActiveTime = fEnd - fStart;

            NiPoint3 kDir = pkData->GetVertices()[us] - kPosition;
            float fDist = kDir.Length();
            NiPoint3 kForce;            
            if (m_eDecayType == NONE || (fDist <= m_fDecay))
            {
                switch (m_eSymmType)
                {
                    case SPHERICAL:
                        kForce = kDir / fDist;
                        break;
                    case PLANAR:
                        fDist = kDirection * kDir;
                        if (fDist < 0.0f)
                        {
                            fDist = -fDist;
                            kForce = -kDirection;
                        }
                        else
                        {
                            kForce = kDirection;
                        }
                        break;
                    case CYLINDRICAL:
                        // Subtract off the vector component along the
                        // cylinder axis
                        fDist = kDirection * kDir;

                        kForce = kDir - fDist * kDirection;

                        fDist = kForce.Length();
                        if (fDist != 0.0f)
                        {
                            kForce /= fDist;
                        }
                        break;
                    default:
                        assert(false);
                        break;
                }

                float fDecay = 1.0f;
                if (m_eDecayType == LINEAR)
                {
                    fDecay = (m_fDecay - fDist) / m_fDecay;
                }
                else if (m_eDecayType == EXPONENTIAL)
                {
                    fDecay = NiExp(-fDist / m_fDecay);
                }

                // we modify the velocity by multiplying the following;
                // 1) fDecay - a multiplier between 0 and 1 based off of
                //  how far the particle is from the bomb
                // 2) kForce - a vector representing the direction of force
                //  this is a unit vector.
                // 3) m_fDeltaV - the strength value exported from the modeling
                //  package.  This value is in units of mass / time^2

                pkCurrentParticle->m_kVelocity += 
                    fDecay * m_fDeltaV * fActiveTime * kForce;
            }
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075B740 XB1.2.1 0x82657808 PC1.2 0x00920D80 PC1.1 0x007AED90 PC1.0 0x007AEE60 XB1.0 ?.
NiObject* NiPSysBombModifier::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysBombModifier* pkClone = new NiPSysBombModifier;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82657738 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void NiPSysBombModifier::CopyMembers(NiPSysBombModifier* pkDest,
    NiCloningProcess& kCloning)
{
    NiPSysModifier::CopyMembers(pkDest, kCloning);
    pkDest->m_kBombAxis = m_kBombAxis;
    pkDest->m_fDecay = m_fDecay;
    pkDest->m_fDeltaV = m_fDeltaV;
    pkDest->m_eDecayType = m_eDecayType;
    pkDest->m_eSymmType = m_eSymmType;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075B7E0 XB1.2.1 0x82657858 PC1.2 0x00920E20 PC1.1 0x007AEE30 PC1.0 0x007AEF00 XB1.0 ?.
void NiPSysBombModifier::ProcessClone(NiCloningProcess& kCloning)
{
    NiPSysModifier::ProcessClone(kCloning);

    NiObject* pkClone;
    bool bCloned = kCloning.m_pkCloneMap->GetAt(this, pkClone);
    assert(bCloned);
    NiPSysBombModifier* pkDest = (NiPSysBombModifier*) pkClone;

    bCloned = kCloning.m_pkCloneMap->GetAt(m_pkBombObj, pkClone);
    if (bCloned)
    {
        pkDest->m_pkBombObj = (NiAVObject*) pkClone;
    }
    else
    {
        pkDest->m_pkBombObj = m_pkBombObj;
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075B260 XB1.2.1 0x826577B0 PC1.2 0x009208A0 PC1.1 0x007AE930 PC1.0 0x007AEA00 XB1.0 ?.
NiObject* NiPSysBombModifier::CreateObject()
{
    return new NiPSysBombModifier;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075B8C0 XB1.2.1 0x82657E00 PC1.2 0x00920F00 PC1.1 0x007AEF10 PC1.0 0x007AEFE0 XB1.0 ?.
void NiPSysBombModifier::LoadBinary(NiStream& kStream)
{
    NiPSysModifier::LoadBinary(kStream);

    kStream.ReadLinkID();   // m_pkBombObj
    m_kBombAxis.LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_fDecay);
    NiStreamLoadBinary(kStream, m_fDeltaV);
    NiStreamLoadEnum(kStream, m_eDecayType);
    NiStreamLoadEnum(kStream, m_eSymmType);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075B970 XB1.2.1 0x82657ED8 PC1.2 0x00920FB0 PC1.1 0x007AEFC0 PC1.0 0x007AF090 XB1.0 ?.
void NiPSysBombModifier::SaveBinary(NiStream& kStream)
{
    NiPSysModifier::SaveBinary(kStream);

    kStream.SaveLinkID(m_pkBombObj);
    m_kBombAxis.SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_fDecay);
    NiStreamSaveBinary(kStream, m_fDeltaV);
    NiStreamSaveEnum(kStream, m_eDecayType);
    NiStreamSaveEnum(kStream, m_eSymmType);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075B830 XB1.2.1 0x82657CC8 PC1.2 0x00920E70 PC1.1 0x007AEE80 PC1.0 0x007AEF50 XB1.0 ?.
bool NiPSysBombModifier::IsEqual(NiObject* pkObject)
{
    if (!NiPSysModifier::IsEqual(pkObject))
    {
        return false;
    }

    NiPSysBombModifier* pkDest = (NiPSysBombModifier*) pkObject;

    if ((m_pkBombObj && !pkDest->m_pkBombObj) ||
        (!m_pkBombObj && pkDest->m_pkBombObj) ||
        (m_pkBombObj && pkDest->m_pkBombObj &&
            !m_pkBombObj->IsEqual(pkDest->m_pkBombObj)))
    {
        return false;
    }

    if (m_kBombAxis != pkDest->m_kBombAxis ||
        m_fDecay != pkDest->m_fDecay ||
        m_fDeltaV != pkDest->m_fDeltaV ||
        m_eDecayType != pkDest->m_eDecayType ||
        m_eSymmType != pkDest->m_eSymmType)
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0075BA20 XB1.2.1 0x82657FB0 PC1.2 0x00921060 PC1.1 0x007AF060 PC1.0 0x007AF130 XB1.0 ?.
void NiPSysBombModifier::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysModifier::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysBombModifier::ms_RTTI.GetName()));

    const char* pcBombObj;
    if (m_pkBombObj)
    {
        pcBombObj = m_pkBombObj->GetName();
    }
    else
    {
        pcBombObj = "None";
    }
    pkStrings->Add(NiGetViewerString("Bomb Object", pcBombObj));
    pkStrings->Add(m_kBombAxis.GetViewerString("Bomb Axis"));
    pkStrings->Add(NiGetViewerString("Decay", m_fDecay));
    pkStrings->Add(NiGetViewerString("DeltaV", m_fDeltaV));
    const char* pcDecayType;
    switch (m_eDecayType)
    {
    case NONE: pcDecayType = "NONE"; break;
    case LINEAR: pcDecayType = "LINEAR"; break;
    case EXPONENTIAL: pcDecayType = "EXPONENTIAL"; break;
    default: pcDecayType = "Unknown"; break;
    }
    pkStrings->Add(NiGetViewerString("Decay Type", pcDecayType));
    const char* pcSymmType;
    switch (m_eSymmType)
    {
        case SPHERICAL:
            pcSymmType = "SPHERICAL";
            break;
        case CYLINDRICAL:
            pcSymmType = "CYLINDRICAL";
            break;
        case PLANAR:
            pcSymmType = "PLANAR";
            break;
        default:
            pcSymmType = "Unknown";
            break;
    }
    pkStrings->Add(NiGetViewerString("Symmetry Type", pcSymmType));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 F0x0075E870 XB1.2.1 ? PC1.2 F0x00923E20 PC1.1 F0x007AC120 PC1.0 F0x00811480 XB1.0 ?.
void NiPSysBombModifier::LinkObject(NiStream& kStream)
{
    NiPSysModifier::LinkObject(kStream);
    m_pkBombObj = static_cast<NiAVObject*>(kStream.GetObjectFromLinkID());
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EC2C0 XB1.2.1 ? PC1.2 F0x0091C400 PC1.1 F0x00770820 PC1.0 F0x007AF4B0 XB1.0 ?.
bool NiPSysBombModifier::RegisterStreamables(NiStream& kStream)
{
    return NiPSysModifier::RegisterStreamables(kStream);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x004707E0 XB1.2.1 ? PC1.2 0x004706D0 PC1.1 0x00469B70 PC1.0 0x0067D6E0 XB1.0 ?.
