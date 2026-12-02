#include "common.h"
#include "types/unk_800BC6D0.h"
#include "src/seg2/tu_E1810.h"

void Unk_800BC6D0::vfunc12() {
    D_80129570->func_801195D8(this);
    obj = 0;
}

void Unk_800BC6D0::vfunc11(Unk_800CAA20* handle) {
    obj = (Unk_800C87D8*)handle;
    if (unk1C == 0) {
        vfunc12();
    }
}

void Unk_800BC6D0::vfunc10() {
    unk1C = 0;
}

void Unk_800BC6D0::vfunc9() {
    unk1C = 1;
}

s32 Unk_800BC6D0::vfunc4() {
    if (next != NULL) {
        next->vfunc4();
    }
    return 0;
}

s32 Unk_800BC6D0::vfunc3(s32 dt) {
    if (next != NULL) {
        next->vfunc3(dt);
    }
    if (obj != 0 && unk1C == 0) {
        vfunc12();
    } else if (unk1C != 0 && obj == 0) {
        D_80129570->func_801195E0(this);
    }
    return 0;
}

void Unk_800BC6D0::vfunc2() {
    Unk_800BBAA0::vfunc2();
}

void Unk_800BC6D0::vfunc6(s32 type, Unk_800BC6D0_Owner* owner, Unk_8011AFC4* record) {
    this->type = type;
    this->owner = owner;
    this->record = record;
    Unk_800BBAA0::vfunc1();
}

INCLUDE_RODATA("src/seg2/tu_E1460", D_800BC6D0);

#ifdef NON_MATCHING
// differs: rename pending (_._12Unk_800BC6D0, _vt.12Unk_800BC6D0)
Unk_800BC6D0::~Unk_800BC6D0() {
}
#else
INCLUDE_ASM("src/seg2/tu_E1460", func_80119214);
#endif

#ifdef NON_MATCHING
// differs: rename pending (_vt.12Unk_800BC6D0)
Unk_800BC6D0::Unk_800BC6D0() {
    next = NULL;
    record = NULL;
    type = 0;
    priority = 0;
    unk1C = 0;
}
#else
INCLUDE_ASM("src/seg2/tu_E1460", func_80119238);
#endif

s8 Unk_800BC6D0::func_80119280() {
    return priority;
}

s32 Unk_800BC6D0::func_8011928C() {
    return unk1C != 0 && obj != 0;
}

s32 Unk_800BC6D0::func_801192A8() {
    return obj != 0;
}

s32 Unk_800BC6D0::func_801192B4() {
    return unk1C;
}

Unk_800BC6D0* Unk_800BC6D0::func_801192C0() {
    return next;
}

void Unk_800BC6D0::func_801192CC(Unk_800BC6D0* next) {
    this->next = next;
}

Unk_8011AFC4* Unk_800BC6D0::func_801192D4() {
    return record;
}

void Unk_800BC6D0::vfunc8() {
}

void Unk_800BC6D0::vfunc7() {
}
