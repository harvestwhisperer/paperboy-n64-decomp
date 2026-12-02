#include "common.h"
#include "types/unk_800B4700.h"

#ifdef NON_MATCHING
Unk_800B4700::~Unk_800B4700() {  // differs: matches; needs its atlas name (_._12Unk_800B4700)
}
#else
INCLUDE_ASM("src/seg2/tu_92F70", func_800CAB90);
// The compiler's names for the destructor and the vtable until the atlas has them.
asm(".globl _._12Unk_800B4700\n.set _._12Unk_800B4700, func_800CAB90\n"
    ".set D_800B4700, _vt.12Unk_800B4700");
#endif

Unk_800B4700::Unk_800B4700() {
    unk34 = -1;
}
