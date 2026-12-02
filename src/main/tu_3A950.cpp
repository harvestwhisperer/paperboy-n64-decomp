#include "common.h"
#include "types/camera/n64_camera.h"
#include "types/render/unk_80003560.h"
#include "types/render/draw_state.h"
#include "src/main/tu_2A930.h"

void Unk_80003560::vfunc34(Unk_80033098*, Unk_80033098*, Unk_80033098*, GolMaterial*) {
}

void Unk_80003560::vfunc33() {
}

void Unk_80003560::vfunc32(void*, f32, s32, s32, s32, s32) {
}

void Unk_80003560::vfunc31(void*, f32, s32, s32, s32, s32, s32, s32, s32, s32) {
}

void Unk_80003560::vfunc30(void*, f32, Rect16970*, Rect16970*) {
}

void Unk_80003560::vfunc29(void*, f32, Rect16970*, Rect16970*, Rect16970*) {
}

void Unk_80003560::vfunc28(void*, GolFontBase*, UNK, UNK, f32, f32, UNK, UNK) {
}

void Unk_80003560::vfunc27(void*, GolFontBase*, UNK, UNK, f32, f32, UNK, UNK) {
}

void Unk_80003560::vfunc26(void*, GolFontBase*, UNK, UNK, f32, f32, UNK, UNK) {
}

GolCommonDrawState* Unk_80003560::vfunc5() {
    return this->ctx->vfunc5();
}

void Unk_80003560::vfunc4(GolSurfaceFormat* req, GolSurfaceFormat* out, s32 flag) {
    this->ctx->vfunc4(req, out, flag);
}

s32 Unk_80003560::vfunc67(s32) {
    return 1;
}

s32 Unk_80003560::vfunc66(s32) {
    return 1;
}

s32 Unk_80003560::vfunc65(s32 fmt) {
    return (u32)fmt < 8 ? 0x40 : 0x20;
}

s32 Unk_80003560::vfunc64(s32) {
    return 4;
}

s32 Unk_80003560::vfunc63(s32) {
    return 0x40;
}

s32 Unk_80003560::vfunc62(s32) {
    return 4;
}

void Unk_80003560::vfunc58(UNK arg) {
    this->ctx->vfunc58(arg);
}

void Unk_80003560::vfunc57() {
    this->ctx->vfunc57();
}

void Unk_80003560::vfunc56() {
    this->ctx->vfunc56();
}

void Unk_80003560::vfunc55() {
    this->ctx->vfunc55();
}

void Unk_80003560::vfunc54() {
    this->ctx->vfunc54();
}

void Unk_80003560::vfunc53() {
    this->ctx->vfunc53();
}

void Unk_80003560::vfunc52() {
    this->ctx->vfunc52();
}

void Unk_80003560::vfunc45(GolBillboard* billboard) {
    this->ctx->vfunc45(billboard);
}

void Unk_80003560::vfunc36(Unk_800316E4* entity) {
    this->ctx->vfunc36(entity);
}

void Unk_80003560::vfunc44(GolModelEntity* entity, GolWorldEntity_FrustumResult*) {
    Unk_8002BD80* dl = &this->ctx->dl[this->ctx->frame];
    dl->disableClipping();
    this->ctx->func_80031170(entity, dl, 0);
}

void Unk_80003560::vfunc35(GolModelEntity* entity) {
    Unk_8002BD80* dl = &this->ctx->dl[this->ctx->frame];
    dl->disableClipping();
    this->ctx->func_80031170(entity, dl, 0);
}

void Unk_80003560::vfunc60() {
}

void Unk_80003560::vfunc24() {
    this->ctx->func_80037000(this->unk8);
}

#ifdef NON_MATCHING
// Starts a frame on its own surface with its own camera through the render context.
void Unk_80003560::vfunc70(Unk_8003A0D4 arg) {  // differs: arg.flags is loaded before the surface and camera
    this->ctx->func_80036E64();
    ((N64Camera*)this->unk8)->func_8002A9C8(this->ctx->frame);
    FrustumData frustum = this->unk8->frustum;
    this->ctx->unk48 = frustum;
    this->ctx->func_80036D84(arg.flags, this->surface, this->unk8, &this->clearColor);
}
#else
INCLUDE_ASM("src/main/tu_3A950", func_8003A0D4);
#endif

void Unk_80003560::vfunc9(GolCameraBase* camera) {
    this->unk8 = camera;
    ((N64Camera*)camera)->func_8002AB80(this);
}

void Unk_80003560::vfunc8(ColorRGBA* color) {
    this->clearColor = *color;
}

void Unk_80003560::vfunc7() {
    this->Unk_800BD560::vfunc7();
    if (this->unk8 != NULL) {
        ((N64Camera*)this->unk8)->func_8002AB80(NULL);
        this->unk8 = NULL;
    }
    this->ctx = NULL;
    this->flags = 0;
}

void Unk_80003560::vfunc69(GolCommonDrawState* drawState, GolSurface* surface) {
    this->Unk_800BD560::vfunc69(drawState, surface);
    this->ctx = (N64RenderContext*)drawState->unk1C;
    this->flags |= 0x100;
}

inline Unk_80003560::Unk_80003560() {
    this->ctx = NULL;
    this->clearColor.r = 0;
    this->clearColor.g = 0;
    this->clearColor.b = 0;
    this->clearColor.a = 0;
}

inline Unk_80003560::~Unk_80003560() {
    this->vfunc7();
}
