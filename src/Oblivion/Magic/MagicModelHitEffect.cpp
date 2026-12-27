// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/MagicModelHitEffect.cpp).
#include "TESShared/BSTimer.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicHitEffect.h"
#include "Oblivion/Magic/MagicModelHitEffect.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>
#include "TESShared/Animation.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESSaveLoadGame.h"
#include "Types.h"

namespace BSUtilities { void ProcessSelectiveUpdate(NiAVObject* object); }


// FUNCTION PC1.2.1 0x0069E980 XB1.2.1 0x824591B8 PC1.2 0x0069E550 PC1.1 0x006875A0 PC1.0 0x006878C0 XB1.0 ?.

// INIT PC1.2.1 0x009FECA0 XB1.2.1 0x82A0A9D8 PC1.2 0x009FE9C0 PC1.1 0x009D59B0 PC1.0 0x009C4FA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C0C4 XB1.2.1 0x82AF3728 PC1.2 0x00B3C0C4 PC1.1 0x00AFF704 PC1.0 0x00AE5D7C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(MagicModelHitEffect, MagicHitEffect);

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0069E300 XB1.2.1 0x8245ABE0 PC1.2 0x0069DED0 PC1.1 0x006869E0 PC1.0 0x00686D10 XB1.0 ?.
bool MagicModelHitEffect::CheckShouldSave()
{
    if (!pEffect && pTarget && pFilename)
        return true;
    return false;
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00686A00 PC1.0 0x00686D30 XB1.0 ?.
UInt16 MagicModelHitEffect::GetSaveSize()
#else
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0069E320 XB1.2.1 0x8245AC10 PC1.2 0x0069DEF0 PC1.1 - PC1.0 - XB1.0 -.
UInt32 MagicModelHitEffect::GetSaveSize()
#endif
{
    UInt32 isize = strlen(pFilename);
    MagicHitEffect* effect = this;
    return effect->GetSaveSize(0, pTarget) + isize + 5;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0069E810 XB1.2.1 0x8245AC80 PC1.2 0x0069E3E0 PC1.1 0x00686A30 PC1.0 0x00686D60 XB1.0 ?.
void MagicModelHitEffect::SaveGame()
{
    UInt32 itargetID = ((TESForm*)pTarget)->GetFormID();
    pSaveLoadGame->SaveNumericID(&itargetID, 4);
    UInt8 clength = strlen(pFilename);
    pSaveLoadGame->SaveGameData(&clength, 1);
    pSaveLoadGame->SaveGameData((char*)this->pFilename, clength);
    SaveGame(0, pTarget);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0069EDD0 XB1.2.1 0x8245A790 PC1.2 0x0069E9A0 PC1.1 0x00687350 PC1.0 0x00687670 XB1.0 ?.
UInt16 MagicModelHitEffect::GetSaveSize(ActiveEffect* apEffect, TESObjectREFR* apTarget)
{
    UInt16 isize = MagicHitEffect::GetSaveSize(apEffect, apTarget);
    isize += 2;
    if (spObject)
    {
        NiControllerManager* pmanager = (NiControllerManager*)NiObject::DynamicCast(&NiControllerManager::ms_RTTI,
            static_cast<NiObjectNET*>((NiObject*)this->spObject)->GetControllers());
        if (pmanager)
            isize += TESObjectREFR::GetControllerManagerSaveSize(pmanager);
    }
    return isize;
}

// Writes the hit effect and its model's animation state to the save.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0069EE30 XB1.2.1 0x8245A830 PC1.2 0x0069EA00 PC1.1 0x006873A0 PC1.0 0x006876C0 XB1.0 ?.
void MagicModelHitEffect::SaveGame(ActiveEffect* apEffect, TESObjectREFR* apTarget)
{
    MagicHitEffect::SaveGame(apEffect, apTarget);
    NiControllerManager* pmanager = 0;
    if (spObject)
        pmanager = (NiControllerManager*)NiObject::DynamicCast(&NiControllerManager::ms_RTTI,
            static_cast<NiObjectNET*>((NiObject*)this->spObject)->GetControllers());
    UInt16 isize = 0;
    if (pmanager)
        isize = TESObjectREFR::GetControllerManagerSaveSize(pmanager);
    pSaveLoadGame->SaveGameData(&isize, 2);
    if (isize)
    {
        float ftime = -1.0f;
        if (((TESObjectREFR*)apTarget) && ((TESObjectREFR*)apTarget)->IsActor() && apEffect)
        {
            MiddleHighProcess* pprocess = dynamic_cast<MiddleHighProcess*>(((MobileObject*)((TESObjectREFR*)apTarget))->GetCurrentAIProcess());
            if (pprocess && pprocess->GetAnimation())
                ftime = pprocess->GetAnimation()->GetTime();
        }
        TESObjectREFR::SaveControllerManager(pmanager, ftime);
    }
}

// Reads the hit effect and its model's animation state from the save.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0069E730 XB1.2.1 0x8245A940 PC1.2 0x0069E300 PC1.1 0x00686920 PC1.0 0x00686C60 XB1.0 ?.
void MagicModelHitEffect::LoadGame(ActiveEffect* apEffect, TESObjectREFR* apTarget)
{
    MagicHitEffect::LoadGame(apEffect, apTarget);
    if (apEffect && apEffect->GetEffectItem()->GetEffectSetting()->GetModel())
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        pModelLoader->PrecacheModel(apEffect->GetEffectItem()->GetEffectSetting()->GetModel(), true, 0x80);
#else
        pModelLoader->QueueModel(apEffect->GetEffectItem()->GetEffectSetting()->GetModel(), IO_TASK_PRIORITY_VERY_LOW, 0, NiBSLODNode::LOD_MULT_NONE, 0, true, 0);
#endif
    UInt16 isize;
    pSaveLoadGame->LoadGameData(&isize, 2);
    if (isize)
    {
        UInt32 itargetID = isize + 2;
        UInt16* buffer = (UInt16*)g_formHeap.AllocateMemory(itargetID, 1);
        buffer[0] = isize;
        pSaveLoadGame->LoadGameData(buffer + 1, isize);
        pFilename = (const char*)buffer;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0069E890 XB1.2.1 0x8245AD30 PC1.2 0x0069E460 PC1.1 0x00686AA0 PC1.0 0x00686DD0 XB1.0 ?.
bool MagicModelHitEffect::LoadGame()
{
    bool bvalid = true;
    UInt32 itargetID;
    pSaveLoadGame->LoadNumericID(&itargetID, 4);
    TESObjectREFR* target = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(itargetID));
    pTarget = (TESObjectREFR*)target;
    if (!target || !target->GetParentCell() || !((TESObjectREFR*)pTarget)->GetParentCell()->GetAttached())
        bvalid = false;
    UInt8 clength;
    pSaveLoadGame->LoadGameData(&clength, 1);
    char* pfileName = (char*)FormHeap_Allocate(clength + 1);
    memset(pfileName, 0, clength + 1);
    pSaveLoadGame->LoadGameData(pfileName, clength);
    bOwnPath = 1;
    LoadGame(0, pTarget);
    if (bvalid)
    {
        InitLoadGame(0, pTarget);
        FinishInitLoadGame(0, pTarget, pfileName);
    }
    return bvalid;
}

// FUNCTION PC1.2.1 0x0069E5D0 XB1.2.1 0x8245A058 PC1.2 0x0069E1A0 PC1.1 0x00686E00 PC1.0 0x00687120 XB1.0 ?.
MagicModelHitEffect::~MagicModelHitEffect()
{
    if (this->spObject)
    {
        NiAVObject* model = static_cast<NiAVObject*>((NiObject*)this->spObject);
        NiNode* pparent = model->GetParent();
        if (pparent)
            pparent->DetachChild(model);
        this->spObject = 0;
    }
    spTarget = 0;
    if (this->pFilename && *this->pFilename)
    {
#ifdef VIBLIVION
        if (pModelLoader)
#endif
            pModelLoader->ReleaseModel(this->pFilename, 0, 1);
        if (bOwnPath)
            delete pFilename;
    }
    this->pFilename = 0;
}

// FUNCTION PC1.2.1 0x0069E350 XB1.2.1 0x82459EC0 PC1.2 0x0069DF20 PC1.1 0x00686B90 PC1.0 0x00686EC0 XB1.0 ?.
MagicModelHitEffect::MagicModelHitEffect()
{
    spObject = 0;
    spTarget = 0;
    b3rdPerson = 0;
    pFilename = 0;
    bOwnPath = 0;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0069E410 XB1.2.1 ? PC1.2 0x0069DFE0 PC1.1 0x00686C50 PC1.0 0x00686F70 XB1.0 ?.
MagicModelHitEffect::MagicModelHitEffect(TESObjectREFR* apTarget, ActiveEffect* apEffect) : MagicHitEffect(apTarget, apEffect)
{
    spObject = 0;
    spTarget = 0;
    b3rdPerson = 0;
    pFilename = 0;
    this->pFilename = apEffect->GetSpell()->GetAVEffect((MagicSystem::Range)0)->GetModel();
    bOwnPath = 0;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0069E4F0 XB1.2.1 0x82459FA8 PC1.2 0x0069E0C0 PC1.1 0x00686D20 PC1.0 0x00687040 XB1.0 ?.
MagicModelHitEffect::MagicModelHitEffect(TESObjectREFR* apTarget, const char* apFilename, float afTime) : MagicHitEffect(apTarget, 0)
{
    spObject = 0;
    spTarget = 0;
    b3rdPerson = 0;
    pFilename = apFilename;
    bOwnPath = 0;
    if (afTime < 0.0f)
        fLifetime = 3.402823466e+38f;
    else
        this->fLifetime = afTime;
}

// Name src: OR PDB. Inline per the Xbox signed null test (cmpwi) in MagicModelHitEffect::Init.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
ActiveEffect* MagicHitEffect::GetActiveEffect()
{
    return pEffect;
}

// Loads the model and starts its hit animation.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0069E9A0 XB1.2.1 0x8245A178 PC1.2 0x0069E570 PC1.1 0x00686F50 PC1.0 0x00687270 XB1.0 ?.
bool MagicModelHitEffect::Init()
{
    NiControllerManager* pmanager;
    NiControllerSequence* pseq;
    if (GetActiveEffect())
    {
        fAge = GetActiveEffect()->GetElapsedTime();
        bFinished = (GetActiveEffect()->GetEffectItem()->GetEffectSetting()->IsFlagSet(EffectSetting::PERSIST)) == 0;
    }
    if (pTarget && ((TESObjectREFR*)pTarget)->Get3D())
    {
        if ((PlayerCharacter*)pTarget == pPlayer)
            b3rdPerson = pPlayer->Is3rdPerson();
        if (pFilename && *pFilename)
        {
            NiNode* model = pModelLoader->LoadFile(this->pFilename, false, NiBSLODNode::LOD_MULT_NONE, 1);
            if (model)
            {
                pmanager = (NiControllerManager*)NiObject::DynamicCast(&NiControllerManager::ms_RTTI,
                model->GetControllers());
                if (pmanager && !pmanager->GetSequenceByName("SpecialIdle_HitEffect"))
                    return false;
            }
            spObject = MagicProjectile::Clone3D(this->pFilename);
            pModelLoader->ReleaseModel(this->pFilename, 0, 1);
            if (this->spObject && ((TESObjectREFR*)pTarget)->Get3D())
            {
                UpdatePosition();
                BSUtilities::ProcessSelectiveUpdate((NiAVObject*)(NiObject*)this->spObject);
                ((NiAVObject*)(NiObject*)this->spObject)->Update((float)appTimer.GetTime() / 1000.0f, true);
                pmanager = (NiControllerManager*)NiObject::DynamicCast(&NiControllerManager::ms_RTTI,
                    static_cast<NiObjectNET*>((NiObject*)this->spObject)->GetControllers());
                if (pmanager)
                {
                    pseq = pmanager->GetSequenceByName("SpecialIdle_HitEffect");
                    if (pseq)
                    {
                        pmanager->DeactivateAll(0.0f);
                        pmanager->ActivateSequence(pseq, 0, false, 1.0f, 0.0f, 0);
                        pmanager->SetActive(true);
                        if (fAge > 0.0f)
                            pseq->SetOffset(pseq->GetBeginKeyTime() + fAge);
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0069EB60 XB1.2.1 0x8245A3E0 PC1.2 0x0069E730 PC1.1 0x006870F0 PC1.0 0x00687410 XB1.0 ?.
bool MagicModelHitEffect::Update(float afTimeDelta)
{
    if (!pTarget || !((TESObjectREFR*)pTarget)->Get3D())
        return false;
    if (!MagicHitEffect::Update(afTimeDelta))
        return false;
    if (spObject)
    {
        UpdatePosition();
        NiControllerManager* pmanager = (NiControllerManager*)NiObject::DynamicCast(&NiControllerManager::ms_RTTI,
            static_cast<NiObjectNET*>((NiObject*)this->spObject)->GetControllers());
        if (pmanager)
        {
            NiControllerSequence* pseq = pmanager->GetSequenceByName("SpecialIdle_HitEffect");
            if (pseq && pseq->GetLastTime() > pseq->GetEndKeyTime() && pseq->GetState())
            {
                if (pseq->GetCycleType() == NiTimeController::CLAMP || bFinished)
                {
                    bFinished = 1;
                    pseq->Deactivate(0.0f, false);
                    fLifetime = fAge;
                }
            }
        }
    }
    if (bFinished && fAge > this->fLifetime + 2.0f)
        return false;
    return true;
}

// Places the model at the target.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0069EC30 XB1.2.1 0x8245A540 PC1.2 0x0069E800 PC1.1 0x006871C0 PC1.0 0x006874E0 XB1.0 ?.
void MagicModelHitEffect::UpdatePosition()
{
    NiNode* pbip;
    if ((PlayerCharacter*)pTarget == pPlayer)
    {
        b3rdPerson = pPlayer->Is3rdPerson();
        pbip = (NiNode*)pPlayer->Get3D(false);
    }
    else
        pbip = (NiNode*)((TESObjectREFR*)pTarget)->Get3D();
    UpdateParentCell((NiAVObject*)(NiObject*)spObject);
    if (!pbip)
        return;
    NiPoint3 position;
    if ((((TESObjectREFR*)pTarget)->IsActor() && ((TESObjectREFR*)pTarget)->IsDead(false)) || ((TESObjectREFR*)pTarget)->IsKnockedOut())
    {
        bool lower = true;
        NiNode* pnode = pbip->IsNode();
        if (pnode && pnode->GetArrayCount() > 0)
        {
            NiAVObject* ptarget = pnode->GetAt(0);
            if (ptarget && (pnode = ptarget->IsNode()) != 0 && pnode->GetArrayCount() > 0)
            {
                ptarget = pnode->GetAt(0);
                if (ptarget && (pnode = ptarget->IsNode()) != 0 && pnode->GetLocalTransform().m_Translate != NiPoint3::ZERO)
                    lower = false;
            }
        }
        position = pbip->GetWorldTransform().m_Translate;
        if (lower)
            position.z -= 64.0f;
    }
    else if (((TESObjectREFR*)pTarget)->GetObjectReference() && ((TESObjectREFR*)pTarget)->GetObjectReference()->GetFormType() == DOOR_ID)
    {
        position = pbip->GetWorldBound().m_kCenter;
        position.z = pbip->GetWorldTransform().m_Translate.z;
    }
    else
        position = pbip->GetWorldTransform().m_Translate;
    if (this->spObject)
    {
        ((NiAVObject*)(NiObject*)this->spObject)->SetTranslate(position);
        ((NiAVObject*)(NiObject*)this->spObject)->SetRotate(pbip->GetLocalTransform().m_Rotate);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0069EF10 XB1.2.1 0x8245AA58 PC1.2 0x0069EAE0 PC1.1 0x00687470 PC1.0 0x00687790 XB1.0 ?.
void MagicModelHitEffect::FinishInitLoadGame(ActiveEffect* apEffect, TESObjectREFR* apTarget, void* apData)
{
    MagicHitEffect::FinishInitLoadGame(apEffect, apTarget, 0);
    void* pdata = (void*)pFilename;
    if (apEffect)
        this->pFilename = apEffect->GetEffectItem()->GetEffectSetting()->GetModel();
    else
        this->pFilename = (const char*)apData;
    float ftempAge = fAge;
    bool btempFinished = bFinished;
    Init();
    fAge = ftempAge;
    bFinished = btempFinished;
    if (pdata)
    {
        void* ptempBuffer = pSaveLoadGame->GetBufferPointer();
        pSaveLoadGame->SetBufferPointer((UInt8*)pdata);
        UInt16 isize;
        pSaveLoadGame->LoadGameData(&isize, 2);
        if (spObject)
        {
            NiControllerManager* pmanager = (NiControllerManager*)NiObject::DynamicCast(&NiControllerManager::ms_RTTI,
                static_cast<NiObjectNET*>((NiObject*)this->spObject)->GetControllers());
            if (pmanager)
            {
                                float ftime = -1.0f;
                if (apTarget && apTarget->IsActor() && apEffect)
                {
                    MiddleHighProcess* pprocess = dynamic_cast<MiddleHighProcess*>(((MobileObject*)apTarget)->GetCurrentAIProcess());
                    if (pprocess && pprocess->GetAnimation())
                        ftime = pprocess->GetAnimation()->GetTime();
                }
                TESObjectREFR::LoadControllerManager(pmanager, this->spObject, ftime);
            }
        }
        pSaveLoadGame->SetBufferPointer((UInt8*)ptempBuffer);
        g_formHeap.FreeIfNotNull((void*)pdata);
    }
    Update(0.0f);
}
