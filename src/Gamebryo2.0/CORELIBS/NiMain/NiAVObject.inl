// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiAVObject.inl).
// Inline functions of NiAVObject.h; included at the end of it, like Gamebryo's NiAVObject.inl.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiAVObject::SetWorldBound(const NiBound& kBound)
{
    m_kWorldBound = kBound;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiAVObject::IsVisualObject() const
{ 
    return m_kWorldBound.GetRadius() != 0.0f; 
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt16 NiAVObject::GetFlags() const
{
    return m_uFlags;
}

// NiDeclareFlags(unsigned short) bit helpers (Gamebryo NiFlags.h)
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiAVObject::SetBit(bool bVal, UInt16 uMask)
{
    if (bVal)
        m_uFlags |= uMask;
    else
        m_uFlags &= ~uMask;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiAVObject::GetBit(UInt16 uMask) const
{
    return (m_uFlags & uMask) != 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiAVObject::SetSelectiveUpdate(bool bSelectiveUpdate)
{
    SetBit(bSelectiveUpdate, SELECTIVE_UPDATE_MASK);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiAVObject::SetSelectiveUpdateTransforms(bool bSelectiveUpdateTransforms)
{
    SetBit(bSelectiveUpdateTransforms, SELECTIVE_XFORMS_MASK);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiAVObject::SetSelectiveUpdatePropertyControllers(bool bSelectiveUpdatePropertyControllers)
{
    SetBit(bSelectiveUpdatePropertyControllers, SELECTIVE_PROP_CONTROLLER_MASK);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiAVObject::SetSelectiveUpdateRigid(bool bRigid)
{
    SetBit(bRigid, SELECTIVE_RIGID_MASK);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiAVObject::GetSelectiveUpdate() const
{
    return GetBit(SELECTIVE_UPDATE_MASK);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiAVObject::GetSelectiveUpdateTransforms() const
{
    return GetBit(SELECTIVE_XFORMS_MASK);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiAVObject::GetSelectiveUpdatePropertyControllers() const
{
    return GetBit(SELECTIVE_PROP_CONTROLLER_MASK);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiAVObject::GetSelectiveUpdateRigid() const
{
    return GetBit(SELECTIVE_RIGID_MASK);
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiAVObject::GetSortingDisabled() const
{
    return (unsigned char)(m_uFlags >> 6) & 1;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiAVObject::GetAppCulled() const
{
    return GetBit(APP_CULLED_MASK);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00404CD0 XB1.2.1 ? PC1.2 0x00404CE0 PC1.1 0x00404480 PC1.0 0x004043F0 XB1.0 ?.
inline void NiAVObject::SetAppCulled(bool bAppCulled)
{
    SetBit(bAppCulled, APP_CULLED_MASK);
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiAVObject::SetSortObject(bool sort)
{
    SetBit(!sort, DISABLE_SORTING);
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiAVObject::GetSortObject() const
{
    return !GetBit(DISABLE_SORTING);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiAVObject::SetDisplayObject(bool bDisplay)
{
    SetBit(bDisplay, DISPLAY_OBJECT_MASK);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiAVObject::GetDisplayObject() const
{
    return GetBit(DISPLAY_OBJECT_MASK);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiNode* NiAVObject::GetParent()
{
    return m_pkParent;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiNode* NiAVObject::GetParent() const
{
    return m_pkParent;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiAVObject::NiPropertyList& NiAVObject::GetPropertyList()
{
    return m_kPropertyList;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiAVObject::NiPropertyList& NiAVObject::GetPropertyList() const
{
    return m_kPropertyList;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiAVObject::DetachAllProperties()
{
    m_kPropertyList.FreeAllNodes();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiAVObject::DetachParent()
{
    m_pkParent = 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiPoint3& NiAVObject::GetTranslate() const
{
    return m_kLocal.m_Translate;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x004044A0 PC1.0 0x00404410 XB1.0 ?.
inline void NiAVObject::SetTranslate(const NiPoint3& translate)
{
    m_kLocal.m_Translate = translate;
}

// Name src: Gamebryo 2.3. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00404CF0 XB1.2.1 ? PC1.2 0x00404D00 PC1.1 0x004044C0 PC1.0 0x00404430 XB1.0 ?.
inline void NiAVObject::SetTranslate(float x, float y, float z)
{
    m_kLocal.m_Translate = NiPoint3(x, y, z);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiAVObject::SetRotate(const NiMatrix3& rotate)
{
    m_kLocal.m_Rotate = rotate;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiMatrix3& NiAVObject::GetRotate() const
{
    return m_kLocal.m_Rotate;
}

// Rotates the object about a pivot point, then offsets it (NiAVObject.inl).
// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x005B6860 XB1.2.1 0x82333DA8 PC1.2 0x005B6670 PC1.1 0x005A7E70 PC1.0 0x005A8170 XB1.0 ?.
inline void NiAVObject::SetRotateAboutCenter(const NiMatrix3& kRot, const NiPoint3& kCen, const NiPoint3& kTrans)
{
    m_kLocal.m_Rotate = kRot;
    NiPoint3 kSum = kCen + kTrans;
    m_kLocal.m_Translate = kSum - kRot * kCen;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiAVObject::GetScale() const
{
    return m_kLocal.m_fScale;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiAVObject::SetScale(float fScale)
{
    m_kLocal.m_fScale = NiAbs(fScale);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiTransform& NiAVObject::GetLocalTransform() const
{
    return m_kLocal;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiPoint3& NiAVObject::GetWorldTranslate() const
{
    return m_kWorld.m_Translate;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiMatrix3& NiAVObject::GetWorldRotate() const
{
    return m_kWorld.m_Rotate;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiAVObject::GetWorldScale() const
{
    return m_kWorld.m_fScale;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiAVObject::SetWorldTranslate(const NiPoint3& translate)
{
    m_kWorld.m_Translate = translate;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiAVObject::SetWorldRotate(const NiMatrix3& rotate)
{
    m_kWorld.m_Rotate = rotate;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiAVObject::SetWorldScale(float scale)
{
    m_kWorld.m_fScale = scale;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiCollisionObject* NiAVObject::GetCollisionObject() const
{
    return m_spCollisionObject;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiBound& NiAVObject::GetWorldBound() const
{
    return m_kWorldBound;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiTransform& NiAVObject::GetWorldTransform() const
{
    return m_kWorld;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00405680 XB1.2.1 0x8211B700 PC1.2 0x00405640 PC1.1 0x00406AF0 PC1.0 0x00406C20 XB1.0 ?.
inline void NiAVObject::AttachProperty(NiProperty* pkProperty)
{
    if (pkProperty->Type() < 10)
        m_kPropertyList.AddHead(pkProperty);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00435CE0 XB1.2.1 0x821598B8 PC1.2 0x00435B90 PC1.1 0x004329B0 PC1.0 0x00432A60 XB1.0 ?.
inline void NiAVObject::SetCollisionObject(NiCollisionObject* pkCollisionObject)
{
    m_spCollisionObject = pkCollisionObject;

    if (m_spCollisionObject && 
        m_spCollisionObject->GetSceneGraphObject() != this)
        m_spCollisionObject->SetSceneGraphObject(this);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0047C930 XB1.2.1 0x821A8390 PC1.2 0x0047C770 PC1.1 0x004754F0 PC1.0 0x00475580 XB1.0 ?.
inline void NiAVObject::UpdateObjectControllers(NiTime fTime, bool bProperties)
{
    if (bProperties)
    {
        NiTListIterator kPos = m_kPropertyList.GetHeadPos();
        while (kPos)
        {
            NiProperty* pkProperty = m_kPropertyList.GetNext(kPos);
            if (pkProperty && pkProperty->GetControllers())
                pkProperty->Update(fTime);
        }
    }

    NiTimeController* pkControl = GetControllers();
    for (/**/; pkControl; pkControl = pkControl->GetNext())
        pkControl->Update(fTime);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x004A1220 XB1.2.1 0x821CF4E8 PC1.2 0x004A10A0 PC1.1 0x00499450 PC1.0 0x004994E0 XB1.0 ?.
inline void NiAVObject::DetachProperty(NiProperty* pkProperty)
{
    m_kPropertyList.Remove(pkProperty);
}
