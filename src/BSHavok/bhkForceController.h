// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkForceController.h).
#ifndef BSHAVOK_BHKFORCECONTROLLER_H
#define BSHAVOK_BHKFORCECONTROLLER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include <hkmath/hkMath.h>
#include "SDK/BSMemory/MemoryHeap.h"
#include "Types.h"
#include <xmmintrin.h>

class NiAVObject;

// CLASS bhkForceController. Name src: EXE
class NiPoint3;
// Type location src: OR PDB.
class bhkForceController : public NiTimeController
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008B8350 XB1.2.1 ? PC1.2 F0x0097C950 PC1.1 F0x00729940 PC1.0 F0x007796E0 XB1.0 ?.
    virtual bool TargetIsRequiredType() const;
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B8700 XB1.2.1 0x827C7BE8 PC1.2 0x00710AB0 PC1.1 0x0076C400 PC1.0 0x0076C700 XB1.0 ?.
    static void RemoveForce(NiAVObject* apObject);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B8410 XB1.2.1 0x827C7D38 PC1.2 0x007107C0 PC1.1 0x0076C140 PC1.0 0x0076C440 XB1.0 ?.
    static void TestForce(NiAVObject* apObject, hkVector4& arForce, NiAVObject* apSpot);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008B8310 XB1.2.1 ? PC1.2 0x007106F0 PC1.1 0x0076C060 PC1.0 0x0076C360 XB1.0 ?.
    NiDeclareRTTI;

    // Applies the controller time to the blend target and clears the dirty flag once settled.
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B8770 XB1.2.1 0x827C8068 PC1.2 0x00710B20 PC1.1 0x0076C470 PC1.0 0x0076C770 XB1.0 ?.
    virtual void Update(NiTime afTime);
    // Vtable slot 29 after TargetIsRequiredType; returns false.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool CanBeExtracted() const;
protected:
    // Applies the stored force to the target rigid body while it is not fully blended.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B8380 XB1.2.1 0x827C7C90 PC1.2 0x00710730 PC1.1 0x0076C0B0 PC1.0 0x0076C3B0 XB1.0 ?.
    void ApplyForce();
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkForceController()
    {
        Force.getQuad() = hkVector4Zero.getQuad();
        fDeltaTime = 0.0f;
    }
    // Creates (or reuses) the force controller of an object and starts it.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B8590 XB1.2.1 0x827C7ED8 PC1.2 0x00710940 PC1.1 0x0076C2A0 PC1.0 0x0076C5A0 XB1.0 ?.
    static void TestForce2(NiAVObject* apObject, hkVector4& arForce, float afTime);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void* operator new(size_t uiSize)
    {
        char* pRaw = (char*)g_formHeap.AllocateMemory(uiSize + 0x10, 1);
        UInt8 ucPad = 0x10 - ((UInt8)(uintptr_t)pRaw & 0xF);
        pRaw += ucPad;
        pRaw[-1] = ucPad;
        return pRaw;
    }
    // Allocated with the alignment pad byte stored in front of the object.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void operator delete(void* Ptr)
    {
        if (Ptr)
            g_formHeap.FreeIfNotNull((UInt8*)Ptr - ((UInt8*)Ptr)[-1]);
    }

    UInt8 pad3C[4];                     // 3C. Name src: inferred
protected:
    hkVector4 Force;                    // 40 Name src: OR PDB
    float fDeltaTime;                   // 50 Name src: OR PDB
public:
    UInt8 pad54[0xC];                   // 54. Name src: inferred
};

extern float fForceRed;

#endif
