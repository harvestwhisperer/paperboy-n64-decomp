#include "common.h"
#include "ultra_gu.h"
#include "types/unk_800BB8A0.h"
#include "types/unk_800B9300.h"
#include "types/unk_80113180.h"
#include "types/unk_800C87D8.h"
#include "src/main/tu_E2C0.h"

#ifdef NON_MATCHING
// Moves along the path (see the class), facing 5 units ahead.
void Unk_800BB8A0::vfunc4(s32 dt) {  // differs: unverified draft
    static const Vec3f worldUp = { 0.0f, 0.0f, 1.0f };
    Vec3f dir;
    Vec3f up;
    Vec3f here;
    Vec3f ahead;
    Vec3f toAhead;
    Vec3f look;
    Vec3f side;
    Vec3f pos;
    Vec3f a;
    Vec3f b;
    f32 t = dt * 0.001f;
    f32 aheadDist;
    f32 k;
    f32 inv;
    s32 turned = FALSE;
    s32 zero;
    u32 i;

    if (path == NULL || path->count == 0) {
        return;
    }
    speed = (s8)obj->func_80100FF0(0x32);
    obj->vfunc30(&dir, &up);
    if (forward == 1) {
        dist += speed * t;
        if (path->func_80112DA0() < dist) {
            turned = TRUE;
            if (path->closed) {
                dist -= path->func_80112DA0();
            } else {
                dist = path->func_80112DA0() - (dist - path->func_80112DA0());
            }
        }
    } else {
        dist -= speed * t;
        if (dist < 0.0f) {
            turned = TRUE;
            if (path->closed) {
                dist += path->func_80112DA0();
            } else {
                dist = -dist;
                forward = 1;
            }
        }
    }
    if (forward || !unk1C) {
        aheadDist = dist + 5.0f;
        if (path->func_80112DA0() < aheadDist) {
            if (path->closed) {
                aheadDist -= path->func_80112DA0();
            } else {
                aheadDist = path->func_80112DA0();
                forward = 0;
            }
        }
    } else {
        aheadDist = dist - 5.0f;
        if (aheadDist < 0.0f) {
            if (!path->closed) {
                aheadDist = 0.0f;
            } else {
                aheadDist += path->func_80112DA0();
            }
        }
    }
    lastSeg = seg;
    seg = path->func_80111838(dist, &here, lastSeg);
    path->func_80111838(aheadDist, &ahead, seg);
    toAhead.x = ahead.x - here.x;
    toAhead.y = ahead.y - here.y;
    toAhead.z = ahead.z - here.z;
    vec3_normalize(&toAhead, &look);
    k = t * 7.5f;
    a.x = look.x * k;
    a.y = look.y * k;
    a.z = look.z * k;
    b.x = dir.x * (1.0f - k);
    b.y = dir.y * (1.0f - k);
    b.z = dir.z * (1.0f - k);
    look.x = a.x + b.x;
    look.y = a.y + b.y;
    look.z = a.z + b.z;
    pos = here;
    inv = 1.0f / t;
    a.x = (pos.x - lastPos.x) * inv;
    a.y = (pos.y - lastPos.y) * inv;
    a.z = (pos.z - lastPos.z) * inv;
    obj->vfunc34(&a, sqrtf(a.x * a.x + a.y * a.y + a.z * a.z));
    zero = FALSE;
    if (toAhead.x == 0.0f && toAhead.y == 0.0f && toAhead.z == 0.0f) {
        zero = TRUE;
    }
    if (!zero) {
        b = worldUp;
        side.x = look.y * b.z - look.z * b.y;
        side.y = look.z * b.x - look.x * b.z;
        side.z = look.x * b.y - look.y * b.x;
        up.x = side.y * look.z - side.z * look.y;
        up.y = side.z * look.x - side.x * look.z;
        up.z = side.x * look.y - side.y * look.x;
        side.x = look.y * up.z - look.z * up.y;
        side.y = look.z * up.x - look.x * up.z;
        side.z = look.x * up.y - look.y * up.x;
        dir.x = up.y * side.z - up.z * side.y;
        dir.y = up.z * side.x - up.x * side.z;
        dir.z = up.x * side.y - up.y * side.x;
        vec3_normalize(&dir, &dir);
        vec3_normalize(&up, &up);
        obj->vfunc31(&dir, &up);
    }
    obj->vfunc32(&pos, (obj->flags >> 2) & 1);
    lastPos = pos;
    i = 0;
    if (lastSeg < seg) {
        while (lastSeg + i < seg) {
            u8 flag = path->func_80112B88(seg);

            if (flag != 0) {
                obj->func_800FB8D0(flag + 0x3F);
            }
            i++;
        }
    } else if (seg < lastSeg) {
        while (seg < lastSeg - i) {
            u8 flag = path->func_80112B88(lastSeg - i);

            if (flag != 0) {
                obj->func_800FB8D0(flag + 0x3F);
            }
            i++;
        }
    }
    if (turned) {
        obj->func_800FB8D0(0x3D);
    }
}
#else
INCLUDE_RODATA("src/seg2/tu_D71A0", D_800BB880);

INCLUDE_ASM("src/seg2/tu_D71A0", func_8010EDC0);
#endif

// Jumps to point `index`.
void Unk_800BB8A0::func_8010F49C(u32 index) {
    if (index < path->count) {
        path->func_80112C74(index, &dist);
        path->func_80112BE0(index, &lastPos);
        seg = index;
        lastSeg = index;
    }
}

void Unk_800BB8A0::vfunc5() {
    forward = !forward;
}

Unk_800BB8A0::~Unk_800BB8A0() {
}

static inline void vec3_clear(Vec3f* v) {
    v->z = 0.0f;
    v->y = 0.0f;
    v->x = 0.0f;
}

Unk_800BB8A0::Unk_800BB8A0() {
    kind = 0x2E;
    forward = 1;
    obj = NULL;
    path = NULL;
    speed = 0.0f;
    unk14 = 0;
    dist = 0.0f;
    seg = 0;
    lastSeg = 0;
    vec3_clear(&lastPos);
}

void Unk_800BB8A0::vfunc6() {
    forward = 1;
    dist = 0.0f;
    seg = 0;
    lastSeg = 0;
}

// Takes the object's path and speed.
void Unk_800BB8A0::vfunc3() {
    speed = (s8)obj->func_80100FF0(0x32);
    path = obj->func_800F9568(obj->unk10D);
    if (path != NULL) {
        path->func_80111688();
    }
    unk1C = 1;
    if (obj->func_80101078(0x3C)) {
        if ((s8)obj->func_80100FF0(0x3C) == 0) {
            unk1C = 0;
        }
    } else {
        unk1C = obj->desc->unk8C;
    }
    lastPos = obj->pos;
}

void Unk_800BB8A0::func_8010F680(Unk_80113180* path) {
    this->path = path;
}

// The destructor's atlas name.
asm(".globl func_8010F50C\n.set func_8010F50C, _._12Unk_800BB8A0\n");
