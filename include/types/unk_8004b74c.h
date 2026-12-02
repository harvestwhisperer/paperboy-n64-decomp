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
    void func_8004B898(u8 volume) asm("func_8004B898");
    void func_8004B8E4() asm("func_8004B8E4");
    void func_8004B928(s32 track, s32 loop) asm("func_8004B928");
    void func_8004B9CC() asm("func_8004B9CC");
    void func_8004B9D8() asm("func_8004B9D8");
    ~Unk_8004BA10();
    Unk_8004BA10() asm("__12Unk_8004BA10");
};
SIZE_ASSERT(Unk_8004BA10, 0x10);

class Unk_8004C4B0; // a sound bank (tu_4CD90)
class Unk_8004D350; // the sound effect banks' owner (tu_4D370)

/* The loaded sound sets (tu_4D0D0), singleton D_80076D40; Unk_8004D350 holds one. An effect
 * id is (set << 16) | index. */
class Unk_8004C74C {
  public:
    /* 0x0 */ s32 active;
    /* 0x4 */ u8 count;
    /* 0x8 */ Unk_8004C4B0* banks[3];

    void func_8004C4D0(u8 slot, u32 count) asm("func_8004C4D0");
    void func_8004C4FC(const char* name, u8 slot, u16 i, s32 flag) asm("func_8004C4FC");
    void func_8004C530() asm("func_8004C530");
    s32 func_8004C590(const char* name) asm("func_8004C590");
    void func_8004C618(const char* name) asm("func_8004C618");
    void func_8004C67C() asm("func_8004C67C");
    void func_8004C714() asm("func_8004C714");
    ~Unk_8004C74C();
    Unk_8004C74C() asm("__12Unk_8004C74C");
};
SIZE_ASSERT(Unk_8004C74C, 0x14);

/* The sound front end (tu_4C060), singleton D_80076B50: the sound effect banks ("General",
 * the level's, "ui") and the music player. */
class Unk_8004B74C {
  public:
    /* 0x00 */ s32 active;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ Unk_8004D350* sounds;
    /* 0x0C */ Unk_8004BA10* music;
    /* 0x10 */ s32 unk10;

    void func_8004B460() asm("func_8004B460");
    void func_8004B594() asm("func_8004B594");
    s32 func_8004B5B4() asm("func_8004B5B4");
    void func_8004B5C0() asm("func_8004B5C0");
    void func_8004B5FC() asm("func_8004B5FC");
    void func_8004B63C(s32 arg) asm("func_8004B63C");
    void func_8004B69C() asm("func_8004B69C");
    void func_8004B700() asm("func_8004B700");
    ~Unk_8004B74C();
    Unk_8004B74C() asm("__12Unk_8004B74C");
};
SIZE_ASSERT(Unk_8004B74C, 0x14);

#endif
