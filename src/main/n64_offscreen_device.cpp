#include "common.h"
#include "types/camera/n64_camera.h"
#include "types/render/n64_offscreen_device.h"
#include "types/render/draw_state.h"
#include "src/main/n64_camera.h"

void N64OffscreenDevice::drawScreenTriangle(ScreenVertex*, ScreenVertex*, ScreenVertex*, GolMaterial*, s32) {
}

void N64OffscreenDevice::vfunc33() {
}

void N64OffscreenDevice::drawImage(void*, f32, s32, s32, s32, s32) {
}

void N64OffscreenDevice::drawImageRegion(void*, f32, s32, s32, s32, s32, s32, s32, s32, s32) {
}

void N64OffscreenDevice::drawImageClipped(void*, f32, GolRect*, GolRect*) {
}

void N64OffscreenDevice::drawImageRegionClipped(void*, f32, GolRect*, GolRect*, GolRect*) {
}

void N64OffscreenDevice::drawStringFitted(void*, GolFontBase*, UNK, UNK, f32, f32, UNK, UNK) {
}

void N64OffscreenDevice::drawString(void*, GolFontBase*, UNK, UNK, f32, f32, UNK, UNK) {
}

void N64OffscreenDevice::drawCString(void*, GolFontBase*, UNK, UNK, f32, f32, UNK, UNK) {
}

GolCommonDrawState* N64OffscreenDevice::getDrawState() {
    return this->ctx->getDrawState();
}

void N64OffscreenDevice::findFormat(GolSurfaceFormat* req, GolSurfaceFormat* out, s32 flag) {
    this->ctx->findFormat(req, out, flag);
}

s32 N64OffscreenDevice::needsSquareTextures() {
    return 1;
}

s32 N64OffscreenDevice::needsPow2Textures() {
    return 1;
}

u32 N64OffscreenDevice::getMaxTextureHeight(u32 bitDepth) {
    return bitDepth < 8 ? 0x40 : 0x20;
}

u32 N64OffscreenDevice::getMinTextureHeight(u32) {
    return 4;
}

u32 N64OffscreenDevice::getMaxTextureWidth(u32) {
    return 0x40;
}

u32 N64OffscreenDevice::getMinTextureWidth(u32) {
    return 4;
}

void N64OffscreenDevice::disableZBuffer(UNK arg) {
    this->ctx->disableZBuffer(arg);
}

void N64OffscreenDevice::enableZBuffer() {
    this->ctx->enableZBuffer();
}

void N64OffscreenDevice::disableDither() {
    this->ctx->disableDither();
}

void N64OffscreenDevice::enableDither() {
    this->ctx->enableDither();
}

void N64OffscreenDevice::vfunc54() {
    this->ctx->vfunc54();
}

void N64OffscreenDevice::vfunc53() {
    this->ctx->vfunc53();
}

void N64OffscreenDevice::vfunc52() {
    this->ctx->vfunc52();
}

void N64OffscreenDevice::drawBillboard(GolBillboard* billboard) {
    this->ctx->drawBillboard(billboard);
}

void N64OffscreenDevice::drawSortedModel(GolBspModelEntity* entity) {
    this->ctx->drawSortedModel(entity);
}

void N64OffscreenDevice::drawModelCulled(GolModelEntity* entity, GolWorldEntity_FrustumResult*) {
    N64DisplayList* dl = &this->ctx->dl[this->ctx->frame];
    dl->disableClipping();
    this->ctx->emitModel(entity, dl, 0);
}

void N64OffscreenDevice::drawModel(GolModelEntity* entity) {
    N64DisplayList* dl = &this->ctx->dl[this->ctx->frame];
    dl->disableClipping();
    this->ctx->emitModel(entity, dl, 0);
}

void N64OffscreenDevice::endScene() {
}

void N64OffscreenDevice::applyCamera() {
    this->ctx->applyCameraFor(this->unk8);
}

#ifdef NON_MATCHING
// Starts a frame on its own surface with its own camera through the render context.
void N64OffscreenDevice::beginFrame(N64OffscreenDevice_BeginArgs arg) {  // differs: arg.flags is loaded before the surface and camera
    this->ctx->waitForFreeTask();
    ((N64Camera*)this->unk8)->prepare(this->ctx->frame);
    FrustumData frustum = this->unk8->frustum;
    this->ctx->unk48 = frustum;
    this->ctx->beginSceneOnTarget(arg.flags, this->surface, this->unk8, &this->clearColor);
}
#else
INCLUDE_ASM("src/main/n64_offscreen_device", beginFrame__18N64OffscreenDeviceG28N64OffscreenDevice_BeginArgs);
#endif

void N64OffscreenDevice::setCamera(GolCameraBase* camera) {
    this->unk8 = camera;
    ((N64Camera*)camera)->bindDevice(this);
}

void N64OffscreenDevice::setClearColor(ColorRGBA* color) {
    this->clearColor = *color;
}

void N64OffscreenDevice::close() {
    this->GolSurfaceDevice::close();
    if (this->unk8 != NULL) {
        ((N64Camera*)this->unk8)->bindDevice(NULL);
        this->unk8 = NULL;
    }
    this->ctx = NULL;
    this->flags = 0;
}

void N64OffscreenDevice::attach(GolCommonDrawState* drawState, GolSurface* surface) {
    this->GolSurfaceDevice::attach(drawState, surface);
    this->ctx = (N64RenderContext*)drawState->unk1C;
    this->flags |= 0x100;
}

inline N64OffscreenDevice::N64OffscreenDevice() {
    this->ctx = NULL;
    this->clearColor.r = 0;
    this->clearColor.g = 0;
    this->clearColor.b = 0;
    this->clearColor.a = 0;
}

inline N64OffscreenDevice::~N64OffscreenDevice() {
    this->close();
}
