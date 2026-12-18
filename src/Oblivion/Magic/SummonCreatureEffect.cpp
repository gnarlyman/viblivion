// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/SummonCreatureEffect.cpp).
#include "BSHavok/bhkShapePhantom.h"
#include "BSHavok/bhkSimpleShapePhantom.h"
#include "BSHavok/bhkSphereShape.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <math.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Magic/CommandEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Magic/SummonCreatureEffect.h"
#include "Oblivion/Pathfinding/AStarGrid.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include <stdlib.h>
#include "TESShared/BSSimpleList.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TempEffects/BSTempEffectParticle.h"
#include "TESShared/TES.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESLevCreature.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESSaveLoadGame.h"
#include "Oblivion/Magic/ChameleonEffect.h"
#include "Oblivion/Magic/InvisibilityEffect.h"
#include "TESShared/GlobalFunc.h"

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x006A51D0 XB1.2.1 0x82462BF0 PC1.2 0x006A4D80 PC1.1 0x0068D330 PC1.0 0x0068D590 XB1.0 ?.
SummonCreatureEffect::SummonCreatureEffect(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect)
    : AssociatedItemEffect(apCaster, apSpell, apEffect)
{
    pSummonedCreature = 0;
    bTargetSet = 0;
    fAppearTime = 0.0f;
    AppearLocation = NiPoint3::ZERO;
    AppearRotation = NiPoint3::ZERO;
    bPlacement = 0;
    bcached = false;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A52B0 XB1.2.1 0x82462D18 PC1.2 0x006A4E60 PC1.1 0x0068D3C0 PC1.0 0x0068D620 XB1.0 ?.
ActiveEffect* SummonCreatureEffect::Copy()
{
    SummonCreatureEffect* presult = new SummonCreatureEffect(pCaster, pSpell, pEffect);
    AssociatedItemEffect::CopyData(presult);
    presult->pSummonedCreature = pSummonedCreature;
    presult->bTargetSet = bTargetSet;
    presult->fAppearTime = fAppearTime;
    presult->AppearLocation = AppearLocation;
    presult->AppearRotation = AppearRotation;
    presult->bPlacement = bPlacement;
    if (bcached && !presult->bcached && GetSpell())
        GetSpell()->Preload(0);
    presult->bcached = this->bcached;
    return presult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A5390 XB1.2.1 0x82463058 PC1.2 0x006A4F40 PC1.1 0x0068D0E0 PC1.0 0x0068D340 XB1.0 ?.
void SummonCreatureEffect::Finish()
{
    Actor* pownerActor = GetTarget() ? pTarget->GetTargetAsActor() : 0;
    if (pSummonedCreature && pownerActor)
    {
        BaseProcess* process = this->pSummonedCreature->GetCurrentAIProcess();
        if (process && !process->GetProcessLevel())
        {
            if (!pSummonedCreature->IsDead(false))
            {
                pSummonedCreature->MagicTarget::Dispel(MagicSystem::SOUL_TRAP, (MagicCaster*)0);
                pSummonedCreature->Kill(0, 0.0f);
            }
            ((HighProcess*)pSummonedCreature->GetCurrentAIProcess())->FadeAndDelete(pSummonedCreature);
            CommandEffect::CleanupCommandedActor(pSummonedCreature, pownerActor, 1);
        }
        else
        {
            CommandEffect::CleanupCommandedActor(pSummonedCreature, pownerActor, 1);
            pSummonedCreature->SetDelete(true);
        }
        pSummonedCreature = 0;
    }
    if (bcached && pSpell)
    {
        ((MagicItem*)this->pSpell)->Unload(0);
        this->bcached = 0;
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A5E50 XB1.2.1 0x824632C8 PC1.2 0x006A5A00 PC1.1 0x0068DC40 PC1.0 0x0068DEA0 XB1.0 ?.
void SummonCreatureEffect::Update(float afSecondsElapsed)
{
    Actor* pownerActor;
    if (GetTarget() && (pownerActor = pTarget->GetTargetAsActor()) != 0)
    {
        if (!bPlacement || (pSummonedCreature && !pSummonedCreature->IsDead(0)))
        {
            if (fElapsedSeconds >= fAppearTime && !this->bPlacement)
            {
                DoSummon(pownerActor);
                if (pownerActor == pPlayer)
                    LimitPlayerSummonedCreatures();
                this->bPlacement = 1;
            }
            if (this->pSummonedCreature && !this->pSummonedCreature->IsDead(0))
                CommandEffect::UpdateCommandedActor(pSummonedCreature, pownerActor);
            return;
        }
    }
    Dispel(0);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A54F0 XB1.2.1 0x82462C90 PC1.2 0x006A50A0 PC1.1 0x0068D3A0 PC1.0 0x0068D600 XB1.0 ?.
// FUNCTION PC1.2.1 0x006A50C0 XB1.2.1 0x82464268 PC1.2 0x006A4C70 PC1.1 0x0068D1A0 PC1.0 0x0068D400 XB1.0 ?.
UInt16 SummonCreatureEffect::GetSaveSize(Actor* apActor)
{
    UInt16 size = AssociatedItemEffect::GetSaveSize(apActor) + 5;
    if (!pSummonedCreature)
        size += 0x1C;
    return size;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A5460 XB1.2.1 0x824642B8 PC1.2 0x006A5010 PC1.1 0x0068D1C0 PC1.0 0x0068D420 XB1.0 ?.
void SummonCreatureEffect::SaveGame(Actor* apActor)
{
    AssociatedItemEffect::SaveGame(apActor);
    UInt32 iformID = 0;
    if (pSummonedCreature)
        iformID = this->pSummonedCreature->GetFormID();
    pSaveLoadGame->SaveNumericID(&iformID, 4);
    pSaveLoadGame->SaveGameData(&bTargetSet, 1);
    if (!pSummonedCreature)
    {
        pSaveLoadGame->SaveGameData(&fAppearTime, 4);
        pSaveLoadGame->SaveGameData(&AppearLocation, 0xC);
        pSaveLoadGame->SaveGameData(&AppearRotation, 0xC);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A50F0 XB1.2.1 0x82464378 PC1.2 0x006A4CA0 PC1.1 0x0068D250 PC1.0 0x0068D4B0 XB1.0 ?.
void SummonCreatureEffect::LoadGame(Actor* apActor)
{
    AssociatedItemEffect::LoadGame(apActor);
    UInt32 iformID;
    bool bforcedToZero = pSaveLoadGame->LoadNumericID(&iformID, 4);
    pSummonedCreature = (Actor*)(uintptr_t)iformID;
    pSaveLoadGame->LoadGameData(&bTargetSet, 1);
    if (!iformID && !bforcedToZero)
    {
        pSaveLoadGame->LoadGameData(&fAppearTime, 4);
        pSaveLoadGame->LoadGameData(&AppearLocation, 0xC);
        pSaveLoadGame->LoadGameData(&AppearRotation, 0xC);
        bPlacement = bforcedToZero;
    }
    else
        this->bPlacement = 1;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A5180 XB1.2.1 0x824644C0 PC1.2 0x006A4D30 PC1.1 0x0068D2E0 PC1.0 0x0068D540 XB1.0 ?.
void SummonCreatureEffect::InitLoadGame(Actor* apActor)
{
    AssociatedItemEffect::InitLoadGame(apActor);
    UInt32 iformID = (UInt32)(uintptr_t)pSummonedCreature;
    if (iformID)
    {
        this->pSummonedCreature = dynamic_cast<Actor*>(TESForm::GetFormByNumericID(iformID));
        if (!pSummonedCreature)
            Dispel(1);
    }
}

// Shared by many effects.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00691A50 XB1.2.1 0x824616D0 PC1.2 F0x006929B0 PC1.1 F0x0068C050 PC1.0 F0x0067B230 XB1.0 ?.
bool SummonCreatureEffect::CheckDeletedCaster(MagicCaster* apCaster)
{
    bool bresult = ActiveEffect::CheckDeletedCaster(apCaster);
    if (bresult)
        Dispel(true);
    return bresult;
}


// Places the summoned creature in front of the caster and plays the summon effect.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A65B0 XB1.2.1 0x82462E28 PC1.2 0x006A6160 PC1.1 0x0068E3A0 PC1.0 0x0068E600 XB1.0 ?.
void SummonCreatureEffect::Start()
{
    if (!GetTarget())
        return;
    Actor* pownerActor = GetTarget()->GetTargetAsActor();
    if (!pownerActor)
        return;
    AppearRotation = pownerActor->GetData()->Angle;
    AppearLocation = pownerActor->GetLocationOnReference();
    NiPoint3 summonLocation;
    if (GetBestSummonLocation(pownerActor, pSummonedCreature, &summonLocation))
        this->AppearLocation = summonLocation;
    summonLocation = 64.0f * NiPoint3(-NiSin(-AppearRotation.z), NiCos(-AppearRotation.z), 0.0f);
    SInt32 quad = pownerActor->GetParentCell()->GetQuadForRef(pownerActor);
    NiNode* pparentnode = pownerActor->GetParentCell()->QuadNodeChild(quad, TESObjectCELL::QNC_ACTIVE);
    BSTempEffectParticle* peffect = new BSTempEffectParticle(pownerActor->GetParentCell(), 1.0f, pparentnode, pEffect->GetEffectSetting()->GetModel(),
        summonLocation, this->AppearLocation, 1.0f, 0);
    peffect->PlaySequence("SpecialIdle_SummonEffect");
    g_processManager.AddTempEffect((BSTempEffect*)peffect);
    fAppearTime = FindTimeForNoteKey((NiNode*)(NiObject*)peffect->GetParticleObject(), "SpecialIdle_SummonEffect", "Hit");
    if (!bcached && GetSpell())
    {
        GetSpell()->Preload(0);
        this->bcached = true;
    }
}

// FUNCTION PC1.2.1 0x006A5240 XB1.2.1 ? PC1.2 0x006A4DF0 PC1.1 0x0068D080 PC1.0 0x0068D2E0 XB1.0 ?.
SummonCreatureEffect::~SummonCreatureEffect()
{
    if (this->bcached && pSpell)
        this->pSpell->Unload(1);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A5510 XB1.2.1 0x824634E8 PC1.2 0x006A50C0 PC1.1 0x0068D4A0 PC1.0 0x0068D700 XB1.0 ?.
SInt32 SummonCreatureEffect::GeneratePointCloud(NiPoint3** returnArray, Actor* apOwnerActor, Actor* apSummonedActor)
{
    SInt32 ipointListSize = 0;
    TESPathGrid* pPathGrid = apOwnerActor->GetParentCell()->GetPathGrid();
    if (pPathGrid)
    {
        BSSimpleList<TESPathGridPoint*> possiblePathPoints;
        TESPathGridPoint* psummonedGridPoint = AStarGrid::GetLowestCostLoadedPoint(apOwnerActor->GetLocationOnReference(), apOwnerActor, true, 0);
        if (!psummonedGridPoint)
            return 0;
        {
            psummonedGridPoint->GetConnectedPoints(500.0f, &possiblePathPoints);
            possiblePathPoints.AddHead(psummonedGridPoint);
            ipointListSize = possiblePathPoints.ItemsInList() * 13 + 1;
            *returnArray = new NiPoint3[ipointListSize];
            (*returnArray)[0] = AppearLocation;
            SInt32 iIndex = 1;
            for (BSSimpleList<TESPathGridPoint*>* pcurrentItem = &possiblePathPoints; pcurrentItem; pcurrentItem = pcurrentItem->m_pkNext)
            {
                NiPoint3 loc = pcurrentItem->m_item->GetCoord();
                (*returnArray)[iIndex++] = loc;
                float ang = Random() * 1.5707964f / 32767.0f;
                SInt32 i;
                for (i = 0; i < 4; i++)
                {
                    NiPoint3 pt = NiPoint3(cos(ang), sin(ang), 0.0f) * 50.0;
                    (*returnArray)[iIndex++] = pt + loc;
                    ang = ang + 1.5707964f;
                }
                ang = Random() * 0.78539819f / 32767.0f;
                for (i = 0; i < 8; i++)
                {
                    NiPoint3 pt = NiPoint3(cos(ang), sin(ang), 0.0f) * 150.0;
                    (*returnArray)[iIndex++] = pt + loc;
                    ang = ang + 0.78539819f;
                }
            }
        }
    }
    else if (!apOwnerActor->GetParentCell()->GetInterior())
    {
        ipointListSize = 100;
        *returnArray = new NiPoint3[ipointListSize];
        NiPoint3 gridCenter = apOwnerActor->GetLocationOnReference();
        NiPoint3 rotationToActor = apOwnerActor->GetData()->Angle;
        NiMatrix3 casterBodyToWorld;
        casterBodyToWorld.MakeZRotation(rotationToActor.z);
        gridCenter += casterBodyToWorld * NiPoint3(0.0f, 250.0f, 0.0f);
        gridCenter -= NiPoint3(250.0f, 250.0f, 0.0f);
        SInt32 iIndex = 0;
        for (SInt32 i = 0; i < 10; i++)
        {
            for (SInt32 j = 0; j < 10; j++)
            {
                NiPoint3 pt = NiPoint3(i * 50.0f, j * 50.0f, 0.0f) + gridCenter;
                float height;
                if (tes->GetLandHeight(pt, height))
                    pt.z = height;
                (*returnArray)[iIndex++] = pt;
            }
        }
    }
    else
        return 0;
    return ipointListSize;
}

// How well a point lies in front of a reference, by distance and direction.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A5A10 XB1.2.1 0x82463990 PC1.2 0x006A55C0 PC1.1 0x0068D8C0 PC1.0 0x0068DB20 XB1.0 ?.
float SummonCreatureEffect::computeDesirability(Actor* summoner, const NiPoint3& aLocation)
{
    const float* pos = ((float*)&summoner->GetLocationOnReference());
    NiPoint3 locationToActor = aLocation - *(const NiPoint3*)pos;
    float fdist = locationToActor.Length();
    float fRange;
    if (fdist < 250.0f)
        fRange = fdist / 250.0f;
    else if (fdist < 500.0f)
        fRange = (500.0f - fdist) / 250.0f;
    else
        fRange = 0.0f;
    NiPoint3 rotationToActor = summoner->GetData()->Angle;
    NiMatrix3 worldToCasterBody = NiMatrix3::IDENTITY;
    worldToCasterBody.MakeZRotation(rotationToActor.z);
    worldToCasterBody.Inverse();
    NiPoint3 bodyPoint1 = locationToActor * worldToCasterBody;
    bodyPoint1.Unitize();
    float fSide = 1.0f - (float)fabs(bodyPoint1.x);
    fSide = fSide * fSide;
    float fFront = (float)((bodyPoint1.y + 1.0f) * 0.5f);
    return fSide * fRange * fFront;
}

// The reference the summon points are scored against.
// GLOBAL PC1.2.1 0x00B3C0E4 XB1.2.1 0x82AF16A0 PC1.2 0x00B3C0E4 PC1.1 0x00AFFBFC PC1.0 0x00AE61C4 XB1.0 ?. Name src: inferred
TESObjectREFR* g_pSummonSortOwner;
// Sort comparator: the better scored point comes first.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A5C00 XB1.2.1 0x82463250 PC1.2 0x006A57B0 PC1.1 0x0068DA60 PC1.0 0x0068DCC0 XB1.0 ?.
SInt32 SummonPosSort(const NiPoint3* p1, const NiPoint3* p2)
{
    const NiPoint3& rPos1 = *p1;
    const NiPoint3& rPos2 = *p2;
    {
        float fdesirability1 = SummonCreatureEffect::computeDesirability((Actor*)g_pSummonSortOwner, rPos1);
        float fdesirability2 = SummonCreatureEffect::computeDesirability((Actor*)g_pSummonSortOwner, rPos2);
        if (fdesirability1 == fdesirability2)
            return 0;
        if (fdesirability1 < fdesirability2)
            return 1;
        return -1;
    }
}

// GLOBAL PC1.2.1 0x00B38280 XB1.2.1 0x82A7324C PC1.2 0x00B38280 PC1.1 0x00AF7250 PC1.0 0x00ADE388 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iMaxPlayerSummonedCreatures;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A5B70 XB1.2.1 0x82464548 PC1.2 0x006A5720 PC1.1 0x0068D9E0 PC1.0 0x0068DC40 XB1.0 ?.
void SummonCreatureEffect::LimitPlayerSummonedCreatures()
{
    BSSimpleList<ActiveEffect*>* plist = pPlayer->GetActiveEffectList();
    NiTime kOldest = -FLT_MAX;
    ActiveEffect* pOldest = 0;
    SInt32 iCount = 0;
    while (plist)
    {
        if (plist->IsEmpty())
            break;
        ActiveEffect* pEffect = plist->m_item;
        if (pEffect->GetEffectItem()->GetEffectSetting()->IsAssociatedItemUsed() && pEffect->GetEffectItem()->GetEffectSetting()->IsFlagSet(EffectSetting::USE_ASSOCIATED_CREATURE))
        {
            iCount++;
            if (pEffect->GetElapsedTimePrecise() > kOldest)
            {
                kOldest = pEffect->GetElapsedTimePrecise();
                pOldest = pEffect;
            }
        }
        plist = plist->m_pkNext;
    }
    if (pOldest && iCount > iMaxPlayerSummonedCreatures.uValue.i)
        pOldest->Dispel(false);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A64D0 XB1.2.1 0x824633D8 PC1.2 0x006A6080 PC1.1 0x0068E2D0 PC1.0 0x0068E530 XB1.0 ?.
bool SummonCreatureEffect::GetBestSummonLocation(Actor* apOwnerActor, Actor* apSummonedActor, NiPoint3* returnLocation)
{
    NiPoint3* pPoints = 0;
    SInt32 iCount = GeneratePointCloud(&pPoints, apOwnerActor, apSummonedActor);
    if (iCount <= 0 || !pPoints)
        return false;
    g_pSummonSortOwner = (TESObjectREFR*)apOwnerActor;
    qsort(pPoints, iCount, sizeof(NiPoint3), (int (*)(const void*, const void*))SummonPosSort);
    SInt32 i = 0;
    for (; i < iCount; i++)
    {
        if (SummonCreatureEffect::CheckSummonLocation(apSummonedActor, pPoints[i]))
            break;
    }
    if (i < iCount)
    {
        *returnLocation = pPoints[i];
        delete pPoints;
        return true;
    }
    delete pPoints;
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A5C60 XB1.2.1 0x82463FE8 PC1.2 0x006A5810 PC1.1 0x0068DAC0 PC1.0 0x0068DD20 XB1.0 ?.
void SummonCreatureEffect::DoSummon(Actor* pOwner)
{
    if (!GetTarget())
        return;
    Actor* pownerActor = GetTarget()->GetTargetAsActor();
    if (!pownerActor)
        return;
    TESBoundObject* pitemObject;
    TESLevCreature* plevcrea = dynamic_cast<TESLevCreature*>(GetAssociatedItem());
    if (plevcrea)
    {
        TESContainer tempcont;
        static_cast<TESLeveledList*>(plevcrea)->CalculateCurrentFormList(pownerActor->GetLevel(), 1, &tempcont);
        pitemObject = dynamic_cast<TESBoundObject*>((TESObject*)tempcont.GetObjectbyIndex(0));
    }
    else
        pitemObject = dynamic_cast<TESBoundObject*>(this->GetAssociatedItem());
    if (!pitemObject)
    {
        Warning("%s effect has no associated creature.", pEffect->GetEffectSetting()->GetEffectName());
        return;
    }
    TESObjectREFR* pcreatureRef = pDataHandler->CreateReferenceAtLocation(pitemObject, AppearLocation, AppearRotation,
        pownerActor->GetParentCell(), pownerActor->GetWorldSpace(), 0);
    if (!pcreatureRef)
        return;
    if (pcreatureRef->IsActor())
    {
        pSummonedCreature = (Actor*)pcreatureRef;
        pcreatureRef->SetLocationOnReference(this->AppearLocation);
        this->pSummonedCreature->MoveHavok(0);
        pSummonedCreature->ChangeProcessLevel();
        CommandEffect::InitCommandedActor(pSummonedCreature, pownerActor);
        pSummonedCreature->GetCurrentAIProcess()->SetIsSummonedCreature(true);
    }
    else
    {
        Warning("%s summoned a non-actor.", pownerActor->GetFullName());
        pcreatureRef->TESObjectREFR::SetDelete(true);
    }
}

// Type location src: inferred.
struct SummonCreatureCinfo : public hkShapePhantomCinfo
{
    // Shares its code with hkEntityCinfo::~hkEntityCinfo.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~SummonCreatureCinfo();
};

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
SummonCreatureCinfo::~SummonCreatureCinfo()
{
}

// Tests whether the summoned creature fits at a point: sweeps a sphere of the summon's size in place there, makes
// sure the point is not deep underwater, and that the caster can see the point.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A5EF0 XB1.2.1 0x82463B48 PC1.2 0x006A5AA0 PC1.1 0x0068DCE0 PC1.0 0x0068DF40 XB1.0 ?.
bool SummonCreatureEffect::CheckSummonLocation(Actor* apSummoned, NiPoint3& location)
{
    Actor* pownerActor = pTarget ? pTarget->GetTargetAsActor() : 0;
    TESBoundObject* pitemObject = dynamic_cast<TESBoundObject*>(GetAssociatedItem());
    float greatestDimension = TESModel::GetModelBoundSize(pitemObject);
    if (greatestDimension < 64.0f)
        greatestDimension = 64.0f;
    bhkSphereShape* pshape = new bhkSphereShape(greatestDimension * 0.5f, true);
    hkSimpleShapePhantomCinfo csi;
    csi.m_collisionFilterInfo = 0x1B;
    csi.m_shape = pshape ? static_cast<hkShape*>(pshape->phkObject) : 0;
    bhkVector4* pRotation = &csi.m_transform.Rot.Col0;
    pRotation[0].fY = 0.0f; pRotation[0].fZ = 0.0f; pRotation[0].fW = 0.0f;
    pRotation[1].fX = 0.0f; pRotation[1].fZ = 0.0f; pRotation[1].fW = 0.0f;
    pRotation[2].fX = 0.0f; pRotation[2].fY = 0.0f; pRotation[2].fW = 0.0f;
    pRotation[0].fX = 1.0f;
    pRotation[1].fY = 1.0f;
    pRotation[2].fZ = 1.0f;
    csi.m_transform.Trans.set(0.0f, 0.0f, 0.0f, 0.0f);
    bhkSimpleShapePhantom spShapePhantom(&csi);
    if (pownerActor->GetParentCell())
    {
        TESObjectCELL* pCell = pownerActor->GetParentCell();
        spShapePhantom.Add((bhkWorld*)(pCell->GetInterior() ? (bhkWorld*)pCell->GetExtra()->GetBHKWorld()
            : TESObjectCELL::ExteriorWorld()));
    }
    hkAllCdPointCollector startCol;
    hkAllCdPointCollector col;
    hkLinearCastInput input;
    input.m_startPointTolerance = input.m_maxExtraPenetration = FLT_EPSILON;
    NiPoint3 from = location + NiPoint3(0.0f, 0.0f, greatestDimension * 0.5f + 10.0f);
    hkVector4 hkFrom;
    hkFrom(0) = from.x * 0.1428767293691635f;
    hkFrom(1) = from.y * 0.1428767293691635f;
    hkFrom(2) = from.z * 0.1428767293691635f;
    NiPoint3 to = location + NiPoint3(0.0f, 0.0f, greatestDimension * 0.5f + 10.0f);
    input.m_to(0) = to.x * 0.1428767293691635f;
    input.m_to(1) = to.y * 0.1428767293691635f;
    input.m_to(2) = to.z * 0.1428767293691635f;
    spShapePhantom.SetPositionAndLinearCast(hkFrom, input, col, &startCol);
    if (startCol.hasHit())
    {
        spShapePhantom.Remove();
        if (pshape)
            delete pshape;
        return false;
    }
    spShapePhantom.Remove();
    if (pshape)
        delete pshape;
    if (pownerActor->IsPointDeepUnderwater(location, pownerActor->GetParentCell(), 0.0f))
        return false;
    bhkPickData pd;
    pd.m_filterInfo = 0x1B;
    NiPoint3 kEye = pownerActor->GetLocationOnReference();
    NiPoint3 kTarget = location;
    kEye.z = kEye.z + 64.0f;
    kTarget.z = kTarget.z + 64.0f;
    pd.SetFrom(kEye);
    pd.SetTo(kTarget);
    tes->Pick(pd);
    if (pd.hasHit())
        return false;
    return true;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x006938F0 XB1.2.1 ? PC1.2 F0x00693180 PC1.1 F0x0068B0A0 PC1.0 F0x0067CD70 XB1.0 ?.
bool SummonCreatureEffect::CheckTarget(MagicTarget* apTarget)
{
    Actor* pActor = apTarget ? apTarget->GetTargetAsActor() : 0;
    return pActor != 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x006938F0 XB1.2.1 0x82464220 PC1.2 F0x00693180 PC1.1 0x0068B0A0 PC1.0 0x0067CD70 XB1.0 ?.
bool ChameleonEffect::CheckTarget(MagicTarget* apTarget)
{
    Actor* pActor = apTarget ? apTarget->GetTargetAsActor() : 0;
    return pActor != 0;
}
