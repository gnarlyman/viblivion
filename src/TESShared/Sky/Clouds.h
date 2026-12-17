// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Sky/Clouds.h).
#ifndef TESSHARED_CLOUDS_H
#define TESSHARED_CLOUDS_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "TESShared/Sky/SkyObject.h"
#include "TESShared/TESWeather.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS Clouds. Name src: EXE
class Clouds : public SkyObject
{
    friend class Sky;
public:
    // FUNCTION PC1.2.1 0x0053BC80 XB1.2.1 ? PC1.2 0x0053BCF0 PC1.1 0x00530250 PC1.0 0x00530800 XB1.0 ?.
    Clouds();
    // FUNCTION PC1.2.1 0x0053BD20 XB1.2.1 0x8228FA98 PC1.2 0x0053BD90 PC1.1 0x005302E0 PC1.0 0x00530890 XB1.0 ?.
    virtual ~Clouds();
    // Loads Clouds.nif and takes the cloud layers from it.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0053B6D0 XB1.2.1 ? PC1.2 F0x0053B740 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual void Initialize(NiNode* apSkyRoot);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0053B730 XB1.2.1 0x8228FDC0 PC1.2 0x0053B7A0 PC1.1 0x00530370 PC1.0 0x00530920 XB1.0 ?.
    virtual void Update(Sky* apSky, float afSecondsPassed);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0053BBC0 XB1.2.1 0x822903E8 PC1.2 0x0053BC30 PC1.1 0x00530190 PC1.0 0x00530740 XB1.0 ?.
    void ClearTransTextures();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTriShape* GetCloudsGeo(TESWeather::CloudLayer aeLayer) const { return spClouds[aeLayer]; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTransTexture(TESWeather::CloudLayer aeLayer, NiTexturingProperty* apTexturingProperty) { spTransTexture[aeLayer] = apTexturingProperty; }
protected:
    // Releases the cloud layer objects.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0053B6E0 XB1.2.1 0x822905A8 PC1.2 0x0053B750 PC1.1 0x00530140 PC1.0 0x005306F0 XB1.0 ?.
    void ZeroGeo();

    NiPointer<NiTriShape> spClouds[2];  // 08. Name src: OR PDB
    NiPointer<NiTexturingProperty> spTransTexture[2];  // 10. Name src: OR PDB
};

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0053B6E0 XB1.2.1 0x822905A8 PC1.2 0x0053B750 PC1.1 0x00530140 PC1.0 0x005306F0 XB1.0 ?.
inline void Clouds::ZeroGeo()
{
    UInt32 l = 0;
    do
    {
        spClouds[l] = 0;
        l = (l + 1) % 3;
    } while ((SInt32)l < 2);
}

extern float g_afCloudScroll[2];
#ifdef VIBLIVION
extern float g_afCloudScrollDraw[2];  // G-134: the frame's draw values (Main.cpp, SkyVisualClock)
#endif

#endif
