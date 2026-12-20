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
        flags |= TEXTURE_40;
    }

    u16 fl = flags;
    if ((fl & TEXTURE_COLOR_KEYED) && (ctx->flags & RENDERDEV_COLOR_KEY_ALPHA)) {
        flags = fl | TEXTURE_COLOR_KEY_ALPHA;
    }

    ctx->findFormat(&pf1, &pf2, flags & TEXTURE_COLOR_KEYED);

    s32 a40 = arg2->width;
    s32 a44 = arg2->height;
    create(ctx, &pf2, a40, a44);

    u16 fl2 = flags;
    if (fl2 & TEXTURE_COLOR_KEYED) {
        ColorRGBA mark;
        mark = colorKey;

        if (ctx->flags & RENDERDEV_COLOR_KEY_ALPHA) {
            arg2->keyReplaceColor = gZeroColorKey;
        } else {
            arg2->keyReplaceColor = mark;
        }

        arg2->readToSurface(this, flags & TEXTURE_FLIPPED, (u8*)&mark);
    } else {
        arg2->readToSurface(this, fl2 & TEXTURE_FLIPPED, NULL);
    }
}

u16 GolTexture::getParam() {
    return param;
}

u16 GolTexture::hasParam() {
    return flags & TEXTURE_PARAM;
}

u16 GolTexture::func_80029290() {
    return flags & TEXTURE_2;
}

u16 GolTexture::isFlipped() {
    return flags & TEXTURE_FLIPPED;
}

u16 GolTexture::func_80029278() {
    return flags & TEXTURE_100;
}

u16 GolTexture::func_8002926C() {
    return flags & TEXTURE_200;
}

u16 GolTexture::isBmp() {
    return flags & TEXTURE_BMP;
}

u16 GolTexture::isTga() {
    return flags & TEXTURE_TGA;
}

u16 GolTexture::isColorKeyed() {
    return flags & TEXTURE_COLOR_KEYED;
}

u16 GolTexture::func_8002923C() {
    return flags & TEXTURE_1000;
}

void GolTexture::setColorKey(ColorRGBA* src) {
    colorKey = *src;
    colorKey.a = 0;
    flags |= TEXTURE_COLOR_KEY_SET;
}

void GolTexture::getColorKey(ColorRGBA* dst) {
    *dst = colorKey;
}

void GolTexture::setImageName(GolResourceName* src) {
    imageName = *src;
}

void GolTexture::getImageName(GolResourceName* dst) {
    *dst = imageName;
}

void GolTexture::setFlags(u16 val) {
    flags = val;
}

u16 GolTexture::getFlags() {
    return flags;
}

void GolTexture::setParam(u16 val) {
    param = val;
}

GolTexture::GolTexture() {
    param = 0;
    flags = 0;
}
