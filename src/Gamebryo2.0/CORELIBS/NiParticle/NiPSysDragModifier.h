// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysDragModifier.h).
#ifndef GAMEBRYO_NIPSYSDRAGMODIFIER_H
#define GAMEBRYO_NIPSYSDRAGMODIFIER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"

class NiPSysData;

class NiStream;

class NiObject;

class NiAVObject;

class NiCloningProcess;

// Type location src: OR PDB.
// CLASS NiPSysDragModifier. Name src: EXE
class NiPSysDragModifier : public NiPSysModifier
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetDragAxis() const { return m_kDragAxis; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiAVObject* GetDragObj() const { return m_pkDragObj; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetPercentage() const { return m_fPercentage; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetRange() const { return m_fRange; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetDragAxis(const NiPoint3& v) { m_kDragAxis = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPercentage(float v) { m_fPercentage = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRange(float v) { m_fRange = v; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00758960 XB1.2.1 0x826550F0 PC1.2 0x0091DFA0 PC1.1 0x007AC100 PC1.0 0x007AC1D0 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00758910 XB1.2.1 0x82655068 PC1.2 0x0091DF50 PC1.1 0x007AC0B0 PC1.0 0x007AC180 XB1.0 ?.
    __declspec(nothrow) NiPSysDragModifier();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00758900 XB1.2.1 0x82655180 PC1.2 0x0091DF40 PC1.1 0x007AC0A0 PC1.0 0x007AC170 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00758C80 XB1.2.1 0x82655190 PC1.2 0x0091E2C0 PC1.1 0x007AC3D0 PC1.0 0x007AC480 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00758D70 XB1.2.1 0x82655490 PC1.2 0x0091E3B0 PC1.1 0x007AC4C0 PC1.0 0x007AC570 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x00753800 XB1.2.1 ? PC1.2 F0x00919740 PC1.1 F0x007A73A0 PC1.0 F0x007A8D00 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 F0x0075E870 XB1.2.1 ? PC1.2 F0x00923E20 PC1.1 0x007AC120 PC1.0 F0x00811480 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00758E00 XB1.2.1 0x82655538 PC1.2 0x0091E440 PC1.1 0x007AC550 PC1.0 0x007AC600 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00758CE0 XB1.2.1 0x826555F0 PC1.2 0x0091E320 PC1.1 0x007AC430 PC1.0 0x007AC4E0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00758E90 XB1.2.1 0x82655718 PC1.2 0x0091E4D0 PC1.1 0x007AC5E0 PC1.0 0x007AC690 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name src: EXE. Args src: OR PDB. Locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (-=m_kDragAxis).
    // FUNCTION PC1.2.1 0x00758980 XB1.2.1 0x82655218 PC1.2 0x0091DFC0 PC1.1 0x007AC140 PC1.0 0x007AC1F0 XB1.0 ?.
    virtual void Update(NiTime fTime, NiPSysData* pkData);
    // FUNCTION PC1.2.1 F0x00752C20 XB1.2.1 ? PC1.2 F0x00918240 PC1.1 F0x007A6AF0 PC1.0 F0x007A6C40 XB1.0 ?.
    virtual ~NiPSysDragModifier();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EC2C0 XB1.2.1 ? PC1.2 F0x0091C400 PC1.1 F0x00770820 PC1.0 F0x007AF4B0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);

protected:
    NiAVObject* m_pkDragObj;            // 18. Name src: Gamebryo 1.2.2.6
    NiPoint3 m_kDragAxis;               // 1C. Name src: Gamebryo 1.2.2.6
    float m_fPercentage;                // 28. Name src: Gamebryo 1.2.2.6
    float m_fRange;                     // 2C. Name src: Gamebryo 1.2.2.6
    float m_fFalloff;                   // 30. Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetDragObj(NiAVObject* pkDragObj);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetRangeFalloff() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRangeFalloff(float fDistance);
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiPSysDragModifier* dest, NiCloningProcess& cloning);
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysDragModifier::SetDragObj(NiAVObject* pkDragObj)
{
    m_pkDragObj = pkDragObj;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiPSysDragModifier::GetRangeFalloff() const
{
    return m_fFalloff;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysDragModifier::SetRangeFalloff(float fFalloff)
{
    m_fFalloff = fFalloff;
}

#endif
