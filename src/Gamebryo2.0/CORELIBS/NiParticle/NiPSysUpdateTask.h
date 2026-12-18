// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysUpdateTask.h).
#ifndef GAMEBRYO_NIPSYSUPDATETASK_H
#define GAMEBRYO_NIPSYSUPDATETASK_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTask.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPool.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"

class NiParticleSystem;

// Type location src: OR PDB.
// CLASS NiPSysUpdateTask. Name src: EXE
class NiPSysUpdateTask : public NiTask
{
    template <class T, class TAlloc> friend class NiTPoolContainer;
    template <class T, class TAlloc> friend class NiTPool;
    template <class T> friend class NiTNewInterface;
    friend void __cdecl ReleaseParticleUpdateTask(NiPSysUpdateTask* task);
protected:
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0075DF50 XB1.2.1 ? PC1.2 0x00923580 PC1.1 0x007B4330 PC1.0 0x007B4450 XB1.0 ?.
    NiPSysUpdateTask() throw();
public:
    // Name & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (restructured).
    // FUNCTION PC1.2.1 0x0075E2E0 XB1.2.1 0x8264D510 PC1.2 0x009238B0 PC1.1 0x007B46C0 PC1.0 0x007B47E0 XB1.0 ?.
    static NiPSysUpdateTask* GetFreeObject();
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0075DFF0 XB1.2.1 0x8264D100 PC1.2 0x00923620 PC1.1 0x007B43D0 PC1.0 0x007B44F0 XB1.0 ?.
    void Init(NiParticleSystem* pkSystem, NiTime fTime);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0075DF70 XB1.2.1 ? PC1.2 0x009235A0 PC1.1 0x007B4350 PC1.0 0x007B4470 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (+&&; =NULL -> NiParallelUpdateTaskManager::bEnd).
    // FUNCTION PC1.2.1 0x0075E040 XB1.2.1 ? PC1.2 0x00923670 PC1.1 0x007B4440 PC1.0 0x007B4560 XB1.0 ?.
    virtual void DoTask();
    // Name & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (ReleaseObject -> ReleaseParticleUpdateTask).
    // FUNCTION PC1.2.1 0x0075E3D0 XB1.2.1 ? PC1.2 0x009239A0 PC1.1 0x007B47B0 PC1.0 0x007B48D0 XB1.0 ?.
    virtual bool Clear();
protected:
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0075DF80 XB1.2.1 ? PC1.2 0x009235B0 PC1.1 0x007B4360 PC1.0 0x007B4480 XB1.0 ?.
    virtual ~NiPSysUpdateTask() throw();

    static NiTObjectPool<NiPSysUpdateTask> ms_kPool;
    static NiCriticalSection ms_kPoolCriticalSection;

    NiPointer<NiParticleSystem> m_spSystem; // 0C. Name src: Gamebryo 2.3.0.1
    NiTime m_fTime;                     // 10. Name src: Gamebryo 2.3.0.1
};

#endif
