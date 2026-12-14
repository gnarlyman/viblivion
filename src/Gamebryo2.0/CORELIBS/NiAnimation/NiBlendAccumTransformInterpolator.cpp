// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBlendAccumTransformInterpolator.cpp).
#include <assert.h>
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendAccumTransformInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include <limits.h>

#ifdef VIBLIVION
thread_local bool NiBlendAccumTransformInterpolator::ms_bContinuousMotion = false;
#endif

// INIT PC1.2.1 0x00A02D00 XB1.2.1 ? PC1.2 0x00A0F600 PC1.1 0x009DCAB0 PC1.0 0x009CB460 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3CD1C XB1.2.1 0x82A864E4 PC1.2 0x00BA7924 PC1.1 0x00B62784 PC1.0 0x00B48B1C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiBlendAccumTransformInterpolator, NiBlendInterpolator);

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static NiQuaternion MultiplyAccumQuaternions(
    const NiQuaternion& a, const NiQuaternion& b)
{
    return NiQuaternion(
        a.m_fW * b.m_fW - a.m_fX * b.m_fX - a.m_fY * b.m_fY - a.m_fZ * b.m_fZ,
        a.m_fW * b.m_fX + a.m_fX * b.m_fW + a.m_fY * b.m_fZ - a.m_fZ * b.m_fY,
        a.m_fW * b.m_fY - a.m_fX * b.m_fZ + a.m_fY * b.m_fW + a.m_fZ * b.m_fX,
        a.m_fW * b.m_fZ + a.m_fX * b.m_fY - a.m_fY * b.m_fX + a.m_fZ * b.m_fW);
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline void SetAccumReferenceFrame(
    const NiQuatTransform& accumulated, const NiQuatTransform& initial,
    NiMatrix3& reference)
{
    NiQuaternion accumRotation = NiQuaternion::IDENTITY;
    if (accumulated.IsRotateValid())
        accumRotation = accumulated.GetRotate();
    NiQuaternion inverseInitial = NiQuaternion::IDENTITY;
    if (initial.IsRotateValid())
        inverseInitial = NiQuaternion::UnitInverse(initial.GetRotate());
    (accumRotation * inverseInitial).ToRotation(reference);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiBlendAccumTransformInterpolator::AccumArrayItem::LoadBinary(
    NiStream& stream)
{
    m_kLastValue.LoadBinary(stream);
    m_kDeltaValue.LoadBinary(stream);
    m_kRefFrame.LoadBinary(stream);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiBlendAccumTransformInterpolator::AccumArrayItem::SaveBinary(
    NiStream& stream)
{
    m_kLastValue.SaveBinary(stream);
    m_kDeltaValue.SaveBinary(stream);
    m_kRefFrame.SaveBinary(stream);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CF490 XB1.2.1 0x82675408 PC1.2 0x0096A1D0 PC1.1 0x00728780 PC1.0 0x007289D0 XB1.0 ?.
void NiBlendAccumTransformInterpolator::CopyMembers(NiBlendAccumTransformInterpolator* pkDest, NiCloningProcess& kCloning)
{
    NiBlendInterpolator::CopyMembers(pkDest, kCloning);

    pkDest->m_pkAccumArray = new AccumArrayItem[m_ucArraySize];
    unsigned char uc;
    for (uc = 0; uc < m_ucArraySize; uc++)
    {
        pkDest->m_pkAccumArray[uc] = m_pkAccumArray[uc];
    }

    pkDest->m_kAccumulatedTransformValue = m_kAccumulatedTransformValue;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006CE540 XB1.2.1 0x82673C40 PC1.2 0x00969290 PC1.1 0x00727880 PC1.0 0x00727AD0 XB1.0 ?.
unsigned char NiBlendAccumTransformInterpolator::AddInterpInfo(NiInterpolator* pkInterpolator, float fWeight, char cPriority, float fEaseSpinner)
{
    UInt8 ucSingleIdx = m_ucSingleIdx;
    UInt8 ucIndex = NiBlendInterpolator::AddInterpInfo(
        pkInterpolator, fWeight, cPriority, fEaseSpinner);
    if (ucIndex == INVALID_INDEX)
        return ucIndex;

    m_pkAccumArray[ucIndex].ClearValues();
    if (m_ucInterpCount == 1)
    {
            // Set m_bReset to true here to unapply the start transform on the
            // first update.
        m_bReset = true;
    }
    else if (m_ucInterpCount == 2)
    {
        if (!m_kAccumulatedTransformValue.IsTransformInvalid())
        {
            NiQuatTransform& last = m_pkAccumArray[ucSingleIdx].m_kLastValue;
            if (!last.IsTransformInvalid())
                m_kAccumulatedTransformValue =
                    m_kAccumulatedTransformValue.HierApply(last);
        }
        m_pkAccumArray[ucSingleIdx].ClearValues();
    }
    return ucIndex;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006CE7A0 XB1.2.1 0x82674278 PC1.2 0x009694E0 PC1.1 0x00727AB0 PC1.0 0x00727D00 XB1.0 ?.
NiPointer<NiInterpolator> NiBlendAccumTransformInterpolator::RemoveInterpInfo(unsigned char ucIndex)
{
    if (m_ucInterpCount == 1)
    {
        UInt8 singleIdx = m_ucSingleIdx;
        if (ucIndex == singleIdx &&
            !m_kAccumulatedTransformValue.IsTransformInvalid())
        {
            NiQuatTransform& last = m_pkAccumArray[singleIdx].m_kLastValue;
            if (!last.IsTransformInvalid())
                m_kAccumulatedTransformValue =
                    m_kAccumulatedTransformValue.HierApply(last);
        }
    }

    NiPointer<NiInterpolator> spInterpolator = NiBlendInterpolator::RemoveInterpInfo(
        ucIndex);

    if (m_ucInterpCount == 1 && spInterpolator != NULL)
    {
#ifdef VIBLIVION
        // A surviving clip already contributed to the blended root. Anchor
        // its single-clip transform at the last sampled pose. Resetting it
        // on the next sample would discard a whole interval of travel.
        AccumArrayItem& remaining = m_pkAccumArray[m_ucSingleIdx];
        if (ms_bContinuousMotion && !m_bReset && !remaining.m_kLastValue.IsTransformInvalid()
            && !m_kAccumulatedTransformValue.IsTransformInvalid())
        {
            NiQuatTransform inverse;
            remaining.m_kLastValue.HierInvert(inverse);
            m_kAccumulatedTransformValue = m_kAccumulatedTransformValue.HierApply(inverse);
            // Single-clip evaluation uses this field for a full loop.
            remaining.m_kDeltaValue.MakeInvalid();
            return spInterpolator;
        }
#endif
        // Set m_bReset to true here to unapply the start transform on the
        // first update.
        m_bReset = true;

        // Clear the accum array values for the single interpolator.
        m_pkAccumArray[m_ucSingleIdx].ClearValues();
    }

    return spInterpolator;
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006CE600 XB1.2.1 0x82673E08 PC1.2 0x00969350 PC1.1 0x00727940 PC1.0 0x00727B90 XB1.0 ?.
bool NiBlendAccumTransformInterpolator::GetValue(NiQuatTransform& kValue) const
{
    const NiQuatTransform& accumulated = m_kAccumulatedTransformValue;
    if (!accumulated.IsScaleValid() && !accumulated.IsRotateValid() &&
        !accumulated.IsTranslateValid())
        return false;
    if (m_ucInterpCount == 1)
    {
        // The global transform is applied to the last interpolator transform
        // and is returned here.
        kValue = m_kAccumulatedTransformValue.HierApply(
            m_pkAccumArray[m_ucSingleIdx].m_kLastValue);
    }
    else
    {
        kValue = m_kAccumulatedTransformValue;
    }

    return true;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CE520 XB1.2.1 0x82673A90 PC1.2 0x00969270 PC1.1 0x00727860 PC1.0 0x00727AB0 XB1.0 ?.
__declspec(nothrow)
NiBlendAccumTransformInterpolator::~NiBlendAccumTransformInterpolator()
{
    delete[] m_pkAccumArray;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CF630 XB1.2.1 0x826743E0 PC1.2 0x0096A370 PC1.1 0x007288A0 PC1.0 0x00728AF0 XB1.0 ?.
bool NiBlendAccumTransformInterpolator::StoreSingleValue(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue)
{
    assert(m_ucSingleIdx != INVALID_INDEX);
    if (!GetSingleUpdateTime(fTime))
        return false;

    CalculateSingleValue(fTime, pkInterpTarget);

    // If the global transform has not yet been set, initialize it to the
    // inverse of the last value for the interpolator. This is done to
    // prevent the interpolator from "popping" forward when a sequence is
    // activated.
    if (m_bReset || m_kAccumulatedTransformValue.IsTransformInvalid())
    {
        NiQuatTransform kLastInv;
        m_pkAccumArray[m_ucSingleIdx].m_kLastValue.HierInvert(kLastInv);
        if (m_kAccumulatedTransformValue.IsTransformInvalid())
        {
            m_kAccumulatedTransformValue = kLastInv;
        }
        else
        {
            m_kAccumulatedTransformValue = m_kAccumulatedTransformValue
                .HierApply(kLastInv);
        }
        m_bReset = false;
    }
    
    if (m_kAccumulatedTransformValue.IsTransformInvalid())
    {
        return false;
    }

    // The global transform is applied to the last interpolator transform
    // and is returned here.
    kValue = m_kAccumulatedTransformValue.HierApply(
        m_pkAccumArray[m_ucSingleIdx].m_kLastValue);
    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (-NIVERIFY; -NIVERIFY; -NIVERIFY).
// FUNCTION PC1.2.1 0x006CEE20 XB1.2.1 0x82673EC8 PC1.2 0x00969B60 PC1.1 0x00728140 PC1.0 0x00728390 XB1.0 ?.
void NiBlendAccumTransformInterpolator::CalculateSingleValue(float fTime, NiObjectNET* pkInterpTarget)
{
    // For single interpolators, a running accumulated transform is not kept
    // each frame because of floating point precision errors. Instead, a
    // global transform is stored in m_kAccumulatedTransformValue that is
    // applied each frame to the last computed interpolator transform stored
    // in kAccumItem.m_kLastValue. This global transform is updated whenever
    // the interpolator loops with the loop transform stored in
    // kAccumItem.m_kDeltaValue. GetValue applies m_kLastValue to
    // m_kAccumulatedTransformValue to obtain the final accumulated position.

    NiInterpolator* pkInterpolator = m_pkInterpArray[m_ucSingleIdx]
        .m_spInterpolator;
    AccumArrayItem& kAccumItem = m_pkAccumArray[m_ucSingleIdx];

    if (kAccumItem.m_fLastTime != fTime)
    {
        if (fTime < kAccumItem.m_fLastTime)
        {
            // Compute the interpolator loop transform, if necessary.
            if (kAccumItem.m_kDeltaValue.IsTransformInvalid())
            {
                // Get the interpolator time range.
                float fBeginTime, fEndTime;
                pkInterpolator->GetActiveTimeRange(fBeginTime, fEndTime);

                // Get the begin time transformation.
                NiQuatTransform kBeginTransform;
                (pkInterpolator->Update(fBeginTime,
                    pkInterpTarget, kBeginTransform));

                // Get the end time transformation.
                NiQuatTransform kEndTransform;
                (pkInterpolator->Update(fEndTime, pkInterpTarget,
                    kEndTransform));

                // Get the delta from the begin time to the end time.
                NiQuatTransform kInvBegin;
                kBeginTransform.HierInvert(kInvBegin);
                kAccumItem.m_kDeltaValue = kEndTransform.HierApply(kInvBegin);
            }

            // Apply the interpolator loop transform to the global transform.
            if(!m_kAccumulatedTransformValue.IsTransformInvalid())
            {
                m_kAccumulatedTransformValue = m_kAccumulatedTransformValue
                    .HierApply(kAccumItem.m_kDeltaValue);
            }
        }

        // Store the transform for the current time.
        (pkInterpolator->Update(fTime, pkInterpTarget, 
            kAccumItem.m_kLastValue));
    }

    kAccumItem.m_fLastTime = fTime;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006CE840 XB1.2.1 0x826745C0 PC1.2 0x00969580 PC1.1 0x00727BC0 PC1.0 0x00727E10 XB1.0 ?.
bool NiBlendAccumTransformInterpolator::BlendValues(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue)
{
    float fTotalTransWeight = 1.0f;
    float fTotalScaleWeight = 1.0f;

    NiPoint3 kFinalTranslate = NiPoint3::ZERO;
    NiQuaternion kFinalRotate = NiQuaternion(0.0f, 0.0f, 0.0f, 0.0f);
    float fFinalScale = 0.0f;

    bool bTransChanged = false;
    bool bRotChanged = false;
    bool bScaleChanged = false;

    NiQuatTransform& kAccumulated = m_kAccumulatedTransformValue;
    bool bAccumTransformInvalid =
        !kAccumulated.IsScaleValid() &&
        !kAccumulated.IsRotateValid() &&
        !kAccumulated.IsTranslateValid();
    if (bAccumTransformInvalid)
    {
        m_kAccumulatedTransformValue.SetTranslate(NiPoint3::ZERO);
        m_kAccumulatedTransformValue.SetRotate(NiQuaternion::IDENTITY);
        m_kAccumulatedTransformValue.SetScale(1.0f);
    }

    bool bFirstRotation = true;
    for (unsigned char uc = 0; uc < m_ucArraySize; uc++)
    {
        InterpArrayItem& kItem = m_pkInterpArray[uc];
        AccumArrayItem& kAccumItem = m_pkAccumArray[uc];
        if (kItem.m_spInterpolator && kItem.m_fNormalizedWeight > 0.0f)
        {
            NiQuatTransform kTransform;
            if (bAccumTransformInvalid)
            {
                kTransform = kAccumItem.m_kLastValue;
            }
            else
            {
                kTransform = kAccumItem.m_kDeltaValue;
            }

            // Add in the current interpolator's weighted
            // translation to the accumulated translation thus far.
            if (kTransform.IsTranslateValid())
            {
                kFinalTranslate += kTransform.GetTranslate() *
                    kItem.m_fNormalizedWeight;
                bTransChanged = true;
            }
            else
            {
                // This translate is invalid, so we need to
                // remove it's overall weight from the result
                // at the end
                fTotalTransWeight -= kItem.m_fNormalizedWeight;
            }

            // Add in the current interpolator's weighted
            // rotation to the accumulated rotation thus far.
            // Since quaternion SLERP is not commutative, we can
            // get away with accumulating weighted sums of the quaternions
            // as long as we re-normalize at the end.
            if (kTransform.IsRotateValid())
            {
                NiQuaternion kRotValue = kTransform.GetRotate();

                // Dot only represents the angle between quats when they
                // are unitized. However, we don't care about the 
                // specific angle. We only care about the sign of the angle
                // between the two quats. This is preserved when
                // quaternions are non-unit.
                if (!bFirstRotation)
                {
                    float fCos = NiQuaternion::Dot(kFinalRotate, kRotValue);

                    // If the angle is negative, we need to invert the
                    // quat to get the best path.
                    if (fCos < 0.0f)
                    {
                        kRotValue = -kRotValue;
                    }
                }
                else
                {
                    bFirstRotation = false;
                }

                // Multiply in the weights to the quaternions.
                // Note that this makes them non-rotations.
                kRotValue = kRotValue * kItem.m_fNormalizedWeight;

                // Accumulate the total weighted values into the 
                // rotation
                kFinalRotate.SetValues(
                    kRotValue.GetW() + kFinalRotate.GetW(), 
                    kRotValue.GetX() + kFinalRotate.GetX(), 
                    kRotValue.GetY() + kFinalRotate.GetY(),
                    kRotValue.GetZ() + kFinalRotate.GetZ());

                // Need to re-normalize quaternion.
                bRotChanged = true;
            }
            // we don't need to remove the weight of invalid rotations
            // since we are re-normalizing at the end. It's just extra work.

            // Add in the current interpolator's weighted
            // scale to the accumulated scale thus far.
            if (kTransform.IsScaleValid())
            {
                fFinalScale += kTransform.GetScale() *
                    kItem.m_fNormalizedWeight;
                bScaleChanged = true;
            }
            else 
            {
                // This scale is invalid, so we need to
                // remove it's overall weight from the result
                // at the end
                fTotalScaleWeight -= kItem.m_fNormalizedWeight;
            }
        }
    }

    // If any of the channels were animated, the final
    // transform needs to be updated
    if (bTransChanged || bRotChanged || bScaleChanged)
    {
        // Since channels may or may not actually have been
        // active during the blend, we can remove the weights for
        // channels that weren't active.
        float fTotalTransWeightInv = 1.0f / fTotalTransWeight;
        float fTotalScaleWeightInv = 1.0f / fTotalScaleWeight;

        NiQuatTransform kFinalTransform;
        if (bTransChanged)
        {
            // Remove the effect of invalid translations from the
            // weighted sum
            kFinalTranslate *= fTotalTransWeightInv;
            kFinalTransform.SetTranslate(kFinalTranslate);
        }
        if (bRotChanged)
        {
            // Since we summed quaternions earlier, we have
            // non-unit quaternions, which are not rotations.
            // To make the accumulated quaternion a rotation, we 
            // need to normalize.
            kFinalRotate.Normalize();
            kFinalTransform.SetRotate(kFinalRotate);
        }
        if (bScaleChanged)
        {
            // Remove the effect of invalid scales from the
            // weighted sum
            fFinalScale *= fTotalScaleWeightInv;
            kFinalTransform.SetScale(fFinalScale);
        }

        kAccumulated = kAccumulated * kFinalTransform;
        if (!kAccumulated.IsScaleValid() &&
            !kAccumulated.IsRotateValid() &&
            !kAccumulated.IsTranslateValid())
        {
            return false;
        }

        kValue = m_kAccumulatedTransformValue;
    
        return true;
    }

    return false;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CF780 XB1.2.1 0x826755D0 PC1.2 0x0096A4C0 PC1.1 0x007289D0 PC1.0 0x00728C20 XB1.0 ?.
bool NiBlendAccumTransformInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue)
{
    // Do not use the TimeHasChanged check here, because blend interpolators
    // should always update their interpolators.

    bool bReturnValue = false;
    if (m_ucInterpCount == 1)
    {
        bReturnValue = StoreSingleValue(fTime, pkInterpTarget, kValue);
    }
    else if (m_ucInterpCount > 0)
    {
        ComputeNormalizedWeights();
        for (unsigned char uc = 0; uc < m_ucArraySize; uc++)
        {
            float fUpdateTime = fTime;
            if (!GetUpdateTimeForItem(fUpdateTime,  m_pkInterpArray[uc]))
            {
#ifdef VIBLIVION
                // At activation the new clip's weight is zero. Record its
                // starting transform now so its first weighted evaluation
                // has an elapsed displacement. BlendValues still excludes it.
                const InterpArrayItem& item = m_pkInterpArray[uc];
                if (ms_bContinuousMotion && GetManagerControlled() && item.m_spInterpolator
                    && item.m_fUpdateTime != INVALID_TIME && m_pkAccumArray[uc].m_kLastValue.IsTransformInvalid())
                    CalculateValue(uc, item.m_fUpdateTime, pkInterpTarget);
#endif
                continue;
            }

            CalculateValue(uc, fUpdateTime, pkInterpTarget);
        }

        bReturnValue = BlendValues(fTime, pkInterpTarget, kValue);
    }
    
    m_fLastTime = fTime;
    return bReturnValue;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CED50 XB1.2.1 0x82674B30 PC1.2 0x00969A90 PC1.1 0x00728090 PC1.0 0x007282E0 XB1.0 ?.
bool NiBlendAccumTransformInterpolator::ReallocateArrays()
{
    unsigned char ucOldArraySize = m_ucArraySize;

    bool bReturn = NiBlendInterpolator::ReallocateArrays();

    if (bReturn)
    {
        AccumArrayItem* pkNewAccumArray = new AccumArrayItem[m_ucArraySize];

        // Copy existing data.
        unsigned char uc;
        for (uc = 0; uc < ucOldArraySize; uc++)
        {
            pkNewAccumArray[uc] = m_pkAccumArray[uc];
        }

        delete[] m_pkAccumArray;
        m_pkAccumArray = pkNewAccumArray;
    }

    return bReturn;
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006CEF80 XB1.2.1 0x82674C08 PC1.2 0x00969CC0 PC1.1 0x007282A0 PC1.0 0x007284F0 XB1.0 ?.
void NiBlendAccumTransformInterpolator::CalculateValue(UInt8 ucIndex, float fTime, NiObjectNET* pkInterpTarget)
{
    NiInterpolator* pkInterpolator =
        m_pkInterpArray[ucIndex].m_spInterpolator;
    AccumArrayItem& kAccumItem = m_pkAccumArray[ucIndex];

    if (pkInterpolator && kAccumItem.m_fLastTime != fTime)
    {
        // Check for first update.
        if (m_bReset || kAccumItem.m_kLastValue.IsTransformInvalid())
        {
            m_bReset = false;

            // If this is our first time through, set the last value to the
            // transformation at the first time.
            (pkInterpolator->Update(fTime, pkInterpTarget, 
                kAccumItem.m_kLastValue));

            // Set the reference frame to the accumulated transform rotation
            // minus the transform at first time.
            NiQuaternion kAccumRot(NiQuaternion::IDENTITY);
            if (m_kAccumulatedTransformValue.IsRotateValid())
            {
                kAccumRot = m_kAccumulatedTransformValue.GetRotate();
            }
            NiQuaternion kInvLast(NiQuaternion::IDENTITY);
            if (kAccumItem.m_kLastValue.IsRotateValid())
            {
                kInvLast = NiQuaternion::UnitInverse(
                    kAccumItem.m_kLastValue.GetRotate());
            }
            NiQuaternion kRefFrame = kAccumRot * kInvLast;
            kRefFrame.ToRotation(kAccumItem.m_kRefFrame);
        }

        if (fTime < kAccumItem.m_fLastTime)
        {
            // Need to get the delta from last time to end of animation
            // and from begin of animation to now
            float fBeginTime, fEndTime;
            pkInterpolator->GetActiveTimeRange(fBeginTime, fEndTime);

            // Get the end time transformation
            NiQuatTransform kEndTransform;
            (pkInterpolator->Update(fEndTime, pkInterpTarget,
                kEndTransform));

            // Get the begin time transformation
            NiQuatTransform kBeginTransform;
            (pkInterpolator->Update(fBeginTime, pkInterpTarget,
                kBeginTransform));

            // Get the current time transformation
            NiQuatTransform kNowTransform;
            (pkInterpolator->Update(fTime, pkInterpTarget,
                kNowTransform));

            // Get the delta from the last value to the end of the
            // animation
            NiQuatTransform kInvLast;
            kAccumItem.m_kLastValue.Invert(kInvLast);
            kAccumItem.m_kDeltaValue = kInvLast * kEndTransform;
            if (kAccumItem.m_kDeltaValue.IsTranslateValid())
            {
                kAccumItem.m_kDeltaValue.SetTranslate(kAccumItem.m_kRefFrame *
                    kAccumItem.m_kDeltaValue.GetTranslate());
            }

            // Compute the new reference frame.
            NiQuaternion kAccumRotate(NiQuaternion::IDENTITY);
            if (m_kAccumulatedTransformValue.IsRotateValid())
            {
                kAccumRotate = m_kAccumulatedTransformValue.GetRotate();
            }
            NiQuaternion kInvBegin(NiQuaternion::IDENTITY);
            if (kBeginTransform.IsRotateValid())
            {
                kInvBegin = NiQuaternion::UnitInverse(
                    kBeginTransform.GetRotate());
            }
            NiQuaternion kRefFrame = kAccumRotate * kInvBegin;
            kRefFrame.ToRotation(kAccumItem.m_kRefFrame);

            // Get the delta from the begin value to the current value of the
            // animation
            kBeginTransform.Invert(kInvLast);
            kAccumItem.m_kLastValue = kInvLast * kNowTransform;
            if (kAccumItem.m_kLastValue.IsTranslateValid())
            {
                kAccumItem.m_kLastValue.SetTranslate(kAccumItem.m_kRefFrame *
                    kAccumItem.m_kLastValue.GetTranslate());
            }

            // Get the total delta of the two animations
            // m_kDeltaValue will contain the delta
            kAccumItem.m_kDeltaValue = kAccumItem.m_kDeltaValue *
                kAccumItem.m_kLastValue;

            // The last value is now the current value of the animation
            kAccumItem.m_kLastValue = kNowTransform;
        }
        else
        {
            NiQuatTransform kNowTransform;
            // Get the current time transformation
            (pkInterpolator->Update(fTime, pkInterpTarget,
                kNowTransform));

            // Get the delta between the last time and the current time
            // m_kDeltaValue will contain the delta
            NiQuatTransform kInvLast;
            kAccumItem.m_kLastValue.Invert(kInvLast);
            kAccumItem.m_kDeltaValue = kInvLast * kNowTransform;
            if (kAccumItem.m_kDeltaValue.IsTranslateValid())
            {
                kAccumItem.m_kDeltaValue.SetTranslate(kAccumItem.m_kRefFrame *
                    kAccumItem.m_kDeltaValue.GetTranslate());
            }

            // The last value is now the current value of the animation
            kAccumItem.m_kLastValue = kNowTransform;
        }
    }
    else
    {
        kAccumItem.m_kDeltaValue.SetTranslate(NiPoint3::ZERO);
        kAccumItem.m_kDeltaValue.SetRotate(NiQuaternion::IDENTITY);
        kAccumItem.m_kDeltaValue.SetScale(1.0f);
    }

    kAccumItem.m_fLastTime = fTime;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CF860 XB1.2.1 0x82675700 PC1.2 0x0096A5A0 PC1.1 0x00728AB0 PC1.0 0x00728D00 XB1.0 ?.
NiObject* NiBlendAccumTransformInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    NiBlendAccumTransformInterpolator* pkClone = new 
        NiBlendAccumTransformInterpolator;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CE690 XB1.2.1 0x82674140 PC1.2 0x009693E0 PC1.1 0x007279C0 PC1.0 0x00727C10 XB1.0 ?.
NiObject* NiBlendAccumTransformInterpolator::CreateObject()
{
    return new NiBlendAccumTransformInterpolator;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CF560 XB1.2.1 0x826754F0 PC1.2 0x0096A2A0 PC1.1 0x00728810 PC1.0 0x00728A60 XB1.0 ?.
void NiBlendAccumTransformInterpolator::LoadBinary(NiStream& kStream)
{
    NiBlendInterpolator::LoadBinary(kStream);

    m_pkAccumArray = new AccumArrayItem[m_ucArraySize];

    unsigned char uc;
    for (uc = 0; uc < m_ucArraySize; uc++)
    {
        m_pkAccumArray[uc].LoadBinary(kStream);
    }

    m_kAccumulatedTransformValue.LoadBinary(kStream);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CE710 XB1.2.1 0x82674188 PC1.2 0x00969450 PC1.1 0x00727A20 PC1.0 0x00727C70 XB1.0 ?.
void NiBlendAccumTransformInterpolator::SaveBinary(NiStream& kStream)
{
    NiBlendInterpolator::SaveBinary(kStream);

    for (unsigned char uc = 0; uc < m_ucArraySize; uc++)
    {
        m_pkAccumArray[uc].SaveBinary(kStream);
    }

    m_kAccumulatedTransformValue.SaveBinary(kStream);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CE770 XB1.2.1 0x82674208 PC1.2 0x009694B0 PC1.1 0x00727A80 PC1.0 0x00727CD0 XB1.0 ?.
bool NiBlendAccumTransformInterpolator::IsEqual(NiObject* pkObject)
{
    if (!NiBlendInterpolator::IsEqual(pkObject))
    {
        return false;
    }

    NiBlendAccumTransformInterpolator* pkDest = 
        (NiBlendAccumTransformInterpolator*) pkObject;

    if (m_kAccumulatedTransformValue != pkDest->m_kAccumulatedTransformValue)
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006CF8E0 XB1.2.1 0x82675750 PC1.2 0x0096A620 PC1.1 0x00728B20 PC1.0 0x00728D70 XB1.0 ?.
void NiBlendAccumTransformInterpolator::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiBlendInterpolator::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiBlendAccumTransformInterpolator::ms_RTTI
        .GetName()));

    m_kAccumulatedTransformValue.GetViewerStrings(pkStrings);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+pkInterpolator&&).
// FUNCTION PC1.2.1 F0x006CBCD0 XB1.2.1 ? PC1.2 F0x00966A20 PC1.1 F0x00723A20 PC1.0 F0x00723CA0 XB1.0 ?.
bool NiBlendAccumTransformInterpolator::InterpolatorIsCorrectType(
    NiInterpolator* pkInterpolator) const
{
    return pkInterpolator && pkInterpolator->IsTransformValueSupported();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EB530 XB1.2.1 ? PC1.2 F0x008E6390 PC1.1 F0x00786710 PC1.0 F0x0075E970 XB1.0 ?.
void NiBlendAccumTransformInterpolator::LinkObject(NiStream& kStream)
{
    NiBlendInterpolator::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool NiBlendAccumTransformInterpolator::IsTransformValueSupported() const
{
    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CE700 XB1.2.1 0x82693570 PC1.2 F0x009857C0 PC1.1 F0x00723B00 PC1.0 0x0075E980 XB1.0 ?.
bool NiBlendAccumTransformInterpolator::RegisterStreamables(NiStream& kStream)
{
    return NiBlendInterpolator::RegisterStreamables(kStream);
}
