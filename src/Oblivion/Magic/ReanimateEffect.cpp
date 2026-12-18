// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/ReanimateEffect.cpp).
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#include <math.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/Magic/CommandEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Magic/ReanimateEffect.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/Animation.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/Package.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESSaveLoadGame.h"

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A3A00 XB1.2.1 0x82460A80 PC1.2 0x006A35A0 PC1.1 0x0068BA80 PC1.0 0x0068BCE0 XB1.0 ?.
ActiveEffect* ReanimateEffect::Copy()
{
    ReanimateEffect* presult = new ReanimateEffect(pCaster, pSpell, pEffect);
    CopyData(presult);
    presult->pBody = pBody;
    presult->iState = iState;
    presult->fSaveTime = fSaveTime;
#ifdef VIBLIVION
    presult->kSaveTime = kSaveTime;
#endif
    presult->StartPos = StartPos;
    presult->StartRot = StartRot;
    return presult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A40B0 XB1.2.1 0x82460B68 PC1.2 0x006A3C50 PC1.1 0x0068C1A0 PC1.0 0x0068C3D0 XB1.0 ?.
void ReanimateEffect::Start()
{
    MagicCaster* magicCaster = pCaster;
    if (!magicCaster)
    {
        Dispel(true);
        return;
    }
    Actor* ptarget = GetTarget() ? pTarget->GetTargetAsActor() : 0;
    if (!ptarget || !ptarget->IsDead(false))
    {
        Dispel(false);
        return;
    }
    ptarget->SetHavokDeath(false);
    ptarget->SetLifeState(ACTOR_LIFE_STATE_REANIMATE);
    if (ptarget->IsInCombat(true))
        ptarget->StopCombat(0);
    HighProcess* pprocess = (HighProcess*)ptarget->GetCurrentAIProcess();
    if (!pprocess->GetProcessLevel())
        pprocess->SetCurrentlyReanimating(1);
    ptarget->SetGhost(1);
    ptarget->SetHeading(this->pCaster->GetCasterStatsObject());
    if (ptarget->Get3D())
        ptarget->SetLocationOnReference(ptarget->Get3D()->GetWorldTransform().m_Translate);
    ptarget->InitHavok();
    ptarget->GetCurrentAIProcess()->SetActionHeadTrackTarget(0);
    ptarget->SetWantWeaponDrawn(0);
    ptarget->GameModActorValue(ActorValue::HEALTH, (float)(ptarget->GetBaseActorValue(ActorValue::HEALTH) - ptarget->GetActorFloatValue(ActorValue::HEALTH)), (Actor*)0);
    if (ptarget->Get3D())
    {
        ptarget->InitAnimation();
        ptarget->InitLightingPropertyPtr(ptarget->Get3D());
    }
    TESPackage* ppack = new TESPackage;
    ppack->SetPackType(PTYPE_DO_NOTHING);
    ppack->SetMustReachLocation(true);
    ppack->SetMustComplete(true);
    ppack->SetSkipFalloutBehavior(true);
    ppack->ePROCEDURE_TYPE = PACKAGE_PROCEDURE_DO_NOTHING;
    ptarget->PutCreatedPackage(ppack, true, true);
    NiNode* node = (NiNode*)ptarget->Get3D();
    if (!node)
        return;
    bhkWorld::SetMotion(node, hkMotion::MOTION_DYNAMIC, true, false);
    NiAVObject* pmove = node->GetObjectByName("Bip01 Spine2");
    if (pmove)
    {
        bhkCollisionObject* pcol = bhkCollisionObject::GetbhkCollisionObject(pmove);
        if (!pcol)
            return;
        pBody = (bhkRigidBody*)(bhkWorldObject*)pcol->GetWorldObject();
        static_cast<bhkRigidBody*>(pBody)->SetMotionType(hkMotion::MOTION_KEYFRAMED);
        static_cast<bhkRigidBody*>(pBody)->GetPosition(StartPos);
        static_cast<bhkRigidBody*>(pBody)->GetRotation(StartRot);
    }
    else
        Warning("No Bip01 Spine2 bone for reanimation. Need a backup bone!");
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A3F40 XB1.2.1 0x824614B0 PC1.2 0x006A3AE0 PC1.1 0x0068BF00 PC1.0 0x0068C160 XB1.0 ?.
void ReanimateEffect::Finish()
{
    if (pDataHandler->GetClearingData() || !GetTarget())
        return;
    Actor* ptarget = this->pTarget->GetTargetAsActor();
    if (!ptarget)
        return;
    if (iState < 50)
    {
        ptarget->SetGhost(0);
        if (pBody)
            static_cast<bhkRigidBody*>(pBody)->SetMotionType(hkMotion::MOTION_DYNAMIC);
        ptarget->Kill(0, 0.0f);
    }
    else if (!ptarget->IsDead(false))
        ptarget->Kill(0, 0.0f);
    if (GetCaster())
    {
        Actor* pcaster = this->pCaster->GetCasterAsActor();
        if (pcaster)
            CommandEffect::CleanupCommandedActor(ptarget, pcaster, false);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A3FD0 XB1.2.1 0x824615C8 PC1.2 0x006A3B70 PC1.1 0x0068BF80 PC1.0 0x0068C1E0 XB1.0 ?.
bool ReanimateEffect::CheckTarget(MagicTarget* apTarget)
{
    Character* ptarget = dynamic_cast<Character*>(apTarget->GetTargetStatsObject());
    if (ptarget && ptarget->IsDead(false) && !ptarget->IsReanimated() && ptarget->GetLifeState() != ACTOR_LIFE_STATE_ESSENTIAL_DOWN)
        return true;
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A4030 XB1.2.1 0x82461678 PC1.2 0x006A3BD0 PC1.1 0x0068BFE0 PC1.0 0x0068C240 XB1.0 ?.
ActiveEffect* ReanimateEffect::Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    return new ReanimateEffect(apCaster, apSpell, apEffect);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x006A3680 XB1.2.1 ? PC1.2 F0x00693A30 PC1.1 F0x0068B120 PC1.0 F0x0068CBF0 XB1.0 ?.
// FUNCTION PC1.2.1 0x006A3850 XB1.2.1 0x82461738 PC1.2 0x006A33F0 PC1.1 0x0068C080 PC1.0 0x0068C2B0 XB1.0 ?.
UInt16 ReanimateEffect::GetSaveSize(Actor* apActor)
{
    UInt16 size = ActiveEffect::GetSaveSize(apActor);
    size += 0x24;
    return size;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A3870 XB1.2.1 0x82461768 PC1.2 0x006A3410 PC1.1 0x0068C090 PC1.0 0x0068C2C0 XB1.0 ?.
void ReanimateEffect::SaveGame(Actor* apActor)
{
    ActiveEffect::SaveGame(apActor);
    pSaveLoadGame->SaveGameData(&iState, 4);
    pSaveLoadGame->SaveGameData(&fSaveTime, 4);
    pSaveLoadGame->SaveGameData(&StartPos, 0xC);
    pSaveLoadGame->SaveGameData(&StartRot, 0x10);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A38D0 XB1.2.1 0x824617F0 PC1.2 0x006A3470 PC1.1 0x0068C0F0 PC1.0 0x0068C320 XB1.0 ?.
void ReanimateEffect::LoadGame(Actor* apActor)
{
    ActiveEffect::LoadGame(apActor);
    pSaveLoadGame->LoadGameData(&iState, 4);
    pSaveLoadGame->LoadGameData(&fSaveTime, 4);
#ifdef VIBLIVION
    kSaveTime = (double)fSaveTime;
#endif
    pSaveLoadGame->LoadGameData(&StartPos, 0xC);
    pSaveLoadGame->LoadGameData(&StartRot, 0x10);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A4370 XB1.2.1 0x824618F8 PC1.2 0x006A3F10 PC1.1 0x0068C420 PC1.0 0x0068C650 XB1.0 ?.
void ReanimateEffect::FinishInitLoadGame(Actor* apActor)
{
    ActiveEffect::FinishInitLoadGame(apActor);
    NiNode* pmove = (NiNode*)apActor->Get3D();
    if (!pmove)
        return;
    BSFaceGenAnimationData* panimData = apActor->GetFaceAnimationData();
    if (panimData)
    {
        if (iState < 40)
            panimData->SetDead(true, 1);
        else
            panimData->SetDead(false, 0);
    }
    if (iState < 30)
        bhkWorld::SetMotion(pmove, hkMotion::MOTION_DYNAMIC, true, false);
    NiAVObject* pav = pmove->GetObjectByName("Bip01 Spine2");
    if (pav)
    {
        bhkCollisionObject* pcol = bhkCollisionObject::GetbhkCollisionObject(pav);
        if (!pcol)
            return;
        pBody = (bhkRigidBody*)(bhkWorldObject*)pcol->GetWorldObject();
        static_cast<bhkRigidBody*>(pBody)->SetMotionType(hkMotion::MOTION_KEYFRAMED);
    }
    else
        Warning("No Bip01 Spine2 bone for reanimation. Need a backup bone!");
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A3930 XB1.2.1 0x82461A00 PC1.2 0x006A34D0 PC1.1 0x0068C150 PC1.0 0x0068C380 XB1.0 ?.
void ReanimateEffect::Revert(Actor* apActor)
{
    ActiveEffect::Revert(apActor);
    if (iState < 50 && apActor && apActor->Get3D() && pBody)
        static_cast<bhkRigidBody*>(pBody)->SetMotionType(hkMotion::MOTION_DYNAMIC);
}

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x006A3980 XB1.2.1 0x824609D0 PC1.2 0x006A3520 PC1.1 0x0068BA00 PC1.0 0x0068BC60 XB1.0 ?.
ReanimateEffect::ReanimateEffect(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect)
    : ActiveEffect(apCaster, apSpell, apEffect)
{
    pBody = 0;
    fSaveTime = 0.0f;
#ifdef VIBLIVION
    kSaveTime = 0.0;
#endif
    iState = 0;
    NiPoint3 zero;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    StartPos = zero;
    StartRot = NiQuaternion::IDENTITY;
}

extern TESEyes* pReanimateEyes;

// Steps the reanimation of a corpse through its states: 0x0A pulls the corpse body to the pose it was killed in, 0x14 starts the
// get-up animation, 0x1E waits and updates the face, 0x28 brings the actor back to life and 0x32 hands it to the caster as a commanded
// actor.
// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006A3AC0 XB1.2.1 0x82460EF0 PC1.2 0x006A3660 PC1.1 0x0068BB30 PC1.0 0x0068BD90 XB1.0 ?.
void ReanimateEffect::Update(float afSecondsElapsed)
{
    Actor* ptarget = GetTarget() ? this->pTarget->GetTargetAsActor() : 0;
    Actor* pcaster = this->pCaster ? this->pCaster->GetCasterAsActor() : 0;
    if (!pcaster)
    {
        Dispel(true);
        return;
    }
    if (!pBody || !ptarget)
        return;
    if (ptarget->IsDead(false))
    {
        Dispel(false);
        return;
    }
    if (!iState)
    {
        fSaveTime = 0.0f;
#ifdef VIBLIVION
        kSaveTime = 0.0;
#endif
        iState = 0xA;
    }
    if (iState == 0xA)
    {
        BaseProcess* pprocess = ptarget->GetCurrentAIProcess();
        if (!pprocess->GetProcessLevel())
            static_cast<HighProcess*>(pprocess)->SetCurrentlyReanimating(true);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        // 1.0/1.1 keep the elapsed time as a float.
        float dElapsed = fElapsedSeconds - fSaveTime;
        if (dElapsed > 5.0f)
            iState = 0x14;
        float fT = NiMin(1.0f, dElapsed * 0.25f);
#elif defined(VIBLIVION)
        double dElapsed = NiTimeDiff(GetElapsedTimePrecise(), kSaveTime);
        if (dElapsed > 5.0)
            iState = 0x14;
        float fT = NiMin(1.0f, (float)(dElapsed * 0.25));
#else
        double dElapsed = fElapsedSeconds - fSaveTime;
        if (dElapsed > 5.0)
            iState = 0x14;
        float fT = NiMin(1.0f, dElapsed * 0.25);
#endif
        hkVector4 kEnd;
        NI2HK(&kEnd, &StartPos);
        hkVector4 kStart;
        NI2HK(&kStart, &StartPos);
        kEnd(2) = kEnd(2) + NI2HK(100.0f);
        kEnd.setInterpolate4(kStart, kEnd, fT);
        NiPoint3 kBodyPosition;
        static_cast<bhkRigidBody*>(pBody)->GetPosition(kBodyPosition);
        NiPoint3 kDelta = pcaster->GetLocationOnReference() - kBodyPosition;
        float fHeading = atan2(kDelta.y, kDelta.x);
        NiMatrix3 matrix;
        matrix.FromEulerAnglesZYX(-fHeading, 0.5f, NI_HALF_PI);
        hkRotation hkmatrix;
        NI2HK(&hkmatrix, &matrix);
        hkQuaternion kFrom(StartRot.m_fX, StartRot.m_fY, StartRot.m_fZ, StartRot.m_fW);
        hkQuaternion kTo;
        kTo.set(hkmatrix);
        hkQuaternion kRotation;
        kRotation.setSlerp(kFrom, kTo, fT);
        ((bhkRigidBody*)pBody)->ApplyKeyframe(kEnd, kRotation, 1.0f / afSecondsElapsed, 1.0f);
        ptarget->SetHeading(this->pCaster->GetCasterStatsObject());
    }
    else if (iState == 0x14)
    {
        Animation* panim = ptarget->GetAnimation();
        NiNode* p3D = (NiNode*)ptarget->Get3D();
        if (!p3D || !panim)
            return;
        iState = 0x1E;
        ptarget->ReloadTargets(true);
        panim->PlayGroup(0, ACTION_NORMAL, -1);
        bhkBlendController::DoGetUp(p3D, 0.0f);
        BaseProcess* pprocess = ptarget->GetCurrentAIProcess();
        if (!pprocess->GetProcessLevel())
            static_cast<HighProcess*>(pprocess)->SetCurrentlyReanimating(false);
        ptarget->GetExtra()->SetRagDollData(0);
        fSaveTime = this->fElapsedSeconds;
#ifdef VIBLIVION
        kSaveTime = GetElapsedTimePrecise();
#endif
    }
    else if (iState == 0x1E)
    {
#ifdef VIBLIVION
        if (!(NiTimeDiff(GetElapsedTimePrecise(), kSaveTime) > 2.0))
            return;
        iState = 0x28;
        kSaveTime = GetElapsedTimePrecise();
        fSaveTime = NiTimeToFloat(kSaveTime);
#else
        if (!(fElapsedSeconds - fSaveTime > 2.0f))
            return;
        iState = 0x28;
        fSaveTime = fElapsedSeconds;
#endif
        NiNode* p3D = (NiNode*)ptarget->Get3D();
        if (p3D)
            bhkWorld::SetMotion(p3D, hkMotion::MOTION_KEYFRAMED, true, false);
        TESNPC* pnpc = dynamic_cast<TESNPC*>(ptarget->GetObjectReference());
        if (pnpc)
            pnpc->SwapEyes((TESEyes*)pReanimateEyes);
        BSFaceGenAnimationData* panimData = ptarget->GetFaceAnimationData();
        if (panimData)
            panimData->SetDead(false, false);
    }
    else if (iState == 0x28)
    {
#ifdef VIBLIVION
        if (!(NiTimeDiff(GetElapsedTimePrecise(), kSaveTime) > 1.0))
            return;
#else
        if (!(fElapsedSeconds - fSaveTime > 1.0f))
            return;
#endif
        iState = 0x32;
        ptarget->SetLifeState(ACTOR_LIFE_STATE_REANIMATE);
        ptarget->SetGhost(false);
        CommandEffect::InitCommandedActor(ptarget, pcaster);
    }
    else if (iState == 0x32)
    {
        ptarget->GetCurrentAIProcess()->ClearActionHeadTrackTarget();
        CommandEffect::UpdateCommandedActor(ptarget, pcaster);
    }
}

typedef ActiveEffect* (*ActiveEffectCreateFn)(MagicCaster*, MagicItem*, EffectItem*);

// Static initializer registering the ReanimateEffect factory.
// INIT PC1.2.1 0x009FED40 XB1.2.1 0x82A0AAF0 PC1.2 0x009FEA60 PC1.1 0x009D6810 PC1.0 0x009C5CA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C0DF XB1.2.1 ? PC1.2 0x00B3C0DF PC1.1 0x00AFFABC PC1.0 0x00AE60DC XB1.0 ?. Name src: inferred
bool g_bReanimateEffectRegistered = ActiveEffect::RegisterActiveEffect(MagicSystem::REANIMATE, ReanimateEffect::Instantiate);

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x00691A50 XB1.2.1 ? PC1.2 F0x006929B0 PC1.1 0x0068C050 PC1.0 F0x0067B230 XB1.0 ?.
bool ReanimateEffect::CheckDeletedCaster(MagicCaster* apCaster)
{
    bool bresult = ActiveEffect::CheckDeletedCaster(apCaster);
    if (bresult)
        Dispel(true);
    return bresult;
}

// FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
ReanimateEffect::~ReanimateEffect()
{
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void HighProcess::SetCurrentlyReanimating(bool abCurrentlyReanimating)
{
    bCurrentlyReanimating = abCurrentlyReanimating;
}
