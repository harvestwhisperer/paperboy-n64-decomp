#ifndef UNK_80129C10_H
#define UNK_80129C10_H

#include "common.h"
#include "types/unk_801296E8.h"

struct GolFileParser;
class Unk_801299F0;

// Stand-in by pass 6's worker A (tu_F5C80) for tu_FA860's scene element (vtable D_80129C10),
// which worker B owns: only what tu_F5C80 needs (0x30 bytes; read for token 0x2F).
class Unk_80129C10 : public Unk_801296E8 {
  public:
    /* 0x14 */ u8 pad14[0x30 - 0x14];

    Unk_80129C10() asm("func_801328FC");
    virtual ~Unk_80129C10();
    void func_80132604() asm("func_80132604");
    void func_80132800(GolFileParser* parser, Unk_801299F0* scene) asm("func_80132800");
};
SIZE_ASSERT(Unk_80129C10, 0x30);

#endif
