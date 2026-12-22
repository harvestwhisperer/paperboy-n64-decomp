#include "common.h"
#include "types/free_camera.h"
#include "types/camera/n64_camera.h"
#include "src/main/math.h"
#include "src/seg2/free_camera.h"

FreeCamera* gFreeCamera = NULL;

// GolCameraBase's setters, inlined from its header.
static inline void Camera_setPos(GolCameraBase* cam, f32* pos) {
    cam->node->setPosition(pos);
    cam->flags |= CAMERA_VIEW_DIRTY;
}

static inline void Camera_setDir(GolCameraBase* cam, f32* dir, f32* up) {
    cam->node->setForwardUp(dir, up);
    cam->flags |= CAMERA_VIEW_DIRTY;
}

FreeCamera* FreeCamera_GetInstance() {
    return gFreeCamera;
}

void FreeCamera::strafePlus() {
    strafeGoal = moveSpeed;
}

void FreeCamera::strafePlusOff() {
    strafeGoal = 0.0f;
}

void FreeCamera::strafeMinus() {
    strafeGoal = -moveSpeed;
}

void FreeCamera::strafeMinusOff() {
    strafeGoal = 0.0f;
}

void FreeCamera::liftPlus() {
    liftGoal = moveSpeed;
}

void FreeCamera::liftPlusOff() {
    liftGoal = 0.0f;
}

void FreeCamera::liftMinus() {
    liftGoal = -moveSpeed;
}

void FreeCamera::liftMinusOff() {
    liftGoal = 0.0f;
}

void FreeCamera::advancePlus() {
    advanceGoal = moveSpeed;
}

void FreeCamera::advancePlusOff() {
    advanceGoal = 0.0f;
}

void FreeCamera::advanceMinus() {
    advanceGoal = -moveSpeed;
}

void FreeCamera::advanceMinusOff() {
    advanceGoal = 0.0f;
}

void FreeCamera::glidePlus() {
    glideGoal = moveSpeed;
}

void FreeCamera::glidePlusOff() {
    glideGoal = 0.0f;
}

void FreeCamera::glideMinus() {
    glideGoal = -moveSpeed;
}

void FreeCamera::glideMinusOff() {
    glideGoal = 0.0f;
}

FreeCamera::FreeCamera() {
    gFreeCamera = this;
}

FreeCamera::~FreeCamera() {
    gFreeCamera = NULL;
}

void FreeCamera::setTurnInput(s32 a, f32 b, f32 c, s32 d) {
    f32 prevB = turnX;
    f32 prevC = turnY;
    turnX = b;
    turnY = c;
    smoothTurnX = prevB;
    smoothTurnY = prevC;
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

    turn = smoothTurnX;
    turn += turnX;
    turn *= 0.5f;
    fdt = dt;
    smoothTurnX = turn;
    vec3_rotate_axis_angle(&viewForward, &fwd, &up, turn * fdt * 0.00390625f * turnScale);
    side.x = fwd.y * up.z - fwd.z * up.y;
    side.y = fwd.z * up.x - fwd.x * up.z;
    side.z = fwd.x * up.y - fwd.y * up.x;
    vec3_normalize(&side, &side);
    turn = smoothTurnY;
    turn += turnY;
    turn *= 0.5f;
    smoothTurnY = turn;
    vec3_rotate_axis_angle(&fwd, &viewForward, &side, turn * fdt * 0.00390625f * 0.25f);
    up.z = -1.0f;
    if (selected) {
        Camera_setDir(camera, (f32*)&viewForward, (f32*)&up);
        w.top = -1.7f;
        w.left = -2.2f;
        w.right = 2.2f;
        w.bottom = 1.7f;
        camera->setWindow(&w);
    }

    if (advanceGoal > moveSpeed) {
        advanceGoal = moveSpeed;
    } else if (advanceGoal < -moveSpeed) {
        advanceGoal = -moveSpeed;
    }
    if (glideGoal > moveSpeed) {
        glideGoal = moveSpeed;
    } else if (glideGoal < -moveSpeed) {
        glideGoal = -moveSpeed;
    }
    if (liftGoal > moveSpeed) {
        liftGoal = moveSpeed;
    } else if (liftGoal < -moveSpeed) {
        liftGoal = -moveSpeed;
    }
    if (strafeGoal > moveSpeed) {
        strafeGoal = moveSpeed;
    } else if (strafeGoal < -moveSpeed) {
        strafeGoal = -moveSpeed;
    }

    f32 cur;
    f32 target;
    cur = advanceSpeed;
    target = advanceGoal;
    if (cur < target) {
        advanceSpeed = cur + moveSpeed * 0.0078125f * fdt;
        if (advanceGoal < advanceSpeed) {
            advanceSpeed = advanceGoal;
        }
    } else if (target < cur) {
        advanceSpeed = cur - moveSpeed * 0.0078125f * fdt;
        if (advanceSpeed < advanceGoal) {
            advanceSpeed = advanceGoal;
        }
    }
    cur = glideSpeed;
    target = glideGoal;
    if (cur < target) {
        glideSpeed = cur + moveSpeed * 0.0078125f * fdt;
        if (glideGoal < glideSpeed) {
            glideSpeed = glideGoal;
        }
    } else if (target < cur) {
        glideSpeed = cur - moveSpeed * 0.0078125f * fdt;
        if (glideSpeed < glideGoal) {
            glideSpeed = glideGoal;
        }
    }
    cur = liftSpeed;
    target = liftGoal;
    if (cur < target) {
        liftSpeed = cur + moveSpeed * 0.0078125f * fdt;
        if (liftGoal < liftSpeed) {
            liftSpeed = liftGoal;
        }
    } else if (target < cur) {
        liftSpeed = cur - moveSpeed * 0.0078125f * fdt;
        if (liftSpeed < liftGoal) {
            liftSpeed = liftGoal;
        }
    }
    cur = strafeSpeed;
    target = strafeGoal;
    if (cur < target) {
        strafeSpeed = cur + moveSpeed * 0.0078125f * fdt;
        if (strafeGoal < strafeSpeed) {
            strafeSpeed = strafeGoal;
        }
    } else if (target < cur) {
        strafeSpeed = cur - moveSpeed * 0.0078125f * fdt;
        if (strafeSpeed < strafeGoal) {
            strafeSpeed = strafeGoal;
        }
    }
    f32 rate;
    f32 goal;
    rate = yawRate;
    goal = yawGoal;
    if (rate < goal) {
        yawRate = rate + fdt * 0.00048828125f;
        if (yawGoal < yawRate) {
            yawRate = yawGoal;
        }
    } else if (goal < rate) {
        yawRate = rate - fdt * 0.00048828125f;
        if (yawRate < yawGoal) {
            yawRate = yawGoal;
        }
    }
    rate = pitchRate;
    goal = pitchGoal;
    if (rate < goal) {
        pitchRate = rate + fdt * 0.00048828125f;
        if (pitchGoal < pitchRate) {
            pitchRate = pitchGoal;
        }
    } else if (goal < rate) {
        pitchRate = rate - fdt * 0.00048828125f;
        if (pitchRate < pitchGoal) {
            pitchRate = pitchGoal;
        }
    }

    vx = viewForward.x * advanceSpeed;
    vy = viewForward.y * advanceSpeed;
    vz = viewForward.z * advanceSpeed;
    flat = viewForward;
    flat.z = 0.0f;
    vec3_normalize(&flat, &flat);
    f32 fx = flat.x;
    fx *= glideSpeed;
    f32 fy = flat.y;
    fy *= glideSpeed;
    f32 sx = side.x;
    sx *= strafeSpeed;
    f32 sy = side.y;
    sy *= strafeSpeed;
    f32 sz = side.z;
    sz *= strafeSpeed;
    vx += fx;
    vx += sx;
    vx *= fdt;
    vy += fy;
    vy += sy;
    vy *= fdt;
    vz += sz;
    vz -= liftSpeed;
    vz *= fdt;
    smoothedPos.x += vx;
    smoothedPos.y += vy;
    smoothedPos.z += vz;
    if (smoothedPos.x > 1023.0f) {
        smoothedPos.x = 1023.0f;
    } else if (smoothedPos.x < -1023.0f) {
        smoothedPos.x = -1023.0f;
    }
    if (smoothedPos.y > 1023.0f) {
        smoothedPos.y = 1023.0f;
    } else if (smoothedPos.y < -1023.0f) {
        smoothedPos.y = -1023.0f;
    }
    if (smoothedPos.z > 1023.0f) {
        smoothedPos.z = 1023.0f;
    } else if (smoothedPos.z < -1023.0f) {
        smoothedPos.z = -1023.0f;
    }
    if (selected) {
        Camera_setPos(camera, (f32*)&smoothedPos);
    }
}
