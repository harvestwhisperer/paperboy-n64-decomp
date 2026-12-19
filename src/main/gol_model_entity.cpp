#include "common.h"
#include "types/gol_model_entity.h"
#include "types/gol_material.h"
#include "types/render/gol_render_device.h"
#include "src/main/gdb_vertex_array.h"
#include "types/gol_camera_base.h"

// Built -O3 (Makefile O3_SRCS): every function is emitted at the end of the TU in reverse order.

s32 GolModelEntity::hasModel() {
    return flags & 1;
}

GolModelBase* GolModelEntity::getDrawModel(s32 index) {
    GolModelBase* result = overrideAnim[index];
    if (result != NULL) {
        return result;
    }
    return anim[index];
}

GolModelBase* GolModelEntity::getOverrideModel(s32 index) {
    return overrideAnim[index];
}

void GolModelEntity::setOverrideModel(GolModelBase* model, s32 index) {
    if (index == 0) {
        overrideAnim[0] = model;
    }
}

GolModelBase* GolModelEntity::getModel(s32 index) {
    return anim[index];
}

f32 GolModelEntity::getLodDistance(s32 index) {
    return animRadius[index];
}

void GolModelEntity::setLodDistance(s32 index, f32 radius) {
    animRadius[index] = radius;
}

f32 GolModelEntity::getScale() {
    return scale;
}

f32 GolModelEntity::getModelScale(s32 index) {
    f32 extent = anim[index]->scale;
    return scale * extent;
}

void GolModelEntity::setScale(f32 s) {
    scale = s;
    halfExtent = -1.0f;
}

s32 GolModelEntity::getLodForDistance(f32 dist) {
    for (u32 i = 0; i < N_ANIM_SLOTS; i++) {
        if (dist <= animRadius[i]) {
            return i;
        }
    }
    return 1;
}

s32 GolModelEntity::hasSpin() {
    s32 result = 0;
    if (yawVel != 0 || pitchVel != 0) {
        result = 1;
    }
    return result;
}

s32 GolModelEntity::isSpinning() {
    s32 result = 0;
    if (yawVel != 0 || pitchVel != 0) {
        result = 1;
    }
    return result;
}

s32 GolModelEntity::func_8002492C() {
    return flags & 2;
}

void GolModelEntity::func_8002491C() {
    flags |= 2;
}

void GolModelEntity::func_80024908() {
    flags &= ~2;
}

s32 GolModelEntity::isRotated() {
    return flags & 4;
}

void GolModelEntity::setRotated() {
    flags |= 4;
}

void GolModelEntity::clearRotated() {
    flags &= ~4;
}

s32 GolModelEntity::func_800248CC() {
    return flags & 0x10;
}

void GolModelEntity::func_800248BC() {
    flags |= 0x10;
}

void GolModelEntity::getMatrix34Scaled(f32* out) {
    f32 s = scale * anim[0]->scale;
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
    yawRate = 0;
    pitchRate = 0;
    yawVel = 0;
    pitchVel = 0;
    scale = 1.0f;
    halfExtent = -1.0f;
    for (u32 i = 0; i < N_ANIM_SLOTS; i++) {
        anim[i] = NULL;
        animRadius[i] = -1.0f;
        overrideAnim[i] = NULL;
    }
}

void GolModelEntity::setModel(GolModelBase* model, f32 radius) {
    if (flags & 1) {
        reset();
    }
    anim[0] = model;
    animRadius[0] = radius;
    yawRate = 0;
    pitchRate = 0;
    yawVel = 0;
    pitchVel = 0;
    scale = 1.0f;
    halfExtent = -1.0f;
    flags |= 1;
}

void GolModelEntity::reset() {
    flags = 0;
    yawRate = 0;
    pitchRate = 0;
    yawVel = 0;
    pitchVel = 0;
    scale = 1.0f;
    for (u32 i = 0; i < N_ANIM_SLOTS; i++) {
        anim[i] = NULL;
        animRadius[i] = -1.0f;
        overrideAnim[i] = NULL;
    }
    resetTransform();
}

void GolModelEntity::addLodModel(GolModelBase* model, f32 radius) {
    u32 i;
    for (i = 0; i < N_ANIM_SLOTS - 1; i++) {
        if (anim[i] == NULL)
            break;
        if (radius < animRadius[i]) {
            for (u32 j = N_ANIM_SLOTS - 1; j > i; j--) {
                anim[j] = anim[j - 1];
                animRadius[j] = animRadius[j - 1];
            }
            break;
        }
    }
    anim[i] = model;
    animRadius[i] = radius;
}

void GolModelEntity::selectLod(Vec3f* point, GolWorldEntity_FrustumResult* result) {
    result->pad = 0;
    u32 i = 0;
    if (animRadius[0] != 1e37f) {
        Vec3f pos;
        getPosition(&pos);
        Vec3f* p = &pos;
        f32 dx = point->x - p->x;
        f32 dy = point->y - p->y;
        f32 dz = point->z - p->z;
        f32 distSq = dx * dx + dy * dy + dz * dz;
        while (animRadius[i] < distSq) {
            i++;
            if (i >= N_ANIM_SLOTS) {
                result->pad = N_ANIM_SLOTS;
                result->result = 0;
                return;
            }
        }
    }
    result->pad = i;
    if (anim[i] == NULL) {
        result->result = 0;
    }
}

void GolModelEntity::testFrustum(FrustumData* frustum, GolWorldEntity_FrustumResult* result) {
    Vec3f* point = (Vec3f*)frustum->near.header;
    u32 i = 0;
    if (animRadius[0] != 1e37f) {
        Vec3f pos;
        getPosition(&pos);
        Vec3f* p = &pos;
        f32 dx = point->x - p->x;
        f32 dy = point->y - p->y;
        f32 dz = point->z - p->z;
        f32 distSq = dx * dx + dy * dy + dz * dz;
        f32 r = animRadius[0];
        while (r < distSq) {
            i++;
            if (i >= N_ANIM_SLOTS) {
                result->result = 0;
                return;
            }
        }
    }
    result->pad = i;
    if (anim[i] == NULL) {
        result->result = 0;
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
    f32 extent = anim[index]->scale;
    getScaledMatrix(out, scale * extent);
}

void GolModelEntity::computeBounds() {
    updateBounds(0);
}

void GolModelEntity::updateBounds(s32 index) {
    GolModelBase* a = anim[index];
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
    if (yawVel != 0 || pitchVel != 0) {
        yawRate = (u16)(yawRate + dt * yawVel);
        pitchRate = (u16)(pitchRate + dt * pitchVel);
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
    if (f & 0xC) {
        if (*(s32*)&yawRate != 0) {
            f32 yaw = getYaw();
            f32 pitch = getPitch();
            dev->drawModelScrolled(this, yaw, pitch);
            return;
        }
        if (f & 4) {
            dev->drawModelEnvMapped(this);
            return;
        }
    }
    dev->drawModel(this);
}

void GolModelEntity::adjustColors(void* arg) {
    for (u32 i = 0; i < N_ANIM_SLOTS; i++) {
        if (anim[i] == NULL)
            return;
        anim[i]->vfunc16((VertexColorAdjust*)arg);
    }
}

void GolModelEntity::restoreColors() {
    for (u32 i = 0; i < N_ANIM_SLOTS; i++) {
        if (anim[i] == NULL)
            return;
        anim[i]->vfunc17();
    }
}

f32 GolModelEntity::getYaw() {
    return yawRate * 0.000015258789f;
}

f32 GolModelEntity::getPitch() {
    return pitchRate * 0.000015258789f;
}

void GolModelEntity::setYaw(f32 val) {
    flags |= 8;
    yawRate = (s32)(val * 65536.0f);
}

void GolModelEntity::setPitch(f32 val) {
    flags |= 8;
    pitchRate = (s32)(val * 65536.0f);
}

f32 GolModelEntity::getYawSpeed() {
    return yawVel * 0.015258789f;
}

f32 GolModelEntity::getPitchSpeed() {
    return pitchVel * 0.015258789f;
}

void GolModelEntity::setYawSpeed(f32 val) {
    flags |= 8;
    yawVel = (s32)(val * 65.536f);
}

void GolModelEntity::setPitchSpeed(f32 val) {
    flags |= 8;
    pitchVel = (s32)(val * 65.536f);
}

s32 GolModelEntity::isTranslucent() {
    GolModelBase* a;
    if (overrideAnim[0] != NULL) {
        a = overrideAnim[0];
    } else if (anim[0] == NULL) {
        return 0;
    } else {
        a = anim[0];
    }
    u32 count = a->materialTable.count;
    for (u32 i = 0; i < count; i++) {
        GolMaterial* entry = a->materialTable.entries[i];
        if (entry == NULL)
            continue;
        if (entry->flags & 0x1100)
            return 1;
    }
    return 0;
}
