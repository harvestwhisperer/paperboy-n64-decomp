#include "common.h"
#include "types/unk_800BB688.h"
#include "types/unk_800B9300.h"
#include "types/unk_80111504.h"
#include "src/seg2/tu_D9810.h"
#include "src/main/tu_E2C0.h"

static inline void vec3_sub(Vec3f* a, Vec3f* b, Vec3f* out) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void vec3_add(Vec3f* a, Vec3f* b) {
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

// Moves the object away from `from` at `speed`, facing away from it.
void Unk_800BB688::vfunc4(s32 dt) {
    Vec3f pos = obj->pos;
    Vec3f fromPos;
    Vec3f dir;
    Vec3f up;
    Vec3f away;
    Vec3f step;
    f32 dist;

    obj->vfunc30(&dir, &up);
    from->func_80122414(&fromPos);
    vec3_sub(&pos, &fromPos, &away);
    obj->vfunc34(&away, speed);
    obj->vfunc31(&away, &up);
    vec3_normalize(&away, &away);
    dist = speed * dt * 0.001f;
    step.x = away.x * dist;
    step.y = away.y * dist;
    step.z = away.z * dist;
    vec3_add(&pos, &step);
    probe.pos = pos;
    D_80129040->unk0.func_800EF510(&probe);
    obj->vfunc32(&pos, 1);
}

Unk_800BB688::~Unk_800BB688() {
}

Unk_800BB688::Unk_800BB688() {
    kind = 0x36;
    obj = NULL;
}

void Unk_800BB688::vfunc3() {
    probe.func_800EFE30();
}

void Unk_800BB688::vfunc2(Unk_800BB200_Arg from) {
    this->from = (GolWorldEntity*)from.p;
}

void Unk_800BB688::func_8010E1A0(f32 speed) {
    this->speed = speed;
}

// The destructor's atlas name.
asm(".globl func_8010E110\n.set func_8010E110, _._12Unk_800BB688\n");
