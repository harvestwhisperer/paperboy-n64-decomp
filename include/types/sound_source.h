#ifndef SOUND_SOURCE_H
#define SOUND_SOURCE_H

// Interface only: sound_source keeps the vtable as asm, so its functions keep their ROM order.
#pragma interface

#include "common.h"
#include "types/vector.h"
#include "types/audio_driver.h"

class MusSoundBank;

// A sound source: volume and pitch in; volume attenuated by distance, pan and Doppler pitch out
// (sound_source).
class SoundSource {
  public:
    /* 0x00 */ f32 volume;
    /* 0x04 */ f32 pitch;
    /* 0x08 */ f32 outVolume;
    /* 0x0C */ f32 outPan;
    /* 0x10 */ f32 outPitch;
    /* 0x14 */ Vec3f pos;
    /* 0x20 */ Vec3f vel;
    /* 0x2C */ f32 minDist2; // full volume up to this squared distance
    /* 0x30 */ f32 maxDist2; // silent from this squared distance
    /* 0x34 */ // vtable

    SoundSource();
    virtual ~SoundSource();
    virtual void start(s32 loop);
    virtual void stop();
    virtual s32 isPlaying();
    virtual class MusSoundBank* getBank();
    virtual void setPriority(s32 priority);
    virtual void update(SoundListener* listeners);

    void computeWithoutListener();
    void computeForListener(SoundListener* listener);
    f32 getVolume();
    void setVolume(f32 volume);
    void setDistances(f32 minDist, f32 maxDist);
    void getVelocity(Vec3f* out);
    void setVelocity(Vec3f* vel);
    void getPosition(Vec3f* out);
    void setPosition(Vec3f* pos);
    f32 getOutPan();
    f32 getOutPitch();
    f32 getPitch();
    void setPitch(f32 pitch);
    f32 getOutVolume();
};
SIZE_ASSERT(SoundSource, 0x38);

#endif
