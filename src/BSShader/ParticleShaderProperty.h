// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/ParticleShaderProperty.h).
#ifndef BSSHADER_PARTICLESHADERPROPERTY_H
#define BSSHADER_PARTICLESHADERPROPERTY_H

#include "BSShader/BSShaderProperty.h"
#include "BSShader/ParticleShader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Types.h"

// Type location src: FNV PDB.
// CLASS ParticleShaderProperty. Name src: EXE
class ParticleShaderProperty : public BSShaderProperty
{
public:
    // Gathers the lit geometry below an object into TargetArray.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E59C0 XB1.2.1 0x827010B8 PC1.2 0x007F49E0 PC1.1 0x00889C60 PC1.0 0x0088B7A0 XB1.0 ?.
    void CollectGeometryRecursive(NiAVObject* apObject);
    // Gathers the nodes below an object that have the +0xA8 flag set into TargetArray.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E5B50 XB1.2.1 0x82701248 PC1.2 0x007F4B70 PC1.1 0x00889DE0 PC1.0 0x0088B920 XB1.0 ?.
    void CollectCollisionBonesRecursive(NiAVObject* apObject);  // Spawns a particle at a random point between a random shader object and its parent.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E4D20 XB1.2.1 0x827006B8 PC1.2 0x007F3D50 PC1.1 0x00888FD0 PC1.0 0x0088AB10 XB1.0 ?.
    void GenerateFromGeometry(UInt32 aiIndex);
    // Spawns a particle at a random point on the shader geometry.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E5020 XB1.2.1 0x826FFEB8 PC1.2 0x007F4050 PC1.1 0x00889290 PC1.0 0x0088ADD0 XB1.0 ?.
    void GenerateFromCollisionBones(UInt32 aiIndex);
    // Spawns a particle on a random vertex or skin bone of the shader geometry.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E4960 XB1.2.1 0x82700168 PC1.2 0x007F3990 PC1.1 0x00888C20 PC1.0 0x0088A760 XB1.0 ?.
    void GenerateFromRay(UInt32 aiIndex);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E51F0 XB1.2.1 0x82700978 PC1.2 0x007F4220 PC1.1 0x00889460 PC1.0 0x0088AFA0 XB1.0 ?.
    void UpdateParticles(float afTime, bool abNeedsOffset, bool abGenerateNew);
    // Sets the node the shader follows.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E5C30 XB1.2.1 0x82701320 PC1.2 0x007F4C50 PC1.1 0x00889EB0 PC1.0 0x0088B9F0 XB1.0 ?.
    void CollectTargets(NiAVObject* apObject);
    // Resets the shader particles.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E4800 XB1.2.1 0x826FFD00 PC1.2 0x007F3830 PC1.1 0x00888AB0 PC1.0 0x0088A5F0 XB1.0 ?.
    void InitParticleData(float afTime);
    // Sets the shader fill alpha.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E4700 XB1.2.1 0x826FFBB0 PC1.2 0x007F3730 PC1.1 0x008889B0 PC1.0 0x0088A4F0 XB1.0 ?.
    void RewindTimer(float afNewTime);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007E56D0 XB1.2.1 0x82700EA0 PC1.2 0x007F4700 PC1.1 0x00889990 PC1.0 0x0088B4D0 XB1.0 ?.
    NiDeclareRTTI;
    // FUNCTION PC1.2.1 0x007E5460 XB1.2.1 0x82700C90 PC1.2 0x007F4490 PC1.1 0x008896E0 PC1.0 0x0088B220 XB1.0 ?.
    ParticleShaderProperty();
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E46F0 XB1.2.1 0x826FFBA0 PC1.2 0x007F3720 PC1.1 0x008889A0 PC1.0 0x0088A4E0 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* apGeometry);
    // Name src: EXE. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E5970 XB1.2.1 0x82700FA0 PC1.2 0x007F4990 PC1.1 0x00889C10 PC1.0 0x0088B750 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E5890 XB1.2.1 0x827000E0 PC1.2 0x007F48B0 PC1.1 0x00889B30 PC1.0 0x0088B670 XB1.0 ?.
    virtual RenderPassList* GetRenderPasses(NiGeometry* apGeom, SInt32 aiEnabledPasses, UInt32* apuiPassCount, bool abUpdateList);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E5810 XB1.2.1 0x82701018 PC1.2 0x007F4830 PC1.1 0x00889AC0 PC1.0 0x0088B600 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
    // FUNCTION PC1.2.1 0x007E56F0 XB1.2.1 0x82700EB0 PC1.2 0x007F4710 PC1.1 0x008899A0 PC1.0 0x0088B4E0 XB1.0 ?.
    virtual ~ParticleShaderProperty();

    ParticleShader::ParticleData* pInstanceData; // 6C Name src: FNV PDB. Name src: FNV PDB
    SInt32 eEmitterType;                    // 70 particle source (0 geometry, 1 vertices/skin, 2 collision bones). Name src: FNV PDB
    float fRayLength;                     // 74. Name src: FNV PDB
    bool bWorldspace;                      // 78. Name src: FNV PDB
    UInt8 aucPad79[3];                // 79. Name src: inferred
    SInt32 iParticleCount;                    // 7C live particles. Name src: FNV PDB
    float fMaxParticleRatio;              // 80. Name src: FNV PDB
    float fLifetime;                // 84. Name src: FNV PDB
    float fLifeVar;                 // 88. Name src: FNV PDB
    float fNormalSpeed;             // 8C. Name src: FNV PDB
    float fNormalAcceleration;      // 90. Name src: FNV PDB
    NiPoint3 Velocity;                  // 94. Name src: FNV PDB
    NiPoint3 Acceleration;                  // A0. Name src: FNV PDB
    float ColorTime1;               // AC. Name src: FNV PDB
    float ColorTime2;               // B0. Name src: FNV PDB
    float ColorTime3;               // B4. Name src: FNV PDB
    NiColorA Color1;                  // B8. Name src: FNV PDB
    NiColorA Color2;                  // C8. Name src: FNV PDB
    NiColorA Color3;                  // D8. Name src: FNV PDB
    float Scale1;                   // E8. Name src: FNV PDB
    float Scale2;                   // EC. Name src: FNV PDB
    float ScaleTime1;               // F0. Name src: FNV PDB
    float ScaleTime2;               // F4. Name src: FNV PDB
    float fTimer;                     // F8. Name src: FNV PDB
    UInt32 eSrcBlendMode;           // FC. Name src: FNV PDB
    UInt32 eDestBlendMode;          // 100. Name src: FNV PDB
    UInt32 eBlendOperation;         // 104. Name src: FNV PDB
    UInt32 eZTestFunction;          // 108. Name src: FNV PDB
    NiPointer<NiRefObject> spBaseTexture;  // 10C. Name src: FNV PDB
    NiTArray<NiPointer<NiAVObject> > TargetArray; // 110. Name src: FNV PDB
    NiGeometry* pMyGeometry;        // 120. Name src: FNV PDB
    float fAlpha;                    // 124. Name src: FNV PDB
#ifdef VIBLIVION
    // Effect time up to which new particles have been spawned, for frames shorter than a 60 FPS frame
    // (UpdateParticles).
    float fSpawnTime;
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x007E56E0 XB1.2.1 ? PC1.2 F0x007BFF20 PC1.1 F0x008171E0 PC1.0 F0x00814F30 XB1.0 ?.
    virtual SInt32 GetShaderPropertyType();
};

#endif
