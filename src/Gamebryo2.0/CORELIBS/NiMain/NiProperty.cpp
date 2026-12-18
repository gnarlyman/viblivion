// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiProperty.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A09990 XB1.2.1 ? PC1.2 0x00A059A0 PC1.1 0x009DB730 PC1.0 0x009CA0E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3F68C XB1.2.1 0x82A850AC PC1.2 0x00BA458C PC1.1 0x00B019AC PC1.0 0x00AE7D2C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiProperty, NiObjectNET);

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00700A90 XB1.2.1 0x825F4B30 PC1.2 0x008CC390 PC1.1 0x006F0E30 PC1.0 0x006F0FB0 XB1.0 ?.
void NiProperty::Update(NiTime fTime)
{
    NiTimeController* pkControl = GetControllers();
    for (/**/; pkControl; pkControl = pkControl->GetNext())
        pkControl->Update(fTime);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00700A60 XB1.2.1 0x825F4B10 PC1.2 0x008CC350 PC1.1 0x006F0E20 PC1.0 0x006F0FA0 XB1.0 ?.
void NiProperty::CopyMembers(NiProperty* pkDest, NiCloningProcess& kCloning)
{
    NiObjectNET::CopyMembers(pkDest, kCloning);
}

// Files before 10.0.1.2 store the flags here; the concrete property reads them
// back out of the stream.
// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00700AC0 XB1.2.1 0x825F4B90 PC1.2 0x008CC3C0 PC1.1 0x006F0E60 PC1.0 0x006F1010 XB1.0 ?.
void NiProperty::LoadBinary(NiStream& kStream)
{
    NiObjectNET::LoadBinary(kStream);
    if (kStream.GetFileVersion() < 0x0A000102)
    {
        UInt16 usFlags;
        NiStreamLoadBinary(kStream, usFlags);
        kStream.SetLastNiPropertyFlags(usFlags);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D7DF0 XB1.2.1 0x825F4B18 PC1.2 0x008CC360 PC1.1 0x00777E50 PC1.0 0x007780E0 XB1.0 ?.
void NiProperty::LinkObject(NiStream& kStream)
{
    NiObjectNET::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00700A70 XB1.2.1 0x8267F5A8 PC1.2 0x00974480 PC1.1 0x00777E60 PC1.0 0x007780F0 XB1.0 ?.
bool NiProperty::RegisterStreamables(NiStream& kStream)
{
    return NiObjectNET::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00700A80 XB1.2.1 0x825F4B20 PC1.2 0x008CC370 PC1.1 0x00777E70 PC1.0 0x00778100 XB1.0 ?.
void NiProperty::SaveBinary(NiStream& kStream)
{
    NiObjectNET::SaveBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D7E00 XB1.2.1 0x825F4B28 PC1.2 0x008CC380 PC1.1 0x00777E80 PC1.0 0x00778110 XB1.0 ?.
bool NiProperty::IsEqual(NiObject* pkObject)
{
    return NiObjectNET::IsEqual(pkObject);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00700B10 XB1.2.1 0x825F4C00 PC1.2 0x008CC410 PC1.1 0x006F0EB0 PC1.0 0x006F1060 XB1.0 ?.
void NiProperty::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiObjectNET::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiProperty::ms_RTTI.GetName()));
}
