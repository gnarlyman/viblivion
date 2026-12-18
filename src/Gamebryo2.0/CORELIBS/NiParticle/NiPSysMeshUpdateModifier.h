// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysMeshUpdateModifier.h).
#ifndef GAMEBRYO_NIPSYSMESHUPDATEMODIFIER_H
#define GAMEBRYO_NIPSYSMESHUPDATEMODIFIER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"
#if DECOMP_LTCG
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#endif

// Type location src: OR PDB.
// CLASS NiPSysMeshUpdateModifier. Name src: EXE
class NiPSysMeshUpdateModifier : public NiPSysModifier
{
    friend class Precipitation;
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074DBD0 XB1.2.1 0x82641E00 PC1.2 0x009130B0 PC1.1 0x00763030 PC1.0 0x00763160 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    __declspec(nothrow) NiPSysMeshUpdateModifier();
public:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiAVObjectPtr -> NiPointer<NiAVObject>).
    // FUNCTION PC1.2.1 0x0074D8C0 XB1.2.1 0x82642238 PC1.2 0x00912DA0 PC1.1 0x00762D40 PC1.0 0x00762E70 XB1.0 ?.
    NiPointer<NiAVObject> SetMeshAt(unsigned int uiIndex, NiAVObject* pkMesh);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0074D9D0 XB1.2.1 ? PC1.2 0x00912EB0 PC1.1 0x00762E40 PC1.0 0x00762F70 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074DDE0 XB1.2.1 0x82642868 PC1.2 0x009132C0 PC1.1 0x00763230 PC1.0 0x00763360 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (ORDER_POSTPOSUPDATE -> 0x1964).
    // FUNCTION PC1.2.1 0x0074D520 XB1.2.1 0x826419A0 PC1.2 0x00912A00 PC1.1 0x007629D0 PC1.0 0x00762B00 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074DC20 XB1.2.1 0x82641E78 PC1.2 0x00913100 PC1.1 0x00763080 PC1.0 0x007631B0 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074D6C0 XB1.2.1 0x82641A58 PC1.2 0x00912BA0 PC1.1 0x00762B50 PC1.0 0x00762C80 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074DCB0 XB1.2.1 0x82641F60 PC1.2 0x00913190 PC1.1 0x00763110 PC1.0 0x00763240 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074D710 XB1.2.1 0x82641FF8 PC1.2 0x00912BF0 PC1.1 0x00762BA0 PC1.0 0x00762CD0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0074DE50 XB1.2.1 0x826427F0 PC1.2 0x00913330 PC1.1 0x007632A0 PC1.0 0x007633D0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074D680 XB1.2.1 0x826419E8 PC1.2 0x00912B60 PC1.1 0x00762B10 PC1.0 0x00762C40 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0074DD20 XB1.2.1 0x82642748 PC1.2 0x00913200 PC1.1 0x00763180 PC1.0 0x007632B0 XB1.0 ?.
    virtual void PostLinkObject(NiStream& kStream);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0074D550 XB1.2.1 ? PC1.2 0x00912A30 PC1.1 0x00762A00 PC1.0 0x00762B30 XB1.0 ?.
    virtual void Update(NiTime fTime, NiPSysData* pkData);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0074D9E0 XB1.2.1 0x826424C8 PC1.2 0x00912EC0 PC1.1 0x00762E50 PC1.0 0x00762F80 XB1.0 ?.
    virtual void Initialize(NiPSysData* pkData, UInt16 usNewParticle);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetMeshCount() const { return m_kMeshes.GetSize(); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiAVObject* GetMeshAt(UInt32 index) const
    {
        if (index < GetMeshCount())
            return m_kMeshes.GetAt(index).m_pObject;
        return 0;
    }

protected:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074DB50 XB1.2.1 0x82642678 PC1.2 0x00913030 PC1.1 0x00762FC0 PC1.0 0x007630F0 XB1.0 ?.
    void CopyMembers(NiPSysMeshUpdateModifier* dest,
        NiCloningProcess& cloning);

    NiTArray<NiPointer<NiAVObject> > m_kMeshes; // 18. Name src: Gamebryo 1.2.2.6
};

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiAVObjectPtr -> NiPointer<NiAVObject>).
// FUNCTION PC1.2.1 0x0074D8C0 XB1.2.1 0x82642238 PC1.2 0x00912DA0 PC1.1 0x00762D40 PC1.0 0x00762E70 XB1.0 ?.
inline NiPointer<NiAVObject> NiPSysMeshUpdateModifier::SetMeshAt(
    unsigned int uiIndex, NiAVObject* pkMesh)
{
    if (uiIndex < m_kMeshes.GetSize())
    {
        NiPointer<NiAVObject> spFormerMesh = m_kMeshes.GetAt(uiIndex);
        m_kMeshes.SetAt(uiIndex, pkMesh);
        return spFormerMesh;
    }

    m_kMeshes.SetAtGrow(uiIndex, pkMesh);
    return NULL;
}

#endif
