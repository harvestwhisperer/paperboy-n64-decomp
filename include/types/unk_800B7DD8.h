#ifndef UNK_800B7DD8_H
#define UNK_800B7DD8_H

// The vtable stays asm (INCLUDE_RODATA in tu_B1CC0) until the class's constructor, destructor
// and vtable carry their mangled names: this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/unk_800B7570.h"

// How an Unk_800B7DD8 draws its caption.
struct Unk_800B7DD8_Style {
    /* 0x0 */ u8 colour; // 7 and above: 0
    /* 0x1 */ u8 scale;  // percent; 0xFF: 1.0
};

// What an Unk_800B7DD8's unk6C points to: the names of its objects, then how its caption
// (`text`) blinks and scrolls.
struct Unk_800B7DD8_Desc {
    /* 0x00 */ char names[11][5];
    /* 0x37 */ u8 pad37[0x4B - 0x37];
    /* 0x4B */ Unk_800B7DD8_Style style;
    /* 0x4D */ u8 pad4D[3];
    /* 0x50 */ s32 unk50;       // set by func_800E7990 when the caption's time is up
    /* 0x54 */ s32 blinks;
    /* 0x58 */ s32 scrolls;
    /* 0x5C */ s32 onTime;      // blinking: time shown
    /* 0x60 */ s32 offTime;     // blinking: time hidden
    /* 0x64 */ s32 duration;    // 0: forever
    /* 0x68 */ f32 scrollStep;
    /* 0x6C */ s32 direction;   // 0: up, 1: down
    /* 0x70 */ f32 top;
    /* 0x74 */ f32 bottom;
    /* 0x78 */ f32 start;
    /* 0x7C */ char text[0x3C];
    /* 0xB8 */ f32 delay;       // before the caption shows
};

// tu_B1CC0's menu item (vtable _vt.12Unk_800B7DD8, constructor __12Unk_800B7DD8, destructor _._12Unk_800B7DD8):
// a caption that blinks (on/off times) or scrolls between two heights, for a time, after a
// delay.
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

    void func_800E9A60(s32 dt, Unk_800B7DD8_Desc* desc) asm("func_800E9A60"); // blinks
    void func_800E9C30(s32 dt, Unk_800B7DD8_Desc* desc) asm("func_800E9C30"); // scrolls
    void func_800E9DBC(s32 elapsed) asm("func_800E9DBC");
};
SIZE_ASSERT(Unk_800B7DD8, 0x198);

#endif
