#include "common.h"
#include "types/unk_8013419C.h"
#include "types/render/gol_render_device.h"
#include "types/gol_camera_base.h"
#include "types/gol_surface.h"

#ifdef NON_MATCHING
// Draws the fade: two triangles over the viewport, alpha by the time left.
void Unk_8013419C::func_80133DE0(GolRenderDevice* dev) {  // differs: the ROM passes vfunc34 a sixth argument, 0
    Unk_80033098 v[4];
    Viewport vp;
    f32 t;
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    u8 alpha;

    if (flags & 1) {
        if (camera != NULL) {
            vp = camera->viewport;
        } else {
            vp.top = 0;
            vp.left = 0;
            vp.bottom = dev->vfunc6()->unk28;
            vp.right = dev->vfunc6()->unk26;
        }
        t = (f32)(s32)remaining / (f32)(s32)duration;
        if (!(flags & 2)) {
            t = 1.0f - t;
        }
        v[0].x = x0 = vp.left;
        v[0].y = y0 = vp.top;
        v[0].z = 0.0f;
        v[0].s = 0.0f;
        v[0].t = 0.0f;
        v[0].color.r = color.r;
        v[0].color.g = color.g;
        v[0].color.b = color.b;
        v[0].color.a = alpha = (s32)(t * 255.0f);
        v[1].x = x0;
        v[1].y = y1 = vp.bottom;
        v[1].z = 0.0f;
        v[1].s = 0.0f;
        v[1].t = 1.0f;
        v[1].color.r = color.r;
        v[1].color.g = color.g;
        v[1].color.b = color.b;
        v[1].color.a = alpha;
        v[2].x = x1 = vp.right;
        v[2].y = y0;
        v[2].z = 0.0f;
        v[2].s = 1.0f;
        v[2].t = 0.0f;
        v[2].color.r = color.r;
        v[2].color.g = color.g;
        v[2].color.b = color.b;
        v[2].color.a = alpha;
        v[3].x = x1;
        v[3].y = y1;
        v[3].z = 0.0f;
        v[3].s = 1.0f;
        v[3].t = 1.0f;
        v[3].color.r = color.r;
        v[3].color.g = color.g;
        v[3].color.b = color.b;
        v[3].color.a = alpha;
        dev->vfunc46(alpha, 1);
        dev->vfunc34(&v[1], &v[0], &v[3], material);
        dev->vfunc34(&v[3], &v[0], &v[2], material);
        dev->vfunc47();
    }
}
#else
INCLUDE_ASM("src/seg3/tu_FC110", func_80133DE0);
#endif

INCLUDE_RODATA("src/seg3/tu_FC110", D_80129DE8);

static inline void stop(Unk_8013419C* fade) {
    fade->material = NULL;
    fade->camera = NULL;
    fade->remaining = 0;
    fade->duration = 0;
    fade->flags = 0;
    fade->color.r = 0;
    fade->color.g = 0;
    fade->color.b = 0;
    fade->color.a = 0;
}

// Counts the fade down; it stops on the update after it reaches zero.
void Unk_8013419C::func_80134044(u32 dt) {
    if (flags & 1) {
        if (remaining == 0) {
            if (flags & 4) {
                stop(this);
            } else {
                flags |= 4;
            }
        }
        if (remaining < dt) {
            remaining = 0;
        } else {
            remaining -= dt;
        }
    }
}

void Unk_8013419C::func_801340B8() {
    material = NULL;
    camera = NULL;
    remaining = 0;
    duration = 0;
    flags = 0;
    color.r = 0;
    color.g = 0;
    color.b = 0;
    color.a = 0;
}

void Unk_8013419C::func_801340E0(u32 duration, s32 fadeIn, GolMaterial* material, GolCameraBase* camera) {
    this->material = material;
    remaining = duration;
    this->duration = duration;
    this->camera = camera;
    flags |= 1;
    if (fadeIn) {
        flags |= 2;
    }
}

void Unk_8013419C::func_80134114() {
    material = NULL;
    camera = NULL;
    remaining = 0;
    duration = 0;
    flags = 0;
    color.r = 0;
    color.g = 0;
    color.b = 0;
    color.a = 0;
}

void Unk_8013419C::func_8013413C() {
    func_801340B8();
}

#ifdef NON_MATCHING
Unk_8013419C::~Unk_8013419C() {  // differs: matches; needs its atlas name (_._12Unk_8013419C)
    func_8013413C();
}
#else
INCLUDE_ASM("src/seg3/tu_FC110", func_80134158);
#endif

#ifdef NON_MATCHING
Unk_8013419C::Unk_8013419C() {  // differs: matches; needs its atlas name (__12Unk_8013419C)
    func_80134114();
}
#else
INCLUDE_ASM("src/seg3/tu_FC110", func_8013419C);
#endif
