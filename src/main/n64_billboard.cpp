#include "common.h"
#include "ultra_gu.h"
#include "types/scene/n64_billboard.h"
#include "types/render/gol_render_device.h"
#include "types/gol_texture_palette.h"
#include "src/main/n64_billboard.h"
#include "src/main/pak_note_name.h"
#include "src/main/math.h"

// A quad of the unit grid in the y/z plane, with one 32-texel-high frame on it.
#define FRAME_VTX(y, z, s, t) {{{ 0, y, z }, 0, { s, t }, { 255, 255, 255, 255 }}}
#define FRAME_QUAD(y, z) \
    FRAME_VTX(y, z, 0, 0x1000), FRAME_VTX(y, z + 1, 0, 0), FRAME_VTX(y + 1, z + 1, 0x1000, 0), \
        FRAME_VTX(y + 1, z, 0x1000, 0x1000)
#define ROW1(z) FRAME_QUAD(0, z)
#define ROW2(z) ROW1(z), FRAME_QUAD(1, z)
#define ROW3(z) ROW2(z), FRAME_QUAD(2, z)
#define ROW4(z) ROW3(z), FRAME_QUAD(3, z)

// The quads of a strip with one to four frames per row, eight rows each.
Vtx gBillboardQuads1[32] = { ROW1(0), ROW1(1), ROW1(2), ROW1(3), ROW1(4), ROW1(5), ROW1(6), ROW1(7) };
Vtx gBillboardQuads2[64] = { ROW2(0), ROW2(1), ROW2(2), ROW2(3), ROW2(4), ROW2(5), ROW2(6), ROW2(7) };
Vtx gBillboardQuads3[96] = { ROW3(0), ROW3(1), ROW3(2), ROW3(3), ROW3(4), ROW3(5), ROW3(6), ROW3(7) };
Vtx gBillboardQuads4[128] = { ROW4(0), ROW4(1), ROW4(2), ROW4(3), ROW4(4), ROW4(5), ROW4(6), ROW4(7) };

// The surface's width as an unsigned word.
static inline u32 Surface_width(GolSurface* s) {
    return s->width;
}

// A frame's width as an unsigned word.
static inline u32 Billboard_frameSize(N64Billboard* b) {
    return b->frameSize;
}

// The surface's height as an unsigned word.
static inline u32 Surface_height(GolSurface* s) {
    return s->height;
}

static inline GolSurface* Material_texture(GolMaterial* m) {
    return m->texture;
}

static inline void Billboard_setVerts(N64Billboard* b, Vtx* verts) {
    b->verts = verts;
}

static inline void Billboard_setFrameSize(N64Billboard* b, u32 frameSize) {
    b->frameSize = frameSize;
}

// Sets the frame layout from the texture's width: frames per row of the strip (1 to 4, the
// texture is 32, 64, 96, 128, 192 or 256 texels wide) and the vertex table for them.
void N64Billboard::setImage(GolMaterial* obj, f32 width, f32 height, f32 radius) {
    s32 perRow;
    GolBillboard::setImage(obj, width, height, radius);
    GolSurface* tex = Material_texture(obj);
    u32 w = Surface_width(tex);
    switch (w) {
        case 32:
        case 64:
            perRow = 1;
            Billboard_setVerts(this, gBillboardQuads1);
            Billboard_setFrameSize(this, w);
            break;
        case 96:
            perRow = 3;
            Billboard_setVerts(this, gBillboardQuads3);
            Billboard_setFrameSize(this, 32);
            break;
        case 128:
            perRow = 2;
            Billboard_setVerts(this, gBillboardQuads2);
            Billboard_setFrameSize(this, 64);
            break;
        case 192:
            perRow = 3;
            Billboard_setVerts(this, gBillboardQuads3);
            Billboard_setFrameSize(this, 64);
            break;
        case 256:
            perRow = 4;
            Billboard_setVerts(this, gBillboardQuads4);
            Billboard_setFrameSize(this, 64);
            break;
        default:
            __assert("", NULL, 0, NULL);
            break;
    }
    if (Surface_height(tex) & 0x1F) {
        __assert("", NULL, 0, NULL);
    }
    s32 rows = Surface_height(tex) >> 5;
    this->frameWidth = width / perRow;
    this->frameHeight = height / rows;
    this->frames = rows * perRow;
}

static inline f32 Vec3_dot(Vec3f* a, Vec3f* b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void Vec3_cross(Vec3f* a, Vec3f* b, Vec3f* out) {
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

// The billboard's matrix: facing back along `look` (kept perpendicular to its own `axis`
// when BILLBOARD_HAS_AXIS is set, else using `up`), scaled to one frame, centred on the entity.
s32 N64Billboard::buildMatrix(Vec3f* look, Vec3f* up, Mat4f* out) {
    Vec3f n;
    Vec3f right;
    Vec3f pos;
    Vec3f* axis;
    this->getCenter(&pos);
    n.x = -look->x;
    n.y = -look->y;
    n.z = -look->z;
    if (this->flags & BILLBOARD_HAS_AXIS) {
        axis = &this->axis;
        f32 d = Vec3_dot(&n, axis);
        n.x -= d * axis->x;
        n.y -= d * axis->y;
        n.z -= d * axis->z;
        vec3_normalize(&n, &n);
    } else {
        axis = up;
        vec3_normalize(&n, &n);
    }
    Vec3_cross(axis, &n, &right);
    out->m[0][0] = n.x;
    out->m[0][1] = n.y;
    out->m[0][2] = n.z;
    out->m[0][3] = 0.0f;
    out->m[1][0] = right.x * this->frameWidth;
    out->m[1][1] = right.y * this->frameWidth;
    out->m[1][2] = right.z * this->frameWidth;
    out->m[1][3] = 0.0f;
    out->m[2][0] = axis->x * this->frameHeight;
    out->m[2][1] = axis->y * this->frameHeight;
    out->m[2][2] = axis->z * this->frameHeight;
    out->m[2][3] = 0.0f;
    f32 hw = this->imageWidth * 0.5f;
    f32 hh = this->imageHeight * 0.5f;
    out->m[3][0] = pos.x - hw * right.x - hh * axis->x;
    out->m[3][1] = pos.y - hw * right.y - hh * axis->y;
    out->m[3][2] = pos.z - hw * right.z - hh * axis->z;
    out->m[3][3] = 1.0f;
    return TRUE;
}

// Draws the billboard: its matrix, the current frame's material, then per frame a quad, loading
// each 32-texel-high frame of the strip into texture memory first when the texture changed or
// has several frames. Vertices come in batches of 32 (eight quads).
void N64Billboard::drawQuad(N64RenderContext* ctx, N64DisplayList* dl, Vec3f* look, Vec3f* up, Mtx* m) {
    Mat4f mf;
    Gfx* gfx;
    Gfx* start;
    u8* addr;
    s32 pitch;
    s32 i;
    s32 j;
    u32 quads;
    Vtx* verts;
    if (!this->buildMatrix(look, up, &mf)) {
        return;
    }
    if (!dl->reserve(&gfx, this->frames * 9 + (this->frames >> 3) + 17)) {
        return;
    }
    start = gfx;
    s32* ai = (s32*)&m->m[0][0];
    s32* af = (s32*)&m->m[2][0];
    i = 0;
    do {
        j = 0;
        do {
            s32 e1 = FTOFIX32(mf.m[i][j * 2]);
            s32 e2 = FTOFIX32(mf.m[i][j * 2 + 1]);
            *(ai++) = (e1 & 0xFFFF0000) | ((e2 >> 16) & 0xFFFF);
            *(af++) = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);
            j++;
        } while (j < 2);
        i++;
    } while (i < 4);
    gSPMatrix(gfx++, OS_K0_TO_PHYSICAL(m), G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    GolMaterial* material = this->getCurrentMaterial();
    GolSurface* tex = material->texture;
    s32 multi = this->frames >= 2;
    u32 v = 0;
    u32 s = 0;
    GolSurface* prev = ctx->currentTexture;
    ctx->currentTexture = tex;
    s32 changed = tex != prev;
    s32 load = changed | multi;
    ctx->emitMaterial(material, &gfx);
    u32 n = this->frames * 4;
    s32 row = tex->height - 32;
    verts = this->verts;
    if (changed) {
        if (load) {
            gSPTexture(gfx++, this->frameSize << 9, 32 << 9, 0, G_TX_RENDERTILE, G_ON);
            tex->lock(&addr, &pitch, LOCK_READ | LOCK_WRITE);
        }
        if (tex->hdr.paletteMask != 0) {
            GolTexturePalette* pal = (GolTexturePalette*)tex->getPalette();
            if (tex->hdr.bitDepth == 4) {
                gDPLoadTLUT_pal16(gfx++, 0, pal->data);
            } else if (tex->hdr.bitDepth == 8) {
                gDPLoadTLUT_pal256(gfx++, pal->data);
            }
            gDPSetTextureLUT(gfx++, G_TT_RGBA16);
        } else {
            gDPSetTextureLUT(gfx++, G_TT_NONE);
        }
    }
    do {
        if (n >= 32) {
            gSPVertex(gfx++, OS_K0_TO_PHYSICAL(verts), 32, 0);
            quads = 8;
            n -= 32;
            verts += 32;
        } else {
            quads = n >> 2;
            gSPVertex(gfx++, OS_K0_TO_PHYSICAL(verts), n, 0);
            n = 0;
        }
        for (u32 q = 0; q < quads; q++) {
            if (load) {
                switch ((u32)tex->hdr.bitDepth) {
                    case 4:
                        gDPSetTextureImage(gfx++, G_IM_FMT_CI, G_IM_SIZ_8b, tex->width >> 1, addr);
                        gDPSetTile(gfx++, G_IM_FMT_CI, G_IM_SIZ_8b, ((Billboard_frameSize(this) >> 1) + 7) >> 3, 0,
                                   G_TX_LOADTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP,
                                   G_TX_NOMASK, G_TX_NOLOD);
                        gDPLoadSync(gfx++);
                        gDPLoadTile(gfx++, G_TX_LOADTILE, s << 1, row << 2, (s + Billboard_frameSize(this) - 1) << 1,
                                    (row + 31) << 2);
                        gDPPipeSync(gfx++);
                        gDPSetTile(gfx++, G_IM_FMT_CI, G_IM_SIZ_4b, ((Billboard_frameSize(this) >> 1) + 7) >> 3, 0,
                                   G_TX_RENDERTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP,
                                   G_TX_NOMASK, G_TX_NOLOD);
                        break;
                    case 8:
                        gDPSetTextureImage(gfx++, G_IM_FMT_CI, G_IM_SIZ_8b, tex->width, addr);
                        gDPSetTile(gfx++, G_IM_FMT_CI, G_IM_SIZ_8b, (Billboard_frameSize(this) + 7) >> 3, 0,
                                   G_TX_LOADTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP,
                                   G_TX_NOMASK, G_TX_NOLOD);
                        gDPLoadSync(gfx++);
                        gDPLoadTile(gfx++, G_TX_LOADTILE, s << 2, row << 2, (s + Billboard_frameSize(this) - 1) << 2,
                                    (row + 31) << 2);
                        gDPPipeSync(gfx++);
                        gDPSetTile(gfx++, G_IM_FMT_CI, G_IM_SIZ_8b, (Billboard_frameSize(this) + 7) >> 3, 0,
                                   G_TX_RENDERTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP,
                                   G_TX_NOMASK, G_TX_NOLOD);
                        break;
                    case 16:
                        gDPSetTextureImage(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_16b, tex->width, addr);
                        gDPSetTile(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_16b, ((Billboard_frameSize(this) << 1) + 7) >> 3, 0,
                                   G_TX_LOADTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP,
                                   G_TX_NOMASK, G_TX_NOLOD);
                        gDPLoadSync(gfx++);
                        gDPLoadTile(gfx++, G_TX_LOADTILE, s << 2, row << 2, (s + Billboard_frameSize(this) - 1) << 2,
                                    (row + 31) << 2);
                        gDPPipeSync(gfx++);
                        gDPSetTile(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_16b, ((Billboard_frameSize(this) << 1) + 7) >> 3, 0,
                                   G_TX_RENDERTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP,
                                   G_TX_NOMASK, G_TX_NOLOD);
                        break;
                    case 32:
                        gDPSetTextureImage(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_32b, tex->width, addr);
                        gDPSetTile(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_32b, ((Billboard_frameSize(this) << 1) + 7) >> 3, 0,
                                   G_TX_LOADTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP,
                                   G_TX_NOMASK, G_TX_NOLOD);
                        gDPLoadSync(gfx++);
                        gDPLoadTile(gfx++, G_TX_LOADTILE, s << 2, row << 2, (s + Billboard_frameSize(this) - 1) << 2,
                                    (row + 31) << 2);
                        gDPPipeSync(gfx++);
                        gDPSetTile(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_32b, ((Billboard_frameSize(this) << 1) + 7) >> 3, 0,
                                   G_TX_RENDERTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP,
                                   G_TX_NOMASK, G_TX_NOLOD);
                        break;
                }
                gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, (Billboard_frameSize(this) - 1) << 2, 31 << 2);
            }
            gSP1Triangle(gfx++, v + 2, v + 1, v, 0);
            gSP1Triangle(gfx++, v + 3, v + 2, v, 0);
            s += this->frameSize;
            v += 4;
            if (s >= tex->width) {
                s = 0;
                row -= 32;
            }
        }
    } while (n != 0);
    if (load) {
        tex->unlock();
    }
    dl->commit(gfx - start);
    ctx->currentTexture = NULL;
}

void N64Billboard::setAnimEntry(GolModelMaterialTable* data, s32 index, f32 width, f32 height, f32 radius) {
    this->setAnimatedImage(data, index, width, height, radius);
}
