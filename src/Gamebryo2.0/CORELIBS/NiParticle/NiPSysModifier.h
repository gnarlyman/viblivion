// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h).
#ifndef GAMEBRYO_NIPSYSMODIFIER_H
#define GAMEBRYO_NIPSYSMODIFIER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"

class NiAVObject;
class NiTransform;
class NiPSysData;
class NiMeshPSysData;
class NiBound;

class NiParticleSystem;

// Type location src: OR PDB.
// CLASS NiPSysModifier. Name src: EXE
class NiPSysModifier : public NiObject
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetName() const { return m_pcName; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetName(const char* pcName)
    {
        operator delete(m_pcName);
        size_t length = strlen(pcName) + 1;
        m_pcName = (char*)operator new(length);
        NiStrcpy(m_pcName, length, pcName);
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetOrder() const { return m_uiOrder; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTarget(NiAVObject* target) { m_pkTarget = (NiParticleSystem*)target; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiParticleSystem* GetSystemPointer() const
        { return m_pkTarget; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void UpdateModifier(NiTime time, NiPSysData* data)
    {
        if (m_bActive)
            Update(time, data);
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetActive() const { return m_bActive; }
protected:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00752BF0 XB1.2.1 0x8264C730 PC1.2 0x00918210 PC1.1 0x007A6AC0 PC1.0 0x007A6C10 XB1.0 ?.
    NiPSysModifier();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00752BE0 XB1.2.1 0x8264C8B8 PC1.2 0x00918200 PC1.1 0x007A6AB0 PC1.0 0x007A6C00 XB1.0 ?.
    NiDeclareRTTI;
protected:
    static const float ms_fEpsilon;
public:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00752DC0 XB1.2.1 0x8264CA18 PC1.2 0x009183E0 PC1.1 0x007A6C60 PC1.0 0x007A6DB0 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00752CB0 XB1.2.1 0x8264C7D0 PC1.2 0x009182D0 PC1.1 0x007A6B40 PC1.0 0x007A6C90 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00752E40 XB1.2.1 0x8264CAC8 PC1.2 0x00918460 PC1.1 0x007A6CE0 PC1.0 0x007A6E30 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00752CD0 XB1.2.1 0x8264C808 PC1.2 0x009182F0 PC1.1 0x007A6B60 PC1.0 0x007A6CB0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: OR PDB. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; m_kName -> m_pcName; m_kName -> m_pcName).
    // FUNCTION PC1.2.1 0x00752EC0 XB1.2.1 0x8264CB80 PC1.2 0x009184E0 PC1.1 0x007A6D60 PC1.0 0x007A6EB0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00752D80 XB1.2.1 0x8264C9B0 PC1.2 0x009183A0 PC1.1 0x007A6C20 PC1.0 0x007A6D70 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    virtual void Update(NiTime fTime, NiPSysData* pkData) = 0;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 0x005A4610 PC1.1 0x005A7320 PC1.0 0x00597010 XB1.0 ?.
    virtual void Initialize(NiPSysData* pkData, UInt16 usNewParticle);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void HandleReset();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006FAB60 XB1.2.1 0x825A6A00 PC1.2 0x007B3800 PC1.1 0x00721270 PC1.0 0x00721540 XB1.0 ?.
    virtual void SetActive(bool bActive);
protected:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00752C20 XB1.2.1 0x8264C788 PC1.2 0x00918240 PC1.1 0x007A6AF0 PC1.0 0x007A6C40 XB1.0 ?.
    virtual ~NiPSysModifier();

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00752C40 XB1.2.1 0x8264C930 PC1.2 0x00918260 PC1.1 0x007A6B10 PC1.0 0x007A6C60 XB1.0 ?.
    void CopyMembers(NiPSysModifier* pkDest, NiCloningProcess& kCloning);

    char* m_pcName;                     // 08. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiOrder;                   // 0C. Name src: Gamebryo 1.2.2.6
    NiParticleSystem* m_pkTarget;             // 10. Name src: Gamebryo 1.2.2.6
    bool m_bActive;                     // 14. Name src: Gamebryo 1.2.2.6
public:
    enum
    {
        ORDER_KILLOLDPARTICLES = 0,
        ORDER_EMITTER = 1000,
        ORDER_SPAWN = 2000,
        ORDER_GENERAL = 3000,
        ORDER_FORCE = 4000,
        ORDER_COLLIDER = 5000,
        ORDER_POSUPDATE = 6000,
        ORDER_POSTPOSUPDATE = 6500,
        ORDER_BOUNDUPDATE = 7000,
    };
};

#endif
