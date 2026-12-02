#include "common.h"
#include "types/unk_8012480C.h"
#include "types/render/gol_render_device.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_7FE0.h"
#include "src/main/tu_E2C0.h"
#include "src/seg2/tu_EB720.h"
#include "ultra_gu.h"

#define NEXT(p) (*(Particle**)&(p)->unk40)
#define MATERIAL(p) (*(GolMaterial**)&(p)->unk3C)

static inline void vec3_sub(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void vec3_scale(Vec3f* v, f32 t, Vec3f* out) {
    out->x = v->x * t;
    out->y = v->y * t;
    out->z = v->z * t;
}

static inline f32 vec3_distSq(Vec3f* a, Vec3f* b) {
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;
    f32 dz = a->z - b->z;
    return dx * dx + dy * dy + dz * dz;
}

#ifdef NON_MATCHING
void Unk_8012480C::func_80123340(Unk_80123340* f, s32 arg2, s32 arg3, u32 count) {  // differs: register allocation (factory/count swap s0/s1) and scheduling of the vfunc9 arguments
    if (flags & 1) {
        func_80124660();
    }
    factory = f;
    maxVerts = count * 2;
    unk98 = arg3;
    particleCount = count;
    model = f->vfunc6();
    model->vfunc9((GolRenderDevice*)arg2, 1, maxVerts * 4, maxVerts, (maxVerts / 10 + unk98) * 2 + unk98 + 1, unk98);
    entity.GolModelEntity::vfunc21(model, 9.999999934e+36f);
    model->unk40 = 0.03125f;
    entity.halfExtent = -1.0f;
    entity.scale = 1.0f;
    func_8004B3BC(D_801295D0);
    particles = new Particle[particleCount];
    func_8004B390();
    if (particles == NULL) {
        __assert("", 0, 0, 0);
    }
    flags = 1;
    func_80124260();
}
#else
INCLUDE_RODATA("src/seg2/tu_EB720", D_800BD320);

INCLUDE_ASM("src/seg2/tu_EB720", func_80123340);
#endif

#ifdef NON_MATCHING
void Unk_8012480C::func_801234F4(s32 dt) {  // differs: register allocation (this s1/s2; the next pointer kept in a0 and s2)
    s32 off = FALSE;
    Particle* prev;
    Particle* p;

    if (!(flags & 1)) {
        off = TRUE;
    } else if (!(flags & 2)) {
        off = TRUE;
    }
    if (off) {
        return;
    }
    flags &= ~8;
    if (active == NULL) {
        if (flags & 0x10) {
            if (flags & 2) {
                func_80124260();
                unkC4 = 0;
                material = NULL;
                width = 0.0f;
                height = 0.0f;
                widthGrowth = 0.0f;
                heightGrowth = 0.0f;
                flags &= ~0x1E;
            }
        }
        return;
    }
    prev = NULL;
    p = active;
    while (p != NULL) {
        Particle* next = NEXT(p);
        p->unk34 += dt;
        if ((u32)p->unk38 < (u32)p->unk34) {
            if (prev != NULL) {
                NEXT(prev) = next;
            } else {
                active = next;
            }
            MATERIAL(p) = NULL;
            NEXT(p) = freeList;
            freeList = p;
        } else {
            if (MATERIAL(p) == NULL) {
                MATERIAL(p) = material;
            }
            p->func_80125610(dt * 0.001f, &accel);
            prev = p;
        }
        p = next;
    }
}
#else
INCLUDE_ASM("src/seg2/tu_EB720", func_801234F4);
#endif

#ifdef NON_MATCHING
void Unk_8012480C::func_80123654(s32 dt, f32 maxSpeed, f32 strength, Vec3f* target) {  // differs: register allocation and scheduling in the particle loop
    s32 off = FALSE;
    Vec3f d;
    Vec3f v;
    Vec3f pos;
    Vec3f toTarget;
    Vec3f origin;
    Particle* p;

    if (!(flags & 1)) {
        off = TRUE;
    } else if (!(flags & 2)) {
        off = TRUE;
    }
    if (off) {
        return;
    }
    entity.GolOrientedEntity::vfunc2(&origin);
    toTarget.x = target->x - origin.x;
    toTarget.y = target->y - origin.y;
    toTarget.z = target->z - origin.z;
    p = active;
    while (p != NULL) {
        Particle* next = NEXT(p);
        p->vfunc2(&pos);
        vec3_sub(&d, &toTarget, &pos);
        vec3_normalize(&d, &d);
        vec3_scale(&d, strength, &d);
        p->func_80125610(dt * 0.001f, &d);
        v = p->vel;
        if (maxSpeed < sqrtf(v.x * v.x + v.y * v.y + v.z * v.z)) {
            vec3_normalize(&v, &v);
            v.x *= maxSpeed;
            v.y *= maxSpeed;
            v.z *= maxSpeed;
            p->vel.x = v.x;
            p->vel.y = v.y;
            p->vel.z = v.z;
        }
        p = next;
    }
}
#else
INCLUDE_ASM("src/seg2/tu_EB720", func_80123654);
#endif

#ifdef NON_MATCHING
Particle* Unk_8012480C::func_80123864() {  // differs: register allocation in the free-list branch
    Particle* q;
    Particle* n;
    Particle* p = freeList;

    if (p != NULL) {
        freeList = NEXT(p);
        NEXT(p) = NULL;
        if (active == NULL) {
            active = p;
        } else {
            q = active;
            while ((n = NEXT(q)) != NULL) {
                q = n;
            }
            NEXT(q) = p;
        }
        return p;
    } else {
        Particle* best = active;
        u32 oldest = best->unk34;
        Particle* q = NEXT(best);
        while (1) {
            u32 age;
            if (q == NULL) {
                break;
            }
            age = q->unk34;
            if (oldest < age) {
                best = q;
                oldest = age;
            }
            q = NEXT(q);
        }
        return best;
    }
}
#else
INCLUDE_ASM("src/seg2/tu_EB720", func_80123864);
#endif

#ifdef NON_MATCHING
void Unk_8012480C::func_801238E8(GolRenderDevice* dev) {  // differs: register allocation (this s3/s4); the draw-index setup copies the base three times
    s32 off = FALSE;
    GolCameraBase* camera;
    Vec3f camPos;
    Vec3f origin;
    GdbModelIndexArray* indexArray;
    Particle* p;
    GolMaterial* cur;

    if (!(flags & 1)) {
        off = TRUE;
    } else if (!(flags & 2)) {
        off = TRUE;
    } else if (active == NULL) {
        off = TRUE;
    }
    if (off) {
        return;
    }
    if (flags & 8) {
        func_801234F4(0);
    }
    flags |= 8;
    camera = dev->unk8;
    entity.GolOrientedEntity::vfunc2(&origin);
    camera->node->vfunc17(&camPos.x);
    if (entity.animRadius[0] < vec3_distSq(&camPos, &origin)) {
        return;
    }
    camera->node->vfunc13(&right.x);
    camera->node->vfunc14(&up.x);
    vec3_scale(&right, width, &quadRight);
    vec3_scale(&up, height, &quadUp);
    {
        s32 base = unk138;
        materialIndex = 0;
        cmdIndex = 0;
        unk134 = base;
        vertIndex = base;
        batchVert = base;
        if (base == 0) {
            unk138 = maxVerts * 2;
        } else {
            unk138 = 0;
        }
    }
    triIndex = 0;
    batchIndex = 0;
    batchVerts = 0;
    batchTris = 0;
    model->vfunc11(&verts);
    model->vfunc13(&indexArray);
    cur = NULL;
    indices = indexArray->unk8;
    p = active;
    while (p != NULL) {
        GolMaterial* m = MATERIAL(p);
        Particle* next = NEXT(p);
        if (m != NULL) {
            if (m != cur) {
                func_801241A4(m);
                cur = m;
            }
            func_80123C08(p);
        }
        p = next;
    }
    if (batchTris != 0) {
        func_8012409C();
    }
    model->func_80023C0C(cmdIndex);
    model->vfunc14(0);
    model->vfunc12(0, 0);
    dev->vfunc35(&entity);
}
#else
INCLUDE_ASM("src/seg2/tu_EB720", func_801238E8);
#endif

#ifdef NON_MATCHING
void Unk_8012480C::func_80123C08(Particle* p) {  // differs: scheduling of the triangle-index increments
    Vec3f pos;
    f32 uv[2];

    if ((u32)(batchTris + 1) >= 10) {
        if ((u32)(triIndex + 1) >= maxVerts) {
            return;
        }
        func_8012409C();
    }
    if (flags & 4) {
        f32 t = (f32)p->unk34 / (f32)p->unk38;
        f32 w = width + t * widthGrowth;
        f32 h = height + t * heightGrowth;
        if (w <= 0.0f || h <= 0.0f) {
            return;
        }
        vec3_scale(&right, w, &quadRight);
        vec3_scale(&up, h, &quadUp);
    }
    p->func_80122414(&pos);
    pos.x -= quadUp.x * 0.5f + quadRight.x * 0.5f;
    pos.y -= quadUp.y * 0.5f + quadRight.y * 0.5f;
    pos.z -= quadUp.z * 0.5f + quadRight.z * 0.5f;
    uv[0] = 0.01f;
    uv[1] = 0.01f;
    verts->vfunc10(vertIndex, &pos);
    verts->vfunc13(vertIndex, (u8*)&color);
    verts->vfunc11(vertIndex++, (Vec3f*)uv);
    pos.x += quadRight.x;
    pos.y += quadRight.y;
    pos.z += quadRight.z;
    uv[0] = 0.98f;
    verts->vfunc10(vertIndex, &pos);
    verts->vfunc13(vertIndex, (u8*)&color);
    verts->vfunc11(vertIndex++, (Vec3f*)uv);
    pos.x += quadUp.x;
    pos.y += quadUp.y;
    pos.z += quadUp.z;
    uv[1] = 0.98f;
    verts->vfunc10(vertIndex, &pos);
    verts->vfunc13(vertIndex, (u8*)&color);
    verts->vfunc11(vertIndex++, (Vec3f*)uv);
    pos.x -= quadRight.x;
    pos.y -= quadRight.y;
    pos.z -= quadRight.z;
    uv[0] = 0.01f;
    verts->vfunc10(vertIndex, &pos);
    verts->vfunc13(vertIndex, (u8*)&color);
    verts->vfunc11(vertIndex++, (Vec3f*)uv);
    {
        GdbModelIndexArray::Indices* tri = &indices[triIndex];
        triIndex++;
        tri->unk3 = batchVerts;
        tri->unk2 = batchVerts + 1;
        tri->unk1 = batchVerts + 2;
    }
    {
        GdbModelIndexArray::Indices* tri = &indices[triIndex];
        triIndex++;
        tri->unk3 = batchVerts;
        tri->unk2 = batchVerts + 2;
        tri->unk1 = batchVerts + 3;
    }
    batchVerts += 4;
    batchTris += 2;
}
#else
INCLUDE_ASM("src/seg2/tu_EB720", func_80123C08);
#endif

void Unk_8012480C::func_8012409C() {
    model->func_80023D00(cmdIndex++, 0, batchVert, batchVerts);
    model->func_80023CAC(cmdIndex++, batchIndex, batchTris);
    batchVerts = 0;
    batchTris = 0;
    batchVert = vertIndex;
    batchIndex = triIndex;
}

void func_80124198(s32 heapId) {
    D_801295D0 = heapId;
}

void Unk_8012480C::func_801241A4(GolMaterial* m) {
    if (batchTris != 0) {
        func_8012409C();
    }
    model->materialTable.func_80021528(materialIndex, m);
    color = m->color1;
    model->func_80023C2C(cmdIndex++, materialIndex++);
}

void Unk_8012480C::func_80124260() {
    u32 i;

    i = 0;
    freeList = particles;
    active = NULL;
    while (1) {
        if (i >= particleCount - 1) {
            break;
        }
        NEXT(&particles[i]) = &particles[i] + 1;
        MATERIAL(&particles[i]) = NULL;
        i++;
    }
    NEXT(&particles[particleCount - 1]) = NULL;
    MATERIAL(&particles[particleCount - 1]) = NULL;
}

void Unk_8012480C::func_801242E8() {
    if (flags & 2) {
        func_80124260();
        unkC4 = 0;
        material = NULL;
        width = 0.0f;
        height = 0.0f;
        widthGrowth = 0.0f;
        heightGrowth = 0.0f;
        flags &= ~0x1E;
    }
}

void Unk_8012480C::func_80124348() {
    if (active == NULL) {
        func_801242E8();
    } else {
        flags |= 0x10;
    }
}

Particle* Unk_8012480C::func_80124384(Vec3f* pos, Vec3f* vel, u32 lifetime) {
    Particle* p = func_80123864();
    Vec3f rel;
    Vec3f origin;
    Vec3f v;

    if (spawnCount == 0) {
        entity.GolOrientedEntity::vfunc3(pos);
        rel.x = 0.0f;
        rel.y = 0.0f;
        rel.z = 0.0f;
    } else {
        entity.GolOrientedEntity::vfunc2(&origin);
        rel.x = (pos->x - origin.x) * 32.0f;
        rel.y = (pos->y - origin.y) * 32.0f;
        rel.z = (pos->z - origin.z) * 32.0f;
    }
    p->func_80122354(&rel);
    v.x = vel->x * 32.0f;
    v.y = vel->y * 32.0f;
    v.z = vel->z * 32.0f;
    p->vel.x = v.x;
    p->vel.y = v.y;
    p->vel.z = v.z;
    p->unk34 = 0;
    p->unk38 = lifetime;
    p->unk3C = 0;
    spawnCount++;
    return p;
}

void Unk_8012480C::func_801244B4(f32 w, f32 h, f32 wGrowth, f32 hGrowth, f32 radius, Vec3f* a) {
    width = w * 32.0f;
    height = h * 32.0f;
    widthGrowth = wGrowth * 32.0f;
    if (widthGrowth != 0.0f || heightGrowth != 0.0f) {
        flags |= 4;
    } else {
        flags &= ~4;
    }
    heightGrowth = hGrowth * 32.0f;
    if (widthGrowth != 0.0f || heightGrowth != 0.0f) {
        flags |= 4;
    } else {
        flags &= ~4;
    }
    accel.x = a->x * 32.0f;
    accel.y = a->y * 32.0f;
    accel.z = a->z * 32.0f;
    spawnCount = 0;
    entity.animRadius[0] = radius * radius;
    materialIndex = 0;
    cmdIndex = 0;
    flags |= 0xA;
}

void Unk_8012480C::func_801245C4(GolMaterial* m, f32 w, f32 h, f32 wGrowth, f32 hGrowth, f32 radius, Vec3f* a) {
    material = m;
    unkC4 = 0;
    unkBC = 0;
    unkC0 = 0;
    func_801244B4(w, h, wGrowth, hGrowth, radius, a);
}

void Unk_8012480C::func_80124614(s32 c4, s32 c0, s32 bc, f32 w, f32 h, f32 wGrowth, f32 hGrowth, f32 radius, Vec3f* a) {
    unkC4 = c4;
    unkBC = bc;
    unkC0 = c0;
    func_801244B4(w, h, wGrowth, hGrowth, radius, a);
}

void Unk_8012480C::func_80124660() {
    if (particles != NULL) {
        delete[] particles;
        particles = NULL;
    }
    entity.GolModelEntity::vfunc22();
    if (factory != NULL) {
        if (model != NULL) {
            factory->vfunc19(model);
            model = NULL;
        }
        factory = NULL;
    }
    factory = NULL;
    model = NULL;
    verts = NULL;
    indices = NULL;
    maxVerts = 0;
    unk98 = 0;
    particleCount = 0;
    particles = NULL;
    flags = 0;
    accel.x = 0.0f;
    accel.y = 0.0f;
    accel.z = 0.0f;
    unkBC = 0;
    unkC0 = 0;
    unkC4 = 0;
    material = NULL;
    width = 0.0f;
    height = 0.0f;
    widthGrowth = 0.0f;
    heightGrowth = 0.0f;
    materialIndex = 0;
    cmdIndex = 0;
    vertIndex = 0;
    triIndex = 0;
    batchVert = 0;
    batchIndex = 0;
    batchVerts = 0;
    batchTris = 0;
    unk134 = 0;
    unk138 = 0;
}

void Unk_8012480C::func_8012474C() {
    factory = NULL;
    model = NULL;
    verts = NULL;
    indices = NULL;
    maxVerts = 0;
    unk98 = 0;
    particleCount = 0;
    particles = NULL;
    flags = 0;
    accel.x = 0.0f;
    accel.y = 0.0f;
    accel.z = 0.0f;
    unkBC = 0;
    unkC0 = 0;
    unkC4 = 0;
    material = NULL;
    width = 0.0f;
    height = 0.0f;
    widthGrowth = 0.0f;
    heightGrowth = 0.0f;
    materialIndex = 0;
    cmdIndex = 0;
    vertIndex = 0;
    triIndex = 0;
    batchVert = 0;
    batchIndex = 0;
    batchVerts = 0;
    batchTris = 0;
    unk134 = 0;
    unk138 = 0;
}

Unk_8012480C::~Unk_8012480C() {
    func_80124660();
}

Unk_8012480C::Unk_8012480C() {
    func_8012474C();
}
