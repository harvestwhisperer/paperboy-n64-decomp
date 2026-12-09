#include "common.h"
#include "ultra_gu.h"
#include "types/strict_path_motion.h"
#include "types/scripted_object.h"
#include "types/path.h"
#include "types/track_obj.h"
#include "src/main/math.h"
#include "ids/tokens/obb.h"

#ifdef NON_MATCHING
// Moves along the path (see the class), facing 5 units ahead.
void StrictPathMotion::update(s32 dt) {  // differs: unverified draft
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
    speed = obj->getVar(OBB_VAR_SPEED);
    obj->getOrientation(&dir, &up);
    if (forward == 1) {
        dist += speed * t;
        if (path->getLength() < dist) {
            turned = TRUE;
            if (path->closed) {
                dist -= path->getLength();
            } else {
                dist = path->getLength() - (dist - path->getLength());
            }
        }
    } else {
        dist -= speed * t;
        if (dist < 0.0f) {
            turned = TRUE;
            if (path->closed) {
                dist += path->getLength();
            } else {
                dist = -dist;
                forward = 1;
            }
        }
    }
    if (forward || !unk1C) {
        aheadDist = dist + 5.0f;
        if (path->getLength() < aheadDist) {
            if (path->closed) {
                aheadDist -= path->getLength();
            } else {
                aheadDist = path->getLength();
                forward = 0;
            }
        }
    } else {
        aheadDist = dist - 5.0f;
        if (aheadDist < 0.0f) {
            if (!path->closed) {
                aheadDist = 0.0f;
            } else {
                aheadDist += path->getLength();
            }
        }
    }
    lastSeg = seg;
    seg = path->getPointAt(dist, &here, lastSeg);
    path->getPointAt(aheadDist, &ahead, seg);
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
    obj->setMotion(&a, sqrtf(a.x * a.x + a.y * a.y + a.z * a.z));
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
        obj->turnTo(&dir, &up);
    }
    obj->moveTo(&pos, (obj->flags >> 2) & 1);
    lastPos = pos;
    i = 0;
    if (lastSeg < seg) {
        while (lastSeg + i < seg) {
            u8 flag = path->getNodeFlag(seg);

            if (flag != 0) {
                obj->handleEvent(flag + 0x3F);
            }
            i++;
        }
    } else if (seg < lastSeg) {
        while (seg < lastSeg - i) {
            u8 flag = path->getNodeFlag(lastSeg - i);

            if (flag != 0) {
                obj->handleEvent(flag + 0x3F);
            }
            i++;
        }
    }
    if (turned) {
        obj->handleEvent(OBB_EV_PathComplete);
    }
}
#else
INCLUDE_RODATA("src/seg2/strict_path_motion", sStrictPathMotionUp);

INCLUDE_ASM("src/seg2/strict_path_motion", update__16StrictPathMotionl);
#endif

// Jumps to point `index`.
void StrictPathMotion::jumpToNode(u32 index) {
    if (index < path->count) {
        path->getNodeDistance(index, &dist);
        path->getNode(index, &lastPos);
        seg = index;
        lastSeg = index;
    }
}

void StrictPathMotion::reverse() {
    forward = !forward;
}

StrictPathMotion::~StrictPathMotion() {
}

static inline void vec3_clear(Vec3f* v) {
    v->z = 0.0f;
    v->y = 0.0f;
    v->x = 0.0f;
}

StrictPathMotion::StrictPathMotion() {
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

void StrictPathMotion::reset() {
    forward = 1;
    dist = 0.0f;
    seg = 0;
    lastSeg = 0;
}

// Takes the object's path and speed.
void StrictPathMotion::begin() {
    speed = obj->getVar(OBB_VAR_SPEED);
    path = obj->getPath(obj->pathIndex);
    if (path != NULL) {
        path->updateLengths();
    }
    unk1C = 1;
    if (obj->hasVar(OBB_VAR_FACEPATH)) {
        if (obj->getVar(OBB_VAR_FACEPATH) == 0) {
            unk1C = 0;
        }
    } else {
        unk1C = obj->desc->unk8C;
    }
    lastPos = obj->pos;
}

void StrictPathMotion::setPath(Path* path) {
    this->path = path;
}
