#include "common.h"
#include "types/gol_material.h"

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

void GolMaterial::importFrom(GolRenderDeviceCaps* ctx, GolMaterialSettings* src) {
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

    if (this->flags & 0x8) {
        this->texture = src->texture;
        cond = 0;
        if (this->texture->flags & 0x20) {
            u32 masked = ctx->contextFlags & 0x180;
            cond = cond < masked;
        }
        if (cond) {
            cond = 0;
            if (ctx->contextFlags & 0x80) {
                u32 tmp = this->flags & 0x1000;
                cond = tmp < 1;
            }
            if (cond) {
                this->srcBlend = 6;
                this->dstBlend = 8;
                this->flags = (this->flags | 0x112) & ~0x224;
            }
            if (ctx->contextFlags & 0x100) {
                this->alphaFunc = 2;
                this->alphaRef = 0;
                this->flags = (this->flags | 0x40) & ~0x80;
            }
        }
    } else {
        this->texture = NULL;
    }
}

GolMaterial::~GolMaterial() {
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
    this->flags = 0x50A694;
    this->texture = NULL;
    this->alphaRef = 0;
    this->alphaFunc = 0;
    this->dstBlend = 0;
    this->srcBlend = 1;
    this->dstBlend = 0;
}

u32 GolMaterial::func_80021148() {
    return this->flags & 0x200000;
}

u32 GolMaterial::func_80021158() {
    return this->flags & 0x80000;
}

u32 GolMaterial::func_80021168() {
    if (this->texture == NULL) {
        return 1;
    }
    return this->texture->param;
}

void GolMaterial::setTexture(GolTexture* texture) {
    this->texture = texture;
}

GolTexture* GolMaterial::getTexture() {
    return this->texture;
}

u32 GolMaterial::func_80021194() {
    return this->flags & 0x40000;
}

s32 GolMaterial::func_800211A4() {
    return this->unk10;
}

void GolMaterial::func_800211B0(s32 val) {
    this->unk10 = val;
    this->flags |= 0x40000;
}

u32 GolMaterial::getSrcBlend() {
    return this->srcBlend;
}

void GolMaterial::setDstBlend(u8* src) {
    this->dstBlend = *src;
}

u32 GolMaterial::getDstBlend() {
    return this->dstBlend;
}

void GolMaterial::getTextureName(char* dst) {
    memcpy(dst, this->name, 8);
}

void GolMaterial::setTextureName(char* src) {
    memcpy(this->name, src, 8);
}

u32 GolMaterial::getDstBlendFactor() {
    return this->dstBlend;
}

u32 GolMaterial::getSrcBlendFactor() {
    return this->srcBlend;
}

u32 GolMaterial::func_80021254() {
    return this->flags & 0x4000;
}

u32 GolMaterial::isBlendedOrFogged() {
    return this->flags & 0x1100;
}

u32 GolMaterial::isBlended() {
    return this->flags & 0x100;
}

u32 GolMaterial::isAlphaTested() {
    return this->flags & 0x40;
}

u32 GolMaterial::isFogged() {
    return this->flags & 0x1000;
}

u32 GolMaterial::isPointFiltered() {
    return this->flags & 0x800;
}

u32 GolMaterial::func_8002129C() {
    return this->flags & 0x20000;
}

u32 GolMaterial::func_800212AC() {
    return this->flags & 0x10000;
}

u32 GolMaterial::func_800212BC() {
    return this->flags & 0x8000;
}

u32 GolMaterial::func_800212C8() {
    return this->flags & 0x400;
}

u32 GolMaterial::func_800212D4() {
    return this->flags & 0x20;
}

u32 GolMaterial::isDecal() {
    return this->flags & 0x10;
}

u32 GolMaterial::isTextured() {
    return this->flags & 0x8;
}

u32 GolMaterial::isSmoothShaded() {
    return this->flags & 0x4;
}

u32 GolMaterial::isFlatShaded() {
    return this->flags & 0x2;
}

u32 GolMaterial::isUnshaded() {
    return (this->flags & 0x6) == 0;
}

u32 GolMaterial::getAlphaFunc() {
    return this->alphaFunc;
}

u32 GolMaterial::getAlphaRef() {
    return this->alphaRef;
}

void GolMaterial::getColor1(char* dst) {
    memcpy(dst, this->diffuse.c, 4);
}

void GolMaterial::getColor2(char* dst) {
    memcpy(dst, this->ambient.c, 4);
}

u32 GolMaterial::func_80021368() {
    return this->flags & 0x1;
}

u32 GolMaterial::getFlags() {
    return this->flags;
}
