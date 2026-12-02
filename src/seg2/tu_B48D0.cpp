#include "common.h"
#include "types/unk_800EC514.h"

#ifdef NON_MATCHING
Unk_800EC514::~Unk_800EC514() {  // differs: matches; needs its atlas name (_._12Unk_800EC514)
}
#else
INCLUDE_ASM("src/seg2/tu_B48D0", func_800EC4F0);
#endif

Unk_800EC514::Unk_800EC514() {
    unk4 = 0;
    unk8 = 0x27;
}

void Unk_800EC514::func_800EC528() {
}

void Unk_800EC514::func_800EC530(s32 a, s32 b) {
    unk0 = a;
    unk8 = b;
}
