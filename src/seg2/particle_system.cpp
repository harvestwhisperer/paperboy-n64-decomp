#include "common.h"
#include "types/particle_system.h"
#include "types/render/gol_render_device.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"
#include "src/main/math.h"
#include "src/seg2/particle_system.h"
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
void ParticleSystem::init(Unk_80123340* f, s32 arg2, s32 arg3, u32 count) {  // differs: register allocation (factory/count swap s0/s1) and scheduling of the vfunc9 arguments
    if (flags & 1) {
        release();
    }
    factory = f;
    maxVerts = count * 2;
    unk98 = arg3;
    particleCount = count;
    model = f->vfunc6();
    model->create((GolRenderDevice*)arg2, 1, maxVerts * 4, maxVerts, (maxVerts / 10 + unk98) * 2 + unk98 + 1, unk98);
    entity.GolModelEntity::setModel(model, 9.999999934e+36f);
    model->unk40 = 0.03125f;
    entity.halfExtent = -1.0f;
    entity.scale = 1.0f;
    Heap_PushId(gParticleSystemHeapId);
    particles = new Particle[particleCount];
    Heap_PopId();
    if (particles == NULL) {
        __assert("", 0, 0, 0);
    }
    flags = 1;
    freeAll();
}
#else
INCLUDE_RODATA("src/seg2/particle_system", D_800BD320);

INCLUDE_ASM("src/seg2/particle_system", init__14ParticleSystemP12Unk_80123340llUl);
#endif

#ifdef NON_MATCHING
void ParticleSystem::update(s32 dt) {  // differs: register allocation (this s1/s2; the next pointer kept in a0 and s2)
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
                freeAll();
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
            p->step(dt * 0.001f, &accel);
            prev = p;
        }
        p = next;
    }
}
#else
INCLUDE_ASM("src/seg2/particle_system", update__14ParticleSysteml);
#endif

#ifdef NON_MATCHING
void ParticleSystem::steerTowards(s32 dt, f32 maxSpeed, f32 strength, Vec3f* target) {  // differs: register allocation and scheduling in the particle loop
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
    entity.GolOrientedEntity::getPosition(&origin);
    toTarget.x = target->x - origin.x;
    toTarget.y = target->y - origin.y;
    toTarget.z = target->z - origin.z;
    p = active;
    while (p != NULL) {
        Particle* next = NEXT(p);
        p->getPosition(&pos);
        vec3_sub(&d, &toTarget, &pos);
        vec3_normalize(&d, &d);
        vec3_scale(&d, strength, &d);
        p->step(dt * 0.001f, &d);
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
INCLUDE_ASM("src/seg2/particle_system", steerTowards__14ParticleSystemlffP5Vec3f);
#endif

#ifdef NON_MATCHING
Particle* ParticleSystem::takeParticle() {  // differs: register allocation in the free-list branch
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
INCLUDE_ASM("src/seg2/particle_system", takeParticle__14ParticleSystem);
#endif

#ifdef NON_MATCHING
void ParticleSystem::draw(GolRenderDevice* dev) {  // differs: register allocation (this s3/s4); the draw-index setup copies the base three times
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
        update(0);
    }
    flags |= 8;
    camera = dev->unk8;
    entity.GolOrientedEntity::getPosition(&origin);
    camera->node->getPosition(&camPos.x);
    if (entity.animRadius[0] < vec3_distSq(&camPos, &origin)) {
        return;
    }
    camera->node->getRight(&right.x);
    camera->node->getUp(&up.x);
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
    model->getVertexArray(&verts);
    model->getIndexArray(&indexArray);
    cur = NULL;
    indices = indexArray->unk8;
    p = active;
    while (p != NULL) {
        GolMaterial* m = MATERIAL(p);
        Particle* next = NEXT(p);
        if (m != NULL) {
            if (m != cur) {
                emitMaterial(m);
                cur = m;
            }
            buildQuad(p);
        }
        p = next;
    }
    if (batchTris != 0) {
        flushBatch();
    }
    model->writeEndCmd(cmdIndex);
    model->markDirty(0);
    model->markDirtyAndBound(0, 0);
    dev->drawModel(&entity);
}
#else
INCLUDE_ASM("src/seg2/particle_system", draw__14ParticleSystemP15GolRenderDevice);
#endif

#ifdef NON_MATCHING
void ParticleSystem::buildQuad(Particle* p) {  // differs: scheduling of the triangle-index increments
    Vec3f pos;
    f32 uv[2];

    if ((u32)(batchTris + 1) >= 10) {
        if ((u32)(triIndex + 1) >= maxVerts) {
            return;
        }
        flushBatch();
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
    p->getCenter(&pos);
    pos.x -= quadUp.x * 0.5f + quadRight.x * 0.5f;
    pos.y -= quadUp.y * 0.5f + quadRight.y * 0.5f;
    pos.z -= quadUp.z * 0.5f + quadRight.z * 0.5f;
    uv[0] = 0.01f;
    uv[1] = 0.01f;
    verts->setPosition(vertIndex, &pos);
    verts->setColor(vertIndex, (u8*)&color);
    verts->setTexCoord(vertIndex++, (Vec3f*)uv);
    pos.x += quadRight.x;
    pos.y += quadRight.y;
    pos.z += quadRight.z;
    uv[0] = 0.98f;
    verts->setPosition(vertIndex, &pos);
    verts->setColor(vertIndex, (u8*)&color);
    verts->setTexCoord(vertIndex++, (Vec3f*)uv);
    pos.x += quadUp.x;
    pos.y += quadUp.y;
    pos.z += quadUp.z;
    uv[1] = 0.98f;
    verts->setPosition(vertIndex, &pos);
    verts->setColor(vertIndex, (u8*)&color);
    verts->setTexCoord(vertIndex++, (Vec3f*)uv);
    pos.x -= quadRight.x;
    pos.y -= quadRight.y;
    pos.z -= quadRight.z;
    uv[0] = 0.01f;
    verts->setPosition(vertIndex, &pos);
    verts->setColor(vertIndex, (u8*)&color);
    verts->setTexCoord(vertIndex++, (Vec3f*)uv);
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
INCLUDE_ASM("src/seg2/particle_system", buildQuad__14ParticleSystemP8Particle);
#endif

void ParticleSystem::flushBatch() {
    model->writeTriangleCmd(cmdIndex++, 0, batchVert, batchVerts);
    model->writeStripCmd(cmdIndex++, batchIndex, batchTris);
    batchVerts = 0;
    batchTris = 0;
    batchVert = vertIndex;
    batchIndex = triIndex;
}

void ParticleSystem_SetHeapId(s32 heapId) {
    gParticleSystemHeapId = heapId;
}

void ParticleSystem::emitMaterial(GolMaterial* m) {
    if (batchTris != 0) {
        flushBatch();
    }
    model->materialTable.setMaterial(materialIndex, m);
    color = m->color1;
    model->writeMaterialCmd(cmdIndex++, materialIndex++);
}

void ParticleSystem::freeAll() {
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

void ParticleSystem::reset() {
    if (flags & 2) {
        freeAll();
        unkC4 = 0;
        material = NULL;
        width = 0.0f;
        height = 0.0f;
        widthGrowth = 0.0f;
        heightGrowth = 0.0f;
        flags &= ~0x1E;
    }
}

void ParticleSystem::stop() {
    if (active == NULL) {
        reset();
    } else {
        flags |= 0x10;
    }
}

Particle* ParticleSystem::spawn(Vec3f* pos, Vec3f* vel, u32 lifetime) {
    Particle* p = takeParticle();
    Vec3f rel;
    Vec3f origin;
    Vec3f v;

    if (spawnCount == 0) {
        entity.GolOrientedEntity::setPosition(pos);
        rel.x = 0.0f;
        rel.y = 0.0f;
        rel.z = 0.0f;
    } else {
        entity.GolOrientedEntity::getPosition(&origin);
        rel.x = (pos->x - origin.x) * 32.0f;
        rel.y = (pos->y - origin.y) * 32.0f;
        rel.z = (pos->z - origin.z) * 32.0f;
    }
    p->placeAt(&rel);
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

void ParticleSystem::setShape(f32 w, f32 h, f32 wGrowth, f32 hGrowth, f32 radius, Vec3f* a) {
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

void ParticleSystem::setShapeAndMaterial(GolMaterial* m, f32 w, f32 h, f32 wGrowth, f32 hGrowth, f32 radius, Vec3f* a) {
    material = m;
    unkC4 = 0;
    unkBC = 0;
    unkC0 = 0;
    setShape(w, h, wGrowth, hGrowth, radius, a);
}

void ParticleSystem::setShapeAndColors(s32 c4, s32 c0, s32 bc, f32 w, f32 h, f32 wGrowth, f32 hGrowth, f32 radius, Vec3f* a) {
    unkC4 = c4;
    unkBC = bc;
    unkC0 = c0;
    setShape(w, h, wGrowth, hGrowth, radius, a);
}

void ParticleSystem::release() {
    if (particles != NULL) {
        delete[] particles;
        particles = NULL;
    }
    entity.GolModelEntity::reset();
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

void ParticleSystem::clearFields() {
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

ParticleSystem::~ParticleSystem() {
    release();
}

ParticleSystem::ParticleSystem() {
    clearFields();
}
