#include "common.h"
#include "types/unk_800B5308.h"
#include "types/camera/n64_camera.h"
#include "src/main/tu_E2C0.h"
#include "src/seg2/tu_9BBD0.h"

// GolCameraBase's setters, inlined from its header.
static inline void Camera_setPos(GolCameraBase* cam, f32* pos) {
    cam->node->vfunc18(pos);
    cam->flags |= 1;
}

static inline void Camera_setDir(GolCameraBase* cam, f32* dir, f32* up) {
    cam->node->vfunc10(dir, up);
    cam->flags |= 1;
}

#ifdef NON_MATCHING
void Unk_800B5308::vfunc60(s32 dt, s32 selected) {  // differs: float register allocation through the steering updates and the integration
    Vec3f flat;
    Vec3f fwd;
    Vec3f side;
    Vec3f up = { 0.0f, 0.0f, 1.0f };
    CameraWindow w;
    f32 vx;
    f32 vy;
    f32 vz;
    f32 fdt;
    f32 turn;

    turn = (unk1CC + unk1C4) * 0.5f;
    fdt = dt;
    unk1CC = turn;
    func_8000E884(&unk15C, &fwd, &up, turn * fdt * 0.00390625f * unk1C0);
    side.x = fwd.y * up.z - fwd.z * up.y;
    side.y = fwd.z * up.x - fwd.x * up.z;
    side.z = fwd.x * up.y - fwd.y * up.x;
    vec3_normalize(&side, &side);
    turn = (unk1D0 + unk1C8) * 0.5f;
    unk1D0 = turn;
    func_8000E884(&fwd, &unk15C, &side, turn * fdt * 0.00390625f * 0.25f);
    up.z = -1.0f;
    if (selected) {
        Camera_setDir(camera, (f32*)&unk15C, (f32*)&up);
        w.top = -1.7f;
        w.left = -2.2f;
        w.right = 2.2f;
        w.bottom = 1.7f;
        camera->vfunc5(&w);
    }

    if (unk19C > unk1BC) {
        unk19C = unk1BC;
    } else if (unk19C < -unk1BC) {
        unk19C = -unk1BC;
    }
    if (unk1A8 > unk1BC) {
        unk1A8 = unk1BC;
    } else if (unk1A8 < -unk1BC) {
        unk1A8 = -unk1BC;
    }
    if (unk1A0 > unk1BC) {
        unk1A0 = unk1BC;
    } else if (unk1A0 < -unk1BC) {
        unk1A0 = -unk1BC;
    }
    if (unk1A4 > unk1BC) {
        unk1A4 = unk1BC;
    } else if (unk1A4 < -unk1BC) {
        unk1A4 = -unk1BC;
    }

    f32 cur;
    f32 target;
    cur = unk18C;
    target = unk19C;
    if (cur < target) {
        unk18C = cur + unk1BC * 0.0078125f * fdt;
        if (unk19C < unk18C) {
            unk18C = unk19C;
        }
    } else if (target < cur) {
        unk18C = cur - unk1BC * 0.0078125f * fdt;
        if (unk18C < unk19C) {
            unk18C = unk19C;
        }
    }
    cur = unk198;
    target = unk1A8;
    if (cur < target) {
        unk198 = cur + unk1BC * 0.0078125f * fdt;
        if (unk1A8 < unk198) {
            unk198 = unk1A8;
        }
    } else if (target < cur) {
        unk198 = cur - unk1BC * 0.0078125f * fdt;
        if (unk198 < unk1A8) {
            unk198 = unk1A8;
        }
    }
    cur = unk190;
    target = unk1A0;
    if (cur < target) {
        unk190 = cur + unk1BC * 0.0078125f * fdt;
        if (unk1A0 < unk190) {
            unk190 = unk1A0;
        }
    } else if (target < cur) {
        unk190 = cur - unk1BC * 0.0078125f * fdt;
        if (unk190 < unk1A0) {
            unk190 = unk1A0;
        }
    }
    cur = unk194;
    target = unk1A4;
    if (cur < target) {
        unk194 = cur + unk1BC * 0.0078125f * fdt;
        if (unk1A4 < unk194) {
            unk194 = unk1A4;
        }
    } else if (target < cur) {
        unk194 = cur - unk1BC * 0.0078125f * fdt;
        if (unk194 < unk1A4) {
            unk194 = unk1A4;
        }
    }
    cur = unk1AC;
    target = unk1B0;
    if (cur < target) {
        unk1AC = cur + fdt * 0.00048828125f;
        if (unk1B0 < unk1AC) {
            unk1AC = unk1B0;
        }
    } else if (target < cur) {
        unk1AC = cur - fdt * 0.00048828125f;
        if (unk1AC < unk1B0) {
            unk1AC = unk1B0;
        }
    }
    cur = unk1B4;
    target = unk1B8;
    if (cur < target) {
        unk1B4 = cur + fdt * 0.00048828125f;
        if (unk1B8 < unk1B4) {
            unk1B4 = unk1B8;
        }
    } else if (target < cur) {
        unk1B4 = cur - fdt * 0.00048828125f;
        if (unk1B4 < unk1B8) {
            unk1B4 = unk1B8;
        }
    }

    vx = unk15C.x * unk18C;
    vy = unk15C.y * unk18C;
    vz = unk15C.z * unk18C;
    flat = unk15C;
    flat.z = 0.0f;
    vec2_normalize((f32*)&flat, (f32*)&flat);
    f32 fx = flat.x * unk198;
    f32 fy = flat.y * unk198;
    f32 sx = side.x * unk194;
    f32 sy = side.y * unk194;
    f32 sz = side.z * unk194;
    vx = (vx + fx + sx) * fdt;
    vy = (vy + fy + sy) * fdt;
    vz = (vz + sz - unk190) * fdt;
    unk150.x += vx;
    unk150.z += vz;
    unk150.y += vy;
    if (unk150.x > 1023.0f) {
        unk150.x = 1023.0f;
    } else if (unk150.x < -1023.0f) {
        unk150.x = -1023.0f;
    }
    if (unk150.y > 1023.0f) {
        unk150.y = 1023.0f;
    } else if (unk150.y < -1023.0f) {
        unk150.y = -1023.0f;
    }
    if (unk150.z > 1023.0f) {
        unk150.z = 1023.0f;
    } else if (unk150.z < -1023.0f) {
        unk150.z = -1023.0f;
    }
    if (selected) {
        Camera_setPos(camera, (f32*)&unk150);
    }
}
#else
INCLUDE_RODATA("src/seg2/tu_9BBD0", D_800B5290);

INCLUDE_ASM("src/seg2/tu_9BBD0", func_800D37F0);
#endif

void Unk_800B5308::vfunc61(s32 a, f32 b, f32 c, s32 d) {
    f32 prevB = unk1C4;
    f32 prevC = unk1C8;
    unk1C4 = b;
    unk1C8 = c;
    unk1CC = prevB;
    unk1D0 = prevC;
}

Unk_800B5308::~Unk_800B5308() {
    D_80127660 = NULL;
}

Unk_800B5308::Unk_800B5308() {
    D_80127660 = this;
}

void Unk_800B5308::vfunc78() {
    unk1A8 = 0.0f;
}

void Unk_800B5308::vfunc77() {
    unk1A8 = -unk1BC;
}

void Unk_800B5308::vfunc76() {
    unk1A8 = 0.0f;
}

void Unk_800B5308::vfunc75() {
    unk1A8 = unk1BC;
}

void Unk_800B5308::vfunc74() {
    unk19C = 0.0f;
}

void Unk_800B5308::vfunc73() {
    unk19C = -unk1BC;
}

void Unk_800B5308::vfunc72() {
    unk19C = 0.0f;
}

void Unk_800B5308::vfunc71() {
    unk19C = unk1BC;
}

void Unk_800B5308::vfunc70() {
    unk1A0 = 0.0f;
}

void Unk_800B5308::vfunc69() {
    unk1A0 = -unk1BC;
}

void Unk_800B5308::vfunc68() {
    unk1A0 = 0.0f;
}

void Unk_800B5308::vfunc67() {
    unk1A0 = unk1BC;
}

void Unk_800B5308::vfunc66() {
    unk1A4 = 0.0f;
}

void Unk_800B5308::vfunc65() {
    unk1A4 = -unk1BC;
}

void Unk_800B5308::vfunc64() {
    unk1A4 = 0.0f;
}

void Unk_800B5308::vfunc63() {
    unk1A4 = unk1BC;
}

Unk_800B5308* func_800D407C() {
    return D_80127660;
}

// The atlas's names for the destructor and the vtable until it has the compiler's.
asm(".globl func_800D3F64\n.set func_800D3F64, _._12Unk_800B5308\n"
    ".globl D_800B5308\n.set D_800B5308, _vt.12Unk_800B5308\n");
