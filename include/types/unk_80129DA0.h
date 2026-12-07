#ifndef UNK_80129DA0_H
#define UNK_80129DA0_H

#include "common.h"
#include "types/unk_801296E8.h"

struct GolFileParser;
class Unk_801299F0;

// Stand-in by pass 6's worker A (tu_F5C80) for tu_FBD10's scene element (vtable D_80129DA0),
// which worker B owns: only what tu_F5C80 needs (0x48 bytes; read for token 0x2B).
class Unk_80129DA0 : public Unk_801296E8 {
  public:
    /* 0x14 */ u8 pad14[0x48 - 0x14];

    Unk_80129DA0() asm("func_80133D84");
    virtual ~Unk_80129DA0();
    void func_80133A54(f32 dt) asm("func_80133A54");
    void func_80133C20(GolFileParser* parser, Unk_801299F0* scene) asm("func_80133C20");
};
SIZE_ASSERT(Unk_80129DA0, 0x48);

#endif
