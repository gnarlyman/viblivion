// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.inl).
// Inline functions of NiControllerSequence.h; included at the end of it, like Gamebryo's NiControllerSequence.inl.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiControllerSequence::SetName(const char* pcName)
{
    assert(pcName);

    delete[] m_pcName;
    size_t uiLen = strlen(pcName) + 1;
    m_pcName = new char[uiLen];
    NiStrcpy(m_pcName, uiLen, pcName);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiControllerSequence::ResetSequence()
{
    m_fOffset = -NI_INFINITY;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiControllerSequence::SetArrayGrowBy(unsigned int uiArrayGrowBy)
{
    m_uiArrayGrowBy = uiArrayGrowBy;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiControllerSequence::GetInterpInfoAt(unsigned int uiIndex,
    const char*& pcAVObjectName, const char*& pcPropertyType,
    const char*& pcCtlrType, const char*& pcCtlrID,
    const char*& pcInterpolatorID)
{
    assert(uiIndex < m_uiArraySize);
    IDTag& kTag = m_pkIDTagArray[uiIndex];
    pcAVObjectName = kTag.GetAVObjectName();
    pcPropertyType = kTag.GetPropertyType();
    pcCtlrType = kTag.GetCtlrType();
    pcCtlrID = kTag.GetCtlrID();
    pcInterpolatorID = kTag.GetInterpolatorID();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiObjectNET* NiControllerSequence::GetTargetAt(unsigned int uiIndex)
    const
{
    assert(uiIndex < m_uiArraySize);
    if (m_pkInterpArray[uiIndex].m_spInterpCtlr)
    {
        return m_pkInterpArray[uiIndex].m_spInterpCtlr->GetTarget();
    }

    return NULL;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiControllerSequence::GetIDTagCount()
{
    return m_uiArraySize;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiControllerSequence::SetControllerAt(
    NiInterpController* pkInterpCtlr, unsigned int uiIndex)
{
    assert(uiIndex < m_uiArraySize);
    m_pkInterpArray[uiIndex].m_spInterpCtlr = pkInterpCtlr;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiControllerSequence::IDTag::IDTag(NiStringPalette* pkStringPalette,
    const char* pcAVObjectName, const char* pcPropertyType,
    const char* pcCtlrType, const char* pcCtlrID,
    const char* pcInterpolatorID) : m_spStringPalette(pkStringPalette)
{
    ClearValues();
    SetAVObjectName(pcAVObjectName);
    SetPropertyType(pcPropertyType);
    SetCtlrType(pcCtlrType);
    SetCtlrID(pcCtlrID);
    SetInterpolatorID(pcInterpolatorID);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiControllerSequence::SetOwner(NiControllerManager* owner)
{
    if (owner && m_pkOwner)
        return false;
    m_pkOwner = owner;
    return true;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C6370 XB1.2.1 ? PC1.2 0x009610C0 PC1.1 0x00711AA0 PC1.0 0x00711CA0 XB1.0 ?.
inline NiControllerSequence::IDTag::IDTag()
{
    ClearValues();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiControllerSequence::GetEndKeyTime() const
{
    return m_fEndKeyTime;
}

// accessors, but the retail layout has no phase field; bodies assumed to be compatibility stubs.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiControllerSequence::GetPhase() const
{
    return 0.0f;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiControllerSequence::SetPhase(float)
{
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiControllerSequence::TimeDivFreq(float fTime) const
{
    return fTime / m_fFrequency;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiControllerSequence::TimeMultFreq(float fTime) const
{
    return fTime * m_fFrequency;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiControllerSequence::GetEndKeyTimeDivFreq() const
{
    return TimeDivFreq(m_fEndKeyTime);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const char* NiControllerSequence::GetName() const
{
    return m_pcName;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiControllerSequence* NiControllerSequence::GetPartnerSequence()
{
    return m_pkPartnerSequence;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiControllerSequence::AnimState NiControllerSequence::GetState() const
{
    return m_eState;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 NiControllerSequence::GetArraySize() const
{
    return m_uiArraySize;
}

// Name src: Gamebryo 2.6.0.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt8 NiControllerSequence::GetPriority(UInt32 uiIndex)
{
    return uiIndex < m_uiArraySize ? m_pkInterpArray[uiIndex].m_ucPriority : 0xFF;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiControllerSequence::SetPriority(UInt32 uiIndex, UInt8 ucPriority)
{
    if (uiIndex < m_uiArraySize)
        m_pkInterpArray[uiIndex].m_ucPriority = ucPriority;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 NiControllerSequence::GetArrayGrowBy() const
{
    return m_uiArrayGrowBy;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiControllerSequence::GetSequenceWeight() const
{
    return m_fSeqWeight;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiControllerSequence::SetSequenceWeight(float weight)
{
    m_fSeqWeight = weight;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTextKeyExtraData* NiControllerSequence::GetTextKeys() const
{
    return m_spTextKeys;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiControllerSequence::SetTextKeys(NiTextKeyExtraData* keys)
{
    m_spTextKeys = keys;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTimeController::CycleType NiControllerSequence::GetCycleType() const
{
    return m_eCycleType;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiControllerSequence::SetCycleType(NiTimeController::CycleType type)
{
    if (type == NiTimeController::CLAMP || type == NiTimeController::LOOP)
    {
        m_eCycleType = type;
        return true;
    }
    return false;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiControllerSequence::GetFrequency() const
{
    return m_fFrequency;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiControllerSequence::SetFrequency(float frequency)
{
    m_fFrequency = frequency;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiControllerSequence::GetBeginKeyTime() const
{
    return m_fBeginKeyTime;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiControllerSequence::SetBeginKeyTime(float time)
{
    m_fBeginKeyTime = time;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiControllerSequence::SetEndKeyTime(float time)
{
    m_fEndKeyTime = time;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiControllerSequence::GetLength()
{
    return m_fEndKeyTime - m_fBeginKeyTime;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTime NiControllerSequence::GetLastTime() const
{
    return m_fLastTime;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiControllerSequence::GetLastScaledTime() const
{
    return m_fLastScaledTime;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTime NiControllerSequence::GetOffset() const
{
    return m_fOffset;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiControllerSequence::SetOffset(NiTime offset)
{
    m_fOffset = offset;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiInterpolator* NiControllerSequence::GetInterpolatorAt(UInt32 index) const
{
    return m_pkInterpArray[index].m_spInterpolator;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiInterpController* NiControllerSequence::GetControllerAt(UInt32 index) const
{
    return m_pkInterpArray[index].m_spInterpCtlr;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiBlendInterpolator* NiControllerSequence::GetBlendInterpolatorAt(UInt32 index) const
{
    return m_pkInterpArray[index].m_pkBlendInterp;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt8 NiControllerSequence::GetBlendIdxAt(UInt32 index)
{
    return m_pkInterpArray[index].m_ucBlendIdx;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiControllerSequence::IDTag* NiControllerSequence::GetIDTag(UInt32 index)
{
    return &m_pkIDTagArray[index];
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiControllerManager* NiControllerSequence::GetOwner() const
{
    return m_pkOwner;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x0049F4D0 XB1.2.1 0x821CE208 PC1.2 0x0049F350 PC1.1 0x00497A40 PC1.0 0x00497B40 XB1.0 ?.
inline void NiControllerSequence::SetAccumRootName(const char* pcAccumRoot)
{
    delete[] m_pcAccumRoot;
    m_pcAccumRoot = 0;
    if (pcAccumRoot)
    {
        size_t uiLen = strlen(pcAccumRoot) + 1;
        m_pcAccumRoot = new char[uiLen];
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        NiStrcpy(m_pcAccumRoot, uiLen, pcAccumRoot);
#else
        NiStrcpy(m_pcAccumRoot, uiLen, pcAccumRoot);
#endif
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const char* NiControllerSequence::GetAccumRootName() const
{
    return m_pcAccumRoot;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiAVObject* NiControllerSequence::GetAccumRoot() const
{
    return m_pkAccumRoot;
}

// FUNCTION PC1.2.1 0x006C62E0 XB1.2.1 ? PC1.2 0x00961030 PC1.1 0x00711A10 PC1.0 0x00711C10 XB1.0 ?.
inline NiControllerSequence::InterpArrayItem::InterpArrayItem()
    : m_spInterpolator(0), m_spInterpCtlr(0), m_pkBlendInterp(0),
      m_ucBlendIdx(NiBlendInterpolator::INVALID_INDEX), m_ucPriority(0xFF)
{
}

// Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+m_ucPriority=0xFF;).
// FUNCTION PC1.2.1 0x006C6300 XB1.2.1 ? PC1.2 0x00961050 PC1.1 0x00711A30 PC1.0 0x00711C30 XB1.0 ?.
inline void NiControllerSequence::InterpArrayItem::ClearValues()
{
    m_spInterpolator = NULL;
    m_spInterpCtlr = NULL;
    m_pkBlendInterp = NULL;
    m_ucBlendIdx = NiBlendInterpolator::INVALID_INDEX;
    m_ucPriority = 0xFF;
}

