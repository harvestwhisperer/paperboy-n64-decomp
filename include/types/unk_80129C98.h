#ifndef UNK_80129C98_H
#define UNK_80129C98_H

#include "common.h"
#include "types/unk_80129C10.h"

// Stand-in by pass 6's worker A (tu_F5C80) for tu_FAC90's scene element (vtable D_80129C98, its
// constructor calls tu_FA860's), which worker B owns: only what tu_F5C80 needs (0x50 bytes; read
// for token 0x36).
class Unk_80129C98 : public Unk_80129C10 {
  public:
    /* 0x30 */ u8 pad30[0x50 - 0x30];

    Unk_80129C98() asm("func_80133120");
    virtual ~Unk_80129C98();
    void func_80132960(GolFileParser* parser, Unk_801299F0* scene) asm("func_80132960");
    void func_80132C30() asm("func_80132C30");
};
SIZE_ASSERT(Unk_80129C98, 0x50);

#endif
