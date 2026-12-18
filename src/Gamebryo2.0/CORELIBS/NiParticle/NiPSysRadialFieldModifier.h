// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysRadialFieldModifier.h).
#ifndef GAMEBRYO_NIPSYSRADIALFIELDMODIFIER_H
#define GAMEBRYO_NIPSYSRADIALFIELDMODIFIER_H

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
// CLASS NiPSysRadialFieldModifier. Name src: EXE
class NiPSysRadialFieldModifier : public NiPSysFieldModifier
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetRadialType() const { return m_fRadialType; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRadialType(float v) { m_fRadialType = v; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00754FE0 XB1.2.1 0x82650980 PC1.2 0x0091A5C0 PC1.1 0x007A8A80 PC1.0 0x007A8AF0 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    __declspec(nothrow) NiPSysRadialFieldModifier();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00754FD0 XB1.2.1 0x82650A20 PC1.2 0x0091A5B0 PC1.1 0x007A8A70 PC1.0 0x007A8AE0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00755180 XB1.2.1 0x82650A30 PC1.2 0x0091A770 PC1.1 0x007A8C40 PC1.0 0x007A8CA0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007554D0 XB1.2.1 0x82650BE0 PC1.2 0x0091AAC0 PC1.1 0x007A8F60 PC1.0 0x007A9020 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00755510 XB1.2.1 ? PC1.2 0x0091AB00 PC1.1 F0x007A7FB0 PC1.0 F0x007A8100 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00755010 XB1.2.1 0x826509F0 PC1.2 0x0091A600 PC1.1 0x007A8AC0 PC1.0 0x007A8B20 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00755550 XB1.2.1 0x82650F30 PC1.2 0x0091AB40 PC1.1 0x007A8FA0 PC1.0 0x007A9060 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name src: EXE. Args src: OR PDB. Locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+const; +&).
    // FUNCTION PC1.2.1 0x007551D0 XB1.2.1 0x82650CA0 PC1.2 0x0091A7C0 PC1.1 0x007A8CA0 PC1.0 0x007A8D60 XB1.0 ?.
    virtual void Update(NiTime fTime, NiPSysData* pkData);
    // FUNCTION PC1.2.1 F0x00752C20 XB1.2.1 ? PC1.2 F0x00918240 PC1.1 F0x007A6AF0 PC1.0 F0x007A6C40 XB1.0 ?.
    virtual ~NiPSysRadialFieldModifier();
    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 F0x00753800 XB1.2.1 ? PC1.2 F0x00919740 PC1.1 F0x007A73A0 PC1.0 0x007A8D00 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x007533F0 XB1.2.1 ? PC1.2 0x0091A5F0 PC1.1 F0x007AAB60 PC1.0 F0x007AFA40 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00753050 XB1.2.1 ? PC1.2 F0x008E6380 PC1.1 0x007A8AB0 PC1.0 F0x0075F5C0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);

protected:
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00755030 XB1.2.1 0x82650A98 PC1.2 0x0091A620 PC1.1 0x007A8AE0 PC1.0 0x007A8B40 XB1.0 ?.
    void UpdateNoAttenuationNoDirNoDist(NiTime fTime, NiPSysData* pkData);

    float m_fRadialType;                // 30. Name src: Gamebryo 1.2.2.6
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiPSysRadialFieldModifier* pkDest, NiCloningProcess& kCloning);
};

#endif
