// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysTurbulenceFieldModifier.h).
#ifndef GAMEBRYO_NIPSYSTURBULENCEFIELDMODIFIER_H
#define GAMEBRYO_NIPSYSTURBULENCEFIELDMODIFIER_H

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
// CLASS NiPSysTurbulenceFieldModifier. Name src: EXE
class NiPSysTurbulenceFieldModifier : public NiPSysFieldModifier
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const float GetFrequency() const { return m_fFrequency; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFrequency(float fFrequency)
    {
        m_fFrequency = fFrequency;
        // Check for near zero frequency
        if (m_fFrequency < 0.0001f)
            m_fFrequencyUpdateTime = 1.0f / 0.0001f;
        else
            m_fFrequencyUpdateTime = 1.0f / m_fFrequency;
    }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00753F10 XB1.2.1 0x8264F628 PC1.2 0x00919480 PC1.1 0x007A7A60 PC1.0 0x007A7BB0 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8264F5C0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    __declspec(nothrow) NiPSysTurbulenceFieldModifier();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00753E10 XB1.2.1 0x8264F6D0 PC1.2 0x00919380 PC1.1 0x007A7980 PC1.0 0x007A7AD0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00754140 XB1.2.1 0x8264F8F0 PC1.2 0x009196B0 PC1.1 0x007A7C70 PC1.0 0x007A7DC0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiPSysTurbulenceFieldModifier* pkDest, NiCloningProcess& kCloning);
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00754450 XB1.2.1 0x8264F980 PC1.2 0x00919A20 PC1.1 0x007A7F50 PC1.0 0x007A80A0 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00755510 XB1.2.1 0x82650C40 PC1.2 F0x0091AB00 PC1.1 0x007A7FB0 PC1.0 0x007A8100 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00753F50 XB1.2.1 0x8264F670 PC1.2 0x009194C0 PC1.1 0x007A7AA0 PC1.0 0x007A7BF0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007544B0 XB1.2.1 0x8264FC28 PC1.2 0x00919A80 PC1.1 0x007A7FF0 PC1.0 0x007A8140 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name src: EXE. Args src: OR PDB. Locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+const; +&).
    // FUNCTION PC1.2.1 0x007541D0 XB1.2.1 0x8264FA18 PC1.2 0x009197A0 PC1.1 0x007A7CF0 PC1.0 0x007A7E40 XB1.0 ?.
    virtual void Update(NiTime fTime, NiPSysData* pkData);
protected:
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00753E20 XB1.2.1 0x8264F6E0 PC1.2 0x00919390 PC1.1 0x007A7990 PC1.0 0x007A7AE0 XB1.0 ?.
    void UpateNoAttenuationNoDistance(NiTime fTime, NiPSysData* pkData);
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (+const; +&).
    // FUNCTION PC1.2.1 0x00753F80 XB1.2.1 0x8264F788 PC1.2 0x009194F0 PC1.1 0x007A7AD0 PC1.0 0x007A7C20 XB1.0 ?.
    void UpateNoAttenuation(NiTime fTime, NiPSysData* pkData);
public:
    // FUNCTION PC1.2.1 F0x00752C20 XB1.2.1 ? PC1.2 F0x00918240 PC1.1 F0x007A6AF0 PC1.0 F0x007A6C40 XB1.0 ?.
    virtual ~NiPSysTurbulenceFieldModifier();
    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 F0x00753800 XB1.2.1 ? PC1.2 0x00919740 PC1.1 F0x007A73A0 PC1.0 F0x007A8D00 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x007533F0 XB1.2.1 ? PC1.2 F0x0091A5F0 PC1.1 F0x007AAB60 PC1.0 F0x007AFA40 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);

protected:
    float m_fFrequency;                 // 30. Name src: Gamebryo 1.2.2.6
    float m_fFrequencyUpdateTime;       // 34. Name src: Gamebryo 1.2.2.6
    NiTime m_fLastUpdateTime;           // 38. Name src: Gamebryo 1.2.2.6
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00753050 XB1.2.1 ? PC1.2 F0x008E6380 PC1.1 F0x007A8AB0 PC1.0 F0x0075F5C0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
};

#endif
