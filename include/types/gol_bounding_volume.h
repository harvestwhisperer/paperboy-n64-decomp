#ifndef GOL_BOUNDING_VOLUME_H
#define GOL_BOUNDING_VOLUME_H

#include "common.h"
#include "types/gdb_vertex_array.h"
#include "types/gol_model_material_table.h"
#include "types/vector.h"

class GolFileParser;
struct GolRenderDevice;

struct BspNode {
    /* 0x00 */ f32 nx;
    /* 0x04 */ f32 ny;
    /* 0x08 */ f32 nz;
    /* 0x0C */ u16 faceStart;
    /* 0x0E */ u16 faceCount;
    /* 0x10 */ u16 children[2]; // front, back; 0xFFFF: solid leaf, 0xFFFE: empty leaf

    void setNormalFromInt(s32 x, s32 y, s32 z) asm("func_801201C4");
    void setNormal(Vec3f* in) asm("func_80120200");
    void getNormal(Vec3f* out) asm("func_801201A8");
    f32 dot(Vec3f* v) asm("func_80120178");
};
SIZE_ASSERT(BspNode, 0x14);

struct BspFace {
    /* 0x00 */ u16 v0;
    /* 0x02 */ u16 v1;
    /* 0x04 */ u16 v2;
    /* 0x06 */ u16 material;
};
SIZE_ASSERT(BspFace, 0x8);

struct TriData {
    /* 0x00 */ Vec3f v0;
    /* 0x0C */ Vec3f v1;
    /* 0x18 */ Vec3f v2;
    /* 0x24 */ Vec3f normal;
    /* 0x30 */ f32 d;
};
SIZE_ASSERT(TriData, 0x34);

struct BspStackEntry {
    /* 0x0 */ Vec3f* vert;
    /* 0x4 */ f32 dist;
    /* 0x8 */ u16 nodeIndex;
    /* 0xA */ u16 visit;
};
SIZE_ASSERT(BspStackEntry, 0xC);

struct GolBoundingVolume {
    /* 0x00 */ u32 numNodes;
    /* 0x04 */ BspNode* nodes;
    /* 0x08 */ GdbVertexArray* mesh;
    /* 0x0C */ u32 numFaces;
    /* 0x10 */ BspFace* faces;
    /* 0x14 */ GolModelMaterialTable materialTable;
    /* 0x20 */ GolModelMaterialTable* materialTablePtr;
    /* 0x24 */ s32 depth;
    /* 0x28 */ BspStackEntry* stack;
    /* 0x2C */ Vec3f start;
    /* 0x38 */ Vec3f end;
    /* 0x44 */ f32 distA;
    /* 0x48 */ f32 distB;
    /* 0x4C */ BspNode* hitNode;
    /* 0x50 */ TriData* triData;
    /* 0x54 */ Vec3f* hitPoint;
    /* 0x58 */ s32* hitIndex;
    /* 0x5C */ f32* hitT;
    /* 0x60 */ // vtable

    GolBoundingVolume();
    virtual ~GolBoundingVolume();
    virtual void vfunc2(GolRenderDevice* ctx, const char* path, s32 useBinaryParser) asm("func_8011F170");
    virtual void vfunc3() asm("func_80120A04");

    s32 func_80120344() asm("func_80120344");
    s32 func_8012021C(Vec3f* point) asm("func_8012021C");
    void func_80120AD0() asm("func_80120AD0");
    s32 func_8011F7B4(Vec3f* start, Vec3f* end, TriData* triData, Vec3f* hitPoint, s32* hitIndex, f32* hitT) asm("func_8011F7B4");
    void func_8011F404(GolFileParser* file) asm("func_8011F404");
    void func_8011F5F4(GolFileParser* file) asm("func_8011F5F4");
    s32 func_8011FF88() asm("func_8011FF88");
    void func_8012084C(GolFileParser* file) asm("func_8012084C");
    void func_80120954(GolFileParser* file) asm("func_80120954");

    s32 func_80120BDC() asm("func_80120BDC");
    void func_80120BC4(GolModelMaterialTable* s) asm("func_80120BC4");
    GolModelMaterialTable* func_80120BBC() asm("func_80120BBC");
    GdbVertexArray* func_80120BB0() asm("func_80120BB0");
};

inline s32 GolBoundingVolume::func_80120BDC() {
    return this->nodes != NULL;
}

inline void GolBoundingVolume::func_80120BC4(GolModelMaterialTable* s) {
    if (s == NULL) {
        this->materialTablePtr = &this->materialTable;
    } else {
        this->materialTablePtr = s;
    }
}

inline GolModelMaterialTable* GolBoundingVolume::func_80120BBC() {
    return &this->materialTable;
}

inline GdbVertexArray* GolBoundingVolume::func_80120BB0() {
    return this->mesh;
}

#endif
