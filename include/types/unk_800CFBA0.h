#ifndef UNK_800CFBA0_H
#define UNK_800CFBA0_H

// The event's inline members are emitted (global) in tu_97030.
#pragma interface

#include "common.h"

class Unk_800B1938;
class Unk_800B9300;

// A timed event of Unk_800CFBA0's queue (0x1C bytes): it fires at `time` (ms of the round,
// Unk_800CFBA0::clock) with `kind`/`arg` (func_800FB8D0), then `repeat` more times every
// `period` ms.
class Unk_800CFC7C {
  public:
    /* 0x00 */ s32 id;
    /* 0x04 */ u32 time;
    /* 0x08 */ s32 repeat;
    /* 0x0C */ u32 period;
    /* 0x10 */ s32 kind; // 0x27 when built
    /* 0x14 */ Unk_800CFC7C* next;
    /* 0x18 */ Unk_800B9300* arg; // the object whose script gets `kind`

    // Inline, defined in tu_97030.
    Unk_800CFC7C();
    ~Unk_800CFC7C();
    void func_800CFC24(Unk_800CFC7C* src);
};
SIZE_ASSERT(Unk_800CFC7C, 0x1C);

// tu_97030: the round's clock (one instance, D_801274D0; the game session's unk28): the time
// limit and what is left of it in seconds, the elapsed time in ms (slowed to a sixth while
// `slow` lasts), the frame rate, and a queue of timed events (`events`, kept sorted by time in
// `active`, the unused ones in `free`).
class Unk_800CFBA0 {
  public:
    /* 0x0000 */ s32 unk0;
    /* 0x0004 */ s32 unk4;       // 0x96 when built
    /* 0x0008 */ s32 unk8;
    /* 0x000C */ s32 slow;       // set: time runs at a sixth for `slowLeft` ms
    /* 0x0010 */ u32 slowLeft;
    /* 0x0014 */ s32 limit;      // seconds
    /* 0x0018 */ s32 unk18;      // 4, or 9 on a kind-7 level
    /* 0x001C */ s32 left;       // seconds: limit - elapsed / 1000
    /* 0x0020 */ s32 elapsed;    // ms
    /* 0x0024 */ u32 dt;         // ms of the last frame
    /* 0x0028 */ f32 dtSeconds;
    /* 0x002C */ s32 shown;      // `left` while positive
    /* 0x0030 */ s32 unk30;
    /* 0x0034 */ s32 running;
    /* 0x0038 */ s32 unk38;
    /* 0x003C */ u32 clock;      // ms, not slowed
    /* 0x0040 */ s32 unk40;
    /* 0x0044 */ s32 frames;
    /* 0x0048 */ f32 fps;
    /* 0x004C */ f32 rate;       // fps / 30, 0.5..1.5
    /* 0x0050 */ s32 unk50;
    /* 0x0054 */ s32 unk54;
    /* 0x0058 */ s32 lastId;
    /* 0x005C */ Unk_800CFC7C events[0x100];
    /* 0x1C5C */ Unk_800CFC7C* active;
    /* 0x1C60 */ Unk_800CFC7C* free;

    void func_800CEC50() asm("func_800CEC50");
    void func_800CED50() asm("func_800CED50");
    void func_800CEEFC(u32 dt) asm("func_800CEEFC");
    void func_800CF190() asm("func_800CF190");
    void func_800CF2D0(Unk_800CFC7C* event, s32 delay) asm("func_800CF2D0");
    void func_800CF558(s32 seconds) asm("func_800CF558");
    void func_800CF5B8() asm("func_800CF5B8");
    void func_800CF5C0() asm("func_800CF5C0");
    void func_800CF5C8() asm("func_800CF5C8");
    void func_800CF5FC() asm("func_800CF5FC");
    void func_800CF604() asm("func_800CF604");
    void func_800CF638() asm("func_800CF638");
    void func_800CF644() asm("func_800CF644");
    // The same function as tu_87F00 calls it, with an argument it ignores.
    void func_800CF644(Unk_800B1938* unused) asm("func_800CF644");
    void func_800CF708() asm("func_800CF708");
    void func_800CF710(Unk_800CFC7C* event) asm("func_800CF710");
    void func_800CF778(u32 dt) asm("func_800CF778");
    void func_800CF850(Unk_800CFC7C* event) asm("func_800CF850");
    Unk_800CFC7C* func_800CF8A8(s32 id) asm("func_800CF8A8");
    void func_800CF8DC(Unk_800CFC7C* event) asm("func_800CF8DC");
    Unk_800CFC7C* func_800CF9B0() asm("func_800CF9B0");
    void func_800CF9CC(Unk_800CFC7C* event) asm("func_800CF9CC");
    void func_800CF9E8() asm("func_800CF9E8");
    void func_800CFA14(u32 ms) asm("func_800CFA14");
    void func_800CFA4C(s32 seconds) asm("func_800CFA4C");
    void func_800CFA6C() asm("func_800CFA6C");
    void func_800CFAE4(s32 on) asm("func_800CFAE4");
    s32 func_800CFB3C() asm("func_800CFB3C");
    ~Unk_800CFBA0();
    Unk_800CFBA0() asm("__12Unk_800CFBA0");
};
SIZE_ASSERT(Unk_800CFBA0, 0x1C64);

#endif
