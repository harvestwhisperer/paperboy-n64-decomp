#include "common.h"
#include "types/unk_800B9720.h"
#include "types/unk_800BC580.h"
#include "types/unk_800BC6D0.h"

// Draws the object and its effects list when it is shown (flag 1).
s32 Unk_800B9720::vfunc27() {
    if (!(flags & 1)) {
        return 0;
    }
    s32 drawn = obj->vfunc4();
    if (effects != NULL) {
        effects->vfunc4();
    }
    return drawn;
}

INCLUDE_RODATA("src/seg2/tu_CA5E0", D_800B9720);

#ifdef NON_MATCHING
Unk_800B9720::~Unk_800B9720() {  // differs: matches; needs its atlas name (_._12Unk_800B9720; the vtable _vt.12Unk_800B9720)
}
#else
INCLUDE_ASM("src/seg2/tu_CA5E0", func_8010226C);
#endif

#ifdef NON_MATCHING
Unk_800B9720::Unk_800B9720() {  // differs: matches; needs the vtable's atlas name (_vt.12Unk_800B9720)
}
#else
INCLUDE_ASM("src/seg2/tu_CA5E0", func_80102290);
#endif

void Unk_800B9720::vfunc24() {
    Unk_800B9300::vfunc24();
}

void Unk_800B9720::vfunc26(s32 steps) {
    Unk_800B9300::vfunc26(steps);
}

void Unk_800B9720::vfunc57() {
    flags |= 0x400;
    Unk_800B9300::vfunc57();
}
