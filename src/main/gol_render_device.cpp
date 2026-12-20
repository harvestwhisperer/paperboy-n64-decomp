#include "common.h"
#include "types/scene/n64_skeleton.h"
#include "types/render/gol_render_device.h"
#include "types/surface/tiled_surface.h"
#include "types/n64_material_set.h"
#include "types/gol_font_table.h"
#include "types/gol_texture_set.h"
#include "types/gol_image_database.h"
#include "types/gol_model_entity.h"
#include "src/main/math.h"

void GolRenderDevice::destroyResources() {
    if (this->formats != NULL) {
        delete[] this->formats;
        this->formats = NULL;
    }
    this->formatCount = 0;
    this->lastFormat = 0;
    this->lastRedBits = 0;
    this->lastGreenBits = 0;
    this->lastBlueBits = 0;
    this->lastAlphaBits = 0;
    this->lastIntensityBits = 0;
    this->lastPaletteBits = 0;
    {
        GolMaterialDatabase* n = this->materialSets;
        while (n != NULL) {
            GolMaterialDatabase* next = n->getNext();
            n->clear();
            n = next;
        }
    }
    {
        GolTextureSet* n = this->textureSets;
        while (n != NULL) {
            GolTextureSet* next = n->getNext();
            n->clear();
            n = next;
        }
    }
    {
        GolImageDatabase* n = this->tiledSets;
        while (n != NULL) {
            GolImageDatabase* next = n->getNext();
            n->clear();
            n = next;
        }
    }
    {
        GolFontTable* n = this->fontSets;
        while (n != NULL) {
            GolFontTable* next = n->getNext();
            n->clear();
            n = next;
        }
    }
}

void GolRenderDevice::release() {
    if (this->formats != NULL) {
        delete[] this->formats;
        this->formats = NULL;
    }
    this->formatCount = 0;
    for (GolMaterialDatabase* n = this->materialSets; n != NULL; n = n->getNext()) {
        n->unloadMaterials();
    }
    for (GolTextureSet* n = this->textureSets; n != NULL; n = n->getNext()) {
        n->release();
    }
    for (GolImageDatabase* n = this->tiledSets; n != NULL; n = n->getNext()) {
        n->release();
    }
    for (GolFontTable* n = this->fontSets; n != NULL; n = n->getNext()) {
        n->invalidate();
    }
    this->lastFormat = 0;
    this->lastRedBits = 0;
    this->lastGreenBits = 0;
    this->lastBlueBits = 0;
    this->lastAlphaBits = 0;
    this->lastIntensityBits = 0;
    this->lastPaletteBits = 0;
}

s32 GolRenderDevice::restore() {
    for (GolImageDatabase* n = this->tiledSets; n != NULL; n = n->getNext()) {
        n->restore();
    }
    for (GolTextureSet* n = this->textureSets; n != NULL; n = n->getNext()) {
        n->restore();
    }
    for (GolMaterialDatabase* n = this->materialSets; n != NULL; n = n->getNext()) {
        n->reloadMaterials();
    }
    for (GolFontTable* n = this->fontSets; n != NULL; n = n->getNext()) {
        n->restore();
    }
    return 0;
}

void GolRenderDevice::findFormat(GolSurfaceFormat* req, GolSurfaceFormat* out, s32 flag) {
    u32 r = req->bitWidthMaskRed();
    u32 g = req->bitWidthMaskGreen();
    u32 b = req->bitWidthMaskBlue();
    u32 a = req->bitWidthMaskAlpha();
    u32 u = req->bitWidthMaskIntensity();
    u32 p = req->bitWidthPaletteMask();
    u32 depth = req->bitDepth;
    u32 i;

    if (this->lastRedBits == r && this->lastGreenBits == g && this->lastBlueBits == b && this->lastAlphaBits == a && this->lastIntensityBits == u && this->lastPaletteBits == p) {
        *out = this->formats[this->lastFormat];
        return;
    }
    this->lastRedBits = r;
    this->lastGreenBits = g;
    this->lastBlueBits = b;
    this->lastAlphaBits = a;
    this->lastIntensityBits = u;
    this->lastPaletteBits = p;

    if (a != 0) {
        if (p != 0) {
            // (M) exact depth + palette + alpha
            for (i = 0; i < this->formatCount; i++) {
                if (this->formats[i].bitDepth == depth) {
                    s32 matches = this->formats[i].bitWidthPaletteMask() == p && this->formats[i].bitWidthMaskAlpha() == a;
                    if (matches) {
                        *out = this->formats[i];
                        this->lastFormat = i;
                        return;
                    }
                }
            }
        } else if (u != 0) {
            // (L) exact depth + lastRedBits + alpha
            for (i = 0; i < this->formatCount; i++) {
                if (this->formats[i].bitDepth == depth) {
                    s32 matches = this->formats[i].bitWidthMaskIntensity() == u && this->formats[i].bitWidthMaskAlpha() == a;
                    if (matches) {
                        *out = this->formats[i];
                        this->lastFormat = i;
                        return;
                    }
                }
            }
        } else {
            // (K) exact depth + RGB widths + alpha
            for (i = 0; i < this->formatCount; i++) {
                if (this->formats[i].bitDepth == depth) {
                    s32 matches = this->formats[i].bitWidthMaskRed() == r && this->formats[i].bitWidthMaskGreen() == g && this->formats[i].bitWidthMaskBlue() == b && this->formats[i].bitWidthMaskAlpha() == a;
                    if (matches) {
                        *out = this->formats[i];
                        this->lastFormat = i;
                        return;
                    }
                }
            }
        }
    } else {
        if (p != 0) {
            // (G) exact depth + palette
            for (i = 0; i < this->formatCount; i++) {
                if (this->formats[i].bitDepth == depth) {
                    s32 matches = this->formats[i].bitWidthPaletteMask() == p;
                    if (matches) {
                        *out = this->formats[i];
                        this->lastFormat = i;
                        return;
                    }
                }
            }
        } else if (u != 0) {
            // (D) exact depth + lastRedBits
            for (i = 0; i < this->formatCount; i++) {
                if (this->formats[i].bitDepth == depth) {
                    s32 matches = this->formats[i].bitWidthMaskIntensity() == u;
                    if (matches) {
                        *out = this->formats[i];
                        this->lastFormat = i;
                        return;
                    }
                }
            }
        } else {
            // (A) exact RGB mask values + depth
            for (i = 0; i < this->formatCount; i++) {
                if (this->formats[i].bitDepth == depth) {
                    s32 matches = this->formats[i].maskRed == req->maskRed && this->formats[i].maskGreen == req->maskGreen && this->formats[i].maskBlue == req->maskBlue;
                    if (matches) {
                        *out = this->formats[i];
                        this->lastFormat = i;
                        return;
                    }
                }
            }
            // (B) depth + RGB widths
            for (i = 0; i < this->formatCount; i++) {
                if (this->formats[i].bitDepth == depth) {
                    s32 matches = this->formats[i].bitWidthMaskRed() == r && this->formats[i].bitWidthMaskGreen() == g && this->formats[i].bitWidthMaskBlue() == b;
                    if (matches) {
                        *out = this->formats[i];
                        this->lastFormat = i;
                        return;
                    }
                }
            }
        }
    }

    // Fuzzy level (block_67)
    if (a != 0) {
        if (p != 0) {
            // (Q) depth > + palette >= + alpha >=
            for (i = 0; i < this->formatCount; i++) {
                if (depth < this->formats[i].bitDepth) {
                    s32 matches = this->formats[i].bitWidthPaletteMask() >= p && this->formats[i].bitWidthMaskAlpha() >= a;
                    if (matches) {
                        *out = this->formats[i];
                        this->lastFormat = i;
                        return;
                    }
                }
            }
            // (R) depth >= 16 + RGB >= 5 + alpha >=
            for (i = 0; i < this->formatCount; i++) {
                if (this->formats[i].bitDepth >= 16) {
                    s32 matches = this->formats[i].bitWidthMaskRed() >= 5u && this->formats[i].bitWidthMaskGreen() >= 5u && this->formats[i].bitWidthMaskBlue() >= 5u && this->formats[i].bitWidthMaskAlpha() >= a;
                    if (matches) {
                        *out = this->formats[i];
                        this->lastFormat = i;
                        return;
                    }
                }
            }
        } else if (u != 0) {
            // (O) depth > + lastRedBits >= + alpha >=
            for (i = 0; i < this->formatCount; i++) {
                if (depth < this->formats[i].bitDepth) {
                    s32 matches = this->formats[i].bitWidthMaskIntensity() >= u && this->formats[i].bitWidthMaskAlpha() >= a;
                    if (matches) {
                        *out = this->formats[i];
                        this->lastFormat = i;
                        return;
                    }
                }
            }
            // (P) depth > + RGB >= u + alpha >=
            for (i = 0; i < this->formatCount; i++) {
                if (depth < this->formats[i].bitDepth) {
                    s32 matches = this->formats[i].bitWidthMaskRed() >= u && this->formats[i].bitWidthMaskGreen() >= u && this->formats[i].bitWidthMaskBlue() >= u && this->formats[i].bitWidthMaskAlpha() >= a;
                    if (matches) {
                        *out = this->formats[i];
                        this->lastFormat = i;
                        return;
                    }
                }
            }
        } else {
            // (N) depth > + RGB >= + alpha >=
            for (i = 0; i < this->formatCount; i++) {
                if (depth < this->formats[i].bitDepth) {
                    s32 matches = this->formats[i].bitWidthMaskRed() >= r && this->formats[i].bitWidthMaskGreen() >= g && this->formats[i].bitWidthMaskBlue() >= b && this->formats[i].bitWidthMaskAlpha() >= a;
                    if (matches) {
                        *out = this->formats[i];
                        this->lastFormat = i;
                        return;
                    }
                }
            }
        }
    } else {
        if (p != 0) {
            // (H) p<8 special: depth < 16 + palette >=
            if (p < 8)
                for (i = 0; i < this->formatCount; i++) {
                    if (this->formats[i].bitDepth < 16) {
                        u32 width = this->formats[i].bitWidthPaletteMask();
                        if (width >= p) {
                            *out = this->formats[i];
                            this->lastFormat = i;
                            return;
                        }
                    }
                }
            // (I) depth == 16 + RGB >= 5
            for (i = 0; i < this->formatCount; i++) {
                if (this->formats[i].bitDepth == 16) {
                    s32 matches = this->formats[i].bitWidthMaskRed() >= 5u && this->formats[i].bitWidthMaskGreen() >= 5u && this->formats[i].bitWidthMaskBlue() >= 5u;
                    if (matches) {
                        *out = this->formats[i];
                        this->lastFormat = i;
                        return;
                    }
                }
            }
        } else if (u != 0) {
            // (E) depth > + lastRedBits >=
            for (i = 0; i < this->formatCount; i++) {
                if (depth < this->formats[i].bitDepth) {
                    u32 width = this->formats[i].bitWidthMaskIntensity();
                    if (width >= u) {
                        *out = this->formats[i];
                        this->lastFormat = i;
                        return;
                    }
                }
            }
            // (F) depth > + RGB >= u
            for (i = 0; i < this->formatCount; i++) {
                if (depth < this->formats[i].bitDepth) {
                    s32 matches = this->formats[i].bitWidthMaskRed() >= u && this->formats[i].bitWidthMaskGreen() >= u && this->formats[i].bitWidthMaskBlue() >= u;
                    if (matches) {
                        *out = this->formats[i];
                        this->lastFormat = i;
                        return;
                    }
                }
            }
        } else {
            // (C) depth > + RGB >=
            for (i = 0; i < this->formatCount; i++) {
                if (depth < this->formats[i].bitDepth) {
                    s32 matches = this->formats[i].bitWidthMaskRed() >= r && this->formats[i].bitWidthMaskGreen() >= g && this->formats[i].bitWidthMaskBlue() >= b;
                    if (matches) {
                        *out = this->formats[i];
                        this->lastFormat = i;
                        return;
                    }
                }
            }
        }
    }

    // block_159
    if (a != 0) {
        // (S) alpha >= 4
        if (a >= 4)
            for (i = 0; i < this->formatCount; i++) {
                if (this->formats[i].bitWidthMaskAlpha() >= 4u) {
                    *out = this->formats[i];
                    this->lastFormat = i;
                    return;
                }
            }
        // (T) alpha != 0
        for (i = 0; i < this->formatCount; i++) {
            if (this->formats[i].bitWidthMaskAlpha() != 0) {
                *out = this->formats[i];
                this->lastFormat = i;
                return;
            }
        }
    } else {
        // (J) depth >= 15 + RGB >= 5
        for (i = 0; i < this->formatCount; i++) {
            if (this->formats[i].bitDepth >= 15) {
                s32 matches = this->formats[i].bitWidthMaskRed() >= 5u && this->formats[i].bitWidthMaskGreen() >= 5u && this->formats[i].bitWidthMaskBlue() >= 5u;
                if (matches) {
                    *out = this->formats[i];
                    this->lastFormat = i;
                    return;
                }
            }
        }
    }

    // (U) same depth
    for (i = 0; i < this->formatCount; i++) {
        u32 entryDepth = this->formats[i].bitDepth;
        if (entryDepth == depth) {
            *out = this->formats[i];
            this->lastFormat = i;
            return;
        }
    }
    // (V) larger depth
    for (i = 0; i < this->formatCount; i++) {
        u32 entryDepth = this->formats[i].bitDepth;
        if (depth < entryDepth) {
            *out = this->formats[i];
            this->lastFormat = i;
            return;
        }
    }

    // (W) entry[0] + cache reset
    *out = this->formats[0];
    this->lastFormat = 0;
    this->lastRedBits = 0;
    this->lastGreenBits = 0;
    this->lastBlueBits = 0;
    this->lastAlphaBits = 0;
    this->lastIntensityBits = 0;
    this->lastPaletteBits = 0;
}

void GolRenderDevice::drawModelEnvMapped(GolModelEntity* arg1) {
    f32 fv1, fv0;
    GolWorldEntity_FrustumDirs geom;
    Vec3f sp38;
    Vec3f sp48;

    arg1->testFrustum(&this->frustum, &geom);
    if (geom.result != 0) {
        GolSkeletonBase* item = arg1->getSkeleton(geom.lod);
        if (item == NULL) {
            arg1->getAxes(&geom.vec_a, &geom.vec_b);
        } else {
            arg1->poseSkeleton(geom.lod);
            GolTransformBase* xf = item->getTransform(0);
            xf->getRightForward(&sp38.x, &sp48.x);
            arg1->localToWorldDir(&sp38, &geom.vec_a);
            arg1->localToWorldDir(&sp48, &geom.vec_b);
        }
        if (geom.vec_a.x != 0.0f || geom.vec_a.y != 0.0f) {
            f32 buf[2];
            buf[0] = geom.vec_a.x;
            buf[1] = geom.vec_a.y;
            vec2_normalize(buf, buf);
            s32 idx_x = ((s32)((buf[0] + 1.0f) * 511.5f)) & (ACOS_TABLE_SIZE - 1);
            fv1 = gAcosTable[idx_x] * 0.31830987f * 0.5f;
            if (buf[1] < 0.0f) {
                fv1 = 1.0f - fv1;
            }
            s32 idx_z = ((s32)((geom.vec_b.z + 1.0f) * 511.5f)) & (ACOS_TABLE_SIZE - 1);
            fv0 = gAcosTable[idx_z] * 0.31830987f;
        } else {
            fv1 = 0.0f;
            fv0 = 0.5f;
        }
        this->drawModelScrolled(arg1, fv1, fv0);
    }
}

void GolRenderDevice::drawModelEnvMappedAxes(GolModelEntity* arg1, Vec3f* arg2, Vec3f* arg3, Vec3f* arg4) {
    GolWorldEntity_FrustumDirs geom;
    Vec3f sp38, sp48;
    f32 fv1, fv0;

    arg1->testFrustum(&this->frustum, &geom);
    if (geom.result != 0) {
        arg1->getAxes(&geom.vec_a, &geom.vec_b);
        f32 dot = geom.vec_a.x * arg4->x + geom.vec_a.y * arg4->y + geom.vec_a.z * arg4->z;
        sp48.x = arg4->x * dot;
        sp48.y = arg4->y * dot;
        sp48.z = arg4->z * dot;
        sp38.x = geom.vec_a.x - sp48.x;
        sp38.y = geom.vec_a.y - sp48.y;
        sp38.z = geom.vec_a.z - sp48.z;
        if (sp38.x != 0.0f || sp38.y != 0.0f || sp38.z != 0.0f) {
            vec3_normalize(&sp38, &sp38);
            dot = sp38.x * arg2->x + sp38.y * arg2->y + sp38.z * arg2->z;
            s32 idx_a = ((s32)((dot + 1.0f) * 511.5f)) & (ACOS_TABLE_SIZE - 1);
            f32 lut_a = gAcosTable[idx_a] * 0.31830987f;
            dot = sp38.x * arg3->x + sp38.y * arg3->y + sp38.z * arg3->z;
            fv1 = lut_a * 0.5f;
            if (dot < 0.0f) {
                fv1 = 1.0f - fv1;
            }
            fv0 = gAcosTable[(((s32)(((geom.vec_b.x * arg4->x + geom.vec_b.y * arg4->y + geom.vec_b.z * arg4->z) + 1.0f) * 511.5f)) & (ACOS_TABLE_SIZE - 1))] * 0.31830987f;
        } else {
            fv1 = 0.0f;
            fv0 = 0.5f;
        }
        this->drawModelScrolled(arg1, fv1, fv0);
    }
}

void GolRenderDevice::setNext(GolRenderDevice* v) {
    this->next = v;
}

GolRenderDevice* GolRenderDevice::getNext() {
    return this->next;
}

s32 GolRenderDevice::isOpen() {
    return this->flags & RENDERDEV_OPEN;
}

s32 GolRenderDevice::hasZBuffer() {
    return this->flags & RENDERDEV_ZBUFFER;
}

s32 GolRenderDevice::isZBufferEnabled() {
    return this->flags & RENDERDEV_ZBUFFER_ON;
}

s32 GolRenderDevice::isAntiAliased() {
    return this->flags & RENDERDEV_ANTI_ALIAS;
}

s32 GolRenderDevice::drawsColorKey() {
    return this->flags & (RENDERDEV_COLOR_KEY_BLEND | RENDERDEV_COLOR_KEY_TEST);
}

s32 GolRenderDevice::blendsColorKey() {
    return this->flags & RENDERDEV_COLOR_KEY_BLEND;
}

s32 GolRenderDevice::alphaTestsColorKey() {
    return this->flags & RENDERDEV_COLOR_KEY_TEST;
}

s32 GolRenderDevice::usesAlphaColorKey() {
    return this->flags & RENDERDEV_COLOR_KEY_ALPHA;
}

s32 GolRenderDevice::func_80026AC4() {
    return this->flags & RENDERDEV_800;
}

s32 GolRenderDevice::func_80026AB8() {
    return this->flags & RENDERDEV_1000;
}

void GolRenderDevice::getCameraFrustum(FrustumData* dst) {
    memcpy(dst, &this->camera->frustum, sizeof(FrustumData));
}

GolCameraBase* GolRenderDevice::getCamera() {
    return this->camera;
}

ColorRGBA* GolRenderDevice::getAmbientLight() {
    return this->ambientLight;
}

s32 GolRenderDevice::getLightCount() {
    return this->lightCount;
}

DirectionalLight* GolRenderDevice::getLight(s32 i) {
    return this->lights[i];
}

FrustumData* GolRenderDevice::getFrustum() {
    return &this->frustum;
}

void GolRenderDevice::getCameraFarFrustum(FrustumFarData* dst) {
    memcpy(dst, &this->camera->frustum, sizeof(FrustumFarData));
}

void GolRenderDevice::getCameraPosition(f32* vec) {
    this->camera->node->getPosition(vec);
}

s32 GolRenderDevice::hasAlphaOverride() {
    return this->flags & RENDERDEV_ALPHA_OVERRIDE;
}

u16 GolRenderDevice::getAlphaOverrideMode() {
    return this->alphaOverrideMode;
}

u16 GolRenderDevice::getAlphaOverride() {
    return this->alphaOverride;
}

s32 GolRenderDevice::hasLights() {
    return this->flags & RENDERDEV_LIGHTS;
}

s32 GolRenderDevice::func_8002695C() {
    return this->flags & RENDERDEV_10000;
}

s32 GolRenderDevice::func_8002694C() {
    return this->flags & RENDERDEV_20000;
}

s32 GolRenderDevice::func_8002693C() {
    return this->flags & RENDERDEV_40000;
}

s32 GolRenderDevice::func_8002692C() {
    return this->flags & RENDERDEV_80000;
}

GolRenderDevice::GolRenderDevice() {
    lastFormat = 0;
    lastRedBits = 0;
    lastGreenBits = 0;
    lastBlueBits = 0;
    lastAlphaBits = 0;
    lastIntensityBits = 0;
    lastPaletteBits = 0;
    formatCount = 0;
    formats = 0;
    textureSets = 0;
    materialSets = 0;
    tiledSets = 0;
    fontSets = 0;
    next = NULL;
    camera = 0;
    flags = 0;
    alphaOverride = 0;
    memset(&this->frustum, 0, sizeof(FrustumData));
    lightCount = 0;
    ambientLight = 0;
    memset(lights, 0, sizeof(lights));
    lights[0] = 0;
}

GolRenderDevice::~GolRenderDevice() {
    this->destroyResources();
}

void GolRenderDevice::addFontSet(GolFontTable* node) {
    node->next = this->fontSets;
    this->fontSets = node;
}

void GolRenderDevice::removeFontSet(GolFontTable* node) {
    GolRenderDevice* self = this;
    GolFontTable* head = self->fontSets;
    if (head == NULL)
        return;
    if (node == head) {
        self->fontSets = node->next;
        return;
    }
    GolFontTable* prev = head;
    GolFontTable* curr = head->next;
    while (curr != NULL) {
        if (curr == node) {
            prev->next = curr->next;
            curr->next = NULL;
            return;
        }
        GolFontTable* next = curr->next;
        prev = curr;
        curr = next;
    }
}

GolFontBase* GolRenderDevice::findFont(const char* arg) {
    GolRenderDevice* self = this;
    GolFontTable* n = self->fontSets;
    GolFontBase* result;
    while (1) {
        if (n == NULL) {
            result = NULL;
            break;
        }
        if (n->entries == NULL)
            result = NULL;
        else
            result = (GolFontBase*)n->findByName(arg);
        if (result != NULL)
            break;
        n = n->next;
    }
    return result;
}

void GolRenderDevice::addTiledSet(GolImageDatabase* node) {
    node->next = this->tiledSets;
    this->tiledSets = node;
}

void GolRenderDevice::removeTiledSet(GolImageDatabase* node) {
    GolRenderDevice* self = this;
    GolImageDatabase* head = self->tiledSets;
    if (head == NULL)
        return;
    if (node == head) {
        self->tiledSets = node->next;
        return;
    }
    GolImageDatabase* prev = head;
    GolImageDatabase* curr = head->next;
    while (curr != NULL) {
        if (curr == node) {
            prev->next = curr->next;
            curr->next = NULL;
            return;
        }
        GolImageDatabase* next = curr->next;
        prev = curr;
        curr = next;
    }
}

TiledSurface* GolRenderDevice::findTiledSurface(const char* arg) {
    GolRenderDevice* self = this;
    GolImageDatabase* n = self->tiledSets;
    TiledSurface* result;
    while (1) {
        if (n == NULL) {
            result = NULL;
            break;
        }
        if (n->entries == NULL)
            result = NULL;
        else
            result = (TiledSurface*)n->findByName(arg);
        if (result != NULL)
            break;
        n = n->next;
    }
    return result;
}

void GolRenderDevice::addTextureSet(GolTextureSet* node) {
    node->next = this->textureSets;
    this->textureSets = node;
}

void GolRenderDevice::removeTextureSet(GolTextureSet* node) {
    GolRenderDevice* self = this;
    GolTextureSet* head = self->textureSets;
    if (head == NULL)
        return;
    if (node == head) {
        self->textureSets = node->next;
        return;
    }
    GolTextureSet* prev = head;
    GolTextureSet* curr = head->next;
    while (curr != NULL) {
        if (curr == node) {
            prev->next = curr->next;
            curr->next = NULL;
            return;
        }
        GolTextureSet* next = curr->next;
        prev = curr;
        curr = next;
    }
}

GolTexture* GolRenderDevice::findTexture(const char* arg) {
    GolRenderDevice* self = this;
    GolTextureSet* n = self->textureSets;
    GolTexture* result;
    while (1) {
        if (n == NULL) {
            result = NULL;
            break;
        }
        if (n->entries == NULL)
            result = NULL;
        else
            result = (GolTexture*)n->findByName(arg);
        if (result != NULL)
            break;
        n = n->next;
    }
    return result;
}

void GolRenderDevice::addMaterialSet(GolMaterialDatabase* node) {
    node->next = this->materialSets;
    this->materialSets = node;
}

void GolRenderDevice::removeMaterialSet(GolMaterialDatabase* node) {
    GolRenderDevice* self = this;
    GolMaterialDatabase* head = self->materialSets;
    if (head == NULL)
        return;
    if (node == head) {
        self->materialSets = node->next;
        return;
    }
    GolMaterialDatabase* prev = head;
    GolMaterialDatabase* curr = head->next;
    while (curr != NULL) {
        if (curr == node) {
            prev->next = curr->next;
            curr->next = NULL;
            return;
        }
        GolMaterialDatabase* next = curr->next;
        prev = curr;
        curr = next;
    }
}

GolMaterial* GolRenderDevice::findMaterial(const char* arg) {
    GolRenderDevice* self = this;
    GolMaterialDatabase* n = self->materialSets;
    GolMaterial* result;
    while (1) {
        if (n == NULL) {
            result = NULL;
            break;
        }
        if (n->entries == NULL)
            result = NULL;
        else
            result = (GolMaterial*)n->findByName(arg);
        if (result != NULL)
            break;
        n = n->next;
    }
    return result;
}

s32 GolRenderDevice::vfunc68() {
    return 0;
}

void GolRenderDevice::waitIdle() {
}

void GolRenderDevice::drawModelTransformed(GolModelEntity*, DrawCallback*, s32) {
}

void GolRenderDevice::vfunc38() {
}

void GolRenderDevice::drawModelWithCallback(GolModelEntity*, DrawCallback*, s32) {
}

void GolRenderDevice::vfunc40() {
}

void GolRenderDevice::drawModelScrolled(GolModelEntity* entity, f32 f1, f32 f2) {
    this->drawModel(entity);
}

void GolRenderDevice::setAlphaOverride(s32 a, s32 b) {
    this->alphaOverride = a;
    this->alphaOverrideMode = b;
    this->flags |= RENDERDEV_ALPHA_OVERRIDE;
}

void GolRenderDevice::clearAlphaOverride() {
    this->flags &= ~RENDERDEV_ALPHA_OVERRIDE;
}

void GolRenderDevice::vfunc48(const char* src) {
    memcpy(&this->unk114, src, 4);
    this->flags |= RENDERDEV_80000;
}

void GolRenderDevice::vfunc49() {
    this->flags &= ~RENDERDEV_80000;
}

void GolRenderDevice::clearLights() {
    this->lightCount = 0;
    this->ambientLight = 0;
    this->lights[0] = 0;
    this->flags &= ~RENDERDEV_LIGHTS;
}

void GolRenderDevice::setAmbientLight(ColorRGBA* color) {
    this->ambientLight = color;
    this->flags |= RENDERDEV_LIGHTS;
}

void GolRenderDevice::addLight(DirectionalLight* light) {
    if (this->lightCount < 3) {
        this->flags |= RENDERDEV_LIGHTS;
        this->lights[this->lightCount++] = light;
    }
}

void GolRenderDevice::vfunc25() {
}

void GolRenderDevice::vfunc50() {
}

void GolRenderDevice::vfunc51() {
}

void GolRenderDevice::vfunc14() {
}

void GolRenderDevice::vfunc15() {
}

void GolRenderDevice::vfunc59(s32) {
}

void GolRenderDevice::vfunc16() {
}

void GolRenderDevice::vfunc17() {
}

void GolRenderDevice::vfunc18() {
    this->flags |= RENDERDEV_40000;
}

void GolRenderDevice::vfunc19() {
    this->flags &= ~RENDERDEV_40000;
}

s32 GolRenderDevice::vfunc20() {
    return 0;
}

void GolRenderDevice::vfunc21() {
}

void GolRenderDevice::beginSceneOn(UNK, s32 flags) {
    this->beginScene(flags);
}

void GolRenderDevice::detachCamera() {
    this->camera = 0;
}
