#include "common.h"
#include "types/gol_model_entity.h"
#include "types/gol_material.h"
#include "types/render/gol_render_device.h"
#include "src/main/frustum.h"
#include "types/gol_camera_base.h"

// Built -O3 (Makefile O3_SRCS): every function is emitted at the end of the TU in reverse order.

s32 GolModelEntity::hasModel() {
    return flags & ENTITY_HAS_MODEL;
}

GolModelMaterialTable* GolModelEntity::getDrawModel(s32 index) {
    GolModelMaterialTable* result = overrideModels[index];
    if (result != NULL) {
        return result;
    }
    return models[index] != NULL ? &models[index]->materialTable : NULL;
}

GolModelMaterialTable* GolModelEntity::getOverrideModel(s32 index) {
    return overrideModels[index];
}

void GolModelEntity::setOverrideModel(GolModelMaterialTable* table, s32 index) {
    if (index == 0) {
        overrideModels[0] = table;
    }
}

GolModelBase* GolModelEntity::getModel(s32 index) {
    return models[index];
}

f32 GolModelEntity::getLodDistance(s32 index) {
    return lodDist2[index];
}

void GolModelEntity::setLodDistance(s32 index, f32 radius) {
    lodDist2[index] = radius;
}

f32 GolModelEntity::getScale() {
    return scale;
}

f32 GolModelEntity::getModelScale(s32 index) {
    f32 extent = models[index]->scale;
    return scale * extent;
}

void GolModelEntity::setScale(f32 s) {
    scale = s;
    halfExtent = -1.0f;
}

s32 GolModelEntity::getLodForDistance(f32 dist) {
    for (u32 i = 0; i < N_ANIM_SLOTS; i++) {
        if (dist <= lodDist2[i]) {
            return i;
        }
    }
    return 1;
}

s32 GolModelEntity::hasScrollSpeed() {
    s32 result = 0;
    if (scrollSpeedS != 0 || scrollSpeedT != 0) {
        result = 1;
    }
    return result;
}

s32 GolModelEntity::isScrolling() {
    s32 result = 0;
    if (scrollSpeedS != 0 || scrollSpeedT != 0) {
        result = 1;
    }
    return result;
}

s32 GolModelEntity::func_8002492C() {
    return flags & ENTITY_2;
}

void GolModelEntity::func_8002491C() {
    flags |= ENTITY_2;
}

void GolModelEntity::func_80024908() {
    flags &= ~ENTITY_2;
}

s32 GolModelEntity::isEnvMapped() {
    return flags & ENTITY_ENV_MAPPED;
}

void GolModelEntity::setEnvMapped() {
    flags |= ENTITY_ENV_MAPPED;
}

void GolModelEntity::clearEnvMapped() {
    flags &= ~ENTITY_ENV_MAPPED;
}

s32 GolModelEntity::func_800248CC() {
    return flags & ENTITY_10;
}

void GolModelEntity::func_800248BC() {
    flags |= ENTITY_10;
}

void GolModelEntity::getMatrix34Scaled(f32* out) {
    f32 s = scale * models[0]->scale;
    out[0] = rotation.m[0][0];
    out[3] = rotation.m[1][0];
    out[6] = rotation.m[2][0];
    out[1] = rotation.m[0][1];
    out[4] = rotation.m[1][1];
    out[7] = rotation.m[2][1];
    out[2] = rotation.m[0][2];
    out[5] = rotation.m[1][2];
    out[8] = rotation.m[2][2];
    out[9] = translation.x;
    out[10] = translation.y;
    out[11] = translation.z;
    out[0] *= s;
    out[3] *= s;
    out[6] *= s;
    out[1] *= s;
    out[4] *= s;
    out[7] *= s;
    out[2] *= s;
    out[5] *= s;
    out[8] *= s;
}

GolModelEntity::GolModelEntity() {
    flags = 0;
    scrollS = 0;
    scrollT = 0;
    scrollSpeedS = 0;
    scrollSpeedT = 0;
    scale = 1.0f;
    halfExtent = -1.0f;
    for (u32 i = 0; i < N_ANIM_SLOTS; i++) {
        models[i] = NULL;
        lodDist2[i] = -1.0f;
        overrideModels[i] = NULL;
    }
}

void GolModelEntity::setModel(GolModelBase* model, f32 radius) {
    if (flags & ENTITY_HAS_MODEL) {
        reset();
    }
    models[0] = model;
    lodDist2[0] = radius;
    scrollS = 0;
    scrollT = 0;
    scrollSpeedS = 0;
    scrollSpeedT = 0;
    scale = 1.0f;
    halfExtent = -1.0f;
    flags |= ENTITY_HAS_MODEL;
}

void GolModelEntity::reset() {
    flags = 0;
    scrollS = 0;
    scrollT = 0;
    scrollSpeedS = 0;
    scrollSpeedT = 0;
    scale = 1.0f;
    for (u32 i = 0; i < N_ANIM_SLOTS; i++) {
        models[i] = NULL;
        lodDist2[i] = -1.0f;
        overrideModels[i] = NULL;
    }
    resetTransform();
}

void GolModelEntity::addLodModel(GolModelBase* model, f32 radius) {
    u32 i;
    for (i = 0; i < N_ANIM_SLOTS - 1; i++) {
        if (models[i] == NULL)
            break;
        if (radius < lodDist2[i]) {
            for (u32 j = N_ANIM_SLOTS - 1; j > i; j--) {
                models[j] = models[j - 1];
                lodDist2[j] = lodDist2[j - 1];
            }
            break;
        }
    }
    models[i] = model;
    lodDist2[i] = radius;
}

void GolModelEntity::selectLod(Vec3f* point, GolWorldEntity_FrustumResult* result) {
    result->lod = 0;
    u32 i = 0;
    if (lodDist2[0] != 1e37f) {
        Vec3f pos;
        getPosition(&pos);
        Vec3f* p = &pos;
        f32 dx = point->x - p->x;
        f32 dy = point->y - p->y;
        f32 dz = point->z - p->z;
        f32 distSq = dx * dx + dy * dy + dz * dz;
        while (lodDist2[i] < distSq) {
            i++;
            if (i >= N_ANIM_SLOTS) {
                result->lod = N_ANIM_SLOTS;
                result->result = FRUSTUM_OUTSIDE;
                return;
            }
        }
    }
    result->lod = i;
    if (models[i] == NULL) {
        result->result = FRUSTUM_OUTSIDE;
    }
}

void GolModelEntity::testFrustum(FrustumData* frustum, GolWorldEntity_FrustumResult* result) {
    Vec3f* point = &frustum->far.eye;
    u32 i = 0;
    if (lodDist2[0] != 1e37f) {
        Vec3f pos;
        getPosition(&pos);
        Vec3f* p = &pos;
        f32 dx = point->x - p->x;
        f32 dy = point->y - p->y;
        f32 dz = point->z - p->z;
        f32 distSq = dx * dx + dy * dy + dz * dz;
        f32 r = lodDist2[0];
        while (r < distSq) {
            i++;
            if (i >= N_ANIM_SLOTS) {
                result->result = FRUSTUM_OUTSIDE;
                return;
            }
        }
    }
    result->lod = i;
    if (models[i] == NULL) {
        result->result = FRUSTUM_OUTSIDE;
        return;
    }
    Vec3f dpos;
    getCenter(&dpos);
    result->result = Frustum_TestSphere(frustum, &dpos, getRadius());
}

GolSkeletonBase* GolModelEntity::getSkeleton(s32) {
    return NULL;
}

void GolModelEntity::poseSkeleton(s32) {
}

void GolModelEntity::getLodMatrix(Mat4f* out, s32 index) {
    f32 extent = models[index]->scale;
    getScaledMatrix(out, scale * extent);
}

void GolModelEntity::computeBounds() {
    updateBounds(0);
}

void GolModelEntity::updateBounds(s32 index) {
    GolModelBase* a = models[index];
    if (a == NULL) {
        setHalfExtent(0.0f);
        return;
    }
    Vec3f ofs = a->boundCenter;
    Vec3f worldOfs;
    volatile f32 rad = a->boundRadius;  // volatile: gives the ROM's stack spill
    Vec3f* p = &ofs;
    f32 s = scale;
    p->x *= s;
    p->y *= s;
    p->z *= s;
    localToWorld(p, &worldOfs);
    setPos(&worldOfs);
    setHalfExtent(rad * scale);
}

void GolModelEntity::update(s32 dt) {
    Vec3f pos;
    getPosition(&pos);
    f32 fdt = (f32)dt;
    Vec3f delta;
    Vec3f* v = &vel;
    delta.x = v->x * fdt;
    delta.y = v->y * fdt;
    delta.z = v->z * fdt;
    Vec3f* p = &pos;
    p->x += delta.x;
    p->y += delta.y;
    p->z += delta.z;
    setPosition(p);
    halfExtent = -1.0f;
    if (scrollSpeedS != 0 || scrollSpeedT != 0) {
        scrollS = (u16)(scrollS + dt * scrollSpeedS);
        scrollT = (u16)(scrollT + dt * scrollSpeedT);
    }
}

void GolModelEntity::getLodBounds(s32 index, Vec3f* outPos, f32* outRadius) {
    if (index == 0) {
        getCenter(outPos);
        *outRadius = getRadius();
        return;
    }
    updateBounds(index);
    outPos->x = pos.x;
    outPos->y = pos.y;
    outPos->z = pos.z;
    *outRadius = halfExtent;
}

void GolModelEntity::draw(GolRenderDevice* dev) {
    s32 f = flags;
    if (f & (ENTITY_ENV_MAPPED | ENTITY_SCROLLED)) {
        if (*(s32*)&scrollS != 0) {
            f32 yaw = getScrollS();
            f32 pitch = getScrollT();
            dev->drawModelScrolled(this, yaw, pitch);
            return;
        }
        if (f & ENTITY_ENV_MAPPED) {
            dev->drawModelEnvMapped(this);
            return;
        }
    }
    dev->drawModel(this);
}

void GolModelEntity::adjustColors(VertexColorAdjust* arg) {
    for (u32 i = 0; i < N_ANIM_SLOTS; i++) {
        if (models[i] == NULL)
            return;
        models[i]->adjustColors(arg);
    }
}

void GolModelEntity::restoreColors() {
    for (u32 i = 0; i < N_ANIM_SLOTS; i++) {
        if (models[i] == NULL)
            return;
        models[i]->restoreColors();
    }
}

f32 GolModelEntity::getScrollS() {
    return scrollS * 0.000015258789f;
}

f32 GolModelEntity::getScrollT() {
    return scrollT * 0.000015258789f;
}

void GolModelEntity::setScrollS(f32 val) {
    flags |= ENTITY_SCROLLED;
    scrollS = (s32)(val * 65536.0f);
}

void GolModelEntity::setScrollT(f32 val) {
    flags |= ENTITY_SCROLLED;
    scrollT = (s32)(val * 65536.0f);
}

f32 GolModelEntity::getScrollSpeedS() {
    return scrollSpeedS * 0.015258789f;
}

f32 GolModelEntity::getScrollSpeedT() {
    return scrollSpeedT * 0.015258789f;
}

void GolModelEntity::setScrollSpeedS(f32 val) {
    flags |= ENTITY_SCROLLED;
    scrollSpeedS = (s32)(val * 65.536f);
}

void GolModelEntity::setScrollSpeedT(f32 val) {
    flags |= ENTITY_SCROLLED;
    scrollSpeedT = (s32)(val * 65.536f);
}

s32 GolModelEntity::isTranslucent() {
    GolModelMaterialTable* a;
    if (overrideModels[0] != NULL) {
        a = overrideModels[0];
    } else if (models[0] == NULL) {
        return 0;
    } else {
        a = &models[0]->materialTable;
    }
    u32 count = a->count;
    for (u32 i = 0; i < count; i++) {
        GolMaterial* entry = a->entries[i];
        if (entry == NULL)
            continue;
        if (entry->flags & (MATERIAL_BLEND | MATERIAL_FOG))
            return 1;
    }
    return 0;
}
