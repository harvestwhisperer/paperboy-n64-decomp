#ifndef UNK_80129D10_H
#define UNK_80129D10_H

#include "common.h"
#include "types/unk_80129AF0.h"

struct GolFileParser;
class Unk_801299F0;

// Stand-in by pass 6's worker A (tu_F5C80) for tu_FB4B0's text element (vtable D_80129D10, on
// tu_F9800's base), which worker B owns: only what tu_F5C80 needs (0x70 bytes; token 0x3F).
class Unk_80129D10 : public Unk_80129AF0 {
  public:
    /* 0x64 */ u8 pad64[0x70 - 0x64];

    Unk_80129D10() asm("func_80133628");
    virtual ~Unk_80129D10();
    void func_80133180(GolFileParser* parser, Unk_801299F0* scene, GolRenderDevice* device)
        asm("func_80133180");
    void func_801334D0(Unk_801299F0* scene, GolRenderDevice* device) asm("func_801334D0");
};
SIZE_ASSERT(Unk_80129D10, 0x70);

#endif
