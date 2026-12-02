#include "common.h"
#include "types/unk_800BC4E0.h"

void Unk_800BC4E0::vfunc2() {
    Unk_800BC418::vfunc2();
}

s32 Unk_800BC4E0::vfunc6(Unk_800C79C0* desc, u8 variant, s32 binary) {
    return Unk_800BC418::vfunc6(desc, variant, binary);
}

Unk_800BC4E0::~Unk_800BC4E0() {
}

Unk_800BC4E0::Unk_800BC4E0() {
}

s32 Unk_800BC4E0::vfunc12() {
    return 1;
}

// The destructor's atlas name until the atlas has the compiler's.
asm(".globl func_80116518\n.set func_80116518, _._12Unk_800BC4E0");
