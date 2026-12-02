#include "common.h"
#include "types/gol_model_entity.h"
#include "types/gol_material.h"
#include "types/render/gol_render_device.h"
#include "src/main/tu_29ED0.h"
#include "types/gol_camera_base.h"

INCLUDE_RODATA("src/main/tu_24A30", _vt.14GolModelEntity);

s32 GolModelEntity::vfunc9() {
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

void GolModelEntity::func_80023EA8(f32 val) {
    flags |= 8;
    pitchVel = (s32)(val * 65.536f);
}

void GolModelEntity::func_80023ED4(f32 val) {
    flags |= 8;
    yawVel = (s32)(val * 65.536f);
}

f32 GolModelEntity::func_80023F00() {
    return pitchVel * 0.015258789f;
}

f32 GolModelEntity::func_80023F1C() {
    return yawVel * 0.015258789f;
}

void GolModelEntity::func_80023F38(f32 val) {
    flags |= 8;
    pitchRate = (s32)(val * 65536.0f);
}

void GolModelEntity::func_80023F64(f32 val) {
    flags |= 8;
    yawRate = (s32)(val * 65536.0f);
}

f32 GolModelEntity::func_80023F90() {
    return pitchRate * 0.000015258789f;
}

f32 GolModelEntity::func_80023FB0() {
    return yawRate * 0.000015258789f;
}

void GolModelEntity::vfunc11() {
    for (u32 i = 0; i < N_ANIM_SLOTS; i++) {
        if (anim[i] == NULL)
            return;
        anim[i]->vfunc17();
    }
}

void GolModelEntity::vfunc10(void* arg) {
    for (u32 i = 0; i < N_ANIM_SLOTS; i++) {
        if (anim[i] == NULL)
            return;
        anim[i]->vfunc16((PotorooTruffle*)arg);
    }
}

void GolModelEntity::vfunc8(SceneRenderer* scene) {
    GolRenderDevice* dev = (GolRenderDevice*)scene;
    s32 f = flags;
    if (f & 0xC) {
        if (*(s32*)&yawRate != 0) {
            f32 yaw = func_80023FB0();
            f32 pitch = func_80023F90();
            dev->vfunc43((Unk_80025E7C*)this, yaw, pitch);
            return;
        }
        if (f & 4) {
            dev->vfunc41((Unk_80025E7C*)this);
            return;
        }
    }
    dev->vfunc35((UNK)this);
}

void GolModelEntity::func_8002414C(s32 index, Vec3f* outPos, f32* outRadius) {
    if (index == 0) {
        func_80122414(outPos);
        *outRadius = func_801223AC();
        return;
    }
    vfunc20(index);
    outPos->x = pos.x;
    outPos->y = pos.y;
    outPos->z = pos.z;
    *outRadius = halfExtent;
}

void GolModelEntity::vfunc4(s32 dt) {
    Vec3f pos;
    vfunc2(&pos);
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
    vfunc3(p);
    halfExtent = -1.0f;
    if (yawVel != 0 || pitchVel != 0) {
        yawRate = (u16)(yawRate + dt * yawVel);
        pitchRate = (u16)(pitchRate + dt * pitchVel);
    }
}

void GolModelEntity::vfunc20(s32 index) {
    GolModelBase* a = anim[index];
    if (a == NULL) {
        func_80022144(0.0f);
        return;
    }
    Vec3f ofs = a->unk24;
    Vec3f worldOfs;
    volatile f32 rad = a->unk30;  // volatile: gives the ROM's stack spill
    Vec3f* p = &ofs;
    f32 s = scale;
    p->x *= s;
    p->y *= s;
    p->z *= s;
    vfunc12(p, &worldOfs);
    func_80022168(&worldOfs);
    func_80022144(rad * scale);
}

void GolModelEntity::vfunc1() {
    vfunc20(0);
}

void GolModelEntity::func_800243D0(Mat4f* out, s32 index) {
    f32 extent = anim[index]->unk40;
    func_800220D0(out, scale * extent);
}

void GolModelEntity::vfunc24() {
}

s32 GolModelEntity::vfunc23() {
    return 0;
}

void GolModelEntity::vfunc6(FrustumData* frustum, GolWorldEntity_FrustumResult* result) {
    Vec3f* point = (Vec3f*)frustum->near.header;
    u32 i = 0;
    if (animRadius[0] != 1e37f) {
        Vec3f pos;
        vfunc2(&pos);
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
    func_80122414(&dpos);
    result->result = func_80029480(frustum, &dpos, func_801223AC());
}

void GolModelEntity::func_8002453C(Vec3f* point, GolWorldEntity_FrustumResult* result) {
    result->pad = 0;
    u32 i = 0;
    if (animRadius[0] != 1e37f) {
        Vec3f pos;
        vfunc2(&pos);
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

void GolModelEntity::func_80024648(GolModelBase* model, f32 radius) {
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

void GolModelEntity::vfunc22() {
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
    func_80022548();
}

void GolModelEntity::vfunc21(GolModelBase* model, f32 radius) {
    if (flags & 1) {
        vfunc22();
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

void GolModelEntity::func_800247DC(f32* out) {
    f32 s = scale * anim[0]->unk40;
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

void GolModelEntity::func_800248BC() {
    flags |= 0x10;
}

s32 GolModelEntity::func_800248CC() {
    return flags & 0x10;
}

void GolModelEntity::func_800248D8() {
    flags &= ~4;
}

void GolModelEntity::func_800248EC() {
    flags |= 4;
}

s32 GolModelEntity::func_800248FC() {
    return flags & 4;
}

void GolModelEntity::func_80024908() {
    flags &= ~2;
}

void GolModelEntity::func_8002491C() {
    flags |= 2;
}

s32 GolModelEntity::func_8002492C() {
    return flags & 2;
}

s32 GolModelEntity::func_80024938() {
    s32 result = 0;
    if (yawVel != 0 || pitchVel != 0) {
        result = 1;
    }
    return result;
}

s32 GolModelEntity::func_8002495C() {
    s32 result = 0;
    if (yawVel != 0 || pitchVel != 0) {
        result = 1;
    }
    return result;
}

s32 GolModelEntity::func_80024980(f32 dist) {
    for (u32 i = 0; i < N_ANIM_SLOTS; i++) {
        if (dist <= animRadius[i]) {
            return i;
        }
    }
    return 1;
}

void GolModelEntity::func_800249B4(f32 s) {
    scale = s;
    halfExtent = -1.0f;
}

f32 GolModelEntity::func_800249C8(s32 index) {
    f32 extent = anim[index]->unk40;
    return scale * extent;
}

f32 GolModelEntity::func_800249E8() {
    return scale;
}

void GolModelEntity::func_800249F4(s32 index, f32 radius) {
    animRadius[index] = radius;
}

f32 GolModelEntity::func_80024A04(s32 index) {
    return animRadius[index];
}

GolModelBase* GolModelEntity::func_80024A18(s32 index) {
    return anim[index];
}

void GolModelEntity::func_80024A2C(GolModelBase* model, s32 index) {
    if (index == 0) {
        overrideAnim[0] = model;
    }
}

GolModelBase* GolModelEntity::func_80024A3C(s32 index) {
    return overrideAnim[index];
}

GolModelBase* GolModelEntity::func_80024A50(s32 index) {
    GolModelBase* result = overrideAnim[index];
    if (result != NULL) {
        return result;
    }
    return anim[index];
}

s32 GolModelEntity::func_80024A78() {
    return flags & 1;
}
