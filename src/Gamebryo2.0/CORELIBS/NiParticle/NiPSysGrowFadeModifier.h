// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysGrowFadeModifier.h).
#ifndef GAMEBRYO_NIPSYSGROWFADEMODIFIER_H
#define GAMEBRYO_NIPSYSGROWFADEMODIFIER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"

class NiPSysData;

class NiStream;

class NiObject;

class NiCloningProcess;

// Type location src: OR PDB.
// CLASS NiPSysGrowFadeModifier. Name src: EXE
class NiPSysGrowFadeModifier : public NiPSysModifier
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetFadeGeneration() const { return m_usFadeGeneration; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetFadeTime() const { return m_fFadeTime; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetGrowGeneration() const { return m_usGrowGeneration; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetGrowTime() const { return m_fGrowTime; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFadeGeneration(UInt16 v) { m_usFadeGeneration = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFadeTime(float v) { m_fFadeTime = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetGrowGeneration(UInt16 v) { m_usGrowGeneration = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetGrowTime(float v) { m_fGrowTime = v; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00756DA0 XB1.2.1 0x82652960 PC1.2 0x0091C3C0 PC1.1 0x007AA560 PC1.0 0x007AA6A0 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    __declspec(nothrow) NiPSysGrowFadeModifier()
        : m_fGrowTime(0.0f), m_usGrowGeneration(0), m_fFadeTime(0.0f),
          m_usFadeGeneration(0) {}
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00756C90 XB1.2.1 0x82652A70 PC1.2 0x0091C2B0 PC1.1 0x007AA470 PC1.0 0x007AA5B0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00756E40 XB1.2.1 0x82652B58 PC1.2 0x0091C470 PC1.1 0x007AA600 PC1.0 0x007AA740 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00756EB0 XB1.2.1 0x82652BF0 PC1.2 0x0091C4E0 PC1.1 0x007AA670 PC1.0 0x007AA7B0 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00756F50 XB1.2.1 0x82652CA8 PC1.2 0x0091C580 PC1.1 0x007AA710 PC1.0 0x007AA850 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00756DE0 XB1.2.1 0x826529E0 PC1.2 0x0091C410 PC1.1 0x007AA5A0 PC1.0 0x007AA6E0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00756FF0 XB1.2.1 0x82652D60 PC1.2 0x0091C620 PC1.1 0x007AA7B0 PC1.0 0x007AA8F0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00756CA0 XB1.2.1 0x82652A80 PC1.2 0x0091C2C0 PC1.1 0x007AA480 PC1.0 0x007AA5C0 XB1.0 ?.
    virtual void Update(NiTime fTime, NiPSysData* pkData);
    // FUNCTION PC1.2.1 F0x00752C20 XB1.2.1 ? PC1.2 F0x00918240 PC1.1 F0x007A6AF0 PC1.0 F0x007A6C40 XB1.0 ?.
    virtual ~NiPSysGrowFadeModifier();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0074E220 XB1.2.1 ? PC1.2 F0x0091ACC0 PC1.1 F0x00770810 PC1.0 F0x00763720 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EC2C0 XB1.2.1 ? PC1.2 0x0091C400 PC1.1 F0x00770820 PC1.0 F0x007AF4B0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);

protected:
    float m_fGrowTime;                  // 18. Name src: Gamebryo 1.2.2.6
    UInt16 m_usGrowGeneration;          // 1C. Name src: Gamebryo 1.2.2.6
    float m_fFadeTime;                  // 20. Name src: Gamebryo 1.2.2.6
    UInt16 m_usFadeGeneration;          // 24. Name src: Gamebryo 1.2.2.6
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiPSysGrowFadeModifier* dest, NiCloningProcess& cloning);
};

#endif
