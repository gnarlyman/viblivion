// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysColorModifier.h).
#ifndef GAMEBRYO_NIPSYSCOLORMODIFIER_H
#define GAMEBRYO_NIPSYSCOLORMODIFIER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"

class NiColorData;

// Type location src: OR PDB.
// CLASS NiPSysColorModifier. Name src: EXE
class NiPSysColorModifier : public NiPSysModifier
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColorData* GetColorData() const { return m_spColorData; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075A360 XB1.2.1 0x826564E8 PC1.2 0x0091F9A0 PC1.1 0x007ADA50 PC1.0 0x007ADB20 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    __declspec(nothrow) NiPSysColorModifier();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0075A240 XB1.2.1 ? PC1.2 0x0091F880 PC1.1 0x007AD940 PC1.0 0x007ADA10 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075A4A0 XB1.2.1 0x82656608 PC1.2 0x0091FAC0 PC1.1 0x007ADBC0 PC1.0 0x007ADC70 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0075A220 XB1.2.1 ? PC1.2 F0x0091F860 PC1.1 F0x007ADC80 PC1.0 F0x007ADD30 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075A470 XB1.2.1 0x82656568 PC1.2 0x0091FA90 PC1.1 0x007ADB90 PC1.0 0x007ADC40 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0075A6E0 XB1.2.1 0x82656318 PC1.2 0x0091FD00 PC1.1 F0x007ADE60 PC1.0 0x007ADF10 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075A3A0 XB1.2.1 0x82656388 PC1.2 0x0091FD30 PC1.1 0x007ADA90 PC1.0 0x007ADF40 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075A3C0 XB1.2.1 0x826563D8 PC1.2 0x0091F9E0 PC1.1 0x007ADAB0 PC1.0 0x007ADB60 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0075A500 XB1.2.1 0x82656688 PC1.2 0x0091FB20 PC1.1 0x007ADC20 PC1.0 0x007ADCD0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name src: EXE. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075A250 XB1.2.1 0x82656230 PC1.2 0x0091F890 PC1.1 0x007AD950 PC1.0 0x007ADA20 XB1.0 ?.
    virtual void Update(NiTime fTime, NiPSysData* pkData);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~NiPSysColorModifier();

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075A3F0 XB1.2.1 0x82656450 PC1.2 0x0091FA10 PC1.1 0x007ADAE0 PC1.0 0x007ADB90 XB1.0 ?.
    void SetColorData(NiColorData* pkColorData);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ResetKeyTimeExtrema();

protected:
    NiPointer<NiColorData> m_spColorData; // 18. Name src: Gamebryo 1.2.2.6
    float m_fLoKeyTime;                  // 1C. Name src: Gamebryo 1.2.2.6
    float m_fHiKeyTime;                  // 20. Name src: Gamebryo 1.2.2.6
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiPSysColorModifier* dest, NiCloningProcess& cloning);
};

#endif
