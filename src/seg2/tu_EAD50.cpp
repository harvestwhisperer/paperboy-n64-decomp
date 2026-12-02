#include "common.h"
#include "types/unk_800BD268.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_7FE0.h"
#include "src/seg2/tu_EAD50.h"
#include "ultra_gu.h"

s32 D_801295C0 = -1;

inline s32 Unk_800BD268::func_80123334() {
    return children != NULL;
}

inline u32 Unk_800BD268::func_80123328() {
    return capacity;
}

inline s32 Unk_800BD268::func_8012331C() {
    return count;
}

inline GolWorldEntity* Unk_800BD268::func_80123304(u32 index) {
    return children[index];
}

inline Unk_800BD268::Unk_800BD268() {
    children = NULL;
    capacity = 0;
    invCount = 0.0f;
    count = 0;
    halfExtent = -1.0f;
}

inline Unk_800BD268::~Unk_800BD268() {
    func_8012318C();
}

inline void Unk_800BD268::func_801231D0(u32 n) {
    if (children != NULL) {
        func_8012318C();
    }
    func_8004B3BC(D_801295C0);
    children = new GolWorldEntity*[n];
    func_8004B390();
    if (children == NULL) {
        __assert("", 0, 0, 0);
    }
    capacity = n;
    count = 0;
    invCount = 0.0f;
    halfExtent = -1.0f;
}

inline void Unk_800BD268::func_8012318C() {
    if (children != NULL) {
        delete[] children;
        children = NULL;
    }
    capacity = 0;
    count = 0;
    invCount = 0.0f;
}

inline void Unk_800BD268::func_80123154(GolWorldEntity* child) {
    s32 n = count;
    children[n] = child;
    n++;
    count = n;
    invCount = 1.0f / n;
}

inline void Unk_800BD268::vfunc8(GolRenderDevice* dev) {
    u32 i;

    for (i = 0; i < count; i++) {
        children[i]->vfunc8(dev);
    }
}

inline void Unk_800BD268::vfunc12(Vec3f* a, Vec3f* out) {
    children[0]->vfunc12(a, out);
}

inline void Unk_800BD268::vfunc13(Vec3f* a, Vec3f* out) {
    children[0]->vfunc13(a, out);
}

inline void Unk_800BD268::vfunc14(Vec3f* src, Vec3f* dst) {
    children[0]->vfunc14(src, dst);
}

inline void Unk_800BD268::vfunc15(Vec3f* src, Vec3f* dst) {
    children[0]->vfunc15(src, dst);
}

inline void Unk_800BD268::vfunc3(Vec3f* v) {
    u32 i;

    for (i = 0; i < count; i++) {
        children[i]->vfunc3(v);
    }
    halfExtent = -1.0f;
}

static inline void vec3_scale(Vec3f* v, f32 t, Vec3f* out) {
    out->x = v->x * t;
    out->y = v->y * t;
    out->z = v->z * t;
}

static inline void vec3_add(Vec3f* a, Vec3f* b, Vec3f* out) {
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline f32 vec3_distance(Vec3f* a, Vec3f* b) {
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;
    f32 dz = a->z - b->z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

void Unk_800BD268::vfunc1() {
    Vec3f sum;
    Vec3f d;
    Vec3f origin;
    f32 radius;
    u32 i;

    sum.x = sum.y = sum.z = 0.0f;
    children[0]->func_80122414(&origin);
    for (i = 0; i < count; i++) {
        children[i]->func_80122414(&d);
        d.x -= origin.x;
        d.y -= origin.y;
        d.z -= origin.z;
        vec3_add(&sum, &d, &sum);
    }
    vec3_scale(&sum, invCount, &sum);
    radius = 0.0f;
    for (i = 0; i < count; i++) {
        f32 dist;
        f32 r;
        children[i]->func_80122414(&d);
        d.x -= origin.x;
        d.y -= origin.y;
        d.z -= origin.z;
        dist = vec3_distance(&d, &sum);
        r = children[i]->func_801223AC() + dist;
        if (radius < r) {
            radius = r;
        }
    }
    vec3_add(&sum, &origin, &sum);
    func_80122354(&sum);
    func_80122330(radius);
}

void Unk_800BD268::vfunc4(s32 steps) {
    u32 i;
    Vec3f pos;
    Vec3f d;

    for (i = 0; i < count; i++) {
        children[i]->vfunc4(steps);
        children[i]->vfunc2(&pos);
        vec3_scale(&vel, steps, &d);
        vec3_add(&pos, &d, &pos);
        children[i]->vfunc3(&pos);
    }
    halfExtent = -1.0f;
}

void func_80122CE8(s32 heapId) {
    D_801295C0 = heapId;
}

void Unk_800BD268::vfunc11() {
    u32 i;

    for (i = 0; i < count; i++) {
        children[i]->vfunc11();
    }
}

void Unk_800BD268::vfunc10(void* arg) {
    u32 i;

    for (i = 0; i < count; i++) {
        children[i]->vfunc10(arg);
    }
}

void Unk_800BD268::vfunc18(Mat3f* out) {
    children[0]->vfunc18(out);
}

void Unk_800BD268::vfunc19(Mat3f* mat) {
    u32 i;

    for (i = 0; i < count; i++) {
        children[i]->vfunc19(mat);
    }
}

void Unk_800BD268::vfunc17(Vec3f* scale, Vec3f* translation) {
    children[0]->vfunc17(scale, translation);
}

void Unk_800BD268::vfunc16(Vec3f* dir, Vec3f* up) {
    u32 i;

    for (i = 0; i < count; i++) {
        children[i]->vfunc16(dir, up);
    }
}

void Unk_800BD268::vfunc2(Vec3f* out) {
    children[0]->vfunc2(out);
}
