#ifndef UNK_80129ED0_H
#define UNK_80129ED0_H

#include "common.h"
#include "types/gol_name_table.h"

class GolRenderDevice;
class Unk_80003278;
class Unk_8012D0D0;

// Stand-in by pass 6's worker A (tu_F5C80) for tu_FD0A0's ".emb" class (vtable D_80129ED0),
// which worker B owns: only what tu_F5C80 needs (0x33C bytes; read for token 0x27).
class Unk_80129ED0 : public GolNameTable {
  public:
    /* 0x00C */ u8 padC[0x33C - 0xC];

    Unk_80129ED0() asm("func_80135734");
    virtual ~Unk_80129ED0();
    void func_80134D70(s32 mode, Unk_80003278* platform, GolRenderDevice* device, Unk_8012D0D0* unk,
                       const char* name, s32 binary) asm("func_80134D70");
    void func_8013530C(GolRenderDevice* device) asm("func_8013530C");
    void func_8013538C(GolRenderDevice* device) asm("func_8013538C");
    void func_8013540C(s32 dt) asm("func_8013540C");
};
SIZE_ASSERT(Unk_80129ED0, 0x33C);

#endif
