// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitter.h).
#ifndef GAMEBRYO_NIPSYSEMITTER_H
#define GAMEBRYO_NIPSYSEMITTER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"

class NiObject;

class NiPSysData;

class NiCloningProcess;

class NiPoint3;

class NiStream;

// Type location src: OR PDB.
// CLASS NiPSysEmitter. Name src: EXE
class NiPSysEmitter : public NiPSysModifier
{
    friend class Precipitation;
protected:
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0074EDA0 XB1.2.1 0x826432D8 PC1.2 0x00914220 PC1.1 0x007640B0 PC1.0 0x007641F0 XB1.0 ?.
    NiPSysEmitter();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0074ED90 XB1.2.1 0x82643430 PC1.2 0x00914210 PC1.1 0x007640A0 PC1.0 0x007641E0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0074F240 XB1.2.1 0x826436B0 PC1.2 0x009146C0 PC1.1 0x007644D0 PC1.0 0x00764610 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0074E220 XB1.2.1 ? PC1.2 F0x0091ACC0 PC1.1 F0x00770810 PC1.0 F0x00763720 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EC2C0 XB1.2.1 ? PC1.2 F0x0091C400 PC1.1 F0x00770820 PC1.0 F0x007AF4B0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0074F3A0 XB1.2.1 0x82643860 PC1.2 0x00914820 PC1.1 0x00764620 PC1.0 0x00764760 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0074F160 XB1.2.1 0x826439F8 PC1.2 0x009145E0 PC1.1 0x007643F0 PC1.0 0x00764530 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0074F4F0 XB1.2.1 0x82643B00 PC1.2 0x00914970 PC1.1 0x00764750 PC1.0 0x00764890 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name src: EXE. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void Update(NiTime fTime, NiPSysData* pkData);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0074EE70 XB1.2.1 0x82643440 PC1.2 0x009142F0 PC1.1 0x00764180 PC1.0 0x007642C0 XB1.0 ?.
    virtual void EmitParticles(NiTime fTime, UInt16 usNumParticles, const float* pfAges);
    virtual void ComputeInitialPositionAndVelocity(
        NiPoint3& kPosition, NiPoint3& kVelocity) = 0;

protected:
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0074EE00 XB1.2.1 0x82643380 PC1.2 0x00914280 PC1.1 0x00764110 PC1.0 0x00764250 XB1.0 ?.
    void CopyMembers(NiPSysEmitter* dest, NiCloningProcess& cloning);

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetSpeed() const { return m_fSpeed; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSpeed(float v) { m_fSpeed = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetSpeedVar() const { return m_fSpeedVar; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSpeedVar(float v) { m_fSpeedVar = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetDeclination() const { return m_fDeclination; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetDeclination(float v) { m_fDeclination = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetDeclinationVar() const { return m_fDeclinationVar; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetDeclinationVar(float v) { m_fDeclinationVar = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetPlanarAngle() const { return m_fPlanarAngle; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPlanarAngle(float v) { m_fPlanarAngle = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetPlanarAngleVar() const { return m_fPlanarAngleVar; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPlanarAngleVar(float v) { m_fPlanarAngleVar = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColorA GetInitialColor() const { return m_kInitialColor; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetInitialColor(const NiColorA& v) { m_kInitialColor = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetInitialRadius() const { return m_fInitialRadius; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetInitialRadius(float v) { m_fInitialRadius = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetLifeSpan() const { return m_fLifeSpan; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetLifeSpan(float v) { m_fLifeSpan = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetLifeSpanVar() const { return m_fLifeSpanVar; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetLifeSpanVar(float v) { m_fLifeSpanVar = v; }
protected:
    float m_fSpeed;                     // 18. Name src: Gamebryo 1.2.2.6
    float m_fSpeedVar;                  // 1C. Name src: Gamebryo 1.2.2.6
    float m_fDeclination;               // 20. Name src: Gamebryo 1.2.2.6
    float m_fDeclinationVar;            // 24. Name src: Gamebryo 1.2.2.6
    float m_fPlanarAngle;               // 28. Name src: Gamebryo 1.2.2.6
    float m_fPlanarAngleVar;            // 2C. Name src: Gamebryo 1.2.2.6
    NiColorA m_kInitialColor;            // 30. Name src: Gamebryo 1.2.2.6
    float m_fInitialRadius;              // 40. Name src: Gamebryo 1.2.2.6
    float m_fRadiusVar;           // 44. Name src: Gamebryo 2.3.0.1
    float m_fLifeSpan;                   // 48. Name src: Gamebryo 1.2.2.6
    float m_fLifeSpanVar;                // 4C. Name src: Gamebryo 1.2.2.6

public:
    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetRadiusVar() const;

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRadiusVar(float fRadiusVar);
};

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiPSysEmitter::GetRadiusVar() const
{
    return m_fRadiusVar;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysEmitter::SetRadiusVar(float fRadiusVar)
{
    m_fRadiusVar = fRadiusVar;
}

#endif
