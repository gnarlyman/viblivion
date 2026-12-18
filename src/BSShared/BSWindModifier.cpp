// File src: OR PDB (W:/Altar/Oblivion/Sources/BSShared/BSWindModifier.cpp).
#include "BSShared/BSWindModifier.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysData.h"

// INIT PC1.2.1 0x00A097F0 XB1.2.1 ? PC1.2 0x00A041C0 PC1.1 0x009DC150 PC1.0 0x009CAB00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3F494 XB1.2.1 ? PC1.2 0x00B9E714 PC1.1 0x00B6252C PC1.0 0x00B488C4 XB1.0 ?. Name src: OR PDB
NiPoint3 BSWindModifier::WindDir = NiPoint3::ZERO;

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 0x00721520 XB1.0 ?.
BSWindModifier::BSWindModifier() : fStrength(1.0f)
{
    m_uiOrder = 0xFA0;
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006FAB80 XB1.2.1 0x825A6A18 PC1.2 0x007B3820 PC1.1 0x00721290 PC1.0 0x00721560 XB1.0 ?.
void BSWindModifier::Update(NiTime afTime, NiPSysData* apData)
{
    if (!apData->GetNumParticles())
        return;
    NiParticleInfo* pcurrentParticle = apData->GetParticleInfo();
    UInt32 I = apData->GetNumParticles();
    while (I--)
    {
        pcurrentParticle->m_kVelocity += BSWindModifier::WindDir * (fStrength * (float)(afTime - pcurrentParticle->m_fLastUpdate));
        pcurrentParticle++;
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006FAD00 XB1.2.1 0x825A6AF8 PC1.2 0x007B39A0 PC1.1 0x00721410 PC1.0 0x007216F0 XB1.0 ?.
NiObject* BSWindModifier::CreateClone(NiCloningProcess& arCloneData)
{
    BSWindModifier* pobj = new BSWindModifier;
    CopyMembers(pobj, arCloneData);
    return pobj;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 0x007215E0 XB1.0 ?.
void BSWindModifier::CopyMembers(BSWindModifier* apDest, NiCloningProcess& arCloneData)
{
    NiPSysModifier::CopyMembers(apDest, arCloneData);
    apDest->fStrength = fStrength;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006FAC00 XB1.2.1 0x825A6988 PC1.2 0x007B38A0 PC1.1 0x00721310 PC1.0 0x00721600 XB1.0 ?.
NiObject* BSWindModifier::CreateObject()
{
    return new BSWindModifier;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FAD90 XB1.2.1 0x825A6B70 PC1.2 0x007B3A30 PC1.1 0x007214A0 PC1.0 0x00721760 XB1.0 ?.
void BSWindModifier::LoadBinary(NiStream& arStream)
{
    NiPSysModifier::LoadBinary(arStream);
    NiStreamLoadBinary(arStream, fStrength);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FADD0 XB1.2.1 0x825A6BD0 PC1.2 0x007B3A70 PC1.1 0x007214E0 PC1.0 0x00721780 XB1.0 ?.
void BSWindModifier::SaveBinary(NiStream& arStream)
{
    NiPSysModifier::SaveBinary(arStream);
    NiStreamSaveBinary(arStream, fStrength);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006FAC70 XB1.2.1 0x825A6A98 PC1.2 0x007B3910 PC1.1 0x00721370 PC1.0 0x00721660 XB1.0 ?.
bool BSWindModifier::IsEqual(NiObject* apObject)
{
    bool bres = NiPSysModifier::IsEqual(apObject);
    if (bres)
        bres = fStrength ==
            static_cast<BSWindModifier*>(apObject)->fStrength;
    return bres;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006FACA0 XB1.2.1 0x825A6C30 PC1.2 0x007B3940 PC1.1 0x007213A0 PC1.0 0x00721690 XB1.0 ?.
void BSWindModifier::SetWind(float afSpeed, float afAngle)
{
    NiPoint3 windF;
    windF.x = 0.0f;
    windF.y = afSpeed * 100.0f;
    windF.z = 0.0f;
    NiMatrix3 wDir;
    wDir.MakeZRotation(afAngle);
    BSWindModifier::WindDir = windF * wDir;
}

// INIT PC1.2.1 0x00A097D0 XB1.2.1 ? PC1.2 0x00A041A0 PC1.1 0x009DC130 PC1.0 0x009CAAE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3F48C XB1.2.1 0x82A83FE0 PC1.2 0x00B9E70C PC1.1 0x00B62524 PC1.0 0x00B488BC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(BSWindModifier, NiPSysModifier);

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0074E220 XB1.2.1 ? PC1.2 F0x0091ACC0 PC1.1 F0x00770810 PC1.0 F0x00763720 XB1.0 ?.
void BSWindModifier::LinkObject(NiStream& arStream)
{
    NiPSysModifier::LinkObject(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x006EC2C0 XB1.2.1 ? PC1.2 F0x0091C400 PC1.1 F0x00770820 PC1.0 F0x007AF4B0 XB1.0 ?.
bool BSWindModifier::RegisterStreamables(NiStream& arStream)
{
    return NiPSysModifier::RegisterStreamables(arStream);
}
