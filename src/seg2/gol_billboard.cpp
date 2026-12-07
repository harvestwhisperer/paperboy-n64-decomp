#include "common.h"
#include "types/scene/gol_billboard.h"
#include "types/render/gol_render_device.h"
#include "src/main/gdb_vertex_array.h"
#include "types/gol_camera_base.h"
#include "ultra_gu.h"

s32 GolBillboard::isTranslucent() {
    if (unk54 & 4) {
        material = frames->entries[unk56];
    }
    return material->flags & 0x1100;
}

void GolBillboard::draw(GolRenderDevice* dev) {
    dev->drawBillboard(this);
}

GolMaterial* GolBillboard::getCurrentMaterial() {
    if (unk54 & 4) {
        material = frames->entries[unk56];
    }
    return material;
}

void GolBillboard::testRange(Vec3f* point, GolWorldEntity_FrustumResult* out) {
    Vec3f myPos;
    out->pad = 0;
    getCenter(&myPos);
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

inline s32 GolBillboard::hasImage() {
    return unk54 & 1;
}

inline s32 GolBillboard::hasFacing() {
    return unk54 & 2;
}

inline s32 GolBillboard::isAnimated() {
    return unk54 & 4;
}

inline void GolBillboard::setMaterial(GolMaterial* val) {
    material = val;
}

inline f32 GolBillboard::getWidth() {
    return unk48;
}

inline f32 GolBillboard::getHeight() {
    return unk4C;
}

inline void GolBillboard::getOrigin(Vec3f* out) {
    getCenter(out);
}

inline void GolBillboard::setWidth(f32 val) {
    unk48 = val;
}

inline void GolBillboard::setHeight(f32 val) {
    unk4C = val;
}

inline void GolBillboard::setPosition(Vec3f* v) {
    placeAt(v);
}

inline void GolBillboard::setFacing(Vec3f* v) {
    unk54 |= 2;
    unk3C = *v;
}

inline void GolBillboard::clearFacing() {
    unk54 &= ~2;
}

inline f32 GolBillboard::getViewDistance() {
    return unk50;
}

inline void GolBillboard::setViewDistance(f32 val) {
    unk50 = val;
}

inline void* GolBillboard::getFrames() {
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

inline void GolBillboard::setImage(GolMaterial* obj, f32 width, f32 height, f32 radius) {
    f32 hw = width * 0.5f;
    f32 hh = height * 0.5f;
    material = obj;
    unk54 = 1;
    unk48 = width;
    unk4C = height;
    unk50 = radius;
    setRadius(sqrtf(hw * hw + hh * hh));
}

inline void GolBillboard::setAnimatedImage(GolModelMaterialTable* data, s32 index, f32 width, f32 height, f32 radius) {
    unk56 = index;
    frames = data;
    GolMaterial* entry = data->entries[index];
    setImage(entry, width, height, radius);
    unk54 |= 4;
}

inline void GolBillboard::clearImage() {
    material = NULL;
    unk54 = 0;
    unk48 = 0;
    unk4C = 0;
}

inline void GolBillboard::testFrustum(FrustumData* frustum, GolWorldEntity_FrustumResult* out) {
    Vec3f* eye = (Vec3f*)frustum->near.header;
    Vec3f myPos;
    getCenter(&myPos);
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
    out->result = Frustum_TestSphere(frustum, &myPos, getRadius());
}
