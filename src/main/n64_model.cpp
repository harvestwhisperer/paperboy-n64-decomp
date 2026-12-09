#include "common.h"
#include "types/n64_model.h"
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

INCLUDE_RODATA("src/main/n64_model", D_80002C40);

// Loads `count` vertices from `start` of the vertex array into vertex-buffer slot `first`.
static inline void addVertices(Gfx** pgfx, N64VertexArray* verts, u32 cmd) {
    u32 start = cmd & 0xFFFF;
    u32 first = (cmd >> 22) & 0x3F;
    u32 count = ((cmd >> 16) & 0x3F) + 1;
    gSPVertex((*pgfx)++, (u32)(verts->unkC + start) - 0x80000000, count, first);
}

// Triangles from the index array: one G_TRI1 for an odd count, then the rest in pairs, whose
// index words are already laid out as G_TRI2 commands shifted right by one bit.
static inline void addTriangles(Gfx** pgfx, GdbModelIndexArray::Indices* indices, u32 cmd) {
    GdbModelIndexArray::Indices* tri = &indices[cmd & 0xFFFF];
    GdbModelIndexArray::Indices* end = &indices[(cmd & 0xFFFF) + ((cmd >> 16) & 0xFFF)];
    if ((cmd >> 16) & 1) {
        gSP1Triangle((*pgfx)++, tri->a, tri->b, tri->c, 0);
        tri++;
    }
    while (tri < end) {
        u64 pair = *(u64*)tri;
        tri += 2;
        ((u64*)*pgfx)[0] = (pair << 1) | ((u64)G_TRI2 << 56);
        (*pgfx)++;
    }
}

// Draws the model with matrix `m`: runs the command list into display list `dl`.
#ifdef NON_MATCHING
void N64Model::buildDisplayList(N64RenderContext* ctx, N64DisplayList* dl, Mtx* m, GolModelBase* override) {  // differs: register allocation (this, m and the &gfx copy) and the vertex command's schedule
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
        GdbModelIndexArray::Indices* indices = faces->unk8;
        gSPMatrix(gfx++, (u32)m - 0x80000000, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        u32* p = commands;
        u32* end = p + this->commandCount;
        while (p < end) {
            u32 cmd = *p;
            switch (cmd & 0x70000000) {
                case 0:
                    addVertices(&gfx, vertices, cmd);
                    break;
                case 0x10000000:
                    addTriangles(&gfx, indices, cmd);
                    break;
                case 0x40000000:
                    ctx->emitMaterial(override->materialTable.entries[cmd & 0xFFFF], &gfx);
                    break;
                case 0x60000000:
                    p = end;
                    continue;
            }
            p++;
        }
        dl->commit(gfx - start);
    }
}
#else
INCLUDE_ASM("src/main/n64_model", buildDisplayList__8N64ModelP16N64RenderContextP14N64DisplayListP3MtxP12GolModelBase);
#endif

// How far texture coordinates for a 128-texel side shift right for a side of `size` texels
// (0 above 128).
static inline u32 texShift(u32 size) {
    u32 shift = 0;
    if (size <= 0x80) {
        for (u32 bit = 0x80; !(size & bit); bit >>= 1) {
            shift++;
        }
    }
    return shift;
}

// addVertices, then each loaded vertex's texture coordinates offset by (ds, dt) and shifted
// right by (shiftS, shiftT).
static inline void addScrolledVertices(Gfx** pgfx, N64VertexArray* verts, u32 cmd, s16 ds, s16 dt, u32 shiftS, u32 shiftT) {
    u32 slot = (cmd >> 22) & 0x3F;
    u32 count = ((cmd >> 16) & 0x3F) + 1;
    N64VertexArray_Vertex* v = &verts->unkC[cmd & 0xFFFF];
    N64VertexArray_Vertex* end = v + count;
    gSPVertex((*pgfx)++, (u32)v - 0x80000000, count, slot);
    for (; v < end; v++) {
        gSPModifyVertex((*pgfx)++, slot, G_MWO_POINT_ST, (((v->s + ds) >> shiftS) << 16) | ((v->t + dt) >> shiftT));
        slot++;
    }
}

// Like buildDisplayList, with the texture scrolled by (s, t) texels: after each vertex load, every
// loaded vertex's texture coordinates are offset and scaled to the current texture's size.
#ifdef NON_MATCHING
void N64Model::buildDisplayListScrolled(N64RenderContext* ctx, N64DisplayList* dl, Mtx* m, GolModelBase* override, f32 s, f32 t) {  // differs: registers and frame (override and dt stay on the stack in the ROM)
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
    if (dl->reserve(&gfx, size + vertices->unk0 * 4)) {
        Gfx* start = gfx;
        GdbModelIndexArray::Indices* indices = faces->unk8;
        gSPMatrix(gfx++, (u32)m - 0x80000000, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        u32* p = commands;
        u32* end = p + this->commandCount;
        s16 ds = s * 127.0f * 32.0f;
        s16 dt = t * 127.0f * 32.0f;
        while (p < end) {
            u32 cmd = *p;
            switch (cmd & 0x70000000) {
                case 0:
                    addScrolledVertices(&gfx, vertices, cmd, ds, dt, shiftS, shiftT);
                    break;
                case 0x10000000:
                    addTriangles(&gfx, indices, cmd);
                    break;
                case 0x40000000:
                    ctx->emitMaterial(override->materialTable.entries[cmd & 0xFFFF], &gfx);
                    if (ctx->unk14C != NULL) {
                        shiftS = texShift(ctx->unk14C->unk26);
                        shiftT = texShift(ctx->unk14C->unk28);
                    }
                    break;
                case 0x60000000:
                    p = end;
                    continue;
            }
            p++;
        }
        dl->commit(gfx - start);
    }
}
#else
INCLUDE_ASM("src/main/n64_model", buildDisplayListScrolled__8N64ModelP16N64RenderContextP14N64DisplayListP3MtxP12GolModelBaseff);
#endif

// Like buildDisplayList, for a skinned model: a bone command (5) loads bone `n`'s matrix when the
// skeleton has it.
#ifdef NON_MATCHING
void N64Model::buildSkinnedDisplayList(N64RenderContext* ctx, N64DisplayList* dl, Mtx* m, Mtx* bones, u32 count, GolModelBase* override) {  // differs: registers and the case bodies' schedule (3 instructions shorter)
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
        GdbModelIndexArray::Indices* indices = faces->unk8;
        gSPMatrix(gfx++, (u32)m - 0x80000000, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        u32* p = commands;
        u32* end = p + this->commandCount;
        while (p < end) {
            u32 cmd = *p;
            switch (cmd & 0x70000000) {
                case 0:
                    addVertices(&gfx, vertices, cmd);
                    break;
                case 0x10000000:
                    addTriangles(&gfx, indices, cmd);
                    break;
                case 0x40000000:
                    ctx->emitMaterial(override->materialTable.entries[cmd & 0xFFFF], &gfx);
                    break;
                case 0x50000000:
                    if ((cmd & 0xFFFF) < count) {
                        gSPMatrix(gfx++, (u32)&bones[cmd & 0xFFFF] - 0x80000000, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
                    }
                    break;
                case 0x60000000:
                    p = end;
                    continue;
            }
            p++;
        }
        dl->commit(gfx - start);
    }
}
#else
INCLUDE_ASM("src/main/n64_model", buildSkinnedDisplayList__8N64ModelP16N64RenderContextP14N64DisplayListP3MtxT3UlP12GolModelBase);
#endif

// buildSkinnedDisplayList with a second matrix per bone, loaded as the projection.
#ifdef NON_MATCHING
void N64Model::buildSkinnedDisplayListProj(N64RenderContext* ctx, N64DisplayList* dl, Mtx* m, Mtx* bones, Mtx* bones2, u32 count, GolModelBase* override) {  // differs: registers and the case bodies' schedule (3 instructions shorter)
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
        GdbModelIndexArray::Indices* indices = faces->unk8;
        gSPMatrix(gfx++, (u32)m - 0x80000000, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        u32* p = commands;
        u32* end = p + this->commandCount;
        while (p < end) {
            u32 cmd = *p;
            switch (cmd & 0x70000000) {
                case 0:
                    addVertices(&gfx, vertices, cmd);
                    break;
                case 0x10000000:
                    addTriangles(&gfx, indices, cmd);
                    break;
                case 0x40000000:
                    ctx->emitMaterial(override->materialTable.entries[cmd & 0xFFFF], &gfx);
                    break;
                case 0x50000000:
                    if ((cmd & 0xFFFF) < count) {
                        gSPMatrix(gfx++, (u32)&bones[cmd & 0xFFFF] - 0x80000000, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
                        gSPMatrix(gfx++, (u32)&bones2[cmd & 0xFFFF] - 0x80000000, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
                    }
                    break;
                case 0x60000000:
                    p = end;
                    continue;
            }
            p++;
        }
        dl->commit(gfx - start);
    }
}
#else
INCLUDE_ASM("src/main/n64_model", buildSkinnedDisplayListProj__8N64ModelP16N64RenderContextP14N64DisplayListP3MtxN23UlP12GolModelBase);
#endif

// buildSkinnedDisplayList with the texture scrolled as in buildDisplayListScrolled.
#ifdef NON_MATCHING
void N64Model::buildSkinnedDisplayListScrolled(N64RenderContext* ctx, N64DisplayList* dl, Mtx* m, Mtx* bones, u32 count, GolModelBase* override, f32 s, f32 t) {  // differs: registers and frame (the ROM keeps dt on the stack as a shifted word)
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
        GdbModelIndexArray::Indices* indices = faces->unk8;
        gSPMatrix(gfx++, (u32)m - 0x80000000, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        u32* p = commands;
        u32* end = p + this->commandCount;
        s16 ds = s * 127.0f * 32.0f;
        s16 dt = t * 127.0f * 32.0f;
        while (p < end) {
            u32 cmd = *p;
            switch (cmd & 0x70000000) {
                case 0:
                    addScrolledVertices(&gfx, vertices, cmd, ds, dt, shiftS, shiftT);
                    break;
                case 0x10000000:
                    addTriangles(&gfx, indices, cmd);
                    break;
                case 0x40000000:
                    ctx->emitMaterial(override->materialTable.entries[cmd & 0xFFFF], &gfx);
                    if (ctx->unk14C != NULL) {
                        shiftS = texShift(ctx->unk14C->unk26);
                        shiftT = texShift(ctx->unk14C->unk28);
                    }
                    break;
                case 0x50000000:
                    if ((cmd & 0xFFFF) < count) {
                        gSPMatrix(gfx++, (u32)&bones[cmd & 0xFFFF] - 0x80000000, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
                    }
                    break;
                case 0x60000000:
                    p = end;
                    continue;
            }
            p++;
        }
        dl->commit(gfx - start);
    }
}
#else
INCLUDE_ASM("src/main/n64_model", buildSkinnedDisplayListScrolled__8N64ModelP16N64RenderContextP14N64DisplayListP3MtxT3UlP12GolModelBaseff);
#endif

// Like buildDisplayList for one node's run of the command list (a BSP node of the world model),
// with the display list reserved for the largest run (maxDlSize).
#ifdef NON_MATCHING
void N64Model::buildNodeDisplayList(N64RenderContext* ctx, N64DisplayList* dl, Mtx* m, GolModelBase* override, SortedTreeNode* node) {  // differs: registers; the ROM spills the hoisted 0x10000000 around the material call
    Gfx* gfx;

    if (override == NULL) {
        override = this;
    }
    if (dl->reserve(&gfx, maxDlSize)) {
        Gfx* start = gfx;
        GdbModelIndexArray::Indices* indices = faces->unk8;
        gSPMatrix(gfx++, (u32)m - 0x80000000, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        u32* p = &commands[node->first];
        u32* end = &commands[node->first + node->count];
        while (p < end) {
            u32 cmd = *p;
            switch (cmd & 0x70000000) {
                case 0:
                    addVertices(&gfx, vertices, cmd);
                    break;
                case 0x10000000:
                    addTriangles(&gfx, indices, cmd);
                    break;
                case 0x40000000:
                    ctx->emitMaterial(override->materialTable.entries[cmd & 0xFFFF], &gfx);
                    break;
                case 0x60000000:
                    p = end;
                    continue;
            }
            p++;
        }
        dl->commit(gfx - start);
    }
}
#else
INCLUDE_ASM("src/main/n64_model", buildNodeDisplayList__8N64ModelP16N64RenderContextP14N64DisplayListP3MtxP12GolModelBaseP14SortedTreeNode);
#endif

// Runs the command list on the render context: triangles (0), strips (1), bone (5) and
// material (4) commands, up to the end (6). Materials come from `override` when it is set.
#ifdef NON_MATCHING
void N64Model::drawTransformed(N64RenderContext* ctx, GolModelBase* override) {  // differs: the 0x10000000 case constant is hoisted out of the loop
    if (override == NULL) {
        override = this;
    }
    ctx->unkCC8.unk10 = (s32)faces->unk8;
    u32* p = commands;
    u32* end = p + this->commandCount;
    while (p < end) {
        u32 cmd = *p;
        switch (cmd & 0x70000000) {
            case 0:
                ctx->transformVertices((cmd >> 22) & 0x3F, cmd & 0xFFFF, ((cmd >> 16) & 0x3F) + 1);
                break;
            case 0x10000000:
                ctx->runCallbackDraw(cmd & 0xFFFF, (cmd >> 16) & 0xFFF);
                break;
            case 0x50000000:
                ctx->setBoneMatrix(cmd & 0xFFFF);
                break;
            case 0x40000000:
                ctx->setCallbackMaterial(override->materialTable.entries[cmd & 0xFFFF]);
                break;
            case 0x60000000:
                p = end;
                continue;
        }
        p++;
    }
}
#else
INCLUDE_ASM("src/main/n64_model", drawTransformed__8N64ModelP16N64RenderContextP12GolModelBase);
#endif

// The largest display-list size any used entry of `set` needs: 16 plus, per command word,
// 1 (triangles), (n + 1) / 2 (type 1), 35 (material), 2 (type 5), 1 (end).
#ifdef NON_MATCHING
void N64Model::computeMaxDlSize(N64Model_NodeList* set) {  // differs: register allocation (the count and the pointers swap registers)
    u32 i;
    maxDlSize = 0;
    for (i = 0; i < set->count; i++) {
        u32 n = 0x10;
        if (set->items[i].unk0 == 0) {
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
                    break;
                case 0x10000000:
                    cmd >>= 16;
                    n += ((cmd & 0xFFF) >> 1) + (cmd & 1);
                    break;
                case 0x40000000:
                    n += 35;
                    break;
                case 0x50000000:
                    n += 2;
                    break;
                case 0x60000000:
                    p = end;
                    n += 1;
                    continue;
            }
            p++;
        }
        if (maxDlSize < n) {
            maxDlSize = n;
        }
    }
}
#else
INCLUDE_ASM("src/main/n64_model", computeMaxDlSize__8N64ModelP17N64Model_NodeList);
#endif

// The display-list size the command list needs (see computeMaxDlSize).
#ifdef NON_MATCHING
u32 N64Model::computeDlSize(s32 unused, u32 count) {  // differs: register allocation (count and pointer swap registers)
    u32 n = 0x10;
    u32* p = commands;
    u32* end = p + this->commandCount;
    u32 cmd;
    while (p < end) {
        cmd = *p;
        switch (cmd & 0x70000000) {
            case 0:
                n += 1;
                break;
            case 0x10000000:
                cmd >>= 16;
                n += ((cmd & 0xFFF) >> 1) + (cmd & 1);
                break;
            case 0x40000000:
                n += 35;
                break;
            case 0x50000000:
                n += 2;
                break;
            case 0x60000000:
                p = end;
                n += 1;
                continue;
        }
        p++;
    }
    return n;
}
#else
INCLUDE_ASM("src/main/n64_model", computeDlSize__8N64ModellUl);
#endif

void N64Model::readNormalVertices(GolFileParser* file) {
    if (vertices != NULL) {
        file->parseError(0x12);
    }
    Heap_PushId(gModelHeap);
    N64LitVertexArray* v = new N64LitVertexArray;
    vertices = v;
    positions = v;
    Heap_PopId();
    if (vertices == NULL) {
        __assert(D_80002C40, NULL, 0, NULL);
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
        __assert(D_80002C40, NULL, 0, NULL);
    }
    vertices->read(file);
}

void N64Model::readUvVertices(GolFileParser* file) {
    if (vertices != NULL) {
        file->parseError(0x12);
    }
    Heap_PushId(gModelHeap);
    N64TexVertexArray* v = new N64TexVertexArray;
    vertices = v;
    positions = v;
    Heap_PopId();
    if (vertices == NULL) {
        __assert(D_80002C40, NULL, 0, NULL);
    }
    vertices->read(file);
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
            __assert(D_80002C40, NULL, 0, NULL);
            break;
    }
    positions = vertices;
    Heap_PopId();
    if (vertices == NULL) {
        __assert(D_80002C40, NULL, 0, NULL);
    }
    GolModelBase_AllocFacesAndCommands(this, faceCount, commandCount);
    vertices->allocate(vertexCount);
    maxDlSize = 0;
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

N64Model::~N64Model() {
    N64Model::free();
}

N64Model::N64Model() {
    vertices = NULL;
    dlSize = 0;
    maxDlSize = 0;
}

N64VertexArray* N64Model::getVertices() {
    return vertices;
}

u32 N64Model::getMaxDlSize() {
    return maxDlSize;
}

u32 N64Model::getDlSize() {
    return dlSize;
}
