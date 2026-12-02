#ifndef TYPES_UNK_80000680_H
#define TYPES_UNK_80000680_H

#include "common.h"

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

class Unk_800009F0 {
  public:
    virtual void vfunc1() asm("func_8000C6B8");
    virtual void vfunc2() asm("func_8000C6B0");
    virtual void vfunc3() asm("func_8000C6A8");
    virtual void vfunc4() asm("func_8000C6A0");
    virtual void vfunc5() asm("func_8000C698");
    virtual void vfunc6() asm("func_8000C690");
    virtual void vfunc7() asm("func_8000C688");
    virtual void vfunc8() asm("func_8000C680");
    virtual void vfunc9() asm("func_8000C678");
    virtual void vfunc10() asm("func_8000C670");
    virtual void vfunc11() asm("func_8000C668");
    virtual void vfunc12() asm("func_8000C660");
};

class Unk_80000680 : public Unk_800009F0 {
  public:
    Unk_80000680();
    virtual void vfunc13() = 0;
    virtual void vfunc14() = 0;
    virtual ~Unk_80000680();
    virtual void vfunc16() = 0;
    virtual void vfunc17() = 0;
    virtual void vfunc18() = 0;

    void func_80008260() asm("func_80008260");
    void func_8000826C() asm("func_8000826C");
    void func_80008294() asm("func_80008294");
    u32 func_8000829C() asm("func_8000829C");

    /* 0x4 */ u8 pad4[4];
    /* 0x8 */ u32 unk8;
    /* 0xC */ u8 unkC;
};

#endif
