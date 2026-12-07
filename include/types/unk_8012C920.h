#ifndef UNK_8012C920_H
#define UNK_8012C920_H

// The vtable stays asm (D_8012C920) while the destructor keeps its placeholder.
#pragma interface

#include "common.h"
#include "types/unk_8012C960.h"
#include "types/unk_801476D4.h"

class GolFileParser;

// A movie's light event (tu_108580; `.cdb` token 0x3A): while it runs, `light` is one of the
// movie's lights; it can flicker, on for `onTime` and off for `offTime` milliseconds.
class Unk_8012C920 : public Unk_8012C960 {
  public:
    /* 0x20 */ Unk_801476D4 light;
    /* 0x30 */ u32 onTime;
    /* 0x34 */ u32 offTime;
    /* 0x38 */ u32 countdown;
    /* 0x3C */ u8 flags;                // 1 flickers, 2 on
    /* 0x40 */ Unk_80142D84_Movie* movie;

    // The ROM's destructor is the implicit one; declared while its row keeps its placeholder.
    virtual ~Unk_8012C920();
    void vfunc2(s32 dt) asm("func_8014045C");
    void vfunc5(Unk_80142D84_Movie* movie, Unk_8013F998* listener) asm("func_8014057C");
    void vfunc6(Unk_80142D84_Movie* movie, Unk_8013F998* listener) asm("func_80140500");

    void func_80140250(GolFileParser* p) asm("func_80140250");
};
SIZE_ASSERT(Unk_8012C920, 0x44);

#endif
