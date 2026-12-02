#ifndef UNK_80004090_H
#define UNK_80004090_H

// Interface only: tu_3F580 keeps the vtable as asm, so its functions keep their ROM order.
#pragma interface

#include "common.h"
#include "types/unk_80003CE8.h"
#include "types/unk_800041F0.h"

class Unk_80004100;

// A positioned sound effect: a sound source driving a voice (tu_3F580).
class Unk_80004090 : public Unk_80003CE8 {
  public:
    /* 0x38 */ class Unk_80004100* bank;
    /* 0x3C */ Unk_80004090* next;
    /* 0x40 */ Unk_800041F0 voice;

    Unk_80004090() asm("__12Unk_80004090");
    virtual ~Unk_80004090();
    virtual void vfunc1(s32 loop) asm("func_8003EA18");
    virtual void vfunc2() asm("func_8003E9FC");
    virtual s32 vfunc3() asm("func_8003E9E0");
    virtual class Unk_80004100* vfunc4() asm("func_8003E980");
    virtual void vfunc5(s32 priority) asm("func_8003EBCC");
    virtual void vfunc6(Unk_8003C700* listeners) asm("func_8003E98C");

    void func_8003EA5C() asm("func_8003EA5C");
    void func_8003EA78(s32 effect) asm("func_8003EA78");
    void func_8003EB78() asm("func_8003EB78");
    void func_8003EB94() asm("func_8003EB94");
    void func_8003EBB0() asm("func_8003EBB0");
    s32 func_8003EBE8() asm("func_8003EBE8");
    void func_8003EBF4(class Unk_80004100*) asm("func_8003EBF4");
    void func_8003EC00(Unk_80004090*) asm("func_8003EC00");
    Unk_80004090* func_8003EC08() asm("func_8003EC08");
};
SIZE_ASSERT(Unk_80004090, 0x68);

#endif
