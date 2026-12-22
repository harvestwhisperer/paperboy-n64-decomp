#ifndef GOL_MODEL_BASE_H
#define GOL_MODEL_BASE_H

#include "types/gdb_model_index_array.h"
#include "types/gdb_vertex_array.h"
#include "types/gol_model_material_table.h"
#include "types/vector.h"

extern s32 gModelHeap;

struct GolFacePlane {
    /* 0x00 */ Vec3f normal;
    /* 0x0C */ f32 distance;
};

// A model command (GolModelBase::commands): the kind in bits 28..30, its operands below.
#define MODELCMD_KIND 0x70000000
#define MODELCMD_VERTICES 0x00000000   // load vertices: first slot, count - 1, first vertex
#define MODELCMD_FACES 0x10000000      // draw faces: count, first face
#define MODELCMD_MATERIAL 0x40000000   // use a material: index
#define MODELCMD_BONE 0x50000000       // load a bone's matrix: index
#define MODELCMD_END 0x60000000

// The vertices the RSP holds at a time (F3DEX2).
#define VERTEX_CACHE_SIZE 32

#define MODELCMD_INDEX(cmd) ((cmd) & 0xFFFF)
#define MODELCMD_VERTEX_SLOT(cmd) (((cmd) >> 22) & 0x3F)
#define MODELCMD_VERTEX_COUNT(cmd) ((((cmd) >> 16) & 0x3F) + 1)
#define MODELCMD_FACE_COUNT(cmd) (((cmd) >> 16) & 0xFFF)

struct GolModelBase {
    /* 0x00 */ GolModelMaterialTable materialTable;
    /* 0x0C */ GdbVertexArray* positions;
    /* 0x10 */ GdbVertexArray* vertexArray;
    /* 0x14 */ GdbModelIndexArray* faces;
    /* 0x18 */ GolFacePlane* facePlanes;
    /* 0x1C */ u32 commandCount;
    /* 0x20 */ u32* commands;
    /* 0x24 */ Vec3f boundCenter;
    /* 0x30 */ f32 boundRadius;
    /* 0x34 */ Vec3f halfExtent;
    /* 0x40 */ f32 scale;
    /* 0x44 */ s32 dirtyFlags;

    s32 hasCommands();
    GolModelMaterialTable* getMaterialTable();
    void getBounds(Vec3f* out, f32* radius);
    void getHalfExtents(Vec3f* out);
    void setBounds(Vec3f* pos, f32 radius);
    u32 getCommandCount();
    u32 getCommand(s32 idx);
    u32* getCommands();
    void setCommand(s32 idx, u32 val);
    void writeLoadVerticesCmd(s32 idx, s32 arg2, s32 arg3, s32 arg4);
    void writeFacesCmd(s32 idx, s32 arg2, s32 arg3);
    void writeBoneCmd(s32 idx, s32 val);
    void writeMaterialCmd(s32 idx, s32 val);
    void writeEndCmd(s32 idx);
    s32 isDirty();
    f32 getScale();
    void setScale(f32 arg1);
    GolFacePlane* getPlane(s32 idx);
    s32 hasNormals();
    u32 getFaceCount();
    GdbModelIndexArray* getIndexArrayPtr();
    static s32 getHeap();

    GolModelBase();

    virtual void readCommands(GolFileParser* file);
    virtual void readIndices(GolFileParser* file);
    virtual void readVertices(GolFileParser* file);
    virtual void readTexVertices(GolFileParser* file) = 0;
    virtual void readColorVertices(GolFileParser* file) = 0;
    virtual void readLitVertices(GolFileParser* file);
    virtual ~GolModelBase();
    virtual void load(GolRenderDevice* ctx, const char* path, s32 useBinaryParser);
    // sets up an empty model of vertex-array `type`: materials, vertices, faces, commands
    virtual void create(GolRenderDevice* ctx, u16 type, s32 vertexCount, s32 faceCount, u32 commandCount, u32 materialCount) = 0;
    virtual void free();
    virtual void getVertexArray(GdbVertexArray** out);
    virtual void markDirtyAndBound(s32 arg1, s32 arg2);
    virtual void getIndexArray(GdbModelIndexArray** out);
    virtual void markDirty(s32 flags);
    virtual void computeBounds(Vec3f* center, f32* radius, f32 scale);
    virtual void adjustColors(VertexColorAdjust* op);
    virtual void restoreColors();

    void computePlanes();
    void mirrorY();
    void allocFacesAndCommands(s32 faceCount, u32 commandCount);
};

inline s32 GolModelBase::hasCommands() {
    return commands != NULL;
}

inline GolModelMaterialTable* GolModelBase::getMaterialTable() {
    return &materialTable;
}

inline void GolModelBase::getBounds(Vec3f* out, f32* radius) {
    *out = boundCenter;
    *radius = boundRadius;
}

inline void GolModelBase::getHalfExtents(Vec3f* out) {
    *out = halfExtent;
}

inline void GolModelBase::setBounds(Vec3f* pos, f32 radius) {
    boundCenter = *pos;
    boundRadius = radius;
}

inline u32 GolModelBase::getCommandCount() {
    return this->commandCount;
}

inline u32 GolModelBase::getCommand(s32 idx) {
    return commands[idx];
}

inline u32* GolModelBase::getCommands() {
    return commands;
}

inline void GolModelBase::setCommand(s32 idx, u32 val) {
    commands[idx] = val;
}

inline void GolModelBase::writeLoadVerticesCmd(s32 idx, s32 arg2, s32 arg3, s32 arg4) {
    commands[idx] = MODELCMD_VERTICES;
    commands[idx] |= (arg2 & 0x3F) << 22;
    commands[idx] |= ((arg4 - 1) & 0x3F) << 16;
    commands[idx] |= arg3 & 0xFFFF;
    dirtyFlags = 1;
}

inline void GolModelBase::writeFacesCmd(s32 idx, s32 arg2, s32 arg3) {
    commands[idx] = MODELCMD_FACES;
    commands[idx] |= (arg3 & 0xFFF) << 16;
    commands[idx] |= arg2 & 0xFFFF;
    dirtyFlags = 1;
}

inline void GolModelBase::writeBoneCmd(s32 idx, s32 val) {
    commands[idx] = MODELCMD_BONE;
    commands[idx] |= val & 0xFFFFFF;
    dirtyFlags = 1;
}

inline void GolModelBase::writeMaterialCmd(s32 idx, s32 val) {
    commands[idx] = MODELCMD_MATERIAL;
    commands[idx] |= val & 0xFFFFFF;
    dirtyFlags = 1;
}

inline void GolModelBase::writeEndCmd(s32 idx) {
    commands[idx] = MODELCMD_END;
    dirtyFlags = 1;
}

inline s32 GolModelBase::isDirty() {
    return dirtyFlags;
}

inline f32 GolModelBase::getScale() {
    return this->scale;
}

inline void GolModelBase::setScale(f32 arg1) {
    this->scale = arg1;
}

inline GolFacePlane* GolModelBase::getPlane(s32 idx) {
    return &facePlanes[idx];
}

inline s32 GolModelBase::hasNormals() {
    u16 val = positions->type;
    // the named constant keeps the compiler from turning this into a range test
    s32 two = 2;
    s32 result = 0;
    if (val == two || val == 3) {
        result = 1;
    }
    return result;
}

inline u32 GolModelBase::getFaceCount() {
    return faces->count;
}

inline GdbModelIndexArray* GolModelBase::getIndexArrayPtr() {
    return faces;
}

inline s32 GolModelBase::getHeap() {
    return gModelHeap;
}

#endif
