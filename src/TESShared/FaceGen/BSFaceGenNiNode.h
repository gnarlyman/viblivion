// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/FaceGen/BSFaceGenNiNode.h).
#ifndef TESSHARED_BSFACEGENNINODE_H
#define TESSHARED_BSFACEGENNINODE_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"

// Type location src: OR PDB.
// CLASS BSFaceGenNiNode. Name src: EXE
class BSFaceGenNiNode : public NiNode
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetUsingLoResHead(bool a);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetIAmPlayerCharacter(bool a) { bIAmPlayerCharacter = a; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetIAmInDialouge(bool a);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0055CE60 XB1.2.1 0x822B6730 PC1.2 0x0055D380 PC1.1 0x005513E0 PC1.0 0x005519C0 XB1.0 ?.
    NiDeclareRTTI;
    // FUNCTION PC1.2.1 0x0055CD70 XB1.2.1 0x822B4CE8 PC1.2 0x0055D290 PC1.1 0x00551300 PC1.0 0x005518E0 XB1.0 ?.
    BSFaceGenNiNode();
    // Name src: Gamebryo. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0055D8C0 XB1.2.1 0x822B5DA0 PC1.2 0x0055DDD0 PC1.1 0x00551DF0 PC1.0 0x005523B0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
protected:
    // Name src: Gamebryo. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0055CFE0 XB1.2.1 0x822B5E00 PC1.2 0x0055D4F0 PC1.1 0x00551550 PC1.0 0x00551B20 XB1.0 ?.
    void CopyMembers(BSFaceGenNiNode* apDest, NiCloningProcess& arCloning);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0055CEF0 XB1.2.1 0x822BE0B8 PC1.2 0x007E6750 PC1.1 0x00551470 PC1.0 F0x00895BD0 XB1.0 ?.
    virtual BSFaceGenAnimationData* GetAnimationData() const;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0055CF00 XB1.2.1 0x822B6728 PC1.2 0x0055D410 PC1.1 0x00551480 PC1.0 0x00551A50 XB1.0 ?.
    virtual void SetAnimationData(class BSFaceGenAnimationData* apData);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0055CE70 XB1.2.1 0x822B66F0 PC1.2 0x0055D390 PC1.1 0x005513F0 PC1.0 0x005519D0 XB1.0 ?.
    virtual NiMatrix3 GetBaseRotation() const;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0055CC10 XB1.2.1 0x822B4E18 PC1.2 0x0055D130 PC1.1 0x00550E70 PC1.0 0x00551450 XB1.0 ?.
    virtual void SetBaseRotation(NiMatrix3& aRot);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0055CE90 XB1.2.1 0x822B66E8 PC1.2 0x0055D3B0 PC1.1 0x00551410 PC1.0 0x005519F0 XB1.0 ?.
    virtual bool GetAnimationUpdate() const;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0055CEA0 XB1.2.1 0x822B66E0 PC1.2 0x0055D3C0 PC1.1 0x00551420 PC1.0 0x00551A00 XB1.0 ?.
    virtual void SetAnimationUpdate(bool value);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0055CEB0 XB1.2.1 0x822B66D8 PC1.2 0x0055D3D0 PC1.1 0x00551430 PC1.0 0x00551A10 XB1.0 ?.
    virtual bool GetApplyRotToParent() const;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0055CEC0 XB1.2.1 0x822B66D0 PC1.2 0x0055D3E0 PC1.1 0x00551440 PC1.0 0x00551A20 XB1.0 ?.
    virtual void SetApplyRotToParent(bool value);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0055CED0 XB1.2.1 0x822B66C8 PC1.2 0x0055D3F0 PC1.1 0x00551450 PC1.0 0x00551A30 XB1.0 ?.
    virtual bool GetFixedNormals() const;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0055CEE0 XB1.2.1 0x822B66C0 PC1.2 0x0055D400 PC1.1 0x00551460 PC1.0 0x00551A40 XB1.0 ?.
    virtual void SetFixedNormals(bool value);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0055D090 XB1.2.1 0x822B65C8 PC1.2 0x0055D5A0 PC1.1 0x005515F0 PC1.0 0x00551BC0 XB1.0 ?.
    virtual void FixSkinInstances(NiNode* apRoot, bool abWarnOnFail);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0055D4C0 XB1.2.1 0x822B5880 PC1.2 0x0055D9D0 PC1.1 0x00551A10 PC1.0 0x00551FD0 XB1.0 ?.
    virtual void UpdateDownwardPass(NiTime afTime, bool abUpdateControllers);
    // Swaps between the hi- and lo-res head by camera distance; 0/1 forces one.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0055CC60 XB1.2.1 0x822B5798 PC1.2 0x0055D180 PC1.1 0x00551220 PC1.0 0x00551800 XB1.0 ?.
    void CheckLOD(BS_FACEGEN_LOD aiForceLOD);
    // Applies the active expression morphs to a geometry.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0055C850 XB1.2.1 0x822B4E80 PC1.2 0x0055CD70 PC1.1 0x00550EC0 PC1.0 0x005514A0 XB1.0 ?.
    void ApplyFacialExpressions(struct FaceGenUpdateData& arData);
    // Applies the active modifier morphs to a geometry; paired modifiers are split by sign.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0055C900 XB1.2.1 0x822B4F88 PC1.2 0x0055CE20 PC1.1 0x00550F60 PC1.0 0x00551540 XB1.0 ?.
    void ApplyFacialModifiers(struct FaceGenUpdateData& arObjData);
    // Applies the active phoneme morphs to a geometry.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0055CAA0 XB1.2.1 0x822B5200 PC1.2 0x0055CFC0 PC1.1 0x005510F0 PC1.0 0x005516D0 XB1.0 ?.
    void ApplyFacialPhonemes(struct FaceGenUpdateData& arData);
    // Applies the first custom morph to a geometry.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0055CB50 XB1.2.1 0x822B5308 PC1.2 0x0055D070 PC1.1 0x00551190 PC1.0 0x00551770 XB1.0 ?.
    void ApplyFacialCustomMorphs(struct FaceGenUpdateData& arData);
    // Applies the face morphs to every child geometry.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0055D1B0 XB1.2.1 0x822B53F8 PC1.2 0x0055D6C0 PC1.1 0x00551710 PC1.0 0x00551CE0 XB1.0 ?.
    void UpdateAllChildrenMorphData(bool abChanged);
    // FUNCTION PC1.2.1 0x0055CF50 XB1.2.1 ? PC1.2 0x0055D460 PC1.1 0x005514D0 PC1.0 0x00551AA0 XB1.0 ?.
    virtual ~BSFaceGenNiNode();
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0055D940 XB1.2.1 0x822B5ED8 PC1.2 0x0055DE50 PC1.1 0x00551E60 PC1.0 0x00552420 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);

protected:
    NiPointer<BSFaceGenAnimationData> spAnimationData; // DC. Name src: OR PDB
    NiMatrix3 BaseRotation;            // E0. Name src: OR PDB
    bool bForceBaseMorph;                       // 104 forces a mesh refresh. Name src: OR PDB
    bool bFixedNormals;                       // 105. Name src: OR PDB
    bool bAnimationUpdate;                       // 106. Name src: OR PDB
    bool bRotatedLastUpdate;                       // 107 set when the base rotation changes. Name src: OR PDB
    bool bApplyRotationToParent;                       // 108. Name src: OR PDB
public:
    UInt8 pad109[0x3];                  // 109. Name src: inferred
protected:
    NiTime fLastTime;                   // 10C. Name src: OR PDB
    bool bUsingLoResHead;               // 110. Name src: OR PDB
    bool bIAmPlayerCharacter;           // 111. Name src: OR PDB
    bool bIAmInDialouge;                // 112. Name src: OR PDB
public:
    UInt8 pad113[0x1];                  // 113. Name src: inferred
    class Actor* pActor;                // 114. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetIAmPlayerCharacter() { return bIAmPlayerCharacter; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetUsingLoResHead() { return bUsingLoResHead; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetIAmInDialouge() { return bIAmInDialouge; }
};

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0055CF00 XB1.2.1 0x822B6728 PC1.2 0x0055D410 PC1.1 0x00551480 PC1.0 0x00551A50 XB1.0 ?.
inline void BSFaceGenNiNode::SetAnimationData(BSFaceGenAnimationData* apData)
{
    spAnimationData = apData;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0055CE70 XB1.2.1 0x822B66F0 PC1.2 0x0055D390 PC1.1 0x005513F0 PC1.0 0x005519D0 XB1.0 ?.
inline NiMatrix3 BSFaceGenNiNode::GetBaseRotation() const
{
    return BaseRotation;
}

extern UInt32 iCurrentFaceGenTime;
extern UInt32 iLastFaceGenTime;

#endif
