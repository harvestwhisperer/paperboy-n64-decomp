#include "common.h"
#include "ultra_gu.h"
#include "types/unk_80113180.h"
#include "src/seg2/tu_D9920.h"
#include "src/main/tu_E2C0.h"

INCLUDE_RODATA("src/seg2/tu_D9920", D_800BBA20);

INCLUDE_RODATA("src/seg2/tu_D9920", D_800BBA2C);

// Turns a relative path's points about the vertical through `center`.
void Unk_80113180::func_80111540(Vec3f* center, f32 angle) {
    Vec3f c;
    Vec3f d;
    Vec3f axis;
    u32 i;

    if (relative) {
        axis = D_800BBA2C;
        c = *center;
        for (i = 0; i < count; i++) {
            d.x = points[i].x - c.x;
            d.y = points[i].y - c.y;
            d.z = points[i].z - c.z;
            func_8000E884(&d, &points[i], &axis, angle);
            points[i].x += c.x;
            points[i].y += c.y;
            points[i].z += c.z;
        }
    }
}

#ifdef NON_MATCHING
// Rebuilds the segment lengths and the lengths up to each point.
void Unk_80113180::func_80111688() {  // differs: unverified draft
    f32 total = 0.0f;
    Vec3f d;
    u32 i;

    if (segLen != NULL) {
        delete[] segLen;
    }
    if (cumLen != NULL) {
        delete[] cumLen;
    }
    if (count == 0) {
        segLen = NULL;
        cumLen = NULL;
    } else {
        segLen = new f32[count];
        cumLen = new f32[count];
        segLen[0] = 0.0f;
        cumLen[0] = 0.0f;
        for (i = 1; closed ? i < count + 1 : i < count; i++) {
            u32 j = i % count;
            f32 len;

            d.x = points[i - 1].x - points[j].x;
            d.y = points[i - 1].y - points[j].y;
            d.z = points[i - 1].z - points[j].z;
            len = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
            total += len;
            segLen[j] = len;
            cumLen[j] = total;
        }
    }
}
#else
INCLUDE_ASM("src/seg2/tu_D9920", func_80111688);
#endif

#ifdef NON_MATCHING
// The point `dist` along the path (wrapped on a closed path, clamped on an open one); the
// search for its segment starts at `seg`. Returns the segment.
u32 Unk_80113180::func_80111838(f32 dist, Vec3f* out, u32 seg) {  // differs: unverified draft
    f32 total;

    if (count == 0) {
        out->z = 0.0f;
        out->y = 0.0f;
        out->x = 0.0f;
        return 0;
    }
    if (closed) {
        total = cumLen[0];
        if (total == 0.0f) {
            *out = points[0];
            return 0;
        }
        while (dist < 0.0f) {
            dist += total;
        }
        total = cumLen[0];
        while (total <= dist) {
            dist -= total;
        }
    } else {
        total = cumLen[count - 1];
        if (total == 0.0f) {
            *out = points[0];
            return 0;
        }
        if (dist < 0.0f) {
            dist = 0.0f;
        } else if (total < dist) {
            dist = total;
        }
    }
    if ((!closed || seg != 0) ? cumLen[seg] <= dist : dist >= 0.0f) {
        u32 last = count - 1;

        while (seg < last && !(dist < cumLen[seg + 1])) {
            seg++;
        }
    } else {
        while (seg != 0 && !(cumLen[seg] <= dist)) {
            seg--;
        }
    }
    if (seg != 0) {
        dist -= cumLen[seg];
    }
    func_80112DE8(seg, dist, out);
    return seg;
}
#else
INCLUDE_ASM("src/seg2/tu_D9920", func_80111838);
#endif

#ifdef NON_MATCHING
// The point at `t` (0..1) of segment `seg`: linear (type 1) or a cardinal spline (type 2).
void Unk_80113180::func_80111A50(u32 seg, f32 t, Vec3f* out) {  // differs: unverified draft
    Vec3f a;
    Vec3f b;

    if (seg >= count) {
        seg = count - 1;
    }
    switch (type) {
        case 1: {
            Vec3f* p0 = &points[seg];
            Vec3f* p1 = points;
            f32 s = 1.0f - t;

            if (!closed || seg != count - 1) {
                p1 = &points[seg + 1];
            }
            a.x = p0->x * s;
            a.y = p0->y * s;
            a.z = p0->z * s;
            s = 1.0f - s;
            b.x = p1->x * s;
            b.y = p1->y * s;
            b.z = p1->z * s;
            out->x = a.x + b.x;
            out->y = a.y + b.y;
            out->z = a.z + b.z;
            break;
        }
        case 2: {
            f32 t2;
            f32 t3;
            f32 s;
            f32 w0;
            f32 w1;
            f32 w2;
            f32 w3;
            u32 i;
            Vec3f* p;

            if (t < 0.0f) {
                t = 0.0f;
            } else if (t > 1.0f) {
                t = 1.0f;
            }
            t2 = t * t;
            s = (1.0f - tension) * 0.5f;
            t3 = t2 * t;
            w0 = s * (-t3 + t2 + t2 - t);
            w3 = s * (t3 - t2);
            w1 = (2.0f - s) * t3 + (s - 3.0f) * t2 + 1.0f;
            w2 = (s - 2.0f) * t3 + (3.0f - 2.0f * s) * t2 + s * t;
            if (seg == 0) {
                i = count - 1;
            } else {
                i = seg - 1;
            }
            p = &points[i];
            out->x = p->x * w0;
            out->y = p->y * w0;
            out->z = p->z * w0;
            p = &points[(i + 1) % count];
            a.x = p->x * w1;
            a.y = p->y * w1;
            a.z = p->z * w1;
            out->x += a.x;
            out->y += a.y;
            out->z += a.z;
            p = &points[(i + 2) % count];
            a.x = p->x * w2;
            a.y = p->y * w2;
            a.z = p->z * w2;
            out->x += a.x;
            out->y += a.y;
            out->z += a.z;
            p = &points[(i + 3) % count];
            a.x = p->x * w3;
            a.y = p->y * w3;
            a.z = p->z * w3;
            out->x += a.x;
            out->y += a.y;
            out->z += a.z;
            break;
        }
    }
}
#else
INCLUDE_ASM("src/seg2/tu_D9920", func_80111A50);
#endif

#ifdef NON_MATCHING
// Adds `n` points at the end, copies of the last one (the copies after the first read past the
// old array); a path without points gets `n` zero points.
void Unk_80113180::func_80111DE8(u32 n) {  // differs: unverified draft
    Vec3f* newPoints = new Vec3f[count + n];
    u32 old = count;
    u8* newFlags = new u8[count + n];
    s32 i;

    if (old != 0) {
        memcpy(newPoints, points, old * sizeof(Vec3f));
        memcpy(newFlags, flags, count);
        for (i = n - 1; i != -1; i--) {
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
        for (i = n - 1; i != -1; i--) {
            newPoints[i].x = 0.0f;
            newPoints[i].y = 0.0f;
            newPoints[i].z = 0.0f;
            newFlags[0] = 0;
        }
    }
    points = newPoints;
    flags = newFlags;
    func_80111688();
}
#else
INCLUDE_ASM("src/seg2/tu_D9920", func_80111DE8);
#endif

#ifdef NON_MATCHING
// Inserts a point after `index`, halfway between its neighbours.
void Unk_80113180::func_80111F74(u32 index) {  // differs: unverified draft
    Vec3f* newPoints = new Vec3f[count + 1];
    u8* newFlags = new u8[count + 1];
    Vec3f* at;
    Vec3f* after;

    memcpy(newPoints, points, (index + 1) * sizeof(Vec3f));
    memcpy(newFlags, flags, index + 1);
    at = &newPoints[index];
    after = at + 1;
    memcpy(after, &points[index], (count - index) * sizeof(Vec3f));
    memcpy(newFlags + index + 1, flags + index, count - index);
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
        at->x = at[-1].x + after->x;
        at->y = at[-1].y + after->y;
        at->z = at[-1].z + after->z;
        at->x *= 0.5f;
        at->y *= 0.5f;
        at->z *= 0.5f;
    }
    func_80111688();
}
#else
INCLUDE_ASM("src/seg2/tu_D9920", func_80111F74);
#endif

#ifdef NON_MATCHING
// Removes `n` points from `index` on.
void Unk_80113180::func_80112110(u32 index, u32 n) {  // differs: unverified draft
    Vec3f* newPoints = NULL;
    u8* newFlags = NULL;

    if (n < count) {
        newPoints = new Vec3f[count - n];
        newFlags = new u8[count - n];
        memcpy(newPoints, points, index * sizeof(Vec3f));
        memcpy(newFlags, flags, index);
        memcpy(&newPoints[index], &points[index + n], (count - index - n) * sizeof(Vec3f));
        memcpy(newFlags + index, flags + index + n, count - index - n);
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
    func_80111688();
}
#else
INCLUDE_ASM("src/seg2/tu_D9920", func_80112110);
#endif

#ifdef NON_MATCHING
// Where `pos` lies along the path near point *hint: the direction there (`dir`, the point
// directions blended), the point on the path (`point`) and the blended flag value; *hint
// becomes the nearer point.
void Unk_80113180::func_80112260(u8* hint, Vec3f pos, Vec3f* dir, Vec3f* point, f32* flag) {  // differs: unverified draft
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
    u8 i0;
    u8 i1;
    u8 prev;
    u8 next;
    f32 e0;
    f32 e1;
    f32 w;
    f32 v;

    nearest = func_8011293C(*hint, &pos);
    prev = nearest - 1;
    if (nearest == 0) {
        prev = count - 1;
    }
    next = nearest + 1;
    if (nearest >= count - 1) {
        next = 0;
    }
    here = points[nearest];
    func_80112654(nearest, &tangent);
    toPos.x = pos.x - here.x;
    toPos.y = pos.y - here.y;
    toPos.z = pos.z - here.z;
    if (tangent.x * toPos.x + tangent.y * toPos.y + tangent.z * toPos.z > 0.0f) {
        i1 = next;
        i0 = nearest;
    } else {
        i0 = prev;
        i1 = nearest;
    }
    func_80112654(i0, &tangent0);
    func_80112654(i1, &tangent1);
    p0 = points[i0];
    p1 = points[i1];
    d0.x = pos.x - p0.x;
    d0.y = pos.y - p0.y;
    d0.z = pos.z - p0.z;
    d1.x = pos.x - p1.x;
    d1.y = pos.y - p1.y;
    d1.z = pos.z - p1.z;
    e0 = tangent0.x * d0.x + tangent0.y * d0.y + tangent0.z * d0.z;
    if (e0 < 0.0f) {
        e0 = -e0;
    }
    e1 = tangent1.x * d1.x + tangent1.y * d1.y + tangent1.z * d1.z;
    if (e1 < 0.0f) {
        e1 = -e1;
    }
    w = e0 / (e0 + e1);
    if (!(w > 0.5f)) {
        *hint = i0;
    } else {
        *hint = i1;
    }
    v = 1.0f - w;
    flag0 = flags[i0];
    *flag = flags[i1] * w + flag0 * v;
    a.x = tangent1.x * w;
    a.y = tangent1.y * w;
    a.z = tangent1.z * w;
    b.x = tangent0.x * v;
    b.y = tangent0.y * v;
    b.z = tangent0.z * v;
    dir->x = a.x + b.x;
    dir->y = a.y + b.y;
    dir->z = a.z + b.z;
    a.x = p1.x * w;
    a.y = p1.y * w;
    a.z = p1.z * w;
    b.x = p0.x * v;
    b.y = p0.y * v;
    b.z = p0.z * v;
    point->x = a.x + b.x;
    point->y = a.y + b.y;
    point->z = a.z + b.z;
}
#else
INCLUDE_ASM("src/seg2/tu_D9920", func_80112260);
#endif

#ifdef NON_MATCHING
// The direction of the segment from point `index` (func_80112AE4), inlined into func_80112654.
static inline void segDir(Unk_80113180* path, u8 index, Vec3f* out) {
    u8 next = index + 1;
    Vec3f* b;
    Vec3f* a;

    if (next >= path->count) {
        next = 0;
    }
    b = &path->points[next];
    a = &path->points[index];
    out->x = b->x - a->x;
    out->y = b->y - a->y;
    out->z = b->z - a->z;
    vec3_normalize(out, out);
}

// The direction of the path at point `index`: the mean of its two segments' directions.
void Unk_80113180::func_80112654(u8 index, Vec3f* out) {  // differs: unverified draft
    Vec3f d0;
    Vec3f d1;
    Vec3f a;
    Vec3f b;

    segDir(this, index, &d1);
    segDir(this, index == 0 ? count - 1 : index - 1, &d0);
    a.x = d1.x * 0.5f;
    a.y = d1.y * 0.5f;
    a.z = d1.z * 0.5f;
    b.x = d0.x * 0.5f;
    b.y = d0.y * 0.5f;
    b.z = d0.z * 0.5f;
    out->x = a.x + b.x;
    out->y = a.y + b.y;
    out->z = a.z + b.z;
}
#else
INCLUDE_ASM("src/seg2/tu_D9920", func_80112654);
#endif

// func_80112BE0, inlined into func_80112818.
static inline void getPoint(Unk_80113180* path, u32 index, Vec3f* out) {
    if (path->count == 0) {
        if (index == 0) {
            out->x = 0.0f;
            out->y = 0.0f;
            out->z = 0.0f;
            return;
        }
    } else if (index == 0) {
        *out = path->points[0];
        return;
    }
    *out = path->points[path->count < index ? path->count : index];
}

#ifdef NON_MATCHING
// The index of the point nearest `pos`.
u8 Unk_80113180::func_80112818(Vec3f* pos) {  // differs: unverified draft
    Vec3f p = *pos;
    f32 best = 1e7f;
    u8 nearest = 0;
    u8 i;

    for (i = 0; i < count; i++) {
        Vec3f q;
        f32 dx;
        f32 dy;
        f32 dz;
        f32 d;

        getPoint(this, i, &q);
        dx = q.x - p.x;
        dy = q.y - p.y;
        dz = q.z - p.z;
        d = dx * dx + dy * dy + dz * dz;
        if (d < best) {
            best = d;
            nearest = i;
        }
    }
    return nearest;
}
#else
INCLUDE_ASM("src/seg2/tu_D9920", func_80112818);
#endif

#ifdef NON_MATCHING
// From point `index`, the nearest point to `pos` along the path (moving toward the nearer
// neighbour until neither is nearer).
u8 Unk_80113180::func_8011293C(u8 index, Vec3f* pos) {  // differs: unverified draft
    Vec3f a;
    Vec3f b;
    Vec3f c;
    u8 prev = (index == 0 ? count : index) - 1;
    u8 next = index + 1;
    f32 da;
    f32 db;
    f32 dc;

    if (index >= count - 1) {
        next = 0;
    }
    a = points[prev];
    b = points[index];
    c = points[next];
    da = (pos->x - a.x) * (pos->x - a.x) + (pos->y - a.y) * (pos->y - a.y) + (pos->z - a.z) * (pos->z - a.z);
    db = (pos->x - b.x) * (pos->x - b.x) + (pos->y - b.y) * (pos->y - b.y) + (pos->z - b.z) * (pos->z - b.z);
    dc = (pos->x - c.x) * (pos->x - c.x) + (pos->y - c.y) * (pos->y - c.y) + (pos->z - c.z) * (pos->z - c.z);
    if (db <= da) {
        if (db <= dc) {
            return index;
        }
    } else if (da < dc) {
        next = prev;
    }
    return func_8011293C(next, pos);
}
#else
INCLUDE_ASM("src/seg2/tu_D9920", func_8011293C);
#endif

#ifdef NON_MATCHING
// The direction of the segment from point `index`.
void Unk_80113180::func_80112AE4(u8 index, Vec3f* out) {  // differs: unverified draft
    u8 next = index + 1;
    Vec3f* b;
    Vec3f* a;

    if (next >= count) {
        next = 0;
    }
    b = &points[next];
    a = &points[index];
    out->x = b->x - a->x;
    out->y = b->y - a->y;
    out->z = b->z - a->z;
    vec3_normalize(out, out);
}
#else
INCLUDE_ASM("src/seg2/tu_D9920", func_80112AE4);
#endif

void Unk_80113180::func_80112B78(u32 index, u8 flag) {
    flags[index] = flag;
}

u8 Unk_80113180::func_80112B88(u32 index) {
    return flags[index];
}

void Unk_80113180::func_80112B9C(u32 index, Vec3f* v) {
    points[index] = *v;
    func_80111688();
}

#ifdef NON_MATCHING
void Unk_80113180::func_80112BE0(u32 index, Vec3f* out) {  // differs: unverified draft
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
    *out = points[count < index ? count : index];
}
#else
INCLUDE_ASM("src/seg2/tu_D9920", func_80112BE0);
#endif

#ifdef NON_MATCHING
void Unk_80113180::func_80112C74(u32 index, f32* out) {  // differs: unverified draft
    if (count == 0) {
        *out = 0.0f;
        return;
    }
    if (index < count) {
        *out = cumLen[index];
    }
}
#else
INCLUDE_ASM("src/seg2/tu_D9920", func_80112C74);
#endif

void Unk_80113180::func_80112CA4(u32 n) {
    if (n != 0) {
        func_80111DE8(n);
    }
}

f32 Unk_80113180::func_80112CC4() {
    return tension;
}

void Unk_80113180::func_80112CD0(f32 tension) {
    this->tension = tension;
    func_80111688();
}

// Makes the points relative to `origin` (or absolute again).
void Unk_80113180::func_80112CEC(Vec3f* origin, s32 relative) {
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

f32 Unk_80113180::func_80112DA0() {
    if (count != 0) {
        if (closed) {
            return cumLen[0];
        }
        return cumLen[count - 1];
    }
    return 0.0f;
}

// The point `dist` into segment `seg`.
void Unk_80113180::func_80112DE8(u32 seg, f32 dist, Vec3f* out) {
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
    func_80111A50(seg, dist / len, out);
}

void Unk_80113180::func_80112E90(Unk_80113180* other) {
    type = other->type;
    unk4 = other->unk4;
    count = other->count;
    unk10 = other->unk10;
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
    func_80111688();
}

void Unk_80113180::func_80112F78(Unk_80113180* other) {
    type = other->type;
    unk4 = other->unk4;
    count = other->count;
    unk10 = other->unk10;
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
    func_80111688();
}

void Unk_80113180::func_80113060() {
}

// Moves a relative path's points by `offset`.
void Unk_80113180::func_80113068(Vec3f* offset) {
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

Unk_80113180::~Unk_80113180() {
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

Unk_80113180::Unk_80113180() {
    type = 0;
    count = 0;
    unk10 = 0;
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

// The destructor's atlas name.
asm(".globl func_801130E8\n.set func_801130E8, _._12Unk_80113180\n");
