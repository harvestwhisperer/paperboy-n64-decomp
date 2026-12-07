#include "common.h"
#include "types/unk_800BB6C0.h"
#include "types/unk_800B9300.h"

Unk_800BB6C0::~Unk_800BB6C0() {
}

Unk_800BB6C0::Unk_800BB6C0() {
    kind = 0x37;
    obj = NULL;
}

void Unk_800BB6C0::vfunc4(s32 dt) {
}

// Back home, at rest.
void Unk_800BB6C0::vfunc3() {
    obj->vfunc34(&obj->Unk_800B8BC8::dir, 0.0f);
    obj->vfunc32(&obj->offset, 0);
    obj->vfunc31(&obj->Unk_800B8BC8::dir, &obj->up);
}

// The destructor's atlas name.
asm(".globl func_8010E1B0\n.set func_8010E1B0, _._12Unk_800BB6C0\n");
