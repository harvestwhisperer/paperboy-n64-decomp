#ifndef AUDIO_DRIVER_H
#define AUDIO_DRIVER_H

#include "common.h"
#include "types/vector.h"

class MusMusicBank;
class MusSoundBank;

// A 0x50-byte sound listener: position, velocity, three orientation axes, the speed of sound
// for the Doppler shift (paperboy-n64 `Node3`).
class SoundListener {
  public:
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f vel;
    /* 0x18 */ Vec3f forward;
    /* 0x24 */ Vec3f up;
    /* 0x30 */ Vec3f left;
    /* 0x3C */ f32 speedOfSound;
    /* 0x40 */ f32 maxSpeed;
    /* 0x44 */ s32 changed;
    /* 0x48 */ SoundListener* next;       // the player's list of listeners (`listeners`)
    /* 0x4C */ SoundListener* activeNext; // the player's active listeners (`activeListeners`)

    SoundListener();
};
SIZE_ASSERT(SoundListener, 0x50);

// AudioDriver::flags bits.
#define AUDIO_INITIALIZED 0x1
#define AUDIO_2 0x2             // never set
#define AUDIO_MONO 0x4

// The sound player's interface: libmus setup, music groups, sound banks, listeners.
class AudioDriver {
  public:
    /* 0x00 */ s32 flags;                 // AUDIO_*
    /* 0x04 */ SoundListener* listeners;       // listeners, linked by next
    /* 0x08 */ SoundListener* activeListeners;       // active listeners, linked by activeNext
    /* 0x0C */ f32 soundVolume;
    /* 0x10 */ f32 musicVolume;
    /* 0x14 */ // vtable

    AudioDriver();
    virtual ~AudioDriver();
    virtual s32 init(s32 channels) = 0;
    virtual void shutdown();
    virtual void pauseAll() = 0;
    virtual void resumeAll() = 0;
    virtual MusMusicBank* createMusicBank() = 0;
    virtual void destroyMusicBank(MusMusicBank*) = 0;
    virtual MusSoundBank* createSoundBank() = 0;
    virtual void destroySoundBank(MusSoundBank*) = 0;
    virtual SoundListener* createListener() = 0;
    virtual void destroyListener(SoundListener*) = 0;
    virtual void activateListener(SoundListener*);
    virtual void deactivateListener(SoundListener*);
    virtual void update(s32 dt) = 0;

    SoundListener* removeListener(SoundListener*);
    void addListener(SoundListener*);
    void setSoundVolume(f32);
    void setMusicVolume(f32);
    f32 getSoundVolume();
    f32 getMusicVolume();
    s32 isInitialized();
    s32 func_8003C9A0() asm("func_8003C9A0");
    void setMono();
    void setStereo();
    s32 isMono();
};

inline void AudioDriver::setSoundVolume(f32 x) {
    this->soundVolume = x;
}

inline void AudioDriver::setMusicVolume(f32 x) {
    this->musicVolume = x;
}

inline f32 AudioDriver::getSoundVolume() {
    return this->soundVolume;
}

inline f32 AudioDriver::getMusicVolume() {
    return this->musicVolume;
}

inline s32 AudioDriver::isInitialized() {
    return this->flags & AUDIO_INITIALIZED;
}

inline s32 AudioDriver::func_8003C9A0() {
    return this->flags & AUDIO_2;
}

inline void AudioDriver::setMono() {
    this->flags |= AUDIO_MONO;
}

inline void AudioDriver::setStereo() {
    this->flags &= ~AUDIO_MONO;
}

inline s32 AudioDriver::isMono() {
    return this->flags & AUDIO_MONO;
}

// The song player's interface (`MusSong`).
class Song {
  public:
    /* 0x00 */ // vtable

    virtual ~Song();
    virtual s32 play(s32 loop) = 0;
    virtual void stop() = 0;
    virtual void pause() = 0;
    virtual void resume() = 0;
    virtual s32 isPlaying() = 0;
    virtual void setVolume(f32 volume) = 0;
    virtual void setPan(f32 pan) = 0;
    virtual void vfunc8() = 0;
    virtual void setTempo(u16 tempo) = 0;
};

#endif
