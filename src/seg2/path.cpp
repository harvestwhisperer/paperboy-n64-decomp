#include "common.h"
#include "ultra_gu.h"
#include "types/path.h"
#include "src/main/math.h"

// An unused vector of a header's inline function.
static inline void unusedVector(Vec3f* out) {
    Vec3f v = { -1.5f, 1.0f, -0.25f };
    *out = v;
}

static inline void vec3_add(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void vec3_sub(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void vec3_scale(Vec3f* v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void vec3_scaleTo(Vec3f* out, Vec3f* v, f32 s) {
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static inline f32 vec3_dot(Vec3f* a, Vec3f* b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline f32 vec3_length(Vec3f* v) {
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static inline f32 vec3_distSq(Vec3f* a, Vec3f* b) {
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;
    f32 dz = a->z - b->z;
    return dx * dx + dy * dy + dz * dz;
}

static inline f32 f32_abs(f32 x) {
    if (x < 0.0f) {
        return -x;
    }
    return x;
}

// The flag of point `i`, as a float.
static inline void nodeFlag(Path* path, u32 i, f32* out) {
    *out = path->flags[i];
}

Path::Path() {
    type = 0;
    count = 0;
    global = 0;
    closed = 0;
    relative = 0;
    unk1C = 0;
    points = NULL;
    flags = NULL;
    segLen = NULL;
    cumLen = NULL;
    unk4 = 1.0f;
    tension = -0.25f;
}

Path::~Path() {
    if (count != 0) {
        if (points != NULL) {
            delete[] points;
        }
        if (flags != NULL) {
            delete[] flags;
        }
        if (segLen != NULL) {
            delete[] segLen;
        }
        if (cumLen != NULL) {
            delete[] cumLen;
        }
    }
}

// Moves a relative path's points by `offset`.
void Path::translate(Vec3f* offset) {
    u32 i;

    if (relative && count != 0) {
        i = 0;
        do {
            points[i].x += offset->x;
            points[i].y += offset->y;
            points[i].z += offset->z;
            i++;
        } while (i < count);
    }
}

void Path::func_80113060(Path* other) {
}

void Path::assign(Path* other) {
    type = other->type;
    unk4 = other->unk4;
    count = other->count;
    global = other->global;
    closed = other->closed;
    relative = other->relative;
    if (points != NULL) {
        delete[] points;
        points = NULL;
    }
    if (flags != NULL) {
        delete[] flags;
        flags = NULL;
    }
    if (count != 0) {
        points = new Vec3f[count];
        flags = new u8[count];
        memcpy(points, other->points, count * sizeof(Vec3f));
        memcpy(flags, other->flags, count);
    }
    updateLengths();
}

void Path::copy(Path* other) {
    assign(other);
}

// Turns a relative path's points about the vertical through `center`.
void Path::rotateAbout(Vec3f* center, f32 angle) {
    Vec3f c;
    Vec3f d;
    u32 i;

    if (relative) {
        Vec3f axis = { 0.0f, 0.0f, 1.0f };
        c = *center;
        for (i = 0; i < count; i++) {
            d.x = points[i].x - c.x;
            d.y = points[i].y - c.y;
            d.z = points[i].z - c.z;
            vec3_rotate_axis_angle(&d, &points[i], &axis, angle);
            points[i].x += c.x;
            points[i].y += c.y;
            points[i].z += c.z;
        }
    }
}

// Rebuilds the segment lengths and the lengths up to each point.
void Path::updateLengths() {
    f32 total = 0.0f;

    if (segLen != NULL) {
        delete[] segLen;
    }
    if (cumLen != NULL) {
        delete[] cumLen;
    }
    if (count != 0) {
        segLen = new f32[count];
        cumLen = new f32[count];
        segLen[0] = total;
        cumLen[0] = total;
        for (u32 i = 1; closed ? i < count + 1 : i < count; i++) {
            u32 j = i % count;
            Vec3f d;
            vec3_sub(&d, &points[i - 1], &points[j]);
            f32 len = vec3_length(&d);
            total += len;
            segLen[j] = len;
            cumLen[j] = total;
        }
    } else {
        segLen = NULL;
        cumLen = NULL;
    }
}

// The point `dist` along the path (wrapped on a closed path, clamped on an open one); the
// search for its segment starts at `seg`. Returns the segment.
u32 Path::getPointAt(f32 dist, Vec3f* out, u32 seg) {
    u32 i;

    if (count == 0) {
        out->z = 0.0f;
        out->y = 0.0f;
        out->x = 0.0f;
        return 0;
    }
    if (closed) {
        if (cumLen[0] == 0.0f) {
            *out = points[0];
            return 0;
        }
        while (dist < 0.0f) {
            dist += cumLen[0];
        }
        while (dist >= cumLen[0]) {
            dist -= cumLen[0];
        }
    } else {
        if (cumLen[count - 1] == 0.0f) {
            *out = points[0];
            return 0;
        }
        if (dist < 0.0f) {
            dist = 0.0f;
        } else if (dist > cumLen[count - 1]) {
            dist = cumLen[count - 1];
        }
    }
    if ((!closed || seg != 0) ? dist >= cumLen[seg] : dist >= 0.0f) {
        for (i = seg; i < count - 1; i++) {
            if (dist < cumLen[i + 1]) {
                break;
            }
        }
    } else {
        for (i = seg; i != 0; i--) {
            if (dist >= cumLen[i]) {
                break;
            }
        }
    }
    if (i != 0) {
        dist -= cumLen[i];
    }
    getPointInSegment(i, dist, out);
    return i;
}

// The point `dist` into segment `seg`.
void Path::getPointInSegment(u32 seg, f32 dist, Vec3f* out) {
    f32 len;

    if (closed) {
        if (seg >= count) {
            seg = count - 1;
        }
    } else if (seg >= count - 1) {
        seg = count - 2;
    }
    len = segLen[(seg + 1) % count];
    if (len <= 0.0f) {
        len = 0.01f;
    }
    interpolate(seg, dist / len, out);
}

// The point at `t` (0..1) of segment `seg`: linear (type 1) or a cardinal spline (type 2).
void Path::interpolate(u32 seg, f32 t, Vec3f* out) {
    Vec3f a;
    Vec3f b;

    if (seg >= count) {
        seg = count - 1;
    }
    switch (type) {
        case 1: {
            Vec3f* p0 = &points[seg];
            Vec3f* p1;
            f32 s = 1.0f - t;

            if (closed && seg == count - 1) {
                p1 = &points[0];
            } else {
                p1 = &points[seg + 1];
            }
            vec3_scaleTo(&a, p0, s);
            vec3_scaleTo(&b, p1, 1.0f - s);
            vec3_add(out, &a, &b);
            break;
        }
        case 2: {
            if (t < 0.0f) {
                t = 0.0f;
            } else if (t > 1.0f) {
                t = 1.0f;
            }
            f32 t2 = t * t;
            f32 t3 = t2 * t;
            f32 s = (1.0f - tension) * 0.5f;
            f32 w0 = s * (-t3 + t2 + t2 - t);
            f32 w1 = (2.0f - s) * t3 + (s - 3.0f) * t2 + 1.0f;
            f32 w2 = (s - 2.0f) * t3 + (3.0f - 2.0f * s) * t2 + s * t;
            f32 w3 = s * (t3 - t2);
            if (seg == 0) {
                seg = count - 1;
            } else {
                seg--;
            }
            vec3_scaleTo(out, &points[seg], w0);
            vec3_scaleTo(&a, &points[(seg + 1) % count], w1);
            vec3_add(out, out, &a);
            vec3_scaleTo(&a, &points[(seg + 2) % count], w2);
            vec3_add(out, out, &a);
            vec3_scaleTo(&a, &points[(seg + 3) % count], w3);
            vec3_add(out, out, &a);
            break;
        }
    }
}

f32 Path::getLength() {
    if (count != 0) {
        if (closed) {
            return cumLen[0];
        }
        return cumLen[count - 1];
    }
    return 0.0f;
}

// Makes the points relative to `origin` (or absolute again).
void Path::setRelative(Vec3f* origin, s32 relative) {
    Vec3f o;
    u32 i;

    if (relative != this->relative) {
        this->relative = relative;
        if (origin != NULL) {
            o = *origin;
            if (!relative) {
                o.x = -o.x;
                o.y = -o.y;
                o.z = -o.z;
            }
            for (i = 0; i < count; i++) {
                Vec3f* p = (Vec3f*)(i * sizeof(Vec3f) + (u32)points);

                p->x -= o.x;
                p->y -= o.y;
                p->z -= o.z;
            }
        }
    }
}

void Path::setTension(f32 tension) {
    this->tension = tension;
    updateLengths();
}

f32 Path::getTension() {
    return tension;
}

// Adds `n` points at the end, copies of the last one (the copies after the first read past the
// old array); a path without points gets `n` zero points.
void Path::addNodes(u32 n) {
    Vec3f* newPoints = new Vec3f[count + n];
    u8* newFlags = new u8[count + n];

    if (count != 0) {
        memcpy(newPoints, points, count * sizeof(Vec3f));
        memcpy(newFlags, flags, count);
        while (n-- != 0) {
            newPoints[count] = points[count - 1];
            newFlags[count] = flags[count - 1];
            count++;
        }
        if (points != NULL) {
            delete[] points;
        }
        if (flags != NULL) {
            delete[] flags;
        }
    } else {
        count = n;
        while (n-- != 0) {
            newPoints[n].x = 0.0f;
            newPoints[n].y = 0.0f;
            newPoints[n].z = 0.0f;
            newFlags[0] = 0;
        }
    }
    points = newPoints;
    flags = newFlags;
    updateLengths();
}

void Path::grow(u32 n) {
    if (n != 0) {
        addNodes(n);
    }
}

// Inserts a point after `index`, halfway between its neighbours.
void Path::insertNode(u32 index) {
    Vec3f* newPoints = new Vec3f[count + 1];
    u8* newFlags = new u8[count + 1];

    memcpy(newPoints, points, (index + 1) * sizeof(Vec3f));
    memcpy(newFlags, flags, index + 1);
    memcpy(&newPoints[index + 1], &points[index], (count - index) * sizeof(Vec3f));
    memcpy(&newFlags[index + 1], &flags[index], count - index);
    count++;
    if (points != NULL) {
        delete[] points;
    }
    if (flags != NULL) {
        delete[] flags;
    }
    points = newPoints;
    flags = newFlags;
    if (index != 0) {
        vec3_add(&newPoints[index], &newPoints[index - 1], &newPoints[index + 1]);
        vec3_scale(&newPoints[index], 0.5f);
    }
    updateLengths();
}

// Removes `n` points from `index` on.
void Path::removeNodes(u32 index, u32 n) {
    Vec3f* newPoints = NULL;
    u8* newFlags = NULL;

    if (n < count) {
        newPoints = new Vec3f[count - n];
        newFlags = new u8[count - n];
        memcpy(newPoints, points, index * sizeof(Vec3f));
        memcpy(newFlags, flags, index);
        memcpy(&newPoints[index], &points[index + n], (count - index - n) * sizeof(Vec3f));
        memcpy(&newFlags[index], &flags[index + n], count - index - n);
    }
    if (points != NULL) {
        delete[] points;
    }
    if (flags != NULL) {
        delete[] flags;
    }
    points = newPoints;
    flags = newFlags;
    count -= n;
    updateLengths();
}

// Where `pos` lies along the path near point *hint: the direction there (`dir`, the point
// directions blended), the point on the path (`point`) and the blended flag value; *hint
// becomes the nearer point.
void Path::project(u8* hint, Vec3f pos, Vec3f* dir, Vec3f* point, f32* flag) {
    Vec3f here;
    Vec3f toPos;
    Vec3f tangent;
    Vec3f tangent0;
    Vec3f tangent1;
    Vec3f p0;
    Vec3f p1;
    Vec3f d0;
    Vec3f d1;
    Vec3f a;
    Vec3f b;
    f32 flag0;
    u8 nearest;
    u8 prev;
    u8 next;
    u8 i1;
    u8 i0;

    nearest = climbToNearestNode(*hint, &pos);
    u32 i = nearest;
    if (i == 0) {
        u32 n = count;
        prev = n - 1;
    } else {
        prev = i - 1;
    }
    u32 k = nearest;
    next = k >= count - 1 ? 0 : k + 1;
    here = points[nearest];
    getNodeDirection(nearest, &tangent);
    vec3_sub(&toPos, &pos, &here);
    if (vec3_dot(&tangent, &toPos) > 0.0f) {
        i1 = next;
        i0 = nearest;
    } else {
        i0 = prev;
        i1 = nearest;
    }
    getNodeDirection(i0, &tangent0);
    getNodeDirection(i1, &tangent1);
    p0 = points[i0];
    p1 = points[i1];
    vec3_sub(&d0, &pos, &p0);
    vec3_sub(&d1, &pos, &p1);
    f32 e0 = f32_abs(vec3_dot(&tangent0, &d0));
    f32 e1 = f32_abs(vec3_dot(&tangent1, &d1));
    f32 w = e0 / (e0 + e1);
    if (w > 0.5f) {
        *hint = i1;
    } else {
        *hint = i0;
    }
    f32 v = 1.0f - w;
    nodeFlag(this, i0, &flag0);
    *flag = flags[i1] * w + flag0 * v;
    Vec3f* pa = &a;
    vec3_scaleTo(&a, &tangent1, w);
    vec3_scaleTo(&b, &tangent0, v);
    vec3_add(dir, pa, &b);
    vec3_scaleTo(&a, &p1, w);
    vec3_scaleTo(&b, &p0, v);
    vec3_add(point, pa, &b);
}

void Path::getNodeDistance(u32 index, f32* out) {
    if (count == 0) {
        *out = 0.0f;
        return;
    }
    if (index >= count) {
        *out = 0.0f;
        return;
    }
    *out = cumLen[index];
}

void Path::getNode(u32 index, Vec3f* out) {
    if (count == 0) {
        if (index == 0) {
            out->x = 0.0f;
            out->y = 0.0f;
            out->z = 0.0f;
            return;
        }
    } else if (index == 0) {
        *out = points[0];
        return;
    }
    if (count < index) {
        *out = points[count];
    } else {
        *out = points[index];
    }
}

void Path::setNode(u32 index, Vec3f* v) {
    points[index] = *v;
    updateLengths();
}

u8 Path::getNodeFlag(u32 index) {
    return flags[index];
}

void Path::setNodeFlag(u32 index, u8 flag) {
    flags[index] = flag;
}

// The direction of the segment from point `index`.
void Path::getSegmentDirection(u8 index, Vec3f* out) {
    u8 next = index + 1;

    if (next >= count) {
        next = 0;
    }
    vec3_sub(out, &points[next], &points[index]);
    vec3_normalize(out, out);
}

// The direction of the path at point `index`: the mean of its two segments' directions.
void Path::getNodeDirection(u8 index, Vec3f* out) {
    Vec3f d0;
    Vec3f d1;
    Vec3f a;
    Vec3f b;
    u8 prev;

    getSegmentDirection(index, &d1);
    u32 i = index;
    if (i == 0) {
        u32 n = count;
        prev = n - 1;
    } else {
        prev = i - 1;
    }
    getSegmentDirection(prev, &d0);
    vec3_scaleTo(&a, &d1, 0.5f);
    vec3_scaleTo(&b, &d0, 0.5f);
    Vec3f* p = &a;
    vec3_add(out, p, &b);
}

// The index of the point nearest `pos`.
u8 Path::findNearestNode(Vec3f* pos) {
    Vec3f p = *pos;
    f32 best = 1e7f;
    u8 nearest = 0;

    if (count != 0) {
        for (u8 i = 0; i < count; i++) {
            Vec3f q;
            getNode(i, &q);
            f32 d = vec3_distSq(&q, &p);
            if (d < best) {
                best = d;
                nearest = i;
            }
        }
    }
    return nearest;
}

// From point `index`, the nearest point to `pos` along the path (moving toward the nearer
// neighbour until neither is nearer).
u8 Path::climbToNearestNode(u8 index, Vec3f* pos) {
    Vec3f a;
    Vec3f b;
    Vec3f c;
    u32 m = index;
    u8 prev;
    u8 next;
    if (m == 0) {
        m = count;
    }
    prev = m - 1;
    u32 k = index;
    next = k >= count - 1 ? 0 : k + 1;
    u32 n = next;
    a = points[prev];
    b = points[index];
    c = points[n];
    f32 da = vec3_distSq(pos, &a);
    f32 db = vec3_distSq(pos, &b);
    f32 dc = vec3_distSq(pos, &c);
    if (db <= da) {
        if (db <= dc) {
            return index;
        }
    } else if (da < dc) {
        return climbToNearestNode(prev, pos);
    }
    return climbToNearestNode(n, pos);
}
