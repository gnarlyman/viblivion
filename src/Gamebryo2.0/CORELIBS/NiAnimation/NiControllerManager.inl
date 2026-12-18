// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.inl).
// Inline functions of NiControllerManager.h; included at its end, like Gamebryo's NiControllerManager.inl.

// Gamebryo NiControllerManager.h: empty Start/Stop/SetTarget overrides
// (Start() adds the trailing vtable slot) and TargetIsRequiredType.
// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiControllerManager::Start(NiTime fTime)
{
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiControllerManager::Start()
{
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
inline void NiControllerManager::Stop()
{
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
inline void NiControllerManager::SetTarget(NiObjectNET* pkTarget)
{
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00470B50 XB1.2.1 ? PC1.2 0x00470A40 PC1.1 - PC1.0 - XB1.0 ?.
inline bool NiControllerManager::DeactivateSequence(NiControllerSequence* pkSequence, float fEaseOutTime)
{
    return pkSequence->Deactivate(fEaseOutTime, false);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x004715A0 XB1.2.1 ? PC1.2 0x004714B0 PC1.1 0x0046A430 PC1.0 0x0046A4C0 XB1.0 ?.
inline NiControllerSequence* NiControllerManager::GetSequenceByName(const char* pcName)
{
    NiControllerSequence* pkSequence;
    if (m_kStringMap.GetAt(pcName, pkSequence))
        return pkSequence;
    return 0;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00470B20 XB1.2.1 ? PC1.2 0x00470A10 PC1.1 - PC1.0 - XB1.0 ?.
inline bool NiControllerManager::ActivateSequence(NiControllerSequence* pkSequence, int iPriority, bool bStartOver, float fWeight, float fEaseInTime, NiControllerSequence* pkTimeSyncSeq)
{
    return pkSequence->Activate((char)iPriority, bStartOver, fWeight, fEaseInTime, pkTimeSyncSeq, false);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiControllerManager::BlendFromSequence(NiControllerSequence* source, NiControllerSequence* dest, float duration, const char* destTextKey, int priority, float sourceWeight, float destWeight, NiControllerSequence* timeSyncSequence)
{
    return source->StartBlend(dest, duration, destTextKey, priority, sourceWeight, destWeight,
        timeSyncSequence);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiControllerManager::BlendFromSequence(NiControllerSequence* source, NiControllerSequence* dest, float duration, float destFrame, int priority, float sourceWeight, float destWeight, NiControllerSequence* timeSyncSequence)
{
    return source->StartBlend(dest, duration, destFrame, priority, sourceWeight, destWeight,
        timeSyncSequence);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 NiControllerManager::GetSequenceCount() const
{
    return m_kSequenceArray.GetSize();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiAVObjectPalette* NiControllerManager::GetObjectPalette() const
{
    return m_spObjectPalette;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiControllerManager::GetCumulativeAnimations() const
{
    return m_bCumulative;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiControllerManager::NotifySequenceActivate(NiControllerSequence* apSequence)
{
    m_kActiveSequences.AddUnique(apSequence);
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x004715C0 XB1.2.1 0x821A2940 PC1.2 0x004714D0 PC1.1 0x0046A450 PC1.0 0x0046A4E0 XB1.0 ?.
inline void NiControllerManager::DeactivateAll(float fEaseOutTime)
{
    for (unsigned int ui = 0; ui < m_kActiveSequences.GetSize(); ui++)
        m_kActiveSequences.GetAt(ui)->Deactivate(fEaseOutTime, false);
}

// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x00471600 XB1.2.1 0x821A28E8 PC1.2 0x00471510 PC1.1 0x0046A480 PC1.0 0x0046A510 XB1.0 ?.
inline NiAVObject* NiControllerManager::GetAccumRoot() const
{
    if (m_bCumulative)
    {
        for (UInt32 I = 0; I < m_kSequenceArray.GetSize(); ++I)
        {
            if (m_kSequenceArray.GetAt(I))
                return m_kSequenceArray.GetAt(I)->GetAccumRoot();
        }
    }
    return 0;
}
