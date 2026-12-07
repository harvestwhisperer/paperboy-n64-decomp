#include "common.h"
#include "types/unk_800B9AE0.h"

INCLUDE_RODATA("src/seg2/tu_CA7B0", D_800B9AE0);

#ifdef NON_MATCHING
Unk_800B9AE0::~Unk_800B9AE0() {  // differs: matches; needs its atlas name (_._12Unk_800B9AE0; the vtable _vt.12Unk_800B9AE0)
}
#else
INCLUDE_ASM("src/seg2/tu_CA7B0", func_801023D0);
#endif

#ifdef NON_MATCHING
Unk_800B9AE0::Unk_800B9AE0() {  // differs: matches; needs the vtable's atlas name (_vt.12Unk_800B9AE0)
}
#else
INCLUDE_ASM("src/seg2/tu_CA7B0", func_801023F4);
#endif

void Unk_800B9AE0::vfunc24() {
    Unk_800B9300::vfunc24();
}

void Unk_800B9AE0::vfunc26(s32 steps) {
    Unk_800B9300::vfunc26(steps);
}

void Unk_800B9AE0::vfunc57() {
    Unk_800B9300::vfunc57();
}
