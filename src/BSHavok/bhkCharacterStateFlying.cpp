// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkCharacterStateFlying.cpp).
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCharacterStateFlying.h"
#ifdef VIBLIVION
#include "BSHavok/bhkWorld.h"
#include <math.h>
#endif
#include <hkdynamics/world/hkWorld.h>
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxy.h>
#include <hkutilities/charactercontrol/statemachine/util/hkCharacterMovementUtil.h>
#include "Types.h"

// FUNCTION PC1.2.1 0x008CFA50 XB1.2.1 ? PC1.2 0x007279A0 PC1.1 0x007A35A0 PC1.0 0x0071AB30 XB1.0 ?.

// Flying: moves the character toward the requested velocity and lifts it by the world vector while below the target height. The world is fetched around each read as by the
// retail locking macros.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008CF190 XB1.2.1 0x827E5048 PC1.2 0x00727460 PC1.1 0x007A30C0 PC1.0 0x007A3220 XB1.0 ?.
void bhkCharacterStateFlying::Update(bhkCharacterController& arInput)
{
    hkCharacterMovementUtil::hkMovementUtilInput muInput;
    hkVector4& rVelocity = arInput.OutVelocity;
#ifdef VIBLIVION
    const float fRefFlyStep = bhkWorld::QReferenceStep();
    const bool bHighFpsFlyStep = arInput.StepInfo.m_deltaTime > 0.0f && fRefFlyStep - arInput.StepInfo.m_deltaTime > 1e-3f;
    float fFlyGain = arInput.fAcrobatics;
    if (bHighFpsFlyStep && fFlyGain > 0.0f && fFlyGain < 1.0f)
        fFlyGain = 1.0f - powf(1.0f - fFlyGain, arInput.StepInfo.m_deltaTime / fRefFlyStep);
    muInput.m_gain = fFlyGain;
#else
    muInput.m_gain = arInput.fAcrobatics;
#endif
    bool bFlag = (arInput.iFlags >> 8) & 1;
    muInput.m_forward = arInput.ForwardVec;
    muInput.m_up = arInput.UpVec;
    muInput.m_currentVelocity = rVelocity;
    muInput.m_desiredVelocity(0) = arInput.Direction(1);
    muInput.m_desiredVelocity(1) = arInput.Direction(0);
    muInput.m_desiredVelocity(2) = arInput.Direction(2);
    muInput.m_desiredVelocity(3) = 0.0f;
#ifdef VIBLIVION
    muInput.m_maxVelocityDelta = bHighFpsFlyStep
        ? (20.0f * (arInput.StepInfo.m_deltaTime / fRefFlyStep))
        : 20.0f;
#else
    muInput.m_maxVelocityDelta = 20.0f;
#endif
    muInput.m_surfaceVelocity = arInput.m_surfaceVelocity;
    hkVector4 kSurfaceNormal = arInput.UpVec;
    if (bFlag)
        kSurfaceNormal = arInput.hkSupportNorm;
    muInput.m_surfaceNormal = kSurfaceNormal;
    hkCharacterMovementUtil::calculateMovement(muInput, rVelocity);

    float fheight = (float)(arInput.RotCenter(2) * 0.9f);
    hkCharacterProxy* pProxy = (hkCharacterProxy*)arInput.GethkObject();
    const hkVector4& rPosition = pProxy ? pProxy->getPosition() : hkVector4::getZero();
    if (rPosition(2) + fheight > arInput.fWaterHeight)
    {
        if (arInput.OutVelocity(2) > 0.0f)
            arInput.OutVelocity(2) = 0.0f;
        arInput.GethkWorld()->markForRead();
        hkVector4 gravity = arInput.GethkWorld()->getGravity();
        arInput.GethkWorld()->unmarkForRead();
        gravity.mul4(arInput.fGravity);
        gravity.mul4(arInput.StepInfo.m_deltaTime);
        rVelocity.add4(gravity);
    }
    if (arInput.eWantState != HK_CHARACTER_MAX_STATE_ID && arInput.eWantState == HK_CHARACTER_ON_GROUND)
    {
        arInput.UpdateState();
        arInput.GethkWorld()->markForRead();
        hkVector4 gravity = arInput.GethkWorld()->getGravity();
        arInput.GethkWorld()->unmarkForRead();
        gravity.mul4(arInput.fGravity);
#ifdef VIBLIVION
        gravity.mul4((float)(-(bHighFpsFlyStep ? fRefFlyStep : arInput.StepInfo.m_deltaTime) * 3.0f));
#else
        gravity.mul4((float)(-arInput.StepInfo.m_deltaTime * 3.0f));
#endif
        rVelocity.add4(gravity);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0073DAA0 XB1.2.1 ? PC1.2 F0x00909940 PC1.1 F0x00418600 PC1.0 F0x008A6780 XB1.0 ?.
hkCharacterStateType bhkCharacterStateFlying::getType() const
{
    return HK_CHARACTER_FLYING;
}
