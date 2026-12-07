#ifndef N64_MODEL_H
#define N64_MODEL_H

#include "common.h"
#include <PR/mbi.h>
#include <PR/gbi.h>
#include "types/gol_model_base.h"
#include "types/n64_vertex_array.h"

class GolFileParser;
class GolRenderDevice;
class N64RenderContext;
struct N64DisplayList;
struct SortedTreeNode;

// What computeMaxDlSize sizes display lists for: `count` entries of 0x20 bytes.
struct N64Model_NodeList_Item {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u8 pad2[0x1E];
};
struct N64Model_NodeList {
    /* 0x00 */ u32 count;
    /* 0x04 */ N64Model_NodeList_Item* items;
};

// A GolModelBase drawn from one vertex array (`vertices`: N64TexVertexArray, N64LitVertexArray,
// N64ColorNormalVertexArray or N64ColorVertexArray, also kept in GolModelBase::unkC) and the base's command list
// (unk20: words whose bits 28-30 select draw triangles 0, 1; material 4; 5; end 6).
struct N64Model : GolModelBase {
    /* 0x4C */ N64VertexArray* vertices;
    /* 0x50 */ u32 dlSize;     // display-list commands the command list needs
    /* 0x54 */ u32 maxDlSize;

    N64Model();
    void readUvVertices(GolFileParser* file);  // reads an N64TexVertexArray
    void readColorVertices(GolFileParser* file);  // reads an N64ColorVertexArray
    void readNormalVertices(GolFileParser* file);  // reads an N64LitVertexArray
    ~N64Model();
    void load(GolRenderDevice* ctx, const char* path, s32 useBinaryParser);
    // type 1 N64TexVertexArray, 2 N64LitVertexArray, 3 N64ColorNormalVertexArray
    void create(GolRenderDevice* ctx, u16 type, s32 vertexCount, s32 faceCount, u32 commandCount, u32 materialCount);
    void free();                    // releases the vertex array

    void computeMaxDlSize(N64Model_NodeList* set);
    u32 computeDlSize(s32 unused, u32 count);
    N64VertexArray* getVertices();
    u32 getMaxDlSize();
    u32 getDlSize();

    // Draw calls N64RenderContext makes (`override` is the entity's override model for the slot).
    void buildDisplayList(N64RenderContext* ctx, N64DisplayList* dl, Mtx* m, GolModelBase* override);
    void buildDisplayListScrolled(N64RenderContext* ctx, N64DisplayList* dl, Mtx* m, GolModelBase* override, f32 s, f32 t);
    void buildSkinnedDisplayList(N64RenderContext* ctx, N64DisplayList* dl, Mtx* m, Mtx* bones, u32 count, GolModelBase* override);
    void buildSkinnedDisplayListProj(N64RenderContext* ctx, N64DisplayList* dl, Mtx* m, Mtx* bones, Mtx* bones2, u32 count, GolModelBase* override);
    void buildSkinnedDisplayListScrolled(N64RenderContext* ctx, N64DisplayList* dl, Mtx* m, Mtx* bones, u32 count, GolModelBase* override, f32 s, f32 t);
    void buildNodeDisplayList(N64RenderContext* ctx, N64DisplayList* dl, Mtx* m, GolModelBase* override, SortedTreeNode* node);
    void drawTransformed(N64RenderContext* ctx, GolModelBase* override);
};
SIZE_ASSERT(N64Model, 0x58);

#endif
