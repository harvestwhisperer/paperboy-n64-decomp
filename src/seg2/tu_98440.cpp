#include "common.h"
#include "types/unk_800B4A50.h"

#ifdef NON_MATCHING
Unk_800B4A50::~Unk_800B4A50() {  // differs: matches; needs its atlas name (_._12Unk_800B4A50)
}
#else
INCLUDE_ASM("src/seg2/tu_98440", func_800D0060);
// The compiler's names for the destructor and the vtable until the atlas has them.
asm(".globl _._12Unk_800B4A50\n.set _._12Unk_800B4A50, func_800D0060\n"
    ".set D_800B4A50, _vt.12Unk_800B4A50");
#endif

Unk_800B4A50::Unk_800B4A50() {
}

void Unk_800B4A50::vfunc20(Unk_800CB950 msg) {
}
