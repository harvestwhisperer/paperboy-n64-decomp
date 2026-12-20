#include "common.h"
#include "types/cinema_screen_element.h"
#include "types/gol_file_parser.h"
#include "types/gol_camera_base.h"
#include "types/gol_surface.h"
#include "types/render/gol_render_device.h"
#include "types/surface/tiled_surface.h"
#include "src/main/game_main.h"
#include "ids/tokens/ceb.h"

// Parses one of the screen element's tokens: start position (X, Y) or placement (CenterX,
// CenterY) per axis, start size (Width, Height), velocity (VelocityX/Y), growth (GrowX/Y), tint
// (Color).
void CinemaScreenElement::parseScreenToken(GolFileParser* parser, u32 token, CinemaScene* player,
                                 GolRenderDevice* dev) {
    switch (token) {
        case CEB_X:
            startPos.x = parser->readFloat();
            flags = (flags | SCREENELEM_HAS_X) & ~SCREENELEM_CENTER_X;
            break;
        case CEB_Y:
            startPos.y = parser->readFloat();
            flags = (flags | SCREENELEM_HAS_Y) & ~SCREENELEM_CENTER_Y;
            break;
        case CEB_CenterX:
            flags = (flags | SCREENELEM_CENTER_X) & ~SCREENELEM_HAS_X;
            break;
        case CEB_CenterY:
            flags = (flags | SCREENELEM_CENTER_Y) & ~SCREENELEM_HAS_Y;
            break;
        case CEB_Width:
            startSize.x = parser->readFloat();
            flags |= SCREENELEM_HAS_WIDTH;
            break;
        case CEB_Height:
            startSize.y = parser->readFloat();
            flags |= SCREENELEM_HAS_HEIGHT;
            break;
        case CEB_VelocityX:
            vel.x = parser->readFloat();
            break;
        case CEB_VelocityY:
            vel.y = parser->readFloat();
            break;
        case CEB_GrowX:
            grow.x = parser->readFloat();
            break;
        case CEB_GrowY:
            grow.y = parser->readFloat();
            break;
        case CEB_Color:
            color.r = parser->readInt();
            color.g = parser->readInt();
            color.b = parser->readInt();
            flags |= SCREENELEM_HAS_COLOR;
            break;
        default:
            parser->parseError(PARSEERR_SYNTAX);
            break;
    }
}

// Draws the element while running: lays it out first if needed, then has the subclass draw
// its content into the rectangle when that lies on the screen.
static inline u32 surfaceWidth(GolSurface* s) {
    return s->width;
}

static inline u32 surfaceHeight(GolSurface* s) {
    return s->height;
}

void CinemaScreenElement::draw(GolRenderDevice* dev) {
    if (flags & SCREENELEM_RUNNING) {
        s32 screenW = surfaceWidth(dev->getSurface());
        s32 screenH = surfaceHeight(dev->getSurface());
        f32 fw = screenW;
        f32 fh = screenH;
        u32 x;
        u32 y;
        s32 w;
        s32 h;
        s32 contentW;
        s32 contentH;

        if (flags & SCREENELEM_NEEDS_LAYOUT) {
            layout(dev, fw, fh);
        }
        if (pos.x < 0.0f || pos.y < 0.0f) {
            return;
        }
        x = (s32)(pos.x * fw);
        y = (s32)(pos.y * fh);
        w = size.x * fw;
        h = size.y * fh;
        if (w == 0 || h == 0) {
            return;
        }
        if (screenW < x + w || screenH < y + h) {
            return;
        }
        measure(&contentW, &contentH);
        f32 cw = contentW;
        f32 ch = contentH;
        drawContent(dev, x, y, w, h, w / cw, h / ch);
    }
}

CinemaScreenElement::CinemaScreenElement() {
    initScreen();
}

CinemaScreenElement::~CinemaScreenElement() {
    resetScreen();
}

void CinemaScreenElement::initScreen() {
    startPos.x = 0.0f;
    startPos.y = 0.0f;
    pos.x = 0.0f;
    pos.y = 0.0f;
    startSize.x = 0.0f;
    startSize.y = 0.0f;
    size.x = 0.0f;
    size.y = 0.0f;
    vel.x = 0.0f;
    vel.y = 0.0f;
    grow.x = 0.0f;
    grow.y = 0.0f;
    color.r = 0;
    color.g = 0;
    color.b = 0;
    color.a = 0xFF;
    flags = 0;
}

void CinemaScreenElement::resetScreen() {
    startPos.x = 0.0f;
    startPos.y = 0.0f;
    pos.x = 0.0f;
    pos.y = 0.0f;
    startSize.x = 0.0f;
    startSize.y = 0.0f;
    size.x = 0.0f;
    size.y = 0.0f;
    vel.x = 0.0f;
    vel.y = 0.0f;
    grow.x = 0.0f;
    grow.y = 0.0f;
    color.r = 0;
    color.g = 0;
    color.b = 0;
    color.a = 0xFF;
    flags = 0;
}

void CinemaScreenElement::begin() {
    if (!(flags & SCREENELEM_RUNNING) && !started) {
        pos = startPos;
        size = startSize;
        flags |= SCREENELEM_RUNNING | SCREENELEM_NEEDS_LAYOUT;
    }
}

void CinemaScreenElement::stop() {
    flags &= ~SCREENELEM_RUNNING;
}

// Moves and grows the element by `dt` seconds.
void CinemaScreenElement::update(f32 dt) {
    if (flags & SCREENELEM_RUNNING) {
        if (!(flags & SCREENELEM_NEEDS_LAYOUT)) {
            f32 dx = vel.x * dt;
            f32 dy = vel.y * dt;
            f32 dw = grow.x * dt;
            f32 dh = grow.y * dt;

            pos.x += dx;
            pos.y += dy;
            size.x += dw;
            size.y += dh;
        }
    }
}

// Centres the element in the camera's viewport, in screen fractions, on the axes and sizes the
// file did not give.
void CinemaScreenElement::layout(GolRenderDevice* dev, f32 width, f32 height) {
    Viewport vp = dev->camera->viewport;
    s32 contentW;
    s32 contentH;
    s32 vw = vp.right - vp.left;
    s32 vh = vp.bottom - vp.top;
    s32 x;
    s32 y;

    measure(&contentW, &contentH);
    if (flags & SCREENELEM_HAS_WIDTH) {
        contentW = size.x * width;
    }
    if (flags & SCREENELEM_HAS_HEIGHT) {
        contentH = size.y * height;
    }
    s32 dx = (vw - contentW) / 2;
    s32 dy = (vh - contentH) / 2;

    x = vp.left + dx;
    y = vp.top + dy;
    if (!(flags & SCREENELEM_HAS_X)) {
        pos.x = x / width;
    }
    if (!(flags & SCREENELEM_HAS_Y)) {
        pos.y = y / height;
    }
    if (!(flags & SCREENELEM_HAS_WIDTH)) {
        size.x = contentW / width;
    }
    if (!(flags & SCREENELEM_HAS_HEIGHT)) {
        size.y = contentH / height;
    }
    flags &= ~SCREENELEM_NEEDS_LAYOUT;
}
