#include "common.h"
#include "types/unk_800B4B20.h"
#include "types/camera/n64_camera.h"
#include "types/game.h"
#include "src/seg2/tu_984C0.h"
#include "src/seg2/tu_9C470.h"
#include "ultra_gu.h"

static inline void Vec3f_scale(Vec3f* out, Vec3f* v, f32 s) {
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static inline void Vec3f_add(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Vec3f_zero(Vec3f* v) {
    v->x = v->y = v->z = 0.0f;
}

#ifdef NON_MATCHING
void Unk_800B4B20::func_800D00E0(s32 dt) {  // differs: register allocation in the series loop; the blends write their temporaries through a pointer
    f32 t;
    f32 s;
    Vec3f a;
    Vec3f b;
    f32 x = dt * 0.001f;

    if (100.0f <= unk1D8) {
        t = 0.0f;
    } else {
        f32 term = -(x * unk1D8);
        f32 k = term;
        t = term + 1.0f;
        for (s32 i = 2; i < 32; i++) {
            term = term * k * (f32)(1.0 / i);
            t += term;
            f32 abs = term;
            if (term < 0.0f) {
                abs = -abs;
            }
            if (abs < 0.015625f) {
                break;
            }
        }
    }

    unk150 = pos;
    Vec3f_scale(&a, &unk150, t);
    s = 1.0f - t;
    Vec3f_scale(&b, &unk174, s);
    Vec3f_add(&unk150, &a, &b);
    Unk_800B8BC8::vfunc32(&unk150, 1);
    vfunc30(&unk15C, &unk168);
    Vec3f_scale(&a, &unk15C, t);
    Vec3f_scale(&b, &unk180, s);
    Vec3f_add(&unk15C, &a, &b);
    vfunc31(&unk15C, &unk168);
}
#else
INCLUDE_ASM("src/seg2/tu_984C0", func_800D00E0);
#endif

INCLUDE_RODATA("src/seg2/tu_984C0", D_800B4B20);

void Unk_800B4B20::func_800D0338(f32 value) {
    unk1D8 = value;
}

#ifdef NON_MATCHING
void Unk_800B4B20::func_800D0340(Vec3f* out) {  // differs: float register allocation
    Vec3f p;
    Vec3f dir;
    Vec3f up;
    Vec3f d;
    f32 a = unk1DC * 0.008726646f;
    p = pos;
    vfunc30(&dir, &up);
    f32 c = __cosf(a);
    f32 k = camera->farClip / (c * c) * 0.5f;
    Vec3f_scale(&d, &dir, k);
    Vec3f_add(out, &p, &d);
}
#else
INCLUDE_ASM("src/seg2/tu_984C0", func_800D0340);
#endif

#ifdef NON_MATCHING
void Unk_800B4B20::func_800D0430(f32 angle) {  // differs: float register allocation
    GameSubContext* game = D_8006AB10;
    CameraWindow w;
    f32 hw;
    f32 h;
    unk1DC = angle;
    h = game->unkBC * __sinf(angle * 0.008726646f);
    hw = h * 4.0f * 0.33333334f;
    w.bottom = h;
    w.top = -h;
    w.left = -hw;
    w.right = hw;
    if (camera != NULL) {
        camera->vfunc5(&w);
    }
}
#else
INCLUDE_ASM("src/seg2/tu_984C0", func_800D0430);
#endif

void Unk_800B4B20::func_800D04D0(f32* point, f32* out) {
    camera->vfunc9(point, out);
}

f32 func_800D0500(f32 a, f32 b, f32 c) {
    return a * b * c;
}

void Unk_800B4B20::func_800D0514(Vec3f* v) {
    unk180 = *v;
}

void Unk_800B4B20::func_800D0534(Vec3f* out) {
    *out = unk180;
}

void Unk_800B4B20::func_800D0554(Vec3f* v) {
    unk174 = *v;
}

void Unk_800B4B20::func_800D0574(Vec3f* out) {
    *out = unk174;
}

void Unk_800B4B20::func_800D0594(Mat3f* out) {
    Vec3f* up = &unk168;
    Vec3f* fwd = &unk15C;
    Vec3f side;
    side.x = up->y * fwd->z - up->z * fwd->y;
    side.y = up->z * unk15C.x - unk168.x * fwd->z;
    side.z = unk168.x * fwd->y - up->y * unk15C.x;
    out->m[0][0] = side.x;
    out->m[0][1] = side.y;
    out->m[0][2] = side.z;
    out->m[1][0] = -unk168.x;
    out->m[1][1] = -unk168.y;
    out->m[1][2] = -unk168.z;
    out->m[2][0] = unk15C.x;
    out->m[2][1] = unk15C.y;
    out->m[2][2] = unk15C.z;
}

void Unk_800B4B20::func_800D0658(Vec3f* out) {
    *out = unk168;
}

void Unk_800B4B20::func_800D0678(Vec3f* out) {
    *out = unk15C;
}

void Unk_800B4B20::func_800D0698() {
    unk1BC -= 0.00390625f;
    if (unk1BC < 0.00390625f) {
        unk1BC = 0.00390625f;
    }
}

void Unk_800B4B20::func_800D06C4() {
    unk1BC += 0.00390625f;
    if (unk19C > 0.0f) {
        unk19C = unk1BC;
    } else if (unk19C < 0.0f) {
        unk19C = -unk1BC;
    }
    if (unk1A8 > 0.0f) {
        unk1A8 = unk1BC;
    } else if (unk1A8 < 0.0f) {
        unk1A8 = -unk1BC;
    }
    if (unk1A0 > 0.0f) {
        unk1A0 = unk1BC;
    } else if (unk1A0 < 0.0f) {
        unk1A0 = -unk1BC;
    }
    if (unk1A4 > 0.0f) {
        unk1A4 = unk1BC;
    } else if (unk1A4 < 0.0f) {
        unk1A4 = -unk1BC;
    }
}

void Unk_800B4B20::func_800D07CC() {
    unk18C = 0;
    unk190 = 0;
    unk194 = 0;
    unk198 = 0;
    unk1AC = 0;
    unk1B4 = 0;
    unk19C = 0;
    unk1A0 = 0;
    unk1A4 = 0;
    unk1A8 = 0;
    unk1B0 = 0;
    unk1B8 = 0;
    unk1CC = 0;
    unk1D0 = 0;
    unk1C4 = 0;
    unk1C8 = 0;
    unk174.x = 0;
    unk174.y = 0;
    unk174.z = 0;
    unk180.x = 0;
    unk180.y = 0;
    unk180.z = 0;
    unk1C0 = 0.25f;
    unk1BC = 0.015625f;
}

void Unk_800B4B20::vfunc62(GolCameraBase* cam) {
    camera = cam;
}

void Unk_800B4B20::vfunc24() {
    Unk_800B9300::vfunc24();
}

void Unk_800B4B20::vfunc61(s32 a, f32 b, f32 c, s32 d) {
}

void Unk_800B4B20::vfunc60(s32 dt, s32 b) {
}

void Unk_800B4B20::vfunc57() {
    Vec3f v;
    Unk_800B9300::vfunc57();
    GolCameraBase* cam = D_80127670->unk8;
    cam->node->vfunc17((f32*)&v);
    unk150.x = v.x;
    unk150.y = v.y;
    unk150.z = v.z;
    unk15C.x = -1.0f;
    unk15C.y = 0;
    unk15C.z = 0;
    unk168.x = 0;
    unk168.y = 0;
    unk168.z = -1.0f;
    vfunc62(cam);
    func_800D07CC();
}

Unk_800B4B20::~Unk_800B4B20() {
}

Unk_800B4B20::Unk_800B4B20() {
    camera = NULL;
    unk18C = 0;
    unk190 = 0;
    unk194 = 0;
    unk198 = 0;
    unk19C = 0;
    unk1A0 = 0;
    unk1A4 = 0;
    unk1A8 = 0;
    unk1AC = 0;
    unk1B0 = 0;
    unk1B4 = 0;
    unk1B8 = 0;
    unk1BC = 0;
    unk1C0 = 0;
    unk1C4 = 0;
    unk1C8 = 0;
    unk1CC = 0;
    unk1D0 = 0;
    unk1D4 = 0;
    Vec3f_zero(&unk150);
    unk15C.x = -1.0f;
    unk15C.y = 0;
    unk15C.z = 0;
    unk168.x = 0;
    unk168.y = 0;
    unk168.z = -1.0f;
    Vec3f_zero(&unk174);
    Vec3f_zero(&unk180);
    unk1D8 = 100.0f;
}

f32 Unk_800B4B20::func_800D0A24() {
    return unk1D8;
}

void Unk_800B4B20::func_800D0A30(Vec3f* v) {
    unk15C = *v;
}

void Unk_800B4B20::func_800D0A50(Vec3f* v) {
    unk150 = *v;
}

void Unk_800B4B20::vfunc78() {
}

void Unk_800B4B20::vfunc77() {
}

void Unk_800B4B20::vfunc76() {
}

void Unk_800B4B20::vfunc75() {
}

void Unk_800B4B20::vfunc74() {
}

void Unk_800B4B20::vfunc73() {
}

void Unk_800B4B20::vfunc72() {
}

void Unk_800B4B20::vfunc71() {
}

void Unk_800B4B20::vfunc70() {
}

void Unk_800B4B20::vfunc69() {
}

void Unk_800B4B20::vfunc68() {
}

void Unk_800B4B20::vfunc67() {
}

void Unk_800B4B20::vfunc66() {
}

void Unk_800B4B20::vfunc65() {
}

void Unk_800B4B20::vfunc64() {
}

void Unk_800B4B20::vfunc63() {
}

void Unk_800B4B20::func_800D0AF0() {
}

void Unk_800B4B20::func_800D0AF8() {
}

void Unk_800B4B20::func_800D0B00() {
    unk1B8 = 0.0f;
}

void Unk_800B4B20::func_800D0B08() {
    unk1B8 = 0.01f;
}

void Unk_800B4B20::func_800D0B18() {
    unk1B8 = 0.0f;
}

void Unk_800B4B20::func_800D0B20() {
    unk1B8 = -0.01f;
}

void Unk_800B4B20::func_800D0B30() {
    unk1B0 = 0.0f;
}

void Unk_800B4B20::func_800D0B38() {
    unk1B0 = -0.01f;
}

void Unk_800B4B20::func_800D0B48() {
    unk1B0 = 0.0f;
}

void Unk_800B4B20::func_800D0B50() {
    unk1B0 = 0.01f;
}

GolCameraBase* Unk_800B4B20::func_800D0B60() {
    return camera;
}

// The atlas's names for the constructor, the destructor and the vtable, and the compiler's for the
// base class's destructor, until the atlas has the compiler's.
asm(".globl func_800D0920\n.set func_800D0920, _._12Unk_800B4B20\n"
    ".globl func_800D0944\n.set func_800D0944, __12Unk_800B4B20\n"
    ".set _vt.12Unk_800B4B20, D_800B4B20\n"
    ".set _._12Unk_800B9300, func_80101DDC\n");
