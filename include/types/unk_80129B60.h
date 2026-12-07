#ifndef UNK_80129B60_H
#define UNK_80129B60_H

#include "common.h"
#include "types/unk_80129AF0.h"

struct GolFileParser;
class Unk_801299F0;

// Stand-in by pass 6's worker A (tu_F5C80) for tu_F9800's image element (vtable D_80129B60),
// which worker B owns: only what tu_F5C80 needs (0x64 bytes; read for token 0x4D).
class Unk_80129B60 : public Unk_80129AF0 {
  public:
    Unk_80129B60() asm("func_80131EAC");
    virtual ~Unk_80129B60();
    void func_80131CCC(GolRenderDevice* device) asm("func_80131CCC");
    void func_80131D48(GolFileParser* parser, Unk_801299F0* scene, GolRenderDevice* device)
        asm("func_80131D48");
};
SIZE_ASSERT(Unk_80129B60, 0x64);

#endif
