#ifndef AUDIO_DRIVER_H
#define AUDIO_DRIVER_H

// sound_system_base holds this header's vtables and inline bodies (#pragma implementation).
#pragma interface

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
    /* 0x18 */ Vec3f unk18;
    /* 0x24 */ Vec3f unk24;
    /* 0x30 */ Vec3f unk30;
    /* 0x3C */ f32 speedOfSound;
    /* 0x40 */ f32 maxSpeed;
    /* 0x44 */ s32 unk44;
    /* 0x48 */ SoundListener* next;       // the player's list of listeners (unk4)
    /* 0x4C */ SoundListener* activeNext; // the player's active listeners (unk8)

    SoundListener();
};
SIZE_ASSERT(SoundListener, 0x50);

// The sound player's interface: libmus setup, music groups, sound banks, listeners.
class AudioDriver {
  public:
    /* 0x00 */ s32 unk0;                 // flags: 1 initialised, 2, 4
    /* 0x04 */ SoundListener* unk4;       // listeners, linked by next
    /* 0x08 */ SoundListener* unk8;       // active listeners, linked by activeNext
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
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
    void func_8003C9D8(f32) asm("func_8003C9D8");
    void func_8003C9D0(f32) asm("func_8003C9D0");
    f32 func_8003C9C4() asm("func_8003C9C4");
    f32 func_8003C9B8() asm("func_8003C9B8");
    s32 isInitialized();
    s32 func_8003C9A0() asm("func_8003C9A0");
    void func_8003C990() asm("func_8003C990");
    void func_8003C97C() asm("func_8003C97C");
    s32 func_8003C970() asm("func_8003C970");
};

inline void AudioDriver::func_8003C9D8(f32 x) {
    this->unkC = x;
}

inline void AudioDriver::func_8003C9D0(f32 x) {
    this->unk10 = x;
}

inline f32 AudioDriver::func_8003C9C4() {
    return this->unkC;
}

inline f32 AudioDriver::func_8003C9B8() {
    return this->unk10;
}

inline s32 AudioDriver::isInitialized() {
    return this->unk0 & 1;
}

inline s32 AudioDriver::func_8003C9A0() {
    return this->unk0 & 2;
}

inline void AudioDriver::func_8003C990() {
    this->unk0 |= 4;
}

inline void AudioDriver::func_8003C97C() {
    this->unk0 &= ~4;
}

inline s32 AudioDriver::func_8003C970() {
    return this->unk0 & 4;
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
