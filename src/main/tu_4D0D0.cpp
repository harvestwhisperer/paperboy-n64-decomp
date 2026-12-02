#include "common.h"
#include "types/unk_8004b74c.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_4D0D0.h"

// The rest call the sound banks' methods (Unk_8004C4B0, tu_4CD90); asm until that class is
// declared: play a sound by bank and index, stop, update, find a sound by name (bank << 16 |
// index, or -1), load a bank, unload all.
INCLUDE_ASM("src/main/tu_4D0D0", func_8004C4D0);

INCLUDE_ASM("src/main/tu_4D0D0", func_8004C4FC);

INCLUDE_ASM("src/main/tu_4D0D0", func_8004C530);

INCLUDE_ASM("src/main/tu_4D0D0", func_8004C590);

INCLUDE_ASM("src/main/tu_4D0D0", func_8004C618);

INCLUDE_ASM("src/main/tu_4D0D0", func_8004C67C);

void Unk_8004C74C::func_8004C714() {
    this->active = 1;
}

#ifdef NON_MATCHING
Unk_8004C74C::~Unk_8004C74C() {  // differs: matches, but under the compiler's name _._12Unk_8004C74C
    D_80076D40 = NULL;
}
#else
INCLUDE_ASM("src/main/tu_4D0D0", func_8004C720);
#endif

Unk_8004C74C::Unk_8004C74C() {
    this->active = 0;
    this->count = 0;
    D_80076D40 = this;
}
