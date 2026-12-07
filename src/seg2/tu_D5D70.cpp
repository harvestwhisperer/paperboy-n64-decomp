#include "common.h"
#include "types/unk_800BB640.h"
#include "types/unk_800B9300.h"
#include "types/unk_800C87D8.h"
#include "types/unk_800EFF10.h"
#include "src/seg2/tu_B78F0.h"
#include "src/main/tu_E2C0.h"

#ifdef NON_MATCHING
// Rolls along the ground (see the class); in the air it falls.
void Unk_800BB640::vfunc4(s32 dt) {  // differs: unverified draft
    static const Vec3f worldUp = { 0.0f, 0.0f, 1.0f };
    Vec3f pos;
    Vec3f vel;
    Vec3f dir;
    Vec3f up;
    Vec3f side;
    Vec3f step;
    Vec3f gravity;
    Vec3f vertical;
    Vec3f back;
    f32 speed;
    f32 t;
    s32 i;

    gravity.x = 0.0f;
    gravity.y = 0.0f;
    gravity.z = -16.0f;
    t = dt * 0.001f;
    obj->vfunc30(&dir, &up);
    pos = obj->pos;
    obj->vfunc33(&vel, &speed);
    step.x = vel.x * t;
    step.y = vel.y * t;
    step.z = vel.z * t;
    side.x = dir.y * up.z - dir.z * up.y;
    side.y = dir.z * up.x - dir.x * up.z;
    side.z = dir.x * up.y - dir.y * up.x;
    pos.x += step.x;
    pos.y += step.y;
    pos.z += step.z;
    probe.pos = pos;
    D_801286B0->func_800EF510(&probe);
    if (pos.z < probe.ground.z || obj->func_800F9850()) {
        if (!(obj->desc->flags & 0x2000)) {
            vertical = worldUp;
            i = 0;
            if (probe.normal.x * vertical.x + probe.normal.y * vertical.y + probe.normal.z * vertical.z < 0.5f) {
                side.x = -side.x;
                side.z = -side.z;
                side.y = -side.y;
                do {
                    back.x = step.x * -3.0f;
                    back.y = step.y * -3.0f;
                    back.z = step.z * -3.0f;
                    pos.x += back.x;
                    pos.y += back.y;
                    pos.z += back.z;
                    probe.pos = pos;
                    D_801286B0->func_800EF510(&probe);
                } while (probe.normal.x * vertical.x + probe.normal.y * vertical.y + probe.normal.z * vertical.z < 0.5f
                         && ++i < 5);
            } else {
                up = probe.normal;
            }
        }
        pos = probe.ground;
        dir.x = up.y * side.z - up.z * side.y;
        dir.y = up.z * side.x - up.x * side.z;
        dir.z = up.x * side.y - up.y * side.x;
        vel = dir;
        vel.x *= speed;
        vel.y *= speed;
        vel.z *= speed;
    } else {
        vel.z += t * gravity.z;
    }
    obj->vfunc34(&vel, speed);
    if (obj->func_800F9820()) {
        up.y = 0.0f;
        up.x = 0.0f;
        up.z = 1.0f;
    }
    obj->vfunc31(&dir, &up);
    obj->vfunc32(&pos, 1);
}
#else
INCLUDE_RODATA("src/seg2/tu_D5D70", D_800BB620);

INCLUDE_ASM("src/seg2/tu_D5D70", func_8010D990);
#endif

Unk_800BB640::~Unk_800BB640() {
}

Unk_800BB640::Unk_800BB640() {
    kind = 0x3C;
    obj = NULL;
}

static inline void vec3_scale(Vec3f* v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

// Sets off along the object's direction at the speed of key 0x32; clears the probe.
void Unk_800BB640::vfunc3() {
    Vec3f vel;
    Vec3f dir;
    Vec3f up;
    f32 speed;

    obj->vfunc30(&dir, &up);
    vec3_normalize(&dir, &vel);
    speed = (s8)obj->func_80100FF0(0x32);
    vec3_scale(&vel, speed);
    obj->vfunc34(&vel, speed);
    probe.func_800EFE30();
}

// The destructor's atlas name.
asm(".globl func_8010DE24\n.set func_8010DE24, _._12Unk_800BB640\n");
