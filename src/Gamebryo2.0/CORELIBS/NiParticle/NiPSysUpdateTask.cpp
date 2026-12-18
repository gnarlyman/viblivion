// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysUpdateTask.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiParallelUpdateTaskManager.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysUpdateTask.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"

// INIT PC1.2.1 0x00A10000 XB1.2.1 ? PC1.2 0x00A0C020 PC1.1 0x009E8DF0 PC1.0 0x009D77C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B41D28 XB1.2.1 ? PC1.2 0x00BA66A8 PC1.1 0x00B66C8C PC1.0 0x00B4D00C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysUpdateTask, NiTask);

// INIT PC1.2.1 0x00A10020 XB1.2.1 ? PC1.2 0x00A0C040 PC1.1 0x009E8E10 PC1.0 0x009D77E0 XB1.0 ?.
// DEST PC1.2.1 0x00A26D20 XB1.2.1 ? PC1.2 0x00A27590 PC1.1 0x009FA9C0 PC1.0 0x009E9350 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B41D80 XB1.2.1 ? PC1.2 0x00BA6700 PC1.1 0x00B66C00 PC1.0 0x00B4CF80 XB1.0 ?. Name src: OR PDB
NiCriticalSection NiPSysUpdateTask::ms_kPoolCriticalSection;
// INIT PC1.2.1 0x00A10040 XB1.2.1 ? PC1.2 0x00A0C060 PC1.1 0x009E8E30 PC1.0 0x009D7800 XB1.0 ?.
// DEST PC1.2.1 0x00A26D30 XB1.2.1 ? PC1.2 0x00A275A0 PC1.1 0x009FA9D0 PC1.0 0x009E9360 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B28C5C XB1.2.1 ? PC1.2 0x00B2F76C PC1.1 0x00AE6B94 PC1.0 0x00AD1584 XB1.0 ?. Name src: OR PDB
NiTObjectPool<NiPSysUpdateTask> NiPSysUpdateTask::ms_kPool;

// FUNCTION PC1.2.1 0x0075E100 XB1.2.1 0x8264D1D0 PC1.2 0x009236D0 PC1.1 0x007B4500 PC1.0 0x007B4620 XB1.0 ?.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 ? XB1.2.1 ? PC1.2 F0x008F62D0 PC1.1 0x007B42F0 PC1.0 0x007B4410 XB1.0 ? NiTPoolContainer<NiPSysUpdateTask,NiTNewInterface<NiPSysUpdateTask> >::~NiTPoolContainer<NiPSysUpdateTask,NiTNewInterface<NiPSysUpdateTask> >.
// FUNCTION PC1.2.1 0x0075E0A0 XB1.2.1 ? PC1.2 0x00898DF0 PC1.1 0x007B44A0 PC1.0 0x007B45C0 XB1.0 ?.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0075E240 XB1.2.1 0x8264D378 PC1.2 0x00923810 PC1.1 0x007B4620 PC1.0 0x007B4740 XB1.0 ?.
template class NiTPool<NiPSysUpdateTask, NiTNewInterface<NiPSysUpdateTask> >;

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0075DF50 XB1.2.1 ? PC1.2 0x00923580 PC1.1 0x007B4330 PC1.0 0x007B4450 XB1.0 ?.
NiPSysUpdateTask::NiPSysUpdateTask() throw()
    : m_fTime(0.0f)
{
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x0075E370 XB1.2.1 ? PC1.2 0x00923940 PC1.1 0x007B4750 PC1.0 0x007B4870 XB1.0 ?.
void __cdecl ReleaseParticleUpdateTask(NiPSysUpdateTask* task)
{
    NiPSysUpdateTask::ms_kPoolCriticalSection.Lock();
    NiPSysUpdateTask::ms_kPool.ReleaseObject(task);
    NiPSysUpdateTask::ms_kPoolCriticalSection.Unlock();
}

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0075DF80 XB1.2.1 ? PC1.2 0x009235B0 PC1.1 0x007B4360 PC1.0 0x007B4480 XB1.0 ?.
NiPSysUpdateTask::~NiPSysUpdateTask() throw()
{
    m_spSystem = NULL;
}

// Name & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (restructured).
// FUNCTION PC1.2.1 0x0075E2E0 XB1.2.1 0x8264D510 PC1.2 0x009238B0 PC1.1 0x007B46C0 PC1.0 0x007B47E0 XB1.0 ?.
NiPSysUpdateTask* NiPSysUpdateTask::GetFreeObject()
{
    ms_kPoolCriticalSection.Lock();
    NiPSysUpdateTask* pkTask = ms_kPool.GetFreeObject();
    ms_kPoolCriticalSection.Unlock();
    return pkTask;
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0075DFF0 XB1.2.1 0x8264D100 PC1.2 0x00923620 PC1.1 0x007B43D0 PC1.0 0x007B44F0 XB1.0 ?.
void NiPSysUpdateTask::Init(NiParticleSystem* pkSystem, NiTime fTime)
{
    m_spSystem = pkSystem;
    m_fTime = fTime;
}

// Name src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (+&&; =NULL -> NiParallelUpdateTaskManager::bEnd).
// FUNCTION PC1.2.1 0x0075E040 XB1.2.1 ? PC1.2 0x00923670 PC1.1 0x007B4440 PC1.0 0x007B4560 XB1.0 ?.
void NiPSysUpdateTask::DoTask()
{
    if (m_spSystem && !NiParallelUpdateTaskManager::bEnd)
    {
        m_spSystem->Do_UpdateSystem(m_fTime);
        m_spSystem = NULL;
    }
    Clear();
}

// Name & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (ReleaseObject -> ReleaseParticleUpdateTask).
// FUNCTION PC1.2.1 0x0075E3D0 XB1.2.1 ? PC1.2 0x009239A0 PC1.1 0x007B47B0 PC1.0 0x007B48D0 XB1.0 ?.
bool NiPSysUpdateTask::Clear()
{
    m_spSystem = NULL;
    ReleaseParticleUpdateTask(this);
    return true;
}

// FUNCTION PC1.2.1 0x0075E160 XB1.2.1 ? PC1.2 0x00923730 PC1.1 0x007B4550 PC1.0 0x007B4670 XB1.0 ?.
