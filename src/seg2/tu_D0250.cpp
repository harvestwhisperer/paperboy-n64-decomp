#include "common.h"
#include "ultra_gu.h"
#include "types/unk_800BAC50.h"
#include "types/unk_80111504.h"
#include "src/seg2/tu_D9810.h"

static inline f32 vec3_dist(Vec3f* a, Vec3f* b) {
    f32 dx = a->x - b->x;
    f32 dy;
    f32 dz;

    dx = dx * dx;
    dy = a->y - b->y;
    dy = dy * dy;
    dz = a->z - b->z;
    dz = dz * dz;
    return sqrtf(dx + dy + dz);
}

// How far the object is from its start point (its position as the effect system holds it).
f32 Unk_800BAC50::func_80107E70() {
    Vec3f pos;

    func_800FA30C(&pos);
    D_80129040->table.func_800EEEC4(this, &pos);
    return vec3_dist(&pos, &start);
}

Unk_800BAC50::~Unk_800BAC50() {
}

Unk_800BAC50::Unk_800BAC50() {
}

void Unk_800BAC50::vfunc24() {
    Unk_800B9300::vfunc24();
}

void Unk_800BAC50::vfunc26(s32 dt) {
    Unk_800B9300::vfunc26(dt);
}

void Unk_800BAC50::vfunc57() {
    Unk_800B9300::vfunc57();
    start.x = 0.0f;
    start.y = 0.0f;
    start.z = 0.0f;
}

void Unk_800BAC50::func_80107FCC(Vec3f* out) {
    *out = start;
}

void Unk_800BAC50::func_80107FEC(Vec3f* v) {
    start = *v;
}

// The destructor's atlas name; the base destructor's asm name.
asm(".globl func_80107F0C\n.set func_80107F0C, _._12Unk_800BAC50\n"
    ".set _._12Unk_800B9300, func_80101DDC\n");
