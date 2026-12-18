// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitterCtlr.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendBoolInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoolInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitter.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitterCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitterCtlrData.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <stdlib.h>
#include <string.h>

// INIT PC1.2.1 0x00A0B9B0 XB1.2.1 ? PC1.2 0x00A079D0 PC1.1 0x009DEDB0 PC1.0 0x009CD760 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40BCC XB1.2.1 0x82A860D4 PC1.2 0x00BA5550 PC1.1 0x00B63918 PC1.0 0x00B49C98 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysEmitterCtlr, NiPSysModifierCtlr);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x0074F9A0 XB1.2.1 ? PC1.2 F0x00914E70 PC1.1 F0x007B3D50 PC1.0 F0x006C43A0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0074F9A0 XB1.2.1 0x82648D10 PC1.2 0x00914E70 PC1.1 F0x007B3D50 PC1.0 F0x006C43A0 XB1.0 ?.
template <>
void NiTPrimitiveArray<float>::SetSize(unsigned int maxSize)
{
    if (maxSize == m_uiMaxSize)
        return;

    float* values;
    if (maxSize > 0)
    {
        values = new float[maxSize];
        for (unsigned int i = 0; i < m_uiSize; ++i)
            values[i] = m_pBase[i];
    }
    else
        values = 0;

    delete[] m_pBase;
    m_pBase = values;
    m_uiMaxSize = maxSize;
}

const char* NiPSysEmitterCtlr::ms_pcBirthRate = "BirthRate";
const char* NiPSysEmitterCtlr::ms_pcEmitterActive = "EmitterActive";

namespace
{
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static float KeyTime(void* keys, UInt32 index, UInt8 size)
{
    return *reinterpret_cast<float*>(static_cast<UInt8*>(keys) + index * size);
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool IsKindOfEmitterCtlrType(
    NiInterpolator* interpolator, const NiRTTI* type)
{
    const NiRTTI* rtti = interpolator->GetRTTI();
    while (rtti)
    {
        if (rtti == type)
            return true;
        rtti = rtti->GetBaseRTTI();
    }
    return false;
}
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82648FA8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
NiPSysEmitterCtlr::NiPSysEmitterCtlr() throw()
    : m_fLastScaledTime(-NI_INFINITY), m_bLastActive(false)
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074F820 XB1.2.1 ? PC1.2 0x00914D00 PC1.1 0x00764A90 PC1.0 0x00764BD0 XB1.0 ?.
void NiPSysEmitterCtlr::Stop()
{
    m_fLastScaledTime = -NI_INFINITY;
    NiPSysModifierCtlr::Stop();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074F830 XB1.2.1 ? PC1.2 F0x00977110 PC1.1 F0x0077ADB0 PC1.0 F0x0077AF90 XB1.0 ?.
UInt16 NiPSysEmitterCtlr::GetInterpolatorCount() const
{
    return 2;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00750260 XB1.2.1 0x82649CD8 PC1.2 0x00915880 PC1.1 0x00765550 PC1.0 0x00765640 XB1.0 ?.
void NiPSysEmitterCtlr::Update(NiTime fTime)
{
    // Detect negative time.
    if (m_fLastTime > fTime)
    {
        m_fLastScaledTime = -NI_INFINITY;
    }

    if (!m_pTarget || !m_pkModifier)
    {
        return;
    }

    if (GetManagerControlled())
    {
        m_fScaledTime = INVALID_TIME;
    }

    // Bethesda: on a long gap in a looping emitter, skip the missed time.
    if (m_fLastTime != -NI_INFINITY && GetCycleType() == LOOP &&
        fTime - m_fLastTime > ((NiPSysEmitter*)m_pkModifier)->GetLifeSpan())
    {
        m_fLastTime = fTime;
    }

    if (DontDoUpdate(fTime))
    {
        return;
    }

    // We completely override the animation of the interpolators here
    // because we have a special case. Emitters are really simulations and 
    // as such, they need to have finer control over time.

    // We directly walk the key arrays here so that we can catch
    // all of the subtleties of the particle emission

    if (!m_spEmitterActiveInterpolator || !m_spInterpolator)
    {
        return;
    }
    
    // Set scaled time to -NI_INFINITY for the EmitterActive track. 
    // This default value lets us know later that the interpolator
    // does not exist or is not valid.
    float fBoolScaledTime = -NI_INFINITY;
    
    // We also do not blend particle systems together. Instead, we only 
    // use the current highest weighted item in the blend interpolators.
    if (NiBlendBoolInterpolator::IsKindOf(&NiBlendBoolInterpolator::ms_RTTI, m_spEmitterActiveInterpolator))
    {
        NiBlendBoolInterpolator* pkBlendBool = NiSmartPointerCast(
            NiBlendBoolInterpolator, m_spEmitterActiveInterpolator);
        pkBlendBool->ComputeNormalizedWeights();
        unsigned char ucIndex = pkBlendBool->GetHighestWeightedIndex();
        if (ucIndex != NiBlendInterpolator::INVALID_INDEX)
        {
            fBoolScaledTime = pkBlendBool->GetTime(ucIndex);
        }
    }

    // GetEmitterActiveInterpolator will either return the m_spEmitterActiveInterpolator 
    // cast as an NiBoolInterpolator if we aren't being controlled by a
    // manager or it will return the highest weighted interpolator as calculated
    // in the previous code block.
    NiBoolInterpolator* pkBoolInterp = GetEmitterActiveInterpolator();
    bool bBoolScaledTime = (fBoolScaledTime != -NI_INFINITY);

    // Set scaled time to -NI_INFINITY for the BirthRate track. 
    // This default value lets us know later that the interpolator
    // does not exist or is not valid.
    float fFloatScaledTime = -NI_INFINITY;

    // Repeat the same process as the EmitterActive track. Choose the
    // highest weighted NiFloatInterpolator from the blend interpolator.
    if (NiBlendFloatInterpolator::IsKindOf(&NiBlendFloatInterpolator::ms_RTTI, m_spInterpolator))
    {
        NiBlendFloatInterpolator* pkBlendFloat = NiSmartPointerCast(
            NiBlendFloatInterpolator, m_spInterpolator);
        pkBlendFloat->ComputeNormalizedWeights();
        unsigned char ucIndex = pkBlendFloat->GetHighestWeightedIndex();
        if (ucIndex != NiBlendInterpolator::INVALID_INDEX)
        {
            fFloatScaledTime = pkBlendFloat->GetTime(ucIndex);
        }
    }

    // GetBirthRateInterpolator will either return the m_spInterpolator 
    // cast as an NiFloatInterpolator if we aren't being controlled by a
    // manager or it will return the highest weighted interpolator as calculated
    // in the previous code block.
    NiFloatInterpolator* pkFloatInterp = GetBirthRateInterpolator();
    bool bFloatScaledTime = (fFloatScaledTime != -NI_INFINITY);

    // If neither interpolator exist, we have no particles to emit.
    if (!pkBoolInterp || !pkFloatInterp)
    {
        return;
    }

    // Store the local version of the scaled time here. In code below,
    // we may manipulate the scaled time, so we don't want to use 
    // the internal variable.
    float fScaledTime = m_fScaledTime;
    if (bBoolScaledTime || bFloatScaledTime)
    {
        // Assert that the two values are the same.
        assert((bBoolScaledTime && !bFloatScaledTime) ||
            (!bBoolScaledTime && bFloatScaledTime) ||
            (fBoolScaledTime == fFloatScaledTime));
        fScaledTime = fFloatScaledTime;
    }
    
    // If we have changed interpolators, we need to reset our internal counts
    // when blending. This is because code below tracks through the keys
    // using the last time the interpolator was updated as a starting point.
    // This could potentially lead to crashes when interpolators change between
    // NiPSysEmitterCtlr::Update calls, because the keys may not be in the same 
    // time range.
    if (GetManagerControlled() && 
        m_pkLastBirthRateInterpolator != pkFloatInterp)
    {
        m_fLastScaledTime = fScaledTime;
        pkBoolInterp->Update(fScaledTime, m_pTarget, m_bLastActive);
        m_pkLastBirthRateInterpolator = pkFloatInterp;
        // Since this is the first update, don't do anything.
        return;
    }

    m_pkLastBirthRateInterpolator = pkFloatInterp;

    // As mentioned in a comment above, we are manually traversing the 
    // key arrays for the EmitterActive track and potentially the BirthRate
    // track.
    unsigned int uiNumEmitterActiveKeys;
    NiBoolKey::KeyType eEmitterActiveKeyType;
    unsigned char ucEmitterActiveSize;
    NiBoolKey* pkEmitterActiveKeys = pkBoolInterp->GetKeys(
        uiNumEmitterActiveKeys, eEmitterActiveKeyType, ucEmitterActiveSize);

    // If no keys exist and the interpolator is not posed, we can do nothing.
    // If, however, the active track is posed and active, emit using the 
    // BirthRate
    if (uiNumEmitterActiveKeys == 0 && !pkBoolInterp->GetChannelPosed(0))
    {
        return;
    }
    else if (pkBoolInterp->GetChannelPosed(0))
    {
        bool bActive;
        (pkBoolInterp->Update(0.0f, m_pTarget, bActive));

        // Since the emitter active interpolator is posed, we can return if
        // it is not active.
        if (!bActive)
        {
            return;
        }

        // If it is active, we can emit particles and skip the ensuing logic.
        float fLastScaledTime = m_fLastScaledTime;
        NiTime fPSysLastTime = ((NiParticleSystem*) m_pTarget)->GetLastTime();
        m_fLastScaledTime = fScaledTime;
        float fBirthRate;

        // If the float interpolator is also posed, we can simply
        // emit.
        if (pkFloatInterp->GetChannelPosed(0))
        {
            float fDeltaTime = fScaledTime - fLastScaledTime;
            if (fLastScaledTime > fScaledTime) // Catch the loop condition
            {
                fLastScaledTime = 0.0f;
                fDeltaTime = fScaledTime;
            }

            if (pkFloatInterp->Update(0.0f, m_pTarget, fBirthRate))
            {
                // Both interpolators are posed, so we don't have an
                // appropriate start time to use for fEmitStart. Thus, we use
                // 0.0f.

                // Emit Particles requires that the data obey the following 
                // constraints:
                //  fBirthRate > 0.0f
                //  fEmitStart < fEmitStop 
                //  fCurTime > fEmitStart
                //  fLastTime < fEmitStop
                EmitParticles(fPSysLastTime + fDeltaTime, // fTime
                    fScaledTime, // fCurTime
                    fLastScaledTime, // fLastTime
                    0.0f, // fEmitStart
                    fScaledTime, // fEmitStop
                    fBirthRate); // fBirthRate
            }
            return;
        }

        // The birth rate interpolator is not posed. Get the key arrays and
        // begin and end key times here.
        unsigned int uiNumBirthRateKeys;
        NiFloatKey::KeyType eBirthRateKeyType;
        unsigned char ucBirthRateSize;
        NiFloatKey* pkBirthRateKeys = pkFloatInterp->GetKeys(
            uiNumBirthRateKeys, eBirthRateKeyType, ucBirthRateSize);

        NiFloatKey* pkBeginBirthRateKey = pkBirthRateKeys->GetKeyAt(0,
            ucBirthRateSize);
        float fBeginKeyTime = pkBeginBirthRateKey->GetTime();

        NiFloatKey* pkEndBirthRateKey = pkBirthRateKeys->GetKeyAt(
            uiNumBirthRateKeys - 1, ucBirthRateSize);
        float fEndKeyTime = pkEndBirthRateKey->GetTime();

        // The birth rate is the halfway point between the current time
        // and the last time. However, if we have looped in time, we 
        // need to emit from the last time to the end of the animation
        float fLoopDeltaTime = 0.0f;
        if (fLastScaledTime > fScaledTime)
        {   
            pkFloatInterp->Update(fLastScaledTime + 
                (fEndKeyTime - fLastScaledTime) * 0.5f, m_pTarget,
                fBirthRate);
            
            fLoopDeltaTime = fEndKeyTime - fLastScaledTime;

            // Emit Particles requires that the data obey the following 
            // constraints:
            //  fBirthRate > 0.0f
            //  fEmitStart < fEmitStop 
            //  fCurTime > fEmitStart
            //  fLastTime < fEmitStop
            EmitParticles(fPSysLastTime + fLoopDeltaTime, //fTime
                fEndKeyTime, //fCurTime
                fLastScaledTime, // fLastTime
                fBeginKeyTime, //fEmitStart
                fEndKeyTime, // fEmitStop
                fBirthRate); // fBirthRate

            fLastScaledTime = 
                pkBirthRateKeys->GetKeyAt(0, ucBirthRateSize)->GetTime();
        }
        
        (pkFloatInterp->Update(fLastScaledTime + (fScaledTime -
                fLastScaledTime) * 0.5f, m_pTarget, fBirthRate));

        // Emit Particles requires that the data obey the following 
        // constraints:
        //  fBirthRate > 0.0f
        //  fEmitStart < fEmitStop 
        //  fCurTime > fEmitStart
        //  fLastTime < fEmitStop
        EmitParticles(fPSysLastTime + (fScaledTime - fLastScaledTime) + 
            fLoopDeltaTime, //fTime
            fScaledTime, //fCurTime
            fLastScaledTime, //fLastTime
            fBeginKeyTime, //fEmitStart
            fScaledTime, // fEmitStop
            fBirthRate); // fBirthRate
        return;
    }

    // Get emitter active value for fScaledTime;
    unsigned int uiLastEmitterActiveIdx = 0;
    bool bCurActive = NiBoolKey::GenInterp(fScaledTime, pkEmitterActiveKeys,
        eEmitterActiveKeyType, uiNumEmitterActiveKeys,
        uiLastEmitterActiveIdx, ucEmitterActiveSize);
    
    // If the last scaled time has reset or this is the first time through
    // we need to skip this update call b/c we need a time range to emit
    // particles.
    if (m_fLastScaledTime == -NI_INFINITY)
    {
        m_fLastScaledTime = fScaledTime;
        m_bLastActive = bCurActive;

        // Since this is the first update, don't do anything.
        return;
    }

    // Set the stored last values here so we can return from the function
    // whenever we want in the ensuing logic.
    float fLastScaledTime = m_fLastScaledTime;
    bool bLastActive = m_bLastActive;
    m_fLastScaledTime = fScaledTime;
    m_bLastActive = bCurActive;

    // Now we get to the meat of the computation. Because the emitter
    // can start and stop an arbitrary number of times between the last
    // time and the current time and we may have looped in that range
    // we need to walk through the key array. We call "EmitParticles" 
    // for each paired set of true/false EmitterActive keys. The birth rate
    // is the midpoint of time between the keys if the time range includes
    // the full start/stop. If the time range does not include the full 
    // start/stop, the birth rate is the midpoint between the last time
    // and the current time. We loop until we have covered the entire
    // time range encompassed by fLastScaledTime to fScaledTime.
    bool bDone = false;
    // Bethesda: cap the number of emission passes per update.
    for (int iLoopCounter = 0; !bDone && iLoopCounter < 20; iLoopCounter++)
    {
        // Detect loop.
        bool bHasLooped = false;
        if (fLastScaledTime > fScaledTime)
        {
            bHasLooped = true;
        }

        // Determine start key.
        // If the last time through the while loop we were active, it means 
        // that a start key occured prior to the last scaled time. If 
        // we were not active, it means that we need to look for
        // the next start key.
        unsigned int uiStartKey;
        if (bLastActive)
        {
            // Find start key before fLastScaledTime.
            for (uiStartKey = uiNumEmitterActiveKeys; uiStartKey > 0;
                uiStartKey--)
            {
                NiBoolKey* pkKey = pkEmitterActiveKeys->GetKeyAt(
                    uiStartKey - 1, ucEmitterActiveSize);
                if (pkKey->GetTime() <= fLastScaledTime && !pkKey->GetBool())
                {
                    break;
                }
            }
        }
        else
        {
            // Find start key after fLastScaledTime.
            for (uiStartKey = 0; uiStartKey < uiNumEmitterActiveKeys;
                uiStartKey++)
            {
                NiBoolKey* pkKey = pkEmitterActiveKeys->GetKeyAt(uiStartKey,
                    ucEmitterActiveSize);
                if (pkKey->GetTime() > fLastScaledTime &&
                    (bHasLooped || pkKey->GetTime() <= fScaledTime) &&
                    pkKey->GetBool())
                {
                    break;
                }
            }
            if (uiStartKey == uiNumEmitterActiveKeys)
            {
                if (bHasLooped)
                {
                    // Reached the end of the key array. Find the first key
                    // with a value of true in the array. If we reach the
                    // current time, then bail out, there is nothing else
                    // to do this update.
                    for (uiStartKey = 0; uiStartKey< uiNumEmitterActiveKeys;
                        uiStartKey++)
                    {
                        NiBoolKey* pkKey = pkEmitterActiveKeys->GetKeyAt(
                            uiStartKey, ucEmitterActiveSize);
                        if (pkKey->GetTime() < fScaledTime &&
                            pkKey->GetBool())
                        {
                            break;
                        }
                    }

                    // If no start key was found, bail out.
                    if (uiStartKey == uiNumEmitterActiveKeys)
                    {
                        return;
                    }
                }
                else
                {
                    // No active keys between fLastScaledTime and fScaledTime.
                    // Don't emit any particles this frame.
                    return;
                }
            }
        }

        // Now that we have located the start key, we need to 
        // locate the next stop key and emit particles.
        unsigned int uiStopKey;
        for (uiStopKey = uiStartKey; uiStopKey < uiNumEmitterActiveKeys;
            uiStopKey++)
        {
            NiBoolKey* pkKey = pkEmitterActiveKeys->GetKeyAt(uiStopKey, 
                ucEmitterActiveSize);
            if (!pkKey->GetBool()) // We have the stop key
            {
                break;
            }
        }

        // If we have not found a stop key, we just use the last 
        // key in the array as a stop key. 
        if (uiStopKey == uiNumEmitterActiveKeys)
        {
            uiStopKey--;
        }

        // Grab the keys now that we have the indices.
        NiBoolKey* pkStartKey = pkEmitterActiveKeys->GetKeyAt(uiStartKey,
            ucEmitterActiveSize);
        NiBoolKey* pkStopKey = pkEmitterActiveKeys->GetKeyAt(uiStopKey,
            ucEmitterActiveSize);

        float fCurTime, fLastTime, fEmitStart, fEmitStop, fBirthRate;

        // Now we need to calculate the birth rate we are going
        // to use in this iteration of the while loop.
        // indicates that the keys have looped.
        if (bHasLooped) // If the time range indicates that the keys have looped
        {
            // If the stop key that was found is later than the
            // last scaled time, we have not officially looped through 
            // the key array yet.
            if (pkStopKey->GetTime() > fLastScaledTime)
            {
                fCurTime = pkEmitterActiveKeys->GetKeyAt(
                    uiNumEmitterActiveKeys - 1, ucEmitterActiveSize)
                    ->GetTime();
                fLastTime = fLastScaledTime;
                fEmitStart = pkStartKey->GetTime();
                fEmitStop = pkStopKey->GetTime();

                (pkFloatInterp->Update(fEmitStart +
                    (fEmitStop - fEmitStart) * 0.5f, m_pTarget, fBirthRate));
            }
            else
            {
                // If we have officially looped through the key array,
                // just consider the birth rate range from the 
                // first key to the current stop key.
                fCurTime = fScaledTime;
                fLastTime = pkEmitterActiveKeys->GetKeyAt(0, 
                    ucEmitterActiveSize)->GetTime();
                fEmitStart = pkStartKey->GetTime();
                if (pkStopKey->GetTime() < fScaledTime)
                {
                    fEmitStop = pkStopKey->GetTime();
                }
                else
                {
                    fEmitStop = fScaledTime;
                }

                (pkFloatInterp->Update(fEmitStart +
                    (fEmitStop - fEmitStart) * 0.5f, m_pTarget, fBirthRate));
            }
        }
        else
        {
            // If this start/stop pair doesn't go past the 
            // current time range, get the birth rate by evaluating the
            // midpoint between the start/stop keys. Otherwise,
            // just get the birth rate at the current time.
            if (pkStopKey->GetTime() < fScaledTime)
            {
                fCurTime = pkStopKey->GetTime();
                fLastTime = fLastScaledTime;
                fEmitStart = pkStartKey->GetTime();
                fEmitStop = pkStopKey->GetTime();

                (pkFloatInterp->Update(fEmitStart +
                    (fEmitStop - fEmitStart) * 0.5f, m_pTarget, fBirthRate));
            }
            else
            {
                fCurTime = fScaledTime;
                fLastTime = fLastScaledTime;
                fEmitStart = pkStartKey->GetTime();
                fEmitStop = pkStopKey->GetTime();

                bool bSuccess = pkFloatInterp->Update(fScaledTime, m_pTarget, fBirthRate);
                (void)(bSuccess);
            }
        }

        // We have to parameterize the current time relative to the particle 
        // system's notion of time.
        NiTime fPSysLastTime = ((NiParticleSystem*)m_pTarget)->GetLastTime();
        if (bHasLooped)
            fPSysLastTime += m_fHiKeyTime - m_fLoKeyTime;

        // Emit Particles requires that the data obey the following 
        // constraints:
        //  fBirthRate > 0.0f
        //  fEmitStart < fEmitStop 
        //  fCurTime > fEmitStart
        //  fLastTime < fEmitStop
        EmitParticles(fPSysLastTime + fScaledTime - fLastScaledTime, 
            fCurTime, fLastTime, fEmitStart, fEmitStop, fBirthRate);

        // Set up the next loop. If we didn't go past the end 
        // of the time range this time around,
        // just slide the last scaled time up to the current time for
        // the next loop. 
        if (pkStopKey->GetTime() < fScaledTime)
        {
            fLastScaledTime = fCurTime;
            bLastActive = NiBoolKey::GenInterp(fLastScaledTime,
                pkEmitterActiveKeys, eEmitterActiveKeyType, 
                uiNumEmitterActiveKeys, uiLastEmitterActiveIdx, 
                ucEmitterActiveSize);
        }
        else
        {
            bDone = true;
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x00750040 XB1.2.1 0x826497E8 PC1.2 0x00915660 PC1.1 0x00765390 PC1.0 0x00765480 XB1.0 ?.
void NiPSysEmitterCtlr::EmitParticles(NiTime fTime, float fCurTime, float fLastTime, float fEmitStart, float fEmitStop, float fBirthRate)
{
    if (fBirthRate > 0.0f && fEmitStart < fEmitStop &&
        fCurTime > fEmitStart && fLastTime < fEmitStop)
    {
        float fCurDelta;
        if (fCurTime <= fEmitStop)
        {
            fCurDelta = fCurTime - fEmitStart;
        }
        else
        {
            fCurDelta = fEmitStop - fEmitStart;
        }

        float fLastDelta = 0.0f;
        if (fLastTime >= fEmitStart)
        {
            fLastDelta = fLastTime - fEmitStart;
        }

        unsigned short usCurNumParticles = (unsigned short) (fBirthRate *
            fCurDelta);
        unsigned short usLastNumParticles = (unsigned short) (fBirthRate *
            fLastDelta);
        unsigned short usNewParticles = usCurNumParticles -
            usLastNumParticles;
        if (usNewParticles > 15)
            usNewParticles = 15;
        float fParticleAge = 1.0f / fBirthRate;

        m_kParticleAges.RemoveAll();
        for (unsigned short us = 0; us < usNewParticles; us++)
        {
            m_kParticleAges.Add(fCurDelta - (++usLastNumParticles *
                fParticleAge));
        }

        ((NiPSysEmitter*)m_pkModifier)->EmitParticles(fTime, usNewParticles,
            m_kParticleAges.m_pBase);
    }
}

// Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiPSysEmitter::IsKindOf; +&; +::ms_RTTI).
// FUNCTION PC1.2.1 0x0074FB20 XB1.2.1 0x82649920 PC1.2 0x00915140 PC1.1 0x00764E00 PC1.0 0x00764EF0 XB1.0 ?.
bool NiPSysEmitterCtlr::TargetIsRequiredType() const
{
    if (!NiPSysModifierCtlr::TargetIsRequiredType())
    {
        return false;
    }

    NiPSysModifier* pkModifier = ((NiParticleSystem*) m_pTarget)
        ->GetModifierByName(m_pcModifierName);
    assert(pkModifier);

    return NiPSysEmitter::IsKindOf(&NiPSysEmitter::ms_RTTI, pkModifier);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0074FB80 XB1.2.1 0x826499A8 PC1.2 0x009151A0 PC1.1 0x00764E60 PC1.0 0x00764F50 XB1.0 ?.
bool NiPSysEmitterCtlr::InterpolatorIsCorrectType(NiInterpolator* pkInterp, UInt16 usIndex) const
{
    if (usIndex == 0 && pkInterp &&
        (IsKindOfEmitterCtlrType(pkInterp,
            &NiFloatInterpolator::ms_RTTI) ||
         IsKindOfEmitterCtlrType(pkInterp,
            &NiBlendFloatInterpolator::ms_RTTI)))
    {
        return true;
    }
    else if (usIndex == 1 &&
        ((pkInterp && IsKindOfEmitterCtlrType(pkInterp,
            &NiBoolInterpolator::ms_RTTI)) ||
         NiRTTI::IsKindOf(&NiBlendBoolInterpolator::ms_RTTI,
            pkInterp)))
    {
        return true;
    }

    return false;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074FC20 XB1.2.1 0x82649010 PC1.2 0x00915240 PC1.1 0x00764F10 PC1.0 0x00765000 XB1.0 ?.
void NiPSysEmitterCtlr::GuaranteeTimeRange(float fStartTime, float fEndTime)
{
    NiPSysModifierCtlr::GuaranteeTimeRange(fStartTime, fEndTime);

    if (m_spEmitterActiveInterpolator)
    {
        m_spEmitterActiveInterpolator->GuaranteeTimeRange(fStartTime,
            fEndTime);
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0074FC70 XB1.2.1 0x82649078 PC1.2 0x00915290 PC1.1 0x00764F40 PC1.0 0x00765030 XB1.0 ?.
void NiPSysEmitterCtlr::ResetTimeExtrema()
{
    if (GetManagerControlled())
    {
        // Do nothing if this controller is being controlled by a manager.
        return;
    }

    m_spInterpolator->GetActiveTimeRange(m_fLoKeyTime, m_fHiKeyTime);

    float fLoKeyTime, fHiKeyTime;
    m_spEmitterActiveInterpolator->GetActiveTimeRange(fLoKeyTime,
        fHiKeyTime);
    if (fLoKeyTime < m_fLoKeyTime)
    {
        m_fLoKeyTime = fLoKeyTime;
    }
    if (fHiKeyTime > m_fHiKeyTime)
    {
        m_fHiKeyTime = fHiKeyTime;
    }
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0074F840 XB1.2.1 ? PC1.2 0x00914D10 PC1.1 0x00764AA0 PC1.0 0x00764BE0 XB1.0 ?.
const char* NiPSysEmitterCtlr::GetInterpolatorID(UInt16 usIndex)
{
    if (usIndex == 0)
        return ms_pcBirthRate;
    if (usIndex == 1)
        return ms_pcEmitterActive;
    return 0;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0074F870 XB1.2.1 0x82648B58 PC1.2 0x00914D40 PC1.1 0x00764AD0 PC1.0 0x00764C10 XB1.0 ?.
UInt16 NiPSysEmitterCtlr::GetInterpolatorIndex(const char* pcID) const
{
    if (NiStricmp(pcID, ms_pcBirthRate) == 0)
        return 0;
    if (NiStricmp(pcID, ms_pcEmitterActive) == 0)
        return 1;
    return NiInterpController::INVALID_INDEX;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0074FCF0 XB1.2.1 ? PC1.2 0x00915310 PC1.1 0x00764FB0 PC1.0 0x007650A0 XB1.0 ?.
NiInterpolator* NiPSysEmitterCtlr::GetInterpolator(UInt16 usIndex) const
{
    if (usIndex == 0)
        return m_spInterpolator;
    if (usIndex == 1)
        return m_spEmitterActiveInterpolator;
    return 0;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0074FD20 XB1.2.1 ? PC1.2 0x00915340 PC1.1 0x00764FE0 PC1.0 0x007650D0 XB1.0 ?.
void NiPSysEmitterCtlr::SetInterpolator(NiInterpolator* pkInterpolator, UInt16 usIndex)
{
    if (usIndex == 0)
        m_spInterpolator = pkInterpolator;
    else if (usIndex == 1)
        m_spEmitterActiveInterpolator = pkInterpolator;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0074F8C0 XB1.2.1 0x82648BE8 PC1.2 0x00914D90 PC1.1 0x00764B20 PC1.0 0x00764C60 XB1.0 ?.
NiInterpolator* NiPSysEmitterCtlr::CreatePoseInterpolator(UInt16 usIndex)
{
    if (usIndex == 0)
        return new NiFloatInterpolator(0.0f);
    if (usIndex == 1)
        return new NiBoolInterpolator(false);
    return 0;
    return 0;
}

// Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
void NiPSysEmitterCtlr::SynchronizePoseInterpolator(
    NiInterpolator*, UInt16)
{
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0074F910 XB1.2.1 0x82648C70 PC1.2 0x00914DE0 PC1.1 0x00764B70 PC1.0 0x00764CB0 XB1.0 ?.
NiBlendInterpolator* NiPSysEmitterCtlr::CreateBlendInterpolator(unsigned short usIndex, bool bManagerControlled, bool bAccumulateAnimations, float fWeightThreshold, unsigned char ucArraySize) const
{
    if (usIndex == 0)
        return new NiBlendFloatInterpolator(bManagerControlled,
            fWeightThreshold, ucArraySize);
    if (usIndex == 1)
        return new NiBlendBoolInterpolator(bManagerControlled,
            fWeightThreshold, ucArraySize);
    return 0;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007501F0 XB1.2.1 0x82649AA8 PC1.2 0x00915810 PC1.1 0x007654E0 PC1.0 0x007655D0 XB1.0 ?.
NiObject* NiPSysEmitterCtlr::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysEmitterCtlr* pkClone = new NiPSysEmitterCtlr;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0074FD50 XB1.2.1 0x82649168 PC1.2 0x00915370 PC1.1 0x00765050 PC1.0 0x00765140 XB1.0 ?.
void NiPSysEmitterCtlr::CopyMembers(NiPSysEmitterCtlr* pkDest, NiCloningProcess& kCloning)
{
    NiPSysModifierCtlr::CopyMembers(pkDest, kCloning);

    // NOTE.  By calling CreateClone() rather than passing m_spData
    // directly, this allows any change in what "clone" means to be
    // encapsulated by the CreateClone() call and does not require changing
    // the code here.
    if (m_spEmitterActiveInterpolator)
    {
        pkDest->m_spEmitterActiveInterpolator = ((NiInterpolator*) 
            m_spEmitterActiveInterpolator->CreateClone(kCloning));
    }

    if (pkDest->GetCycleType() == LOOP && pkDest->m_fPhase == 0.0f)
    {
        pkDest->m_fPhase = (static_cast<float>(rand()) / 32767.0f) * 100.0f;
    }
}

// Name & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0074FA90 XB1.2.1 0x826496B8 PC1.2 0x009150B0 PC1.1 0x00764D70 PC1.0 0x00764E60 XB1.0 ?.
NiBoolInterpolator* NiPSysEmitterCtlr::GetEmitterActiveInterpolator() const
{
    NiInterpolator* pkInterpolator = m_spEmitterActiveInterpolator;
    NiBoolInterpolator* pkBoolInterp = 0;
    if (pkInterpolator)
    {
        pkBoolInterp = (NiBoolInterpolator*)pkInterpolator->DynamicCast(&NiBoolInterpolator::ms_RTTI);
    }
    if (pkBoolInterp)
        return pkBoolInterp;

    NiBlendBoolInterpolator* pkBlendInterp = (NiBlendBoolInterpolator*)NiBlendBoolInterpolator::DynamicCast(&NiBlendBoolInterpolator::ms_RTTI, m_spEmitterActiveInterpolator);
    if (pkBlendInterp)
    {
        unsigned char ucIndex = pkBlendInterp->GetHighestWeightedIndex();
        if (ucIndex != NiBlendInterpolator::INVALID_INDEX)
        {
            return (NiBoolInterpolator*) pkBlendInterp->GetInterpolator(
                ucIndex);
        }
    }

    return NULL;
}

// Name & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0053D850 XB1.2.1 0x82293B98 PC1.2 0x0053D8C0 PC1.1 0x00531F20 PC1.0 0x005324D0 XB1.0 ?.
NiFloatInterpolator* NiPSysEmitterCtlr::GetBirthRateInterpolator() const
{
    NiInterpolator* pkInterpolator = m_spInterpolator;
    NiFloatInterpolator* pkFloatInterp = 0;
    if (pkInterpolator)
    {
        pkFloatInterp = (NiFloatInterpolator*)pkInterpolator->DynamicCast(&NiFloatInterpolator::ms_RTTI);
    }
    if (pkFloatInterp)
        return pkFloatInterp;

    NiBlendFloatInterpolator* pkBlendInterp = (NiBlendFloatInterpolator*)NiBlendFloatInterpolator::DynamicCast(&NiBlendFloatInterpolator::ms_RTTI, m_spInterpolator);
    if (pkBlendInterp)
    {
        unsigned char ucIndex = pkBlendInterp->GetHighestWeightedIndex();
        if (ucIndex != NiBlendInterpolator::INVALID_INDEX)
        {
            return (NiFloatInterpolator*) pkBlendInterp->GetInterpolator(
                ucIndex);
        }
    }

    return NULL;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static bool BoolKeyValue(void* keys, UInt32 index, UInt8 size)
{
    return *(static_cast<UInt8*>(keys) + index * size + 4) != 0;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074FDB0 XB1.2.1 0x82649210 PC1.2 0x009153D0 PC1.1 0x007650F0 PC1.0 0x007651E0 XB1.0 ?.
void NiPSysEmitterCtlr::ProcessClone(NiCloningProcess& kCloning)
{
    NiPSysModifierCtlr::ProcessClone(kCloning);

    if (m_spEmitterActiveInterpolator)
    {
        m_spEmitterActiveInterpolator->ProcessClone(kCloning);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074F980 XB1.2.1 0x826492B0 PC1.2 0x00914E50 PC1.1 0x00764BE0 PC1.0 0x00764D20 XB1.0 ?.
void NiPSysEmitterCtlr::LoadBinary(NiStream& kStream)
{
    NiPSysModifierCtlr::LoadBinary(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        kStream.ReadLinkID();   // m_spData
        return;
    }
    kStream.ReadLinkID();       //m_spEmitterActiveInterpolator
        
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0074FE30 XB1.2.1 0x82649AF8 PC1.2 0x00915450 PC1.1 0x00765160 PC1.0 0x00765250 XB1.0 ?.
void NiPSysEmitterCtlr::LinkObject(NiStream& kStream)
{
    NiPSysModifierCtlr::LinkObject(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        NiPSysEmitterCtlrData* spData =
            (NiPSysEmitterCtlrData*)kStream.GetObjectFromLinkID();
        if (spData)
        {
            spData->IncRefCount();
            NiFloatInterpolator* pkFloatInterp =
                new NiFloatInterpolator((NiFloatData*)0);
            UInt32 uiNumKeys;
            NiAnimationKey::KeyType eBirthRateKeyType;
            UInt8 ucSize;
            NiFloatKey* pkBirthRateKeys = spData->GetBirthRateKeys(uiNumKeys, eBirthRateKeyType, ucSize);
            pkFloatInterp->ReplaceKeys(pkBirthRateKeys, uiNumKeys, eBirthRateKeyType);
            spData->SetBirthRateKeys(0, 0, NiAnimationKey::NOINTERP);
            SetInterpolator(pkFloatInterp, 0);

            NiBoolInterpolator* pkBoolInterp =
                new NiBoolInterpolator((NiBoolData*)0);
            NiBoolKey* pkEmitterActiveKeys = spData->GetEmitterActiveKeys(uiNumKeys, eBirthRateKeyType, ucSize);
            pkBoolInterp->ReplaceKeys(pkEmitterActiveKeys, eBirthRateKeyType, uiNumKeys);
            spData->SetEmitterActiveKeys(0, 0, NiAnimationKey::NOINTERP);
            SetInterpolator(pkBoolInterp, 1);
            spData->DecRefCount();
        }
        return;
    }
    else
    {
        if (GetCycleType() == LOOP && m_fPhase == 0.0f)
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            m_fPhase = 100.0f * (rand() * (1.0f / 32767.0f));
#else
            m_fPhase = static_cast<float>(
                static_cast<double>(rand()) / 32767.0 * 100.0);
#endif
        m_spEmitterActiveInterpolator = (NiInterpolator*)kStream.GetObjectFromLinkID();
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074FF60 XB1.2.1 0x826492F8 PC1.2 0x00915580 PC1.1 0x007652D0 PC1.0 0x007653C0 XB1.0 ?.
bool NiPSysEmitterCtlr::RegisterStreamables(NiStream& kStream)
{
    if (!NiPSysModifierCtlr::RegisterStreamables(kStream))
    {
        return false;
    }

    if (m_spEmitterActiveInterpolator)
         m_spEmitterActiveInterpolator->RegisterStreamables(kStream);

    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074FF90 XB1.2.1 0x82649368 PC1.2 0x009155B0 PC1.1 0x00765300 PC1.0 0x007653F0 XB1.0 ?.
void NiPSysEmitterCtlr::SaveBinary(NiStream& kStream)
{
    NiPSysModifierCtlr::SaveBinary(kStream);

    kStream.SaveLinkID(m_spEmitterActiveInterpolator);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074FFB0 XB1.2.1 0x826493B8 PC1.2 0x009155D0 PC1.1 0x00765320 PC1.0 0x00765410 XB1.0 ?.
bool NiPSysEmitterCtlr::IsEqual(NiObject* pkObject)
{
    if (!NiPSysModifierCtlr::IsEqual(pkObject))
    {
        return false;
    }

    NiPSysEmitterCtlr* pkDest = (NiPSysEmitterCtlr*) pkObject;

    if (!pkDest->m_spEmitterActiveInterpolator->IsEqual(
        m_spEmitterActiveInterpolator))
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00750AE0 XB1.2.1 0x8264A6C8 PC1.2 0x00916100 PC1.1 0x00765CA0 PC1.0 0x00765D90 XB1.0 ?.
void NiPSysEmitterCtlr::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysModifierCtlr::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysEmitterCtlr::ms_RTTI.GetName()));

    if (m_spEmitterActiveInterpolator)
    {
        m_spEmitterActiveInterpolator->GetViewerStrings(pkStrings);
    }
}

// FUNCTION PC1.2.1 0x0074FFE0 XB1.2.1 0x82649798 PC1.2 0x00915600 PC1.1 0x00765350 PC1.0 0x00765440 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074FDE0 XB1.2.1 0x82649268 PC1.2 0x00915400 PC1.1 0x00765110 PC1.0 0x00765200 XB1.0 ?.
NiObject* NiPSysEmitterCtlr::CreateObject()
{
    return new NiPSysEmitterCtlr;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void NiPSysEmitterCtlr::SetTargetData()
{
    // Do nothing here... we don't support this operation.
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (-{; -}; -assert(pkModifier);).
// FUNCTION PC1.2.1 F0x00758250 XB1.2.1 ? PC1.2 F0x0091C0C0 PC1.1 F0x007AB930 PC1.0 F0x007ABAE0 XB1.0 ?.
bool NiPSysEmitterCtlr::InterpTargetIsCorrectType(NiObjectNET* pkTarget) const
{
    if (!NiPSysModifierCtlr::InterpTargetIsCorrectType(pkTarget))
        return false;
    NiPSysModifier* pkModifier = ((NiParticleSystem*) pkTarget)
        ->GetModifierByName(m_pcModifierName);
    return NiIsKindOf(NiPSysEmitter, pkModifier);
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysEmitterCtlr::SetBirthRateInterpolator(NiFloatInterpolator* 
    pkInterpolator)
{
    m_spInterpolator = pkInterpolator;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysEmitterCtlr::SetEmitterActiveInterpolator(
    NiBoolInterpolator* pkInterpolator)
{
    m_spEmitterActiveInterpolator = pkInterpolator;
}
