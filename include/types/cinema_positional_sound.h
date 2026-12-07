#ifndef CINEMA_POSITIONAL_SOUND_H
#define CINEMA_POSITIONAL_SOUND_H

// The vtable stays asm (INCLUDE_RODATA in cinema_positional_sound) while the constructor and destructor wait
// for their names: this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/cinema_sound.h"

class MusSoundSource;

// A positioned sound scene element (cinema_positional_sound): the sound element's effect played as a sound
// source (MusSoundSource) at a fixed position, at the attached object or at a joint of the
// attached jointed model, following it while it plays.
class CinemaPositionalSound : public CinemaSound {
  public:
    /* 0x30 */ MusSoundSource* sound;
    /* 0x34 */ f32 minDist;  // token 0x37
    /* 0x38 */ f32 maxDist;  // token 0x38
    /* 0x3C */ Vec3f pos;    // token 0x39
    /* 0x48 */ s32 flags;    // 1: at `pos` (0x39), 2: at the object (0x3A), 4: at joint `joint` (0x3B), 8: playing
    /* 0x4C */ s32 joint;

    CinemaPositionalSound();
    virtual ~CinemaPositionalSound();  // func_8013315C: the compiler's implicit body (only the base destructor)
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
