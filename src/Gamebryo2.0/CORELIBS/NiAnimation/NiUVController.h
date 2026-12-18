// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiUVController.h).
#ifndef GAMEBRYO_NIUVCONTROLLER_H
#define GAMEBRYO_NIUVCONTROLLER_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiUVData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"

class NiUVData;

// Type location src: OR PDB.
// CLASS NiUVController. Name src: EXE
class NiUVController : public NiTimeController
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D56A0 XB1.2.1 0x8267CCD0 PC1.2 0x00971E00 PC1.1 0x007758E0 PC1.0 0x00775B60 XB1.0 ?.
    static NiObject* CreateObject();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    explicit NiUVController(NiUVData* data = 0);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D51F0 XB1.2.1 0x8267C830 PC1.2 0x00971950 PC1.1 0x00775480 PC1.0 0x00775700 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D5920 XB1.2.1 0x8267CF90 PC1.2 0x00972080 PC1.1 0x00775B40 PC1.0 0x00775DC0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D5890 XB1.2.1 0x8267CE38 PC1.2 0x00971FF0 PC1.1 0x00775AC0 PC1.0 0x00775D40 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D5730 XB1.2.1 0x8267C6B8 PC1.2 0x00971E90 PC1.1 0x00775960 PC1.0 0x00775BE0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D5790 XB1.2.1 0x8267C708 PC1.2 0x00971EF0 PC1.1 0x007759C0 PC1.0 0x00775C40 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D58D0 XB1.2.1 0x8267CEA0 PC1.2 0x00972030 PC1.1 0x00775B00 PC1.0 0x00775D80 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D57C0 XB1.2.1 0x8267C778 PC1.2 0x00971F20 PC1.1 0x007759F0 PC1.0 0x00775C70 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args src: OR PDB. Body src: Gamebryo 1.2.2.6 (m_RTTI -> ms_RTTI).
    // FUNCTION PC1.2.1 0x006D59F0 XB1.2.1 0x8267CF18 PC1.2 0x00972150 PC1.1 0x00775C00 PC1.0 0x00775E80 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pStrings);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D5440 XB1.2.1 0x8267CA88 PC1.2 0x00971BA0 PC1.1 0x007756A0 PC1.0 0x00775920 XB1.0 ?.
    virtual void Update(NiTime time);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D5200 XB1.2.1 0x8267C840 PC1.2 0x00971960 PC1.1 0x00775490 PC1.0 0x00775710 XB1.0 ?.
    virtual void SetTarget(NiObjectNET* target);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsVertexController() const { return true; }
    // Name & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D5460 XB1.2.1 0x8267CAC8 PC1.2 0x00971BC0 PC1.1 0x007756C0 PC1.0 0x00775940 XB1.0 ?.
    virtual void OnPreDisplay();
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D5220 XB1.2.1 0x8267C868 PC1.2 0x00971980 PC1.1 0x007754B0 PC1.0 0x00775730 XB1.0 ?.
    virtual bool TargetIsRequiredType() const;
public:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D5250 XB1.2.1 0x8267C888 PC1.2 0x009719B0 PC1.1 0x007754E0 PC1.0 0x00775760 XB1.0 ?.
    virtual ~NiUVController();

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D50B0 XB1.2.1 ? PC1.2 0x00971810 PC1.1 0x00775340 PC1.0 0x007755C0 XB1.0 ?.
    NiFloatKey* GetUOffsetData(UInt32& numKeys, NiAnimationKey::KeyType& type, UInt8& size) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D5100 XB1.2.1 ? PC1.2 0x00971860 PC1.1 0x00775390 PC1.0 0x00775610 XB1.0 ?.
    NiFloatKey* GetVOffsetData(UInt32& numKeys, NiAnimationKey::KeyType& type, UInt8& size) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D5150 XB1.2.1 ? PC1.2 0x009718B0 PC1.1 0x007753E0 PC1.0 0x00775660 XB1.0 ?.
    NiFloatKey* GetUTilingData(UInt32& numKeys, NiAnimationKey::KeyType& type, UInt8& size) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D51A0 XB1.2.1 ? PC1.2 0x00971900 PC1.1 0x00775430 PC1.0 0x007756B0 XB1.0 ?.
    NiFloatKey* GetVTilingData(UInt32& numKeys, NiAnimationKey::KeyType& type, UInt8& size) const;
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D5300 XB1.2.1 ? PC1.2 0x00971A60 PC1.1 0x00775580 PC1.0 0x00775800 XB1.0 ?.
    void ResetKeyTimeExtrema();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D5810 XB1.2.1 ? PC1.2 0x00971F70 PC1.1 0x00775A40 PC1.0 0x00775CC0 XB1.0 ?.
    void SetData(NiUVData* data);
protected:
    // Name src: inferred. Args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8267CDA8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void CopyMembers(NiUVController* pkDest, NiCloningProcess& kCloning);

    UInt32 m_uiLastUOffsetIdx;          // 3C. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiLastUTilingIdx;          // 40. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiLastVOffsetIdx;          // 44. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiLastVTilingIdx;          // 48. Name src: Gamebryo 1.2.2.6
    UInt16 m_usTextureSet;              // 4C. Name src: Gamebryo 1.2.2.6
    NiPointer<NiUVData> m_spUVData;     // 50. Name src: Gamebryo 1.2.2.6
    bool m_bNeedPreDisplay;             // 54. Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetUVData(NiUVData* pkData);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiUVData* GetUVData();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned short GetTextureSet() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTextureSet(unsigned short usTextureSet);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetNumUOffsetKeys() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetNumVOffsetKeys() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetNumUTilingKeys() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetNumVTilingKeys() const;
};

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiUVController.inl"

#endif
