#include "common.h"
#include "types/free_camera.h"
#include "types/camera/n64_camera.h"
#include "src/main/math.h"
#include "src/seg2/free_camera.h"

FreeCamera* gFreeCamera = NULL;

// GolCameraBase's setters, inlined from its header.
static inline void Camera_setPos(GolCameraBase* cam, f32* pos) {
    cam->node->setPosition(pos);
    cam->flags |= 1;
}

static inline void Camera_setDir(GolCameraBase* cam, f32* dir, f32* up) {
    cam->node->setForwardUp(dir, up);
    cam->flags |= 1;
}

FreeCamera* FreeCamera_GetInstance() {
    return gFreeCamera;
}

void FreeCamera::strafePlus() {
    unk1A4 = unk1BC;
}

void FreeCamera::strafePlusOff() {
    unk1A4 = 0.0f;
}

void FreeCamera::strafeMinus() {
    unk1A4 = -unk1BC;
}

void FreeCamera::strafeMinusOff() {
    unk1A4 = 0.0f;
}

void FreeCamera::liftPlus() {
    unk1A0 = unk1BC;
}

void FreeCamera::liftPlusOff() {
    unk1A0 = 0.0f;
}

void FreeCamera::liftMinus() {
    unk1A0 = -unk1BC;
}

void FreeCamera::liftMinusOff() {
    unk1A0 = 0.0f;
}

void FreeCamera::advancePlus() {
    unk19C = unk1BC;
}

void FreeCamera::advancePlusOff() {
    unk19C = 0.0f;
}

void FreeCamera::advanceMinus() {
    unk19C = -unk1BC;
}

void FreeCamera::advanceMinusOff() {
    unk19C = 0.0f;
}

void FreeCamera::glidePlus() {
    unk1A8 = unk1BC;
}

void FreeCamera::glidePlusOff() {
    unk1A8 = 0.0f;
}

void FreeCamera::glideMinus() {
    unk1A8 = -unk1BC;
}

void FreeCamera::glideMinusOff() {
    unk1A8 = 0.0f;
}

FreeCamera::FreeCamera() {
    gFreeCamera = this;
}

FreeCamera::~FreeCamera() {
    gFreeCamera = NULL;
}

void FreeCamera::setTurnInput(s32 a, f32 b, f32 c, s32 d) {
    f32 prevB = unk1C4;
    f32 prevC = unk1C8;
    unk1C4 = b;
    unk1C8 = c;
    unk1CC = prevB;
    unk1D0 = prevC;
}

// Turns the view by the two smoothed inputs, moves the six rates toward their goals and the position by them;
// `selected`: the rig shows this camera, so it gets the result.
void FreeCamera::updateCamera(s32 dt, s32 selected) {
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

    turn = unk1CC;
    turn += unk1C4;
    turn *= 0.5f;
    fdt = dt;
    unk1CC = turn;
    vec3_rotate_axis_angle(&unk15C, &fwd, &up, turn * fdt * 0.00390625f * unk1C0);
    side.x = fwd.y * up.z - fwd.z * up.y;
    side.y = fwd.z * up.x - fwd.x * up.z;
    side.z = fwd.x * up.y - fwd.y * up.x;
    vec3_normalize(&side, &side);
    turn = unk1D0;
    turn += unk1C8;
    turn *= 0.5f;
    unk1D0 = turn;
    vec3_rotate_axis_angle(&fwd, &unk15C, &side, turn * fdt * 0.00390625f * 0.25f);
    up.z = -1.0f;
    if (selected) {
        Camera_setDir(camera, (f32*)&unk15C, (f32*)&up);
        w.top = -1.7f;
        w.left = -2.2f;
        w.right = 2.2f;
        w.bottom = 1.7f;
        camera->setWindow(&w);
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
    f32 rate;
    f32 goal;
    rate = unk1AC;
    goal = unk1B0;
    if (rate < goal) {
        unk1AC = rate + fdt * 0.00048828125f;
        if (unk1B0 < unk1AC) {
            unk1AC = unk1B0;
        }
    } else if (goal < rate) {
        unk1AC = rate - fdt * 0.00048828125f;
        if (unk1AC < unk1B0) {
            unk1AC = unk1B0;
        }
    }
    rate = unk1B4;
    goal = unk1B8;
    if (rate < goal) {
        unk1B4 = rate + fdt * 0.00048828125f;
        if (unk1B8 < unk1B4) {
            unk1B4 = unk1B8;
        }
    } else if (goal < rate) {
        unk1B4 = rate - fdt * 0.00048828125f;
        if (unk1B4 < unk1B8) {
            unk1B4 = unk1B8;
        }
    }

    vx = unk15C.x * unk18C;
    vy = unk15C.y * unk18C;
    vz = unk15C.z * unk18C;
    flat = unk15C;
    flat.z = 0.0f;
    vec3_normalize(&flat, &flat);
    f32 fx = flat.x;
    fx *= unk198;
    f32 fy = flat.y;
    fy *= unk198;
    f32 sx = side.x;
    sx *= unk194;
    f32 sy = side.y;
    sy *= unk194;
    f32 sz = side.z;
    sz *= unk194;
    vx += fx;
    vx += sx;
    vx *= fdt;
    vy += fy;
    vy += sy;
    vy *= fdt;
    vz += sz;
    vz -= unk190;
    vz *= fdt;
    unk150.x += vx;
    unk150.y += vy;
    unk150.z += vz;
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
