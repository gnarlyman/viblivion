// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiNode.h).
#ifndef GAMEBRYO_NINODE_H
#define GAMEBRYO_NINODE_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include <stddef.h>

class NiCloningProcess;
class NiDynamicEffect;

// CLASS NiNode. Name src: EXE
template <> NiPointer<NiAVObject> NiTArray<NiPointer<NiAVObject> >::RemoveAt(
    unsigned int index);

// Type location src: OR PDB.
class NiNode : public NiAVObject
{
    friend void RunOnPreDisplayOnAllControllers(NiAVObject* apObj);
    friend class BSShaderPPLightingProperty;
    friend class BoltShader;
    friend class PlayerCharacter;
    friend class TESObjectCELL;
    friend class TESWaterSystem;
    friend class Actor;
    friend class Animation;
    friend class BipedAnim;
    friend class InterfaceManager;
    friend class MagicCaster;
    friend class MapMenu;
    friend class ParticleShaderProperty;
    friend class Precipitation;
    friend class Script;
    friend class ShadowSceneNode;
    friend class Stars;
    friend class TES;
    friend class TESNPC;
    friend class TESObjectLAND;
    friend class TESObjectREFR;
    friend class Tile;
    friend class bhkBlendCollisionObject;
    friend class bhkBlendController;
    friend class bhkCharacterController;
public:
    // Deprecated flags (Gamebryo 1.2.2.6 NiNode.h).
    enum
    {
        MAX_POS = 8,
        PICK_OFF = 64
    };
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0070BA70 XB1.2.1 0x825F8510 PC1.2 0x008D71D0 PC1.1 0x00702660 PC1.0 0x007028C0 XB1.0 ?.
    static NiObject* CreateObject();
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0070B780 XB1.2.1 0x825F8100 PC1.2 0x008D6F30 PC1.1 0x007023A0 PC1.0 0x00702600 XB1.0 ?.
    NiNode(UInt32 uiNumChildren = 0);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0070B800 XB1.2.1 ? PC1.2 0x008D6FB0 PC1.1 0x00557B40 PC1.0 0x005581D0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 F0x007616D0 XB1.2.1 ? PC1.2 F0x008FB380 PC1.1 F0x00499B30 PC1.0 F0x004CD130 XB1.0 ?.
    virtual NiNode* IsNode() { return this; }
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0070B980 XB1.2.1 0x825F8418 PC1.2 0x008D70E0 PC1.1 0x00702580 PC1.0 0x007027E0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+SetPickOff(false);).
    // FUNCTION PC1.2.1 0x00709EE0 XB1.2.1 0x825F6EE0 PC1.2 0x008D5630 PC1.1 0x007004A0 PC1.0 0x00700700 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0070B530 XB1.2.1 0x825F8558 PC1.2 0x008D6CE0 PC1.1 0x00702170 PC1.0 0x007023D0 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0070ACF0 XB1.2.1 0x825F7ED0 PC1.2 0x008D64A0 PC1.1 0x007012F0 PC1.0 0x00701550 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0070B6A0 XB1.2.1 0x825F8770 PC1.2 0x008D6E50 PC1.1 0x007022C0 PC1.0 0x00702520 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0070AD70 XB1.2.1 0x825F7FA0 PC1.2 0x008D6520 PC1.1 0x00701360 PC1.0 0x007015C0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0070BAE0 XB1.2.1 0x825F8888 PC1.2 0x008D7240 PC1.1 0x007026C0 PC1.0 0x00702920 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0070BA00 XB1.2.1 0x825F8470 PC1.2 0x008D7160 PC1.1 0x007025F0 PC1.0 0x00702850 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0070A310 XB1.2.1 0x825F7528 PC1.2 0x008D5A60 PC1.1 0x007008B0 PC1.0 0x00700B10 XB1.0 ?.
    virtual void UpdateControllers(NiTime fTime);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0070A9C0 XB1.2.1 0x825F6C40 PC1.2 0x008D6110 PC1.1 0x00700F50 PC1.0 0x007011B0 XB1.0 ?.
    virtual void UpdateNodeBound();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00709F40 XB1.2.1 0x825F68A0 PC1.2 0x008D5690 PC1.1 0x00700500 PC1.0 0x00700760 XB1.0 ?.
    virtual void ApplyTransform(const NiMatrix3& kMat,
        const NiPoint3& kTrn, bool bOnLeft);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0070AC00 XB1.2.1 0x825F7DE0 PC1.2 0x008D63B0 PC1.1 0x00701220 PC1.0 0x00701480 XB1.0 ?.
    virtual NiAVObject* GetObjectByName(const char* pcName);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0070AA20 XB1.2.1 0x825F7BC0 PC1.2 0x008D6170 PC1.1 0x00700FB0 PC1.0 0x00701210 XB1.0 ?.
    virtual void SetSelectiveUpdateFlags(bool& bSelectiveUpdate,
        bool bSelectiveUpdateTransforms, bool& bRigid);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (-NIMETRICS_MAIN_INCREMENTUPDATES; +(void)0).
    // FUNCTION PC1.2.1 0x0070A0D0 XB1.2.1 0x825F71E8 PC1.2 0x008D5820 PC1.1 0x00700660 PC1.0 0x007008C0 XB1.0 ?.
    virtual void UpdateDownwardPass(NiTime fTime, bool bUpdateControllers);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0070A190 XB1.2.1 0x825F7308 PC1.2 0x008D58E0 PC1.1 0x00700720 PC1.0 0x00700980 XB1.0 ?.
    virtual void UpdateSelectedDownwardPass(NiTime fTime);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (-NIMETRICS_MAIN_INCREMENTUPDATES; +(void)0).
    // FUNCTION PC1.2.1 0x0070A280 XB1.2.1 0x825F7458 PC1.2 0x008D59D0 PC1.1 0x00700810 PC1.0 0x00700A70 XB1.0 ?.
    virtual void UpdateRigidDownwardPass(NiTime fTime);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiPropertyStatePtr -> NiPointer<NiPropertyState>).
    // FUNCTION PC1.2.1 0x0070A840 XB1.2.1 0x825F6B70 PC1.2 0x008D5F90 PC1.1 0x00700E10 PC1.0 0x00701070 XB1.0 ?.
    virtual void UpdatePropertiesDownward(NiPropertyState* pkParentState);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiDynamicEffectStatePtr -> NiPointer<NiDynamicEffectState>).
    // FUNCTION PC1.2.1 0x0070A900 XB1.2.1 0x825F7AF8 PC1.2 0x008D6050 PC1.1 0x00700EB0 PC1.0 0x00701110 XB1.0 ?.
    virtual void UpdateEffectsDownward(NiDynamicEffectState* pkParentState);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0070A360 XB1.2.1 0x825F6AA8 PC1.2 0x008D5AB0 PC1.1 0x00700900 PC1.0 0x00700B60 XB1.0 ?.
    virtual void UpdateWorldBound();
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0070AB40 XB1.2.1 0x825F6CD0 PC1.2 0x008D6290 PC1.1 0x007010E0 PC1.0 0x00701340 XB1.0 ?.
    virtual void OnVisible(NiCullingProcess& kCuller);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0070AB90 XB1.2.1 0x825F6D58 PC1.2 0x008D62E0 PC1.1 0x00701140 PC1.0 0x007013A0 XB1.0 ?.
    virtual void PurgeRendererData(NiRenderer* pkRenderer);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0070AF00 XB1.2.1 0x825F8A48 PC1.2 0x008D66B0 PC1.1 0x00701AD0 PC1.0 0x00701D30 XB1.0 ?.
    virtual void AttachChild(NiAVObject* pkChild, bool bFirstAvail);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x0070B120 XB1.2.1 0x825F7040 PC1.2 0x008D68D0 PC1.1 0x00701CE0 PC1.0 0x00701F40 XB1.0 ?.
    virtual NiPointer<NiAVObject> DetachChild(NiAVObject* pkChild);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiAVObjectPtr -> NiPointer<NiAVObject>).
    // FUNCTION PC1.2.1 0x0070B000 XB1.2.1 0x825F6F38 PC1.2 0x008D67B0 PC1.1 0x00701BD0 PC1.0 0x00701E30 XB1.0 ?.
    virtual NiPointer<NiAVObject> DetachChildAt(UInt32 i);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiAVObjectPtr -> NiPointer<NiAVObject>).
    // FUNCTION PC1.2.1 0x0070B250 XB1.2.1 0x825F8B70 PC1.2 0x008D6A00 PC1.1 0x00701E10 PC1.0 0x00702070 XB1.0 ?.
    virtual NiPointer<NiAVObject> SetAt(UInt32 i, NiAVObject* pkChild);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Locals src: OR PDB. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00709EC0 XB1.2.1 0x825F6A50 PC1.2 0x008D5610 PC1.1 0x00700480 PC1.0 0x007006E0 XB1.0 ?.
    virtual void UpdateUpwardPass();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool IsFadeNode();
    // Folded with NiDynamicEffect::AttachAffectedNode in the target.
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00708E40 XB1.2.1 0x825F7D58 PC1.2 F0x008D4560 PC1.1 0x006FE950 PC1.0 0x006FEB50 XB1.0 ?.
    void AttachEffect(NiDynamicEffect* pkEffect);
    // Folded with NiDynamicEffect::DetachAffectedNode in the target.
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0070B930 XB1.2.1 0x825F8390 PC1.2 0x008D4880 PC1.1 0x00702530 PC1.0 0x00702790 XB1.0 ?.
    void DetachEffect(NiDynamicEffect* pkEffect);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00708B80 XB1.2.1 0x825F3410 PC1.2 0x008D6350 PC1.1 0x006FE690 PC1.0 0x006FE890 XB1.0 ?.
    void DetachAllEffects();
protected:
    void CopyEffectListClones(const NiTPointerList<NiDynamicEffect*>* pkEffectList, NiCloningProcess& kCloning);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0070AC60 XB1.2.1 0x825F6DF8 PC1.2 0x008D6410 PC1.1 0x00701270 PC1.0 0x007014D0 XB1.0 ?.
    void CopyMembers(NiNode* pkDest, NiCloningProcess& kCloning);
public:
    // Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiPropertyStatePtr -> NiPointer<NiPropertyState>).
    // FUNCTION PC1.2.1 0x0070A3E0 XB1.2.1 0x825F75A0 PC1.2 0x008D5B30 PC1.1 0x007009A0 PC1.0 0x00700C00 XB1.0 ?.
    NiPointer<NiPropertyState> UpdatePropertiesUpward();
    // Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiDynamicEffectStatePtr -> NiPointer<NiDynamicEffectState>).
    // FUNCTION PC1.2.1 0x0070B400 XB1.2.1 0x825F8290 PC1.2 0x008D6BB0 PC1.1 0x00701FC0 PC1.0 0x00702220 XB1.0 ?.
    NiPointer<NiDynamicEffectState> UpdateEffectsUpward();
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0070A500 XB1.2.1 0x825F76D0 PC1.2 0x008D5C50 PC1.1 0x00700AB0 PC1.0 0x00700D10 XB1.0 ?.
    NiPointer<NiDynamicEffectState> PushLocalEffects(
        NiDynamicEffectState* pkParentState, bool bCopyOnChange);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetChildCount() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetArrayCount() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QPickOff();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPickOff(bool bPickOff);
    // Defined in NiNode.inl.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void RemoveAllChildren();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void CompactChildArray();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00405790 XB1.2.1 ? PC1.2 0x00405750 PC1.1 0x00405040 PC1.0 0x00405090 XB1.0 ?.
    NiAVObject* GetAt(UInt32 index) const;

    // Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0070B810 XB1.2.1 0x825F8188 PC1.2 0x008D6FC0 PC1.1 0x00702420 PC1.0 0x00702680 XB1.0 ?.
    virtual ~NiNode();

    typedef NiTPointerList<NiDynamicEffect*> EffectList;
    typedef NiTListItem<NiDynamicEffect*>* EffectPos;

protected:
    NiTArray<NiPointer<NiAVObject> > m_kChildren; // AC. Name src: Gamebryo 1.2.2.6
    EffectList m_kEffectList;              // BC. Name src: Gamebryo 1.2.2.6
    NiBound m_kBound;                   // CC. Name src: Gamebryo 1.2.2.6
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiTPointerList<NiDynamicEffect *>& GetEffectList() const { return m_kEffectList; }
};

#ifdef XENON
// Xbox: 16-byte NiMatrix3 rows make each NiTransform 0xC bytes larger.
#else
#endif
// Type location src: inferred.
struct NiNodeLayoutCheck
{
    #ifdef XENON
    #else
    #if OBLIVION_VERSION < OBLIVION_1_2_0214  // NiObjectNET carries a 128-byte aligned lock in 1.0 and 1.1
    #else
    #endif
    #endif
    #ifdef XENON
    #else
    #if OBLIVION_VERSION < OBLIVION_1_2_0214  // NiObjectNET carries a 128-byte aligned lock in 1.0 and 1.1
    #else
    #endif
    #endif
    #ifdef XENON
    #else
    #if OBLIVION_VERSION < OBLIVION_1_2_0214  // NiObjectNET carries a 128-byte aligned lock in 1.0 and 1.1
    #else
    #endif
    #endif
};

#if DECOMP_LTCG
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
template <> unsigned int NiTArray<NiPointer<NiNode> >::AddFirstEmpty(const NiPointer<NiNode>& element);
#endif

#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.inl"

#endif
