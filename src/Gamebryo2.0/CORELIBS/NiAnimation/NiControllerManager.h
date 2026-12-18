// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h).
#ifndef GAMEBRYO_NICONTROLLERMANAGER_H
#define GAMEBRYO_NICONTROLLERMANAGER_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendTransformInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include <stddef.h>
#include "OblivionVersion.h"

class NiAVObject;
class NiAVObjectPalette;
class NiCloningProcess;

// Gamebryo's sequence owner/controller.  This declaration recovers the
// retail 0x80-byte layout; transition helpers remain on NiControllerSequence
// and can be promoted independently without exposing offsets here.
// Type location src: OR PDB.
// CLASS NiControllerManager. Name src: EXE
class NiControllerManager : public NiTimeController
{
    friend float FindTimeForNoteKey(NiNode* pObject, const char* pcSequenceName, const char* pcKeyName);
    friend class TESObjectREFR;
    friend class Animation;
    friend class BSDoorHavokController;
    friend class BSTempEffectParticle;
    friend class MagicBallProjectile;
    friend class MagicFogProjectile;
    friend class Main;
    friend class NiControllerSequence;
    friend class NiTreeCtrl;
    friend class Script;
    friend class Tile3D;
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006C5BB0 XB1.2.1 0x8266EB30 PC1.2 0x00960990 PC1.1 0x00704A20 PC1.0 0x00704C70 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // FUNCTION PC1.2.1 0x006C5520 XB1.2.1 0x8266E628 PC1.2 0x00960300 PC1.1 0x007043C0 PC1.0 0x00704610 XB1.0 ?.
    NiControllerManager();
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006C5610 XB1.2.1 0x8266E720 PC1.2 0x009603F0 PC1.1 0x00704480 PC1.0 0x007046D0 XB1.0 ?.
    NiControllerManager(NiAVObject* pkTarget, bool bCumulativeAnimations = false);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006C5230 XB1.2.1 ? PC1.2 0x009601F0 PC1.1 0x00703C10 PC1.0 0x00703E70 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006C5CC0 XB1.2.1 0x8266F1F0 PC1.2 0x00960AA0 PC1.1 0x00704B10 PC1.0 0x00704D60 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006C4E50 XB1.2.1 0x8266E580 PC1.2 0x0095FF60 PC1.1 0x00704030 PC1.0 0x00704290 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (-NIVERIFY).
    // FUNCTION PC1.2.1 0x006C5C20 XB1.2.1 0x8266F110 PC1.2 0x00960A00 PC1.1 0x00704A80 PC1.0 0x00704CD0 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006C5AB0 XB1.2.1 0x8266EA38 PC1.2 0x00960890 PC1.1 0x00704930 PC1.0 0x00704B80 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006C4DA0 XB1.2.1 0x8266E498 PC1.2 0x0095FEB0 PC1.1 0x00703F90 PC1.0 0x007041F0 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006C42B0 XB1.2.1 0x8266DBA8 PC1.2 0x0095F370 PC1.1 0x00702F30 PC1.0 0x00703190 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006C4C20 XB1.2.1 0x8266E820 PC1.2 0x0095FD30 PC1.1 0x00703E30 PC1.0 0x00704090 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiAVObject::IsKindOf; +&; +::ms_RTTI).
    // FUNCTION PC1.2.1 0x006C4260 XB1.2.1 0x8266DB48 PC1.2 0x0095F320 PC1.1 0x00702EF0 PC1.0 0x00703150 XB1.0 ?.
    virtual void PostLinkObject(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006C4200 XB1.2.1 0x8266DA00 PC1.2 0x0095F2C0 PC1.1 0x00702E90 PC1.0 0x007030F0 XB1.0 ?.
    virtual void Update(NiTime fTime);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual void Start(NiTime fTime);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual void Start();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void Stop();
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetTarget(NiObjectNET* pkTarget);
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x008B8350 XB1.2.1 ? PC1.2 F0x0097C950 PC1.1 F0x00729940 PC1.0 F0x007796E0 XB1.0 ?.
    virtual bool TargetIsRequiredType() const;
public:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006C5120 XB1.2.1 0x8266E0E8 PC1.2 0x009600E0 PC1.1 0x00703B10 PC1.0 0x00703D70 XB1.0 ?.
    virtual ~NiControllerManager();

protected:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (-NIVERIFY).
    // FUNCTION PC1.2.1 0x006C5A10 XB1.2.1 0x8266F058 PC1.2 0x009607F0 PC1.1 0x00704890 PC1.0 0x00704AE0 XB1.0 ?.
    void CopyMembers(NiControllerManager* destination, NiCloningProcess& cloning);
public:
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006C5760 XB1.2.1 0x8266EC90 PC1.2 0x00960540 PC1.1 0x007045C0 PC1.0 0x00704810 XB1.0 ?.
    bool AddSequence(NiControllerSequence* pkSequence, const char* pcName = 0,
        bool bStoreTargets = true);
    NiPointer<NiControllerSequence> RemoveSequence(const char* pcName);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006C4A10 XB1.2.1 0x8266E1E8 PC1.2 0x0095FB20 PC1.1 0x00703C20 PC1.0 0x00703E80 XB1.0 ?.
    NiPointer<NiControllerSequence> RemoveSequence(NiControllerSequence* pkSequence);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x004715A0 XB1.2.1 ? PC1.2 0x004714B0 PC1.1 0x0046A430 PC1.0 0x0046A4C0 XB1.0 ?.
    NiControllerSequence* GetSequenceByName(const char* kName);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiControllerSequence* GetSequenceAt(UInt32 index);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006C4480 XB1.2.1 0x8266DCE0 PC1.2 0x0095F540 PC1.1 0x00703120 PC1.0 0x00703380 XB1.0 ?.
    bool StopTransSourceSequence(float fEaseOutTime);
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x004715C0 XB1.2.1 0x821A2940 PC1.2 0x004714D0 PC1.1 0x0046A450 PC1.0 0x0046A4E0 XB1.0 ?.
    void DeactivateAll(float fEaseOutTime = 0.0f);
    bool DeactivateSequence(const char* pcSequenceName, float fEaseOutTime = 0.0f);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00470B50 XB1.2.1 ? PC1.2 0x00470A40 PC1.1 - PC1.0 - XB1.0 ?.
    bool DeactivateSequence(NiControllerSequence* pkSequence, float fEaseOutTime = 0.0f);
    bool ActivateSequence(const char* pcSequenceName, int iPriority = 0, bool bStartOver = false, float fWeight = 1.0f, float fEaseInTime = 0.0f, NiControllerSequence* pkTimeSyncSeq = 0);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00470B20 XB1.2.1 ? PC1.2 0x00470A10 PC1.1 - PC1.0 - XB1.0 ?.
    bool ActivateSequence(NiControllerSequence* pkSequence, int iPriority = 0, bool bStartOver = false, float fWeight = 1.0f, float fEaseInTime = 0.0f, NiControllerSequence* pkTimeSyncSeq = 0);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool BlendFromSequence(NiControllerSequence* source, NiControllerSequence* dest, float duration, const char* destTextKey, int priority = 0, float sourceWeight = 1.0f, float destWeight = 1.0f, NiControllerSequence* timeSyncSequence = 0);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool BlendFromSequence(NiControllerSequence* source, NiControllerSequence* dest, float duration, float destFrame = 0.0f, int priority = 0, float sourceWeight = 1.0f, float destWeight = 1.0f, NiControllerSequence* timeSyncSequence = 0);
    // Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006C4BD0 XB1.2.1 0x8266E428 PC1.2 0x0095FCE0 PC1.1 0x00703DE0 PC1.0 0x00704040 XB1.0 ?.
    void RemoveAllSequences();
    // Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00471600 XB1.2.1 0x821A28E8 PC1.2 0x00471510 PC1.1 0x0046A480 PC1.0 0x0046A510 XB1.0 ?.
    NiAVObject* GetAccumRoot() const;
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006C4390 XB1.2.1 0x8266DD50 PC1.2 0x0095F450 PC1.1 0x00703030 PC1.0 0x00703290 XB1.0 ?.
    NiControllerSequence* FindControllerSequence(NiInterpolator* apInterpolator,
        bool abActiveOnly);
    // Name & locals src: Gamebryo 1.2.2.6. Args src: OR PDB. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; NIASSERT -> assert; true -> false; true -> false).
    // FUNCTION PC1.2.1 0x006C4000 XB1.2.1 0x8266DAB0 PC1.2 0x0095F0D0 PC1.1 0x00702CD0 PC1.0 0x00702F30 XB1.0 ?.
    bool CrossFade(NiControllerSequence* pkSourceSequence, NiControllerSequence* pkDestSequence,
        float fDuration, int iPriority = 0, bool bStartOver = false, float fWeight = 1.0f,
        NiControllerSequence* pkTimeSyncSeq = 0);
    bool Morph(const char* pcSourceSequenceName, const char* pcDestSequenceName, float fDuration, int iPriority = 0,
        float fSourceWeight = 1.0f, float fDestWeight = 1.0f);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006C4060 XB1.2.1 ? PC1.2 0x0095F130 PC1.1 0x00702D20 PC1.0 0x00702F80 XB1.0 ?.
    bool Morph(NiControllerSequence* pkSourceSequence, NiControllerSequence* pkDestSequence,
        float fDuration, int iPriority = 0, float fSourceWeight = 1.0f, float fDestWeight = 1.0f);
protected:
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006C5860 XB1.2.1 0x8266EDD8 PC1.2 0x00960640 PC1.1 0x007046B0 PC1.0 0x00704900 XB1.0 ?.
    NiControllerSequence* CreateTempBlendSequence(
        NiControllerSequence* pkSequence,
        NiControllerSequence* pkSequenceToSynchronize);
public:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006C5C70 XB1.2.1 0x8266F178 PC1.2 0x00960A50 PC1.1 0x00704AD0 PC1.0 0x00704D20 XB1.0 ?.
    bool BlendFromPose(NiControllerSequence* pkSequence, float fDestFrame,
        float fDuration, int iPriority,
        NiControllerSequence* pkSequenceToSynchronize);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetSequenceCount() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiAVObjectPalette* GetObjectPalette() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetCumulativeAnimations() const;
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void NotifySequenceActivate(NiControllerSequence* apSequence);

    NiTArray<NiPointer<NiControllerSequence> > m_kSequenceArray; // 3C. Name src: Gamebryo 1.2.2.6
    NiTSet<NiControllerSequence*> m_kActiveSequences;            // 4C. Name src: OR PDB
    NiTStringPointerMap<NiControllerSequence*> m_kStringMap;                      // 58. Name src: OR PDB
    bool m_bCumulative;                                          // 6C. Name src: Gamebryo 1.2.2.6
    NiTSet<NiPointer<NiControllerSequence> > m_kTempBlendSeqs;   // 70. Name src: Gamebryo 1.2.2.6
    NiPointer<NiAVObjectPalette> m_spObjectPalette;               // 7C. Name src: Gamebryo 1.2.2.6

};

// Type location src: inferred.
struct NiControllerManagerLayoutCheck
{
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiControllerSequence* NiControllerManager::GetSequenceAt(UInt32 index)
{
    return index < m_kSequenceArray.GetSize() ?
        m_kSequenceArray.GetAt(index).GetPointer() : 0;
}

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.inl"

#endif
