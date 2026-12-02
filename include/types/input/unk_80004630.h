#ifndef INPUT_UNK_80004630_H
#define INPUT_UNK_80004630_H

#include "common.h"
#include "types/input/input_device.h"

// Places Unk_80004630's vptr before its data: an InputDevice listener's button events.
class Unk_80004630_Base {
  public:
    /* 0x00 */ // vtable

    virtual s32 vfunc1(InputDevice* dev, s32 code, s32 userData) = 0;
    virtual s32 vfunc2(InputDevice* dev, s32 code, s32 userData) = 0;
    virtual s32 vfunc3(InputDevice* dev, s32 code, s32 userData) = 0;
};

// An InputDevice listener that turns four direction buttons (up/right/down/left in `codes`)
// into one of eight directions (1 = codes[0], odd = one button, even = two adjacent), and
// reports direction changes to the device's handler as 0x5<id><dir> codes. Releases settle
// after 50 time units (func_80042804).
class Unk_80004630 : public Unk_80004630_Base {
  public:
    /* 0x04 */ s32 active;
    /* 0x08 */ s32 codes[4];
    /* 0x18 */ s32 direction;
    /* 0x1C */ s32 id;
    /* 0x20 */ u32 settleTime;

    s32 vfunc1(InputDevice* dev, s32 code, s32 userData) asm("func_800422A4");
    s32 vfunc2(InputDevice* dev, s32 code, s32 userData) asm("func_800425A8");
    s32 vfunc3(InputDevice* dev, s32 code, s32 userData) asm("func_80042444");
    virtual ~Unk_80004630();
#if defined(VERSION_PAL)
#else
    virtual void vfunc5() asm("func_80039D68");
#endif

    Unk_80004630();
    s32 func_80042190(InputDevice* dev) asm("func_80042190");
    s32 func_8004267C(InputDevice* dev, s32 code) asm("func_8004267C");
    s32 func_800427E4(s32 index) asm("func_800427E4");
    s32 func_80042910() asm("func_80042910");
    void func_8004295C(s32 id, s32 code0, s32 code1, s32 code2, s32 code3) asm("func_8004295C");
    void func_80042984() asm("func_80042984");
    s32 func_80042A38() asm("func_80042A38");
    s32 func_80042A44() asm("func_80042A44");
};
SIZE_ASSERT(Unk_80004630, 0x24);

#endif
