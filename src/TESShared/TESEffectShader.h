// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESEffectShader.h).
#ifndef TESSHARED_TESEFFECTSHADER_H
#define TESSHARED_TESEFFECTSHADER_H

#ifdef XENON
#include "Gamebryo2.0/CORELIBS/NiSystem/NiEndian.h"
#endif
#include "OblivionVersion.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESTexture.h"
#include "BSShader/BSShaderProperty.h"

class NiColor;

// Effect shader (EFSH).
// DATA subrecord of an effect shader. Only the initializer is declared.
// Type location src: FNV PDB.
// CLASS EffectShaderData. Name src: OR PDB
struct EffectShaderData
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    EffectShaderData()
    {
        Initialize();
    }

    // Sets the default values.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x004AC9C0 XB1.2.1 0x821DC8D0 PC1.2 0x004AC6D0 PC1.1 0x004A4D60 PC1.0 0x004A4ED0 XB1.0 ?.
    void Initialize();
#ifdef XENON
    // Byte-swaps the little-endian file data; the flag byte needs no swap.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821DCA30 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void Endian();
#endif

    union
    {
        UInt8 cFlags;               // 00. Name src: OR PDB
        struct
        {
            UInt8 flag0 : 1;  // Name src: inferred
            UInt8 flag1 : 1;  // Name src: inferred
            UInt8 flag2 : 1;  // Name src: inferred
            UInt8 flag3 : 1;  // Name src: inferred
            UInt8 flag4 : 1;  // Name src: inferred
            UInt8 flag5 : 1;  // Name src: inferred
            UInt8 flag6 : 1;  // Name src: inferred
            UInt8 flag7 : 1;  // Name src: inferred
        };
    };
    UInt8 pad01[3];                 // 01. Name src: inferred
    SInt32 eTextureBlendModeSource;                 // 04. Name src: OR PDB
    SInt32 eTextureBlendOperation;                 // 08. Name src: OR PDB
    SInt32 eTextureZTestFunction;                 // 0C. Name src: OR PDB
    UInt32 iFillColor;                 // 10. Name src: OR PDB
    float fFillAlphaFadeInTime;                  // 14. Name src: OR PDB
    float fFillAlphaFullTime;                  // 18. Name src: OR PDB
    float fFillAlphaFadeOutTime;                  // 1C. Name src: OR PDB
    float fFillAlphaPersistentPercent;                  // 20. Name src: OR PDB
    float fFillAlphaPulseAmplitude;                  // 24. Name src: OR PDB
    float fFillAlphaPulseFrequency;                  // 28. Name src: OR PDB
    float fFillTextureUAnimSpeed;                  // 2C. Name src: OR PDB
    float fFillTextureVAnimSpeed;                  // 30. Name src: OR PDB
    float fEdgeExponentValue;                  // 34. Name src: OR PDB
    UInt32 iEdgeColor;                 // 38. Name src: OR PDB
    float fEdgeAlphaFadeInTime;                  // 3C. Name src: OR PDB
    float fEdgeAlphaFullTime;                  // 40. Name src: OR PDB
    float fEdgeAlphaFadeOutTime;                  // 44. Name src: OR PDB
    float fEdgeAlphaPersistentPercent;                  // 48. Name src: OR PDB
    float fEdgeAlphaPulseAmplitude;                  // 4C. Name src: OR PDB
    float fEdgeAlphaPulseFrequency;                  // 50. Name src: OR PDB
    float fFillAlphaFullPercent;                  // 54. Name src: OR PDB
    float fEdgeAlphaFullPercent;                  // 58. Name src: OR PDB
    SInt32 eTextureBlendModeDest;                 // 5C. Name src: FNV PDB
    SInt32 eParticleBlendModeSource;                 // 60. Name src: FNV PDB
    SInt32 eParticleBlendOperation;                 // 64. Name src: FNV PDB
    SInt32 eParticleZTestFunction;                 // 68. Name src: FNV PDB
    SInt32 eParticleBlendModeDest;                 // 6C. Name src: FNV PDB
    float fParticleFadeInTime;                  // 70. Name src: FNV PDB
    float fParticleFullTime;                  // 74. Name src: FNV PDB
    float fParticleFadeOutTime;                  // 78. Name src: FNV PDB
    float fParticleFull;                  // 7C. Name src: FNV PDB
    float fParticlePersistent;                  // 80. Name src: FNV PDB
    float fParticleLifetime;                  // 84. Name src: FNV PDB
    float fParticleLifeVar;                  // 88. Name src: FNV PDB
    float fParticleNormalSpeed;                  // 8C. Name src: FNV PDB
    float fParticleNormalAcc;                  // 90. Name src: FNV PDB
    float ParticleVelocity[3];               // 94. Name src: FNV PDB
    float ParticleAcceleration[3];               // A0. Name src: FNV PDB
    float fParticleScale1;                  // AC. Name src: FNV PDB
    float fParticleScale2;                  // B0. Name src: FNV PDB
    float fParticleScale1Time;                  // B4. Name src: FNV PDB
    float fParticleScale2Time;                  // B8. Name src: FNV PDB
    UInt32 iParticleColor1;                 // BC. Name src: FNV PDB
    UInt32 iParticleColor2;                 // C0. Name src: FNV PDB
    UInt32 iParticleColor3;                 // C4. Name src: FNV PDB
    float fParticleColor1Alpha;                  // C8. Name src: FNV PDB
    float fParticleColor2Alpha;                  // CC. Name src: FNV PDB
    float fParticleColor3Alpha;                  // D0. Name src: FNV PDB
    float fParticleColor1Time;                  // D4. Name src: FNV PDB
    float fParticleColor2Time;                  // D8. Name src: FNV PDB
    float fParticleColor3Time;                  // DC. Name src: FNV PDB
};

class NiNode;
class NiObject;
class NiSourceTexture;

// Type location src: OR PDB.
// CLASS TESEffectShader. Name src: EXE
class TESEffectShader : public TESForm
{
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum EffectShaderFlags
    {
        DISABLE_TEXTURE_SHADER = 1,
        UNUSED_FLAG1 = 2,
        UNUSED_FLAG2 = 4,
        DISABLE_PARTICLE_SHADER = 8,
        EDGECOLOR_SUBTRACTIVE = 16,
        SKIN_ONLY = 32,
    };
    // FUNCTION PC1.2.1 0x004ADC00 XB1.2.1 0x821DBEF8 PC1.2 0x004AD910 PC1.1 0x004A5E20 PC1.0 0x004A5F90 XB1.0 ?.
    TESEffectShader();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004ACFF0 XB1.2.1 0x821DC000 PC1.2 0x004ACD00 PC1.1 0x004A5010 PC1.0 0x004A5180 XB1.0 ?.
    virtual void InitializeData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004AD010 XB1.2.1 0x821DC1C0 PC1.2 0x004ACD20 PC1.1 0x004A5120 PC1.0 0x004A5290 XB1.0 ?.
    virtual void Save();
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004AC940 XB1.2.1 0x821DC348 PC1.2 0x004AC650 PC1.1 0x004A4CF0 PC1.0 0x004A4E60 XB1.0 ?.
    virtual void Copy(TESForm* form);
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004AC840 XB1.2.1 0x821DC038 PC1.2 0x004AC550 PC1.1 0x004A5030 PC1.0 0x004A51A0 XB1.0 ?.
    virtual bool Load(TESFile* file);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004AD150 XB1.2.1 0x821DC3F0 PC1.2 0x004ACE60 PC1.1 0x004A5250 PC1.0 0x004A53C0 XB1.0 ?.
    virtual bool Compare(TESForm* form);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x004AC7C0 XB1.2.1 ? PC1.2 0x004AC4D0 PC1.1 0x004A4C20 PC1.0 0x004A4D90 XB1.0 ?.
    NiColor GetParticleVelocity();
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x004AC7F0 XB1.2.1 ? PC1.2 0x004AC500 PC1.1 0x004A4C50 PC1.0 0x004A4DC0 XB1.0 ?.
    NiColor GetParticleAcceleration();
    // Removes the shader property from a node.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004ADAD0 XB1.2.1 0x821DD5C8 PC1.2 0x004AD7E0 PC1.1 0x004A5D20 PC1.0 0x004A5E90 XB1.0 ?.
    void StopTextureShader(NiAVObject* node, BSShaderPPLightingProperty::TextureEffectData* property);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004AC740 XB1.2.1 ? PC1.2 0x004AC450 PC1.1 0x004A4EB0 PC1.0 0x004A5020 XB1.0 ?.
    void StopParticleShader(NiAVObject* apTargetObject, class ParticleShaderProperty* apProp);
    // Whether a shader flag is set.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004AC730 XB1.2.1 ? PC1.2 0x004AC440 PC1.1 0x004A4EA0 PC1.0 0x004A5010 XB1.0 ?.
    bool IsFlagSet(EffectShaderFlags aucFlag);
    // Creates the particle shader property for a node.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004AD990 XB1.2.1 ? PC1.2 0x004AD6A0 PC1.1 0x004A59F0 PC1.0 0x004A5B60 XB1.0 ?.
    class ParticleShaderProperty* StartParticleShader(NiAVObject* apGeometry, NiAVObject* apTarget, NiSourceTexture* apTexture, NiTime afAge);
    // Sets up the particle shader property with a texture.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004AD630 XB1.2.1 0x821DCE40 PC1.2 0x004AD340 PC1.1 0x004A5730 PC1.0 0x004A58A0 XB1.0 ?.
    void SetupParticleShader(class ParticleShaderProperty* apParticles, NiSourceTexture* apTexture);
    // Creates the fill shader property.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004ACB20 XB1.2.1 0x821DD1A0 PC1.2 0x004AC830 PC1.1 0x004A5A40 PC1.0 0x004A5BB0 XB1.0 ?.
    BSShaderPPLightingProperty::TextureEffectData* CreateTextureShaderData(NiAVObject* apObject, NiSourceTexture* apTexture);
    // Applies the fill shader property to a node.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004AD9E0 XB1.2.1 0x821DD448 PC1.2 0x004AD6F0 PC1.1 0x004A5C40 PC1.0 0x004A5DB0 XB1.0 ?.
    void StartTextureShader(NiAVObject* apNode, BSShaderPPLightingProperty::TextureEffectData* apProperty);
    // Returns the new fill alpha for the elapsed time.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004ADBA0 XB1.2.1 ? PC1.2 0x004AD8B0 PC1.1 0x004A5DE0 PC1.0 0x004A5F50 XB1.0 ?.
    float AnimateParticleEffectBirthrate(float afCurrentBirthrate, float afTimeDelta, NiTime afTime, bool abFade);
    // Updates the particle system for the elapsed time.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004ADC90 XB1.2.1 0x821DD6E0 PC1.2 0x004AD9A0 PC1.1 0x004A5EA0 PC1.0 0x004A6010 XB1.0 ?.
    void AnimateTextureEffect(BSShaderPPLightingProperty::TextureEffectData* pData, float afTimeDelta, NiTime afAlphaTime, NiTime afTime, bool abFade);
    // Pulse factors of the fill and edge colors for a time. Names unknown.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004ACD90 XB1.2.1 ? PC1.2 0x004ACAA0 PC1.1 - PC1.0 - XB1.0 ?.
    float CalculateEdgeEffectPulse(NiTime afTime);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004ACDE0 XB1.2.1 ? PC1.2 0x004ACAF0 PC1.1 - PC1.0 - XB1.0 ?.
    float CalculateFillEffectPulse(NiTime afTime);
    // FUNCTION PC1.2.1 0x004AC6B0 XB1.2.1 ? PC1.2 0x004AC3C0 PC1.1 0x004A4C80 PC1.0 0x004A4DF0 XB1.0 ?.
    virtual ~TESEffectShader();

private:
    EffectShaderData Data;            // 18. Name src: OR PDB
public:
    TESTexture fillTexture;         // F8. Name src: inferred
    TESTexture particleTexture;     // 104. Name src: inferred
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004A9B70 XB1.2.1 ? PC1.2 F0x004AEFE0 PC1.1 F0x004A1E80 PC1.0 F0x004A7160 XB1.0 ?.
    virtual void InitItem();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    EffectShaderData* GetData() { return &Data; }
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004ACE30 XB1.2.1 0x821DD8D8 PC1.2 0x004ACB40 PC1.1 0x004A4ED0 PC1.0 0x004A5040 XB1.0 ?.
    float AnimateValue(float afCurrentValue, float afTimeDelta, NiTime afTime, UInt8 abFade, float afFadeIn, float afFadeOut, float afFullTime, float afFullValue, float afPersistentValue);
};

#endif
