// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysRotationModifier.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysData.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysRotationModifier.h"
#include <math.h>
#include <new>
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdlib.h>

// INIT PC1.2.1 0x00A0B500 XB1.2.1 ? PC1.2 0x00A07520 PC1.1 0x009DE900 PC1.0 0x009CD2B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40AA4 XB1.2.1 0x82A8608C PC1.2 0x00BA5428 PC1.1 0x00B637EC PC1.0 0x00B49B6C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysRotationModifier, NiPSysModifier);

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static float RotationUnitRandom()
{
    return (float)rand() / (float)RAND_MAX;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static float RotationSymmetricRandom()
{
    return 2.0f * RotationUnitRandom() - 1.0f;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x826428D8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
NiPSysRotationModifier::NiPSysRotationModifier()
    : m_fInitialRotSpeed(0.0f), m_fInitialRotSpeedVar(0.0f),
      m_fInitialRotAngle(0.0f), m_fInitialRotAngleVar(0.0f)
{
    m_kInitialAxis = NiPoint3::UNIT_X;
    m_bRandomInitialAxis = true;
    m_bRandomRotSpeedSign = false;
}

// GLOBAL PC1.2.1 0x00B40A78 XB1.2.1 ? PC1.2 0x00BA53FC PC1.1 0x00B637A0 PC1.0 0x00B49B20 XB1.0 ? `NiPSysRotationModifier::Update'::`7'::$S1. Name src: Gamebryo 1.2.2.6
// GLOBAL PC1.2.1 0x00B40A74 XB1.2.1 ? PC1.2 0x00BA53F8 PC1.1 0x00B6379C PC1.0 0x00B49B1C XB1.0 ? `NiPSysRotationModifier::Update'::`7'::fTenPi. Name src: Gamebryo 1.2.2.6
// Name src: EXE. Args src: OR PDB. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x0074DEB0 XB1.2.1 0x82642A40 PC1.2 0x00913390 PC1.1 0x00763350 PC1.0 0x00763480 XB1.0 ?.
void NiPSysRotationModifier::Update(NiTime fTime, NiPSysData* pkData)
{
    float* pfRotationAngles = pkData->GetRotationAngles();
    if (pfRotationAngles)
    {
        const float* pfRotationSpeeds = pkData->GetRotationSpeeds();
        assert(pfRotationSpeeds);

        for (unsigned short us = 0; us < pkData->GetNumParticles(); us++)
        {
            NiParticleInfo* pkCurrentParticle = &pkData->GetParticleInfo()[us];

            float& fRotationAngle = pfRotationAngles[us];

            float fDeltaTime = fTime - pkCurrentParticle->m_fLastUpdate;
            fRotationAngle += fDeltaTime * pfRotationSpeeds[us];

            // Make sure we don't accidentally get in long loop
            static const float fTenPi = 10.0f * NI_PI;
            if (fRotationAngle > fTenPi)
            {
                fRotationAngle = 0.0f;
            }
            else
            {
                while (fRotationAngle > NI_TWO_PI)
                {
                    fRotationAngle -= NI_TWO_PI;
                }
            }
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x0074DFA0 XB1.2.1 0x82642B28 PC1.2 0x00913480 PC1.1 0x00763420 PC1.0 0x00763550 XB1.0 ?.
void NiPSysRotationModifier::Initialize(NiPSysData* pkData, UInt16 usNewParticle)
{
    if (pkData->GetRotationAxes())
    {
        NiPoint3& kRotationAxis = pkData->GetRotationAxes()[usNewParticle];
        
        if (m_bRandomInitialAxis)
        {
            // This is the most random axis - is it most efficient?
            float fPhi = NiUnitRandom() * NI_PI;
            float fZ = NiCos(fPhi);
            float fHypot = NiSqrt(1.0f - fZ * fZ);
            float fTheta = NiUnitRandom() * NI_TWO_PI;
            kRotationAxis.x = fHypot * NiCos(fTheta);
            kRotationAxis.y = fHypot * NiSin(fTheta);
            kRotationAxis.z = fZ;
        }
        else
        {
            kRotationAxis = m_kInitialAxis;
        }
    }

    if (pkData->GetRotationAngles())
    {
        pkData->GetRotationAngles()[usNewParticle] = m_fInitialRotAngle +
            m_fInitialRotAngleVar * NiSymmetricRandom();
        
        float fInitialRotSpeed = m_fInitialRotSpeed + m_fInitialRotSpeedVar *
            NiSymmetricRandom();
        if (m_bRandomRotSpeedSign)
        {
            fInitialRotSpeed = (NiUnitRandom() > 0.5f) ? fInitialRotSpeed :
                -fInitialRotSpeed;
        }
        assert(pkData->GetRotationSpeeds());
        pkData->GetRotationSpeeds()[usNewParticle] = fInitialRotSpeed;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074E230 XB1.2.1 0x82642C78 PC1.2 0x00913700 PC1.1 0x007635F0 PC1.0 0x00763730 XB1.0 ?.
NiObject* NiPSysRotationModifier::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysRotationModifier* pkClone = new NiPSysRotationModifier;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0074E160 XB1.2.1 0x82642960 PC1.2 0x00913640 PC1.1 0x00763570 PC1.0 0x007636A0 XB1.0 ?.
void NiPSysRotationModifier::CopyMembers(NiPSysRotationModifier* pkDest, NiCloningProcess& kCloning)
{
    NiPSysModifier::CopyMembers(pkDest, kCloning);

    pkDest->m_fInitialRotSpeed = m_fInitialRotSpeed;
    pkDest->m_fInitialRotSpeedVar = m_fInitialRotSpeedVar;
    pkDest->m_bRandomRotSpeedSign = m_bRandomRotSpeedSign;
    pkDest->m_fInitialRotAngle = m_fInitialRotAngle;
    pkDest->m_fInitialRotAngleVar = m_fInitialRotAngleVar;
    pkDest->m_bRandomInitialAxis = m_bRandomInitialAxis;
    pkDest->m_kInitialAxis = m_kInitialAxis;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074E1C0 XB1.2.1 0x826429E8 PC1.2 0x009136A0 PC1.1 0x007635D0 PC1.0 0x00763700 XB1.0 ?.
NiObject* NiPSysRotationModifier::CreateObject()
{
    return new NiPSysRotationModifier;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0074E390 XB1.2.1 0x82642E30 PC1.2 0x00913860 PC1.1 0x00763710 PC1.0 0x00763850 XB1.0 ?.
void NiPSysRotationModifier::LoadBinary(NiStream& kStream)
{
    NiPSysModifier::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_fInitialRotSpeed);

    if (kStream.GetFileVersion() >= NiStream::GetVersion(20, 0, 0, 2))
    {
        NiStreamLoadBinary(kStream, m_fInitialRotSpeedVar);
        NiStreamLoadBinary(kStream, m_fInitialRotAngle);
        NiStreamLoadBinary(kStream, m_fInitialRotAngleVar);

        NiBool bRandomRotSpeedSign;
        NiStreamLoadBinary(kStream, bRandomRotSpeedSign);
        m_bRandomRotSpeedSign = (bRandomRotSpeedSign != 0);
    }

    NiBool bRandomInitialAxis;
    NiStreamLoadBinary(kStream, bRandomInitialAxis);
    m_bRandomInitialAxis = (bRandomInitialAxis != 0);
    m_kInitialAxis.LoadBinary(kStream);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0074E2B0 XB1.2.1 0x82642CC8 PC1.2 0x00913780 PC1.1 0x00763640 PC1.0 0x00763780 XB1.0 ?.
void NiPSysRotationModifier::PostLinkObject(NiStream& kStream)
{
    NiPSysModifier::PostLinkObject(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(20, 0, 0, 2))
    {
        // Set the rotation speed for all active particles.
        float* pfRotationSpeeds = ((NiPSysData*)
            m_pkTarget->GetModelData())->GetRotationSpeeds();
        if (pfRotationSpeeds)
        {
            for (unsigned short us = 0; us < m_pkTarget->GetNumParticles();
                us++)
            {
                pfRotationSpeeds[us] = m_fInitialRotSpeed;
            }
        }
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0074E4A0 XB1.2.1 0x82642F78 PC1.2 0x00913970 PC1.1 0x00763810 PC1.0 0x00763950 XB1.0 ?.
void NiPSysRotationModifier::SaveBinary(NiStream& kStream)
{
    NiPSysModifier::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_fInitialRotSpeed);
    NiStreamSaveBinary(kStream, m_fInitialRotSpeedVar);
    NiStreamSaveBinary(kStream, m_fInitialRotAngle);
    NiStreamSaveBinary(kStream, m_fInitialRotAngleVar);
    NiStreamSaveBinary(kStream, NiBool(m_bRandomRotSpeedSign));
    NiStreamSaveBinary(kStream, NiBool(m_bRandomInitialAxis));
    m_kInitialAxis.SaveBinary(kStream);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0074E310 XB1.2.1 0x82642D68 PC1.2 0x009137E0 PC1.1 0x00763690 PC1.0 0x007637D0 XB1.0 ?.
bool NiPSysRotationModifier::IsEqual(NiObject* pkObject)
{
    if (!NiPSysModifier::IsEqual(pkObject))
    {
        return false;
    }

    NiPSysRotationModifier* pkDest = (NiPSysRotationModifier*) pkObject;

    if (pkDest->m_fInitialRotSpeed != m_fInitialRotSpeed ||
        pkDest->m_fInitialRotSpeedVar != m_fInitialRotSpeedVar ||
        pkDest->m_bRandomRotSpeedSign != m_bRandomRotSpeedSign ||
        pkDest->m_fInitialRotAngle != m_fInitialRotAngle ||
        pkDest->m_fInitialRotAngleVar != m_fInitialRotAngleVar ||
        pkDest->m_bRandomInitialAxis != m_bRandomInitialAxis ||
        pkDest->m_kInitialAxis != m_kInitialAxis)
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0074E590 XB1.2.1 0x82643098 PC1.2 0x00913A60 PC1.1 0x00763900 PC1.0 0x00763A40 XB1.0 ?.
void NiPSysRotationModifier::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysModifier::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysRotationModifier::ms_RTTI
        .GetName()));

    pkStrings->Add(NiGetViewerString("Initial Rotation Speed",
        m_fInitialRotSpeed));
    pkStrings->Add(NiGetViewerString("Initial Rotation Speed Variation",
        m_fInitialRotSpeedVar));
    pkStrings->Add(NiGetViewerString("Random Rot Speed Sign",
        m_bRandomRotSpeedSign));
    pkStrings->Add(NiGetViewerString("Initial Rotation Angle",
        m_fInitialRotAngle));
    pkStrings->Add(NiGetViewerString("Initial Rotation Angle Variation",
        m_fInitialRotAngleVar));
    pkStrings->Add(NiGetViewerString("Random Initial Axis",
        m_bRandomInitialAxis));
    pkStrings->Add(m_kInitialAxis.GetViewerString("Initial Axis"));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074E220 XB1.2.1 ? PC1.2 F0x0091ACC0 PC1.1 F0x00770810 PC1.0 0x00763720 XB1.0 ?.
void NiPSysRotationModifier::LinkObject(NiStream& kStream)
{
    NiPSysModifier::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EC2C0 XB1.2.1 ? PC1.2 F0x0091C400 PC1.1 F0x00770820 PC1.0 F0x007AF4B0 XB1.0 ?.
bool NiPSysRotationModifier::RegisterStreamables(NiStream& kStream)
{
    return NiPSysModifier::RegisterStreamables(kStream);
}
