#ifndef TYPES_AUDIO_H
#define TYPES_AUDIO_H

#include "common.h"
#include "lib/libmus/src/libmus.h"
#include "types/gol_stream.h"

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

class Unk_80004028_Base {
  public:
    /* 0x00 */ // vtable

    virtual ~Unk_80004028_Base();
    virtual void vfunc1() = 0;
    virtual void vfunc2() = 0;
    virtual void vfunc3() = 0;
    virtual void vfunc4() = 0;
    virtual void vfunc5() = 0;
    virtual void vfunc6() = 0;
    virtual void vfunc7() = 0;
    virtual void vfunc8() = 0;
    virtual void vfunc9() = 0;
};

class Unk_80004028 : public Unk_80004028_Base {
  public:
    /* 0x04 */ class Unk_80003EC0* owner;
    /* 0x08 */ Unk_80004028* next;
    /* 0x0C */ char rest[0x1C];

    Unk_80004028();
    virtual ~Unk_80004028();
    virtual void vfunc1() asm("func_8003E788");
    virtual void vfunc2() asm("func_8003E73C");
    virtual void vfunc3() asm("func_8003E64C");
    virtual void vfunc4() asm("func_8003E584");
    virtual void vfunc5() asm("func_8003E578");
    virtual void vfunc6() asm("func_8003E4C8");
    virtual void vfunc7() asm("func_8003E440");
    virtual void vfunc8() asm("func_8003E438");
    virtual void vfunc9() asm("func_8003E40C");
};

class MusicGroupState {
  public:
    /* 0x00 */ u32 unk0;
    /* 0x04 */ // vtable

    MusicGroupState();
    virtual ~MusicGroupState();
    virtual void vfunc1(const char*) = 0;
    virtual void vfunc2() = 0;
    virtual s32 vfunc3() = 0;
    virtual Unk_80004028* vfunc4(s32) = 0;
    virtual void vfunc5(Unk_80004028*) = 0;
    virtual class Unk_80003E38* vfunc6() = 0;

    u32 func_8003CA28() asm("func_8003CA28");
};

class Unk_80003EC0 : public MusicGroupState {
  public:
    /* 0x08 */ class Unk_80003E38* owner;
    /* 0x0C */ Unk_80003EC0* next;
    /* 0x10 */ u8* unk10;
    /* 0x14 */ Unk_80004028* unk14;

    Unk_80003EC0();
    virtual Unk_80003E38* vfunc6() asm("func_8003DE30");
    virtual ~Unk_80003EC0();
    virtual void vfunc1(const char*) asm("func_8003E084");
    virtual void vfunc2() asm("func_8003E010");
    virtual s32 vfunc3() asm("func_8003DED8");
    virtual Unk_80004028* vfunc4(s32) asm("func_8003DF70");
    virtual void vfunc5(Unk_80004028*) asm("func_8003DEE4");

    Unk_80003E38* getOwner();
    void setOwner(Unk_80003E38*);
    void setNext(Unk_80003EC0*);
    Unk_80003EC0* getNext();

    void func_8003DCE0(RomFile*) asm("func_8003DCE0");
    void func_8003DE48() asm("func_8003DE48");
    void func_8003DE90() asm("func_8003DE90");
};

// Places Unk_80004100's vptr before its data.
class Unk_80004100_Base {
  public:
    /* 0x00 */ // vtable

    virtual void vfunc1() asm("func_8003EC20");
    virtual void vfunc2() asm("func_8003EF28");
    virtual void vfunc3() asm("func_8003F994");
    virtual void vfunc4() asm("func_8003F988");
    virtual void vfunc5() asm("func_8003F8D8");
    virtual void vfunc6() asm("func_8003F814");
    virtual void vfunc7() asm("func_8003F78C");
    virtual void vfunc8() asm("func_8003F094");
    virtual void vfunc9() asm("func_8003F6D0");
    virtual void vfunc10() asm("func_8003F648");
    virtual void vfunc11() asm("func_8003F5D4");
    virtual ~Unk_80004100_Base();
};

// A node of the music player's second list (unk6C), 0x1B24 bytes (paperboy-n64 `Node2`).
class Unk_80004100 : public Unk_80004100_Base {
  public:
    /* 0x04 */ char pad4[4];
    /* 0x08 */ class Unk_80003E38* owner;
    /* 0x0C */ Unk_80004100* next;
    /* 0x10 */ char rest[0x1B14];

    Unk_80004100();
    virtual ~Unk_80004100();
};

// A 0x50-byte object the music player allocates (paperboy-n64 `Node3`).
class Unk_8003C700 {
  public:
    /* 0x00 */ char data[0x50];

    Unk_8003C700();
};

class Unk_80003BF8 {
  public:
    /* 0x00 */ s32 unk0;
    /* 0x04 */ char pad04[0x4];
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ // vtable

    Unk_80003BF8();
    virtual ~Unk_80003BF8();
    virtual void vfunc1() = 0;
    virtual void vfunc2() asm("func_8003C8A4");
    virtual void vfunc3() = 0;
    virtual void vfunc4() = 0;
    virtual Unk_80003EC0* vfunc5() = 0;
    virtual void vfunc6(Unk_80003EC0*) = 0;
    virtual class Unk_80004100* vfunc7() = 0;
    virtual void vfunc8() = 0;
    virtual class Unk_8003C700* vfunc9() = 0;
    virtual void vfunc10(void*) = 0;
    virtual void vfunc11() asm("func_8003C7D0");
    virtual void vfunc12() asm("func_8003C770");
    virtual void vfunc13() = 0;
};

class Unk_80003E38 : public Unk_80003BF8 {
  public:
    /* 0x18 */ musConfig config;
    /* 0x5C */ u8* heap;
    /* 0x60 */ u8* ptrbank;
    /* 0x64 */ u8* wbk;
    /* 0x68 */ Unk_80003EC0* unk68;
    /* 0x6C */ class Unk_80004100* unk6C;
    /* 0x70 */ s32 unk70;
    /* 0x74 */ void* sched;

    Unk_80003E38();
    virtual ~Unk_80003E38();
    virtual void vfunc1() asm("func_8003D240");
    virtual void vfunc2() asm("func_8003D5AC");
    virtual void vfunc3() asm("func_8003D86C");
    virtual void vfunc4() asm("func_8003D804");
    virtual Unk_80003EC0* vfunc5() asm("func_8003DB54");
    virtual void vfunc6(Unk_80003EC0*) asm("func_8003DAB8");
    virtual class Unk_80004100* vfunc7() asm("func_8003DA38");
    virtual void vfunc8() asm("func_8003D99C");
    virtual class Unk_8003C700* vfunc9() asm("func_8003D938");
    virtual void vfunc10(void*) asm("func_8003D8D8");
    virtual void vfunc11() asm("func_8003C7D0");
    virtual void vfunc12() asm("func_8003C770");
    virtual void vfunc13() asm("func_8003D7B8");
};

class Unk_80000830 : public Unk_80003E38 {
  public:
    /* 0x78 */ s32 unk78;
    /* 0x7C */ Unk_80003EC0* unk7C;
    /* 0x80 */ Unk_80004028* unk80;

    Unk_80000830();
    virtual ~Unk_80000830();

    void func_80009210() asm("func_80009210");
    void func_80009270(s32) asm("func_80009270");
    void func_800092F8() asm("func_800092F8");
    void func_80009350(s32) asm("func_80009350");
    static Unk_80000830* func_800094A0() asm("func_800094A0");
};

#endif
