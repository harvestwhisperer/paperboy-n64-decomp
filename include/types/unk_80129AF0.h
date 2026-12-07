#ifndef UNK_80129AF0_H
#define UNK_80129AF0_H

#include "common.h"
#include "types/unk_801296E8.h"

class GolRenderDevice;

// Stand-in by pass 6's worker A (tu_F5C80) for tu_F9800's image element base (vtable
// D_80129AF0), which worker B owns: only what tu_F5C80 needs.
class Unk_80129AF0 : public Unk_801296E8 {
  public:
    /* 0x14 */ u8 pad14[0x64 - 0x14];

    Unk_80129AF0() asm("func_80131B84");
    virtual ~Unk_80129AF0();
    void func_80131648(GolRenderDevice* device) asm("func_80131648");
    void func_801319CC(f32 dt) asm("func_801319CC");
};

#endif
