#ifndef UNK_800EADD0_H
#define UNK_800EADD0_H

#include "common.h"

class Unk_800BA688;

// tu_B2220: the tutorial (one instance, D_80128630; the level state makes it for the first
// level of a game). Each step shows its text (D_80128634[step]) on the "DUMY" object under the
// "TBOX" box until the player does what it asks (the player's `actions` bits) or, for the
// timed steps, until its time is up; then the box closes (`showing` 0) and after two seconds
// the next step starts.
class Unk_800EADD0 {
  public:
    /* 0x00 */ s32 step;    // 0..18; 18 is the end
    /* 0x04 */ s32 showing; // the step's text is up
    /* 0x08 */ Unk_800BA688* player;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 timer;   // ms
    /* 0x14 */ s32 hidden;  // tested by the level table (tu_94AA0) on level 0

    Unk_800EADD0() asm("func_800EADD0");
    ~Unk_800EADD0();

    void func_800E9E40(s32 dt) asm("func_800E9E40"); // update
    void func_800EA0DC() asm("func_800EA0DC");        // draw
    void func_800EA24C(s32 dt) asm("func_800EA24C");
    void func_800EA2D0(s32 dt) asm("func_800EA2D0");
    void func_800EA33C(s32 dt) asm("func_800EA33C");
    void func_800EA3D0(s32 dt) asm("func_800EA3D0");
    void func_800EA440(s32 dt) asm("func_800EA440");
    void func_800EA4AC(s32 dt) asm("func_800EA4AC");
    void func_800EA514(s32 dt) asm("func_800EA514");
    void func_800EA570(s32 dt) asm("func_800EA570");
    void func_800EA5CC(s32 dt) asm("func_800EA5CC");
    void func_800EA628(s32 dt) asm("func_800EA628");
    void func_800EA684(s32 dt) asm("func_800EA684");
    void func_800EA6E0(s32 dt) asm("func_800EA6E0");
    void func_800EA73C(s32 dt) asm("func_800EA73C");
    void func_800EA7E4() asm("func_800EA7E4");                 // next step
    void func_800EA7F4(s32 dt) asm("func_800EA7F4");           // advances the timer
    void func_800EA80C(s32 dt, s32 duration) asm("func_800EA80C");
    void func_800EA884() asm("func_800EA884");                 // closes the box
    void func_800EA8C8() asm("func_800EA8C8");                 // stops the tutorial's pause
    void func_800EA958(s32 step) asm("func_800EA958");         // starts a step
    void func_800EA9E4() asm("func_800EA9E4");
    void func_800EAA58() asm("func_800EAA58");
    void func_800EAACC() asm("func_800EAACC");
    void func_800EAB24() asm("func_800EAB24");
    void func_800EAB78() asm("func_800EAB78");
    void func_800EABCC() asm("func_800EABCC");
    void func_800EAC20() asm("func_800EAC20");
    void func_800EAC74() asm("func_800EAC74");
    void func_800EACA4() asm("func_800EACA4");
    void func_800EACD4() asm("func_800EACD4");
    void func_800EAD1C() asm("func_800EAD1C");
    void func_800EAD4C() asm("func_800EAD4C");
    void func_800EAD7C() asm("func_800EAD7C");
    void func_800EAD84(s32 arg) asm("func_800EAD84");          // starts the tutorial
};
SIZE_ASSERT(Unk_800EADD0, 0x18);

#endif
