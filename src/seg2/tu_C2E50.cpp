#include "common.h"
#include "types/unk_800B8DA0.h"

INCLUDE_RODATA("src/seg2/tu_C2E50", D_800B8DA0);

// The compiler's name for the vtable the constructor stores, until the atlas has it.
asm(".set _vt.12Unk_800B8DA0, D_800B8DA0");

#ifdef NON_MATCHING
Unk_800B8DA0::~Unk_800B8DA0() {  // differs: matches; needs its atlas name (_._12Unk_800B8DA0)
}
#else
INCLUDE_ASM("src/seg2/tu_C2E50", func_800FAA70);
#endif

Unk_800B8DA0::Unk_800B8DA0() {
}

void Unk_800B8DA0::vfunc24() {
    Unk_800B9300::vfunc24();
}

void Unk_800B8DA0::vfunc26(s32 steps) {
    Unk_800B9300::vfunc26(steps);
}

void Unk_800B8DA0::vfunc57() {
    Unk_800B9300::vfunc57();
}
