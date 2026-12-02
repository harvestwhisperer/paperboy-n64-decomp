#ifndef TYPES_AUDIO_H
#define TYPES_AUDIO_H

#include "common.h"
#include "types/unk_80004028.h"
#include "lib/libmus/src/libmus.h"
#include "types/gol_stream.h"
#include "types/unk_80003BF8.h"
#include "types/unk_80003CE8.h"
#include "types/unk_800041F0.h"
#include "types/unk_80004090.h"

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
class Unk_80004028;
class MusicGroupState;
class Unk_80003EC0;
class Unk_80003BF8;
class Unk_80003E38;
class Unk_80000830;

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

    virtual void vfunc1(const char* name) = 0;
    virtual void vfunc2() = 0;
    virtual s32 vfunc3() = 0;
    virtual s32 vfunc4() = 0;
    virtual void vfunc5(s32 effect) = 0;
    virtual Unk_800041F0* vfunc6(s32 effect) = 0;
    virtual void vfunc7(Unk_800041F0*) = 0;
    virtual void vfunc8(s32 effect, Vec3f* pos, f32 minDist, f32 maxDist, f32 volume, f32 pitch) = 0;
    virtual Unk_80004090* vfunc9(s32 effect) = 0;
    virtual void vfunc10(Unk_80004090*) = 0;
    virtual class Unk_80003E38* vfunc11() = 0;
};

// A sound bank (`<name>.ptr`/`.bfx`/`.wbk`) with its voices, 0x1B24 bytes (paperboy-n64 `Node2`).
class Unk_80004100 : public Unk_80004100_Base {
  public:
    /* 0x0004 */ s32 numEffects;
    /* 0x0008 */ class Unk_80003E38* owner;
    /* 0x000C */ Unk_80004100* next;
    /* 0x0010 */ Unk_800041F0* voices;  // allocated voices, linked by next
    /* 0x0014 */ Unk_80004090* sources; // allocated positioned sounds, linked by next
    /* 0x0018 */ Unk_800041F0 voicePool[48];
    /* 0x0798 */ Unk_80004090 sourcePool[48];
    /* 0x1B18 */ u8* ptrBank;
    /* 0x1B1C */ u8* waveBank;
    /* 0x1B20 */ u8* fxBank;

    Unk_80004100();
    virtual void vfunc1(const char* name) asm("func_8003EC20");
    virtual void vfunc2() asm("func_8003EF28");
    virtual s32 vfunc3() asm("func_8003F994");
    virtual s32 vfunc4() asm("func_8003F988");
    virtual void vfunc5(s32 effect) asm("func_8003F8D8");
    virtual Unk_800041F0* vfunc6(s32 effect) asm("func_8003F814");
    virtual void vfunc7(Unk_800041F0*) asm("func_8003F78C");
    virtual void vfunc8(s32 effect, Vec3f* pos, f32 minDist, f32 maxDist, f32 volume, f32 pitch) asm("func_8003F094");
    virtual Unk_80004090* vfunc9(s32 effect) asm("func_8003F6D0");
    virtual void vfunc10(Unk_80004090*) asm("func_8003F648");
    virtual class Unk_80003E38* vfunc11() asm("func_8003F5D4");
    virtual ~Unk_80004100();

    void func_8003F1EC() asm("func_8003F1EC");
    void func_8003F388(Unk_8003C700* listeners) asm("func_8003F388");
    void func_8003F4AC() asm("func_8003F4AC");
    void func_8003F5E0() asm("func_8003F5E0");
    void func_8003F9A0() asm("func_8003F9A0");
    u8* func_8003FB2C() asm("func_8003FB2C");
    u8* func_8003FB38() asm("func_8003FB38");
    class Unk_80003E38* func_8003FB44() asm("func_8003FB44");
    void func_8003FB50(class Unk_80003E38*) asm("func_8003FB50");
    void func_8003FB58(Unk_80004100*) asm("func_8003FB58");
    Unk_80004100* func_8003FB60() asm("func_8003FB60");
};
SIZE_ASSERT(Unk_80004100, 0x1B24);

// A named sound-effect set: a sound bank and, per effect, an 8-character name and a flag
// (tu_4CD90; the tables in tu_4D0D0 hold them).
class Unk_8004C4B0 {
  public:
    /* 0x00 */ s32 loaded;
    /* 0x04 */ u32 count;
    /* 0x08 */ Unk_80004100* bank;
    /* 0x0C */ char (*names)[8];
    /* 0x10 */ s32* flags;

    Unk_8004C4B0() asm("func_8004C4B0");
    ~Unk_8004C4B0();
    s32 func_8004C190(const char* name) asm("func_8004C190");
    void func_8004C20C() asm("func_8004C20C");
    void func_8004C244(const char* name, u16 i, s32 flag) asm("func_8004C244");
    void func_8004C2A0(u32 count) asm("func_8004C2A0");
    void func_8004C2E0() asm("func_8004C2E0");
    void func_8004C360(const char* name, u8 slot) asm("func_8004C360");
};
SIZE_ASSERT(Unk_8004C4B0, 0x14);

// A named sound of the `.SPB` table (tu_4E9C0): an effect of a sound set with its volume;
// sounds with one name are chained (constructor func_8004DB70, table functions in tu_4E790).
class Unk_8004DB70 {
  public:
    /* 0x00 */ Unk_8004DB70* next;    // next name in the table
    /* 0x04 */ Unk_8004DB70* variant; // next sound with this name
    /* 0x08 */ char name[8];
    /* 0x10 */ s32 effect;            // set << 16 | effect index (func_8004C590)
    /* 0x14 */ f32 volume;
    /* 0x18 */ s32 flag;
    /* 0x1C */ s32 variants;
};
SIZE_ASSERT(Unk_8004DB70, 0x20);

// Eight empty virtuals; no constructor stores the vtable (tu_3DE00).
class Unk_80003D40 {
  public:
    /* 0x00 */ // vtable

    virtual void vfunc1() asm("func_8003D238");
    virtual void vfunc2() asm("func_8003D230");
    virtual s32 vfunc3() asm("func_8003D228");
    virtual void vfunc4() asm("func_8003D220");
    virtual void vfunc5() asm("func_8003D218");
    virtual void vfunc6() asm("func_8003D210");
    virtual void vfunc7() asm("func_8003D208");
    virtual s32 vfunc8() asm("func_8003D200");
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
    virtual s32 vfunc1(s32 channels) asm("func_8003D240");
    virtual void vfunc2() asm("func_8003D5AC");
    virtual void vfunc3() asm("func_8003D86C");
    virtual void vfunc4() asm("func_8003D804");
    virtual Unk_80003EC0* vfunc5() asm("func_8003DB54");
    virtual void vfunc6(Unk_80003EC0*) asm("func_8003DAB8");
    virtual class Unk_80004100* vfunc7() asm("func_8003DA38");
    virtual void vfunc8(Unk_80004100*) asm("func_8003D99C");
    virtual Unk_8003C700* vfunc9() asm("func_8003D938");
    virtual void vfunc10(Unk_8003C700*) asm("func_8003D8D8");
    virtual void vfunc13() asm("func_8003D7B8");

    void func_8003D778() asm("func_8003D778");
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
    void func_80009350(s32 channels) asm("func_80009350");
    static Unk_80000830* func_800094A0() asm("func_800094A0");
};

#endif
