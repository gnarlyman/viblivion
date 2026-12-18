// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysColliderManager.h).
#ifndef GAMEBRYO_NIPSYSCOLLIDERMANAGER_H
#define GAMEBRYO_NIPSYSCOLLIDERMANAGER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysCollider.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"

class NiPSysCollider;

// Type location src: OR PDB.
// CLASS NiPSysColliderManager. Name src: EXE
class NiPSysColliderManager : public NiPSysModifier
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPSysCollider* GetColliders() { return m_spColliders; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075A650 XB1.2.1 0x82656A78 PC1.2 0x0091FC70 PC1.1 0x007ADDD0 PC1.0 0x007ADE80 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    __declspec(nothrow) NiPSysColliderManager();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0075A560 XB1.2.1 ? PC1.2 0x0091FB80 PC1.1 0x007ADCA0 PC1.0 0x007ADD50 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075A7B0 XB1.2.1 0x826569E8 PC1.2 0x0091FDF0 PC1.1 0x007ADEE0 PC1.0 0x007ADFB0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075A220 XB1.2.1 0x826561F8 PC1.2 0x0091F860 PC1.1 0x007ADC80 PC1.0 0x007ADD30 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075A680 XB1.2.1 0x82656858 PC1.2 0x0091FCA0 PC1.1 0x007ADE00 PC1.0 0x007ADEB0 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (-{; -}; -{; -}).
    // FUNCTION PC1.2.1 0x0075A6E0 XB1.2.1 ? PC1.2 F0x0091FD00 PC1.1 0x007ADE60 PC1.0 F0x007ADF10 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0075A3A0 XB1.2.1 ? PC1.2 F0x0091FD30 PC1.1 F0x007ADA90 PC1.0 F0x007ADF40 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075A710 XB1.2.1 0x826568A8 PC1.2 0x0091FD50 PC1.1 0x007ADE90 PC1.0 0x007ADF60 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0075A810 XB1.2.1 0x82656AE8 PC1.2 0x0091FE50 PC1.1 0x007ADF40 PC1.0 0x007AE010 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075A620 XB1.2.1 0x82656800 PC1.2 0x0091FC40 PC1.1 0x007ADDB0 PC1.0 0x007ADE60 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name src: EXE. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075A570 XB1.2.1 0x82656700 PC1.2 0x0091FB90 PC1.1 0x007ADCB0 PC1.0 0x007ADD60 XB1.0 ?.
    virtual void Update(NiTime fTime, NiPSysData* pkData);

protected:
    NiPointer<NiPSysCollider> m_spColliders; // 18. Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetColliders(NiPSysCollider* pkColliders);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void AddCollider(NiPSysCollider* pkCollider);
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x007ADD50 PC1.0 0x007ADE00 XB1.0 ?.
    void CopyMembers(NiPSysColliderManager* dest, NiCloningProcess& cloning);

public:
    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RemoveCollider(NiPSysCollider* pkCollider);
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysColliderManager::SetColliders(NiPSysCollider* pkColliders)
{
    m_spColliders = pkColliders;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysColliderManager::AddCollider(NiPSysCollider* pkCollider)
{
    pkCollider->SetNext(m_spColliders);
    m_spColliders = pkCollider;
    pkCollider->SetManager(this);
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysColliderManager::RemoveCollider(NiPSysCollider* pkCollider)
{
    NiPSysCollider* pkPrevCollider = NULL;
    NiPSysCollider* pkCurCollider = m_spColliders;
    while (pkCurCollider)
    {
        if (pkCurCollider == pkCollider)
        {
            pkCurCollider->SetManager(NULL);
            if (pkPrevCollider)
            {
                pkPrevCollider->SetNext(pkCurCollider->GetNext());
            }
            else
            {
                m_spColliders = pkCurCollider->GetNext();
            }
            break;
        }

        pkPrevCollider = pkCurCollider;
        pkCurCollider = pkCurCollider->GetNext();
    }
}

#endif
