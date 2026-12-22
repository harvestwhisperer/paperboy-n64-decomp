#include "common.h"
#include "types/render/gol_render_device.h"
#include "types/gol_material.h"

u32 GolMaterial::getFlags() {
    return this->flags;
}

u32 GolMaterial::isLoaded() {
    return this->flags & MATERIAL_LOADED;
}

void GolMaterial::getAmbient(char* dst) {
    memcpy(dst, this->ambient.c, 4);
}

void GolMaterial::getDiffuse(char* dst) {
    memcpy(dst, this->diffuse.c, 4);
}

u32 GolMaterial::getAlphaRef() {
    return this->alphaRef;
}

u32 GolMaterial::getAlphaFunc() {
    return this->alphaFunc;
}

u32 GolMaterial::isUnshaded() {
    return (this->flags & (MATERIAL_FLAT | MATERIAL_SMOOTH)) == 0;
}

u32 GolMaterial::isFlatShaded() {
    return this->flags & MATERIAL_FLAT;
}

u32 GolMaterial::isSmoothShaded() {
    return this->flags & MATERIAL_SMOOTH;
}

u32 GolMaterial::isTextured() {
    return this->flags & MATERIAL_TEXTURED;
}

u32 GolMaterial::isDecal() {
    return this->flags & MATERIAL_DECAL;
}

u32 GolMaterial::isModulated() {
    return this->flags & MATERIAL_MODULATE;
}

u32 GolMaterial::isBilinear() {
    return this->flags & MATERIAL_BILINEAR;
}

u32 GolMaterial::func_800212BC() {
    return this->flags & MATERIAL_8000;
}

u32 GolMaterial::func_800212AC() {
    return this->flags & MATERIAL_10000;
}

u32 GolMaterial::func_8002129C() {
    return this->flags & MATERIAL_20000;
}

u32 GolMaterial::isPointFiltered() {
    return this->flags & MATERIAL_POINT;
}

u32 GolMaterial::isFogged() {
    return this->flags & MATERIAL_FOG;
}

u32 GolMaterial::isAlphaTested() {
    return this->flags & MATERIAL_ALPHA_TEST;
}

u32 GolMaterial::isBlended() {
    return this->flags & MATERIAL_BLEND;
}

u32 GolMaterial::isBlendedOrFogged() {
    return this->flags & (MATERIAL_BLEND | MATERIAL_FOG);
}

u32 GolMaterial::func_80021254() {
    return this->flags & MATERIAL_4000;
}

u32 GolMaterial::getSrcBlendFactor() {
    return this->srcBlend;
}

u32 GolMaterial::getDstBlendFactor() {
    return this->dstBlend;
}

void GolMaterial::setName(char* src) {
    memcpy(this->name, src, 8);
}

void GolMaterial::getName(char* dst) {
    memcpy(dst, this->name, 8);
}

u32 GolMaterial::getDstBlend() {
    return this->dstBlend;
}

void GolMaterial::setDstBlend(u8* src) {
    this->dstBlend = *src;
}

u32 GolMaterial::getSrcBlend() {
    return this->srcBlend;
}

void GolMaterial::func_800211B0(s32 val) {
    this->unk10 = val;
    this->flags |= MATERIAL_GROUND;
}

s32 GolMaterial::func_800211A4() {
    return this->unk10;
}

u32 GolMaterial::func_80021194() {
    return this->flags & MATERIAL_GROUND;
}

GolTexture* GolMaterial::getTexture() {
    return this->texture;
}

void GolMaterial::setTexture(GolTexture* texture) {
    this->texture = texture;
}

u32 GolMaterial::getTextureParam() {
    if (this->texture == NULL) {
        return 1;
    }
    return this->texture->param;
}

u32 GolMaterial::func_80021158() {
    return this->flags & MATERIAL_80000;
}

u32 GolMaterial::func_80021148() {
    return this->flags & MATERIAL_200000;
}

GolMaterial::GolMaterial() {
    this->diffuse.c[0] = (char)0xFF;
    this->diffuse.c[1] = (char)0xFF;
    this->diffuse.c[2] = (char)0xFF;
    this->diffuse.c[3] = (char)0xFF;
    this->ambient.c[0] = (char)0xFF;
    this->ambient.c[1] = (char)0xFF;
    this->ambient.c[2] = (char)0xFF;
    this->ambient.c[3] = (char)0xFF;
    this->unk10 = 0;
    this->flags = MATERIAL_DEFAULT;
    this->texture = NULL;
    this->alphaRef = 0;
    this->alphaFunc = 0;
    this->dstBlend = BLEND_ZERO;
    this->srcBlend = BLEND_ONE;
    this->dstBlend = BLEND_ZERO;
}

GolMaterial::~GolMaterial() {
}

void GolMaterial::importFrom(GolRenderDevice* ctx, GolMaterialSettings* src) {
    s32 cond;
    this->ambient = src->ambient;
    this->diffuse = src->diffuse;
    this->flags = src->flags;
    this->alphaFunc = src->alphaFunc;
    this->alphaRef = src->alphaRef;
    this->srcBlend = src->srcBlend;
    this->srcBlend = src->srcBlend;
    this->dstBlend = src->dstBlend;
    this->dstBlend = src->dstBlend;

    if (this->flags & MATERIAL_TEXTURED) {
        this->texture = src->texture;
        cond = 0;
        if (this->texture->flags & TEXTURE_COLOR_KEYED) {
            u32 masked = ctx->flags & (RENDERDEV_COLOR_KEY_BLEND | RENDERDEV_COLOR_KEY_TEST);
            cond = cond < masked;
        }
        if (cond) {
            cond = 0;
            if (ctx->flags & RENDERDEV_COLOR_KEY_BLEND) {
                u32 tmp = this->flags & MATERIAL_FOG;
                cond = tmp < 1;
            }
            if (cond) {
                this->srcBlend = BLEND_SRC_ALPHA;
                this->dstBlend = BLEND_INV_SRC_ALPHA;
                this->flags = (this->flags | MATERIAL_FLAT | MATERIAL_DECAL | MATERIAL_BLEND) &
                              ~(MATERIAL_SMOOTH | MATERIAL_MODULATE | MATERIAL_NO_BLEND);
            }
            if (ctx->flags & RENDERDEV_COLOR_KEY_TEST) {
                this->alphaFunc = 2;
                this->alphaRef = 0;
                this->flags = (this->flags | MATERIAL_ALPHA_TEST) & ~MATERIAL_NO_ALPHA_TEST;
            }
        }
    } else {
        this->texture = NULL;
    }
}

void GolMaterial::exportTo(GolMaterialSettings* dst) {
    dst->flags = this->flags;
    dst->texture = this->texture;
    char* d = (char*)dst;
    memcpy(d + 8, this->ambient.c, 4);
    memcpy(d + 12, this->diffuse.c, 4);
    dst->alphaFunc = this->alphaFunc;
    dst->alphaRef = this->alphaRef;
    dst->srcBlend = this->srcBlend;
    dst->srcBlend = this->srcBlend;
    dst->dstBlend = this->dstBlend;
    dst->dstBlend = this->dstBlend;
}
