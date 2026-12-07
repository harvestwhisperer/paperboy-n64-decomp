#ifndef UNK_80129C10_H
#define UNK_80129C10_H

// The vtable stays asm (INCLUDE_RODATA in tu_FA860) while the constructor and destructor wait
// for their names: this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/unk_801296E8.h"

struct GolFileParser;
class Unk_801299F0;
class Unk_80004100_Base;
class Unk_800041F0;

// A sound scene element (tu_FA860): plays effect `effect` of one of the cinema player's sound
// banks with the parsed volume, pan, pitch, priority and loop flag, and stops when it ends.
class Unk_80129C10 : public Unk_801296E8 {
  public:
    /* 0x14 */ Unk_80004100_Base* bank;  // token 0x30: bank index, effect
    /* 0x18 */ Unk_800041F0* voice;
    /* 0x1C */ f32 volume;               // token 0x32
    /* 0x20 */ s32 priority;             // token 0x31
    /* 0x24 */ f32 pitch;                // token 0x33
    /* 0x28 */ f32 pan;                  // token 0x34
    /* 0x2C */ u16 loop;                 // token 0x35
    /* 0x2E */ u16 effect;

    Unk_80129C10() asm("func_801328FC");
    virtual ~Unk_80129C10();  // func_80132944: the compiler's implicit body (only the base destructor)
    virtual void vfunc2() asm("func_80132530");
    virtual void vfunc7() asm("func_80132660");

    void func_80132604() asm("func_80132604");
    void func_801326AC() asm("func_801326AC");
    s32 func_801326EC(GolFileParser* parser, Unk_801299F0* player, s32 token) asm("func_801326EC");
    void func_80132800(GolFileParser* parser, Unk_801299F0* player) asm("func_80132800");
    void func_801328D0() asm("func_801328D0");
    s32 func_80132938() asm("func_80132938");
};
SIZE_ASSERT(Unk_80129C10, 0x30);

#endif
