#ifndef SFX_H
#define SFX_H

#include "common.h"

// The sound-effect layer over the audio driver (tu_4D370 .. tu_4E790): named sounds
// (Unk_8004DB70) in one registry (Unk_8004DDA0), banks mapping 16-bit sound ids to them
// (Unk_8004D7A0, loaded from "GAMEDATA\AUDIO\<name>.SRB" by tu_4EE50's func_8004E250) in one
// bank list (Unk_8004DB44), and per-object handles (Unk_8004D5DC) that play a bank's sounds
// through the global player D_80076D50 (tu_4D370).

class Unk_8004D7A0;
class Unk_8004DB44;
class Unk_8004DDA0;
class Unk_8004DB70;

// The sound player (singleton D_80076D50): eight voices (0x34-byte objects of tu_4C630), the
// sound registry and the bank list.
class Unk_8004D350 {
  public:
    /* 0x00 */ s32 active;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ void* unkC;
    /* 0x10 */ Unk_8004DDA0* sounds;
    /* 0x14 */ Unk_8004DB44* banks;
    /* 0x18 */ void* voices;
    /* 0x1C */ s32 unk1C;

    void func_8004C8B8(s32 arg1, s32 group, s32 data, Unk_8004DB70* sound) asm("func_8004C8B8");
    void func_8004CCF4(s32 arg1, s32 group, s32 data, Unk_8004DB70* sound, f32 arg5) asm("func_8004CCF4");
    s32 func_8004CDC0(s32 arg1, s32 group, s32 data, Unk_8004DB70* sound) asm("func_8004CDC0");
    void func_8004D054(s32 group) asm("func_8004D054");
    void func_8004D0B8(s32 group) asm("func_8004D0B8");
};
SIZE_ASSERT(Unk_8004D350, 0x20);

// A named sound; sounds with the same name chain as variants through `variant`.
class Unk_8004DB70 {
  public:
    /* 0x00 */ Unk_8004DB70* next;
    /* 0x04 */ Unk_8004DB70* variant;
    /* 0x08 */ char name[8];
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 variantCount;

    Unk_8004DB70() asm("func_8004DB70");
};
SIZE_ASSERT(Unk_8004DB70, 0x20);

// The sound registry (singleton D_80076D80).
class Unk_8004DDA0 {
  public:
    /* 0x00 */ s32 active;
    /* 0x04 */ Unk_8004DB70* head;

    void func_8004DB90(s32 arg) asm("func_8004DB90");
    Unk_8004DB70* func_8004DBAC(s32 unused, const char* name) asm("func_8004DBAC");
    Unk_8004DB70* func_8004DC00(const char* name) asm("func_8004DC00");
    Unk_8004DB70* func_8004DC54(const char* name) asm("func_8004DC54");
    void func_8004DCF4() asm("func_8004DCF4");
    void func_8004DD68() asm("func_8004DD68");
    ~Unk_8004DDA0();
    Unk_8004DDA0() asm("func_8004DDA0");
};
SIZE_ASSERT(Unk_8004DDA0, 0x8);

// A sound bank: `count` sound ids and the sounds they play.
class Unk_8004D7A0 {
  public:
    /* 0x00 */ s32 loaded;
    /* 0x04 */ u16 count;
    /* 0x06 */ u16 unk6;
    /* 0x08 */ Unk_8004DB70** sounds;
    /* 0x0C */ u16* ids;
    /* 0x10 */ char name[8];

    void func_8004D5F0(s32 index, u16 id, Unk_8004DB70* sound) asm("func_8004D5F0");
    Unk_8004DB70* func_8004D614(u16 id) asm("func_8004D614");
    void func_8004D6B8(s32 count) asm("func_8004D6B8");
    void func_8004D704() asm("func_8004D704");
    void func_8004D758(const char* name) asm("func_8004D758");
    ~Unk_8004D7A0();
    Unk_8004D7A0() asm("func_8004D7A0");
};
SIZE_ASSERT(Unk_8004D7A0, 0x18);

// The loaded banks (singleton D_80076D70), grown 20 at a time.
class Unk_8004DB44 {
  public:
    /* 0x00 */ s32 active;
    /* 0x04 */ Unk_8004D7A0** banks;
    /* 0x08 */ u16 count;
    /* 0x0A */ u16 capacity;

    Unk_8004D7A0* func_8004D7C0(const char* name) asm("func_8004D7C0");
    void func_8004D908(const char* name) asm("func_8004D908");
    void func_8004D9EC() asm("func_8004D9EC");
    void func_8004DA68() asm("func_8004DA68");
    void func_8004DB0C() asm("func_8004DB0C");
    ~Unk_8004DB44();
    Unk_8004DB44() asm("func_8004DB44");
};
SIZE_ASSERT(Unk_8004DB44, 0xC);

// An object's handle on a bank: plays its sounds on the player's channel group `group`.
class Unk_8004D5DC {
  public:
    /* 0x00 */ s32 active;
    /* 0x04 */ s32 group;
    /* 0x08 */ Unk_8004D7A0* bank;

    void func_8004D380(s32 arg1, u16 id, f32 arg3) asm("func_8004D380");
    s32 func_8004D3EC(s32 arg1, u16 id) asm("func_8004D3EC");
    void func_8004D44C() asm("func_8004D44C");
    void func_8004D478() asm("func_8004D478");
    s32 func_8004D4A4(u16 id) asm("func_8004D4A4");
    void func_8004D4C8(s32 arg1, u16 id) asm("func_8004D4C8");
    void func_8004D524() asm("func_8004D524");
    void func_8004D560(const char* bankName, s32 group) asm("func_8004D560");
    ~Unk_8004D5DC();
    Unk_8004D5DC() asm("func_8004D5DC");
};
SIZE_ASSERT(Unk_8004D5DC, 0xC);

#endif
