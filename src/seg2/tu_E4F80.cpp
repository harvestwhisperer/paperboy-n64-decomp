#include "common.h"
#include "types/unk_800BC9F0.h"

void Unk_800BC9F0::vfunc12() {
    Unk_800BC6D0::vfunc12();
}

void Unk_800BC9F0::vfunc11(Unk_800CAA20* handle) {
    Unk_800BC6D0::vfunc11(handle);
}

void Unk_800BC9F0::vfunc10() {
    Unk_800BC6D0::vfunc10();
}

void Unk_800BC9F0::vfunc9() {
    Unk_800BC6D0::vfunc9();
}

s32 Unk_800BC9F0::vfunc4() {
    Unk_800BC6D0::vfunc4();
    return 0;
}

s32 Unk_800BC9F0::vfunc3(s32 dt) {
    return Unk_800BC6D0::vfunc3(dt);
}

void Unk_800BC9F0::vfunc2() {
    Unk_800BC6D0::vfunc2();
}

void Unk_800BC9F0::vfunc6(s32 type, Unk_800BC6D0_Owner* owner, Unk_8011AFC4* record) {
    Unk_800BC6D0::vfunc6(type, owner, record);
}

INCLUDE_RODATA("src/seg2/tu_E4F80", D_800BC9F0);

#ifdef NON_MATCHING
// differs: rename pending (_._12Unk_800BC9F0, _vt.12Unk_800BC9F0)
Unk_800BC9F0::~Unk_800BC9F0() {
}
#else
INCLUDE_ASM("src/seg2/tu_E4F80", func_8011CC84);
#endif

#ifdef NON_MATCHING
// differs: rename pending (_vt.12Unk_800BC9F0)
Unk_800BC9F0::Unk_800BC9F0() {
}
#else
INCLUDE_ASM("src/seg2/tu_E4F80", func_8011CCA8);
#endif
