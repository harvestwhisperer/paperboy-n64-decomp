#include "common.h"
#include "types/screen_fade.h"
#include "types/render/gol_render_device.h"
#include "types/gol_camera_base.h"
#include "types/gol_surface.h"

// Built -O3 (Makefile O3_SRCS): the functions small enough to inline come out after the others, in
// reverse order of definition.

ScreenFade::ScreenFade() {
    init();
}

ScreenFade::~ScreenFade() {
    release();
}

void ScreenFade::release() {
    stop();
}

void ScreenFade::init() {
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

void ScreenFade::start(u32 duration, s32 fadeIn, GolMaterial* material, GolCameraBase* camera) {
    this->material = material;
    remaining = duration;
    this->duration = duration;
    this->camera = camera;
    flags |= SCREENFADE_ACTIVE;
    if (fadeIn) {
        flags |= SCREENFADE_IN;
    }
}

void ScreenFade::stop() {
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

// Counts the fade down; it stops on the update after it reaches zero.
void ScreenFade::update(u32 dt) {
    if (flags & SCREENFADE_ACTIVE) {
        if (remaining == 0) {
            if (flags & SCREENFADE_DONE) {
                stop();
            } else {
                flags |= SCREENFADE_DONE;
            }
        }
        if (remaining < dt) {
            remaining = 0;
        } else {
            remaining -= dt;
        }
    }
}

// Draws the fade: two triangles over the viewport, alpha by the time left.
void ScreenFade::draw(GolRenderDevice* dev) {
    ScreenVertex v[4];
    Viewport vp;
    f32 t;
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    u8 alpha;

    if (flags & SCREENFADE_ACTIVE) {
        if (camera != NULL) {
            vp = camera->viewport;
        } else {
            vp.top = 0;
            vp.left = 0;
            vp.bottom = dev->getSurface()->height;
            vp.right = dev->getSurface()->width;
        }
        t = (f32)(s32)remaining / (f32)(s32)duration;
        if (!(flags & SCREENFADE_IN)) {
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
        dev->setAlphaOverride(alpha, 1);
        dev->drawScreenTriangle(&v[1], &v[0], &v[3], material);
        dev->drawScreenTriangle(&v[3], &v[0], &v[2], material);
        dev->clearAlphaOverride();
    }
}
