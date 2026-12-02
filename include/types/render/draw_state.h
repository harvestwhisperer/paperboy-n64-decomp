#ifndef TYPES_RENDER_DRAW_STATE_H
#define TYPES_RENDER_DRAW_STATE_H

#include "common.h"
extern "C" {
#include "PR/sched.h"
}
#include "types/gol_surface.h"
#include "types/render/gol_render_device.h"

class Unk_800009F0;
class Unk_80000680;
class GolDirEntry;
class GolFileSource;
class Unk_8000C780;
class Unk_8000C74C;
class GolApp;
class Unk_80000BF8;
class Unk_80003278;
class Unk_80000B78;
class Unk_80010A6C;
class GolDrawState;
class GolCommonDrawState;
class Unk_80002918;
class Unk_800025D0;
class Unk_80004028_Base;
class Unk_80004028;
class MusicGroupState;
class Unk_80003EC0;
class Unk_80003BF8;
class Unk_80003E38;
class Unk_80000830;

class Unk_80010A6C {
  public:
    /* 0x000 */ char pad0[0x44];
    /* 0x044 */ Unk_80010A6C* next;
    /* 0x048 */ char pad48[0x12C - 0x48];
    /* 0x12C */ // vtable

    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
};

// The surface GolDrawState::unk10 points at, seen through the slots GolDrawState calls. Its
// layout and slots 6/14/15 match GolDisplaySurface (GolSurface::unk22 at 0x22, vptr at 0x2C),
// but slot 6 takes an argument and slot 14 takes the draw state and full words here.
class Unk_80016840 {
  public:
    /* 0x00 */ char pad0[0x22];
    /* 0x22 */ u16 unk22;
    /* 0x24 */ char pad24[0x8];
    /* 0x2C */ // vtable

    virtual void vfunc1() = 0;
    virtual void vfunc2() = 0;
    virtual void vfunc3() = 0;
    virtual void vfunc4() = 0;
    virtual void vfunc5() = 0;
    virtual void vfunc6(s32) = 0;
    virtual void vfunc7() = 0;
    virtual void vfunc8() = 0;
    virtual void vfunc9() = 0;
    virtual void vfunc10() = 0;
    virtual void vfunc11() = 0;
    virtual void vfunc12() = 0;
    virtual void vfunc13() = 0;
    virtual s32 vfunc14(GolDrawState*, s32, s32, s32) = 0;
    virtual void vfunc15() = 0;
};

class GolDrawState {
  public:
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ void* unk10;
    /* 0x14 */ // vtable

    GolDrawState();
    virtual s32 vfunc1() = 0;
    virtual ~GolDrawState();
    virtual void vfunc3() asm("func_800168C8");
    virtual void vfunc4() asm("func_800168C0");
    virtual s32 vfunc5(s32, s32, s32, s32) asm("func_800169C8");
    virtual void vfunc6() asm("func_80016840");
    virtual void vfunc7() asm("func_80016890");
    virtual void vfunc8() asm("func_8001697C");
    virtual s32 vfunc9(s32, s32, s32, s32) asm("func_800168D0");

    s32 func_80016AB8() asm("func_80016AB8");
    s32 func_80016AC8() asm("func_80016AC8");
    s32 func_80016AD8() asm("func_80016AD8");
    s32 func_80016AE8() asm("func_80016AE8");
    s32 func_80016AF4() asm("func_80016AF4");
    s32 func_80016B00() asm("func_80016B00");
    s32 func_80016B0C() asm("func_80016B0C");
    s32 func_80016B18() asm("func_80016B18");
    s32 func_80016B24() asm("func_80016B24");
    s32 func_80016B30() asm("func_80016B30");
    s32 func_80016B3C() asm("func_80016B3C");
    s32 func_80016B48() asm("func_80016B48");
    s32 func_80016B54() asm("func_80016B54");
    s32 func_80016B60() asm("func_80016B60");
    s32 func_80016B6C() asm("func_80016B6C");
    s32 func_80016B78() asm("func_80016B78");
    s32 func_80016B84() asm("func_80016B84");
    s32 func_80016B90() asm("func_80016B90");
    void* func_80016B9C() asm("func_80016B9C");
};

class GolCommonDrawState : public GolDrawState {
  public:
    /* 0x18 */ Unk_80010A6C* unk18;
    /* 0x1C */ void* unk1C;

    GolCommonDrawState();
    virtual s32 vfunc5(s32, s32, s32, s32) asm("func_80010BC0");
    virtual void vfunc6() asm("func_80010B60");
    virtual void vfunc8() asm("func_80010B04");
    virtual s32 vfunc9(s32, s32, s32, s32) asm("func_80010A7C");
    virtual s32 vfunc10() = 0;
    virtual s32 vfunc11() asm("func_80010A00");
    virtual s32 vfunc12() asm("func_80010A08");
    virtual s32 vfunc13() asm("func_800109F8");
    virtual s32 vfunc14() asm("func_800109F0");
    virtual s32 vfunc15() asm("func_800109E8");
    virtual s32 vfunc16() asm("func_800109E0");
    virtual s32 vfunc17() asm("func_800109D8");
    virtual s32 vfunc18() asm("func_800109D0");
    virtual s32 vfunc19() asm("func_800109C8");
    virtual s32 vfunc20() asm("func_800109C0");
    virtual s32 vfunc21() asm("func_800109B8");
    virtual s32 vfunc22() asm("func_800109B0");
    virtual s32 vfunc23() asm("func_800109A8");
    virtual s32 vfunc24() asm("func_800109A0");
    virtual s32 vfunc25() asm("func_80010988");
    virtual s32 vfunc26() asm("func_80010970");
    virtual s32 vfunc27() asm("func_80010980");
    virtual s32 vfunc28() asm("func_80010998");
    virtual s32 vfunc29() asm("func_80010990");
    virtual s32 vfunc30() asm("func_80010978");
    virtual s32 vfunc31() asm("func_80010C6C");
    virtual s32 vfunc32() asm("func_80010C64");
    virtual s32 vfunc33() asm("func_80010C5C");

    void func_80010A10(Unk_80010A6C* node) asm("func_80010A10");
    void func_80010A6C(Unk_80010A6C* node) asm("func_80010A6C");
    void* func_80010C50() asm("func_80010C50");
};

// Double-buffered Surface177B0: owns a back buffer at unk38.
// Overrides vfunc2 (lock back buf), vfunc6 (swap front/back), vfunc13
// (memcpy front→back), vfunc14 (allocate + init dims), vfunc15 (free both).
class Unk_80002918 : public GolDisplaySurface {
  public:
    /* 0x38 */ u8* unk38;
    /* 0x3C */ s32 pad3C; // garbage / unused tail

    Unk_80002918();
    virtual ~Unk_80002918();

    virtual void vfunc2(u8** outAddr, s32* outPitch, s32 mode) asm("func_8002BE6C");
    virtual void vfunc6() asm("func_8002BEB8");
    virtual void vfunc13(void* ctx, s16 w, s16 h, s32 bpp) asm("func_8002BE34");
    virtual void vfunc14(void* buf, u16 w, u16 h, u32 bpp) asm("func_8002BF3C");
    virtual void vfunc15() asm("func_8002BED8");

    void __12Unk_8002BD80() asm("__12Unk_8002BD80");
    void func_8002BDA0(u32 color) asm("func_8002BDA0");
};

class Unk_800025D0 : public GolCommonDrawState {
  public:
    /* 0x20 */ OSSched scheduler;
    /* 0x2A8 */ Unk_80002918 inner1;
    /* 0x2E8 */ N64RenderContext inner2;
    /* 0xD038 */ s32 unkD038;
    /* 0xD03C */ s32 unkD03C;

    Unk_800025D0();
    virtual s32 vfunc1() asm("func_80029900");
    virtual ~Unk_800025D0();
    virtual void vfunc3() asm("func_80029B80");
    virtual void vfunc4() asm("func_80029B58");
    virtual s32 vfunc10() asm("func_80029BA4");

    void func_80029AEC() asm("func_80029AEC");
    void func_80029CDC() asm("func_80029CDC");
    s32 func_80029CEC() asm("func_80029CEC");
    OSSched* func_80029D00() asm("func_80029D00");
    OSMesgQueue* func_80029D08() asm("func_80029D08");
};

#endif
