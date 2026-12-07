#include "common.h"
#include "types/unk_80129AF0.h"
#include "types/unk_80129B60.h"
#include "types/gol_file_parser.h"
#include "types/gol_camera_base.h"
#include "types/gol_surface.h"
#include "types/render/gol_render_device.h"
#include "types/surface/tiled_surface.h"
#include "src/main/tu_8260.h"

// Parses one of the screen element's tokens: start position (0x43, 0x44) or placement (0x45,
// 0x46) per axis, start size (0x47, 0x48), velocity (0x49, 0x4A), growth (0x4B, 0x4C), tint
// (0x66).
void Unk_80129AF0::func_801314D0(GolFileParser* parser, u32 token, Unk_8012D950* player,
                                 GolRenderDevice* dev) {
    switch (token) {
        case 0x43:
            startPos.x = parser->readFloat();
            flags = (flags | 4) & ~1;
            break;
        case 0x44:
            startPos.y = parser->readFloat();
            flags = (flags | 8) & ~2;
            break;
        case 0x45:
            flags = (flags | 1) & ~4;
            break;
        case 0x46:
            flags = (flags | 2) & ~8;
            break;
        case 0x47:
            startSize.x = parser->readFloat();
            flags |= 0x10;
            break;
        case 0x48:
            startSize.y = parser->readFloat();
            flags |= 0x20;
            break;
        case 0x49:
            vel.x = parser->readFloat();
            break;
        case 0x4A:
            vel.y = parser->readFloat();
            break;
        case 0x4B:
            grow.x = parser->readFloat();
            break;
        case 0x4C:
            grow.y = parser->readFloat();
            break;
        case 0x66:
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

void Unk_80129AF0::func_80131648(GolRenderDevice* dev) {
    if (flags & 0x40) {
        s32 screenW = surfaceWidth(dev->vfunc6());
        s32 screenH = surfaceHeight(dev->vfunc6());
        f32 fw = screenW;
        f32 fh = screenH;
        u32 x;
        u32 y;
        s32 w;
        s32 h;
        s32 contentW;
        s32 contentH;

        if (flags & 0x80) {
            func_80131828(dev, fw, fh);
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
        vfunc8(&contentW, &contentH);
        f32 cw = contentW;
        f32 ch = contentH;
        vfunc9(dev, x, y, w, h, w / cw, h / ch);
    }
}

// Centres the element in the camera's viewport, in screen fractions, on the axes and sizes the
// file did not give.
void Unk_80129AF0::func_80131828(GolRenderDevice* dev, f32 width, f32 height) {
    Viewport vp = dev->unk8->viewport;
    s32 contentW;
    s32 contentH;
    s32 vw = vp.right - vp.left;
    s32 vh = vp.bottom - vp.top;
    s32 x;
    s32 y;

    vfunc8(&contentW, &contentH);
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
void Unk_80129AF0::func_801319CC(f32 dt) {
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

void Unk_80129AF0::vfunc7() {
    flags &= ~0x40;
}

void Unk_80129AF0::vfunc2() {
    if (!(flags & 0x40) && !started) {
        pos = startPos;
        size = startSize;
        flags |= 0xC0;
    }
}

void Unk_80129AF0::func_80131AA4() {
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

void Unk_80129AF0::func_80131AF0() {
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

INCLUDE_RODATA("src/seg3/tu_F9800", D_80129AF0);

#ifdef NON_MATCHING
Unk_80129AF0::~Unk_80129AF0() {  // differs: matches; needs its atlas name (_._12Unk_80129AF0)
    func_80131AA4();
}
#else
INCLUDE_ASM("src/seg3/tu_F9800", func_80131B3C);
#endif

#ifdef NON_MATCHING
Unk_80129AF0::Unk_80129AF0() {  // differs: matches; needs its atlas name (__12Unk_80129AF0)
    func_80131AF0();
}
#else
INCLUDE_ASM("src/seg3/tu_F9800", func_80131B84);
#endif

// Draws the image into the rectangle, tinted while the element has a colour.
void Unk_80129B60::vfunc9(GolRenderDevice* dev, s32 x, s32 y, s32 w, s32 h, f32 scaleX,
                          f32 scaleY) {
    ColorRGBA white;
    Rect16970 rect;

    rect.unk0 = x;
    rect.unk4 = y;
    rect.unk8 = x + w;
    rect.unkC = y + h;
    if (flags & 0x100) {
        image->unk46 = color;
    }
    dev->vfunc30(image, 0.0f, &rect, NULL);
    if (flags & 0x100) {
        white.r = 0xFF;
        white.g = 0xFF;
        white.b = 0xFF;
        white.a = 0xFF;
        image->unk46 = white;
    }
}

void Unk_80129B60::vfunc8(s32* width, s32* height) {
    *width = image->totalWidth;
    *height = image->totalHeight;
}

void Unk_80129B60::func_80131C98() {
    image = NULL;
    imageName[0] = '\0';
    func_80131AF0();
    func_8012D5A4();
}

// Finds the image by name on the device.
void Unk_80129B60::func_80131CCC(GolRenderDevice* dev) {
    char msg[0x40];

    image = dev->func_8002669C(imageName);
    if (image == NULL) {
        strncpy(msg, imageName, 8);
        msg[8] = '\0';
        strcat(msg, ": Unable to find image");
        __assert("", 0, 0, 0);
    }
}

// The stub lacks the vtable's 8-byte alignment.
__asm__(".pushsection .rodata\n    .align 3\n.popsection\n");

// Parses the image's block: its name (0x4D) and the screen element's tokens.
void Unk_80129B60::func_80131D48(GolFileParser* parser, Unk_8012D950* player, GolRenderDevice* dev) {
    s32 token;

    parser->expectToken(5);
    flags = 3;
    while ((token = parser->nextToken()) != 6) {
        if (token == 0x4D) {
            parser->nextToken();
            strncpy(imageName, (char*)parser->stringValue, 8);
        } else {
            func_801314D0(parser, token, player, dev);
        }
    }
    if (imageName[0] == '\0') {
        parser->parseError(0x13);
    }
}

void Unk_80129B60::func_80131E44() {
    image = NULL;
    imageName[0] = '\0';
    func_80131AF0();
}

INCLUDE_RODATA("src/seg3/tu_F9800", D_80129B60);

#ifdef NON_MATCHING
Unk_80129B60::~Unk_80129B60() {  // differs: matches; needs its atlas name (_._12Unk_80129B60)
    func_80131C98();
}
#else
INCLUDE_ASM("src/seg3/tu_F9800", func_80131E64);
#endif

#ifdef NON_MATCHING
Unk_80129B60::Unk_80129B60() {  // differs: matches; needs its atlas name (__12Unk_80129B60)
    func_80131E44();
}
#else
INCLUDE_ASM("src/seg3/tu_F9800", func_80131EAC);
#endif
