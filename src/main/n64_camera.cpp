#include "common.h"
#include "types/camera/n64_camera.h"
#include "types/render/gol_render_device.h"
#include "types/gol_surface.h"
#include "src/main/n64_camera.h"
#include "src/main/math.h"
#include "types/vector.h"
#include "ultra_gu.h"

// Viewport rectangle -> RSP viewport, and the aspect ratio unless it is fixed. vscale is four
// times the usual half size; vfunc2 scales the projection by 1/4 to match.
static inline void N64Camera_setVp(N64Camera* cam) {
    u32 w = cam->viewport.right - cam->viewport.left;
    u32 h = cam->viewport.bottom - cam->viewport.top;
    if (!(cam->flags & CAMERA_FIXED_ASPECT)) {
        cam->aspect = (f32)(s32)w / (f32)(s32)h;
    }
    w >>= 1;
    h >>= 1;
    cam->vp.vp.vscale[0] = w * 16;
    cam->vp.vp.vscale[1] = h * 16;
    cam->vp.vp.vscale[2] = 0x1FF;
    cam->vp.vp.vtrans[2] = 0x1FF;
    cam->vp.vp.vtrans[0] = ((u16)cam->viewport.left + w) * 4;
    cam->vp.vp.vtrans[1] = ((u16)cam->viewport.top + h) * 4;
}

void N64Camera::update() {
    u32 flags = this->flags;
    if (flags & (CAMERA_VIEW_DIRTY | CAMERA_PROJ_DIRTY)) {
        if (flags & CAMERA_PROJ_DIRTY) {
            N64Camera_setVp(this);
        }
        if (this->flags & CAMERA_VIEW_DIRTY) {
            this->updateView();
        }
        if (this->flags & CAMERA_PROJ_DIRTY) {
            this->updateProjection();
        }
        mat4_mul(this->view, this->proj, this->viewProj);
    }
}

static inline f32 dot3(Vec3f* a, Vec3f* b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

void N64Camera::updateView() {
    Vec3f right;
    Vec3f up;
    Vec3f fwd;
    Vec3f pos;
    u32 flags;
    GolTransform* t = &this->transform;
    Vec3f* r = &right;

    t->getAxes(&fwd.x, &up.x, &r->x);
    t->GolTransform::getPosition(&pos.x);
    this->view[0][0] = right.x;
    this->view[0][1] = up.x;
    this->view[0][2] = fwd.x;
    this->view[0][3] = 0;
    this->view[1][0] = right.y;
    this->view[1][1] = up.y;
    this->view[1][2] = fwd.y;
    this->view[1][3] = 0;
    this->view[2][0] = right.z;
    this->view[2][1] = up.z;
    this->view[2][2] = fwd.z;
    this->view[2][3] = 0;
    this->view[3][0] = -dot3(r, &pos);
    this->view[3][1] = -dot3(&up, &pos);
    this->view[3][2] = -dot3(&fwd, &pos);
    this->view[3][3] = 1.0f;
    flags = this->flags;
    this->flags = flags & ~CAMERA_VIEW_DIRTY;
    if (flags & CAMERA_WINDOW) {
        this->buildWindowFrustum((f32*)&this->frustum);
    } else {
        this->buildFrustum((f32*)&this->frustum);
    }
}

#ifdef NON_MATCHING
void N64Camera::updateProjection() {  // differs: f0/f2 swapped for the window width term
    f32 invDepth = 1.0f / (this->farClip - this->nearClip);
    f32 near2 = 2.0f * this->nearClip;

    if (this->flags & CAMERA_WINDOW) {
        f32 sx = (1.0f / (this->window.right - this->window.left)) * 0.25f;
        f32 sy = (1.0f / (this->window.bottom - this->window.top)) * 0.25f;
        this->proj[0][0] = near2 * sx;
        this->proj[2][0] = (this->window.left + this->window.right) * -sx;
        this->proj[1][1] = -(near2 * sy);
        this->proj[2][1] = (this->window.bottom + this->window.top) * sy;
    } else {
        f32 angle = this->fov * 0.008726646f;
        f32 cot = __cosf(angle) / __sinf(angle);
        this->proj[2][0] = 0;
        this->proj[2][1] = 0;
        this->proj[0][0] = (cot / this->aspect) * 0.25f;
        this->proj[1][1] = -(cot * 0.25f);
    }
    this->proj[0][1] = 0;
    this->proj[0][2] = 0;
    this->proj[0][3] = 0;
    this->proj[1][0] = 0;
    this->proj[1][2] = 0;
    this->proj[1][3] = 0;
    this->proj[3][0] = 0;
    this->proj[3][1] = 0;
    this->proj[3][3] = 0;
    this->proj[2][3] = 1.0f;
    this->proj[2][2] = (this->farClip + this->nearClip) * invDepth;
    this->proj[3][2] = -(near2 * this->farClip * invDepth);
    this->perspNorm = (u32)((2.0f / (this->nearClip + this->farClip)) * 65535.0f);
    this->flags &= ~CAMERA_PROJ_DIRTY;
}
#else
INCLUDE_ASM("src/main/n64_camera", updateProjection__9N64Camera);
#endif

void N64Camera::worldToScreen(f32* point, f32* out) {
    f32 w;

    this->update();
    out[0] = point[0] * this->viewProj[0][0];
    out[1] = -(point[0] * this->viewProj[0][1]);
    out[2] = point[0] * this->viewProj[0][2];
    w = point[0] * this->viewProj[0][3];
    out[0] += point[1] * this->viewProj[1][0];
    out[1] -= point[1] * this->viewProj[1][1];
    out[2] += point[1] * this->viewProj[1][2];
    w += point[1] * this->viewProj[1][3];
    out[0] += point[2] * this->viewProj[2][0];
    out[1] -= point[2] * this->viewProj[2][1];
    out[2] += point[2] * this->viewProj[2][2];
    w += point[2] * this->viewProj[2][3];
    out[0] += this->viewProj[3][0];
    out[1] -= this->viewProj[3][1];
    out[2] += this->viewProj[3][2];
    w += this->viewProj[3][3];
    w = 1.0f / w;
    out[0] = out[0] * w * this->vp.vp.vscale[0] + this->vp.vp.vtrans[0];
    out[1] = out[1] * w * this->vp.vp.vscale[1] + this->vp.vp.vtrans[1];
    out[2] = out[2] * w * this->vp.vp.vscale[2] + this->vp.vp.vtrans[2];
    out[0] *= 0.25f;
    out[1] *= 0.25f;
    out[2] *= 0.25f;
}

// viewProj, scaled by `scale` about the world point `pivot`, as an RSP matrix (guMtxF2L).
void N64Camera::getScaledViewProjMtx(Mtx* out, f32 scale, f32* pivot) {
    f32 offset[3];
    f32 m[4][4];
    s32 i, j;
    s32 e1, e2;
    s32* ai;
    s32* af;
    f32 inv = 1.0f - scale;

    offset[0] = pivot[0] * inv;
    offset[1] = pivot[1] * inv;
    offset[2] = pivot[2] * inv;
    m[0][0] = this->viewProj[0][0] * scale;
    m[0][1] = this->viewProj[0][1] * scale;
    m[0][2] = this->viewProj[0][2] * scale;
    m[0][3] = this->viewProj[0][3] * scale;
    m[1][0] = this->viewProj[1][0] * scale;
    m[1][1] = this->viewProj[1][1] * scale;
    m[1][2] = this->viewProj[1][2] * scale;
    m[1][3] = this->viewProj[1][3] * scale;
    m[2][0] = this->viewProj[2][0] * scale;
    m[2][1] = this->viewProj[2][1] * scale;
    m[2][2] = this->viewProj[2][2] * scale;
    m[2][3] = this->viewProj[2][3] * scale;
    m[3][0] = this->viewProj[0][0] * offset[0] + this->viewProj[1][0] * offset[1] +
              this->viewProj[2][0] * offset[2] + this->viewProj[3][0];
    m[3][1] = this->viewProj[0][1] * offset[0] + this->viewProj[1][1] * offset[1] +
              this->viewProj[2][1] * offset[2] + this->viewProj[3][1];
    m[3][2] = this->viewProj[0][2] * offset[0] + this->viewProj[1][2] * offset[1] +
              this->viewProj[2][2] * offset[2] + this->viewProj[3][2];
    m[3][3] = this->viewProj[0][3] * offset[0] + this->viewProj[1][3] * offset[1] +
              this->viewProj[2][3] * offset[2] + this->viewProj[3][3];

    ai = (s32*)&out->m[0][0];
    af = (s32*)&out->m[2][0];

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            e1 = (s32)(m[i][j * 2] * 65536.0f);
            e2 = (s32)(m[i][j * 2 + 1] * 65536.0f);
            *(ai++) = (e1 & 0xFFFF0000) | ((e2 >> 16) & 0xFFFF);
            *(af++) = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);
        }
    }
}

inline void N64Camera::setPerspNorm(u16 norm) {
    this->perspNorm = norm;
}

// viewProj -> RSP fixed-point matrix (guMtxF2L).
inline void N64Camera::getViewProjMtx(Mtx* out) {
    s32 i, j;
    s32 e1, e2;
    s32* ai = (s32*)&out->m[0][0];
    s32* af = (s32*)&out->m[2][0];

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            e1 = (s32)(this->viewProj[i][j * 2] * 65536.0f);
            e2 = (s32)(this->viewProj[i][j * 2 + 1] * 65536.0f);
            *(ai++) = (e1 & 0xFFFF0000) | ((e2 >> 16) & 0xFFFF);
            *(af++) = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);
        }
    }
}

inline u16 N64Camera::getPerspNorm() {
    return this->perspNorm;
}

inline Vp* N64Camera::getVp() {
    return &this->vp;
}

inline N64Camera::N64Camera() {
    this->device = NULL;
    this->node = &this->transform;
    this->vp.vp.vscale[3] = 0;
    this->vp.vp.vtrans[3] = 0;
    memset(this->proj, 0, sizeof(this->proj));
    memset(this->viewProj, 0, sizeof(this->viewProj));
    memset(this->view, 0, sizeof(this->view));
}

inline N64Camera::~N64Camera() {
    if (this->device != NULL) {
        this->device->detachCamera();
    }
}

// Binds the camera to a render device; an empty viewport takes the device surface's size.
inline void N64Camera::bindDevice(GolRenderDevice* device) {
    this->device = device;
    if (device != NULL) {
        GolSurface* surface = device->getSurface();
        if (this->viewport.bottom == 0 || this->viewport.right == 0) {
            this->viewport.left = 0;
            this->viewport.top = 0;
            this->viewport.right = surface->unk26;
            this->viewport.bottom = surface->unk28;
        }
        this->updateVp();
        this->flags |= CAMERA_VIEW_DIRTY | CAMERA_PROJ_DIRTY;
    }
}

inline void N64Camera::updateVp() {
    N64Camera_setVp(this);
}

inline void N64Camera::setViewport(Viewport* rect) {
    this->viewport.left = rect->left;
    this->viewport.right = rect->right;
    this->viewport.top = rect->top;
    this->viewport.bottom = rect->bottom;
    this->updateVp();
    if (this->flags & CAMERA_WINDOW) {
        this->buildWindowFrustum((f32*)&this->frustum);
    } else {
        this->buildFrustum((f32*)&this->frustum);
    }
    this->updateProjection();
    mat4_mul(this->view, this->proj, this->viewProj);
}

inline void N64Camera::prepare(s32) {
    this->update();
}

inline void N64Camera::getViewMatrix(Mat4f* out) {
    out->m[0][0] = this->view[0][0];
    out->m[0][1] = this->view[0][1];
    out->m[0][2] = this->view[0][2];
    out->m[0][3] = this->view[0][3];
    out->m[1][0] = this->view[1][0];
    out->m[1][1] = this->view[1][1];
    out->m[1][2] = this->view[1][2];
    out->m[1][3] = this->view[1][3];
    out->m[2][0] = this->view[2][0];
    out->m[2][1] = this->view[2][1];
    out->m[2][2] = this->view[2][2];
    out->m[2][3] = this->view[2][3];
    out->m[3][0] = this->view[3][0];
    out->m[3][1] = this->view[3][1];
    out->m[3][2] = this->view[3][2];
    out->m[3][3] = this->view[3][3];
}

inline void N64Camera::getProjectionMatrix(Mat4f* out) {
    out->m[0][0] = this->proj[0][0];
    out->m[0][1] = this->proj[0][1];
    out->m[0][2] = this->proj[0][2];
    out->m[0][3] = this->proj[0][3];
    out->m[1][0] = this->proj[1][0];
    out->m[1][1] = this->proj[1][1];
    out->m[1][2] = this->proj[1][2];
    out->m[1][3] = this->proj[1][3];
    out->m[2][0] = this->proj[2][0];
    out->m[2][1] = this->proj[2][1];
    out->m[2][2] = this->proj[2][2];
    out->m[2][3] = this->proj[2][3];
    out->m[3][0] = this->proj[3][0];
    out->m[3][1] = this->proj[3][1];
    out->m[3][2] = this->proj[3][2];
    out->m[3][3] = this->proj[3][3];
}

inline void N64Camera::worldToView(f32* point, f32* out) {
    if (this->flags & CAMERA_VIEW_DIRTY) {
        this->updateView();
    }
    out[0] = point[0] * this->view[0][0];
    out[1] = point[0] * this->view[0][1];
    out[2] = point[0] * this->view[0][2];
    out[0] += point[1] * this->view[1][0];
    out[1] += point[1] * this->view[1][1];
    out[2] += point[1] * this->view[1][2];
    out[0] += point[2] * this->view[2][0];
    out[1] += point[2] * this->view[2][1];
    out[2] += point[2] * this->view[2][2];
    out[0] += this->view[3][0];
    out[1] += this->view[3][1];
    out[2] += this->view[3][2];
}

// Sets an explicit near-plane window, widened about its centre to a minimum size.
inline void N64Camera::setWindow(CameraWindow* window) {
    f32 centre[2];
    f32 h;
    f32 w;
    f32 angle = this->fov * 0.017453292f;
    w = window->right - window->left;
    h = window->bottom - window->top;
    this->flags |= CAMERA_VIEW_DIRTY | CAMERA_PROJ_DIRTY | CAMERA_WINDOW;
    f32 extent = (__sinf(angle) / __cosf(angle)) * this->nearClip;
    f32 inv = 1.0f / extent;

    f32 rw = w * inv;
    f32 rh = h * inv;

    if (rw < *(f32*)gCameraMinWindowWidth || rh < gCameraMinWindowHeight) {
        centre[0] = window->left + w * 0.5f;
        centre[1] = window->top + h * 0.5f;
        f32 half = extent * *(f32*)gCameraMinWindowWidth * 0.5f;
        this->window.left = centre[0] - half;
        this->window.right = centre[0] + half;
        this->window.top = centre[1] - half;
        this->window.bottom = centre[1] + half;
    } else {
        *(CameraWindow*)&this->window.left = *window;
    }
}
