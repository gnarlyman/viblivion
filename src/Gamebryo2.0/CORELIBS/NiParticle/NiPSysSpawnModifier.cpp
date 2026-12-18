// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysSpawnModifier.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysData.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysSpawnModifier.h"
#include <math.h>
#include <new>
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdlib.h>

// INIT PC1.2.1 0x00A0BCD0 XB1.2.1 ? PC1.2 0x00A07CF0 PC1.1 0x009DF270 PC1.0 0x009CDC40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40C84 XB1.2.1 0x82A860E4 PC1.2 0x00BA5608 PC1.1 0x00B63AC4 PC1.0 0x00B49E4C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysSpawnModifier, NiPSysModifier);

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static float SpawnUnitRandom()
{
    return (float)rand() / (float)RAND_MAX;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static NiPoint3 TransformPoint(const NiTransform& transform,
    const NiPoint3& point)
{
    NiPoint3 result = transform.m_Rotate * point;
    result.x = transform.m_Translate.x + transform.m_fScale * result.x;
    result.y = transform.m_Translate.y + transform.m_fScale * result.y;
    result.z = transform.m_Translate.z + transform.m_fScale * result.z;
    return result;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static NiMatrix3 MatrixIdentity()
{
    NiMatrix3 result;
    result.SetEntry(0, 0, 1.0f); result.SetEntry(0, 1, 0.0f); result.SetEntry(0, 2, 0.0f);
    result.SetEntry(1, 0, 0.0f); result.SetEntry(1, 1, 1.0f); result.SetEntry(1, 2, 0.0f);
    result.SetEntry(2, 0, 0.0f); result.SetEntry(2, 1, 0.0f); result.SetEntry(2, 2, 1.0f);
    return result;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static NiMatrix3 MatrixAdd(const NiMatrix3& left, const NiMatrix3& right)
{
    NiMatrix3 result;
    for (UInt32 row = 0; row < 3; ++row)
        for (UInt32 col = 0; col < 3; ++col)
            result.SetEntry(row, col, left.GetEntry(row, col) + right.GetEntry(row, col));
    return result;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static NiMatrix3 MatrixSubtract(const NiMatrix3& left,
    const NiMatrix3& right)
{
    NiMatrix3 result;
    for (UInt32 row = 0; row < 3; ++row)
        for (UInt32 col = 0; col < 3; ++col)
            result.SetEntry(row, col, left.GetEntry(row, col) - right.GetEntry(row, col));
    return result;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static NiMatrix3 MatrixScale(const NiMatrix3& matrix, float scale)
{
    NiMatrix3 result;
    for (UInt32 row = 0; row < 3; ++row)
        for (UInt32 col = 0; col < 3; ++col)
            result.SetEntry(row, col, matrix.GetEntry(row, col) * scale);
    return result;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static NiPoint3 CrossPoint(const NiPoint3& left, const NiPoint3& right)
{
    NiPoint3 result(
        left.y * right.z - left.z * right.y,
        left.z * right.x - left.x * right.z,
        left.x * right.y - left.y * right.x);
    return result;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x8264B818 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
NiPSysSpawnModifier::NiPSysSpawnModifier()
    : m_usNumSpawnGenerations(1), m_fPercentageSpawned(1.0f),
      m_usMinNumToSpawn(1), m_usMaxNumToSpawn(1),
      m_fSpawnSpeedChaos(0.0f), m_fSpawnDirChaos(0.0f),
      m_fLifeSpan(0.0f), m_fLifeSpanVar(0.0f)
{
}

// Name src: EXE. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
void NiPSysSpawnModifier::Update(NiTime, NiPSysData*)
{
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00751DF0 XB1.2.1 0x8264BA78 PC1.2 0x00917410 PC1.1 0x007708C0 PC1.0 0x00770B20 XB1.0 ?.
void NiPSysSpawnModifier::SpawnParticles(NiTime fCurrentTime, NiTime fSpawnTime, UInt16 usOldIndex, NiParticleSystem* pkOldPSystem)
{
    NiPSysData* pkOldData = (NiPSysData*) pkOldPSystem->GetModelData();
    NiParticleInfo* pkOldParticle = &pkOldData->GetParticleInfo()[usOldIndex];

    // Do not spawn if exceeded number of spawn generations or percentage
    // spawned.
    if (pkOldParticle->m_usGeneration >= m_usNumSpawnGenerations ||
        NiUnitRandom() > m_fPercentageSpawned)
    {
        return;
    }

    // Determine number to spawn.
    assert(m_usMaxNumToSpawn >= m_usMinNumToSpawn);
    float fVariation = NiUnitRandom() * (m_usMaxNumToSpawn -
        m_usMinNumToSpawn);
    unsigned short usVariation = (unsigned short) fVariation;
    if (NiFmod(fVariation, 1.0f) > 0.5f)
    {
        usVariation++;
    }
    unsigned short usNumToSpawn = m_usMinNumToSpawn + usVariation;
    if (usNumToSpawn == 0)
    {
        usNumToSpawn = 1;
    }

    // Spawn particles.
    for (unsigned short us = 0; us < usNumToSpawn; us++)
    {
        SpawnParticle(fCurrentTime, fSpawnTime, usOldIndex, pkOldPSystem);
    }
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00751F10 XB1.2.1 0x8264BBA8 PC1.2 0x00917530 PC1.1 0x007709A0 PC1.0 0x00770C00 XB1.0 ?.
void NiPSysSpawnModifier::SpawnParticle(NiTime fCurrentTime, NiTime fSpawnTime, unsigned short usOldIndex, NiParticleSystem* pkOldPSystem)
{
    NiPSysData* pkOldData = static_cast<NiPSysData*>(pkOldPSystem->GetModelData());
    NiParticleInfo* pkOldParticle = &pkOldData->GetParticleInfo()[usOldIndex];
    NiPoint3* pkOldVerts = pkOldData->GetVertices();
    NiColorA* pkOldColors = pkOldData->GetColors();
    float* pfOldRadii = pkOldData->GetRadii();
    float* pfOldSizes = pkOldData->GetSizes();
    float* pfOldRotationAngles = pkOldData->GetRotationAngles();
    NiPoint3* pkOldRotationAxes = pkOldData->GetRotationAxes();
    float* pfOldRotationSpeeds = pkOldData->GetRotationSpeeds();

    NiPoint3 kOldPosition = pkOldVerts[usOldIndex];
    NiPoint3 kOldVelocity = pkOldParticle->m_kVelocity;

    if (pkOldPSystem != m_pkTarget)
    {
        NiTransform kOldXForm = pkOldPSystem->GetWorldTransform();
        kOldPosition = kOldXForm * kOldPosition;
        kOldVelocity = kOldXForm.m_Rotate * kOldVelocity;

        NiTransform kNewXForm = m_pkTarget->GetWorldTransform();
        NiTransform kInvNewXForm;
        kNewXForm.Invert(kInvNewXForm);
        kOldPosition = kInvNewXForm * kOldPosition;
        kOldVelocity = kInvNewXForm.m_Rotate * kOldVelocity;
    }

    NiPSysData* pkNewData = static_cast<NiPSysData*>(m_pkTarget->GetModelData());
    unsigned short usNewIndex = pkNewData->AddParticle();
    if (usNewIndex == NiPSysData::INVALID_PARTICLE)
        return;

    float fAge = fCurrentTime - fSpawnTime;
    NiParticleInfo* pkNewParticle = &pkNewData->GetParticleInfo()[usNewIndex];
    NiPoint3* pkNewVertices = pkNewData->GetVertices();
    NiColorA* pkNewColors = pkNewData->GetColors();
    float* pfNewRadii = pkNewData->GetRadii();
    float* pfNewSizes = pkNewData->GetSizes();
    float* pfNewRotationAngles = pkNewData->GetRotationAngles();
    NiPoint3* pkNewRotationAxes = pkNewData->GetRotationAxes();
    float* pfNewRotationSpeeds = pkNewData->GetRotationSpeeds();

    float fOrigSpeed = kOldVelocity.Length();
    float fDeltaSpeedFactor = m_fSpawnSpeedChaos * SpawnUnitRandom();
    float fNewSpeed = (1.0f + fDeltaSpeedFactor) * fOrigSpeed;
    float fDecChaos = SpawnUnitRandom() * m_fSpawnDirChaos * NI_PI;
    float fPlanChaos = SpawnUnitRandom() * NI_TWO_PI;
    float fSinDecChaos = NiSin(fDecChaos);
    NiPoint3 kDirChaos(NiCos(fPlanChaos) * fSinDecChaos, NiSin(fPlanChaos) * fSinDecChaos, NiCos(fDecChaos));

    NiMatrix3 kS(NiPoint3(0.0f, 0.0f, -kOldVelocity.x), NiPoint3(0.0f, 0.0f, -kOldVelocity.y), NiPoint3(kOldVelocity.x, kOldVelocity.y, 0.0f));
    NiPoint3 kAxis(kOldVelocity.y, -kOldVelocity.x, 0.0f);
    NiPoint3 kCross = kDirChaos.Cross(kOldVelocity);
    float fTestVal = kCross * kAxis;
    NiMatrix3 kRot = NiMatrix3::IDENTITY;
    if (fTestVal > ms_fEpsilon)
    {
        kRot = kRot + (kS * (kRot + kS * ((fOrigSpeed - kOldVelocity.z) / (kOldVelocity.x * kOldVelocity.x + kOldVelocity.y * kOldVelocity.y)))) * (1.0f / fOrigSpeed);
    }
    else if (-fTestVal > ms_fEpsilon)
    {
        kRot = kRot - (kS * (kRot - kS * ((fOrigSpeed - kOldVelocity.z) / (kOldVelocity.x * kOldVelocity.x + kOldVelocity.y * kOldVelocity.y)))) * (1.0f / fOrigSpeed);
    }
    else if (kOldVelocity.z < 0.0f)
    {
        kRot = NiMatrix3(NiPoint3(-1.0f, 0.0f, 0.0f), NiPoint3(0.0f, -1.0f, 0.0f), NiPoint3(0.0f, 0.0f, -1.0f));
    }

    NiMatrix3 kTempMat = kRot * fNewSpeed;
    pkNewParticle->m_kVelocity = kTempMat * kDirChaos;
    pkNewParticle->m_fAge = fAge;
    pkNewParticle->m_fLifeSpan = m_fLifeSpan + m_fLifeSpanVar * (SpawnUnitRandom() - 0.5f);
    pkNewParticle->m_usGeneration = pkOldParticle->m_usGeneration + 1;

    pkNewVertices[usNewIndex] = kOldPosition;
    if (pkOldColors && pkNewColors)
        pkNewColors[usNewIndex] = pkOldColors[usOldIndex];
    if (pfOldRadii && pfNewRadii)
        pfNewRadii[usNewIndex] = pfOldRadii[usOldIndex];
    if (pfOldSizes && pfNewSizes)
        pfNewSizes[usNewIndex] = pfOldSizes[usOldIndex];
    if (pfOldRotationAngles && pfNewRotationAngles)
    {
        pfNewRotationAngles[usNewIndex] = pfOldRotationAngles[usOldIndex];
        pfNewRotationSpeeds[usNewIndex] = pfOldRotationSpeeds[usOldIndex];
    }
    if (pkOldRotationAxes && pkNewRotationAxes)
        pkNewRotationAxes[usNewIndex] = pkOldRotationAxes[usOldIndex];

    pkNewParticle->m_fLastUpdate = fCurrentTime - pkNewParticle->m_fAge;
    ((NiParticleSystem*)m_pkTarget)->InitializeNewParticle(usNewIndex);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007526E0 XB1.2.1 0x8264BA28 PC1.2 0x00917D00 PC1.1 0x00771100 PC1.0 0x00771360 XB1.0 ?.
NiObject* NiPSysSpawnModifier::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysSpawnModifier* pkClone = new NiPSysSpawnModifier;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name src: inferred. Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x8264B888 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void NiPSysSpawnModifier::CopyMembers(NiPSysSpawnModifier* pkDest,
    NiCloningProcess& kCloning)
{
    NiPSysModifier::CopyMembers(pkDest, kCloning);
    pkDest->m_usNumSpawnGenerations = m_usNumSpawnGenerations;
    pkDest->m_fPercentageSpawned = m_fPercentageSpawned;
    pkDest->m_usMinNumToSpawn = m_usMinNumToSpawn;
    pkDest->m_usMaxNumToSpawn = m_usMaxNumToSpawn;
    pkDest->m_fSpawnSpeedChaos = m_fSpawnSpeedChaos;
    pkDest->m_fSpawnDirChaos = m_fSpawnDirChaos;
    pkDest->m_fLifeSpan = m_fLifeSpan;
    pkDest->m_fLifeSpanVar = m_fLifeSpanVar;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00751D10 XB1.2.1 0x8264B900 PC1.2 0x00917330 PC1.1 0x007707C0 PC1.0 0x00770A40 XB1.0 ?.
NiObject* NiPSysSpawnModifier::CreateObject()
{
    return new NiPSysSpawnModifier;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00752780 XB1.2.1 0x8264C220 PC1.2 0x00917DA0 PC1.1 0x007711A0 PC1.0 0x00771400 XB1.0 ?.
void NiPSysSpawnModifier::LoadBinary(NiStream& kStream)
{
    NiPSysModifier::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_usNumSpawnGenerations);
    NiStreamLoadBinary(kStream, m_fPercentageSpawned);
    NiStreamLoadBinary(kStream, m_usMinNumToSpawn);
    NiStreamLoadBinary(kStream, m_usMaxNumToSpawn);
    NiStreamLoadBinary(kStream, m_fSpawnSpeedChaos);
    NiStreamLoadBinary(kStream, m_fSpawnDirChaos);
    NiStreamLoadBinary(kStream, m_fLifeSpan);
    NiStreamLoadBinary(kStream, m_fLifeSpanVar);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00752890 XB1.2.1 0x8264C368 PC1.2 0x00917EB0 PC1.1 0x007712A0 PC1.0 0x00771500 XB1.0 ?.
void NiPSysSpawnModifier::SaveBinary(NiStream& kStream)
{
    NiPSysModifier::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_usNumSpawnGenerations);
    NiStreamSaveBinary(kStream, m_fPercentageSpawned);
    NiStreamSaveBinary(kStream, m_usMinNumToSpawn);
    NiStreamSaveBinary(kStream, m_usMaxNumToSpawn);
    NiStreamSaveBinary(kStream, m_fSpawnSpeedChaos);
    NiStreamSaveBinary(kStream, m_fSpawnDirChaos);
    NiStreamSaveBinary(kStream, m_fLifeSpan);
    NiStreamSaveBinary(kStream, m_fLifeSpanVar);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00751D60 XB1.2.1 0x8264B948 PC1.2 0x00917380 PC1.1 0x00770830 PC1.0 0x00770A90 XB1.0 ?.
bool NiPSysSpawnModifier::IsEqual(NiObject* pkObject)
{
    if (!NiPSysModifier::IsEqual(pkObject))
    {
        return false;
    }

    NiPSysSpawnModifier* pkDest = (NiPSysSpawnModifier*) pkObject;

    if (pkDest->m_usNumSpawnGenerations != m_usNumSpawnGenerations ||
        pkDest->m_fPercentageSpawned != m_fPercentageSpawned ||
        pkDest->m_usMinNumToSpawn != m_usMinNumToSpawn ||
        pkDest->m_usMaxNumToSpawn != m_usMaxNumToSpawn ||
        pkDest->m_fSpawnSpeedChaos != m_fSpawnSpeedChaos ||
        pkDest->m_fSpawnDirChaos != m_fSpawnDirChaos ||
        pkDest->m_fLifeSpan != m_fLifeSpan ||
        pkDest->m_fLifeSpanVar != m_fLifeSpanVar)
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007529A0 XB1.2.1 0x8264C4B0 PC1.2 0x00917FC0 PC1.1 0x007713A0 PC1.0 0x00771600 XB1.0 ?.
void NiPSysSpawnModifier::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysModifier::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysSpawnModifier::ms_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("Num Spawn Generations",
        m_usNumSpawnGenerations));
    pkStrings->Add(NiGetViewerString("Percentage Spawned",
        m_fPercentageSpawned));
    pkStrings->Add(NiGetViewerString("Min Num to Spawn", m_usMinNumToSpawn));
    pkStrings->Add(NiGetViewerString("Max Num to Spawn", m_usMaxNumToSpawn));
    pkStrings->Add(NiGetViewerString("Spawn Speed Chaos",
        m_fSpawnSpeedChaos));
    pkStrings->Add(NiGetViewerString("Spawn Dir Chaos", m_fSpawnDirChaos));
    pkStrings->Add(NiGetViewerString("Life Span", m_fLifeSpan));
    pkStrings->Add(NiGetViewerString("Life Span Variation", m_fLifeSpanVar));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0074E220 XB1.2.1 ? PC1.2 F0x0091ACC0 PC1.1 F0x00770810 PC1.0 F0x00763720 XB1.0 ?.
void NiPSysSpawnModifier::LinkObject(NiStream& kStream)
{
    NiPSysModifier::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EC2C0 XB1.2.1 ? PC1.2 F0x0091C400 PC1.1 F0x00770820 PC1.0 F0x007AF4B0 XB1.0 ?.
bool NiPSysSpawnModifier::RegisterStreamables(NiStream& kStream)
{
    return NiPSysModifier::RegisterStreamables(kStream);
}
