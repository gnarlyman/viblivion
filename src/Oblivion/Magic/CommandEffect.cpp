// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/CommandEffect.cpp).
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Magic/CommandEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00692370 XB1.2.1 ? PC1.2 0x00691EE0 PC1.1 0x0067B660 PC1.0 0x0067B900 XB1.0 ?.
CommandEffect::CommandEffect(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect)
    : ActiveEffect(apCaster, apSpell, apEffect)
{
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006923A0 XB1.2.1 ? PC1.2 F0x00691D90 PC1.1 0x0067B690 PC1.0 0x0067B930 XB1.0 ?.
ActiveEffect* CommandEffect::Copy()
{
    CommandEffect* presult = new CommandEffect(pCaster, pSpell, pEffect);
    CopyData(presult);
    return presult;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x006A3680 XB1.2.1 ? PC1.2 F0x00693A30 PC1.1 F0x0068B120 PC1.0 F0x0068CBF0 XB1.0 ?.
// FUNCTION PC1.2.1 0x006926B0 XB1.2.1 0x8244B5E0 PC1.2 0x00692220 PC1.1 0x0067B960 PC1.0 0x0067BC00 XB1.0 ?.
void CommandEffect::Start()
{
    Actor* ptarget = GetTarget() ? pTarget->GetTargetAsActor() : 0;
    Actor* pcaster = GetCaster() ? pCaster->GetCasterAsActor() : 0;
    if (ptarget && pcaster)
        InitCommandedActor(ptarget, pcaster);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006926F0 XB1.2.1 0x8244B660 PC1.2 0x00692260 PC1.1 0x0067B9A0 PC1.0 0x0067BC40 XB1.0 ?.
void CommandEffect::Update(float afSecondsElapsed)
{
    Actor* ptarget;
    if (GetTarget())
        ptarget = this->pTarget->GetTargetAsActor();
    else
        ptarget = 0;
    Actor* pcaster;
    if (GetCaster())
        pcaster = this->pCaster->GetCasterAsActor();
    else
        pcaster = 0;
    if (ptarget && pcaster)
    {
        if (ptarget->IsDead(false) || ptarget->IsDying())
            Dispel(false);
        else
            UpdateCommandedActor(ptarget, pcaster);
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00692770 XB1.2.1 0x8244B720 PC1.2 0x006922E0 PC1.1 0x0067BA10 PC1.0 0x0067BCB0 XB1.0 ?.
void CommandEffect::Finish()
{
    Actor* ptarget = GetTarget() ? pTarget->GetTargetAsActor() : 0;
    Actor* pcaster = GetCaster() ? pCaster->GetCasterAsActor() : 0;
    if (ptarget && pcaster)
        CleanupCommandedActor(ptarget, pcaster, true);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00692430 XB1.2.1 0x8244B7A8 PC1.2 0x00691FA0 PC1.1 0x0067B710 PC1.0 0x0067B9B0 XB1.0 ?.
void CommandEffect::InitCommandedActor(Actor* apTarget, Actor* apCaster)
{
    apTarget->ModifyDispositionTowardActor(apCaster, 100.0f);
    apTarget->GetCurrentAIProcess()->SetCommandingActor(apCaster);
    apTarget->MagicModActorValue(ActorValue::CONFIDENCE, 100, 0);
    if (apCaster != pPlayer)
    {
        TESPackage* pcasterpack = apCaster->GetCurrentAIProcess()->GetPackageThatIsRunning();
        if (pcasterpack && pcasterpack->GetPackType() != 0xC)
            return;
    }
    TESPackage* ppack = new TESPackage;
    ppack->SetPackType(PTYPE_SUMMON_CREATURE_DEFEND);
    ppack->PackData.iPackFlags |= 0x401006;
    PackageLocation ploc;
    ploc.SetLocReference(apCaster);
    ploc.SetRadius(1500);
    ploc.SetLocType(PLT_REFERENCE);
    ppack->SetPackageLocation(&ploc);
    PackageTarget target;
    target.SetTargType(PTT_REFERENCE);
    target.SetTargReference(apCaster);
    target.SetTargValue(300);
    ppack->SetPackageTarget(&target);
    ppack->ePROCEDURE_TYPE = PACKAGE_PROCEDURE_SUMMON_CREATURE_DEFEND;
    apTarget->PutCreatedPackage(ppack, 0, 1);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006925C0 XB1.2.1 0x8244B908 PC1.2 0x00692130 PC1.1 0x0067B880 PC1.0 0x0067BB20 XB1.0 ?.
void CommandEffect::UpdateCommandedActor(Actor* apTarget, Actor* apCaster)
{
    if (!apTarget->GetCurrentAIProcess())
        return;
    if (apTarget->GetCurrentAIProcess()->GetCommandingActor() != apCaster)
        apTarget->GetCurrentAIProcess()->SetCommandingActor(apCaster);
    if (apTarget->IsInCombat(true))
        return;
    TESPackage* pcasterpack = 0;
    if (apCaster != pPlayer)
        pcasterpack = apCaster->GetCurrentAIProcess()->GetPackageThatIsRunning();
    TESPackage* ppackage = apTarget->GetCurrentAIProcess()->GetPackageThatIsRunning();
    if (pcasterpack && pcasterpack->GetPackType() != 0xC)
        return;
    if (ppackage)
    {
        if (ppackage->GetPackType() == 0x1F)
            return;
        if (apTarget->IsRunningRunOnce())
            return;
    }
    apTarget->InitiateSummonCreatureDefendPackage(apCaster);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00692660 XB1.2.1 0x8244BA18 PC1.2 0x006921D0 PC1.1 0x0067B910 PC1.0 0x0067BBB0 XB1.0 ?.
void CommandEffect::CleanupCommandedActor(Actor* apTarget, Actor* apCaster, bool abClearCommandingActor)
{
    if (apTarget->GetCurrentAIProcess() && abClearCommandingActor)
        apTarget->GetCurrentAIProcess()->SetCommandingActor(0);
    apTarget->ModifyDispositionTowardActor(apCaster, -100.0f);
    apTarget->MagicModActorValue(ActorValue::CONFIDENCE, -100, 0);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x00691A50 XB1.2.1 ? PC1.2 F0x006929B0 PC1.1 F0x0068C050 PC1.0 F0x0067B230 XB1.0 ?.
bool CommandEffect::CheckDeletedCaster(MagicCaster* apCaster)
{
#ifdef VIBLIVION
    if (apCaster == pCaster)
        Dispel(true);
    return ActiveEffect::CheckDeletedCaster(apCaster);
#else
    bool bresult = ActiveEffect::CheckDeletedCaster(apCaster);
    if (bresult)
        Dispel(true);
    return bresult;
#endif
}

// FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
CommandEffect::~CommandEffect()
{
}
