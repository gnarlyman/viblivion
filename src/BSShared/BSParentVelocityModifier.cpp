// File src: OR PDB (W:/Altar/Oblivion/Sources/BSShared/BSParentVelocityModifier.cpp).
#include "BSShared/BSParentVelocityModifier.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysData.h"

// FUNCTION PC1.2.1 0x006FEEE0 XB1.2.1 0x825AB5C0 PC1.2 0x007B7C80 PC1.1 0x007A0470 PC1.0 0x007A0640 XB1.0 ?.
BSParentVelocityModifier::BSParentVelocityModifier()
{
    m_uiOrder = 3000;
    pntLast = NiPoint3::ZERO;
    velLast = NiPoint3::ZERO;
    fDamping = 0.0f;
    fLastTimeDelta = 0.0f;
    fTimeLast = 0.0f;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006FEF50 XB1.2.1 0x825AB668 PC1.2 0x007B7CF0 PC1.1 0x007A04E0 PC1.0 0x007A06B0 XB1.0 ?.
void BSParentVelocityModifier::Initialize(NiPSysData* apData, UInt16 aiNewParticle)
{
    NiParticleInfo& pnewParticle = apData->GetParticleInfo()[aiNewParticle];
    pnewParticle.m_kVelocity.x = velLast.x + pnewParticle.m_kVelocity.x;
    pnewParticle.m_kVelocity.y = this->velLast.y + pnewParticle.m_kVelocity.y;
    pnewParticle.m_kVelocity.z = velLast.z + pnewParticle.m_kVelocity.z;
    apData->GetVertices()[aiNewParticle] -= velLast * fLastTimeDelta;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FF0A0 XB1.2.1 0x825AB7A0 PC1.2 0x007B7E40 PC1.1 0x007A0630 PC1.0 0x007A0820 XB1.0 ?.
void BSParentVelocityModifier::Update(NiTime afTime, NiPSysData* apData)
{
    NiPSysData* particleData = apData;
    if (!particleData->m_usActive)
        return;

    NiAVObject* pParent = m_pkTarget->GetParent();
    if (!pParent)
    {
        HandleReset();
        return;
    }

    if (pntLast == NiPoint3::ZERO)
    {
        velLast = NiPoint3::ZERO;
        fTimeLast = afTime;
        this->pntLast = pParent->GetWorldTransform().m_Translate;
    }

    float deltaTime = (float)(afTime - this->fTimeLast);
    UInt32 I = particleData->m_usActive;
    NiPoint3 pntCurrent = pParent->GetWorldTransform().m_Translate;
    if (deltaTime != 0.0f)
    {
        NiPoint3 currentVel = (pntCurrent - pntLast) * fDamping * (1.0f / deltaTime);
        NiPoint3 delta = currentVel - this->velLast;
        if (delta != NiPoint3::ZERO)
        {
            NiParticleInfo* pcurrentParticle = particleData->GetParticleInfo();
            while (I--)
            {
                pcurrentParticle->m_kVelocity += delta;
                ++pcurrentParticle;
            }
        }
        velLast = currentVel;
    }

    fLastTimeDelta = deltaTime;
    fTimeLast = afTime;
    pntLast = pntCurrent;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006FEFE0 XB1.2.1 0x825AB530 PC1.2 0x007B7D80 PC1.1 0x007A0560 PC1.0 0x007A0730 XB1.0 ?.
void BSParentVelocityModifier::HandleReset()
{
    pntLast = NiPoint3::ZERO;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006FF290 XB1.2.1 0x825AB700 PC1.2 0x007B8030 PC1.1 0x007A0800 PC1.0 0x007A09F0 XB1.0 ?.
NiObject* BSParentVelocityModifier::CreateClone(NiCloningProcess& arCloneData)
{
    BSParentVelocityModifier* pobj = new BSParentVelocityModifier;
    CopyMembers(pobj, arCloneData);
    return pobj;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 0x007A0750 XB1.0 ?.
void BSParentVelocityModifier::CopyMembers(BSParentVelocityModifier* apDest, NiCloningProcess& arCloneData)
{
    NiPSysModifier::CopyMembers(apDest, arCloneData);
    apDest->fDamping = fDamping;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006FF000 XB1.2.1 0x825AB758 PC1.2 0x007B7DA0 PC1.1 0x007A0580 PC1.0 0x007A0770 XB1.0 ?.
NiObject* BSParentVelocityModifier::CreateObject()
{
    return new BSParentVelocityModifier;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FF310 XB1.2.1 0x825AB9D8 PC1.2 0x007B80B0 PC1.1 0x007A0870 PC1.0 0x007A0A60 XB1.0 ?.
void BSParentVelocityModifier::LoadBinary(NiStream& arStream)
{
    NiPSysModifier::LoadBinary(arStream);
    NiStreamLoadBinary(arStream, fDamping);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0074E220 XB1.2.1 0x825AB558 PC1.2 F0x0091ACC0 PC1.1 0x00770810 PC1.0 F0x00763720 XB1.0 ?.
void BSParentVelocityModifier::LinkObject(NiStream& arStream)
{
    NiPSysModifier::LinkObject(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FF350 XB1.2.1 0x825ABA38 PC1.2 0x007B80F0 PC1.1 0x007A08B0 PC1.0 0x007A0A80 XB1.0 ?.
void BSParentVelocityModifier::SaveBinary(NiStream& arStream)
{
    NiPSysModifier::SaveBinary(arStream);
    NiStreamSaveBinary(arStream, fDamping);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006FF070 XB1.2.1 0x825AB560 PC1.2 0x007B7E10 PC1.1 0x007A05E0 PC1.0 0x007A07D0 XB1.0 ?.
bool BSParentVelocityModifier::IsEqual(NiObject* apObject)
{
    bool bres = NiPSysModifier::IsEqual(apObject);
    if (bres)
        bres = static_cast<BSParentVelocityModifier*>(apObject)->fDamping ==
            this->fDamping;
    return bres;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FF390 XB1.2.1 0x825ABA98 PC1.2 0x007B8130 PC1.1 0x007A08F0 PC1.0 0x007A0AA0 XB1.0 ?.
void BSParentVelocityModifier::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    NiPSysModifier::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    apStrings->Add(NiGetViewerString("Damping", fDamping));
}

// INIT PC1.2.1 0x00A09900 XB1.2.1 ? PC1.2 0x00A042D0 PC1.1 0x009E49B0 PC1.0 0x009D3380 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3F554 XB1.2.1 0x82A84094 PC1.2 0x00B9E7D4 PC1.1 0x00B65834 PC1.0 0x00B4BBBC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(BSParentVelocityModifier, NiPSysModifier);

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x006EC2C0 XB1.2.1 ? PC1.2 F0x0091C400 PC1.1 F0x00770820 PC1.0 F0x007AF4B0 XB1.0 ?.
bool BSParentVelocityModifier::RegisterStreamables(NiStream& arStream)
{
    return NiPSysModifier::RegisterStreamables(arStream);
}
