#include "common.h"
#include "ultra_gu.h"
#pragma implementation "unk_800BB598.h"
#include "types/unk_800BB598.h"
#include "types/unk_800B9300.h"
#include "types/unk_800BC8F8.h"
#include "types/unk_800EFF10.h"
#include "types/game.h"
#include "src/seg2/tu_B00E0.h"
#include "src/seg2/tu_B78F0.h"
#include "src/seg2/tu_CA860.h"
#include "src/seg2/tu_D5660.h"
#include "src/main/tu_E2C0.h"

#ifdef NON_MATCHING
// Flies: gravity, a ray from the old to the new position (a hit puts the object there and
// reflects the velocity off the surface at a quarter), a turn about its direction by half the
// distance flown (0.3 of that for flags bit 9), then the effect.
void Unk_800BB598::vfunc4(s32 dt) {  // differs: unverified draft
    Vec3f pos;
    Vec3f vel;
    Vec3f dir;
    Vec3f up;
    Vec3f reflect;
    Vec3f normal;
    Vec3f side;
    Vec3f next;
    Vec3f step;
    Vec3f accel;
    u8 info[0x38];
    Vec3f hit;
    Vec3f n;
    f32 speed;
    f32 t;
    f32 d;
    f32 angle;
    s32 landed = FALSE;
    s32 e;

    accel.x = 0.0f;
    accel.y = 0.0f;
    accel.z = gravity;
    t = dt * 0.001f;
    obj->vfunc30(&dir, &up);
    pos = obj->pos;
    obj->vfunc33(&vel, &speed);
    accel.x *= t;
    accel.y *= t;
    accel.z *= t;
    vel.x += accel.x;
    vel.y += accel.y;
    vel.z += accel.z;
    side.x = dir.y * up.z - dir.z * up.y;
    side.y = dir.z * up.x - dir.x * up.z;
    side.z = dir.x * up.y - dir.y * up.x;
    step.x = vel.x * t;
    step.y = vel.y * t;
    step.z = vel.z * t;
    next.x = pos.x + step.x;
    next.y = pos.y + step.y;
    normal.z = 0.0f;
    normal.y = 0.0f;
    normal.x = 0.0f;
    next.z = pos.z + step.z;
    hit.z = 0.0f;
    hit.y = 0.0f;
    hit.x = 0.0f;
    if (D_801286B0->func_800EFAE0(&pos, &next, info, &hit, &normal, 0)) {
        if (normal.z > 0.75f) {
            landed = TRUE;
        }
        if (normal.x * vel.x + normal.y * vel.y + normal.z * vel.z < 0.0f) {
            next = hit;
            vec3_normalize(&normal, &n);
            d = vel.x * n.x + vel.y * n.y + vel.z * n.z;
            reflect.x = n.x * d;
            reflect.y = n.y * d;
            reflect.z = n.z * d;
            vel.x = vel.x - reflect.x - reflect.x;
            vel.y = vel.y - reflect.y - reflect.y;
            vel.z = vel.z - reflect.z - reflect.z;
            vel.x *= 0.25f;
            vel.y *= 0.25f;
            vel.z *= 0.25f;
        }
    }
    step.x = next.x - pos.x;
    step.y = next.y - pos.y;
    step.z = next.z - pos.z;
    speed = (1.0f / t) * sqrtf(step.x * step.x + step.y * step.y + step.z * step.z);
    angle = speed * t * 0.5f;
    if ((obj->flags >> 9) & 1) {
        angle *= 0.3f;
    }
    func_8000E884(&up, &up, &dir, angle);
    speed = sqrtf(vel.x * vel.x + vel.y * vel.y + vel.z * vel.z);
    obj->vfunc34(&vel, speed);
    obj->vfunc31(&dir, &up);
    obj->vfunc32(&next, 1);
    e = effect;
    if (e != -0x7F) {
        if (e >= 0) {
            // The player as the Unk_800B9300 it derives from (worker R3's class).
            ((Unk_800B9300*)D_80128FD8)->func_80100F78(e)->func_8011A760((s32)obj, NULL, -1);
        } else {
            D_80129030++;
            if (D_80129030 & 1) {
                obj->func_80100F78(-effect)->func_8011A760((s32)obj, NULL, -1);
            }
        }
    }
    if (landed) {
        obj->func_800FB8D0(0x88);
    }
}
#else
INCLUDE_ASM("src/seg2/tu_D5660", func_8010D280);
#endif

Unk_800BB598::~Unk_800BB598() {
}

Unk_800BB598::Unk_800BB598() {
    kind = 0x39;
    obj = NULL;
}

// D_80128620's flag at 0x254, until Unk_80128620 has the field.
static inline u32 slowFall() {
    return *(u32*)((u8*)D_80128620 + 0x254);
}

// The inline tail, emitted after the vtable (its literals after it).
// Reads gravity (key 0x34, else -16; a third of it with the flag) and the effect (key 0x42).
inline void Unk_800BB598::vfunc3() {
    if (obj->func_80101078(0x34)) {
        gravity = (s8)obj->func_80100FF0(0x34);
    } else {
        gravity = -16.0f;
    }
    if (slowFall()) {
        gravity /= 3.0f;
    }
    if (obj->func_80101078(0x42)) {
        effect = obj->func_80100FF0(0x42);
    } else {
        effect = -0x7F;
    }
    probe.func_800EFE30();
}

// The destructor's atlas name.
asm(".globl func_8010D77C\n.set func_8010D77C, _._12Unk_800BB598\n");
