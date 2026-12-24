// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Audio/TESGameSoundHandle.h).
#ifndef OBLIVION_AUDIO_TESGAMESOUNDHANDLE_H
#define OBLIVION_AUDIO_TESGAMESOUNDHANDLE_H

// A playing sound.
// Type location src: OR PDB.
// CLASS TESGameSoundHandle. Name src: OR PDB
class TESGameSoundHandle
{
    // GLOBAL PC1.2.1 0x00B3C214 XB1.2.1 0x82AF16C0 PC1.2 0x00B3C214 PC1.1 0x00B00384 PC1.0 0x00AE67D4 XB1.0 ?. Name src: OR PDB
    static AudioManager* m_pAudioManager;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetAudioManager(AudioManager* a);
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006B7180 XB1.2.1 ? PC1.2 0x006B6B60 PC1.1 0x0069DE50 PC1.0 0x0069DE50 XB1.0 ?.
    TESGameSoundHandle(SInt32 aiID);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006B7260 XB1.2.1 0x82473118 PC1.2 0x006B6C40 PC1.1 0x0069DF60 PC1.0 0x0069DF60 XB1.0 ?.
    bool IsPlaying();
    HRESULT SetVolume(float volume);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006B7360 XB1.2.1 0x82473348 PC1.2 0x006B6D40 PC1.1 0x0069E050 PC1.0 0x0069E050 XB1.0 ?.
    HRESULT SetPosition(float x, float y, float z);
    // Length in milliseconds.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006B7340 XB1.2.1 0x824732D0 PC1.2 0x006B6D20 PC1.1 0x0069E030 PC1.0 0x0069E030 XB1.0 ?.
    UInt32 GetDuration();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006B72B0 XB1.2.1 0x824731A8 PC1.2 0x006B6C90 PC1.1 0x0069DFB0 PC1.0 0x0069DFB0 XB1.0 ?.
    HRESULT SetStaticAttenuation(UInt16 ausStaticAttenuation);
    HRESULT Play(bool abLoopPlayback);
    ~TESGameSoundHandle();
    // Whether the sound is playing.
    bool IsValid();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006B7240 XB1.2.1 0x82473098 PC1.2 0x006B6C20 PC1.1 0x0069DF40 PC1.0 0x0069DF40 XB1.0 ?.
    HRESULT Stop();
    // Stops the sound through the audio manager.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006B7220 XB1.2.1 0x82473018 PC1.2 0x006B6C00 PC1.1 0x0069DF20 PC1.0 0x0069DF20 XB1.0 ?.
    HRESULT Pause();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006B71C0 XB1.2.1 0x82472F18 PC1.2 0x006B6BA0 PC1.1 0x0069DEC0 PC1.0 0x0069DEC0 XB1.0 ?.
    HRESULT Play(SInt32 aiPlayFlags);
    // Volume of the sound through the audio manager.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006B72E0 XB1.2.1 ? PC1.2 0x006B6CC0 PC1.1 0x0069DFE0 PC1.0 0x0069DFE0 XB1.0 ?.
    float GetVolume();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006B71F0 XB1.2.1 0x82472F98 PC1.2 0x006B6BD0 PC1.1 0x0069DEF0 PC1.0 0x0069DEF0 XB1.0 ?.
    HRESULT PlayAfter(UInt32 aiDelay, SInt32 aiPlayFlags);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006B7310 XB1.2.1 0x82473238 PC1.2 0x006B6CF0 PC1.1 0x0069E000 PC1.0 0x0069E000 XB1.0 ?.
    HRESULT SetFrequency(float afNewFrequency);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006B73C0 XB1.2.1 ? PC1.2 0x006B6DA0 PC1.1 0x0069E0A0 PC1.0 0x0069E0A0 XB1.0 ?.
    HRESULT Release();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetID() { return m_iSoundID; }

#ifdef VIBLIVION
    static bool IsSilentVoiceEnabled();
    static float ComputeSilentVoiceDuration(SInt32 aiTextLength);
    static TESGameSoundHandle* CreateSilentVoice(float afDurationSeconds);
#endif

private:
    SInt32 m_iSoundID;                 // 00. Name src: OR PDB
};

#endif
