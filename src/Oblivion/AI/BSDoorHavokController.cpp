// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/BSDoorHavokController.cpp).
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include <intrin.h>
#include "Oblivion/AI/BSDoorHavokController.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/TESObjectREFR.h"

class TESObjectREFR;

// Reference whose 3D the object belongs to.

// Doors whose open or close animation finished, and its lock.
// INIT PC1.2.1 0x009FD390 XB1.2.1 ? PC1.2 0x009FD0B0 PC1.1 0x009CFAC0 PC1.0 0x009BFBB0 XB1.0 ?.
// DEST PC1.2.1 0x00A254E0 XB1.2.1 ? PC1.2 0x00A25200 PC1.1 0x009F9D20 PC1.0 0x009E86A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3B880 XB1.2.1 ? PC1.2 0x00B3B880 PC1.1 0x00AFD680 PC1.0 0x00AE4000 XB1.0 ?. Name src: OR PDB
BSCriticalSection BSDoorHavokController::ListCritSection;

// FUNCTION PC1.2.1 0x0060DD90 XB1.2.1 0x8239EC50 PC1.2 0x0060DA30 PC1.1 0x005FD870 PC1.0 0x005FD980 XB1.0 ?.

// INIT PC1.2.1 0x009FD3B0 XB1.2.1 0x82A09328 PC1.2 0x009FD0D0 PC1.1 0x009CFAE0 PC1.0 0x009BFBD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3B808 XB1.2.1 0x82AF329C PC1.2 0x00B3B808 PC1.1 0x00AFD73C PC1.0 0x00AE4088 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(BSDoorHavokController, NiTimeController);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0060DD60 XB1.2.1 0x8239EF28 PC1.2 0x0060DA00 PC1.1 0x005FD850 PC1.0 0x005FD960 XB1.0 ?.
bool BSDoorHavokController::TargetIsRequiredType() const
{
    return (bool)(m_pTarget ? m_pTarget->IsNode() : 0);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void BSDoorHavokController::CopyMembers(BSDoorHavokController* pkDest, NiCloningProcess& kCloning)
{
    NiTimeController::CopyMembers(pkDest, kCloning);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0060E010 XB1.2.1 0x8239EF78 PC1.2 0x0060DCB0 PC1.1 0x005FD9F0 PC1.0 0x005FDB00 XB1.0 ?.
NiObject* BSDoorHavokController::CreateClone(NiCloningProcess& kCloning)
{
    BSDoorHavokController* pkClone = new BSDoorHavokController;
    CopyMembers(pkClone, kCloning);
    pkClone->m_uFlags &= ~8;
    return pkClone;
}

// GLOBAL PC1.2.1 0x00B3B800 XB1.2.1 ? PC1.2 0x00B3B800 PC1.1 0x00AFD724 PC1.0 0x00AE4080 XB1.0 ?. Name src: OR PDB
BSSimpleList<TESObjectREFR*> BSDoorHavokController::DoorsToReenable;

// Attaches an active door Havok controller to the 3D of a door reference.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0060DDC0 XB1.2.1 0x8239ECB8 PC1.2 0x0060DA60 PC1.1 0x005FD790 PC1.0 0x005FD8A0 XB1.0 ?.
void BSDoorHavokController::AttachController(TESObjectREFR* apDoor)
{
    if (!apDoor)
        return;
    NiNode* pnode = (NiNode*)apDoor->Get3D();
    NiNode* pav = pnode ? pnode->IsNode() : 0;
    if (!pav)
        return;
    BSDoorHavokController* pcon = (BSDoorHavokController*)pav->GetController(&BSDoorHavokController::ms_RTTI);
    if (pcon)
    {
        pcon->SetActive(true);
        pcon->bFirst = 1;
        return;
    }
    pcon = new BSDoorHavokController;
    pcon->SetTarget(pav);
    pcon->SetActive(true);
    pcon->bFirst = 1;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0060DF20 XB1.2.1 0x8239EDB8 PC1.2 0x0060DBC0 PC1.1 0x005FD890 PC1.0 0x005FD9A0 XB1.0 ?.
void BSDoorHavokController::Update(NiTime afTime)
{
    if (GetActive())
    {
        if (bFirst)
        {
            this->bFirst = 0;
            return;
        }
        NiNode* ptarget = m_pTarget ? m_pTarget->IsNode() : 0;
        NiAVObject* pav = ptarget ? ptarget->GetAt(0) : 0;
        if (pav)
        {
            NiControllerManager* pmanager = (NiControllerManager*)NiObject::DynamicCast(&NiControllerManager::ms_RTTI, pav->GetControllers());
            NiControllerSequence* popenseq;
            typedef NiTMapBase<NiTPointerAllocator<UInt32>, const char*, NiControllerSequence*> IndexMapBase;
            NiControllerSequence* pcloseseq;
            if (pmanager && pmanager->m_kStringMap.GetAt("Open", popenseq) && popenseq && ((NiControllerSequence*)popenseq)->GetState() != 1
                && (pcloseseq = pmanager->GetSequenceByName("Close")) != 0 && pcloseseq->GetState() != 1)
            {
                SetActive(false);
                TESObjectREFR* pref = TESObjectREFR::FindReferenceFor3D(ptarget);
                if (pref)
                {
                    BSDoorHavokController::ListCritSection.Enter("na");
                    BSDoorHavokController::DoorsToReenable.AddHead(pref);
                    BSDoorHavokController::ListCritSection.Leave();
                }
            }
        }
    }
}

// Re-inits the Havok of every finished door and empties the list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0060DEA0 XB1.2.1 ? PC1.2 0x0060DB40 PC1.1 0x005FD980 PC1.0 0x005FDA90 XB1.0 ?.
void BSDoorHavokController::ReenableDoors()
{
    while (!BSDoorHavokController::DoorsToReenable.IsEmpty())
    {
        BSDoorHavokController::DoorsToReenable.m_item->InitHavok();
        BSDoorHavokController::DoorsToReenable.RemoveHead();
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0060DF00 XB1.2.1 ? PC1.2 0x0060DBA0 PC1.1 0x005FD9D0 PC1.0 0x005FDAE0 XB1.0 ?.
void BSDoorHavokController::ReleaseDoor(TESObjectREFR* apDoor)
{
    if (apDoor)
        BSDoorHavokController::DoorsToReenable.Remove(apDoor);
}
