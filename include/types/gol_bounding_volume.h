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

    void setNormalFromInt(s32 x, s32 y, s32 z);
    void setNormal(Vec3f* in);
    void getNormal(Vec3f* out);
    f32 dot(Vec3f* v);
};
SIZE_ASSERT(BspNode, 0x14);

struct BspFace {
    /* 0x00 */ u16 v0;
    /* 0x02 */ u16 v1;
    /* 0x04 */ u16 v2;
    /* 0x06 */ u16 material;
};
SIZE_ASSERT(BspFace, 0x8);

struct GolTriangle {
    /* 0x00 */ Vec3f v0;
    /* 0x0C */ Vec3f v1;
    /* 0x18 */ Vec3f v2;
    /* 0x24 */ Vec3f normal;
    /* 0x30 */ f32 d;
};
SIZE_ASSERT(GolTriangle, 0x34);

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
    /* 0x50 */ GolTriangle* triData;
    /* 0x54 */ Vec3f* hitPoint;
    /* 0x58 */ s32* hitIndex;
    /* 0x5C */ f32* hitT;
    /* 0x60 */ // vtable

    GolBoundingVolume();
    virtual ~GolBoundingVolume();
    virtual void load(GolRenderDevice* ctx, const char* path, s32 useBinaryParser);
    virtual void release();

    s32 resolveHit();
    s32 containsPoint(Vec3f* point);
    void reset();
    s32 rayTest(Vec3f* start, Vec3f* end, GolTriangle* triData, Vec3f* hitPoint, s32* hitIndex, f32* hitT);
    void readNodes(GolFileParser* file);
    void readNodesFixed(GolFileParser* file);
    s32 computeDepth();
    void readFaces(GolFileParser* file);
    void readVertices(GolFileParser* file);

    s32 isLoaded();
    void setMaterials(GolModelMaterialTable* s);
    GolModelMaterialTable* getOwnMaterials();
    GdbVertexArray* getVertices();

    void mirrorY();
};

inline s32 GolBoundingVolume::isLoaded() {
    return this->nodes != NULL;
}

inline void GolBoundingVolume::setMaterials(GolModelMaterialTable* s) {
    if (s == NULL) {
        this->materialTablePtr = &this->materialTable;
    } else {
        this->materialTablePtr = s;
    }
}

inline GolModelMaterialTable* GolBoundingVolume::getOwnMaterials() {
    return &this->materialTable;
}

inline GdbVertexArray* GolBoundingVolume::getVertices() {
    return this->mesh;
}

#endif
