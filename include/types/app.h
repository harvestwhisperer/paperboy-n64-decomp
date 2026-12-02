#ifndef TYPES_APP_H
#define TYPES_APP_H

#include "common.h"
#include "types/gol_file_source.h"
#include "types/render/draw_state.h"
#include "types/n64_controller_system.h"
#include "types/heap.h"

class Unk_800009F0;
class Unk_80000680;
class GolDirEntry;
class GolFileSource;
class Unk_8000C780;
class Unk_8000C74C;
class GolApp;
class Unk_80000BF8;
class Unk_80003278;
class Unk_800034F8;
class Unk_80002BC8;
class Unk_80002C58;
class Unk_800BCC90;
class Unk_80000B78;
class N64Camera;
class Unk_80003140;
struct Unk_80003AD8;
class Unk_800034F8;
struct Unk_80002BC8;
struct Unk_80002C58;
class Unk_800BCC90;
class Unk_80003560;
struct Unk_80002A78;
class Unk_80002A08;
struct Unk_800031C0;
struct Unk_80002AC8;
class Unk_800029A8;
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

class Unk_8000C780; // func_80039420 (src/main/tu_39890.h) still returns this; it is an Unk_800025D0

class Unk_8000C74C {
  public:
    /* 0x00 */ // vtable

    virtual void vfunc1();
};

class GolApp {
  public:
    /* 0x00 */ s32 unk0;
    /* 0x04 */ Unk_80000AE0 io[1];
    /* 0x34 */ GolFileSource archives[1];
    /* 0x68 */ s32 unk68;
    /* 0x6C */ Unk_80003278* unk6C;
    /* 0x70 */ Unk_800025D0* unk70;
    /* 0x74 */ s32 unk74;
    /* 0x78 */ s32 unk78;
    /* 0x7C */ s32 unk7C;
    /* 0x80 */ s32 unk80;
    /* 0x84 */ s32 unk84;
    /* 0x88 */ Unk_8000C74C* unk88;
    /* 0x8C */ s32 unk8C;
    /* 0x90 */ u32 unk90;
    /* 0x94 */ u32 unk94;
    /* 0x98 */ s32 unk98;
    /* 0x9C */ // vtable

    GolApp();
    void func_8000C6C0() asm("func_8000C6C0");
    void func_8000C74C() asm("func_8000C74C");
    void func_8000C7AC() asm("func_8000C7AC");
    void func_8000C9B8() asm("func_8000C9B8");
    s32 func_8000C9F8() asm("func_8000C9F8");
    GolFileSource* func_8000CA04(s32 idx) asm("func_8000CA04");
    void func_8000CA24() asm("func_8000CA24");
    void func_8000CA38() asm("func_8000CA38");
    s32 func_8000CA48() asm("func_8000CA48");
    s32 func_8000CA54() asm("func_8000CA54");
    s32 func_8000CA60() asm("func_8000CA60");
    s32 func_8000CA6C() asm("func_8000CA6C");
    s32 func_8000CA78() asm("func_8000CA78");
    void func_8000CA84(s32 v) asm("func_8000CA84");
    s32 func_8000CA8C() asm("func_8000CA8C");
    s32 func_8000CA98() asm("func_8000CA98");
    s32 func_8000CAA4() asm("func_8000CAA4");
    s32 func_8000CAB0() asm("func_8000CAB0");
    s32 func_8000CABC() asm("func_8000CABC");
    Unk_800025D0* func_8000CAC8() asm("func_8000CAC8");
    Unk_80003278* func_8000CAD4() asm("func_8000CAD4");
    s32 func_8000CAE0() asm("func_8000CAE0");
    s32 func_8000CAF0() asm("func_8000CAF0");
    s32 func_8000CAFC() asm("func_8000CAFC");
    s32 func_8000CB08() asm("func_8000CB08");
    virtual ~GolApp();
    virtual void vfunc1() asm("func_8000C780");
    virtual void vfunc2(const char*, s32) = 0;
    virtual void vfunc3() = 0;
    virtual void vfunc4() = 0;
    virtual void vfunc5() = 0;
    virtual void vfunc6() = 0;
    virtual void vfunc7() = 0;
    virtual void vfunc8(s32, s32, s32, s32) asm("func_8000C71C");
    virtual s32 vfunc9(s32, s32, s32, s32) = 0;
    virtual void vfunc10() = 0;
    virtual void vfunc11() = 0;
    virtual s32 vfunc12() = 0;
    virtual N64ControllerSystem* vfunc13() = 0;
    virtual s32 vfunc14(s32) = 0;
};

class Unk_80000BF8 {
  public:
    /* 0x00 */ // vtable

    virtual ~Unk_80000BF8() {}
    // slot 1: the platform's draw state; slots 2-14 create platform objects, 15-27 delete them
    virtual Unk_800025D0* vfunc1() = 0;
    virtual Unk_80003AD8* vfunc2() = 0;
    virtual Unk_800034F8* vfunc3() = 0;
    virtual Unk_80002BC8* vfunc4() = 0;
    virtual Unk_80002C58* vfunc5() = 0;
    virtual Unk_80003140* vfunc6() = 0;
    virtual Unk_800BCC90* vfunc7() = 0;
    virtual N64Camera* vfunc8() = 0;
    virtual Unk_80003560* vfunc9() = 0;
    virtual Unk_80002A78* vfunc10() = 0;
    virtual Unk_80002A08* vfunc11() = 0;
    virtual Unk_800031C0* vfunc12() = 0;
    virtual Unk_80002AC8* vfunc13() = 0;
    virtual Unk_800029A8* vfunc14() = 0;
    virtual void vfunc15(Unk_80003AD8* obj) = 0;
    virtual void vfunc16(Unk_800034F8* obj) = 0;
    virtual void vfunc17(Unk_80002BC8* obj) = 0;
    virtual void vfunc18(Unk_80002C58* obj) = 0;
    virtual void vfunc19(Unk_80003140* obj) = 0;
    virtual void vfunc20(Unk_800BCC90* obj) = 0;
    virtual void vfunc21(N64Camera* camera) = 0;
    virtual void vfunc22(Unk_80003560* obj) = 0;
    virtual void vfunc23(Unk_80002A78* obj) = 0;
    virtual void vfunc24(Unk_80002A08* obj) = 0;
    virtual void vfunc25(Unk_800031C0* obj) = 0;
    virtual void vfunc26(Unk_80002AC8* obj) = 0;
    virtual void vfunc27(Unk_800029A8* obj) = 0;
};

// The N64 platform: its draw state and a factory for the platform's objects (camera, render
// device, textures, transform hierarchies, ...), each made with the heap D_80074080.
class Unk_80003278 : public Unk_80000BF8 {
  public:
    /* 0x0004 */ s32 unk4;
    /* 0x0008 */ Unk_800025D0 drawState;

    virtual Unk_800025D0* vfunc1() asm("func_80039420");
    virtual Unk_80003AD8* vfunc2() asm("func_800393BC");
    virtual Unk_800034F8* vfunc3() asm("func_80039358");
    virtual Unk_80002BC8* vfunc4() asm("func_800392F4");
    virtual Unk_80002C58* vfunc5() asm("func_80039290");
    virtual Unk_80003140* vfunc6() asm("func_8003922C");
    virtual Unk_800BCC90* vfunc7() asm("func_800391C8");
    virtual N64Camera* vfunc8() asm("func_80039164");
    virtual Unk_80003560* vfunc9() asm("func_80039100");
    virtual Unk_80002A78* vfunc10() asm("func_8003909C");
    virtual Unk_80002A08* vfunc11() asm("func_80039038");
    virtual Unk_800031C0* vfunc12() asm("func_80038FC8");
    virtual Unk_80002AC8* vfunc13() asm("func_80038F64");
    virtual Unk_800029A8* vfunc14() asm("func_80038F00");
    virtual void vfunc15(Unk_80003AD8* obj) asm("func_80038ED0");
    virtual void vfunc16(Unk_800034F8* obj) asm("func_80038EA0");
    virtual void vfunc17(Unk_80002BC8* obj) asm("func_80038E70");
    virtual void vfunc18(Unk_80002C58* obj) asm("func_80038E40");
    virtual void vfunc19(Unk_80003140* obj) asm("func_80038E10");
    virtual void vfunc20(Unk_800BCC90* obj) asm("func_80038DE0");
    virtual void vfunc21(N64Camera* camera) asm("func_80038DB0");
    virtual void vfunc22(Unk_80003560* obj) asm("func_80038D80");
    virtual void vfunc23(Unk_80002A78* obj) asm("func_80038D50");
    virtual void vfunc24(Unk_80002A08* obj) asm("func_80038D20");
    virtual void vfunc25(Unk_800031C0* obj) asm("func_80038CFC");
    virtual void vfunc26(Unk_80002AC8* obj) asm("func_80038CCC");
    virtual void vfunc27(Unk_800029A8* obj) asm("func_80038C9C");
};
SIZE_ASSERT(Unk_80003278, 0xD048);

class Unk_80000B78 : public GolApp {
  public:
    /* 0x00A0 */ Unk_80003278 inner;
    /* 0x0D0E8 */ N64ControllerSystem subD0E8;
    /* 0x11898 */ HeapPool sub11898;
    /* 0x11AA8 */ s32 unk11AA8;
    /* 0x11AAC */ s32 unk11AAC;

    Unk_80000B78();
    virtual ~Unk_80000B78();
    virtual void vfunc2(const char*, s32) asm("func_8000CF9C");
    virtual void vfunc3() asm("func_8000CF00");
    virtual void vfunc4() asm("func_8000CE84");
    virtual void vfunc5() asm("func_8000CE78");
    virtual void vfunc6() asm("func_8000CED4");
    virtual void vfunc7() asm("func_8000CEB4");
    virtual s32 vfunc9(s32, s32, s32, s32) asm("func_8000CCB0");
    virtual void vfunc10() asm("func_8000CF38");
    virtual void vfunc11() asm("func_8000CCA8");
    virtual s32 vfunc12() asm("func_8000CBF0");
    virtual N64ControllerSystem* vfunc13() asm("func_8000CBE4");
    virtual s32 vfunc14(s32) asm("func_8000CB9C");

    void func_8000CDD8() asm("func_8000CDD8");
};

#endif
