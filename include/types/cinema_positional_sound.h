#ifndef CINEMA_POSITIONAL_SOUND_H
#define CINEMA_POSITIONAL_SOUND_H

#include "common.h"
#include "types/cinema_sound.h"

class MusSoundSource;

// CinemaPositionalSound::flags bits.
#define CINESOUND_POSITION 0x1      // at `pos`
#define CINESOUND_FOLLOW_OBJECT 0x2
#define CINESOUND_JOINT 0x4         // at joint `joint`
#define CINESOUND_PLAYING 0x8

// A positioned sound scene element (cinema_positional_sound): the sound element's effect played as a sound
// source (MusSoundSource) at a fixed position, at the attached object or at a joint of the
// attached jointed model, following it while it plays.
class CinemaPositionalSound : public CinemaSound {
  public:
    /* 0x30 */ MusSoundSource* sound;
    /* 0x34 */ f32 minDist;  // token 0x37
    /* 0x38 */ f32 maxDist;  // token 0x38
    /* 0x3C */ Vec3f pos;    // token 0x39
    /* 0x48 */ s32 flags;    // CINESOUND_*
    /* 0x4C */ s32 joint;

    CinemaPositionalSound();
    virtual void begin();
    virtual void startAt(Vec3f* pos, Vec3f* a, Vec3f* b);
    virtual void attachEntity(GolWorldEntity* entity);
    virtual void attachJointed(GolModelEntity* jointed);
    virtual void stop();

    void parsePositional(GolFileParser* parser, CinemaScene* player);
    void updatePositional();
    void startSourceAt(Vec3f* pos);
    void resetPositional();
    void initPositional();
};
SIZE_ASSERT(CinemaPositionalSound, 0x50);

#endif
