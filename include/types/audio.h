#ifndef TYPES_AUDIO_H
#define TYPES_AUDIO_H

#include "common.h"
#include "types/mus_song.h"
#include "lib/libmus/src/libmus.h"
#include "types/audio_driver.h"
#include "types/sound_source.h"
#include "types/mus_sound_voice.h"
#include "types/mus_sound_source.h"

class GameComponent;
class GameSessionBase;
class GolDirEntry;
class GolFileSource;
class RomFile;
class Unk_8000C74C;
class GolApp;
class GolPlatform;
class N64Platform;
class N64App;
class GolDrawState;
class GolCommonDrawState;
class N64FrameBuffer;
class N64DrawState;
class MusSong;
class MusicBank;
class MusMusicBank;
class AudioDriver;
class MusAudioDriver;
class GameMusic;

class MusicBank {
  public:
    /* 0x00 */ u32 songCount;
    /* 0x04 */ // vtable

    MusicBank();
    virtual ~MusicBank();
    virtual void load(const char*) = 0;
    virtual void unload() = 0;
    virtual s32 isLoaded() = 0;
    virtual MusSong* createSong(s32) = 0;
    virtual void destroySong(MusSong*) = 0;
    virtual class MusAudioDriver* getDriver() = 0;

    u32 getSongCount();
};

class MusMusicBank : public MusicBank {
  public:
    /* 0x08 */ class MusAudioDriver* owner;
    /* 0x0C */ MusMusicBank* next;
    /* 0x10 */ u8* songNames;
    /* 0x14 */ MusSong* songs;

    MusMusicBank();
    virtual MusAudioDriver* getDriver();
    virtual ~MusMusicBank();
    virtual void load(const char*);
    virtual void unload();
    virtual s32 isLoaded();
    virtual MusSong* createSong(s32);
    virtual void destroySong(MusSong*);

    MusAudioDriver* getOwner();
    void setOwner(MusAudioDriver*);
    void setNext(MusMusicBank*);
    MusMusicBank* getNext();

    void readSongNames(RomFile*);
    void resumeSongs();
    void pauseSongs();
};

// Places MusSoundBank's vptr before its data.
class SoundBank {
  public:
    /* 0x00 */ // vtable

    virtual void load(const char* name) = 0;
    virtual void unload() = 0;
    virtual s32 isLoaded() = 0;
    virtual s32 getEffectCount() = 0;
    virtual void playEffect(s32 effect) = 0;
    virtual MusSoundVoice* createVoice(s32 effect) = 0;
    virtual void destroyVoice(MusSoundVoice*) = 0;
    virtual void playEffectAt(s32 effect, Vec3f* pos, f32 minDist, f32 maxDist, f32 volume, f32 pitch) = 0;
    virtual MusSoundSource* createSource(s32 effect) = 0;
    virtual void destroySource(MusSoundSource*) = 0;
    virtual class MusAudioDriver* getDriver() = 0;
};

// A sound bank (`<name>.ptr`/`.bfx`/`.wbk`) with its voices, 0x1B24 bytes (paperboy-n64 `Node2`).
class MusSoundBank : public SoundBank {
  public:
    /* 0x0004 */ s32 numEffects;
    /* 0x0008 */ class MusAudioDriver* owner;
    /* 0x000C */ MusSoundBank* next;
    /* 0x0010 */ MusSoundVoice* voices;  // allocated voices, linked by next
    /* 0x0014 */ MusSoundSource* sources; // allocated positioned sounds, linked by next
    /* 0x0018 */ MusSoundVoice voicePool[48];
    /* 0x0798 */ MusSoundSource sourcePool[48];
    /* 0x1B18 */ u8* ptrBank;
    /* 0x1B1C */ u8* waveBank;
    /* 0x1B20 */ u8* fxBank;

    MusSoundBank();
    virtual void load(const char* name);
    virtual void unload();
    virtual s32 isLoaded();
    virtual s32 getEffectCount();
    virtual void playEffect(s32 effect);
    virtual MusSoundVoice* createVoice(s32 effect);
    virtual void destroyVoice(MusSoundVoice*);
    virtual void playEffectAt(s32 effect, Vec3f* pos, f32 minDist, f32 maxDist, f32 volume, f32 pitch);
    virtual MusSoundSource* createSource(s32 effect);
    virtual void destroySource(MusSoundSource*);
    virtual class MusAudioDriver* getDriver();
    virtual ~MusSoundBank();

    void poll();
    void update(SoundListener* listeners);
    void pause();
    void resume();
    void clear();
    u8* getFxBank();
    u8* getPtrBank();
    class MusAudioDriver* getOwner();
    void setOwner(class MusAudioDriver*);
    void setNext(MusSoundBank*);
    MusSoundBank* getNext();
};
SIZE_ASSERT(MusSoundBank, 0x1B24);

// A named sound-effect set: a sound bank and, per effect, an 8-character name and a flag
// (sfx_set; the tables in sfx_set_table hold them).
class SfxSet {
  public:
    /* 0x00 */ s32 loaded;
    /* 0x04 */ u32 count;
    /* 0x08 */ MusSoundBank* bank;
    /* 0x0C */ char (*names)[8];
    /* 0x10 */ s32* loops;

    SfxSet();
    ~SfxSet();
    s32 findEffect(const char* name);
    void freeNames();
    void setEffectName(const char* name, u16 i, s32 flag);
    void allocateNames(u32 count);
    void unload();
    void load(const char* name, u8 slot);
};
SIZE_ASSERT(SfxSet, 0x14);

class SfxSound;  // types/sfx.h

// Eight empty virtuals; no constructor stores the vtable (null_sound_voice).
class NullSoundVoice {
  public:
    /* 0x00 */ // vtable

    virtual void start();
    virtual void stop();
    virtual s32 isPlaying();
    virtual void setVolume();
    virtual void setPan();
    virtual void setPitch();
    virtual void setPriority();
    virtual s32 getBank();
};

class MusAudioDriver : public AudioDriver {
  public:
    /* 0x18 */ musConfig config;
    /* 0x5C */ u8* heap;
    /* 0x60 */ u8* ptrbank;
    /* 0x64 */ u8* wbk;
    /* 0x68 */ MusMusicBank* musicBanks;
    /* 0x6C */ class MusSoundBank* soundBanks;
    /* 0x70 */ s32 paused;
    /* 0x74 */ void* sched;

    MusAudioDriver();
    virtual ~MusAudioDriver();
    virtual s32 init(s32 channels);
    virtual void shutdown();
    virtual void pauseAll();
    virtual void resumeAll();
    virtual MusMusicBank* createMusicBank();
    virtual void destroyMusicBank(MusMusicBank*);
    virtual class MusSoundBank* createSoundBank();
    virtual void destroySoundBank(MusSoundBank*);
    virtual SoundListener* createListener();
    virtual void destroyListener(SoundListener*);
    virtual void update(s32 dt);

    void syncAudioThread();

    void setScheduler(void* arg);
    s32 getChannelCount();
    s32 isPaused();
    void clear();
};

class GameMusic : public MusAudioDriver {
  public:
    /* 0x78 */ s32 isOpen;
    /* 0x7C */ MusMusicBank* musicBank;
    /* 0x80 */ MusSong* song;

    GameMusic();
    virtual ~GameMusic();

    void stopSong();
    MusSong* playSong(s32 track);
    void close();
    void open(s32 channels);
    static GameMusic* instance();
};

#endif
