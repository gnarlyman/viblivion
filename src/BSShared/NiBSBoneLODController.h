// File src: OR PDB (W:/Altar/Oblivion/Sources/BSShared/NiBSBoneLODController.h).
#ifndef GAMEBRYO_NIBSBONELODCONTROLLER_H
#define GAMEBRYO_NIBSBONELODCONTROLLER_H
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
class NiNode;
// Type location src: OR PDB.
// CLASS NiBSBoneLODController. Name src: EXE
class NiBSBoneLODController : public NiTimeController
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006FD6E0 XB1.2.1 0x825AA3A0 PC1.2 0x007B63B0 PC1.1 0x0076F640 PC1.0 0x0076F9B0 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void InitLoaders();
    // FUNCTION PC1.2.1 0x006FD530 XB1.2.1 0x825A9F50 PC1.2 0x007B6200 PC1.1 0x0076F490 PC1.0 0x0076F810 XB1.0 ?.
    NiBSBoneLODController();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006FD5A0 XB1.2.1 0x825A9FC0 PC1.2 0x007B6270 PC1.1 0x0076F4F0 PC1.0 0x0076F870 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006FD660 XB1.2.1 0x825AA0C8 PC1.2 0x007B6330 PC1.1 0x0076F5C0 PC1.0 0x0076F940 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
protected:
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 0x0076F770 XB1.0 ?.
    void CopyMembers(NiBSBoneLODController* pkDest, NiCloningProcess& arCloneData);
public:
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006FDC30 XB1.2.1 0x825AA550 PC1.2 0x007B6900 PC1.1 0x0076FBC0 PC1.0 0x0076FED0 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FD750 XB1.2.1 0x825A9D58 PC1.2 0x007B6420 PC1.1 0x0076F6A0 PC1.0 0x0076FA10 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FD510 XB1.2.1 0x825A9B30 PC1.2 0x007B6190 PC1.1 0x0076F420 PC1.0 0x0076F7A0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FDB00 XB1.2.1 0x825AA3E8 PC1.2 0x007B67D0 PC1.1 0x0076FAA0 PC1.0 0x0076FE10 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FD7E0 XB1.2.1 0x825A9E38 PC1.2 0x007B64B0 PC1.1 0x0076F740 PC1.0 0x0076FAB0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FDE00 XB1.2.1 0x825AA760 PC1.2 0x007B6AD0 PC1.1 0x0076FD80 PC1.0 0x00770040 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
protected:
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006FD910 XB1.2.1 0x825AA128 PC1.2 0x007B65E0 PC1.1 0x0076F870 PC1.0 0x0076FBE0 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& arCloneData);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006FD7B0 XB1.2.1 0x825A9DF8 PC1.2 0x007B6480 PC1.1 0x0076F710 PC1.0 0x0076FA80 XB1.0 ?.
    virtual void PostLinkObject(NiStream& kStream);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void Update(NiTime fTime) {}
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006FD5B0 XB1.2.1 0x825A9FD0 PC1.2 0x007B6280 PC1.1 0x0076F500 PC1.0 0x0076F880 XB1.0 ?.
    virtual bool TargetIsRequiredType() const;
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0076FE70 PC1.0 0x00770130 XB1.0 ?.
    virtual ~NiBSBoneLODController();
    // Vtable slot 29 after TargetIsRequiredType; returns false.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool CanBeExtracted() const { return false; }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FD5D0 XB1.2.1 0x825A9C60 PC1.2 0x007B62A0 PC1.1 0x0076F520 PC1.0 0x0076F8A0 XB1.0 ?.
    bool SetBoneLOD(SInt32 iLOD);
protected:
    // Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006FD8B0 XB1.2.1 0x825AA020 PC1.2 0x007B6580 PC1.1 0x0076F810 PC1.0 0x0076FB80 XB1.0 ?.
    void CleanUp();
    SInt32 m_iLOD;  // Name src: OR PDB
    UInt32 m_uiNumLODs;  // Name src: OR PDB
    NiTArray<NiTSet<NiNode*>*> m_kBoneArray;  // Name src: OR PDB
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetNumberOfBoneLODs() const { return m_uiNumLODs; }
};
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBSBoneLODController::InitLoaders()
{
    NiStream::RegisterLoader("NiBSBoneLODController", CreateObject);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006FD5B0 XB1.2.1 0x825A9FD0 PC1.2 0x007B6280 PC1.1 0x0076F500 PC1.0 0x0076F880 XB1.0 ?.
inline bool NiBSBoneLODController::TargetIsRequiredType() const
{
    return m_pTarget && m_pTarget->IsNode() ? true : false;
}

#endif
