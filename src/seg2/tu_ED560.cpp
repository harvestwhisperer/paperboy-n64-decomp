#include "common.h"
#include "types/scene/gol_billboard.h"
#include "types/render/gol_render_device.h"
#include "src/main/tu_29ED0.h"
#include "types/gol_camera_base.h"
#include "ultra_gu.h"

s32 GolBillboard::vfunc9() {
    if (unk54 & 4) {
        material = frames->entries[unk56];
    }
    return material->flags & 0x1100;
}

void GolBillboard::vfunc8(GolRenderDevice* dev) {
    dev->vfunc45(this);
}

GolMaterial* GolBillboard::func_801251EC() {
    if (unk54 & 4) {
        material = frames->entries[unk56];
    }
    return material;
}

void GolBillboard::func_80125224(Vec3f* point, GolWorldEntity_FrustumResult* out) {
    Vec3f myPos;
    out->pad = 0;
    func_80122414(&myPos);
    Vec3f* p = &myPos;
    f32 dx = point->x - p->x;
    f32 dy = point->y - p->y;
    f32 dz = point->z - p->z;
    f32 distSq = dx * dx + dy * dy + dz * dz;
    if (distSq == 0.0f) {
        out->result = 0;
        return;
    }
    if (unk50 < distSq) {
        out->result = 0;
        return;
    }
    out->result = 1;
}

inline s32 GolBillboard::func_80125600() {
    return unk54 & 1;
}

inline s32 GolBillboard::func_801255F4() {
    return unk54 & 2;
}

inline s32 GolBillboard::func_801255E8() {
    return unk54 & 4;
}

inline void GolBillboard::func_801255E0(GolMaterial* val) {
    material = val;
}

inline f32 GolBillboard::func_801255D4() {
    return unk48;
}

inline f32 GolBillboard::func_801255C8() {
    return unk4C;
}

inline void GolBillboard::func_801255AC(Vec3f* out) {
    func_80122414(out);
}

inline void GolBillboard::func_801255A4(f32 val) {
    unk48 = val;
}

inline void GolBillboard::func_8012559C(f32 val) {
    unk4C = val;
}

inline void GolBillboard::vfunc3(Vec3f* v) {
    func_80122354(v);
}

inline void GolBillboard::func_80125554(Vec3f* v) {
    unk54 |= 2;
    unk3C = *v;
}

inline void GolBillboard::func_80125544() {
    unk54 &= ~2;
}

inline f32 GolBillboard::func_80125538() {
    return unk50;
}

inline void GolBillboard::func_80125530(f32 val) {
    unk50 = val;
}

inline void* GolBillboard::func_80125524() {
    return frames;
}

inline GolBillboard::GolBillboard() {
    material = NULL;
    frames = NULL;
    unk3C.x = 0;
    unk3C.y = 0;
    unk54 = 0;
    unk56 = 0;
    unk48 = 0;
    unk4C = 0;
    unk3C.z = 1.0f;
    unk50 = 9.999999934e+36f;
}

inline void GolBillboard::vfunc20(GolMaterial* obj, f32 width, f32 height, f32 radius) {
    f32 hw = width * 0.5f;
    f32 hh = height * 0.5f;
    material = obj;
    unk54 = 1;
    unk48 = width;
    unk4C = height;
    unk50 = radius;
    func_80122330(sqrtf(hw * hw + hh * hh));
}

inline void GolBillboard::func_801253CC(GolModelMaterialTable* data, s32 index, f32 width, f32 height, f32 radius) {
    unk56 = index;
    frames = data;
    GolMaterial* entry = data->entries[index];
    vfunc20(entry, width, height, radius);
    unk54 |= 4;
}

inline void GolBillboard::vfunc21() {
    material = NULL;
    unk54 = 0;
    unk48 = 0;
    unk4C = 0;
}

inline void GolBillboard::vfunc6(FrustumData* frustum, GolWorldEntity_FrustumResult* out) {
    Vec3f* eye = (Vec3f*)frustum->near.header;
    Vec3f myPos;
    func_80122414(&myPos);
    out->pad = 0;
    f32 radius = unk50;
    if (radius != 9.999999934e+36f) {
        Vec3f* p = &myPos;
        f32 dx = eye->x - p->x;
        f32 dy = eye->y - p->y;
        f32 dz = eye->z - p->z;
        f32 distSq = dx * dx + dy * dy + dz * dz;
        if (distSq == 0.0f) {
            out->result = 0;
            return;
        }
        if (radius < distSq) {
            out->result = 0;
            return;
        }
    }
    out->result = func_80029480(frustum, &myPos, func_801223AC());
}
