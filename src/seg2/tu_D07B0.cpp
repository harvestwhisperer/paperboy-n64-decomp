#include "common.h"
#include "types/unk_800BB250.h"
#include "types/unk_800B9300.h"
#include "src/main/tu_E2C0.h"

static inline void vec3_sub(Vec3f* a, Vec3f* b, Vec3f* out) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void vec2_scale(f32* v, f32 s) {
    v[0] *= s;
    v[1] *= s;
}

// Scales the horizontal part of `dir` to 0.75 (the length left by a vertical part of 0.5).
static inline void flatten(Vec3f* dir) {
    f32 flat[2];

    flat[0] = dir->x;
    flat[1] = dir->y;
    vec2_normalize(flat, flat);
    vec2_scale(flat, 0.75f);
    dir->x = flat[0];
    dir->y = flat[1];
}

// Turns the object toward the target; a direction steeper than 30 degrees is clamped to it.
void Unk_800BB250::vfunc4(s32 dt) {
    Vec3f pos = obj->pos;
    Vec3f targetPos;
    Vec3f dir;
    Vec3f up;

    obj->vfunc30(&dir, &up);
    target->func_80122414(&targetPos);
    vec3_sub(&targetPos, &pos, &dir);
    up.x = 0.0f;
    up.y = 0.0f;
    up.z = 1.0f;
    vec3_normalize(&dir, &dir);
    if (dir.z > 0.5f) {
        dir.z = 0.5f;
        flatten(&dir);
    } else if (dir.z < -0.5f) {
        dir.z = -0.5f;
        flatten(&dir);
    }
    obj->vfunc31(&dir, &up);
    obj->vfunc32(&pos, 1);
}

Unk_800BB250::~Unk_800BB250() {
}

Unk_800BB250::Unk_800BB250() {
    kind = 0x2C;
    obj = NULL;
}

// Stops the object where it faces.
void Unk_800BB250::vfunc3() {
    Vec3f dir;
    Vec3f up;

    obj->vfunc30(&dir, &up);
    obj->vfunc34(&dir, 0.0f);
}

void Unk_800BB250::vfunc2(Unk_800BB200_Arg target) {
    this->target = (GolWorldEntity*)target.p;
}

// The destructor's atlas name; the base destructor's asm name.
asm(".globl func_80108550\n.set func_80108550, _._12Unk_800BB250\n");
