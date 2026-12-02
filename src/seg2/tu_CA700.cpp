#include "common.h"
#include "types/unk_800B9900.h"

INCLUDE_RODATA("src/seg2/tu_CA700", D_800B9900);

#ifdef NON_MATCHING
Unk_800B9900::~Unk_800B9900() {  // differs: matches; needs its atlas name (_._12Unk_800B9900; the vtable _vt.12Unk_800B9900)
}
#else
INCLUDE_ASM("src/seg2/tu_CA700", func_80102320);
#endif

#ifdef NON_MATCHING
Unk_800B9900::Unk_800B9900() {  // differs: matches; needs the vtable's atlas name (_vt.12Unk_800B9900)
}
#else
INCLUDE_ASM("src/seg2/tu_CA700", func_80102344);
#endif

void Unk_800B9900::vfunc24() {
    Unk_800B9300::vfunc24();
}

void Unk_800B9900::vfunc26(u32 steps) {
    Unk_800B9300::vfunc26(steps);
}

void Unk_800B9900::vfunc57() {
    Unk_800B9300::vfunc57();
}
