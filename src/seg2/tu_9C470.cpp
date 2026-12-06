#include "common.h"
#include "types/unk_800D4674.h"
#include "types/unk_800B4B20.h"
#include "types/app.h"
#include "types/camera/n64_camera.h"
#include "types/render/gol_render_device.h"
#include "types/gol_surface.h"
#include "types/unk_800B46D8.h"
#include "types/game.h"
#include "src/main/tu_8660.h"
#include "src/seg2/tu_90C10.h"
#include "src/seg2/tu_9C470.h"
#include "ultra_gu.h"

// GolCameraBase's setters, inlined from its header.
static inline void Camera_setPos(GolCameraBase* cam, f32* pos) {
    cam->node->vfunc18(pos);
    cam->flags |= 1;
}

static inline void Camera_setDir(GolCameraBase* cam, f32* dir, f32* up) {
    cam->node->vfunc10(dir, up);
    cam->flags |= 1;
}

static inline void Camera_setFov(GolCameraBase* cam, f32 value) {
    cam->fov = value;
    cam->flags |= 2;
}

static inline void Camera_setNear(GolCameraBase* cam, f32 value) {
    cam->nearClip = value;
    cam->flags |= 2;
}

static inline void Camera_setFar(GolCameraBase* cam, f32 value) {
    cam->farClip = value;
    cam->flags |= 2;
}

#ifdef NON_MATCHING
void Unk_800D4674::func_800D4090() {  // differs: float registers of the window; the viewport's top store is scheduled before the first call
    GameContext* game = D_8006AB04;
    Vec3f pos;
    Vec3f dir;
    Vec3f up;
    CameraWindow w;
    Viewport vp;

    factory = game->unk48->unk6C;
    device = D_801272D0->device;
    GameSubContext* sub = &game->unk54;
    unk18.x = unk18.y = unk18.z = 30.0f;
    unk24.x = 1.0f;
    unk24.y = 0.0f;
    unk24.z = 0.0f;
    unk30.x = 0.0f;
    unk30.y = 0.0f;
    unk30.z = -1.0f;

    unkC = factory->vfunc8();
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 32.0f;
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = -1.0f;
    up.x = 0.0f;
    up.y = -1.0f;
    up.z = 0.0f;
    Camera_setPos(unkC, (f32*)&pos);
    Camera_setDir(unkC, (f32*)&dir, (f32*)&up);
    Camera_setFov(unkC, 60.0f);
    Camera_setNear(unkC, 5.0f);
    Camera_setFar(unkC, 900.0f);

    unk8 = factory->vfunc8();
    Camera_setNear(unk8, sub->unkBC);
    Camera_setFar(unk8, sub->unkC0);
    Camera_setPos(unk8, (f32*)&unk18);
    Camera_setDir(unk8, (f32*)&unk24, (f32*)&unk30);

    f32 hw;
    f32 h;
    h = sub->unkBC * __sinf(sub->unkB8 * 0.008726646f);
    hw = h * 4.0f * 0.33333334f;
    w.bottom = h;
    w.top = -h;
    w.left = -hw;
    w.right = hw;
    unk8->vfunc5(&w);

    w.left = -2.0f;
    w.top = -1.5f;
    w.right = 2.0f;
    w.bottom = 1.5f;
    Camera_setNear(unkC, sub->unkBC);
    Camera_setFar(unkC, sub->unkC0);
    unkC->vfunc5(&w);

    vp.left = 0;
    vp.top = 0;
    vp.right = device->vfunc6()->unk26;
    vp.bottom = device->vfunc6()->unk28;
    device->vfunc9(unkC);
    device->vfunc9(unk8);

    unk3C = 0;
    for (s32 i = 0; i < 2; i++) {
        unk10[i] = NULL;
    }
}
#else
INCLUDE_ASM("src/seg2/tu_9C470", func_800D4090);

INCLUDE_RODATA("src/seg2/tu_9C470", D_800B55B4);
#endif

void Unk_800D4674::func_800D4450(f32* point, f32* out) {
    unk10[unk3C]->func_800D04D0(point, out);
}

void Unk_800D4674::func_800D447C(Mat3f* out) {
    unk10[unk3C]->func_800D0594(out);
}

void Unk_800D4674::func_800D44A8(Vec3f* out) {
    unk10[unk3C]->func_800D0658(out);
}

void Unk_800D4674::func_800D44D4(Vec3f* out) {
    unk10[unk3C]->func_800D0678(out);
}

void Unk_800D4674::func_800D4500(s32 i, Unk_800B4B20* obj) {
    unk10[i] = obj;
    if (unk10[unk3C] == NULL) {
        unk3C = i;
    }
}

void Unk_800D4674::func_800D452C(s32 i) {
    if (unk10[i] != NULL) {
        unk3C = i;
        unk10[i]->func_800D07CC();
    }
}

void Unk_800D4674::func_800D4564() {
    factory->vfunc21(unk8);
    factory->vfunc21(unkC);
    unk8 = NULL;
    unkC = NULL;
    factory = NULL;
}

void Unk_800D4674::func_800D45C8(s32 dt) {
    for (s32 i = 0; i < 2; i++) {
        if (unk10[i] != NULL) {
            unk10[i]->vfunc60(dt, unk3C == i);
        }
    }
}

Unk_800D4674::~Unk_800D4674() {
    D_80127670 = NULL;
}

Unk_800D4674::Unk_800D4674() {
    D_80127670 = this;
}

// The atlas's name for the destructor until it has the compiler's.
asm(".globl func_800D4648\n.set func_800D4648, _._12Unk_800D4674\n");
