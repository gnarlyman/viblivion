// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkForceController.cpp).
#include "BSHavok/bhkBlendCollisionObject.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkForceController.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkWorldObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include <hkdynamics/entity/hkRigidBody.h>
#include "BSHavok/bhkBlendController.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkcollide/util/hkAabbUtil.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkinternal/collide/broadphase/hkBroadPhase.h>
#include <hkmath/hkMath.h>
#include <hkmath/linear/hkVector4.h>
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxy.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <intrin.h>
#include <math.h>
#include <mbstring.h>
#include <new>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/LowProcess.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Magic/DetectLifeEffect.h"
#include "Oblivion/Magic/MagicLight.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdexcept>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <string.h>
#include "TESShared/CombatFormulas.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatExtraData.h"
#include "TESShared/GamePlayFormulas.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include <time.h>
#include <vector>
#include <windows.h>
#include <xmmintrin.h>

// INIT PC1.2.1 0x00A12640 XB1.2.1 ? PC1.2 0x00A007C0 PC1.1 0x009DF040 PC1.0 0x009CDA10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA8000 XB1.2.1 0x82AEC4E0 PC1.2 0x00B9CA00 PC1.1 0x00B639D8 PC1.0 0x00B49D60 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkForceController, NiTimeController);

// FUNCTION PC1.2.1 0x008B8320 XB1.2.1 ? PC1.2 0x00710700 PC1.1 F0x0076C070 PC1.0 0x0076C370 XB1.0 ?.

// Out-of-line hkRigidBody::applyForce(deltaTime, force) copy in the game code.
// Type location src: inferred.
class bhkForceTargetBody : public hkRigidBody
{
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x005377B0 XB1.2.1 0x8228D5B8 PC1.2 0x005376D0 PC1.1 - PC1.0 - XB1.0 ?.
    void ApplyForce(float afDeltaTime, const hkVector4& arForce);
};

// Name src: inferred.
// FUNCTION PC1.2.1 0x005377B0 XB1.2.1 0x8228D5B8 PC1.2 0x005376D0 PC1.1 - PC1.0 - XB1.0 ?.
void bhkForceTargetBody::ApplyForce(float afDeltaTime, const hkVector4& arForce)
{
    applyForce(afDeltaTime, arForce);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008B8770 XB1.2.1 0x827C8068 PC1.2 0x00710B20 PC1.1 0x0076C470 PC1.0 0x0076C770 XB1.0 ?.
void bhkForceController::Update(NiTime afTime)
{
    fDeltaTime = 0.016f;
    bool bActive = (m_uFlags >> 3) & 1;
    if (!bActive || !GetTarget())
        return;
    if (m_fLastTime != -NI_INFINITY)
    {
        float fscaledTime = afTime - m_fLastTime;
        fDeltaTime = fscaledTime;
        if (fscaledTime < 0.0f)
            fDeltaTime = 0.016f;
    }
    float fScaled = ComputeScaledTime(afTime);
    ApplyForce();
    if (fScaled == m_fHiKeyTime)
        SetActive(false);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B8380 XB1.2.1 0x827C7C90 PC1.2 0x00710730 PC1.1 0x0076C0B0 PC1.0 0x0076C3B0 XB1.0 ?.
void bhkForceController::ApplyForce()
{
    NiAVObject* pav = (NiAVObject*)m_pTarget;
    if (!pav)
        return;
    bhkBlendCollisionObject* pcol = bhkBlendCollisionObject::GetbhkBlendCollisionObject(pav);
    if (!pcol || !(pcol->QHeirGain() < 1.0f))
        return;
    bhkWorldObject* phk = pcol->GetWorldObject();
    if (!phk)
        return;
    bhkForceTargetBody* pbody = (bhkForceTargetBody*)phk->GethkObject();
    if (!pbody)
        return;
    hkVector4 scaleForce;
    scaleForce.setMul4(100.0f, Force);
    pbody->ApplyForce(fDeltaTime, scaleForce);
}

// GLOBAL PC1.2.1 0x00B2F0F8 XB1.2.1 ? PC1.2 0x00B24F08 PC1.1 0x00AE6944 PC1.0 0x00AD1334 XB1.0 ?. Name src: OR PDB
float fForceRed = 1.0f;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B8590 XB1.2.1 0x827C7ED8 PC1.2 0x00710940 PC1.1 0x0076C2A0 PC1.0 0x0076C5A0 XB1.0 ?.
void bhkForceController::TestForce2(NiAVObject* apObject, hkVector4& arForce, float afEndTime)
{
    bhkForceController* pcon = (bhkForceController*)apObject->GetController(&ms_RTTI);
    if (!pcon)
    {
        pcon = new bhkForceController;
        pcon->SetTarget(apObject);
    }
    bhkCollisionObject* pcol = bhkCollisionObject::GetbhkCollisionObject(apObject);
    hkVector4 force = arForce;
    if (pcol)
    {
        bhkRigidBody* prb = (bhkRigidBody*)(bhkWorldObject*)pcol->GetWorldObject();
        if (prb)
        {
            float fmass = prb->GetDynamicMass();
            fmass = fForceRed * fmass;
            force.mul4(fmass);
            hkVector4 adj2 = arForce;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            adj2.mul4((float)((**prb)->getRigidMotion()->m_linearDamping * 0.75f));
#else
            adj2.mul4((float)((**prb)->getRigidMotion()->m_linearDamping * 0.75));
#endif
            force.add4(adj2);
        }
    }
    pcon->m_fLoKeyTime = 0.0f;
    pcon->m_fHiKeyTime = afEndTime;
    pcon->m_uFlags = (pcon->m_uFlags & 0xFFF5) | 5;
    pcon->m_fPhase = 0.0f;
    pcon->Force.getQuad() = force.getQuad();
    pcon->m_fFrequency = 1.0f;
    pcon->Start(-NI_INFINITY);
}

// FUNCTION PC1.2.1 0x006C3560 XB1.2.1 ? PC1.2 0x009239E0 PC1.1 0x0076C0A0 PC1.0 0x0076C3A0 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008B8350 XB1.2.1 ? PC1.2 F0x0097C950 PC1.1 F0x00729940 PC1.0 F0x007796E0 XB1.0 ?.
bool bhkForceController::TargetIsRequiredType() const
{
    NiObjectNET* target = m_pTarget;
    if (!target)
        return false;
    const NiRTTI* rtti = target->GetRTTI();
    while (rtti)
    {
        if (rtti == &NiAVObject::ms_RTTI)
            return true;
        rtti = rtti->GetBaseRTTI();
    }
    return false;
}

// Vtable slot 29 after TargetIsRequiredType; returns false.
// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
bool bhkForceController::CanBeExtracted() const
{
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008B8410 XB1.2.1 0x827C7D38 PC1.2 0x007107C0 PC1.1 0x0076C140 PC1.0 0x0076C440 XB1.0 ?.
void bhkForceController::TestForce(NiAVObject* apObject, hkVector4& arForce, NiAVObject* apSpot)
{
    NiAVObject* target = apSpot;
    if (!target)
        target = static_cast<NiAVObject*>(apObject);
    bhkForceController* pcon = (bhkForceController*)target->GetController(&bhkForceController::ms_RTTI);
    if (!pcon)
    {
        pcon = new bhkForceController;
        pcon->SetTarget(target);
    }
    const hkVector4& force = arForce;
    bhkCollisionObject* pcol = bhkCollisionObject::GetbhkCollisionObject(target);
    hkVector4 kResult = force;
    if (pcol)
    {
        bhkWorldObject* body = pcol->spWorldObject;
        if (body)
        {
            bhkRigidBody* prb = (bhkRigidBody*)body;
            float fmass = prb->GetDynamicMass();
            fmass = fForceRed * fmass;
            kResult.mul4(fmass);
            float scale = (float)((**prb)->getRigidMotion()->m_linearDamping * 0.75f);
            hkVector4 adj2 = kResult;
            adj2.mul4(scale);
            kResult.add4(adj2);
        }
    }
    pcon->Force.getQuad() = kResult.getQuad();
    pcon->SetBeginKeyTime(0.0f);
    pcon->SetEndKeyTime(0.2f);
    pcon->SetAnimType(NiTimeController::APP_INIT);
    pcon->SetCycleType(NiTimeController::CLAMP);
    pcon->SetActive(false);
    pcon->SetPhase(0.0f);
    pcon->SetFrequency(1.0f);
    pcon->Start(-NI_INFINITY);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B8700 XB1.2.1 0x827C7BE8 PC1.2 0x00710AB0 PC1.1 0x0076C400 PC1.0 0x0076C700 XB1.0 ?.
void bhkForceController::RemoveForce(NiAVObject* apObject)
{
    if (!apObject)
        return;
    NiTimeController* pcon = apObject->GetController(&bhkForceController::ms_RTTI);
    if (pcon)
        apObject->RemoveController(pcon);
    NiNode* pnode = apObject->IsNode();
    if (!pnode)
        return;
    for (UInt32 I = 0; I < pnode->GetArrayCount(); I++)
        bhkForceController::RemoveForce(pnode->GetAt(I));
}
