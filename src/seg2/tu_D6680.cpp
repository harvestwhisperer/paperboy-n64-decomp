#include "common.h"
#pragma implementation "unk_800BB700.h"
#include "types/unk_800BB700.h"
#include "types/unk_800B9300.h"

Unk_800BB700::~Unk_800BB700() {
}

Unk_800BB700::Unk_800BB700() {
    kind = 0x3B;
    obj = NULL;
}

// The inline tail, emitted after the vtable (and its literal after it) in reverse order.
inline void Unk_800BB700::vfunc3() {
    speed = (s8)obj->func_80100FF0(0x32);
}

// Raises the target (the object itself if it has none) by `speed` per second.
inline void Unk_800BB700::vfunc4(s32 dt) {
    f32 t = dt * 0.001f;
    Unk_800B9300* e = (Unk_800B9300*)obj->target;
    Vec3f pos;

    if (e == NULL) {
        e = obj;
    }
    pos = e->pos;
    pos.z += t * speed;
    e->vfunc32(&pos, 1);
}

// The destructor's atlas name.
asm(".globl func_8010E2A0\n.set func_8010E2A0, _._12Unk_800BB700\n");
