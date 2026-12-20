#include "common.h"
#include "types/scene/gol_billboard.h"
#include "types/render/gol_render_device.h"
#include "src/main/frustum.h"
#include "types/gol_camera_base.h"
#include "ultra_gu.h"

s32 GolBillboard::hasImage() {
    return this->flags & BILLBOARD_HAS_IMAGE;
}

s32 GolBillboard::hasAxis() {
    return this->flags & BILLBOARD_HAS_AXIS;
}

s32 GolBillboard::isAnimated() {
    return this->flags & BILLBOARD_ANIMATED;
}

void GolBillboard::setMaterial(GolMaterial* val) {
    material = val;
}

f32 GolBillboard::getWidth() {
    return imageWidth;
}

f32 GolBillboard::getHeight() {
    return imageHeight;
}

void GolBillboard::getOrigin(Vec3f* out) {
    getCenter(out);
}

void GolBillboard::setWidth(f32 val) {
    imageWidth = val;
}

void GolBillboard::setHeight(f32 val) {
    imageHeight = val;
}

void GolBillboard::setPosition(Vec3f* v) {
    placeAt(v);
}

void GolBillboard::setAxis(Vec3f* v) {
    this->flags |= BILLBOARD_HAS_AXIS;
    axis = *v;
}

void GolBillboard::clearAxis() {
    this->flags &= ~BILLBOARD_HAS_AXIS;
}

f32 GolBillboard::getMaxDistSq() {
    return maxDistSq;
}

void GolBillboard::setMaxDistSq(f32 val) {
    maxDistSq = val;
}

GolModelMaterialTable* GolBillboard::getFrames() {
    return frames;
}

GolBillboard::GolBillboard() {
    material = NULL;
    frames = NULL;
    axis.x = 0;
    axis.y = 0;
    this->flags = 0;
    frameIndex = 0;
    imageWidth = 0;
    imageHeight = 0;
    axis.z = 1.0f;
    maxDistSq = 9.999999934e+36f;
}

void GolBillboard::setImage(GolMaterial* obj, f32 width, f32 height, f32 radius) {
    f32 hw = width * 0.5f;
    f32 hh = height * 0.5f;
    material = obj;
    this->flags = BILLBOARD_HAS_IMAGE;
    imageWidth = width;
    imageHeight = height;
    maxDistSq = radius;
    setRadius(sqrtf(hw * hw + hh * hh));
}

void GolBillboard::setAnimatedImage(GolModelMaterialTable* data, s32 index, f32 width, f32 height, f32 radius) {
    frameIndex = index;
    frames = data;
    GolMaterial* entry = data->entries[index];
    setImage(entry, width, height, radius);
    this->flags |= BILLBOARD_ANIMATED;
}

void GolBillboard::clearImage() {
    material = NULL;
    this->flags = 0;
    imageWidth = 0;
    imageHeight = 0;
}

void GolBillboard::testFrustum(FrustumData* frustum, GolWorldEntity_FrustumResult* out) {
    Vec3f* eye = &frustum->far.eye;
    Vec3f myPos;
    getCenter(&myPos);
    out->lod = 0;
    f32 radius = maxDistSq;
    if (radius != 9.999999934e+36f) {
        Vec3f* p = &myPos;
        f32 dx = eye->x - p->x;
        f32 dy = eye->y - p->y;
        f32 dz = eye->z - p->z;
        f32 distSq = dx * dx + dy * dy + dz * dz;
        if (distSq == 0.0f) {
            out->result = FRUSTUM_OUTSIDE;
            return;
        }
        if (radius < distSq) {
            out->result = FRUSTUM_OUTSIDE;
            return;
        }
    }
    out->result = Frustum_TestSphere(frustum, &myPos, getRadius());
}

void GolBillboard::testRange(Vec3f* point, GolWorldEntity_FrustumResult* out) {
    Vec3f myPos;
    out->lod = 0;
    getCenter(&myPos);
    Vec3f* p = &myPos;
    f32 dx = point->x - p->x;
    f32 dy = point->y - p->y;
    f32 dz = point->z - p->z;
    f32 distSq = dx * dx + dy * dy + dz * dz;
    if (distSq == 0.0f) {
        out->result = FRUSTUM_OUTSIDE;
        return;
    }
    if (maxDistSq < distSq) {
        out->result = FRUSTUM_OUTSIDE;
        return;
    }
    out->result = FRUSTUM_CROSSING;
}

GolMaterial* GolBillboard::getCurrentMaterial() {
    if (this->flags & BILLBOARD_ANIMATED) {
        material = frames->entries[frameIndex];
    }
    return material;
}

void GolBillboard::draw(GolRenderDevice* dev) {
    dev->drawBillboard(this);
}

s32 GolBillboard::isTranslucent() {
    if (this->flags & BILLBOARD_ANIMATED) {
        material = frames->entries[frameIndex];
    }
    return material->flags & (MATERIAL_BLEND | MATERIAL_FOG);
}
