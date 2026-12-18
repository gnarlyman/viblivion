// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysGravityModifier.cpp).
#include <assert.h>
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
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysGravityModifier.h"
#include <math.h>
#include <new>
#include "SDK/BSMemory/MemoryHeap.h"

// INIT PC1.2.1 0x00A0BB40 XB1.2.1 ? PC1.2 0x00A07B60 PC1.1 0x009DF020 PC1.0 0x009CD9F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40C3C XB1.2.1 0x82A860DC PC1.2 0x00BA55C0 PC1.1 0x00B639BC PC1.0 0x00B49D44 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysGravityModifier, NiPSysModifier);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00750B50 XB1.2.1 0x8264A748 PC1.2 0x00916170 PC1.1 0x0076B130 PC1.0 0x0076B430 XB1.0 ?.
NiPSysGravityModifier::NiPSysGravityModifier() : m_pkGravityObj(NULL),
    m_kGravityAxis(NiPoint3::UNIT_X), m_fDecay(0.0f), m_fStrength(1.0f),
    m_eType(FORCE_PLANAR),m_fTurbulence(0.0f), m_fScale(1.0f)
{
}

// Name src: EXE. Args src: OR PDB. Locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00750BC0 XB1.2.1 0x8264A950 PC1.2 0x009161E0 PC1.1 0x0076B1C0 PC1.0 0x0076B4A0 XB1.0 ?.
void NiPSysGravityModifier::Update(NiTime fTime, NiPSysData* pkData)
{

    if ((pkData->GetNumParticles() == 0) || (!m_pkGravityObj))
        return;

    NiPoint3 kDirection;
    NiTransform kGravity = m_pkGravityObj->GetWorldTransform();
    NiTransform kPSys = m_pkTarget->GetWorldTransform();
    NiTransform kInvPSys;
    kPSys.Invert(kInvPSys);

    NiTransform kGravityToPSys = kInvPSys * kGravity;
    
    NiPoint3 kPosition = kGravityToPSys.m_Translate;
    kDirection = kGravityToPSys.m_Rotate * m_kGravityAxis;
    kDirection.Unitize();

    float fStrength = m_fStrength * 1.6f;
    const unsigned short usNumParticles = pkData->GetNumParticles();
    unsigned short us;

    switch (m_eType)
    {
    case FORCE_PLANAR:
        {

            // No Decay No Turbulence
            if ((m_fDecay == 0.0f) && (m_fTurbulence == 0.0f))
            {
                NiParticleInfo* pkCurrentParticle = pkData->GetParticleInfo();
                
                for (us = 0; us < usNumParticles; us++, pkCurrentParticle++)
                {
                    pkCurrentParticle->m_kVelocity += kDirection *
                        (fStrength * (fTime -
                        pkCurrentParticle->m_fLastUpdate));
                }
            }

            // No Decay Turbulence
            else if ((m_fDecay == 0.0f) && (m_fTurbulence != 0.0f))
            {
                NiParticleInfo* pkCurrentParticle = pkData->GetParticleInfo();
                NiPoint3 kTurbulence;
                
                float fTurbulenceScale = m_fTurbulence * m_fScale * 500.0f;

                for (us = 0; us < usNumParticles; us++, pkCurrentParticle++)
                {
            
                    kTurbulence = NiPoint3(NiSymmetricRandom() * fTurbulenceScale, NiSymmetricRandom() * fTurbulenceScale, NiSymmetricRandom() * fTurbulenceScale);

                    pkCurrentParticle->m_kVelocity += (kTurbulence +
                        (kDirection * fStrength)) * (fTime -
                        pkCurrentParticle->m_fLastUpdate);
                }
            }

            // Decay No Turbulence
            else if ((m_fDecay != 0.0f) && (m_fTurbulence == 0.0f))
            {

                NiParticleInfo* pkCurrentParticle = pkData->GetParticleInfo();
                NiPoint3* pkParticlePosition = pkData->GetVertices();
                float fDecay;
                
                for (us = 0; us < usNumParticles; us++, pkCurrentParticle++,
                    pkParticlePosition++)
                {
                    NiPoint3 kDir = kPosition - *pkParticlePosition;

                    float fDist = kDirection * kDir;
                    if (fDist < 0.0f)
                        fDecay = NiExp(m_fDecay * fDist);
                    else
                        fDecay = NiExp(-m_fDecay * fDist);
                    
                    pkCurrentParticle->m_kVelocity += kDirection * 
                        (fStrength * fDecay * (fTime - 
                        pkCurrentParticle->m_fLastUpdate));
                }

            }
            // Decay And Turbulence
            else if ((m_fDecay != 0.0f) && (m_fTurbulence != 0.0f))
            {

                NiParticleInfo* pkCurrentParticle = pkData->GetParticleInfo();
                NiPoint3* pkParticlePosition = pkData->GetVertices();
                
                NiPoint3 kTurbulence;
                
                float fTurbulenceScale = m_fTurbulence * m_fScale * 500.0f;
                float fDecay;

                for (us = 0; us < usNumParticles; us++, pkCurrentParticle++,
                    pkParticlePosition++)
                {
            
                    kTurbulence.x = NiSymmetricRandom() * fTurbulenceScale;
                    kTurbulence.y = NiSymmetricRandom() * fTurbulenceScale;
                    kTurbulence.z = NiSymmetricRandom() * fTurbulenceScale;

                    NiPoint3 kDir = kPosition - *pkParticlePosition;

                    float fDist = kDirection * kDir;
                    if (fDist < 0.0f)
                        fDecay = NiExp(m_fDecay * fDist);
                    else
                        fDecay = NiExp(-m_fDecay * fDist);
                    
                    pkCurrentParticle->m_kVelocity += (kTurbulence +
                        (kDirection * fStrength * fDecay)) * (fTime -
                        pkCurrentParticle->m_fLastUpdate);
                }

            }

            break;
        }
    case FORCE_SPHERICAL:
        {

            // No Decay No Turbulence
            if ((m_fDecay == 0.0f) && (m_fTurbulence == 0.0f))
            {
                NiParticleInfo* pkCurrentParticle = pkData->GetParticleInfo();
                NiPoint3* pkParticlePosition = pkData->GetVertices();
                
                for (us = 0; us < usNumParticles; us++, pkCurrentParticle++,
                    pkParticlePosition++)
                {
                    NiPoint3 kDir = kPosition - *pkParticlePosition;
                    kDir.Unitize();

                    pkCurrentParticle->m_kVelocity += kDir * (fStrength *
                        (fTime - pkCurrentParticle->m_fLastUpdate));
                }
            }

            // No Decay Turbulence
            else if ((m_fDecay == 0.0f) && (m_fTurbulence != 0.0f))
            {
                NiParticleInfo* pkCurrentParticle = pkData->GetParticleInfo();
                NiPoint3* pkParticlePosition = pkData->GetVertices();
                NiPoint3 kTurbulence;
                
                float fTurbulenceScale = m_fTurbulence * m_fScale * 500.0f;

                for (us = 0; us < usNumParticles; us++, pkCurrentParticle++,
                    pkParticlePosition++)
                {
                    NiPoint3 kDir = kPosition - *pkParticlePosition;
                    kDirection.Unitize();
            
                    kTurbulence = NiPoint3(NiSymmetricRandom() * fTurbulenceScale, NiSymmetricRandom() * fTurbulenceScale, NiSymmetricRandom() * fTurbulenceScale);

                    pkCurrentParticle->m_kVelocity += (kTurbulence + (kDir *
                        fStrength)) * (fTime -
                        pkCurrentParticle->m_fLastUpdate);
                }
            }

            // Decay No Turbulence
            else if ((m_fDecay != 0.0f) && (m_fTurbulence == 0.0f))
            {

                NiParticleInfo* pkCurrentParticle = pkData->GetParticleInfo();
                NiPoint3* pkParticlePosition = pkData->GetVertices();
                float fDecay;
                
                for (us = 0; us < usNumParticles; us++, pkCurrentParticle++,
                    pkParticlePosition++)
                {
                    NiPoint3 kDir = kPosition - *pkParticlePosition;
                    float fDist = kDir.Unitize();

                    fDecay = NiExp(-m_fDecay * fDist);
                    
                    pkCurrentParticle->m_kVelocity += kDir * (fStrength *
                        fDecay * (fTime - pkCurrentParticle->m_fLastUpdate));
                }

            }
            // Decay And Turbulence
            else if ((m_fDecay != 0.0f) && (m_fTurbulence != 0.0f))
            {

                NiParticleInfo* pkCurrentParticle = pkData->GetParticleInfo();
                NiPoint3* pkParticlePosition = pkData->GetVertices();
                
                NiPoint3 kTurbulence;
                
                float fTurbulenceScale = m_fTurbulence * m_fScale * 500.0f;
                float fDecay;

                for (us = 0; us < usNumParticles; us++, pkCurrentParticle++,
                    pkParticlePosition++)
                {
            
                    kTurbulence.x = NiSymmetricRandom() * fTurbulenceScale;
                    kTurbulence.y = NiSymmetricRandom() * fTurbulenceScale;
                    kTurbulence.z = NiSymmetricRandom() * fTurbulenceScale;

                    NiPoint3 kDir = kPosition - *pkParticlePosition;
                    float fDist = kDir.Unitize();

                    fDecay = NiExp(-m_fDecay * fDist);
                    
                    pkCurrentParticle->m_kVelocity += (kTurbulence + 
                        (kDirection * fStrength * fDecay)) * (fTime -
                        pkCurrentParticle->m_fLastUpdate);
                }

            }
            
            break;
        }
    default:
        {
            // Unknown force type.
            assert(false);
            break;
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00751800 XB1.2.1 0x8264A900 PC1.2 0x00916E20 PC1.1 0x0076BB70 PC1.0 0x0076BE50 XB1.0 ?.
NiObject* NiPSysGravityModifier::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysGravityModifier* pkClone = new NiPSysGravityModifier;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name src: inferred. Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x8264A7D8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void NiPSysGravityModifier::CopyMembers(NiPSysGravityModifier* pkDest,
    NiCloningProcess& kCloning)
{
    NiPSysModifier::CopyMembers(pkDest, kCloning);
    pkDest->m_kGravityAxis = m_kGravityAxis;
    pkDest->m_fDecay = m_fDecay;
    pkDest->m_fStrength = m_fStrength;
    pkDest->m_eType = m_eType;
    pkDest->m_fTurbulence = m_fTurbulence;
    pkDest->m_fScale = m_fScale;
    
}

// Name src: Gamebryo 2.6.0.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static NiPoint3 AddPoint(const NiPoint3& a, const NiPoint3& b)
{
    NiPoint3 result(a.x + b.x, a.y + b.y, a.z + b.z);
    return result;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static NiPoint3 SubPoint(const NiPoint3& a, const NiPoint3& b)
{
    NiPoint3 result(a.x - b.x, a.y - b.y, a.z - b.z);
    return result;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static NiPoint3 ScalePoint(const NiPoint3& point, float scale)
{
    NiPoint3 result(point.x * scale, point.y * scale, point.z * scale);
    return result;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static float DotPoint(const NiPoint3& a, const NiPoint3& b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x00753800 XB1.2.1 ? PC1.2 F0x00919740 PC1.1 F0x007A73A0 PC1.0 F0x007A8D00 XB1.0 ?.
void NiPSysGravityModifier::ProcessClone(NiCloningProcess& kCloning)
{
    NiPSysModifier::ProcessClone(kCloning);
    NiObject* pkClone;
    kCloning.m_pkCloneMap->GetAt(this, pkClone);
    NiPSysGravityModifier* pkDest = static_cast<NiPSysGravityModifier*>(pkClone);
    if (m_pkGravityObj)
    {
        if (kCloning.m_pkCloneMap->GetAt(m_pkGravityObj, pkClone))
            pkDest->m_pkGravityObj = static_cast<NiAVObject*>(pkClone);
        else
            pkDest->m_pkGravityObj = m_pkGravityObj;
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00750BA0 XB1.2.1 0x8264A858 PC1.2 0x009161C0 PC1.1 0x0076B180 PC1.0 0x0076B480 XB1.0 ?.
NiObject* NiPSysGravityModifier::CreateObject()
{
    return new NiPSysGravityModifier;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00751920 XB1.2.1 0x8264B388 PC1.2 0x00916F40 PC1.1 0x0076BC90 PC1.0 0x0076BF70 XB1.0 ?.
void NiPSysGravityModifier::LoadBinary(NiStream& kStream)
{
    NiPSysModifier::LoadBinary(kStream);

    kStream.ReadLinkID();   // m_pkGravityObj
    m_kGravityAxis.LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_fDecay);
    NiStreamLoadBinary(kStream, m_fStrength);
    NiStreamLoadEnum(kStream, m_eType);

    if (kStream.GetFileVersion() >= NiStream::GetVersion(10, 0, 1, 14))
    {
        NiStreamLoadBinary(kStream, m_fTurbulence);
        NiStreamLoadBinary(kStream, m_fScale);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0075E870 XB1.2.1 ? PC1.2 F0x00923E20 PC1.1 F0x007AC120 PC1.0 F0x00811480 XB1.0 ?.
void NiPSysGravityModifier::LinkObject(NiStream& kStream)
{
    NiPSysModifier::LinkObject(kStream);
    m_pkGravityObj = (NiAVObject*)kStream.GetObjectFromLinkID();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00751A00 XB1.2.1 0x8264B490 PC1.2 0x00917020 PC1.1 0x0076BD60 PC1.0 0x0076C040 XB1.0 ?.
void NiPSysGravityModifier::SaveBinary(NiStream& kStream)
{
    NiPSysModifier::SaveBinary(kStream);

    kStream.SaveLinkID(m_pkGravityObj);
    m_kGravityAxis.SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_fDecay);
    NiStreamSaveBinary(kStream, m_fStrength);
    NiStreamSaveEnum(kStream, m_eType);
    NiStreamSaveBinary(kStream, m_fTurbulence);
    NiStreamSaveBinary(kStream, m_fScale);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00751870 XB1.2.1 0x8264B240 PC1.2 0x00916E90 PC1.1 0x0076BBE0 PC1.0 0x0076BEC0 XB1.0 ?.
bool NiPSysGravityModifier::IsEqual(NiObject* pkObject)
{
    if (!NiPSysModifier::IsEqual(pkObject))
    {
        return false;
    }

    NiPSysGravityModifier* pkDest = (NiPSysGravityModifier*) pkObject;

    if ((m_pkGravityObj && !pkDest->m_pkGravityObj) ||
        (!m_pkGravityObj && pkDest->m_pkGravityObj) ||
        (m_pkGravityObj && pkDest->m_pkGravityObj &&
            !m_pkGravityObj->IsEqual(pkDest->m_pkGravityObj)))
    {
        return false;
    }

    if (pkDest->m_kGravityAxis != m_kGravityAxis ||
        pkDest->m_fDecay != m_fDecay ||
        pkDest->m_fStrength != m_fStrength ||
        pkDest->m_eType != m_eType ||
        pkDest->m_fTurbulence != m_fTurbulence ||
        pkDest->m_fScale != m_fScale)
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00751AD0 XB1.2.1 0x8264B590 PC1.2 0x009170F0 PC1.1 0x0076BE20 PC1.0 0x0076C100 XB1.0 ?.
void NiPSysGravityModifier::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysModifier::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(
        NiPSysGravityModifier::ms_RTTI.GetName()));

    const char* pcGravityObj;
    if (m_pkGravityObj)
    {
        pcGravityObj = m_pkGravityObj->GetName();
    }
    else
    {
        pcGravityObj = "None";
    }
    pkStrings->Add(NiGetViewerString("Gravity Object", pcGravityObj));
    pkStrings->Add(m_kGravityAxis.GetViewerString("Gravity Axis"));
    pkStrings->Add(NiGetViewerString("Decay", m_fDecay));
    pkStrings->Add(NiGetViewerString("Strength", m_fStrength));
    pkStrings->Add(NiGetViewerString("Turbulence", m_fTurbulence));
    pkStrings->Add(NiGetViewerString("TurbulenceScale", m_fScale));
    const char* pcForceType = NULL;
    if (m_eType == FORCE_PLANAR)
    {
        pcForceType = "FORCE_PLANAR";
    }
    else if (m_eType == FORCE_SPHERICAL)
    {
        pcForceType = "FORCE_SPHERICAL";
    }
    else
    {
        pcForceType = "Unknown";
    }
    pkStrings->Add(NiGetViewerString("Force Type", pcForceType));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EC2C0 XB1.2.1 ? PC1.2 F0x0091C400 PC1.1 F0x00770820 PC1.0 F0x007AF4B0 XB1.0 ?.
bool NiPSysGravityModifier::RegisterStreamables(NiStream& kStream)
{
    return NiPSysModifier::RegisterStreamables(kStream);
}
