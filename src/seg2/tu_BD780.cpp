#include "common.h"
#include "types/unk_800B88D0.h"
#include "types/unk_800BC580.h"
#include "types/unk_800C87D8.h"
#include "types/scene/gol_billboard.h"

// Moves the object, its billboard and its children.
void Unk_800B88D0::vfunc32(Vec3f* pos, s32 arg) {
    if (obj != NULL) {
        obj->obj->billboard->vfunc3(pos);
    }
    GolWorldEntity::vfunc3(pos);
    for (u32 i = 0; i < numChildren; i++) {
        children[i]->func_800F7F70(this);
    }
}

void Unk_800B88D0::vfunc60(Vec3f* out) {
    if (obj != NULL) {
        obj->obj->billboard->func_80122414(out);
    } else {
        GolWorldEntity::vfunc2(out);
    }
}

void Unk_800B88D0::vfunc31(Vec3f* dir, Vec3f* up) {
    vec3_normalize(dir, &this->dir);
    vec3_normalize(up, &this->up);
}

void Unk_800B88D0::vfunc30(Vec3f* dir, Vec3f* up) {
    *dir = this->dir;
    *up = this->up;
}

INCLUDE_RODATA("src/seg2/tu_BD780", D_800B88D0);

#ifdef NON_MATCHING
Unk_800B88D0::~Unk_800B88D0() {  // differs: matches; needs its atlas name (_._12Unk_800B88D0; the vtable _vt.12Unk_800B88D0)
}
#else
INCLUDE_ASM("src/seg2/tu_BD780", func_800F54F0);
#endif

INCLUDE_RODATA("src/seg2/tu_BD780", D_800B8AB8);

#ifdef NON_MATCHING
Unk_800B88D0::Unk_800B88D0() {  // differs: matches; needs the vtable's atlas name (_vt.12Unk_800B88D0)
    dir.y = 0.0f;
    dir.z = 0.0f;
    up.x = 0.0f;
    up.y = 0.0f;
    dir.x = 1.0f;
    up.z = 1.0f;
}
#else
INCLUDE_ASM("src/seg2/tu_BD780", func_800F5514);
#endif

void Unk_800B88D0::vfunc24() {
    Unk_800B9300::vfunc24();
}

void Unk_800B88D0::vfunc26(s32 steps) {
    Unk_800B9300::vfunc26(steps);
}

void Unk_800B88D0::vfunc57() {
    Unk_800B9300::vfunc57();
}
