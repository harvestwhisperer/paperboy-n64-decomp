#ifndef UNK_800EF238_H
#define UNK_800EF238_H

#include "common.h"
#include "types/gol_world_entity.h"

class Unk_800B9300;

// tu_B4920's 0x378-byte table (32 entries of 0x18 bytes at 8, two of 0x38 at 0x308), held by
// tu_D9810's effect system. Only what tu_D9810 needs is declared here.
class Unk_800EF238 {
  public:
    /* 0x000 */ u8 pad0[0x378];

    Unk_800EF238() asm("func_800EF238");
    ~Unk_800EF238();

    Unk_800B9300* func_800EEBC4(Vec3f* point, f32 radius, Unk_800B9300* exclude) asm("func_800EEBC4");
    void func_800EEEC4(GolWorldEntity* obj, Vec3f* out) asm("func_800EEEC4");
    void func_800EF134() asm("func_800EF134");
    void func_800EF14C(s32 n) asm("func_800EF14C");
    void func_800EF170() asm("func_800EF170");
};
SIZE_ASSERT(Unk_800EF238, 0x378);

#endif
