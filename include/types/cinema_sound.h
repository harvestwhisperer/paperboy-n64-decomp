#ifndef CINEMA_SOUND_H
#define CINEMA_SOUND_H

// The vtable stays asm (INCLUDE_RODATA in cinema_sound) while the constructor and destructor wait
// for their names: this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/cinema_element.h"

struct GolFileParser;
class CinemaScene;
class SoundBank;
class MusSoundVoice;

// A sound scene element (cinema_sound): plays effect `effect` of one of the cinema player's sound
// banks with the parsed volume, pan, pitch, priority and loop flag, and stops when it ends.
class CinemaSound : public CinemaElement {
  public:
    /* 0x14 */ SoundBank* bank;  // token 0x30: bank index, effect
    /* 0x18 */ MusSoundVoice* voice;
    /* 0x1C */ f32 volume;               // token 0x32
    /* 0x20 */ s32 priority;             // token 0x31
    /* 0x24 */ f32 pitch;                // token 0x33
    /* 0x28 */ f32 pan;                  // token 0x34
    /* 0x2C */ u16 loop;                 // token 0x35
    /* 0x2E */ u16 effect;

    CinemaSound();
    virtual ~CinemaSound();  // func_80132944: the compiler's implicit body (only the base destructor)
    virtual void begin();
    virtual void stop();

    void update();
    void resetSound();
    s32 parseSoundToken(GolFileParser* parser, CinemaScene* player, s32 token);
    void parseSound(GolFileParser* parser, CinemaScene* player);
    void initSound();
    s32 hasBank();
};
SIZE_ASSERT(CinemaSound, 0x30);

#endif
