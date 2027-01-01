// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiStream.h).
#ifndef GAMEBRYO_NISTREAM_H
#define GAMEBRYO_NISTREAM_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturePalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTSet.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiBinaryStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSemaphore.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiThreadProcedure.h"
#include <stddef.h>
#include "TESShared/BSTexturePalette.h"
#include "Types.h"

class NiObject;
class NiObjectGroup;
class NiAVObject;
class NiSearchPath;
class NiThread;
template <class Value> class NiTStringPointerMap;

// Name src: OR PDB; member name inferred
// Type location src: FNV PDB.
struct BSStreamHeader
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSStreamHeader() : uiVersion(0xB)
    {
        pAuthor[0] = '\0';
        pProcessScript[0] = '\0';
        pExportScript[0] = '\0';
    }
    UInt32 uiVersion;                    // 00 Bethesda extension. Name src: OR PDB
    char pAuthor[64];                       // 04. Name src: OR PDB
    char pProcessScript[64];                   // 44. Name src: OR PDB
    char pExportScript[64];                   // 84. Name src: OR PDB
};

// Reads and writes NIF files. Only the members used so far are laid out.
// Type location src: OR PDB.
// CLASS NiStream. Name src: EXE
class NiStream
{
    template <class T> friend void NiStreamLoadBinary(NiStream& stream, T& value);
    template <class T> friend void NiStreamSaveBinary(NiStream& stream, const T& value);
    template <class T> friend void NiStreamLoadBinary(NiStream& stream, T* values, unsigned int count);
    template <class T> friend void NiStreamSaveBinary(NiStream& stream, const T* values, unsigned int count);
protected:
    // GLOBAL PC1.2.1 0x00B3FB88 XB1.2.1 ? PC1.2 0x00BA4A88 PC1.1 0x00B62208 PC1.0 0x00B48588 XB1.0 ?. Name src: OR PDB
    static const UInt32 ms_uiNifMinUserDefinedVersion;
    // GLOBAL PC1.2.1 0x00B3FB8C XB1.2.1 ? PC1.2 0x00BA4A8C PC1.1 0x00AE600C PC1.0 0x00AD09FC XB1.0 ?. Name src: OR PDB
    static NiSemaphore m_kSemaphore;
public:
    // Type location src: FNV PDB.
    // CLASS NiStream::BackgroundLoadProcedure. Name src: OR PDB
    class BackgroundLoadProcedure : public NiThreadProcedure
    {
    public:
        BackgroundLoadProcedure(NiStream* pkStream);
        virtual UInt32 ThreadProcedure(void* pvArg);
        virtual ~BackgroundLoadProcedure();
        NiStream* m_pkStream; // 04. Name src: Gamebryo 2.3.0.1
    };
    // Gamebryo 2.3.0.1 NiStream error codes.
    enum
    {
        STREAM_OKAY,
        FILE_NOT_LOADED,
        NOT_NIF_FILE,
        OLDER_VERSION,
        LATER_VERSION,
        NO_CREATE_FUNCTION,
        ENDIAN_MISMATCH
    };
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetLastError() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiSearchPath* GetSearchPath() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTexturePalette* GetTexturePalette() const;
    // Name src: Gamebryo 1.2.2.6
    void SetTexturePalette(NiTexturePalette* pkTexturePalette);
    typedef NiObject* (*CreateFunction)();
    typedef void (*PostProcessFunction)(NiStream&, NiObject*);

    // Type location src: OR PDB.
    enum ThreadStatus
    {
        IDLE = 0,
        LOADING = 1,
        CANCELLING = 2,
        PAUSING = 3,
        PAUSED = 4
    };

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00714710 XB1.2.1 0x82604F40 PC1.2 0x008DFDA0 PC1.1 0x0070FA10 PC1.0 0x0070FC70 XB1.0 ?.
    static void _SDMInit();
    static void _SDMShutdown();
    static NiObject* CreateObjectByRTTI(const char* pcRTTI);
    static SInt32 RegisterLoader(const char* pcClassName,
        CreateFunction pfnFunc);
    static void UnregisterLoader(const char* pcClassName);
    static void RegisterPostProcessFunction(PostProcessFunction pfnFunc);
    static void UnregisterPostProcessFunction(PostProcessFunction pfnFunc);

    NiStream();
    virtual ~NiStream();

    // Keep the authentic overload declaration order.
    virtual bool Load(const char* pcFileName);
    virtual bool Save(const char* pcFileName);
    virtual bool Load(char* pcBuffer, SInt32 iBufferSize);
    virtual bool Save(char*& pcBuffer, SInt32& iBufferSize);
    virtual bool Load(NiBinaryStream* pkIstr);
    virtual bool Save(NiBinaryStream* pkOstr);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void BackgroundLoadOnExit();
    virtual bool RegisterSaveObject(NiObject* pkObject);
    // Replaces the stream object at its current load index (slot 09).
    virtual void ChangeObject(NiObject* pkNewObject);
    // Original virtual slots 0A-0B.
    virtual UInt32 GetLinkIDFromObject(const NiObject* pkObject);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x004363E0 XB1.2.1 0x82159ED8 PC1.2 0x00436170 PC1.1 0x00434530 PC1.0 0x004345C0 XB1.0 ?.
    virtual void SaveLinkID(const NiObject* pkObject);
    virtual void SetTexture(char* pcURL, NiTexture* pkTexture);
    NiTexture* GetTexture(char* pcURL, NiTexture* pkSelf) const;
#ifdef VIBLIVION
    NiPointer<NiTexture> GetTexturePtr(char* pcURL, NiTexture* pkSelf) const;
#endif
protected:
    virtual bool LoadHeader();
    virtual void SaveHeader();
    virtual bool LoadStream();
    virtual bool SaveStream();
    virtual void RegisterObjects();
    virtual void LoadTopLevelObjects();
    virtual void SaveTopLevelObjects();
    virtual bool LoadObject();

    void LoadObjectGroups();
    bool LoadRTTI();
    void SaveRTTI();
    void UpdateObjectGroups();
    void SaveObjectGroups();

public:
    static UInt32 GetVersionFromString(const char* pcVersionString);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static UInt32 GetVersion(UInt32 major, UInt32 minor, UInt32 patch, UInt32 internal);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetFileVersion() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetObjectCount() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiObject* GetObjectAt(UInt32 index) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetLastNiAVObjectFlags() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetLastNiAVObjectFlags(UInt16 usFlags);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetLastNiTimeControllerFlags() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetLastNiTimeControllerFlags(UInt16 usFlags);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetLastNiPropertyFlags() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetLastNiPropertyFlags(UInt16 usFlags);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetFileName();

    void InsertObject(NiObject* pkObject);

    void RemoveAllObjects();

    void ReadLinkID();
    NiObject* GetObjectFromLinkID();
    UInt32 GetNumberOfLinkIDs();
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetLinkCount();
    NiObject* ResolveLinkID();
    unsigned int ReadMultipleLinkIDs();
    void SetNumberOfLinkIDs(unsigned int uiLinks);
    NiObjectGroup* GetGroupFromID(UInt32 index) const;
    UInt32 GetIDFromGroup(NiObjectGroup* pkGroup) const;
    void SaveCString(const char* pcString);
    void LoadCString(char*& pcString);
protected:
    void DoThreadPause();
    // Descriptive name: this variant reads into caller-owned storage.
    void LoadRTTIString(char* pcString);
    // Loading arrays/cursors reset operation.
    void FreeLoadData();

    // GLOBAL PC1.2.1 0x00B3FC00 XB1.2.1 ? PC1.2 0x00BA4B00 PC1.1 0x00B62280 PC1.0 0x00B48600 XB1.0 ?. Name src: OR PDB
    static NiCriticalSection ms_kCleanupCriticalSection;
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void LockCleanupSection();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void UnlockCleanupSection();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ResetLastErrorInfo();
    // Optional factory override for the stream search path.
    typedef NiSearchPath* (*CreateSearchPathFunction)();
    static CreateSearchPathFunction ms_pfnCreateSearchPath;
protected:
    // GLOBAL PC1.2.1 0x00B3FB80 XB1.2.1 0x82A85380 PC1.2 0x00BA4A80 PC1.1 0x00B62200 PC1.0 0x00B48580 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static NiTStringPointerMap<CreateFunction>* ms_pkLoaders;
    // GLOBAL PC1.2.1 0x00B3FB84 XB1.2.1 0x82A85384 PC1.2 0x00BA4A84 PC1.1 0x00B62204 PC1.0 0x00B48584 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static NiTArray<PostProcessFunction>* ms_pkPostProcessFunctions;

public:
    BSStreamHeader m_BSStreamHeader;                     // 004. Name src: OR PDB
protected:
    NiTArray<NiObjectGroup*> m_kGroups;             // 0C8. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiNifFileVersion;                      // 0D8. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiNifFileUserDefinedVersion;           // 0DC. Name src: Gamebryo 1.2.2.6
    char m_acFileName[0x104];                      // 0E0. Name src: Gamebryo 1.2.2.6
    bool m_bSaveLittleEndian;                     // 1E4. Name src: Gamebryo 2.3.0.1
    bool m_bSourceIsLittleEndian;                   // 1E5. Name src: Gamebryo 2.3.0.1
    NiSearchPath* m_pkSearchPath;                   // 1E8. Name src: Gamebryo 1.2.2.6
    NiTLargeArray<NiPointer<NiObject> > m_kObjects; // 1EC. Name src: Gamebryo 1.2.2.6
    NiTLargeArray<NiPointer<NiObject> > m_kTopObjects; // 204. Name src: Gamebryo 1.2.2.6
    NiBinaryStream* m_pkIstr;                       // 21C. Name src: Gamebryo 1.2.2.6
    NiBinaryStream* m_pkOstr;                       // 220. Name src: Gamebryo 1.2.2.6
    NiTSet<unsigned int> m_kLinkIDs;                // 224. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiLinkIndex;                          // 230. Name src: Gamebryo 1.2.2.6
public:
protected:
    NiTSet<unsigned int> m_kLinkIDBlocks;          // 234. Name src: Gamebryo 1.2.2.6
public:
protected:
    UInt32 m_uiLinkBlockIndex;                     // 240. Name src: Gamebryo 1.2.2.6
    NiTPointerMap<const NiObject*, unsigned int> m_kRegisterMap; // 244. Name src: Gamebryo 1.2.2.6
    NiPointer<NiTexturePalette> m_spTexturePalette;       // 254. Name src: Gamebryo 1.2.2.6
    union
    {
        struct
        {
            UInt8 m_ucOldAVObjectFlagsLow;  // Name src: inferred
            UInt8 m_ucOldSwitchNodeFlags;  // Name src: inferred
        };
        UInt16 m_usNiAVObjectFlags;  // Name src: Gamebryo 1.2.2.6
    };
    UInt16 m_usNiTimeControllerFlags;              // 25A controller flags before 10.0.1.3. Name src: Gamebryo 1.2.2.6
    UInt16 m_usNiPropertyFlags;                    // 25C property flags from files before 10.0.1.2. Name src: Gamebryo 1.2.2.6
    ThreadStatus m_eBackgroundLoadStatus;   // 260. Name src: Gamebryo 1.2.2.6
    bool m_bBackgroundLoadExitStatus;               // 264. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiLoad;                            // 268. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiLink;                      // 26C. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiPostLink;                  // 270. Name src: Gamebryo 1.2.2.6
    NiThread* m_pkThread;              // 274. Name src: Gamebryo 2.3.0.1
    BackgroundLoadProcedure* m_pkBGLoadProc; // 278. Name src: Gamebryo 2.3.0.1
    char m_acLastLoadedRTTI[260];                    // 27C. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiLastError;                           // 380. Name src: Gamebryo 1.2.2.6
    char m_acLastErrorMessage[260];                 // 384. Name src: Gamebryo 1.2.2.6

public:
    void SetLastError(UInt32 error);

protected:
    void RTTIError(const char* pcRTTI);
    void SetSelectiveUpdateFlagsForOldVersions();
    void SetSelectiveUpdateFlagsTTTFRecursive(NiAVObject* pkAVObject);

public:
    // Switch node flags read from files before 10.0.1.2 (high byte of the old NiAVObject flags).
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned char GetOldSwitchNodeFlags() const { return (unsigned char)(m_usNiAVObjectFlags >> 8); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool BackgroundLoadGetExitStatus() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetFileUserDefinedVersion() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetLastErrorMessage() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBinaryStream& Istr();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBinaryStream& Ostr();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetLastLoadedRTTI() const;
    typedef NiObject* (*CreateFunction)();
    typedef void (*PostProcessFunction)(NiStream&, NiObject*);
protected:
    // GLOBAL PC1.2.1 0x00B26DF4 XB1.2.1 ? PC1.2 0x00B2DA14 PC1.1 0x00AE6004 PC1.0 0x00AD09F4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static const unsigned int ms_uiNifMaxVersion;
    // GLOBAL PC1.2.1 0x00B26DF8 XB1.2.1 ? PC1.2 0x00B2DA18 PC1.1 0x00AE6008 PC1.0 0x00AD09F8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static const unsigned int ms_uiNifMaxUserDefinedVersion;
    // GLOBAL PC1.2.1 0x00B26DF0 XB1.2.1 ? PC1.2 0x00B2DA10 PC1.1 0x00AE6000 PC1.0 0x00AD09F0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static const unsigned int ms_uiNifMinVersion;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSearchPath(NiSearchPath* aSearchPath) { m_pkSearchPath = aSearchPath; }
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiStream::BackgroundLoadGetExitStatus() const
{
    return m_bBackgroundLoadExitStatus;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiStream::GetFileUserDefinedVersion() const
{
    return m_uiNifFileUserDefinedVersion;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const char* NiStream::GetLastErrorMessage() const
{
    return m_acLastErrorMessage;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiBinaryStream& NiStream::Istr()
{
    return *m_pkIstr;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiBinaryStream& NiStream::Ostr()
{
    return *m_pkOstr;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const char* NiStream::GetLastLoadedRTTI() const
{
    return m_acLastErrorMessage;
}

// Type location src: inferred.
struct NiStreamLayoutCheck
{
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
void NiStreamLoadEnum(NiStream& stream, T& value)
{
    int iValue;
    NiStreamLoadBinary(stream, iValue);
    value = (T)iValue;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
void NiStreamSaveEnum(NiStream& stream, const T& value)
{
    NiStreamSaveBinary(stream, *reinterpret_cast<const int*>(&value));
}
void NiStreamLoadChars(NiStream& stream, char* values, UInt32 count);
// Name src: inferred.
// FUNCTION PC1.2.1 0x006DE270 XB1.2.1 ? PC1.2 0x006D0300 PC1.1 - PC1.0 - XB1.0 ?.
void NiStreamLoadFloats(NiStream& stream, float* values,
    UInt32 count);
// Name src: inferred.
// FUNCTION PC1.2.1 0x006DE2B0 XB1.2.1 ? PC1.2 0x006D0320 PC1.1 - PC1.0 - XB1.0 ?.
void NiStreamSaveFloats(NiStream& stream,
    const float* values, UInt32 count);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(stream.m_pkIstr, &value, 1);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
void NiStreamSaveBinary(NiStream& stream, const T& value)
{
    NiBinaryStreamSave(stream.m_pkOstr, &value, 1);
}

// Arrays of count elements.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
inline void NiStreamLoadBinary(NiStream& stream, T* values, unsigned int count)
{
    NiBinaryStreamLoad(stream.m_pkIstr, values, count);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
inline void NiStreamSaveBinary(NiStream& stream, const T* values, unsigned int count)
{
    NiBinaryStreamSave(stream.m_pkOstr, values, count);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiStreamLoadBinary(NiStream& stream, void* values,
    unsigned int numEls, unsigned int* componentSizes,
    unsigned int numComponents)
{
    NiBinaryStreamLoad(&stream.Istr(), values, numEls, componentSizes,
        numComponents);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiStreamSaveBinary(NiStream& stream, const void* values,
    unsigned int numEls, unsigned int* componentSizes,
    unsigned int numComponents)
{
    NiBinaryStreamSave(&stream.Ostr(), values, numEls, componentSizes,
        numComponents);
}

#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.inl"

#endif
