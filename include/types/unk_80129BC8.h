#ifndef UNK_80129BC8_H
#define UNK_80129BC8_H

#include "common.h"
#include "types/unk_801296E8.h"

struct GolFileParser;
class Unk_801299F0;

// Stand-in by pass 6's worker A (tu_F5C80) for tu_FA220's scene element (vtable D_80129BC8),
// which worker B owns: only what tu_F5C80 needs (0x50 bytes; read for token 0x3C).
class Unk_80129BC8 : public Unk_801296E8 {
  public:
    /* 0x14 */ u8 pad14[0x50 - 0x14];

    Unk_80129BC8() asm("func_801324D0");
    virtual ~Unk_80129BC8();
    void func_80131EF0(GolFileParser* parser, Unk_801299F0* scene) asm("func_80131EF0");
    void func_801320E4(s32 dt) asm("func_801320E4");
};
SIZE_ASSERT(Unk_80129BC8, 0x50);

#endif
