#ifndef MUS_SOUND_VOICE_H
#define MUS_SOUND_VOICE_H

// Interface only: mus_sound_voice keeps the vtable as asm, so its functions keep their ROM order.
#pragma interface

#include "common.h"
#include "lib/libmus/src/libmus.h"

class MusSoundBank;

// Places MusSoundVoice's vptr before its data.
class SoundVoice {
  public:
    /* 0x00 */ // vtable

    virtual void start(s32 loop) = 0;
    virtual void stop() = 0;
    virtual s32 isPlaying() = 0;
    virtual void setVolume(f32 volume) = 0;
    virtual void setPan(f32 pan) = 0;
    virtual void setPitch(f32 pitch) = 0;
    virtual void setPriority(s32 priority) = 0;
    virtual class MusSoundBank* getBank() = 0;
};

// A sound effect voice: one libmus effect handle of a sound bank (mus_sound_voice).
class MusSoundVoice : public SoundVoice {
  public:
    /* 0x04 */ class MusSoundBank* bank;
    /* 0x08 */ MusSoundVoice* next;
    /* 0x0C */ s32 flags;  // 1 in use, 2 playing, 4 looping, 8 paused
    /* 0x10 */ s32 volume; // 0..0x100
    /* 0x14 */ s32 pan;    // 0..0x100
    /* 0x18 */ f32 freqOffset;
    /* 0x1C */ s32 priority;
    /* 0x20 */ s32 effect;
    /* 0x24 */ musHandle handle;

    MusSoundVoice();
    virtual void start(s32 loop);
    virtual void stop();
    virtual s32 isPlaying();
    virtual void setVolume(f32 volume);
    virtual void setPan(f32 pan);
    virtual void setPitch(f32 pitch);
    virtual void setPriority(s32 priority);
    virtual class MusSoundBank* getBank();
    virtual ~MusSoundVoice();

    void resume();
    void pause();
    void poll();
    void release();
    void init(s32 effect);
    class MusSoundBank* getOwner();
    s32 isInUse();
    void setOwner(class MusSoundBank*);
    void setNext(MusSoundVoice*);
    MusSoundVoice* getNext();
};
SIZE_ASSERT(MusSoundVoice, 0x28);

#endif
