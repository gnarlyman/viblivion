// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysVortexFieldModifier.h).
#ifndef GAMEBRYO_NIPSYSVORTEXFIELDMODIFIER_H
#define GAMEBRYO_NIPSYSVORTEXFIELDMODIFIER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysFieldModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"

class NiPSysData;

class NiStream;

class NiObject;

class NiCloningProcess;

// Type location src: OR PDB.
// CLASS NiPSysVortexFieldModifier. Name src: EXE
class NiPSysVortexFieldModifier : public NiPSysFieldModifier
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetDirection() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetDirection(const NiPoint3& v);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00753390 XB1.2.1 ? PC1.2 0x009189A0 PC1.1 0x007A6F60 PC1.0 0x007A70B0 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8264E838 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    __declspec(nothrow) NiPSysVortexFieldModifier();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00753380 XB1.2.1 ? PC1.2 0x00918990 PC1.1 0x007A6F50 PC1.0 0x007A70A0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00753790 XB1.2.1 0x8264EA40 PC1.2 0x00918D90 PC1.1 0x007A7330 PC1.0 0x007A7480 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007533D0 XB1.2.1 0x8264E8E0 PC1.2 0x009189E0 PC1.1 0x007A6FB0 PC1.0 0x007A7100 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x007573A0 XB1.2.1 ? PC1.2 F0x0091C9B0 PC1.1 F0x007AAB70 PC1.0 F0x007AAC80 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x00753860 XB1.2.1 ? PC1.2 F0x0091CB70 PC1.1 F0x007AAD20 PC1.0 0x007A74F0 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00753B10 XB1.2.1 0x8264F1B8 PC1.2 0x00919080 PC1.1 0x007A7670 PC1.0 0x007A7790 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name src: EXE. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00753890 XB1.2.1 0x8264EEE8 PC1.2 0x00918E00 PC1.1 0x007A7400 PC1.0 0x007A7520 XB1.0 ?.
    virtual void Update(NiTime fTime, NiPSysData* pkData);
    // FUNCTION PC1.2.1 F0x00752C20 XB1.2.1 ? PC1.2 F0x00918240 PC1.1 F0x007A6AF0 PC1.0 F0x007A6C40 XB1.0 ?.
    virtual ~NiPSysVortexFieldModifier();
    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 F0x00753800 XB1.2.1 ? PC1.2 F0x00919740 PC1.1 0x007A73A0 PC1.0 F0x007A8D00 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00753050 XB1.2.1 ? PC1.2 F0x008E6380 PC1.1 F0x007A8AB0 PC1.0 F0x0075F5C0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);

protected:
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00753280 XB1.2.1 ? PC1.2 0x00918890 PC1.1 0x007A6E70 PC1.0 0x007A6FC0 XB1.0 ?.
    NiPoint3 VortexDirection(NiPoint3& kVortexPos,
        NiPoint3& kDirection, NiPoint3& kParticle);
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00753400 XB1.2.1 ? PC1.2 0x00918A00 PC1.1 0x007A6FD0 PC1.0 0x007A7120 XB1.0 ?.
    void UpdateNoAttenuation(NiTime fTime, NiPSysData* pkData);
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00753610 XB1.2.1 ? PC1.2 0x00918C10 PC1.1 0x007A71B0 PC1.0 0x007A7300 XB1.0 ?.
    void UpdateNoAttenuationNoDist(NiTime fTime, NiPSysData* pkData);

    NiPoint3 m_kDirection;              // 30. Name src: Gamebryo 1.2.2.6

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiPSysVortexFieldModifier* dest, NiCloningProcess& cloning);
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007533F0 XB1.2.1 ? PC1.2 F0x0091A5F0 PC1.1 F0x007AAB60 PC1.0 F0x007AFA40 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
};

#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysVortexFieldModifier.inl"

#endif
