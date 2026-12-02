#include "common.h"
#include "types/unk_800BC390.h"
#include "types/unk_800C87D8.h"
#include "types/unk_800B46D8.h"
#include "src/seg2/tu_90C10.h"

s32 Unk_800BC390::vfunc4() {
    return 0;
}

s32 Unk_800BC390::vfunc3(s32 steps) {
    return 0;
}

void Unk_800BC390::vfunc2() {
    D_801272D0->func_800CA9D4(obj, desc, variant, 0);
    Unk_800BC580::vfunc2();
}

s32 Unk_800BC390::vfunc6(Unk_800C79C0* desc, u8 variant, s32 binary) {
    Unk_800BC580::vfunc6(desc, variant, binary);
    obj = D_801272D0->func_800CAA20(desc, variant, 0, 0x4F, binary);
    return 0;
}

Unk_800BC390::~Unk_800BC390() {
}

Unk_800BC390::Unk_800BC390() {
}

// The destructor's atlas name until the atlas has the compiler's.
asm(".globl func_80115B20\n.set func_80115B20, _._12Unk_800BC390");
