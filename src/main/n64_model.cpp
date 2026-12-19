#include "common.h"
#include "types/n64_model.h"
#include "types/bsp_tree.h"
#include "types/n64_tex_vertex_array.h"
#include "types/n64_lit_vertex_array.h"
#include "types/n64_color_normal_vertex_array.h"
#include "types/n64_color_vertex_array.h"
#include "types/gol_file_parser.h"
#include "types/render/gol_render_device.h"
#include "src/main/n64_model.h"
#include "src/main/gol_model_base.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

u32 N64Model::getDlSize() {
    return dlSize;
}

u32 N64Model::getMaxDlSize() {
    return maxDlSize;
}

N64VertexArray* N64Model::getVertices() {
    return vertices;
}

N64Model::N64Model() {
    vertices = NULL;
    dlSize = 0;
    maxDlSize = 0;
}

N64Model::~N64Model() {
    N64Model::free();
}

void N64Model::load(GolRenderDevice* ctx, const char* path, s32 useBinaryParser) {
    if (commands != NULL) {
        free();
    }
    GolModelBase::load(ctx, path, useBinaryParser);
    if (vertices != NULL) {
        computeBounds(&boundCenter, &boundRadius, scale);
    }
    dlSize = computeDlSize(0, this->commandCount);
}

// Sets up an empty model: `materialCount` materials, `vertexCount` vertices of array `type`,
// room for `faceCount` faces and `commandCount` commands.
void N64Model::create(GolRenderDevice* ctx, u16 type, s32 vertexCount, s32 faceCount, u32 commandCount, u32 materialCount) {
    if (commands != NULL) {
        free();
    }
    if (materialCount != 0) {
        materialTable.alloc(ctx, materialCount);
    }
    Heap_PushId(gModelHeap);
    switch (type) {
        case 1:
            vertices = new N64TexVertexArray;
            break;
        case 2:
            vertices = new N64LitVertexArray;
            break;
        case 3:
            vertices = new N64ColorNormalVertexArray;
            break;
        default:
            __assert("", NULL, 0, NULL);
            break;
    }
    positions = vertices;
    Heap_PopId();
    if (vertices == NULL) {
        __assert("", NULL, 0, NULL);
    }
    this->allocFacesAndCommands(faceCount, commandCount);
    vertices->allocate(vertexCount);
    maxDlSize = 0;
}

void N64Model::free() {
    if (vertices != NULL) {
        vertices->free();
        delete vertices;
        vertices = NULL;
        positions = NULL;
    }
    dlSize = 0;
    GolModelBase::free();
}

void N64Model::readTexVertices(GolFileParser* file) {
    if (vertices != NULL) {
        file->parseError(0x12);
    }
    Heap_PushId(gModelHeap);
    N64TexVertexArray* v = new N64TexVertexArray;
    vertices = v;
    positions = v;
    Heap_PopId();
    if (vertices == NULL) {
        __assert("", NULL, 0, NULL);
    }
    vertices->read(file);
}

void N64Model::readColorVertices(GolFileParser* file) {
    if (vertices != NULL) {
        file->parseError(0x12);
    }
    Heap_PushId(gModelHeap);
    N64ColorVertexArray* v = new N64ColorVertexArray;
    vertices = v;
    positions = v;
    Heap_PopId();
    if (vertices == NULL) {
        __assert("", NULL, 0, NULL);
    }
    vertices->read(file);
}

void N64Model::readLitVertices(GolFileParser* file) {
    if (vertices != NULL) {
        file->parseError(0x12);
    }
    Heap_PushId(gModelHeap);
    N64LitVertexArray* v = new N64LitVertexArray;
    vertices = v;
    positions = v;
    Heap_PopId();
    if (vertices == NULL) {
        __assert("", NULL, 0, NULL);
    }
    vertices->read(file);
}

// Draws the model with matrix `m`: runs the command list into display list `dl`.
void N64Model::buildDisplayList(N64RenderContext* ctx, N64DisplayList* dl, Mtx* m, GolModelBase* override) {
    Gfx* gfx;

    if (override == NULL) {
        override = this;
    }
    u32 size = dlSize;
    if (size == 0) {
        size = computeDlSize(0, this->commandCount);
    }
    if (dl->reserve(&gfx, size)) {
        Gfx* start = gfx;
        GdbModelIndexArray::Indices* indices = faces->triangles;
        gSPMatrix(gfx++, (u32)m - 0x80000000, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        u32* p = commands;
        u32* end = p + this->commandCount;
        while (p < end) {
            u32 cmd = *p;
            u32 index;
            switch (cmd & 0x70000000) {
                case 0: {
                    index = cmd & 0xFFFF;
                    u32 slot = (cmd >> 22) & 0x3F;
                    u32 count = ((cmd >> 16) & 0x3F) + 1;
                    N64VertexArray_Vertex* v = vertices->vertices + index;
                    gSPVertex(gfx++, (u32)v - 0x80000000, count, slot);
                    p++;
                    break;
                }
                case 0x10000000: {
                    index = cmd & 0xFFFF;
                    GdbModelIndexArray::Indices* tri = &indices[index];
                    GdbModelIndexArray::Indices* triEnd = &indices[index + ((cmd >> 16) & 0xFFF)];
                    if ((cmd >> 16) & 1) {
                        gSP1Triangle(gfx++, tri->a, tri->b, tri->c, 0);
                        tri++;
                    }
                    u64 pair;
                    while (tri < triEnd) {
                        pair = *(u64*)tri;
                        tri += 2;
                        *(u64*)gfx++ = (pair << 1) | ((u64)G_TRI2 << 56);
                    }
                    p++;
                    break;
                }
                case 0x40000000:
                    index = cmd & 0xFFFF;
                    ctx->emitMaterial(override->materialTable.entries[index], &gfx);
                    p++;
                    break;
                case 0x60000000:
                    p = end;
                    break;
                default:
                    p++;
                    break;
            }
        }
        dl->commit(gfx - start);
    }
}

// Like buildDisplayList, with the texture scrolled by (s, t) texels: after each vertex load, every
// loaded vertex's texture coordinates are offset and scaled to the current texture's size.
void N64Model::buildDisplayListScrolled(N64RenderContext* ctx, N64DisplayList* dl, Mtx* m, GolModelBase* override, f32 s, f32 t) {
    Gfx* gfx;
    u32 shiftS = 0;
    u32 shiftT = 0;

    if (override == NULL) {
        override = this;
    }
    u32 size = dlSize;
    if (size == 0) {
        size = computeDlSize(0, this->commandCount);
    }
    if (dl->reserve(&gfx, size + vertices->numVertices * 4)) {
        Gfx* start = gfx;
        GdbModelIndexArray::Indices* indices = faces->triangles;
        gSPMatrix(gfx++, (u32)m - 0x80000000, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        u32* p = commands;
        u32* end = p + this->commandCount;
        s16 ds = s * 127.0f * 32.0f;
        s16 dt = t * 127.0f * 32.0f;
        while (p < end) {
            u32 cmd = *p;
            u32 index;
            switch (cmd & 0x70000000) {
                case 0: {
                    index = cmd & 0xFFFF;
                    u32 slot = (cmd >> 22) & 0x3F;
                    u32 count = ((cmd >> 16) & 0x3F) + 1;
                    N64VertexArray_Vertex* v = vertices->vertices + index;
                    N64VertexArray_Vertex* vEnd = v + count;
                    gSPVertex(gfx++, (u32)v - 0x80000000, count, slot);
                    u32 n = slot;
                    while (v < vEnd) {
                        s32 vs = (v->s + ds) >> shiftS;
                        s32 vt = (v->t + dt) >> shiftT;
                        gSPModifyVertex(gfx++, n, G_MWO_POINT_ST, (vs << 16) | vt);
                        n++;
                        v++;
                    }
                    p++;
                    break;
                }
                case 0x10000000: {
                    index = cmd & 0xFFFF;
                    GdbModelIndexArray::Indices* tri = &indices[index];
                    GdbModelIndexArray::Indices* triEnd = &indices[index + ((cmd >> 16) & 0xFFF)];
                    if ((cmd >> 16) & 1) {
                        gSP1Triangle(gfx++, tri->a, tri->b, tri->c, 0);
                        tri++;
                    }
                    u64 pair;
                    while (tri < triEnd) {
                        pair = *(u64*)tri;
                        tri += 2;
                        *(u64*)gfx++ = (pair << 1) | ((u64)G_TRI2 << 56);
                    }
                    p++;
                    break;
                }
                case 0x40000000: {
                    index = cmd & 0xFFFF;
                    ctx->emitMaterial(override->materialTable.entries[index], &gfx);
                    GolSurface* tex = ctx->currentTexture;
                    if (tex != NULL) {
                        u32 size = tex->width;
                        u32 bit;
                        shiftS = 0;
                        if (size <= 0x80) {
                            bit = 0x80;
                            while (!(size & bit)) {
                                bit >>= 1;
                                shiftS++;
                            }
                        }
                        size = tex->height;
                        shiftT = 0;
                        if (size <= 0x80) {
                            bit = 0x80;
                            while (!(size & bit)) {
                                bit >>= 1;
                                shiftT++;
                            }
                        }
                    }
                    p++;
                    break;
                }
                case 0x60000000:
                    p = end;
                    break;
                default:
                    p++;
                    break;
            }
        }
        dl->commit(gfx - start);
    }
}

// Like buildDisplayList, for a skinned model: a bone command (5) loads bone `n`'s matrix when the
// skeleton has it.
void N64Model::buildSkinnedDisplayList(N64RenderContext* ctx, N64DisplayList* dl, Mtx* m, Mtx* bones, u32 count, GolModelBase* override) {
    Gfx* gfx;

    if (override == NULL) {
        override = this;
    }
    u32 size = dlSize;
    if (size == 0) {
        size = computeDlSize(0, this->commandCount);
    }
    if (dl->reserve(&gfx, size)) {
        Gfx* start = gfx;
        GdbModelIndexArray::Indices* indices = faces->triangles;
        gSPMatrix(gfx++, (u32)m - 0x80000000, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        u32* p = commands;
        u32* end = p + this->commandCount;
        while (p < end) {
            u32 cmd = *p;
            u32 index;
            switch (cmd & 0x70000000) {
                case 0: {
                    index = cmd & 0xFFFF;
                    u32 slot = (cmd >> 22) & 0x3F;
                    u32 count = ((cmd >> 16) & 0x3F) + 1;
                    N64VertexArray_Vertex* v = vertices->vertices + index;
                    gSPVertex(gfx++, (u32)v - 0x80000000, count, slot);
                    p++;
                    break;
                }
                case 0x10000000: {
                    index = cmd & 0xFFFF;
                    GdbModelIndexArray::Indices* tri = &indices[index];
                    GdbModelIndexArray::Indices* triEnd = &indices[index + ((cmd >> 16) & 0xFFF)];
                    if ((cmd >> 16) & 1) {
                        gSP1Triangle(gfx++, tri->a, tri->b, tri->c, 0);
                        tri++;
                    }
                    u64 pair;
                    while (tri < triEnd) {
                        pair = *(u64*)tri;
                        tri += 2;
                        *(u64*)gfx++ = (pair << 1) | ((u64)G_TRI2 << 56);
                    }
                    p++;
                    break;
                }
                case 0x50000000:
                    index = cmd & 0xFFFF;
                    if (index < count) {
                        gSPMatrix(gfx++, (u32)&bones[index] - 0x80000000, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
                    }
                    p++;
                    break;
                case 0x40000000:
                    index = cmd & 0xFFFF;
                    ctx->emitMaterial(override->materialTable.entries[index], &gfx);
                    p++;
                    break;
                case 0x60000000:
                    p = end;
                    break;
                default:
                    p++;
                    break;
            }
        }
        dl->commit(gfx - start);
    }
}

// buildSkinnedDisplayList with a second matrix per bone, loaded as the projection.
void N64Model::buildSkinnedDisplayListProj(N64RenderContext* ctx, N64DisplayList* dl, Mtx* m, Mtx* bones, Mtx* bones2, u32 count, GolModelBase* override) {
    Gfx* gfx;

    if (override == NULL) {
        override = this;
    }
    u32 size = dlSize;
    if (size == 0) {
        size = computeDlSize(0, this->commandCount);
    }
    if (dl->reserve(&gfx, size)) {
        Gfx* start = gfx;
        GdbModelIndexArray::Indices* indices = faces->triangles;
        gSPMatrix(gfx++, (u32)m - 0x80000000, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        u32* p = commands;
        u32* end = p + this->commandCount;
        while (p < end) {
            u32 cmd = *p;
            u32 index;
            switch (cmd & 0x70000000) {
                case 0: {
                    index = cmd & 0xFFFF;
                    u32 slot = (cmd >> 22) & 0x3F;
                    u32 count = ((cmd >> 16) & 0x3F) + 1;
                    N64VertexArray_Vertex* v = vertices->vertices + index;
                    gSPVertex(gfx++, (u32)v - 0x80000000, count, slot);
                    p++;
                    break;
                }
                case 0x10000000: {
                    index = cmd & 0xFFFF;
                    GdbModelIndexArray::Indices* tri = &indices[index];
                    GdbModelIndexArray::Indices* triEnd = &indices[index + ((cmd >> 16) & 0xFFF)];
                    if ((cmd >> 16) & 1) {
                        gSP1Triangle(gfx++, tri->a, tri->b, tri->c, 0);
                        tri++;
                    }
                    u64 pair;
                    while (tri < triEnd) {
                        pair = *(u64*)tri;
                        tri += 2;
                        *(u64*)gfx++ = (pair << 1) | ((u64)G_TRI2 << 56);
                    }
                    p++;
                    break;
                }
                case 0x50000000:
                    index = cmd & 0xFFFF;
                    if (index < count) {
                        gSPMatrix(gfx++, (u32)&bones[index] - 0x80000000, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
                        gSPMatrix(gfx++, (u32)&bones2[index] - 0x80000000, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
                    }
                    p++;
                    break;
                case 0x40000000:
                    index = cmd & 0xFFFF;
                    ctx->emitMaterial(override->materialTable.entries[index], &gfx);
                    p++;
                    break;
                case 0x60000000:
                    p = end;
                    break;
                default:
                    p++;
                    break;
            }
        }
        dl->commit(gfx - start);
    }
}

// buildSkinnedDisplayList with the texture scrolled as in buildDisplayListScrolled.
void N64Model::buildSkinnedDisplayListScrolled(N64RenderContext* ctx, N64DisplayList* dl, Mtx* m, Mtx* bones, u32 count, GolModelBase* override, f32 s, f32 t) {
    Gfx* gfx;
    u32 shiftS = 0;
    u32 shiftT = 0;

    if (override == NULL) {
        override = this;
    }
    u32 size = dlSize;
    if (size == 0) {
        size = computeDlSize(0, this->commandCount);
    }
    if (dl->reserve(&gfx, size)) {
        Gfx* start = gfx;
        GdbModelIndexArray::Indices* indices = faces->triangles;
        gSPMatrix(gfx++, (u32)m - 0x80000000, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        u32* p = commands;
        u32* end = p + this->commandCount;
        s16 ds = s * 127.0f * 32.0f;
        s16 dt = t * 127.0f * 32.0f;
        while (p < end) {
            u32 cmd = *p;
            u32 index;
            switch (cmd & 0x70000000) {
                case 0: {
                    index = cmd & 0xFFFF;
                    u32 slot = (cmd >> 22) & 0x3F;
                    u32 count = ((cmd >> 16) & 0x3F) + 1;
                    N64VertexArray_Vertex* v = vertices->vertices + index;
                    N64VertexArray_Vertex* vEnd = v + count;
                    gSPVertex(gfx++, (u32)v - 0x80000000, count, slot);
                    u32 n = slot;
                    while (v < vEnd) {
                        s32 vs = (v->s + ds) >> shiftS;
                        s32 vt = (v->t + dt) >> shiftT;
                        gSPModifyVertex(gfx++, n, G_MWO_POINT_ST, (vs << 16) | vt);
                        n++;
                        v++;
                    }
                    p++;
                    break;
                }
                case 0x10000000: {
                    index = cmd & 0xFFFF;
                    GdbModelIndexArray::Indices* tri = &indices[index];
                    GdbModelIndexArray::Indices* triEnd = &indices[index + ((cmd >> 16) & 0xFFF)];
                    if ((cmd >> 16) & 1) {
                        gSP1Triangle(gfx++, tri->a, tri->b, tri->c, 0);
                        tri++;
                    }
                    u64 pair;
                    while (tri < triEnd) {
                        pair = *(u64*)tri;
                        tri += 2;
                        *(u64*)gfx++ = (pair << 1) | ((u64)G_TRI2 << 56);
                    }
                    p++;
                    break;
                }
                case 0x50000000:
                    index = cmd & 0xFFFF;
                    if (index < count) {
                        gSPMatrix(gfx++, (u32)&bones[index] - 0x80000000, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
                    }
                    p++;
                    break;
                case 0x40000000: {
                    index = cmd & 0xFFFF;
                    ctx->emitMaterial(override->materialTable.entries[index], &gfx);
                    GolSurface* tex = ctx->currentTexture;
                    if (tex != NULL) {
                        u32 size = tex->width;
                        u32 bit;
                        shiftS = 0;
                        if (size <= 0x80) {
                            bit = 0x80;
                            while (!(size & bit)) {
                                bit >>= 1;
                                shiftS++;
                            }
                        }
                        size = tex->height;
                        shiftT = 0;
                        if (size <= 0x80) {
                            bit = 0x80;
                            while (!(size & bit)) {
                                bit >>= 1;
                                shiftT++;
                            }
                        }
                    }
                    p++;
                    break;
                }
                case 0x60000000:
                    p = end;
                    break;
                default:
                    p++;
                    break;
            }
        }
        dl->commit(gfx - start);
    }
}

// Like buildDisplayList for one node's run of the command list (a BSP node of the world model),
// with the display list reserved for the largest run (maxDlSize).
void N64Model::buildNodeDisplayList(N64RenderContext* ctx, N64DisplayList* dl, Mtx* m, GolModelBase* override, BspTree_Leaf* node) {
    Gfx* gfx;

    if (override == NULL) {
        override = this;
    }
    if (dl->reserve(&gfx, maxDlSize)) {
        Gfx* start = gfx;
        GdbModelIndexArray::Indices* indices = faces->triangles;
        gSPMatrix(gfx++, (u32)m - 0x80000000, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        u32* p = &commands[node->first];
        u32* end = &commands[node->first + node->count];
        while (p < end) {
            u32 cmd = *p;
            u32 index;
            switch (cmd & 0x70000000) {
                case 0: {
                    index = cmd & 0xFFFF;
                    u32 slot = (cmd >> 22) & 0x3F;
                    u32 count = ((cmd >> 16) & 0x3F) + 1;
                    N64VertexArray_Vertex* v = vertices->vertices + index;
                    gSPVertex(gfx++, (u32)v - 0x80000000, count, slot);
                    p++;
                    break;
                }
                case 0x10000000: {
                    index = cmd & 0xFFFF;
                    GdbModelIndexArray::Indices* tri = &indices[index];
                    GdbModelIndexArray::Indices* triEnd = &indices[index + ((cmd >> 16) & 0xFFF)];
                    if ((cmd >> 16) & 1) {
                        gSP1Triangle(gfx++, tri->a, tri->b, tri->c, 0);
                        tri++;
                    }
                    u64 pair;
                    while (tri < triEnd) {
                        pair = *(u64*)tri;
                        tri += 2;
                        *(u64*)gfx++ = (pair << 1) | ((u64)G_TRI2 << 56);
                    }
                    p++;
                    break;
                }
                case 0x40000000:
                    index = cmd & 0xFFFF;
                    ctx->emitMaterial(override->materialTable.entries[index], &gfx);
                    p++;
                    break;
                case 0x60000000:
                    p = end;
                    break;
                default:
                    p++;
                    break;
            }
        }
        dl->commit(gfx - start);
    }
}

// The display-list size the command list needs (see computeMaxDlSize).
u32 N64Model::computeDlSize(s32 unused, u32 count) {
    u32 n = 0x10;
    u32* p = commands;
    u32* end = p + this->commandCount;
    u32 cmd;
    while (p < end) {
        cmd = *p;
        switch (cmd & 0x70000000) {
            case 0:
                n += 1;
                p++;
                break;
            case 0x10000000:
                cmd >>= 16;
                n += ((cmd & 0xFFF) >> 1) + (cmd & 1);
                p++;
                break;
            case 0x40000000:
                n += 35;
                p++;
                break;
            case 0x50000000:
                n += 2;
                p++;
                break;
            case 0x60000000:
                p = end;
                n += 1;
                break;
            default:
                p++;
                break;
        }
    }
    return n;
}

// The largest display-list size a leaf of `tree` needs: 16 plus, per command, 1 (vertex load),
// (n + 1) / 2 (n faces), 35 (material), 2 (bone), 1 (end). Every leaf counts the whole command list,
// not its own run.
void N64Model::computeMaxDlSize(BspTree* tree) {
    maxDlSize = 0;
    u32 count = tree->nodeCount;
    for (u32 i = 0; i < count; i++) {
        BspTree_Node* node = &tree->nodes[i];
        u32 n = 0x10;
        if (node->type == 0) {
            continue;
        }
        u32* p = commands;
        u32* end = p + this->commandCount;
        u32 cmd;
        while (p < end) {
            cmd = *p;
            switch (cmd & 0x70000000) {
                case 0:
                    n += 1;
                    p++;
                    break;
                case 0x10000000:
                    cmd >>= 16;
                    n += ((cmd & 0xFFF) >> 1) + (cmd & 1);
                    p++;
                    break;
                case 0x40000000:
                    n += 35;
                    p++;
                    break;
                case 0x50000000:
                    n += 2;
                    p++;
                    break;
                case 0x60000000:
                    p = end;
                    n += 1;
                    break;
                default:
                    p++;
                    break;
            }
        }
        if (maxDlSize < n) {
            maxDlSize = n;
        }
    }
}

// Runs the command list on the render context: triangles (0), strips (1), bone (5) and
// material (4) commands, up to the end (6). Materials come from `override` when it is set.
void N64Model::drawTransformed(N64RenderContext* ctx, GolModelBase* override) {
    if (override == NULL) {
        override = this;
    }
    ctx->drawBatch.triangles = faces->triangles;
    u32* p = commands;
    u32* end = p + this->commandCount;
    while (p < end) {
        u32 cmd = *p;
        switch (cmd & 0x70000000) {
            case 0:
                ctx->transformVertices((cmd >> 22) & 0x3F, cmd & 0xFFFF, ((cmd >> 16) & 0x3F) + 1);
                p++;
                break;
            case 0x10000000:
                ctx->runCallbackDraw(cmd & 0xFFFF, (cmd >> 16) & 0xFFF);
                p++;
                break;
            case 0x50000000:
                ctx->setBoneMatrix(cmd & 0xFFFF);
                p++;
                break;
            case 0x40000000:
                ctx->setCallbackMaterial(override->materialTable.entries[cmd & 0xFFFF]);
                p++;
                break;
            case 0x60000000:
                p = end;
                break;
            default:
                p++;
                break;
        }
    }
}
