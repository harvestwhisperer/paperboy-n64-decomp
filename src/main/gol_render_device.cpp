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
    GolRenderDevice* self = this;
    if (self->unk30 != NULL) {
        delete[] self->unk30;
        self->unk30 = NULL;
    }
    self->unk2C = 0;
    self->unkC = 0;
    self->unk10 = 0;
    self->unk14 = 0;
    self->unk18 = 0;
    self->unk1C = 0;
    self->unk20 = 0;
    self->unk24 = 0;
    {
        GolMaterialDatabase* n = self->materialSets;
        while (n != NULL) {
            GolMaterialDatabase* next = n->next;
            n->clear();
            n = next;
        }
    }
    {
        GolTextureSet* n = self->textureSets;
        while (n != NULL) {
            GolTextureSet* next = n->next;
            n->clear();
            n = next;
        }
    }
    {
        GolImageDatabase* n = self->tiledSets;
        while (n != NULL) {
            GolImageDatabase* next = n->next;
            n->clear();
            n = next;
        }
    }
    {
        GolFontTable* n = self->fontSets;
        while (n != NULL) {
            GolFontTable* next = n->next;
            n->clear();
            n = next;
        }
    }
}

void GolRenderDevice::release() {
    GolRenderDevice* self = this;
    if (self->unk30 != NULL) {
        delete[] self->unk30;
        self->unk30 = NULL;
    }
    self->unk2C = 0;
    {
        GolMaterialDatabase* n = self->materialSets;
        while (n != NULL) {
            n->unloadMaterials();
            n = n->next;
        }
    }
    {
        GolTextureSet* n = self->textureSets;
        while (n != NULL) {
            n->release();
            n = n->next;
        }
    }
    {
        GolImageDatabase* n = self->tiledSets;
        while (n != NULL) {
            n->release();
            n = n->next;
        }
    }
    {
        GolFontTable* n = self->fontSets;
        while (n != NULL) {
            n->invalidate();
            n = n->next;
        }
    }
    self->unkC = 0;
    self->unk10 = 0;
    self->unk14 = 0;
    self->unk18 = 0;
    self->unk1C = 0;
    self->unk20 = 0;
    self->unk24 = 0;
}

s32 GolRenderDevice::restore() {
    GolRenderDevice* self = this;
    {
        GolImageDatabase* n = self->tiledSets;
        while (n != NULL) {
            n->restore();
            n = n->next;
        }
    }
    {
        GolTextureSet* n = self->textureSets;
        while (n != NULL) {
            n->restore();
            n = n->next;
        }
    }
    {
        GolMaterialDatabase* n = self->materialSets;
        while (n != NULL) {
            n->reloadMaterials();
            n = n->next;
        }
    }
    {
        GolFontTable* n = self->fontSets;
        while (n != NULL) {
            n->restore();
            n = n->next;
        }
    }
    return 0;
}

void GolRenderDevice::findFormat(GolSurfaceFormat* req, GolSurfaceFormat* out, s32 flag) {
    u32 r = req->bitWidthMaskRed();
    u32 g = req->bitWidthMaskGreen();
    u32 b = req->bitWidthMaskBlue();
    u32 a = req->bitWidthMaskAlpha();
    u32 u = req->bitWidthUnk10();
    u32 p = req->bitWidthPaletteMask();
    u32 depth = req->bitDepth;
    u32 i;

    if (this->unk10 == r && this->unk14 == g && this->unk18 == b && this->unk1C == a && this->unk20 == u && this->unk24 == p) {
        *out = this->unk30[this->unkC];
        return;
    }
    this->unk10 = r;
    this->unk14 = g;
    this->unk18 = b;
    this->unk1C = a;
    this->unk20 = u;
    this->unk24 = p;

    if (a != 0) {
        if (p != 0) {
            // (M) exact depth + palette + alpha
            for (i = 0; i < this->unk2C; i++) {
                if (this->unk30[i].bitDepth == depth) {
                    s32 matches = this->unk30[i].bitWidthPaletteMask() == p && this->unk30[i].bitWidthMaskAlpha() == a;
                    if (matches) {
                        *out = this->unk30[i];
                        this->unkC = i;
                        return;
                    }
                }
            }
        } else if (u != 0) {
            // (L) exact depth + unk10 + alpha
            for (i = 0; i < this->unk2C; i++) {
                if (this->unk30[i].bitDepth == depth) {
                    s32 matches = this->unk30[i].bitWidthUnk10() == u && this->unk30[i].bitWidthMaskAlpha() == a;
                    if (matches) {
                        *out = this->unk30[i];
                        this->unkC = i;
                        return;
                    }
                }
            }
        } else {
            // (K) exact depth + RGB widths + alpha
            for (i = 0; i < this->unk2C; i++) {
                if (this->unk30[i].bitDepth == depth) {
                    s32 matches = this->unk30[i].bitWidthMaskRed() == r && this->unk30[i].bitWidthMaskGreen() == g && this->unk30[i].bitWidthMaskBlue() == b && this->unk30[i].bitWidthMaskAlpha() == a;
                    if (matches) {
                        *out = this->unk30[i];
                        this->unkC = i;
                        return;
                    }
                }
            }
        }
    } else {
        if (p != 0) {
            // (G) exact depth + palette
            for (i = 0; i < this->unk2C; i++) {
                if (this->unk30[i].bitDepth == depth) {
                    s32 matches = this->unk30[i].bitWidthPaletteMask() == p;
                    if (matches) {
                        *out = this->unk30[i];
                        this->unkC = i;
                        return;
                    }
                }
            }
        } else if (u != 0) {
            // (D) exact depth + unk10
            for (i = 0; i < this->unk2C; i++) {
                if (this->unk30[i].bitDepth == depth) {
                    s32 matches = this->unk30[i].bitWidthUnk10() == u;
                    if (matches) {
                        *out = this->unk30[i];
                        this->unkC = i;
                        return;
                    }
                }
            }
        } else {
            // (A) exact RGB mask values + depth
            for (i = 0; i < this->unk2C; i++) {
                if (this->unk30[i].bitDepth == depth) {
                    s32 matches = this->unk30[i].maskRed == req->maskRed && this->unk30[i].maskGreen == req->maskGreen && this->unk30[i].maskBlue == req->maskBlue;
                    if (matches) {
                        *out = this->unk30[i];
                        this->unkC = i;
                        return;
                    }
                }
            }
            // (B) depth + RGB widths
            for (i = 0; i < this->unk2C; i++) {
                if (this->unk30[i].bitDepth == depth) {
                    s32 matches = this->unk30[i].bitWidthMaskRed() == r && this->unk30[i].bitWidthMaskGreen() == g && this->unk30[i].bitWidthMaskBlue() == b;
                    if (matches) {
                        *out = this->unk30[i];
                        this->unkC = i;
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
            for (i = 0; i < this->unk2C; i++) {
                if (depth < this->unk30[i].bitDepth) {
                    s32 matches = this->unk30[i].bitWidthPaletteMask() >= p && this->unk30[i].bitWidthMaskAlpha() >= a;
                    if (matches) {
                        *out = this->unk30[i];
                        this->unkC = i;
                        return;
                    }
                }
            }
            // (R) depth >= 16 + RGB >= 5 + alpha >=
            for (i = 0; i < this->unk2C; i++) {
                if (this->unk30[i].bitDepth >= 0x10) {
                    s32 matches = this->unk30[i].bitWidthMaskRed() >= 5u && this->unk30[i].bitWidthMaskGreen() >= 5u && this->unk30[i].bitWidthMaskBlue() >= 5u && this->unk30[i].bitWidthMaskAlpha() >= a;
                    if (matches) {
                        *out = this->unk30[i];
                        this->unkC = i;
                        return;
                    }
                }
            }
        } else if (u != 0) {
            // (O) depth > + unk10 >= + alpha >=
            for (i = 0; i < this->unk2C; i++) {
                if (depth < this->unk30[i].bitDepth) {
                    s32 matches = this->unk30[i].bitWidthUnk10() >= u && this->unk30[i].bitWidthMaskAlpha() >= a;
                    if (matches) {
                        *out = this->unk30[i];
                        this->unkC = i;
                        return;
                    }
                }
            }
            // (P) depth > + RGB >= u + alpha >=
            for (i = 0; i < this->unk2C; i++) {
                if (depth < this->unk30[i].bitDepth) {
                    s32 matches = this->unk30[i].bitWidthMaskRed() >= u && this->unk30[i].bitWidthMaskGreen() >= u && this->unk30[i].bitWidthMaskBlue() >= u && this->unk30[i].bitWidthMaskAlpha() >= a;
                    if (matches) {
                        *out = this->unk30[i];
                        this->unkC = i;
                        return;
                    }
                }
            }
        } else {
            // (N) depth > + RGB >= + alpha >=
            for (i = 0; i < this->unk2C; i++) {
                if (depth < this->unk30[i].bitDepth) {
                    s32 matches = this->unk30[i].bitWidthMaskRed() >= r && this->unk30[i].bitWidthMaskGreen() >= g && this->unk30[i].bitWidthMaskBlue() >= b && this->unk30[i].bitWidthMaskAlpha() >= a;
                    if (matches) {
                        *out = this->unk30[i];
                        this->unkC = i;
                        return;
                    }
                }
            }
        }
    } else {
        if (p != 0) {
            // (H) p<8 special: depth < 16 + palette >=
            if (p < 8)
                for (i = 0; i < this->unk2C; i++) {
                    if (this->unk30[i].bitDepth < 0x10) {
                        u32 width = this->unk30[i].bitWidthPaletteMask();
                        if (width >= p) {
                            *out = this->unk30[i];
                            this->unkC = i;
                            return;
                        }
                    }
                }
            // (I) depth == 16 + RGB >= 5
            for (i = 0; i < this->unk2C; i++) {
                if (this->unk30[i].bitDepth == 0x10) {
                    s32 matches = this->unk30[i].bitWidthMaskRed() >= 5u && this->unk30[i].bitWidthMaskGreen() >= 5u && this->unk30[i].bitWidthMaskBlue() >= 5u;
                    if (matches) {
                        *out = this->unk30[i];
                        this->unkC = i;
                        return;
                    }
                }
            }
        } else if (u != 0) {
            // (E) depth > + unk10 >=
            for (i = 0; i < this->unk2C; i++) {
                if (depth < this->unk30[i].bitDepth) {
                    u32 width = this->unk30[i].bitWidthUnk10();
                    if (width >= u) {
                        *out = this->unk30[i];
                        this->unkC = i;
                        return;
                    }
                }
            }
            // (F) depth > + RGB >= u
            for (i = 0; i < this->unk2C; i++) {
                if (depth < this->unk30[i].bitDepth) {
                    s32 matches = this->unk30[i].bitWidthMaskRed() >= u && this->unk30[i].bitWidthMaskGreen() >= u && this->unk30[i].bitWidthMaskBlue() >= u;
                    if (matches) {
                        *out = this->unk30[i];
                        this->unkC = i;
                        return;
                    }
                }
            }
        } else {
            // (C) depth > + RGB >=
            for (i = 0; i < this->unk2C; i++) {
                if (depth < this->unk30[i].bitDepth) {
                    s32 matches = this->unk30[i].bitWidthMaskRed() >= r && this->unk30[i].bitWidthMaskGreen() >= g && this->unk30[i].bitWidthMaskBlue() >= b;
                    if (matches) {
                        *out = this->unk30[i];
                        this->unkC = i;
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
            for (i = 0; i < this->unk2C; i++) {
                if (this->unk30[i].bitWidthMaskAlpha() >= 4u) {
                    *out = this->unk30[i];
                    this->unkC = i;
                    return;
                }
            }
        // (T) alpha != 0
        for (i = 0; i < this->unk2C; i++) {
            if (this->unk30[i].bitWidthMaskAlpha() != 0) {
                *out = this->unk30[i];
                this->unkC = i;
                return;
            }
        }
    } else {
        // (J) depth >= 15 + RGB >= 5
        for (i = 0; i < this->unk2C; i++) {
            if (this->unk30[i].bitDepth >= 0xF) {
                s32 matches = this->unk30[i].bitWidthMaskRed() >= 5u && this->unk30[i].bitWidthMaskGreen() >= 5u && this->unk30[i].bitWidthMaskBlue() >= 5u;
                if (matches) {
                    *out = this->unk30[i];
                    this->unkC = i;
                    return;
                }
            }
        }
    }

    // (U) same depth
    for (i = 0; i < this->unk2C; i++) {
        u32 entryDepth = this->unk30[i].bitDepth;
        if (entryDepth == depth) {
            *out = this->unk30[i];
            this->unkC = i;
            return;
        }
    }
    // (V) larger depth
    for (i = 0; i < this->unk2C; i++) {
        u32 entryDepth = this->unk30[i].bitDepth;
        if (depth < entryDepth) {
            *out = this->unk30[i];
            this->unkC = i;
            return;
        }
    }

    // (W) entry[0] + cache reset
    *out = this->unk30[0];
    this->unkC = 0;
    this->unk10 = 0;
    this->unk14 = 0;
    this->unk18 = 0;
    this->unk1C = 0;
    this->unk20 = 0;
    this->unk24 = 0;
}

void GolRenderDevice::drawModelEnvMapped(GolModelEntity* arg1) {
    f32 fv1, fv0;
    GolWorldEntity_FrustumDirs geom;
    Vec3f sp38;
    Vec3f sp48;

    arg1->testFrustum(&this->unk48, &geom);
    if (geom.result != 0) {
        GolSkeletonBase* item = arg1->getSkeleton(geom.pad);
        if (item == NULL) {
            arg1->getAxes(&geom.vec_a, &geom.vec_b);
        } else {
            arg1->poseSkeleton(geom.pad);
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
            s32 idx_x = ((s32)((buf[0] + 1.0f) * 511.5f)) & 0x3FF;
            fv1 = gAcosTable[idx_x] * 0.31830987f * 0.5f;
            if (buf[1] < 0.0f) {
                fv1 = 1.0f - fv1;
            }
            s32 idx_z = ((s32)((geom.vec_b.z + 1.0f) * 511.5f)) & 0x3FF;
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

    arg1->testFrustum(&this->unk48, &geom);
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
            s32 idx_a = ((s32)((dot + 1.0f) * 511.5f)) & 0x3FF;
            f32 lut_a = gAcosTable[idx_a] * 0.31830987f;
            dot = sp38.x * arg3->x + sp38.y * arg3->y + sp38.z * arg3->z;
            fv1 = lut_a * 0.5f;
            if (dot < 0.0f) {
                fv1 = 1.0f - fv1;
            }
            fv0 = gAcosTable[(((s32)(((geom.vec_b.x * arg4->x + geom.vec_b.y * arg4->y + geom.vec_b.z * arg4->z) + 1.0f) * 511.5f)) & 0x3FF)] * 0.31830987f;
        } else {
            fv1 = 0.0f;
            fv0 = 0.5f;
        }
        this->drawModelScrolled(arg1, fv1, fv0);
    }
}

void GolRenderDevice::detachCamera() {
    this->unk8 = 0;
}

void GolRenderDevice::beginSceneOn(UNK, s32 flags) {
    this->beginScene(flags);
}

void GolRenderDevice::vfunc21() {
}

s32 GolRenderDevice::vfunc20() {
    return 0;
}

void GolRenderDevice::vfunc19() {
    this->flags &= ~0x40000;
}

void GolRenderDevice::vfunc18() {
    this->flags |= 0x40000;
}

void GolRenderDevice::vfunc17() {
}

void GolRenderDevice::vfunc16() {
}

void GolRenderDevice::vfunc59(s32) {
}

void GolRenderDevice::vfunc15() {
}

void GolRenderDevice::vfunc14() {
}

void GolRenderDevice::vfunc51() {
}

void GolRenderDevice::vfunc50() {
}

void GolRenderDevice::vfunc25() {
}

void GolRenderDevice::addLight(DirectionalLight* light) {
    if (this->unk118 < 3) {
        this->flags |= 0x8000;
        this->unk120[this->unk118++] = light;
    }
}

void GolRenderDevice::setAmbientLight(ColorRGBA* color) {
    this->unk11C = color;
    this->flags |= 0x8000;
}

void GolRenderDevice::clearLights() {
    this->unk118 = 0;
    this->unk11C = 0;
    this->unk120[0] = 0;
    this->flags &= ~0x8000;
}

void GolRenderDevice::vfunc49() {
    this->flags &= ~0x80000;
}

void GolRenderDevice::vfunc48(const char* src) {
    memcpy(&this->unk114, src, 4);
    this->flags |= 0x80000;
}

void GolRenderDevice::clearAlphaOverride() {
    this->flags &= ~0x4000;
}

void GolRenderDevice::setAlphaOverride(s32 a, s32 b) {
    this->unk6 = a;
    this->unk4 = b;
    this->flags |= 0x4000;
}

void GolRenderDevice::drawModelScrolled(GolModelEntity* entity, f32 f1, f32 f2) {
    this->drawModel(entity);
}

void GolRenderDevice::vfunc40() {
}

void GolRenderDevice::drawModelWithCallback(GolModelEntity*, DrawCallback*, s32) {
}

void GolRenderDevice::vfunc38() {
}

void GolRenderDevice::drawModelTransformed(GolModelEntity*, DrawCallback*, s32) {
}

void GolRenderDevice::waitIdle() {
}

s32 GolRenderDevice::vfunc68() {
    return 0;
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

void GolRenderDevice::addMaterialSet(GolMaterialDatabase* node) {
    node->next = this->materialSets;
    this->materialSets = node;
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

void GolRenderDevice::addTextureSet(GolTextureSet* node) {
    node->next = this->textureSets;
    this->textureSets = node;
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

void GolRenderDevice::addTiledSet(GolImageDatabase* node) {
    node->next = this->tiledSets;
    this->tiledSets = node;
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

void GolRenderDevice::addFontSet(GolFontTable* node) {
    node->next = this->fontSets;
    this->fontSets = node;
}

GolRenderDevice::~GolRenderDevice() {
    this->destroyResources();
}

GolRenderDevice::GolRenderDevice() {
    unkC = 0;
    unk10 = 0;
    unk14 = 0;
    unk18 = 0;
    unk1C = 0;
    unk20 = 0;
    unk24 = 0;
    unk2C = 0;
    unk30 = 0;
    textureSets = 0;
    materialSets = 0;
    tiledSets = 0;
    fontSets = 0;
    next = NULL;
    unk8 = 0;
    flags = 0;
    unk6 = 0;
    memset(&unk48, 0, sizeof(FrustumData));
    unk118 = 0;
    unk11C = 0;
    memset(unk120, 0, 0xC);
    unk120[0] = 0;
}

s32 GolRenderDevice::func_8002692C() {
    return this->flags & 0x80000;
}

s32 GolRenderDevice::func_8002693C() {
    return this->flags & 0x40000;
}

s32 GolRenderDevice::func_8002694C() {
    return this->flags & 0x20000;
}

s32 GolRenderDevice::func_8002695C() {
    return this->flags & 0x10000;
}

s32 GolRenderDevice::hasLights() {
    return this->flags & 0x8000;
}

u16 GolRenderDevice::getAlphaOverride() {
    return this->unk6;
}

u16 GolRenderDevice::getAlphaOverrideMode() {
    return this->unk4;
}

s32 GolRenderDevice::hasAlphaOverride() {
    return this->flags & 0x4000;
}

void GolRenderDevice::getCameraPosition(f32* vec) {
    this->unk8->node->getPosition(vec);
}

void GolRenderDevice::getCameraNearFrustum(FrustumNearData* dst) {
    memcpy(dst, &this->unk8->frustum, sizeof(FrustumNearData));
}

FrustumData* GolRenderDevice::getFrustum() {
    return &this->unk48;
}

DirectionalLight* GolRenderDevice::getLight(s32 i) {
    return this->unk120[i];
}

s32 GolRenderDevice::getLightCount() {
    return this->unk118;
}

ColorRGBA* GolRenderDevice::getAmbientLight() {
    return this->unk11C;
}

GolCameraBase* GolRenderDevice::getCamera() {
    return this->unk8;
}

void GolRenderDevice::getCameraFrustum(FrustumData* dst) {
    memcpy(dst, &this->unk8->frustum, sizeof(FrustumData));
}

s32 GolRenderDevice::func_80026AB8() {
    return this->flags & 0x1000;
}

s32 GolRenderDevice::func_80026AC4() {
    return this->flags & 0x800;
}

s32 GolRenderDevice::usesAlphaColorKey() {
    return this->flags & 0x200;
}

s32 GolRenderDevice::func_80026ADC() {
    return this->flags & 0x100;
}

s32 GolRenderDevice::func_80026AE8() {
    return this->flags & 0x80;
}

s32 GolRenderDevice::func_80026AF4() {
    return this->flags & 0x180;
}

s32 GolRenderDevice::isAntiAliased() {
    return this->flags & 0x40;
}

s32 GolRenderDevice::isZBufferEnabled() {
    return this->flags & 0x20;
}

s32 GolRenderDevice::hasZBuffer() {
    return this->flags & 0x2;
}

s32 GolRenderDevice::isOpen() {
    return this->flags & 0x1;
}

GolRenderDevice* GolRenderDevice::getNext() {
    return this->next;
}

void GolRenderDevice::setNext(GolRenderDevice* v) {
    this->next = v;
}
