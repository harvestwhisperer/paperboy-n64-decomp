#include "common.h"
#include "types/cinema_screen_element.h"
#include "types/cinema_image.h"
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
            flags = (flags | 4) & ~1;
            break;
        case CEB_Y:
            startPos.y = parser->readFloat();
            flags = (flags | 8) & ~2;
            break;
        case CEB_CenterX:
            flags = (flags | 1) & ~4;
            break;
        case CEB_CenterY:
            flags = (flags | 2) & ~8;
            break;
        case CEB_Width:
            startSize.x = parser->readFloat();
            flags |= 0x10;
            break;
        case CEB_Height:
            startSize.y = parser->readFloat();
            flags |= 0x20;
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
            flags |= 0x100;
            break;
        default:
            parser->parseError(0);
            break;
    }
}

// Draws the element while running: lays it out first if needed, then has the subclass draw
// its content into the rectangle when that lies on the screen.
static inline u32 surfaceWidth(GolSurface* s) {
    return s->unk26;
}

static inline u32 surfaceHeight(GolSurface* s) {
    return s->unk28;
}

void CinemaScreenElement::draw(GolRenderDevice* dev) {
    if (flags & 0x40) {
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

        if (flags & 0x80) {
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

// Centres the element in the camera's viewport, in screen fractions, on the axes and sizes the
// file did not give.
void CinemaScreenElement::layout(GolRenderDevice* dev, f32 width, f32 height) {
    Viewport vp = dev->unk8->viewport;
    s32 contentW;
    s32 contentH;
    s32 vw = vp.right - vp.left;
    s32 vh = vp.bottom - vp.top;
    s32 x;
    s32 y;

    measure(&contentW, &contentH);
    if (flags & 0x10) {
        contentW = size.x * width;
    }
    if (flags & 0x20) {
        contentH = size.y * height;
    }
    s32 dx = (vw - contentW) / 2;
    s32 dy = (vh - contentH) / 2;

    x = vp.left + dx;
    y = vp.top + dy;
    if (!(flags & 4)) {
        pos.x = x / width;
    }
    if (!(flags & 8)) {
        pos.y = y / height;
    }
    if (!(flags & 0x10)) {
        size.x = contentW / width;
    }
    if (!(flags & 0x20)) {
        size.y = contentH / height;
    }
    flags &= ~0x80;
}

// Moves and grows the element by `dt` seconds.
void CinemaScreenElement::update(f32 dt) {
    if (flags & 0x40) {
        if (!(flags & 0x80)) {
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

void CinemaScreenElement::stop() {
    flags &= ~0x40;
}

void CinemaScreenElement::begin() {
    if (!(flags & 0x40) && !started) {
        pos = startPos;
        size = startSize;
        flags |= 0xC0;
    }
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

INCLUDE_RODATA("src/seg3/cinema_screen_element", _vt.19CinemaScreenElement);

CinemaScreenElement::~CinemaScreenElement() {
    resetScreen();
}

CinemaScreenElement::CinemaScreenElement() {
    initScreen();
}

// Draws the image into the rectangle, tinted while the element has a colour.
void CinemaImage::drawContent(GolRenderDevice* dev, s32 x, s32 y, s32 w, s32 h, f32 scaleX,
                          f32 scaleY) {
    ColorRGBA white;
    GolRect rect;

    rect.unk0 = x;
    rect.unk4 = y;
    rect.unk8 = x + w;
    rect.unkC = y + h;
    if (flags & 0x100) {
        image->color = color;
    }
    dev->drawImageClipped(image, 0.0f, &rect, NULL);
    if (flags & 0x100) {
        white.r = 0xFF;
        white.g = 0xFF;
        white.b = 0xFF;
        white.a = 0xFF;
        image->color = white;
    }
}

void CinemaImage::measure(s32* width, s32* height) {
    *width = image->totalWidth;
    *height = image->totalHeight;
}

void CinemaImage::resetImage() {
    image = NULL;
    imageName[0] = '\0';
    initScreen();
    reset();
}

// Finds the image by name on the device.
void CinemaImage::bindImage(GolRenderDevice* dev) {
    char msg[0x40];

    image = dev->findTiledSurface(imageName);
    if (image == NULL) {
        strncpy(msg, imageName, 8);
        msg[8] = '\0';
        strcat(msg, ": Unable to find image");
        __assert("", 0, 0, 0);
    }
}

// The stub lacks the vtable's 8-byte alignment.
__asm__(".pushsection .rodata\n    .align 3\n.popsection\n");

// Parses the image's block: its name (Image) and the screen element's tokens.
void CinemaImage::parseImage(GolFileParser* parser, CinemaScene* player, GolRenderDevice* dev) {
    s32 token;

    parser->expectToken(TOKEN_OPEN_BRACE);
    flags = 3;
    while ((token = parser->nextToken()) != TOKEN_CLOSE_BRACE) {
        if (token == CEB_Image) {
            parser->nextToken();
            strncpy(imageName, (char*)parser->stringValue, 8);
        } else {
            parseScreenToken(parser, token, player, dev);
        }
    }
    if (imageName[0] == '\0') {
        parser->parseError(0x13);
    }
}

void CinemaImage::initImage() {
    image = NULL;
    imageName[0] = '\0';
    initScreen();
}

INCLUDE_RODATA("src/seg3/cinema_screen_element", _vt.11CinemaImage);

CinemaImage::~CinemaImage() {
    resetImage();
}

CinemaImage::CinemaImage() {
    initImage();
}
