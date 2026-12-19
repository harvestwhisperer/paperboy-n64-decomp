#include "common.h"
#include "ultra_gu.h"
#include "types/strict_path_motion.h"
#include "types/scripted_object.h"
#include "types/path.h"
#include "types/track_obj.h"
#include "src/main/math.h"
#include "ids/tokens/obb.h"

static inline void vec3_cross(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void vec3_scaleTo(Vec3f* out, Vec3f* v, f32 s) {
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static inline void vec3_scale(Vec3f* v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void vec3_sum(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void vec3_diff(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void vec3_clear(Vec3f* v) {
    v->z = 0.0f;
    v->y = 0.0f;
    v->x = 0.0f;
}

static inline f32 vec3_length(Vec3f* v) {
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static inline s32 vec3_isZero(Vec3f* v) {
    s32 zero = FALSE;

    if (v->x == 0.0f && v->y == 0.0f && v->z == 0.0f) {
        zero = TRUE;
    }
    return zero;
}

// Moves along the path (see the class), facing 5 units ahead.
void StrictPathMotion::update(s32 dt) {
    Vec3f pos;  // not used
    Vec3f dir;
    Vec3f up;
    Vec3f here;
    Vec3f ahead;
    Vec3f toAhead;
    Vec3f look;
    Vec3f side;
    Vec3f next;
    Vec3f a;
    Vec3f b;
    f32 t = dt * 0.001f;
    f32 aheadDist;
    f32 k;
    f32 inv;
    s32 turned = FALSE;
    u32 i;

    if (path == NULL || path->count == 0) {
        return;
    }
    speed = obj->getVar(OBB_VAR_SPEED);
    obj->getOrientation(&dir, &up);
    pos = obj->pos;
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
            if (path->closed) {
                aheadDist += path->getLength();
            } else {
                aheadDist = 0.0f;
            }
        }
    }
    lastSeg = seg;
    seg = path->getPointAt(dist, &here, lastSeg);
    path->getPointAt(aheadDist, &ahead, seg);
    vec3_diff(&toAhead, &ahead, &here);
    vec3_normalize(&toAhead, &look);
    k = t * 7.5f;
    Vec3f* part = &a;
    vec3_scaleTo(&a, &look, k);
    vec3_scaleTo(&b, &dir, 1.0f - k);
    vec3_sum(&look, part, &b);
    next = here;
    inv = 1.0f / t;
    vec3_diff(&a, &next, &lastPos);
    vec3_scale(&a, inv);
    obj->setMotion(&a, vec3_length(&a));
    if (!vec3_isZero(&toAhead)) {
        b = (Vec3f){ 0.0f, 0.0f, 1.0f };
        vec3_cross(&side, &look, &b);
        vec3_cross(&up, &side, &look);
        vec3_cross(&side, &look, &up);
        vec3_cross(&dir, &up, &side);
        vec3_normalize(&dir, &dir);
        vec3_normalize(&up, &up);
        obj->turnTo(&dir, &up);
    }
    obj->moveTo(&next, (obj->flags >> 2) & 1);
    lastPos = next;
    i = 0;
    if (seg > lastSeg) {
        while (lastSeg + i < seg) {
            s8 flag = path->getNodeFlag(seg);

            if (flag != 0) {
                obj->handleEvent(flag + 0x3F);
            }
            i++;
        }
    } else if (seg < lastSeg) {
        while (seg < lastSeg - i) {
            s8 flag = path->getNodeFlag(lastSeg - i);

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

void StrictPathMotion::setPath(Path* path) {
    this->path = path;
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

void StrictPathMotion::reset() {
    forward = 1;
    dist = 0.0f;
    seg = 0;
    lastSeg = 0;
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

StrictPathMotion::~StrictPathMotion() {
}

void StrictPathMotion::reverse() {
    forward = !forward;
}

// Jumps to point `index`.
void StrictPathMotion::jumpToNode(u32 index) {
    if (index < path->count) {
        path->getNodeDistance(index, &dist);
        path->getNode(index, &lastPos);
        seg = index;
        lastSeg = index;
    }
}
