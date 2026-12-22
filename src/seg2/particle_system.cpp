#include "common.h"
#include "types/particle_system.h"
#include "types/render/gol_render_device.h"
#include "types/app.h"
#include "types/n64_model.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"
#include "src/main/math.h"
#include "src/seg2/particle_system.h"
#include "ultra_gu.h"

s32 gParticleSystemHeapId = -1;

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

static inline void Entity_setScale(GolModelEntity* e, f32 scale) {
    e->halfExtent = -1.0f;
    e->scale = scale;
}

static inline void Camera_getPosition(GolCameraBase* camera, Vec3f* out) {
    camera->node->getPosition(&out->x);
}

static inline f32 vec3_distSq(Vec3f* a, Vec3f* b) {
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;
    f32 dz = a->z - b->z;
    return dx * dx + dy * dy + dz * dz;
}

ParticleSystem::ParticleSystem() {
    clearFields();
}

ParticleSystem::~ParticleSystem() {
    release();
}

void ParticleSystem::clearFields() {
    factory = NULL;
    model = NULL;
    verts = NULL;
    indices = NULL;
    maxTris = 0;
    maxMaterials = 0;
    particleCount = 0;
    particles = NULL;
    flags = 0;
    accel.x = 0.0f;
    accel.y = 0.0f;
    accel.z = 0.0f;
    animKeyCount = 0;
    animKeys = 0;
    animTrack = 0;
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
    firstVert = 0;
    nextFirstVert = 0;
}

void ParticleSystem::init(N64Platform* f, GolRenderDevice* device, s32 materials, u32 count) {
    if (flags & PARTICLES_READY) {
        release();
    }
    factory = f;
    maxTris = count * 2;
    maxMaterials = materials;
    particleCount = count;
    model = factory->createModel();
    u32 n = maxTris;
    u32 m = maxMaterials;
    model->create(device, 1, n * 4, n, (n / 10 + m) * 2 + m + 1, maxMaterials);
    GolModelEntity* e = &entity;
    e->GolModelEntity::setModel(model, 9.999999934e+36f);
    model->scale = 0.03125f;
    Entity_setScale(e, 1.0f);
    Heap_PushId(gParticleSystemHeapId);
    particles = new Particle[particleCount];
    Heap_PopId();
    if (particles == NULL) {
        __assert("", 0, 0, 0);
    }
    flags = PARTICLES_READY;
    freeAll();
}

void ParticleSystem::release() {
    if (particles != NULL) {
        delete[] particles;
        particles = NULL;
    }
    entity.GolModelEntity::reset();
    if (factory != NULL) {
        if (model != NULL) {
            factory->destroyModel((N64Model*)model);
            model = NULL;
        }
        factory = NULL;
    }
    clearFields();
}

void ParticleSystem::setShapeAndColors(MaterialAnimTrack* track, MaterialKey* keys, s32 keyCount, f32 w, f32 h, f32 wGrowth, f32 hGrowth, f32 radius, Vec3f* a) {
    animTrack = track;
    animKeyCount = keyCount;
    animKeys = keys;
    setShape(w, h, wGrowth, hGrowth, radius, a);
}

void ParticleSystem::setShapeAndMaterial(GolMaterial* m, f32 w, f32 h, f32 wGrowth, f32 hGrowth, f32 radius, Vec3f* a) {
    material = m;
    animTrack = 0;
    animKeyCount = 0;
    animKeys = 0;
    setShape(w, h, wGrowth, hGrowth, radius, a);
}

void ParticleSystem::setShape(f32 w, f32 h, f32 wGrowth, f32 hGrowth, f32 radius, Vec3f* a) {
    width = w * 32.0f;
    height = h * 32.0f;
    widthGrowth = wGrowth * 32.0f;
    if (widthGrowth != 0.0f || heightGrowth != 0.0f) {
        flags |= PARTICLES_GROW;
    } else {
        flags &= ~PARTICLES_GROW;
    }
    heightGrowth = hGrowth * 32.0f;
    if (widthGrowth != 0.0f || heightGrowth != 0.0f) {
        flags |= PARTICLES_GROW;
    } else {
        flags &= ~PARTICLES_GROW;
    }
    accel.x = a->x * 32.0f;
    accel.y = a->y * 32.0f;
    accel.z = a->z * 32.0f;
    spawnCount = 0;
    entity.lodDist2[0] = radius * radius;
    materialIndex = 0;
    cmdIndex = 0;
    flags |= PARTICLES_RUNNING | PARTICLES_DRAWN;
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
    p->age = 0;
    p->lifetime = lifetime;
    p->material = NULL;
    spawnCount++;
    return p;
}

void ParticleSystem::stop() {
    if (active == NULL) {
        reset();
    } else {
        flags |= PARTICLES_STOPPING;
    }
}

void ParticleSystem::reset() {
    if (flags & PARTICLES_RUNNING) {
        freeAll();
        animTrack = 0;
        material = NULL;
        width = 0.0f;
        height = 0.0f;
        widthGrowth = 0.0f;
        heightGrowth = 0.0f;
        flags &= ~(PARTICLES_RUNNING | PARTICLES_GROW | PARTICLES_DRAWN | PARTICLES_STOPPING);
    }
}

void ParticleSystem::update(s32 dt) {
    Particle* prev;
    Particle* p;

    if (isOff()) {
        return;
    }
    flags &= ~PARTICLES_DRAWN;
    if (active == NULL) {
        if (flags & PARTICLES_STOPPING) {
            reset();
        }
        return;
    }
    prev = NULL;
    p = active;
    while (p != NULL) {
        Particle* next = p->getNext();
        p->addAge(dt);
        if (p->isExpired()) {
            if (prev == NULL) {
                active = next;
            } else {
                prev->setNext(next);
            }
            p->setNext(freeList);
            p->setMaterial(NULL);
            freeList = p;
            p = next;
        } else {
            if (p->getMaterial() == NULL) {
                p->setMaterial(material);
            }
            p->step(dt * 0.001f, &accel);
            prev = p;
            p = next;
        }
    }
}

void ParticleSystem::steerTowards(s32 dt, f32 maxSpeed, f32 strength, Vec3f* target) {
    Vec3f d;
    Vec3f v;
    Vec3f pos;
    Vec3f toTarget;
    Vec3f origin;
    Particle* p;

    if (isOff()) {
        return;
    }
    entity.GolOrientedEntity::getPosition(&origin);
    toTarget.x = target->x - origin.x;
    toTarget.y = target->y - origin.y;
    toTarget.z = target->z - origin.z;
    p = active;
    while (p != NULL) {
        Particle* next = p->next;
        p->getPosition(&pos);
        vec3_sub(&d, &toTarget, &pos);
        vec3_normalize(&d, &d);
        vec3_scale(&d, strength, &d);
        p->step(dt * 0.001f, &d);
        p->getVel(&v);
        if (maxSpeed < sqrtf(v.x * v.x + v.y * v.y + v.z * v.z)) {
            vec3_normalize(&v, &v);
            v.x *= maxSpeed;
            v.y *= maxSpeed;
            v.z *= maxSpeed;
            p->setVel(&v);
        }
        p = next;
    }
}

Particle* ParticleSystem::takeParticle() {
    Particle* p;
    Particle* best;

    if (getFree() != NULL) {
        p = getFree();
        freeList = p->getNext();
        p->setNext(NULL);
        if (active == NULL) {
            active = p;
        } else {
            best = active;
            while (best->getNext() != NULL) {
                best = best->getNext();
            }
            best->setNext(p);
        }
        return p;
    }
    best = active;
    u32 oldest = best->getAge();
    p = best->getNext();
    while (1) {
        u32 age;
        if (p == NULL) {
            break;
        }
        age = p->getAge();
        if (oldest < age) {
            best = p;
            oldest = age;
        }
        p = p->getNext();
    }
    return best;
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
        particles[i].next = &particles[i] + 1;
        particles[i].material = NULL;
        i++;
    }
    particles[particleCount - 1].next = NULL;
    particles[particleCount - 1].material = NULL;
}

void ParticleSystem::draw(GolRenderDevice* dev) {
    GolCameraBase* camera;
    Vec3f camPos;
    Vec3f origin;
    GdbModelIndexArray* indexArray;
    GolModelEntity* e;
    Particle* p;
    GolMaterial* cur;

    if (isIdle()) {
        return;
    }
    if (flags & PARTICLES_DRAWN) {
        update(0);
    }
    flags |= PARTICLES_DRAWN;
    camera = dev->camera;
    e = &entity;
    e->GolOrientedEntity::getPosition(&origin);
    Camera_getPosition(camera, &camPos);
    if (e->lodDist2[0] < vec3_distSq(&camPos, &origin)) {
        return;
    }
    camera->node->getRight(&right.x);
    camera->node->getUp(&up.x);
    vec3_scale(&right, width, &quadRight);
    vec3_scale(&up, height, &quadUp);
    {
        materialIndex = 0;
        cmdIndex = 0;
        firstVert = nextFirstVert;
        vertIndex = nextFirstVert;
        batchVert = nextFirstVert;
        if (nextFirstVert == 0) {
            nextFirstVert = maxTris * 2;
        } else {
            nextFirstVert = 0;
        }
    }
    triIndex = 0;
    batchIndex = 0;
    batchVerts = 0;
    batchTris = 0;
    model->getVertexArray(&verts);
    model->getIndexArray(&indexArray);
    cur = NULL;
    indices = indexArray->triangles;
    p = active;
    while (p != NULL) {
        GolMaterial* m = p->material;
        Particle* next = p->next;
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

void ParticleSystem::emitMaterial(GolMaterial* m) {
    if (batchTris != 0) {
        flushBatch();
    }
    model->materialTable.setMaterial(materialIndex, m);
    color = m->diffuse;
    model->writeMaterialCmd(cmdIndex++, materialIndex++);
}

void ParticleSystem_SetHeapId(s32 heapId) {
    gParticleSystemHeapId = heapId;
}

void ParticleSystem::buildQuad(Particle* p) {
    Vec3f pos;
    f32 uv[2];

    if ((u32)(batchTris + 1) >= 10) {
        if ((u32)(triIndex + 1) >= maxTris) {
            return;
        }
        flushBatch();
    }
    if (flags & PARTICLES_GROW) {
        f32 t = (f32)(s32)p->age / (f32)(s32)p->lifetime;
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
    GdbModelIndexArray::Indices* tri = &indices[triIndex];
    triIndex++;
    tri->c = batchVerts;
    tri->b = batchVerts + 1;
    tri->a = batchVerts + 2;
    tri = &indices[triIndex];
    triIndex++;
    tri->c = batchVerts;
    tri->b = batchVerts + 2;
    tri->a = batchVerts + 3;
    batchVerts += 4;
    batchTris += 2;
}

void ParticleSystem::flushBatch() {
    model->writeLoadVerticesCmd(cmdIndex++, 0, batchVert, batchVerts);
    model->writeFacesCmd(cmdIndex++, batchIndex, batchTris);
    batchVerts = 0;
    batchTris = 0;
    batchVert = vertIndex;
    batchIndex = triIndex;
}
