#ifndef UNK_801346BC_H
#define UNK_801346BC_H

#include "common.h"

class GolRenderDevice;

// Stand-in by pass 6's worker A (tu_F5C80) for tu_FC500's class (constructor func_801346BC,
// destructor func_80134678), which worker B owns: only what tu_F5C80 needs. tu_F5C80's scene
// makes one for its token-0x60 elements.
class Unk_801346BC {
  public:
    /* 0x00 */ void* unk0;
    /* 0x04 */ u32 unk4;

    Unk_801346BC() asm("func_801346BC");
    ~Unk_801346BC();
    void func_801341D0(s32 count) asm("func_801341D0");
    void func_801343A8(GolRenderDevice* device) asm("func_801343A8");
    void func_80134428(s32 dt) asm("func_80134428");
};
SIZE_ASSERT(Unk_801346BC, 0x8);

#endif
