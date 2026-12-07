#include "common.h"
#include "types/unk_800BB7B8.h"
#include "types/unk_800B9300.h"
#include "types/unk_800BC8F8.h"
#include "types/unk_800EFF10.h"
#include "types/game.h"
#include "src/seg2/tu_B78F0.h"
#include "src/seg2/tu_CA860.h"
#include "src/main/tu_E2C0.h"

#ifdef NON_MATCHING
// Falls and bounces: gravity, then on the ground the velocity loses its part into the ground
// (and the direction its part along the normal, for objects with flags bit 9) and 5%.
void Unk_800BB7B8::vfunc4(s32 dt) {  // differs: unverified draft
    Vec3f pos;
    Vec3f vel;
    Vec3f dir;
    Vec3f up;
    Vec3f lost;
    Vec3f normal;
    Vec3f side;
    Vec3f next;
    Vec3f step;
    Vec3f gravity;
    Vec3f n;
    Vec3f along;
    f32 speed;
    f32 t;
    f32 d;
    s32 landed;

    if (dt == 0) {
        dt = 30;
    }
    gravity.x = 0.0f;
    gravity.y = 0.0f;
    gravity.z = -16.0f;
    t = dt * 0.001f;
    obj->vfunc30(&dir, &up);
    pos = obj->pos;
    obj->vfunc33(&vel, &speed);
    gravity.x *= t;
    gravity.y *= t;
    gravity.z *= t;
    vel.x += gravity.x;
    vel.y += gravity.y;
    vel.z += gravity.z;
    side.x = dir.y * up.z - dir.z * up.y;
    side.y = dir.z * up.x - dir.x * up.z;
    side.z = dir.x * up.y - dir.y * up.x;
    step.x = vel.x * t;
    step.y = vel.y * t;
    step.z = vel.z * t;
    next.x = pos.x + step.x;
    next.y = pos.y + step.y;
    next.z = pos.z + step.z;
    probe.pos = next;
    D_801286B0->func_800EF510(&probe);
    landed = FALSE;
    if (next.z < probe.ground.z || obj->func_800F9850()) {
        next.z = probe.ground.z;
        normal = probe.normal;
        if ((obj->flags >> 9) & 1) {
            up = probe.normal;
            vec3_normalize(&up, &n);
            d = dir.x * n.x + dir.y * n.y + dir.z * n.z;
            along.x = n.x * d;
            along.y = n.y * d;
            along.z = n.z * d;
            dir.x -= along.x;
            dir.y -= along.y;
            dir.z -= along.z;
        }
        if (normal.x * vel.x + normal.y * vel.y + normal.z * vel.z < 0.0f) {
            vec3_normalize(&normal, &n);
            d = vel.x * n.x + vel.y * n.y + vel.z * n.z;
            lost.x = n.x * d;
            lost.y = n.y * d;
            lost.z = n.z * d;
            vel.x -= lost.x;
            vel.y -= lost.y;
            vel.z -= lost.z;
        }
        vel.x *= 0.95f;
        vel.y *= 0.95f;
        vel.z *= 0.95f;
        if (normal.z > 0.45f) {
            landed = TRUE;
        }
    }
    obj->vfunc34(&vel, speed);
    obj->vfunc31(&dir, &up);
    obj->vfunc32(&next, 1);
    if (landed) {
        obj->func_800FB8D0(0x88);
        if (vel.z < -0.5f) {
            obj->func_800FB8D0(0x87);
        }
    }
    if (effect != -1) {
        // The player as the Unk_800B9300 it derives from (worker R3's class).
        ((Unk_800BC8F8*)((Unk_800B9300*)D_80128FD8)->func_80100F78(effect))->func_8011A760((s32)obj, NULL, -1);
    }
}
#else
INCLUDE_ASM("src/seg2/tu_D69F0", func_8010E610);
#endif

// Clears the probe; the effect is key 0x42, if the object has it.
void Unk_800BB7B8::vfunc3() {
    probe.func_800EFE30();
    if (obj->func_80101078(0x42)) {
        effect = obj->func_80100FF0(0x42);
    } else {
        effect = -1;
    }
}

Unk_800BB7B8::~Unk_800BB7B8() {
}

Unk_800BB7B8::Unk_800BB7B8() {
    kind = 0x35;
    obj = NULL;
}

// The destructor's atlas name.
asm(".globl func_8010EAF8\n.set func_8010EAF8, _._12Unk_800BB7B8\n");
