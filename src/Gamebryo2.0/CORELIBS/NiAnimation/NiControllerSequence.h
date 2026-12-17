// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h).
#ifndef GAMEBRYO_NICONTROLLERSEQUENCE_H
#define GAMEBRYO_NICONTROLLERSEQUENCE_H

#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiStringPalette.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTextKeyExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include <stddef.h>
#include <string.h>

class NiStream;
class NiCloningProcess;
class NiControllerManager;
class NiInterpolator;
class NiInterpController;
class NiBlendInterpolator;
class NiTextKeyExtraData;
class NiStringPalette;
class NiSequence;
class NiStream;
class NiAVObject;
class NiAVObjectPalette;

// Type location src: OR PDB.
// CLASS NiControllerSequence. Name src: EXE
class NiControllerSequence : public NiObject
{
    friend class TESObjectREFR;
    friend class Main;
    friend class Animation;
    friend class NiControllerManager;
    friend class TESAnimGroup;
public:
    // GLOBAL PC1.2.1 0x00B241C8 XB1.2.1 ? PC1.2 0x00B30284 PC1.1 0x00AE611C PC1.0 0x00AD0B0C XB1.0 ?. Name src: OR PDB
    static UInt32 iMorphTagLen;
    // GLOBAL PC1.2.1 0x00B241C4 XB1.2.1 ? PC1.2 0x00B30280 PC1.1 0x00AE6118 PC1.0 0x00AD0B08 XB1.0 ?. Name src: OR PDB
    static char* pMorphTag;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006C7840 XB1.2.1 0x82669DE8 PC1.2 0x00962590 PC1.1 0x00712E20 PC1.0 0x00713020 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00434930 XB1.2.1 0x8215A088 PC1.2 0x00434800 PC1.1 0x00432580 PC1.0 0x00432630 XB1.0 ?.
    void SetSequenceName(const char* apName);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetEndKeyTime() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetPhase() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPhase(float);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float TimeDivFreq(float fTime) const;
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float TimeMultFreq(float fTime) const;
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetEndKeyTimeDivFreq() const;
    // Marks an unset string offset of an ID tag.
    static const unsigned short INVALID_INDEX;
    // Type location src: OR PDB.
    enum AnimState { INACTIVE, ANIMATING, EASEIN, EASEOUT, TRANSSOURCE,
        TRANSDEST, MORPHSOURCE };

    // Type location src: OR PDB.
    // CLASS InterpArrayItem. Name src: Gamebryo 1.2.2.6
    struct InterpArrayItem
    {
        NiPointer<NiInterpolator> m_spInterpolator;  // Name src: Gamebryo 1.2.2.6
        NiPointer<NiInterpController> m_spInterpCtlr;  // Name src: Gamebryo 1.2.2.6
        NiBlendInterpolator* m_pkBlendInterp;  // Name src: Gamebryo 1.2.2.6
        UInt8 m_ucBlendIdx;  // Name src: Gamebryo 1.2.2.6
        UInt8 m_ucPriority;  // Name src: OR PDB

        // FUNCTION PC1.2.1 0x006C62E0 XB1.2.1 ? PC1.2 0x00961030 PC1.1 0x00711A10 PC1.0 0x00711C10 XB1.0 ?.
        InterpArrayItem();
        // FUNCTION PC1.2.1 0x006C64C0 XB1.2.1 ? PC1.2 0x00961210 PC1.1 0x00711BC0 PC1.0 0x00711DC0 XB1.0 ?.
        ~InterpArrayItem();
        // Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+m_ucPriority=0xFF;).
        // FUNCTION PC1.2.1 0x006C6300 XB1.2.1 ? PC1.2 0x00961050 PC1.1 0x00711A30 PC1.0 0x00711C30 XB1.0 ?.
        void ClearValues();
        InterpArrayItem& operator=(const InterpArrayItem& other);
        // Name src: OR PDB. Args src: Gamebryo 1.2.2.6.
        // FUNCTION PC1.2.1 0x006C8820 XB1.2.1 0x8266B570 PC1.2 0x00963570 PC1.1 0x00713D90 PC1.0 0x00713F90 XB1.0 ?.
        void LoadBinary(NiStream& kStream);
        // Name src: OR PDB. Args src: FNV PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SaveBinary(NiStream& stream);
        // Name & locals src: Gamebryo 1.2.2.6.
        // FUNCTION PC1.2.1 0x006C76C0 XB1.2.1 0x82667D50 PC1.2 0x00962410 PC1.1 0x00712CC0 PC1.0 0x00712EC0 XB1.0 ?.
        bool IsEqual(const InterpArrayItem& kDest);
    };

    // Oblivion retains the legacy palette plus five 16-bit string offsets.
    // Type location src: OR PDB.
    // CLASS IDTag. Name src: Gamebryo 1.2.2.6
    class IDTag
    {
        friend class NiControllerSequence;
        friend class BSAnimGroupSequence;
    public:
        // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
        // FUNCTION PC1.2.1 0x006C6370 XB1.2.1 ? PC1.2 0x009610C0 PC1.1 0x00711AA0 PC1.0 0x00711CA0 XB1.0 ?.
        IDTag();
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        IDTag(NiStringPalette* pkStringPalette,
            const char* pcAVObjectName = 0,
            const char* pcPropertyType = 0, const char* pcCtlrType = 0,
            const char* pcCtlrID = 0,
            const char* pcInterpolatorID = 0);
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void ClearValues()
        {
            m_usAVObjectName = 0xFFFF;
            m_usPropertyType = 0xFFFF;
            m_usCtlrType = 0xFFFF;
            m_usCtlrID = 0xFFFF;
            m_usInterpolatorID = 0xFFFF;
        }
        // Name src: Gamebryo 2.3.0.1.
        // FUNCTION PC1.2.1 0x006C67F0 XB1.2.1 0x82667E50 PC1.2 0x00961540 PC1.1 0x00711F00 PC1.0 0x00712100 XB1.0 ?.
        IDTag& operator=(const IDTag& other)
        {
            m_spStringPalette = other.m_spStringPalette;
            m_usAVObjectName = other.m_usAVObjectName;
            m_usPropertyType = other.m_usPropertyType;
            m_usCtlrType = other.m_usCtlrType;
            m_usCtlrID = other.m_usCtlrID;
            m_usInterpolatorID = other.m_usInterpolatorID;
            return *this;
        }

        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        const char* GetAVObjectName() const
        {
            if (m_usAVObjectName != INVALID_INDEX)
            {
                return m_spStringPalette->GetBasePointer() + m_usAVObjectName;
            }

            return 0;
        }
        // Name src: Gamebryo 1.2.2.6.
        // FUNCTION PC1.2.1 0x006C63A0 XB1.2.1 ? PC1.2 0x009610F0 PC1.1 0x00711AD0 PC1.0 0x00711CD0 XB1.0 ?.
        const char* GetPropertyType() const
        {
            if (m_usPropertyType != 0xFFFF)
            {
                return m_spStringPalette->GetBasePointer() + m_usPropertyType;
            }

            return 0;
        }
        // Name src: Gamebryo 1.2.2.6.
        // FUNCTION PC1.2.1 0x006C63C0 XB1.2.1 ? PC1.2 0x00961110 PC1.1 0x00711AF0 PC1.0 0x00711CF0 XB1.0 ?.
        const char* GetCtlrType() const
        {
            if (m_usCtlrType != 0xFFFF)
            {
                return m_spStringPalette->GetBasePointer() + m_usCtlrType;
            }

            return 0;
        }
        // Name src: Gamebryo 1.2.2.6.
        // FUNCTION PC1.2.1 0x006C63E0 XB1.2.1 0x82668730 PC1.2 0x00961130 PC1.1 - PC1.0 - XB1.0 ?.
        const char* GetCtlrID() const
        {
            if (m_usCtlrID != 0xFFFF)
            {
                return m_spStringPalette->GetBasePointer() + m_usCtlrID;
            }

            return 0;
        }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        const char* GetInterpolatorID() const
        {
            if (m_usInterpolatorID != 0xFFFF)
            {
                return m_spStringPalette->GetBasePointer() + m_usInterpolatorID;
            }

            return 0;
        }

        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetAVObjectName(const char* pc)
        {
            if (pc == 0)
            {
                m_usAVObjectName = 0xFFFF;
            }
            else
            {
                m_usAVObjectName = (UInt16)m_spStringPalette->AddString(pc);
            }
        }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetPropertyType(const char* pc)
        {
            if (pc == 0)
            {
                m_usPropertyType = 0xFFFF;
            }
            else
            {
                m_usPropertyType = (UInt16)m_spStringPalette->AddString(pc);
            }
        }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetCtlrType(const char* pc)
        {
            if (pc == 0)
            {
                m_usCtlrType = 0xFFFF;
            }
            else
            {
                m_usCtlrType = (UInt16)m_spStringPalette->AddString(pc);
            }
        }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetCtlrID(const char* pc)
        {
            if (pc == 0)
            {
                m_usCtlrID = 0xFFFF;
            }
            else
            {
                m_usCtlrID = (UInt16)m_spStringPalette->AddString(pc);
            }
        }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetInterpolatorID(const char* pc)
        {
            if (pc == 0)
            {
                m_usInterpolatorID = 0xFFFF;
            }
            else
            {
                m_usInterpolatorID = (UInt16)m_spStringPalette->AddString(pc);
            }
        }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetStringPalette(NiStringPalette* palette) { m_spStringPalette = palette; }

    protected:
        NiPointer<NiStringPalette> m_spStringPalette;  // Name src: Gamebryo 1.2.2.6
        UInt16 m_usAVObjectName;  // Name src: OR PDB
        UInt16 m_usPropertyType;  // Name src: OR PDB
        UInt16 m_usCtlrType;  // Name src: OR PDB
        UInt16 m_usCtlrID;  // Name src: OR PDB
        UInt16 m_usInterpolatorID;  // Name src: OR PDB

    public:
        // Name & locals src: OR PDB. Args src: Gamebryo 1.2.2.6.
        // FUNCTION PC1.2.1 0x006C8A60 XB1.2.1 0x8266B648 PC1.2 0x009637B0 PC1.1 0x00713FB0 PC1.0 0x007141B0 XB1.0 ?.
        void LoadBinary(NiStream& stream);
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 0x006C8920 XB1.2.1 0x82669C90 PC1.2 0x00963670 PC1.1 0x00713E80 PC1.0 0x00714080 XB1.0 ?.
        void SaveBinary(NiStream& stream);
        // Name & args & locals src: Gamebryo 1.2.2.6.
        // FUNCTION PC1.2.1 0x006C7740 XB1.2.1 0x82667E50 PC1.2 0x00962490 PC1.1 0x00712D30 PC1.0 0x00712F30 XB1.0 ?.
        bool IsEqual(const IDTag& kDest);
        // Whether the controller type names NiTransformController.
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool IsTransformController()
        {
            const char* pcType = GetCtlrType();
            return pcType && pcType[2] == 'T' && pcType[7] == 'f';
        }
    };

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006C6600 XB1.2.1 0x82668A18 PC1.2 0x00961350 PC1.1 0x00711CF0 PC1.0 0x00711EF0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006C87A0 XB1.2.1 0x8266B520 PC1.2 0x009634F0 PC1.1 0x00713D20 PC1.0 0x00713F20 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006C8E40 XB1.2.1 0x8266BAD8 PC1.2 0x00963B90 PC1.1 0x00714390 PC1.0 0x00714590 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiInterpController::IsKindOf; +&; +::ms_RTTI).
    // FUNCTION PC1.2.1 0x006C7AD0 XB1.2.1 0x82668008 PC1.2 0x00962820 PC1.1 0x007130A0 PC1.0 0x007132A0 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006C77A0 XB1.2.1 0x82667F00 PC1.2 0x009624F0 PC1.1 0x00712D90 PC1.0 0x00712F90 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006C8C90 XB1.2.1 0x8266B8B8 PC1.2 0x009639E0 PC1.1 0x00714200 PC1.0 0x00714400 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006C7BB0 XB1.2.1 0x826680B8 PC1.2 0x00962900 PC1.1 0x007131F0 PC1.0 0x007133F0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006CA440 XB1.2.1 0x8266C0D0 PC1.2 0x00965190 PC1.1 0x007159F0 PC1.0 0x00715C50 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x006C6140 XB1.2.1 0x826674F0 PC1.2 0x00960EE0 PC1.1 0x00711870 PC1.0 0x00711AC0 XB1.0 ?.
    static char* GetViewerString(const char* apPrefix, AnimState aeState);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006C7470 XB1.2.1 0x82669A50 PC1.2 0x009621C0 PC1.1 0x00712A80 PC1.0 0x00712C80 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006CACE0 XB1.2.1 0x8266D2C0 PC1.2 0x00965A30 PC1.1 0x00716220 PC1.0 0x00716480 XB1.0 ?.
    virtual void PostLinkObject(NiStream& kStream);
    // FUNCTION PC1.2.1 0x006CA7C0 XB1.2.1 0x8266C4A8 PC1.2 0x00965510 PC1.1 0x00715D50 PC1.0 0x00715FB0 XB1.0 ?.
    virtual ~NiControllerSequence();

protected:
    // FUNCTION PC1.2.1 0x006C6550 XB1.2.1 0x82668B58 PC1.2 0x009612A0 PC1.1 0x00711C40 PC1.0 0x00711E40 XB1.0 ?.
    NiControllerSequence();
public:
    // Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006C7FB0 XB1.2.1 0x82668758 PC1.2 0x00962D00 PC1.1 0x007135D0 PC1.0 0x007137D0 XB1.0 ?.
    NiControllerSequence(const char* name, UInt32 arraySize,
        UInt32 arrayGrowBy, NiStringPalette* palette);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006C6400 XB1.2.1 ? PC1.2 0x00961150 PC1.1 0x00711B10 PC1.0 0x00711D10 XB1.0 ?.
    NiStringPalette* GetStaticStringPalette();
protected:
    static NiPointer<NiStringPalette> k_spStringPalette;
public:
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x006C9F10 XB1.2.1 0x8266AF60 PC1.2 0x00964C60 PC1.1 0x007154B0 PC1.0 0x00715710 XB1.0 ?.
    void PopulatePoseSequence(NiControllerSequence* pkPoseSequence,
        UInt32 uiArraySize, NiControllerSequence* pkSequenceToSynchronize);
    // Moves every IDTag string into the shared default palette.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006C78B0 XB1.2.1 0x82669E30 PC1.2 0x00962600 PC1.1 0x00712E80 PC1.0 0x00713080 XB1.0 ?.
    void SwitchToStaticStringPalette();
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006CB0B0 XB1.2.1 0x8266D758 PC1.2 0x00965E00 PC1.1 0x007165D0 PC1.0 0x00716830 XB1.0 ?.
    static NiPointer<NiControllerSequence> ConvertOldSequence(
        NiSequence* pkOldSequence);
    static NiPointer<NiControllerSequence> CreateSequenceFromFile(const char* pcFilename, UInt32 uiIndex);
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006CB240 XB1.2.1 0x8266D8A8 PC1.2 0x00965F90 PC1.1 0x00716740 PC1.0 0x007169A0 XB1.0 ?.
    static NiPointer<NiControllerSequence> CreateSequenceFromFile(
        const NiStream& kStream, UInt32 uiIndex);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiInterpolatorPtr -> NiPointer<NiInterpolator>).
    // FUNCTION PC1.2.1 0x006C6610 XB1.2.1 0x82668C48 PC1.2 0x00961360 PC1.1 0x00711D00 PC1.0 0x00711F00 XB1.0 ?.
    NiPointer<NiInterpolator> RemoveInterpolator(UInt32 uiIndex);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetName() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    AnimState GetState() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiControllerSequence* GetPartnerSequence();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetArraySize() const;
    // Name src: Gamebryo 2.6.0.0.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt8 GetPriority(UInt32 uiIndex);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPriority(UInt32 uiIndex, UInt8 ucPriority);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetArrayGrowBy() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetSequenceWeight() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSequenceWeight(float weight);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTextKeyExtraData* GetTextKeys() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTextKeys(NiTextKeyExtraData* keys);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTimeController::CycleType GetCycleType() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool SetCycleType(NiTimeController::CycleType type);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetFrequency() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFrequency(float frequency);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetBeginKeyTime() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBeginKeyTime(float time);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetEndKeyTime(float time);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetLength();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetLastTime() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetLastScaledTime() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetOffset() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetOffset(float offset);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiInterpolator* GetInterpolatorAt(UInt32 index) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiInterpController* GetControllerAt(UInt32 index) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBlendInterpolator* GetBlendInterpolatorAt(UInt32 index) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt8 GetBlendIdxAt(UInt32 index);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    IDTag* GetIDTag(UInt32 index);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x006C66B0 XB1.2.1 0x82668D18 PC1.2 0x00961400 PC1.1 0x00711DD0 PC1.0 0x00711FD0 XB1.0 ?.
    void GetObjectNameAt(UInt32 uiIndex, char*& pcObjectName) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiControllerManager* GetOwner() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool SetOwner(NiControllerManager* pkOwner);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0049F4D0 XB1.2.1 0x821CE208 PC1.2 0x0049F350 PC1.1 0x00497A40 PC1.0 0x00497B40 XB1.0 ?.
    void SetAccumRootName(const char* name);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetAccumRootName() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiAVObject* GetAccumRoot() const;
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006CA950 XB1.2.1 0x8266C698 PC1.2 0x009656A0 PC1.1 0x00715ED0 PC1.0 0x00716130 XB1.0 ?.
    void Update(float fTime, bool bUpdateInterpolators = true);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ChangeBlendInterpolator(UInt32 uiIndex, NiInterpController* pkCtlr, NiBlendInterpolator* pkBlend);
    // Name src: inferred.
    // FUNCTION PC1.2.1 F0x0075FA90 XB1.2.1 ? PC1.2 F0x0089CD80 PC1.1 F0x00470EF0 PC1.0 F0x006FF250 XB1.0 ?.
    bool StoreTargets(NiAVObject* pkRoot);
    // Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006CAC60 XB1.2.1 0x8266D1F8 PC1.2 0x009659B0 PC1.1 0x007161A0 PC1.0 0x00716400 XB1.0 ?.
    void ClearTargets();
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006C9BA0 XB1.2.1 0x8266AB10 PC1.2 0x009648F0 PC1.1 0x00715130 PC1.0 0x00715390 XB1.0 ?.
    bool Activate(char cPriority, bool bStartOver, float fWeight,
        float fEaseInTime, NiControllerSequence* pkTimeSyncSeq,
        bool bTransition);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006C9CB0 XB1.2.1 0x8266AC80 PC1.2 0x00964A00 PC1.1 0x00715240 PC1.0 0x007154A0 XB1.0 ?.
    bool Deactivate(float fEaseOutTime, bool bTransition);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetState(AnimState state);
public:
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006C9D30 XB1.2.1 0x8266AD60 PC1.2 0x00964A80 PC1.1 0x007152D0 PC1.0 0x00715530 XB1.0 ?.
    bool StartBlend(NiControllerSequence* pkDestSequence, float fDuration,
        float fDestFrame, int iPriority, float fSourceWeight,
        float fDestWeight, NiControllerSequence* pkTimeSyncSeq);
    // Text-key overload. Name src: Gamebryo 1.2
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool StartBlend(NiControllerSequence* pkDestSequence, float fDuration,
        const char* pcDestTextKey, int iPriority, float fSourceWeight,
        float fDestWeight, NiControllerSequence* pkTimeSyncSeq);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x006C9E00 XB1.2.1 0x8266AE68 PC1.2 0x00964B50 PC1.1 0x007153A0 PC1.0 0x00715600 XB1.0 ?.
    bool StartMorph(NiControllerSequence* pkDestSequence, float fDuration,
        int iPriority, float fSourceWeight, float fDestWeight);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006C94E0 XB1.2.1 0x8266A640 PC1.2 0x00964230 PC1.1 0x00714A20 PC1.0 0x00714C80 XB1.0 ?.
    UInt32 AddInterpolator(NiInterpolator* pkInterpolator, const IDTag& kIDTag);
    UInt32 AddInterpolator(NiInterpolator* pkInterpolator, const char* pcAVObjectName, const char* pcPropertyType,
        const char* pcCtlrType, const char* pcCtlrID, const char* pcInterpolatorID);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x006CA8E0 XB1.2.1 0x8266C600 PC1.2 0x00965630 PC1.1 0x00715E60 PC1.0 0x007160C0 XB1.0 ?.
    bool AddNameControllerPair(const char* objectName, NiInterpController* controller);

private:
    // Bethesda: the animation-group sequence reuses the private clone and resolve helpers.
    friend class BSAnimGroupSequence;
protected:
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006C70A0 XB1.2.1 0x826696C8 PC1.2 0x00961DF0 PC1.1 0x00712760 PC1.0 0x00712960 XB1.0 ?.
    void CopyMembers(NiControllerSequence* pkDest, NiCloningProcess& kCloning);
public:
    // Clears dest's interpolators and arrays, then copies this sequence into it.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006C9420 XB1.2.1 0x8266A020 PC1.2 0x00964170 PC1.1 0x00714960 PC1.0 0x00714B60 XB1.0 ?.
    void CopySequenceMembers(NiControllerSequence* pDest, NiCloningProcess& kCloning);
protected:
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006C6A50 XB1.2.1 0x826678D8 PC1.2 0x009617A0 PC1.1 0x00712150 PC1.0 0x00712350 XB1.0 ?.
    void AttachInterpolators(char cPriority);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006C6AC0 XB1.2.1 0x82667998 PC1.2 0x00961810 PC1.1 0x007121C0 PC1.0 0x007123C0 XB1.0 ?.
    void DetachInterpolators();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006C6110 XB1.2.1 ? PC1.2 0x00960EB0 PC1.1 0x00711840 PC1.0 0x00711A90 XB1.0 ?.
    bool VerifyDependencies(NiControllerSequence* pkSequence);
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006C6ED0 XB1.2.1 0x82667B80 PC1.2 0x00961C20 PC1.1 0x00712570 PC1.0 0x00712770 XB1.0 ?.
    bool VerifyMatchingMorphKeys(NiControllerSequence* pkTimeSyncSeq);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006C8580 XB1.2.1 0x82669450 PC1.2 0x009632D0 PC1.1 0x00713B40 PC1.0 0x00713D40 XB1.0 ?.
    bool ReallocateArrays();
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006CA160 XB1.2.1 0x8266B220 PC1.2 0x00964EB0 PC1.1 0x007156E0 PC1.0 0x00715940 XB1.0 ?.
    bool ConvertOldNameControllerPair(const char* pcObjectName,
        NiInterpController* pkController);
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006C8220 XB1.2.1 0x8266A718 PC1.2 0x00962F70 PC1.1 0x007137F0 PC1.0 0x007139F0 XB1.0 ?.
    bool ResolveTransformInterpolators(NiAVObject* pkRoot,
        NiAVObjectPalette* pkObjectPalette);
private:
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x006C6910 XB1.2.1 0x82668EC8 PC1.2 0x00961660 PC1.1 0x00712020 PC1.0 0x00712220 XB1.0 ?.
    void RebindMultiTargetTransformInterpolators(NiAVObject* root);
protected:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006C6DC0 XB1.2.1 ? PC1.2 0x00961B10 PC1.1 0x00712460 PC1.0 0x00712660 XB1.0 ?.
    void SetInterpsWeightAndTime(float fWeight, float fEaseSpinner, float fTime);

public:
    // Public in Gamebryo 1.2; NiActorManager calls them.
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006C5FC0 XB1.2.1 0x82667A60 PC1.2 0x00960D60 PC1.1 0x00711750 PC1.0 0x007119A0 XB1.0 ?.
    float ComputeScaledTime(float fTime, bool bStoreLastTime = true);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006C6B30 XB1.2.1 0x82669048 PC1.2 0x00961880 PC1.1 0x00712230 PC1.0 0x00712430 XB1.0 ?.
    float FindCorrespondingMorphFrame(NiControllerSequence* pkSourceSequence,
        float fSourceSequenceTime);
    // Name src: OR PDB. Body: Gamebryo 1.2 donor
    // without m_fPhase, which 2.0 does not have.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetTimeAt(const char* pcTextKey, float fCurrentTime = 0.0f);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetKeyTimeAt(const char* pcTextKey) const;
    static const float INVALID_TIME;
    // Not in the exe. Moves the app-time bases of an active sequence by afDelta, so that it keeps its pose and
    // timing when the clock that drives it is moved by afDelta (TES::LoadGame rebasing fCellAppTime). m_fLastTime
    // and m_fDestFrame are sequence-local and stay; m_fStartTime/m_fEndTime are app times only while easing or
    // transitioning, and m_fEndTime is still a duration while m_fStartTime is unset.
    void ShiftTimeBase(float afDelta)
    {
        if (m_eState == INACTIVE)
            return;
        if (m_fOffset != -3.402823466e+38F)
            m_fOffset -= afDelta;
        if (m_eState != ANIMATING && m_fStartTime != -3.402823466e+38F)
        {
            m_fStartTime += afDelta;
            m_fEndTime += afDelta;
        }
    }

protected:
    char* m_pcName;                                      // 08. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiArraySize;                                // 0C. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiArrayGrowBy;                              // 10. Name src: Gamebryo 1.2.2.6
    InterpArrayItem* m_pkInterpArray;                    // 14. Name src: Gamebryo 1.2.2.6
    IDTag* m_pkIDTagArray;                               // 18. Name src: Gamebryo 1.2.2.6
    float m_fSeqWeight;                                  // 1C. Name src: Gamebryo 1.2.2.6
    NiPointer<NiTextKeyExtraData> m_spTextKeys;          // 20. Name src: Gamebryo 1.2.2.6
    NiTimeController::CycleType m_eCycleType;            // 24. Name src: Gamebryo 1.2.2.6
    float m_fFrequency;                                  // 28. Name src: Gamebryo 1.2.2.6
    float m_fBeginKeyTime;                               // 2C. Name src: Gamebryo 1.2.2.6
    float m_fEndKeyTime;                                 // 30. Name src: Gamebryo 1.2.2.6
    float m_fLastTime;                                   // 34. Name src: Gamebryo 1.2.2.6
    float m_fWeightedLastTime;                           // 38. Name src: Gamebryo 1.2.2.6
    float m_fLastScaledTime;                             // 3C. Name src: Gamebryo 1.2.2.6
    NiControllerManager* m_pkOwner;                      // 40. Name src: Gamebryo 1.2.2.6
    AnimState m_eState;                                  // 44. Name src: Gamebryo 1.2.2.6
    float m_fOffset;                                     // 48. Name src: Gamebryo 1.2.2.6
    float m_fStartTime;                                  // 4C. Name src: Gamebryo 1.2.2.6
    float m_fEndTime;                                    // 50. Name src: Gamebryo 1.2.2.6
    float m_fDestFrame;                                  // 54. Name src: Gamebryo 1.2.2.6
    NiControllerSequence* m_pkPartnerSequence;           // 58. Name src: Gamebryo 1.2.2.6
    char* m_pcAccumRoot;                             // 5C. Name src: Gamebryo 1.2.2.6
    NiAVObject* m_pkAccumRoot;                           // 60. Name src: Gamebryo 1.2.2.6
    NiPointer<NiStringPalette> m_spStringPalette;         // 64. Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetName(const char* pcName);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ResetSequence();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetArrayGrowBy(unsigned int uiArrayGrowBy);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void GetInterpInfoAt(unsigned int uiIndex, const char*& pcAVObjectName,
            const char*& pcPropertyType, const char*& pcCtlrType,
            const char*& pcCtlrID, const char*& pcInterpolatorID);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiObjectNET* GetTargetAt(unsigned int uiIndex) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetIDTagCount();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetControllerAt(NiInterpController* pkInterpCtlr,
            unsigned int uiIndex);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetArraySize(UInt32 aArraySize) { m_uiArraySize = aArraySize; }

    // Name src: OR PDB. Args src: FNV PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool AddNameControllerPair(const char* pcObjectName,
            NiTimeController* pkController);

    // Name src: OR PDB. Args src: FNV PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool CanSyncTo(NiControllerSequence* pkTargetSequence);

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetBeginKeyTimeDivFreq() const;

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetKeyTimeAtDivFreq(const char* kTextKey) const;

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RemoveNameControllerPair(unsigned int uiIndex);

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ReplaceInterpolatorAt(NiInterpolator* pkInterp, 
            unsigned int uiIndex);

protected:
    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SortByBlendInterpolator();
public:
};

// Type location src: inferred.
struct NiControllerSequenceLayoutCheck
{
};

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.inl"

// Name src: OR PDB. Args src: FNV PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiControllerSequence::AddNameControllerPair(
    const char* pcObjectName, NiTimeController* pkController)
{
    // This function is deprecated. The new AddInterpolator function should
    // be used instead. This function will still work, although it will
    // convert old-style name/controller pairs into interpolators and ID tags.

    // NOTE: This function will change the cycle type, frequency, and
    // play backwards properties of the controller passed in to match the
    // sequence.

    if (!pcObjectName || !pkController ||
        !NiInterpController::IsKindOf(&NiInterpController::ms_RTTI, pkController))
    {
        return false;
    }

    // Ensure that controller properties match sequence properties.
    pkController->SetCycleType(m_eCycleType);
    pkController->SetFrequency(m_fFrequency);
    pkController->SetPlayBackwards(false);

    NiInterpController* pkInterpCtlr = (NiInterpController*) pkController;

    bool bSuccess = ConvertOldNameControllerPair(pcObjectName, pkInterpCtlr);

    return bSuccess;
}

// Name src: OR PDB. Args src: FNV PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiControllerSequence::CanSyncTo(NiControllerSequence* pkTargetSequence)
{
    if (!pkTargetSequence)
        return false;

    if (!VerifyDependencies(pkTargetSequence) ||
        !VerifyMatchingMorphKeys(pkTargetSequence))
    {
        return false;
    }

    return true;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiControllerSequence::GetBeginKeyTimeDivFreq() const
{
    return TimeDivFreq(m_fBeginKeyTime);
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiControllerSequence::GetKeyTimeAtDivFreq(
    const char* kTextKey) const
{
    float fTime = GetKeyTimeAt(kTextKey);

    if (fTime == INVALID_TIME)
        return INVALID_TIME;

    return TimeDivFreq(fTime);
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiControllerSequence::RemoveNameControllerPair(unsigned int uiIndex)
{
    // This function is deprecated. The new RemoveInterpolator function
    // should be used instead.

    RemoveInterpolator(uiIndex);
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiControllerSequence::ReplaceInterpolatorAt(NiInterpolator* pkInterp, 
    unsigned int uiIndex)
{
    assert(uiIndex < m_uiArraySize);
    m_pkInterpArray[uiIndex].m_spInterpolator = pkInterp;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiControllerSequence::SortByBlendInterpolator()
{
    for (unsigned int uiIndex = 0; uiIndex < m_uiArraySize; uiIndex++)
    {
        NiBlendInterpolator* pkCurInterp = m_pkInterpArray[uiIndex]
            .m_pkBlendInterp;
        InterpArrayItem kTempItem = m_pkInterpArray[uiIndex];
        IDTag kTempIDTag = m_pkIDTagArray[uiIndex];

        for (unsigned int uiSort = 0; uiSort < uiIndex; uiSort++)
        {
            if (m_pkInterpArray[uiSort].m_pkBlendInterp > pkCurInterp)
            {
                m_pkInterpArray[uiIndex] = m_pkInterpArray[uiSort];
                m_pkIDTagArray[uiIndex] = m_pkIDTagArray[uiSort];
                m_pkInterpArray[uiSort] = kTempItem;
                m_pkIDTagArray[uiSort] = kTempIDTag;
                pkCurInterp = m_pkInterpArray[uiIndex].m_pkBlendInterp;
                kTempItem = m_pkInterpArray[uiIndex];
                kTempIDTag = m_pkIDTagArray[uiIndex];
            }
        }
    }
}

#endif
