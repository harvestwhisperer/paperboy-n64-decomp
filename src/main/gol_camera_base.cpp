#include "common.h"
#include "types/scene/n64_skeleton.h"
#include "types/gol_model_entity.h"
#include "types/gol_camera_base.h"
#include "src/main/frustum.h"
#include "src/main/math.h"
#include "ultra_gu.h"

void GolCameraBase::buildFrustum(f32* out) {
    f32 dir[3];
    f32 e0[3];
    f32 e1[3];
    f32 norm[3];

    this->node->getPosition(out);

    f32 angle = this->fov * 0.008726646f;
    f32 tanA = __sinf(angle) / __cosf(angle);

    f32 farH = tanA * this->farClip;
    f32 farW = this->aspect * farH;
    this->farHalfHeight = farH;
    this->farHalfWidth = farW;

    dir[0] = -farW;
    dir[1] = -this->farHalfHeight;
    dir[2] = this->farClip;
    this->node->transformPoint(dir, out + 3);

    dir[1] = this->farHalfHeight;
    f32* c9 = out + 9;
    this->node->transformPoint(dir, c9);

    dir[0] = this->farHalfWidth;
    dir[1] = -this->farHalfHeight;
    this->node->transformPoint(dir, out + 6);

    dir[1] = this->farHalfHeight;
    this->node->transformPoint(dir, out + 12);

    f32 nearH = tanA * this->nearClip;
    f32 nearW = this->aspect * nearH;
    this->nearHalfHeight = nearH;
    this->nearHalfWidth = nearW;

    dir[0] = -nearW;
    dir[1] = -this->nearHalfHeight;
    dir[2] = this->nearClip;
    f32* c15 = out + 15;
    this->node->transformPoint(dir, c15);

    dir[1] = this->nearHalfHeight;
    f32* c21 = out + 21;
    this->node->transformPoint(dir, c21);

    dir[0] = this->nearHalfWidth;
    dir[1] = -this->nearHalfHeight;
    f32* c18 = out + 18;
    this->node->transformPoint(dir, c18);

    dir[1] = this->nearHalfHeight;
    this->node->transformPoint(dir, out + 24);

    e0[0] = out[3] - out[15];
    e0[1] = out[4] - out[16];
    e0[2] = out[5] - out[17];
    e1[0] = out[21] - out[15];
    e1[1] = out[22] - out[16];
    e1[2] = out[23] - out[17];
    norm[0] = e1[1] * e0[2] - e1[2] * e0[1];
    norm[1] = e1[2] * e0[0] - e1[0] * e0[2];
    norm[2] = e1[0] * e0[1] - e1[1] * e0[0];
    vec3_normalize((Vec3f*)norm, (Vec3f*)norm);
    out[27] = norm[0];
    out[28] = norm[1];
    out[29] = norm[2];
    {
        f32* p = &out[27];
        out[30] = -(p[0] * c15[0] + p[1] * c15[1] + p[2] * c15[2]);
    }

    e0[0] = out[6] - out[18];
    e0[1] = out[7] - out[19];
    e0[2] = out[8] - out[20];
    e1[0] = out[24] - out[18];
    e1[1] = out[25] - out[19];
    e1[2] = out[26] - out[20];
    norm[0] = e0[1] * e1[2] - e0[2] * e1[1];
    norm[1] = e0[2] * e1[0] - e0[0] * e1[2];
    norm[2] = e0[0] * e1[1] - e0[1] * e1[0];
    vec3_normalize((Vec3f*)norm, (Vec3f*)norm);
    out[31] = norm[0];
    out[32] = norm[1];
    out[33] = norm[2];
    {
        f32* p = &out[31];
        out[34] = -(p[0] * c18[0] + p[1] * c18[1] + p[2] * c18[2]);
    }

    e0[0] = out[9] - out[21];
    e0[1] = out[10] - out[22];
    e0[2] = out[11] - out[23];
    e1[0] = out[24] - out[21];
    e1[1] = out[25] - out[22];
    e1[2] = out[26] - out[23];
    norm[0] = e1[1] * e0[2] - e1[2] * e0[1];
    norm[1] = e1[2] * e0[0] - e1[0] * e0[2];
    norm[2] = e1[0] * e0[1] - e1[1] * e0[0];
    vec3_normalize((Vec3f*)norm, (Vec3f*)norm);
    out[35] = norm[0];
    out[36] = norm[1];
    out[37] = norm[2];
    {
        f32* p = &out[35];
        out[38] = -(p[0] * c21[0] + p[1] * c21[1] + p[2] * c21[2]);
    }

    e0[0] = out[3] - out[15];
    e0[1] = out[4] - out[16];
    e0[2] = out[5] - out[17];
    e1[0] = out[18] - out[15];
    e1[1] = out[19] - out[16];
    e1[2] = out[20] - out[17];
    norm[0] = e0[1] * e1[2] - e0[2] * e1[1];
    norm[1] = e0[2] * e1[0] - e0[0] * e1[2];
    norm[2] = e0[0] * e1[1] - e0[1] * e1[0];
    vec3_normalize((Vec3f*)norm, (Vec3f*)norm);
    out[39] = norm[0];
    out[40] = norm[1];
    out[41] = norm[2];
    {
        f32* p = &out[39];
        out[42] = -(p[0] * c15[0] + p[1] * c15[1] + p[2] * c15[2]);
    }

    this->node->getForward(norm);
    out[47] = norm[0];
    out[48] = norm[1];
    out[49] = norm[2];
    {
        f32* p = &out[47];
        out[50] = -(p[0] * c15[0] + p[1] * c15[1] + p[2] * c15[2]);
    }
    out[43] = -norm[0];
    out[44] = -norm[1];
    out[45] = -norm[2];
    out[46] = norm[0] * c9[0] + norm[1] * c9[1] + norm[2] * c9[2];
}

void GolCameraBase::buildWindowFrustum(f32* out) {
    f32 dir[3];
    f32 e0[3];
    f32 e1[3];
    f32 norm[3];
    f32 farExt[4];

    this->node->getPosition(out);

    f32 ratio = this->farClip / this->nearClip;
    farExt[0] = this->window.left * ratio;
    farExt[2] = this->window.right * ratio;
    farExt[1] = this->window.top * ratio;
    farExt[3] = this->window.bottom * ratio;
    this->farHalfHeight = farExt[3] - farExt[1];
    this->farHalfWidth = farExt[2] - farExt[0];

    dir[0] = farExt[0];
    dir[1] = farExt[1];
    dir[2] = this->farClip;
    this->node->transformPoint(dir, out + 3);

    dir[1] = farExt[3];
    f32* c9 = out + 9;
    this->node->transformPoint(dir, c9);

    dir[0] = farExt[2];
    dir[1] = farExt[1];
    this->node->transformPoint(dir, out + 6);

    dir[1] = farExt[3];
    this->node->transformPoint(dir, out + 12);

    dir[0] = this->window.left;
    dir[1] = this->window.top;
    dir[2] = this->nearClip;
    f32* c15 = out + 15;
    this->node->transformPoint(dir, c15);

    dir[1] = this->window.bottom;
    f32* c21 = out + 21;
    this->node->transformPoint(dir, c21);

    dir[0] = this->window.right;
    dir[1] = this->window.top;
    f32* c18 = out + 18;
    this->node->transformPoint(dir, c18);

    dir[1] = this->window.bottom;
    this->node->transformPoint(dir, out + 24);

    e0[0] = out[3] - out[15];
    e0[1] = out[4] - out[16];
    e0[2] = out[5] - out[17];
    e1[0] = out[21] - out[15];
    e1[1] = out[22] - out[16];
    e1[2] = out[23] - out[17];
    norm[0] = e1[1] * e0[2] - e1[2] * e0[1];
    norm[1] = e1[2] * e0[0] - e1[0] * e0[2];
    norm[2] = e1[0] * e0[1] - e1[1] * e0[0];
    vec3_normalize((Vec3f*)norm, (Vec3f*)norm);
    out[27] = norm[0];
    out[28] = norm[1];
    out[29] = norm[2];
    {
        f32* p = &out[27];
        out[30] = -(p[0] * c15[0] + p[1] * c15[1] + p[2] * c15[2]);
    }

    e0[0] = out[6] - out[18];
    e0[1] = out[7] - out[19];
    e0[2] = out[8] - out[20];
    e1[0] = out[24] - out[18];
    e1[1] = out[25] - out[19];
    e1[2] = out[26] - out[20];
    norm[0] = e0[1] * e1[2] - e0[2] * e1[1];
    norm[1] = e0[2] * e1[0] - e0[0] * e1[2];
    norm[2] = e0[0] * e1[1] - e0[1] * e1[0];
    vec3_normalize((Vec3f*)norm, (Vec3f*)norm);
    out[31] = norm[0];
    out[32] = norm[1];
    out[33] = norm[2];
    {
        f32* p = &out[31];
        out[34] = -(p[0] * c18[0] + p[1] * c18[1] + p[2] * c18[2]);
    }

    e0[0] = out[9] - out[21];
    e0[1] = out[10] - out[22];
    e0[2] = out[11] - out[23];
    e1[0] = out[24] - out[21];
    e1[1] = out[25] - out[22];
    e1[2] = out[26] - out[23];
    norm[0] = e1[1] * e0[2] - e1[2] * e0[1];
    norm[1] = e1[2] * e0[0] - e1[0] * e0[2];
    norm[2] = e1[0] * e0[1] - e1[1] * e0[0];
    vec3_normalize((Vec3f*)norm, (Vec3f*)norm);
    out[35] = norm[0];
    out[36] = norm[1];
    out[37] = norm[2];
    {
        f32* p = &out[35];
        out[38] = -(p[0] * c21[0] + p[1] * c21[1] + p[2] * c21[2]);
    }

    e0[0] = out[3] - out[15];
    e0[1] = out[4] - out[16];
    e0[2] = out[5] - out[17];
    e1[0] = out[18] - out[15];
    e1[1] = out[19] - out[16];
    e1[2] = out[20] - out[17];
    norm[0] = e0[1] * e1[2] - e0[2] * e1[1];
    norm[1] = e0[2] * e1[0] - e0[0] * e1[2];
    norm[2] = e0[0] * e1[1] - e0[1] * e1[0];
    vec3_normalize((Vec3f*)norm, (Vec3f*)norm);
    out[39] = norm[0];
    out[40] = norm[1];
    out[41] = norm[2];
    {
        f32* p = &out[39];
        out[42] = -(p[0] * c15[0] + p[1] * c15[1] + p[2] * c15[2]);
    }

    this->node->getForward(norm);
    out[47] = norm[0];
    out[48] = norm[1];
    out[49] = norm[2];
    {
        f32* p = &out[47];
        out[50] = -(p[0] * c15[0] + p[1] * c15[1] + p[2] * c15[2]);
    }
    out[43] = -norm[0];
    out[44] = -norm[1];
    out[45] = -norm[2];
    out[46] = norm[0] * c9[0] + norm[1] * c9[1] + norm[2] * c9[2];
}

s32 GolCameraBase::testSphere(f32* pos, f32 dist, f32* outHit) {
    f32 hitPoint[3];
    f32 slot1[4];
    f32 slot2[4];
    f32 slot0[4];
    f32 slot3[4];
    f32 dir[3];
    f32 upDir[3];
    f32 hitDir[3];

    s32 result = Frustum_TestSphere(&this->frustum, (Vec3f*)pos, dist);
    if (result == 0) {
        return 0;
    }

    this->node->getRight(dir);

    f32* hp = hitPoint;
    f32 nd;

    f32* plane = this->frustum.planes[1];
    f32 denom0 = dir[0] * plane[0] + dir[1] * plane[1];
    denom0 += dir[2] * plane[2];
    nd = -denom0;
    f32 t0 = dist / nd;
    hitDir[0] = dir[0] * t0;
    hitDir[1] = dir[1] * t0;
    hitDir[2] = dir[2] * t0;
    hitPoint[0] = pos[0] + hitDir[0];
    hp[1] = pos[1] + hitDir[1];
    hp[2] = pos[2] + hitDir[2];
    this->worldToScreen(hp, slot0);

    plane = this->frustum.planes[0];
    f32 denom1 = dir[0] * plane[0] + dir[1] * plane[1];
    denom1 += dir[2] * plane[2];
    nd = dist / denom1;
    f32 t1 = -nd;
    hitDir[0] = dir[0] * t1;
    hitDir[1] = dir[1] * t1;
    hitDir[2] = dir[2] * t1;
    hitPoint[0] = pos[0] + hitDir[0];
    hp[1] = pos[1] + hitDir[1];
    hp[2] = pos[2] + hitDir[2];
    this->worldToScreen(hp, slot1);

    this->node->getUp(upDir);

    plane = this->frustum.planes[3];
    f32 denom2 = upDir[0] * plane[0] + upDir[1] * plane[1];
    denom2 += upDir[2] * plane[2];
    nd = dist / denom2;
    f32 t2 = -nd;
    hitDir[0] = upDir[0] * t2;
    hitDir[1] = upDir[1] * t2;
    hitDir[2] = upDir[2] * t2;
    hitPoint[0] = pos[0] + hitDir[0];
    hp[1] = pos[1] + hitDir[1];
    hp[2] = pos[2] + hitDir[2];
    this->worldToScreen(hp, slot2);

    plane = this->frustum.planes[2];
    f32 denom3 = upDir[0] * plane[0] + upDir[1] * plane[1];
    denom3 += upDir[2] * plane[2];
    nd = -denom3;
    f32 t3 = dist / nd;
    hitDir[0] = upDir[0] * t3;
    hitDir[1] = upDir[1] * t3;
    hitDir[2] = upDir[2] * t3;
    hitPoint[0] = pos[0] + hitDir[0];
    hp[1] = pos[1] + hitDir[1];
    hp[2] = pos[2] + hitDir[2];
    this->worldToScreen(hp, slot3);

    outHit[0] = slot1[0];
    outHit[2] = slot0[0];
    outHit[1] = slot2[1];
    outHit[3] = slot3[1];

    return result;
}

void GolCameraBase::snapToTarget() {
    GolModelEntity* scene = this->sceneTarget;
    if (scene == NULL) {
        return;
    }

    scene->poseSkeleton(0);

    scene = this->sceneTarget;
    GolSkeletonBase* world = scene->getSkeleton(0);

    GolTransformBase* child = world->getTransform(this->targetNode);

    Vec3f pos;
    Vec3f newPos;
    Vec3f dir1;
    Vec3f dir2;
    Vec3f newDir1;
    Vec3f newDir2;

    child->getPosition(&pos.x);
    child->getRightForward(&dir1.x, &dir2.x);

    while (1) {
        child = child->parent;
        if (child == NULL) {
            break;
        }
        child->transformPoint(&pos.x, &newPos.x);
        child->transformVector(&dir1.x, &newDir1.x);
        child->transformVector(&dir2.x, &newDir2.x);
        pos = newPos;
        dir1 = newDir1;
        dir2 = newDir2;
    }

    scene = this->sceneTarget;
    scene->localToWorld(&pos, &newPos);

    scene = this->sceneTarget;
    scene->localToWorldDir(&dir1, &newDir1);

    scene = this->sceneTarget;
    scene->localToWorldDir(&dir2, &newDir2);

    this->node->setPosition(&newPos.x);
    this->flags |= CAMERA_VIEW_DIRTY;

    newDir2.x = -newDir2.x;
    newDir2.y = -newDir2.y;
    newDir2.z = -newDir2.z;

    this->node->setForwardUp(&newDir1.x, &newDir2.x);
    this->flags |= CAMERA_VIEW_DIRTY;
}

void GolCameraBase::transformPoint(f32* src, f32* dst) {
    this->node->transformPoint(src, dst);
}

void GolCameraBase::copyFrustum(FrustumData* out) {
    *out = this->frustum;
}

FrustumData* GolCameraBase::getFrustum() {
    return &this->frustum;
}

void GolCameraBase::getFrustumFar(FrustumFarData* out) {
    *out = this->frustum.far;
}

void GolCameraBase::getDown(f32* out) {
    this->node->getUp(out);
    out[0] = -out[0];
    out[1] = -out[1];
    out[2] = -out[2];
}

void GolCameraBase::getUp(f32* vec) {
    this->node->getUp(vec);
}

void GolCameraBase::getBackward(f32* out) {
    this->node->getForward(out);
    out[0] = -out[0];
    out[1] = -out[1];
    out[2] = -out[2];
}

void GolCameraBase::getForward(f32* vec) {
    this->node->getForward(vec);
}

void GolCameraBase::getLeft(f32* out) {
    this->node->getRight(out);
    out[0] = -out[0];
    out[1] = -out[1];
    out[2] = -out[2];
}

void GolCameraBase::getRight(f32* vec) {
    this->node->getRight(vec);
}

void GolCameraBase::getOrientation(f32* a, f32* b) {
    this->node->getForwardUp(a, b);
}

void GolCameraBase::setOrientation(f32* dir, f32* up) {
    this->node->setForwardUp(dir, up);
    this->flags |= CAMERA_VIEW_DIRTY;
}

void GolCameraBase::copyTransform(GolTransformBase** arg) {
    this->node->copyFrom(*arg);
    this->flags |= CAMERA_VIEW_DIRTY;
}

void GolCameraBase::setPosition(f32* pos) {
    this->node->setPosition(pos);
    this->flags |= CAMERA_VIEW_DIRTY;
}

void GolCameraBase::setFov(f32 value) {
    this->fov = value;
    this->flags |= CAMERA_PROJ_DIRTY;
}

f32 GolCameraBase::getFov() {
    return this->fov;
}

f32 GolCameraBase::getAspect() {
    return this->aspect;
}

f32 GolCameraBase::getNear() {
    return this->nearClip;
}

void GolCameraBase::setNear(f32 value) {
    this->nearClip = value;
    this->flags |= CAMERA_PROJ_DIRTY;
}

f32 GolCameraBase::getFar() {
    return this->farClip;
}

void GolCameraBase::setFar(f32 value) {
    this->farClip = value;
    this->flags |= CAMERA_PROJ_DIRTY;
}

void GolCameraBase::getPosition(f32* out) {
    this->node->getPosition(out);
}

f32 GolCameraBase::getNearHalfWidth() {
    return this->nearHalfWidth;
}

f32 GolCameraBase::getNearHalfHeight() {
    return this->nearHalfHeight;
}

f32 GolCameraBase::getFarHalfWidth() {
    return this->farHalfWidth;
}

f32 GolCameraBase::getFarHalfHeight() {
    return this->farHalfHeight;
}

s32 GolCameraBase::isViewValid() {
    return !(this->flags & CAMERA_VIEW_DIRTY);
}

s32 GolCameraBase::isProjectionValid() {
    return !(this->flags & CAMERA_PROJ_DIRTY);
}

s32 GolCameraBase::hasWindow() {
    return this->flags & CAMERA_WINDOW;
}

void GolCameraBase::getViewport(Viewport* out) {
    *out = this->viewport;
}

s32 GolCameraBase::hasTarget() {
    return this->sceneTarget != NULL;
}

GolModelEntity* GolCameraBase::getTarget() {
    return this->sceneTarget;
}

s32 GolCameraBase::getTargetNode() {
    return this->targetNode;
}

GolCameraBase::GolCameraBase() {
    node = NULL;
    flags = CAMERA_VIEW_DIRTY | CAMERA_PROJ_DIRTY;
    viewport.left = 0;
    viewport.right = 0;
    viewport.top = 0;
    viewport.bottom = 0;
    sceneTarget = NULL;
    targetNode = 0;
    fov = 40.0f;
    aspect = 1.333333373f;
    nearClip = 2.0f;
    farClip = 200.0f;
    f32 z = 0.0f;
    nearHalfWidth = z;
    nearHalfHeight = z;
    farHalfHeight = z;
    farHalfWidth = z;
}

GolCameraBase::~GolCameraBase() {
}

void GolCameraBase::lookAt(f32* eye, f32* target, f32* up) {
    f32 dir[3];
    f32 negUp[3];

    dir[0] = target[0] - eye[0];
    dir[1] = target[1] - eye[1];
    dir[2] = target[2] - eye[2];

    negUp[0] = -up[0];
    negUp[1] = -up[1];
    negUp[2] = -up[2];

    this->node->setForwardUp(dir, negUp);
    this->node->setPosition(eye);
}

void GolCameraBase::setProjection(f32 fov, f32 nearClip, f32 farClip, f32 aspect) {
    this->fov = fov;
    this->nearClip = nearClip;
    this->farClip = farClip;
    setAspect(aspect);
}

void GolCameraBase::setAspect(f32 value) {
    if (value > 0.0f) {
        this->aspect = value;
        this->flags |= CAMERA_FIXED_ASPECT;
    } else {
        this->flags &= ~CAMERA_FIXED_ASPECT;
    }
    this->flags |= CAMERA_VIEW_DIRTY | CAMERA_PROJ_DIRTY;
}

void GolCameraBase::worldToScreen(f32* point, f32* out) {
}

void GolCameraBase::setTarget(GolModelEntity* a, s32 b) {
    this->sceneTarget = a;
    this->targetNode = b;
}

void GolCameraBase::clearTarget() {
    this->sceneTarget = NULL;
    this->targetNode = 0;
}
