#ifndef UNK_800B7DD8_H
#define UNK_800B7DD8_H

// The vtable stays asm (INCLUDE_RODATA in tu_B1CC0): the compiler does not emit it where the
// ROM has it. This keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/unk_800B7570.h"

// tu_B1CC0's menu item (vtable _vt.12Unk_800B7DD8, constructor __12Unk_800B7DD8, destructor _._12Unk_800B7DD8):
// a caption that blinks (on/off times) or scrolls between two heights, for a time, after a
// delay. Its properties block is type 5 (Unk_800F1B78_Props5).
class Unk_800B7DD8 : public Unk_800B7570 {
  public:
    /* 0x184 */ s32 shown;
    /* 0x188 */ s32 timer;
    /* 0x18C */ f32 pos;
    /* 0x190 */ f32 delay;
    /* 0x194 */ s32 elapsed;

    Unk_800B7DD8() asm("__12Unk_800B7DD8");
    virtual ~Unk_800B7DD8();
    void vfunc24() asm("func_800E9C14");
    void vfunc26(s32 dt) asm("func_800E9D00");
    s32 vfunc27() asm("func_800E98E0");
    void vfunc57() asm("func_800E9D80");
    void vfunc60() asm("func_800E9B74");
    void vfunc61() asm("func_800E9E2C");
    void vfunc62() asm("func_800E9E24");
    s32 vfunc63() asm("func_800E9E1C");
    s32 vfunc65() asm("func_800E9E14");
    void vfunc64() asm("func_800E9E0C");
    void vfunc66() asm("func_800E9E04");
    s32 vfunc69() asm("func_800E9DFC");
    void vfunc70() asm("func_800E9DF4");
    s32 vfunc67() asm("func_800E9DEC");
    void vfunc68() asm("func_800E9DE4");
    void vfunc71() asm("func_800E9DDC");
    void vfunc72() asm("func_800E9DD4");
    void vfunc73() asm("func_800E9DCC");
    void vfunc74() asm("func_800E9DC4");

    void func_800E9A60(s32 dt, Unk_800F1B78_Props5* desc) asm("func_800E9A60"); // blinks
    void func_800E9C30(s32 dt, Unk_800F1B78_Props5* desc) asm("func_800E9C30"); // scrolls
    void func_800E9DBC(s32 elapsed) asm("func_800E9DBC");
};
SIZE_ASSERT(Unk_800B7DD8, 0x198);

#endif
