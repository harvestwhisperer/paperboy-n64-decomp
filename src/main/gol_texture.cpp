#include "common.h"
#include "types/gol_texture.h"
#include "types/gol_img_file.h"
#include "types/render/gol_render_device.h"
#include "src/main/gol_texture.h"

const ColorRGBA gZeroColorKey = { 0, 0, 0, 0 };

void GolTexture::loadImage(GolRenderDevice* ctx, GolImgFile* arg2) {
    GolSurfaceFormat pf1;
    GolSurfaceFormat pf2;

    pf1 = arg2->pixelFormat;

    if (ctx->vfunc68()) {
        flags |= 0x40;
    }

    u16 fl = flags;
    if ((fl & 0x20) && (ctx->flags & 0x200)) {
        flags = fl | 0x80;
    }

    ctx->findFormat(&pf1, &pf2, flags & 0x20);

    s32 a40 = arg2->width;
    s32 a44 = arg2->height;
    create(ctx, &pf2, a40, a44);

    u16 fl2 = flags;
    if (fl2 & 0x20) {
        ColorRGBA mark;
        mark = colorKey;

        if (ctx->flags & 0x200) {
            arg2->keyReplaceColor = gZeroColorKey;
        } else {
            arg2->keyReplaceColor = mark;
        }

        arg2->readToSurface(this, flags & 0x4, (u8*)&mark);
    } else {
        arg2->readToSurface(this, fl2 & 0x4, NULL);
    }
}

GolTexture::GolTexture() {
    param = 0;
    flags = 0;
}

void GolTexture::func_80029194(u16 val) {
    param = val;
}

u16 GolTexture::getFlags() {
    return flags;
}

void GolTexture::setFlags(u16 val) {
    flags = val;
}

void GolTexture::func_800291B0(GolResourceName* dst) {
    *dst = imageName;
}

void GolTexture::func_800291D8(GolResourceName* src) {
    imageName = *src;
}

void GolTexture::getColorKey(ColorRGBA* dst) {
    *dst = colorKey;
}

void GolTexture::setColorKey(ColorRGBA* src) {
    colorKey = *src;
    colorKey.a = 0;
    flags |= 0x800;
}

u16 GolTexture::func_8002923C() {
    return flags & 0x1000;
}

u16 GolTexture::isColorKeyed() {
    return flags & 0x20;
}

u16 GolTexture::func_80029254() {
    return flags & 0x10;
}

u16 GolTexture::func_80029260() {
    return flags & 0x8;
}

u16 GolTexture::func_8002926C() {
    return flags & 0x200;
}

u16 GolTexture::func_80029278() {
    return flags & 0x100;
}

u16 GolTexture::isFlipped() {
    return flags & 0x4;
}

u16 GolTexture::func_80029290() {
    return flags & 0x2;
}

u16 GolTexture::func_8002929C() {
    return flags & 0x1;
}

u16 GolTexture::func_800292A8() {
    return param;
}

