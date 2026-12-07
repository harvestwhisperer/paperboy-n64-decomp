#ifndef UNK_8012C9A8_H
#define UNK_8012C9A8_H

// The vtable stays asm (D_8012C9A8) while the destructor keeps its placeholder.
#pragma interface

#include "common.h"
#include "types/unk_8012C960.h"
#include "types/unk_800BCEE0.h"

class GolFileParser;

// A movie's ambient-colour event (tu_108B60; `.cdb` token 0x35): while it runs, `color` is the
// movie's ambient colour; it can flicker like a light (Unk_8012C920).
class Unk_8012C9A8 : public Unk_8012C960 {
  public:
    /* 0x20 */ Unk_801215CC color;
    /* 0x24 */ u32 onTime;
    /* 0x28 */ u32 offTime;
    /* 0x2C */ u32 countdown;
    /* 0x30 */ u8 flags;                // 1 flickers, 2 on
    /* 0x34 */ Unk_80142D84_Movie* movie;

    // The ROM's destructor is the implicit one; declared while its row keeps its placeholder.
    virtual ~Unk_8012C9A8();
    void vfunc2(s32 dt) asm("func_80140A14");
    void vfunc5(Unk_80142D84_Movie* movie, Unk_8013F998* listener) asm("func_80140B34");
    void vfunc6(Unk_80142D84_Movie* movie, Unk_8013F998* listener) asm("func_80140AB8");

    void func_80140830(GolFileParser* p) asm("func_80140830");
};
SIZE_ASSERT(Unk_8012C9A8, 0x38);

#endif
