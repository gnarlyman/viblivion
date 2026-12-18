// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/MagicProjectile.cpp).
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkRigidBodyT.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkConvert.h"
#include "BSShared/BSCloningProcess.h"
#include "BSShared/BSXFlags.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include <hkcollide/collector/raycollector/hkAllRayHitCollector.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/FaderManager.h"
#include "Oblivion/Magic/MagicBallProjectile.h"
#include "Oblivion/Magic/MagicBoltProjectile.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicFogProjectile.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicSprayProjectile.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TES.h"
#include "TESShared/TESAmmo.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESSaveLoadGame.h"
#include "Types.h"
#include "TESShared/GlobalFunc.h"

// GLOBAL PC1.2.1 0x00B3C0D0 XB1.2.1 ? PC1.2 0x00B3C0D0 PC1.1 0x00AFF764 PC1.0 0x00AE5DDC XB1.0 ?. Name src: OR PDB
float MagicProjectile::fProjectileTracker;


// Name & args src: EXE.
// FUNCTION PC1.2.1 0x0069FBD0 XB1.2.1 0x8245E2D8 PC1.2 0x0069F7A0 PC1.1 0x006880D0 PC1.0 0x006883F0 XB1.0 ?.

// FUNCTION PC1.2.1 0x0069F2B0 XB1.2.1 0x8245AED0 PC1.2 0x0069EE80 PC1.1 0x00687D80 PC1.0 0x006880A0 XB1.0 ?.
MagicProjectile::MagicProjectile()
{
    SetStillLoading(true);
    fAge = 0.0f;
    pCaster = 0;
    pSpell = 0;
    pDominantEffect = 0;
    pAVEffect = 0;
    fSpeed = 0.0f;
    fDistanceMoved = 0.0f;
    pCurrentProcess = new HighProcess;
    SetObjectReference((TESBoundObject*)GetObjectReference());
}

// Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0069F360 XB1.2.1 0x8245AF90 PC1.2 0x0069EF30 PC1.1 0x00687E30 PC1.0 0x00688150 XB1.0 ?.
MagicProjectile::MagicProjectile(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apDominantEffect,
    EffectSetting* apAVEffect, NiPoint3 aOrigin, NiPoint3 aRotation)
{
    fAge = 0.0f;
    pCaster = apCaster;
    pSpell = apSpell;
    pDominantEffect = apDominantEffect;
    pAVEffect = apAVEffect;
    fLastUpdate = g_processManager.GetSystemTimeClock();
    fSpeed = 0.0f;
    fDistanceMoved = 0.0f;
    pCurrentProcess = new HighProcess;
    SetLocationOnReference(aOrigin);
    SetAngleOnReference(aRotation);
    TESObjectREFR* pcasterObject = (TESObjectREFR*)apCaster->GetCasterStatsObject();
    if (pcasterObject)
        SetParentCell(pcasterObject->GetParentCell());
    SetObjectReference((TESBoundObject*)GetObjectReference());
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0069F1D0 XB1.2.1 ? PC1.2 0x0069EDA0 PC1.1 0x00687970 PC1.0 0x00687C90 XB1.0 ?.
void MagicProjectile::Collide(NiPoint3 aContactPoint, bhkRigidBody* apTargetBody, TESObjectREFR* apCollidee, bool abFizzle)
{
}

// Deletes the projectile once its cell is unloaded.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0069F190 XB1.2.1 0x8245B568 PC1.2 0x0069ED60 PC1.1 0x00687930 PC1.0 0x00687C50 XB1.0 ?.
bool MagicProjectile::ChangeProcessLevel()
{
    bool result = true;
    if (!tes->IsCellLoaded(GetParentCell(), true))
    {
        if (this)
            delete this;
        result = false;
    }
    return result;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0069FB80 XB1.2.1 0x8245B918 PC1.2 0x0069F750 PC1.1 0x006880F0 PC1.0 0x00688410 XB1.0 ?.
void MagicProjectile::SetDisplayGeometry(bool abTF)
{
    bhkCharacterController* pcon = GetCharController();
    if (pcon)
    {
        if (abTF)
        {
            pcon->BuildDisplayGeometry(0);
            BuildAreaEffectGeometry();
        }
        else
        {
            pcon->KillDisplayGeometry();
            KillAreaEffectGeometry();
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0069F740 XB1.2.1 0x8245BA18 PC1.2 0x0069F310 PC1.1 0x00687980 PC1.0 0x00687CA0 XB1.0 ?.
UInt16 MagicProjectile::GetSaveSize(UInt32 aiFlags)
{
    UInt16 size = MobileObject::GetSaveSize(aiFlags);
    size += 0xC;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x48)
        size += 4;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x64)
        size += 4;
    return size;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0069F770 XB1.2.1 0x8245BA78 PC1.2 0x0069F340 PC1.1 0x006879B0 PC1.0 0x00687CD0 XB1.0 ?.
void MagicProjectile::SaveGame(UInt32 aiFlags)
{
    MobileObject::SaveGame(aiFlags);
    UInt32 icasterID = pCaster->GetMagicCasterFormID();
    SaveNumericID(&icasterID, 4);
    UInt32 ispellID = pSpell->GetMagicItemFormID();
    SaveNumericID(&ispellID, 4);
    float fLastUpdateSave = NiTimeToFloat(fLastUpdate);
    SaveGameData(&fLastUpdateSave, 4);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x48)
        SaveGameData(&fAge, 4);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x64)
        SaveGameData(&fDistanceMoved, 4);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0069F800 XB1.2.1 0x8245BB40 PC1.2 0x0069F3D0 PC1.1 0x00687A40 PC1.0 0x00687D60 XB1.0 ?.
void MagicProjectile::LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags)
{
    MobileObject::LoadGame(aiFlags, aiCurrentFlags);
    UInt32 icasterID;
    LoadNumericID(&icasterID, 4);
    pCaster = (MagicCaster*)(uintptr_t)icasterID;
    UInt32 ispellID;
    LoadNumericID(&ispellID, 4);
    pSpell = (MagicItem*)(uintptr_t)ispellID;
    float fLastUpdateLoad = 0.0f;
    LoadGameData(&fLastUpdateLoad, 4);
    fLastUpdate = fLastUpdateLoad;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x48)
        LoadGameData(&fAge, 4);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x64)
        LoadGameData(&fDistanceMoved, 4);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0069F280 XB1.2.1 0x8245BD28 PC1.2 0x0069EE50 PC1.1 0x00687B70 PC1.0 0x00687E90 XB1.0 ?.
bool MagicProjectile::CheckDeletedCaster(MagicCaster* apCaster)
{
    bool result = false;
    if (apCaster == pCaster)
    {
        pCaster = 0;
        result = true;
        SetDelete(true);
    }
    return result;
}

// Shared base object of the magic projectiles.
// GLOBAL PC1.2.1 0x00B3C0CC XB1.2.1 ? PC1.2 0x00B3C0CC PC1.1 0x00AFF760 PC1.0 0x00AE5DD8 XB1.0 ?. Name src: OR PDB
TESBoundObject* MagicProjectile::pDummyObjectRef;

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0069F100 XB1.2.1 0x8245B4C8 PC1.2 0x0069ECD0 PC1.1 0x006878A0 PC1.0 0x00687BC0 XB1.0 ?.
TESBoundObject* MagicProjectile::GetObjectReference()
{
    if (!MagicProjectile::pDummyObjectRef)
    {
        TESAmmo* pammoObject = new TESAmmo();
        pammoObject->SetModel("marker_error.nif");
        MagicProjectile::pDummyObjectRef = pammoObject;
        pDataHandler->AddFormToDataHandler(pammoObject);
    }
    return MagicProjectile::pDummyObjectRef;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0069F1E0 XB1.2.1 0x8245BBF8 PC1.2 0x0069EDB0 PC1.1 0x00687AD0 PC1.0 0x00687DF0 XB1.0 ?.
void MagicProjectile::InitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags)
{
    UInt32 casterID = (UInt32)(uintptr_t)pCaster;
    pCaster = MagicCaster::GetMagicCasterByNumericID(casterID);
    UInt32 itemID = (UInt32)(uintptr_t)pSpell;
    pSpell = MagicItem::GetMagicItemByNumericID(itemID);
    pDominantEffect = pSpell->GetCostliestEffect((MagicSystem::Range)2, 0);
    pAVEffect = pSpell->GetAVEffect((MagicSystem::Range)0);
    Load3D();
    MobileObject::InitLoadGame(aiFlags, aiOldFlags);
    g_processManager.RemoveReference(this, GetCurrentProccesType());
    g_processManager.AddReference(this, GetCurrentProccesType(), 0, 0, 0);
    if (!pCaster || !pSpell)
        pSaveLoadGame->AddFormToDeferredDeletionsList(this);
}


// Advances the projectile by the process time since its last update.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0069F060 XB1.2.1 0x8245B230 PC1.2 0x0069EC30 PC1.1 0x006875C0 PC1.0 0x006878E0 XB1.0 ?.
void MagicProjectile::Process(float afDelta)
{
    NiTime fcurrentTime = g_processManager.GetSystemTimeClock();
    float fdeltaTime = (float)NiTimeDiff(fcurrentTime, fLastUpdate);
    if (fLastUpdate > fcurrentTime || fLastUpdate < 0.0f)
    {
        double dWrapped = (NiTimeToDouble(fcurrentTime) + 100000.0) - NiTimeToDouble(fLastUpdate);
        if (fLastUpdate >= 0.0f && fcurrentTime >= 0.0f && dWrapped > 0.0 && dWrapped < 0.3)
        {
            fdeltaTime = (float)dWrapped;
        }
        else
        {
            fdeltaTime = 0.0f;
            if (fcurrentTime > 0.0f && fcurrentTime < 0.3f)
                fdeltaTime = NiTimeToFloat(fcurrentTime);
        }
    }
    fLastUpdate = fcurrentTime;
    if (pFaderManager->GetFaderAlpha(FADER_TO_BLACK) > 0.0f)
        return;
    fAge += fdeltaTime;
    Update(fdeltaTime);
}

// Clones the loaded model of a path.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0069FBF0 XB1.2.1 0x8245B5E0 PC1.2 0x0069F7C0 PC1.1 0x00688130 PC1.0 0x00688450 XB1.0 ?.
NiAVObject* MagicProjectile::Clone3D(const char* apFilename)
{
    NiAVObject* pClone = 0;
    if (!apFilename)
    {
    }
    else if (!*apFilename)
    {
    }
    else
    {
        NiNode* pData3D = pModelLoader->LoadFile(apFilename, 0, NiBSLODNode::LOD_MULT_NONE, 1);
        if (pData3D)
        {
            BSCloningProcess cloneData(1.0f);
            pClone = (NiAVObject*)pData3D->Clone(cloneData);
            if (pClone)
            {
                pClone->SetAppCulled(false);
                pClone->SetScale(1.0f);
                pClone->SetRotate(NiMatrix3::IDENTITY);
                pClone->SetTranslate(NiPoint3::ZERO);
                if (pClone->GetParent())
                    pClone->m_pkParent = 0;
                pClone->UpdateProperties();
            }
        }
    }
    return pClone;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0069FD20 XB1.2.1 ? PC1.2 0x0069F8F0 PC1.1 0x00688280 PC1.0 0x006885A0 XB1.0 ?.
NiAVObject* MagicProjectile::Clone3D(EffectSetting* apAVEffect)
{
    return MagicProjectile::Clone3D(apAVEffect->GetModel());
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0069FD40 XB1.2.1 0x8245B700 PC1.2 0x0069F910 PC1.1 0x006882A0 PC1.0 0x006885C0 XB1.0 ?.
NiAVObject* MagicProjectile::Load3D()
{
    NiNode* pav = 0;
    if ((((GetFormFlags() >> 5) & 1) ? true : false) || (((GetFormFlags() >> 11) & 1) ? true : false))
        return 0;
    if (!Get3D())
    {
        pav = (NiNode*)Clone3D(pAVEffect->GetModel());
        if (pav)
        {
            if (((GetObjectReference()->GetFormFlags() >> 4) & 1) ? true : false)
                SetNoCollision(true);
            Set3DSimple(pav);
            pav->SetTranslate(GetLocationOnReference());
            pav->SetRotate(GetOrientation());
            bhkNiCollisionObject::ResetSim(pav, 1);
            BSXFlags* pdata = (BSXFlags*)pav->GetExtraData(BSXFlags::pTag);
            if (pdata && pdata->QFlame())
            {
                if (!GetFireOff())
                    TESObjectREFR::AddFlames(pav);
            }
            NiExtraData* pextraData = pav->GetExtraData("REF");
            TESObjectExtraData* prefextra = (TESObjectExtraData*)NiObject::DynamicCast(&TESObjectExtraData::ms_RTTI, pextraData);
            if (prefextra)
                prefextra->pReference = this;
            else
                pav->AddExtraData(new TESObjectExtraData(this));
            InitAnimation();
            pav->SetScale(GetScale());
            pav->UpdateNodeBound();
        }
    }
    return pav;
}

// Scene node the projectiles are attached to.

// FUNCTION PC1.2.1 0x0069FA60 XB1.2.1 0x8245B0E8 PC1.2 0x0069F630 PC1.1 0x00687F50 PC1.0 0x00688270 XB1.0 ?.
MagicProjectile::~MagicProjectile()
{
    if (pCurrentProcess)
        g_processManager.RemoveReference(this, (PROCESS_TYPE)this->GetCurrentAIProcess()->GetProcessLevel());
    if (m_spData3D)
        Main::MagicProjectileNode()->DetachChild(m_spData3D);
    if (pAVEffect)
    {
        TESModel* model = pAVEffect;
        if (model->cModel.Length() > 0)
            pModelLoader->ReleaseModel(model->GetModel(), 0, 1);
    }
    if (!pDataHandler->GetClearingData())
        CleanUpOtherMobileObjects(false);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0069F490 XB1.2.1 0x8245B2B0 PC1.2 0x0069F060 PC1.1 0x00687660 PC1.0 0x00687980 XB1.0 ?.
void MagicProjectile::Launch(MagicCaster* apCaster, NiAVObject* apData3D, MagicLight* apLight, MagicItem* apSpell,
    EffectItem* apDominantEffect, EffectSetting* apAVEffect, NiPoint3 aOrigin, NiPoint3 aRotation)
{
    EffectSetting* pavEffect = apAVEffect;
    if (!pavEffect)
        pavEffect = apDominantEffect->GetEffectSetting();
    MagicProjectile* pprojectile;
    switch (apAVEffect->GetProjectileType())
    {
    case MagicSystem::BALL:
        pprojectile = new MagicBallProjectile(apCaster, apSpell, apDominantEffect, pavEffect, aOrigin, aRotation,
            apData3D, apLight);
        break;
    case MagicSystem::BOLT:
        pprojectile = new MagicBoltProjectile(apCaster, apSpell, apDominantEffect, pavEffect, aOrigin, aRotation);
        break;
    case MagicSystem::FOG:
        pprojectile = new MagicFogProjectile(apCaster, apSpell, apDominantEffect, pavEffect, aOrigin, aRotation,
            apData3D, apLight);
        break;
    case MagicSystem::SPRAY:
        pprojectile = new MagicSprayProjectile(apCaster, apSpell, apDominantEffect, pavEffect, aOrigin, aRotation);
        break;
    default:
        return;
    }
    if (pprojectile)
        g_processManager.AddReference(pprojectile, PROCESS_TYPE_HIGH, 0, 0, 0);
}

// Ray cast request with an all-hits collector, as in ArrowProjectile.cpp.

// Casts a ray from the player's eye to a player's projectile and hits the first non-actor reference on it.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0069FF10 XB1.2.1 0x8245BD98 PC1.2 0x0069FAE0 PC1.1 0x00688450 PC1.0 0x00688770 XB1.0 ?.
void MagicProjectile::CheckShotBehindWall()
{
    NiAVObject* pAV3D = Get3D();
    MagicCaster* caster = pCaster;
    if (caster && caster->GetCasterStatsObject() != pPlayer || !pAV3D)
        return;
    bhkPickData pd;
    NiPoint3 spellPos = GetLocationOnReference();
    NiPoint3 origin = pPlayer->GetLocationOnReference();
    float height = pPlayer->GetEyeHeight();
    origin.z = pPlayer->GetScale() * height + origin.z;
    NiPoint3 dir = spellPos - origin;
    bhkCharacterController* pcon = GetCharController();
    CFilter filter = pcon ? pcon->GetCollisionFilter() : pPlayer->GetCollisionFilter();
    pd.m_filterInfo = filter.iFilter;
    pd.SetFrom(origin);
    NiPoint3 to = dir + origin;
    pd.SetTo(to);
    hkAllRayHitCollector pcollector;
    pd.SetAllCollector(&pcollector);
    if (!pPlayer->GetParentCell())
        return;
    TESObjectCELL* cell = pPlayer->GetParentCell();
    bhkWorld* world;
    if (cell->GetInterior())
        world = (bhkWorld*)cell->GetExtra()->GetBHKWorld();
    else
        world = (bhkWorld*)TESObjectCELL::ExteriorWorld();
    if (!world->PickObject(pd))
        return;
    for (int i = 0; ; i++)
    {
        if (i >= pcollector.m_hits.getSize())
            break;
        hkWorldRayCastOutput point = pcollector.m_hits[i];
        const hkCollidable* collidable = point.m_rootCollidable;
        float fraction = point.m_hitFraction;
        NiAVObject* pav = GetAVObjectForCollidable((hkCollidable*)collidable);
        if (!pav)
            continue;
        hkRigidBody* body = hkGetRigidBody(collidable);
        bhkRigidBody* pbody = (bhkRigidBody*)(body ? body->getUserData() : 0);
        TESObjectREFR* pref = TESObjectREFR::FindReferenceFor3D(pav);
        if (pref == pPlayer || pref == this || pref->IsActor() || !pbody)
            continue;
        Collide(dir * fraction + origin, pbody, pref, 0);
        break;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0069F6D0 XB1.2.1 ? PC1.2 0x0069F2A0 PC1.1 0x00688060 PC1.0 0x00688380 XB1.0 ?.
void MagicProjectile::KillAreaEffectGeometry()
{
    if (!Get3D())
        return;
    NiAVObject* pav = Get3D()->GetObjectByName("MagicAreaDisplay");
    if (pav && pav->GetParent())
        pav->GetParent()->DetachChild(pav);
}

// GLOBAL PC1.2.1 0x00B370E8 XB1.2.1 ? PC1.2 0x00B370E8 PC1.1 0x00AF616C PC1.0 0x00ADD2F4 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fProjectileKnockMultClutter;
// GLOBAL PC1.2.1 0x00B370F8 XB1.2.1 ? PC1.2 0x00B370F8 PC1.1 0x00AF60E8 PC1.0 0x00ADD270 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fProjectileKnockMultBiped;
// GLOBAL PC1.2.1 0x00B370F0 XB1.2.1 ? PC1.2 0x00B370F0 PC1.1 0x00AF65A8 PC1.0 0x00ADD730 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fProjectileKnockMultProp;
// GLOBAL PC1.2.1 0x00B37100 XB1.2.1 ? PC1.2 0x00B37100 PC1.1 0x00AF63F0 PC1.0 0x00ADD578 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fProjectileKnockMultTrap;
// GLOBAL PC1.2.1 0x00B37108 XB1.2.1 ? PC1.2 0x00B37108 PC1.1 0x00AF63E8 PC1.0 0x00ADD570 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fProjectileKnockMinMass;
// GLOBAL PC1.2.1 0x00B370E0 XB1.2.1 ? PC1.2 0x00B370E0 PC1.1 0x00AF631C PC1.0 0x00ADD4A4 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fProjectileCollisionImpulseScale;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0069F880 XB1.2.1 0x8245C0E0 PC1.2 0x0069F450 PC1.1 0x00687BA0 PC1.0 0x00687EC0 XB1.0 ?.
void MagicProjectile::ApplyCollisionForce(NiPoint3 aContactPoint, NiPoint3 aDirection, bhkRigidBody* apTargetBody)
{
    bhkRigidBody* apBody = (bhkRigidBody*)apTargetBody;
    if (!apBody || !apBody->GethkWorld())
        return;
    hkRigidBody* pBody = (hkRigidBody*)apBody->GethkObject();
    hkCollidable* pCollidable = pBody ? pBody->getCollidable() : 0;
    UInt32 uiLayer = pCollidable ? pCollidable->getCollisionFilterInfo() : 0;
    float fforce;
    CFilter colfilter(uiLayer);
    switch (colfilter.GetLayer())
    {
    case L_TRAP:
        fforce = fProjectileKnockMultTrap.GetFloatPtr()[0] * 1750.0f;
        break;
    case L_BIPED:
        fforce = fProjectileKnockMultBiped.GetFloatPtr()[0] * 1750.0f;
        break;
    case L_ANIMSTATIC:
    case L_PROPS:
        fforce = fProjectileKnockMultProp.uValue.f * 1750.0f;
        break;
    default:
        fforce = fProjectileKnockMultClutter.uValue.f * 1750.0f;
        break;
    }
    float fmass = apBody->GetMass();
    if (fmass < fProjectileKnockMinMass.uValue.f)
        fforce *= fmass / fProjectileKnockMinMass.uValue.f;
    fforce = fProjectileCollisionImpulseScale.uValue.f * fforce;
    hkRigidBody* pRigid = (hkRigidBody*)apBody->GethkObject();
    hkVector4 impulse;
    impulse(0) = NI2HK(aDirection.x);
    impulse(1) = NI2HK(aDirection.y);
    impulse(2) = NI2HK(aDirection.z);
    hkVector4 location;
    location(0) = NI2HK(aContactPoint.x);
    location(1) = NI2HK(aContactPoint.y);
    location(2) = NI2HK(aContactPoint.z);
    impulse.normalize3();
    impulse.mul4(fforce);
    pRigid->activate();
    pRigid->getRigidMotion()->applyPointImpulse(impulse, location);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiNode* Main::MagicProjectileNode()
{
    return pMagicProjectile;
}
