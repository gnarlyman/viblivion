// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysDragModifier.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleInfo.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysData.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysDragModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>

// INIT PC1.2.1 0x00A0EBB0 XB1.2.1 ? PC1.2 0x00A0ABD0 PC1.1 0x009E77C0 PC1.0 0x009D6190 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B417C4 XB1.2.1 0x82A86370 PC1.2 0x00BA6148 PC1.1 0x00B664E4 PC1.0 0x00B4C864 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysDragModifier, NiPSysModifier);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00758910 XB1.2.1 0x82655068 PC1.2 0x0091DF50 PC1.1 0x007AC0B0 PC1.0 0x007AC180 XB1.0 ?.
NiPSysDragModifier::NiPSysDragModifier() : m_pkDragObj(NULL),
    m_kDragAxis(NiPoint3::UNIT_X), m_fPercentage(0.05f),
    m_fRange(NI_INFINITY), m_fFalloff(NI_INFINITY)
{
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00758C80 XB1.2.1 0x82655190 PC1.2 0x0091E2C0 PC1.1 0x007AC3D0 PC1.0 0x007AC480 XB1.0 ?.
NiObject* NiPSysDragModifier::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysDragModifier* pkClone = new NiPSysDragModifier;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiPSysDragModifier::CopyMembers(NiPSysDragModifier* dest,
    NiCloningProcess& cloning)
{
    NiPSysModifier::CopyMembers(dest, cloning);
    dest->m_kDragAxis = m_kDragAxis;
    dest->m_fPercentage = m_fPercentage;
    dest->m_fRange = m_fRange;
    dest->m_fFalloff = m_fFalloff;
    
}

#define DRAG_MIN_SAMPLE_TIME 0.0333333f

// Name src: EXE. Args src: OR PDB. Locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (-=m_kDragAxis).
// FUNCTION PC1.2.1 0x00758980 XB1.2.1 0x82655218 PC1.2 0x0091DFC0 PC1.1 0x007AC140 PC1.0 0x007AC1F0 XB1.0 ?.
void NiPSysDragModifier::Update(NiTime fTime, NiPSysData* pkData)
{
    if (m_fPercentage > 0.0f)
    {
        NiPoint3 kPosition = NiPoint3::ZERO;
        NiPoint3 kDragAxis;
        if (pkData->GetNumParticles() > 0 && m_pkDragObj)
        {
            NiTransform kDrag = m_pkDragObj->GetWorldTransform();
            NiTransform kPSys = m_pkTarget->GetWorldTransform();
            NiTransform kInvPSys;
            kPSys.Invert(kInvPSys);
            NiTransform kDragToPSys = kInvPSys * kDrag;

            kPosition = kDragToPSys.m_Translate;
            kDragAxis = kDragToPSys.m_Rotate * m_kDragAxis;
            kDragAxis.Unitize();
        }
        else // No particles to deal with or no drag object, do nothing
        {
            assert(m_pkDragObj);
            return;
        }

        float fLenSquared = kDragAxis.SqrLength();
        float fRangeDifference = m_fFalloff - m_fRange;
                
        for (unsigned short us = 0; us < pkData->GetNumParticles(); us++)
        {
            NiPoint3 kParticlePosition = pkData->GetVertices()[us];
            NiParticleInfo* pkCurrentParticle = &pkData
                ->GetParticleInfo()[us];

            float fDistance = (kParticlePosition - kPosition).Length();
            float fPercentage = m_fPercentage;
            float fDeltaT = (fTime - pkCurrentParticle->m_fLastUpdate) / 
                (DRAG_MIN_SAMPLE_TIME);

            if (fDistance > m_fRange)
            {
                if (fDistance >= m_fFalloff)
                    continue;

                float fDifference = fDistance - m_fRange;
                fPercentage = (1.0f - fDifference / fRangeDifference) * 
                    fPercentage;
            }
        
            // Project the drag axis onto the velocity vector
            float fProj = pkCurrentParticle->m_kVelocity.Dot(kDragAxis);

            // Ensure you never decelerate so much we go backwards
            if ((fPercentage * fDeltaT) > 1.0f)
            {
                pkCurrentParticle->m_kVelocity += (-fProj / fLenSquared) * 
                    kDragAxis;
            }
            else
            {
                pkCurrentParticle->m_kVelocity += -fPercentage * fDeltaT * 
                    (fProj / fLenSquared) * kDragAxis;
            }
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00758960 XB1.2.1 0x826550F0 PC1.2 0x0091DFA0 PC1.1 0x007AC100 PC1.0 0x007AC1D0 XB1.0 ?.
NiObject* NiPSysDragModifier::CreateObject()
{
    return new NiPSysDragModifier;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00758D70 XB1.2.1 0x82655490 PC1.2 0x0091E3B0 PC1.1 0x007AC4C0 PC1.0 0x007AC570 XB1.0 ?.
void NiPSysDragModifier::LoadBinary(NiStream& kStream)
{
    NiPSysModifier::LoadBinary(kStream);

    kStream.ReadLinkID();   // m_pkDragObj
    m_kDragAxis.LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_fPercentage);
    NiStreamLoadBinary(kStream, m_fRange);
    NiStreamLoadBinary(kStream, m_fFalloff);

}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00758E00 XB1.2.1 0x82655538 PC1.2 0x0091E440 PC1.1 0x007AC550 PC1.0 0x007AC600 XB1.0 ?.
void NiPSysDragModifier::SaveBinary(NiStream& kStream)
{
    NiPSysModifier::SaveBinary(kStream);

    kStream.SaveLinkID(m_pkDragObj);
    m_kDragAxis.SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_fPercentage);
    NiStreamSaveBinary(kStream, m_fRange);
    NiStreamSaveBinary(kStream, m_fFalloff);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00758CE0 XB1.2.1 0x826555F0 PC1.2 0x0091E320 PC1.1 0x007AC430 PC1.0 0x007AC4E0 XB1.0 ?.
bool NiPSysDragModifier::IsEqual(NiObject* pkObject)
{
    if (!NiPSysModifier::IsEqual(pkObject))
    {
        return false;
    }

    NiPSysDragModifier* pkDest = (NiPSysDragModifier*) pkObject;

    if ((m_pkDragObj && !pkDest->m_pkDragObj) ||
        (!m_pkDragObj && pkDest->m_pkDragObj) ||
        (m_pkDragObj && pkDest->m_pkDragObj &&
            !m_pkDragObj->IsEqual(pkDest->m_pkDragObj)))
    {
        return false;
    }

    if (pkDest->m_kDragAxis != m_kDragAxis ||
        pkDest->m_fPercentage != m_fPercentage ||
        pkDest->m_fRange != m_fRange ||
        pkDest->m_fFalloff != m_fFalloff)
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00758E90 XB1.2.1 0x82655718 PC1.2 0x0091E4D0 PC1.1 0x007AC5E0 PC1.0 0x007AC690 XB1.0 ?.
void NiPSysDragModifier::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysModifier::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysDragModifier::ms_RTTI.GetName()));

    const char* pcDragObj;
    if (m_pkDragObj)
    {
        pcDragObj = m_pkDragObj->GetName();
    }
    else
    {
        pcDragObj = "None";
    }
    pkStrings->Add(NiGetViewerString("Drag Object", pcDragObj));
    pkStrings->Add(m_kDragAxis.GetViewerString("Drag Axis"));
    pkStrings->Add(NiGetViewerString("Percentage", m_fPercentage));
    pkStrings->Add(NiGetViewerString("Range", m_fRange));
    pkStrings->Add(NiGetViewerString("RangeFalloff", m_fFalloff));
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x00753800 XB1.2.1 ? PC1.2 F0x00919740 PC1.1 F0x007A73A0 PC1.0 F0x007A8D00 XB1.0 ?.
void NiPSysDragModifier::ProcessClone(NiCloningProcess& kCloning)
{
    NiPSysModifier::ProcessClone(kCloning);
    NiObject* pkClone;
    kCloning.m_pkCloneMap->GetAt(this, pkClone);
    NiPSysDragModifier* pkDest = static_cast<NiPSysDragModifier*>(pkClone);
    if (m_pkDragObj)
    {
        if (kCloning.m_pkCloneMap->GetAt(m_pkDragObj, pkClone))
            pkDest->m_pkDragObj = static_cast<NiAVObject*>(pkClone);
        else
            pkDest->m_pkDragObj = m_pkDragObj;
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 F0x0075E870 XB1.2.1 ? PC1.2 F0x00923E20 PC1.1 0x007AC120 PC1.0 F0x00811480 XB1.0 ?.
void NiPSysDragModifier::LinkObject(NiStream& kStream)
{
    NiPSysModifier::LinkObject(kStream);
    m_pkDragObj = static_cast<NiAVObject*>(kStream.GetObjectFromLinkID());
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EC2C0 XB1.2.1 ? PC1.2 F0x0091C400 PC1.1 F0x00770820 PC1.0 F0x007AF4B0 XB1.0 ?.
bool NiPSysDragModifier::RegisterStreamables(NiStream& kStream)
{
    return NiPSysModifier::RegisterStreamables(kStream);
}

// FUNCTION PC1.2.1 F0x00752C20 XB1.2.1 ? PC1.2 F0x00918240 PC1.1 F0x007A6AF0 PC1.0 F0x007A6C40 XB1.0 ?.
NiPSysDragModifier::~NiPSysDragModifier()
{
}
