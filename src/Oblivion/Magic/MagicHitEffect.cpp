// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/MagicHitEffect.cpp).
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicHitEffect.h"
#include "Oblivion/Magic/MagicModelHitEffect.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESSaveLoadGame.h"
// GLOBAL PC1.2.1 0x00B3BD00 XB1.2.1 0x82AF34FC PC1.2 0x00B3BD00 PC1.1 0x00AFE438 PC1.0 0x00AE4C60 XB1.0 ?. Name src: inferred
extern ProcessLists g_processManager;

// Creates the model and shader hit effects of an active effect.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0069D9F0 XB1.2.1 0x82459468 PC1.2 0x0069D5D0 PC1.1 0x00686110 PC1.0 0x00686420 XB1.0 ?.
BSSimpleList<MagicHitEffect*>* MagicHitEffect::InstantiateHitEffects(ActiveEffect* apEffect)
{
    BSSimpleList<MagicHitEffect*>* plist = 0;
    if (!apEffect->IsFlagSet(ActiveEffect::NO_HITEFFECT_NIF) && !Main::GetSceneIsComplex())
    {
        MagicHitEffect* peffect = new MagicModelHitEffect(apEffect->GetTarget()->GetTargetStatsObject(), apEffect);
        if (peffect->Init())
        {
            g_processManager.AddTempEffect(peffect);
            plist = new BSSimpleList<MagicHitEffect*>(peffect);
        }
        else
            delete peffect;
    }
    if (!apEffect->IsFlagSet(ActiveEffect::NO_HITEFFECT_SHADER))
    {
        MagicHitEffect* peffect = new MagicShaderHitEffect(apEffect->GetTarget()->GetTargetStatsObject(), apEffect);
        if (peffect->Init())
        {
            g_processManager.AddTempEffect(peffect);
            if (plist)
            {
                plist->AddHead(peffect);
                return plist;
            }
            return new BSSimpleList<MagicHitEffect*>(peffect);
        }
        delete peffect;
    }
    return plist;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0069DD00 XB1.2.1 0x824591B8 PC1.2 0x0069D8E0 PC1.1 0x00686350 PC1.0 0x00686660 XB1.0 ?.
// FUNCTION PC1.2.1 0x0069D8C0 XB1.2.1 0x82459218 PC1.2 0x0069D4B0 PC1.1 0x00685F30 PC1.0 0x00686240 XB1.0 ?.
MagicHitEffect::MagicHitEffect(TESObjectREFR* apTarget, ActiveEffect* apEffect) : BSTempEffect(0, 0.0f)
{
    pTarget = (TESObjectREFR*)apTarget;
    if (apTarget)
        pCell = apTarget->GetParentCell();
    fAge = 0.0f;
    pEffect = apEffect;
    fLifetime = FLT_MAX;
    bFinished = 0;
}

// FUNCTION PC1.2.1 0x0069D880 XB1.2.1 0x82459140 PC1.2 0x0069D470 PC1.1 0x00685EF0 PC1.0 0x00686200 XB1.0 ?.
MagicHitEffect::MagicHitEffect()
{
    pTarget = 0;
    pEffect = 0;
    fAge = 0.0f;
    bFinished = 0;
    fLifetime = FLT_MAX;
}

// INIT PC1.2.1 0x009FEC80 XB1.2.1 0x82A0A9B8 PC1.2 0x009FE9A0 PC1.1 0x009D56D0 PC1.0 0x009C4E20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C0BC XB1.2.1 0x82AF3720 PC1.2 0x00B3C0BC PC1.1 0x00AFF648 PC1.0 0x00AE5D18 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(MagicHitEffect, BSTempEffect);

// FUNCTION PC1.2.1 0x0069DC50 XB1.2.1 0x82459298 PC1.2 0x0069D830 PC1.1 0x00686310 PC1.0 0x00686620 XB1.0 ?.
__declspec(nothrow) MagicHitEffect::~MagicHitEffect()
{
    pTarget = 0;
    if (pEffect)
        pEffect->RemoveHitEffect(this);
    pEffect = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0073DAA0 XB1.2.1 0x82632A98 PC1.2 0x00909940 PC1.1 0x00418600 PC1.0 F0x008A6780 XB1.0 ?.
TEMP_EFFECT_TYPE MagicHitEffect::GetType()
{
    return MAGIC_HIT_EFFECT_DEFAULT;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0069D9A0 XB1.2.1 0x824593C8 PC1.2 0x0069D580 PC1.1 0x00685FB0 PC1.0 0x006862C0 XB1.0 ?.
bool MagicHitEffect::Update(float afTimeDelta)
{
    fAge += afTimeDelta;
    TESObjectREFR* target = (TESObjectREFR*)pTarget;
    if (!target || !target->Get3D() || ((TESObjectREFR*)pTarget)->GetDelete())
        return false;
    if (fAge > fLifetime)
        bFinished = 1;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0069D950 XB1.2.1 0x824596D8 PC1.2 0x0069D540 PC1.1 0x00686000 PC1.0 0x00686310 XB1.0 ?.
void MagicHitEffect::ClearTarget()
{
    pTarget = 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0069DC90 XB1.2.1 0x824596E8 PC1.2 0x0069D870 PC1.1 0x00686290 PC1.0 0x006865A0 XB1.0 ?.
void MagicHitEffect::UpdateParentCell(NiAVObject* apRoot)
{
    if (!GetTarget())
        return;
    pCell = ((TESObjectREFR*)GetTarget())->GetParentCell();
    if (apRoot && GetCell() && this->pCell->Get3D())
    {
        if (!apRoot->GetParent() || pCell->Get3D() != apRoot->GetParent()->GetParent())
        {
            SInt32 quad = pCell->GetQuadForPoint(&apRoot->m_kWorld.m_Translate);
            NiNode* pparentnode = (NiNode*)pCell->QuadNodeChild(quad, TESObjectCELL::QNC_ACTIVE);
            pparentnode->AttachChild(apRoot, true);
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
void MagicHitEffect::FinishInitLoadGame(ActiveEffect* apEffect, TESObjectREFR* apTarget, void* apData)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void ActiveEffect::RemoveHitEffect(MagicHitEffect* apEffect)
{
    if (pHitEffects) pHitEffects->Remove(apEffect);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0069DB90 XB1.2.1 0x82459798 PC1.2 0x0069D770 PC1.1 0x00686010 PC1.0 0x00686320 XB1.0 ?.
UInt16 MagicHitEffect::GetSaveSize(ActiveEffect* apEffect, TESObjectREFR* apTarget)
{
    UInt16 size = 5;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x72)
        size = 9;
    return size;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0069DBB0 XB1.2.1 0x824597B8 PC1.2 0x0069D790 PC1.1 0x00686030 PC1.0 0x00686340 XB1.0 ?.
void MagicHitEffect::SaveGame(ActiveEffect* apEffect, TESObjectREFR* apTarget)
{
    float fAgeSave = NiTimeToFloat(fAge);
    pSaveLoadGame->SaveGameData(&fAgeSave, 4);
    pSaveLoadGame->SaveGameData(&bFinished, 1);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x72)
    {
        float fLifetimeSave = NiTimeToFloat(fLifetime);
        pSaveLoadGame->SaveGameData(&fLifetimeSave, 4);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0069DBF0 XB1.2.1 0x82459830 PC1.2 0x0069D7D0 PC1.1 0x00686080 PC1.0 0x00686390 XB1.0 ?.
void MagicHitEffect::LoadGame(ActiveEffect* apEffect, TESObjectREFR* apTarget)
{
    float fAgeLoad = 0.0f;
    pSaveLoadGame->LoadGameData(&fAgeLoad, 4);
    fAge = fAgeLoad;
    pSaveLoadGame->LoadGameData(&bFinished, 1);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x72)
    {
        float fLifetimeLoad = FLT_MAX;
        pSaveLoadGame->LoadGameData(&fLifetimeLoad, 4);
        fLifetime = fLifetimeLoad;
    }
    pEffect = apEffect;
    pTarget = apTarget;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0069D960 XB1.2.1 ? PC1.2 0x0069D550 PC1.1 0x006860F0 PC1.0 0x00686400 XB1.0 ?.
void MagicHitEffect::InitLoadGame(ActiveEffect* apEffect, TESObjectREFR* apTarget)
{
    if (apTarget)
        pCell = apTarget->GetParentCell();
}
