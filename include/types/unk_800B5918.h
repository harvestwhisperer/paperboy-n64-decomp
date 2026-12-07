#ifndef UNK_800B5918_H
#define UNK_800B5918_H

#include "common.h"
#include "types/unk_800B55D8.h"

class Unk_80128FD8;

// The state of the 18 buttons of Unk_800B5918: an event `e` is button e / 2, pressed when e is
// even and released when it is odd.
struct Unk_800B5918_Buttons {
    /* 0x00 */ u32 time;
    /* 0x04 */ s32 down[18];
    /* 0x4C */ u32 stamp[18]; // time of the last change

    void clear() asm("func_800D71AC");
    void set(s32 event, s32 isDown, u32 t) asm("func_800D7180");
    s32 getDown(s32 event) asm("func_800D7160");
    u32 getStamp(s32 event) asm("func_800D7140");
};
SIZE_ASSERT(Unk_800B5918_Buttons, 0x94);

// One action of the controls screen: its id and name ("Go", "Jump", "Zoom", ...).
struct Unk_800B5918_Action {
    /* 0x0 */ u16 id;
    /* 0x2 */ char name[12];
};
SIZE_ASSERT(Unk_800B5918_Action, 0xE);

// One controller button: its name ("CCST", "CCA", "CCB", "CCCN", ...) and code.
struct Unk_800B5918_Button {
    /* 0x0 */ char name[6];
    /* 0x6 */ u16 code;
};
SIZE_ASSERT(Unk_800B5918_Button, 0x8);

// The player's controls (tu_9E530; vtable _vt.12Unk_800B5918, built by tu_86D20's func_800BE9EC): turns
// the queued controller events into calls on the player (`player`, D_80128FD8), through the
// button layout the game context selects (D_80127938), or replays a recording (D_801272E0).
class Unk_800B5918 : public Unk_800B55D8 {
  public:
    /* 0x068 */ Unk_800B5918_Buttons cur;
    /* 0x0FC */ Unk_800B5918_Buttons prev;
    /* 0x190 */ Unk_80128FD8* player;

    // vfunc5 is declared first: the vtable is emitted with it (any compiled virtual would do).
    virtual void vfunc5() asm("func_800D6F44");
    s32 func_800D6150(s32 event, u32 time) asm("func_800D6150");
    virtual s32 vfunc3() asm("func_800D69CC");
    u32 func_800D6CC0(u16 code) asm("func_800D6CC0");
    void func_800D6D84() asm("func_800D6D84");
    Unk_800B5918_Button* func_800D6E18(u16 i) asm("func_800D6E18");
    u16 func_800D6E30(s32 i) asm("func_800D6E30");
    char* func_800D6E4C(u16 id) asm("func_800D6E4C");
    u8 func_800D6E90(u16 i) asm("func_800D6E90");
    virtual void vfunc4(s32 a1) asm("func_800D6EAC");
    virtual void vfunc2() asm("func_800D6F4C");
    virtual void vfunc1() asm("func_800D6F9C");
    void func_800D7030(u32 now) asm("func_800D7030");
    void func_800D7110(u32 t) asm("func_800D7110");
};
SIZE_ASSERT(Unk_800B5918, 0x194);

#endif
