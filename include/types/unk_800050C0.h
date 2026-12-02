#ifndef UNK_800050C0_H
#define UNK_800050C0_H

#include "types/n64_controller_system.h"
#include "types/unk_800051A0.h"

/* A Controller Pak file system of Unk_800050C0's (paperboy-n64's Sugarglider): an
 * Unk_800051A0 that adds nothing; its vtable and destructor are local copies in tu_49D50. */
class Unk_800050E8 : public Unk_800051A0 {};

/* The interface Unk_800050C0 implements (only places the vptr at 0). */
class Unk_800050C0_Base {
  public:
    virtual void func_80049170() = 0;
    virtual s32 func_80049168() = 0;
    virtual Unk_800050E8* func_80049150(s32 port) = 0;
};

/* The Controller Pak manager (paperboy-n64's Boobook): one file system per controller port,
 * the plugged-in bitmask, the company and game codes; each pak file system points back to it. */
class Unk_800050C0 : public Unk_800050C0_Base {
  public:
    /* 0x000 */ /* vptr */
    /* 0x004 */ N64ControllerSystem* system;
    /* 0x008 */ u32 companyCode;
    /* 0x00C */ s32 gameCode;
    /* 0x010 */ Unk_800050E8 paks[4];
    /* 0x200 */ u8 plugged;

    virtual Unk_800050E8* func_80049150(s32 port) asm("func_80049150");
    virtual s32 func_80049168() asm("func_80049168");
    virtual void func_80049170() asm("func_80049170");
    s32 func_800491D0(s32 port) asm("func_800491D0");
    void func_800491E4() asm("func_800491E4");
    void func_80049208(N64ControllerSystem* system, u32 companyCode, s32 gameCode) asm("func_80049208");
    virtual ~Unk_800050C0();
    Unk_800050C0();
    s32 func_800493B0() asm("func_800493B0");
    u32 func_800493BC() asm("func_800493BC");
    N64ControllerSystem* func_800493C8() asm("func_800493C8");
    s32 func_800493D4() asm("func_800493D4");
};
SIZE_ASSERT(Unk_800050C0, 0x204);

#endif
