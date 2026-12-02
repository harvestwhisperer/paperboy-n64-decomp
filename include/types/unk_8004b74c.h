#ifndef UNK_8004B74C_H
#define UNK_8004B74C_H

/* The game's sound front end (tu_4C060, tu_4C370, tu_4C630, tu_4D0D0): global singletons that
 * load sound banks and play music and positional sound effects through the audio objects of
 * types/audio.h. Classes are named after their constructors. */

#include "common.h"
#include "types/audio.h"

/* The music player (tu_4C370), singleton D_80076D20: the playing track's handle and volume
 * flags. */
class Unk_8004BA10 {
  public:
    /* 0x0 */ s32 active;
    /* 0x4 */ Unk_80004028* music;
    /* 0x8 */ u8 flags; // 0x01..0x08: reasons to lower the volume; 0x20: volume to update
    /* 0xC */ s32 track;

    void func_8004B770() asm("func_8004B770");
    void func_8004B898(s32 volume) asm("func_8004B898");
    void func_8004B8E4() asm("func_8004B8E4");
    void func_8004B928(s32 track, s32 arg) asm("func_8004B928");
    void func_8004B9CC() asm("func_8004B9CC");
    void func_8004B9D8() asm("func_8004B9D8");
    ~Unk_8004BA10();
    Unk_8004BA10() asm("func_8004BA10");
};
SIZE_ASSERT(Unk_8004BA10, 0x10);

#endif
