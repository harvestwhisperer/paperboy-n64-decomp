#ifndef GOL_MODEL_BASE_H
#define GOL_MODEL_BASE_H

#pragma interface

#include "types/gdb_model_index_array.h"
#include "types/gdb_vertex_array.h"
#include "types/gol_model_material_table.h"
#include "types/vector.h"

extern s32 gModelHeap;

struct GolFacePlane {
    /* 0x00 */ Vec3f normal;
    /* 0x0C */ f32 distance;
};

struct GolModelBase {
    /* 0x00 */ GolModelMaterialTable materialTable;
    /* 0x0C */ GdbVertexArray* unkC;
    /* 0x10 */ GdbVertexArray* unk10;
    /* 0x14 */ GdbModelIndexArray* unk14;
    /* 0x18 */ GolFacePlane* unk18;
    /* 0x1C */ u32 unk1C;
    /* 0x20 */ u32* unk20;
    /* 0x24 */ Vec3f unk24;
    /* 0x30 */ f32 unk30;
    /* 0x34 */ Vec3f unk34;
    /* 0x40 */ f32 unk40;
    /* 0x44 */ s32 unk44;

    s32 hasCommands();
    GolModelMaterialTable* getMaterialTable();
    void getBounds(Vec3f* out, f32* radius);
    void getHalfExtents(Vec3f* out);
    void setBounds(Vec3f* pos, f32 radius);
    u32 getCommandCount();
    u32 getCommand(s32 idx);
    u32* getCommands();
    void setCommand(s32 idx, u32 val);
    void writeTriangleCmd(s32 idx, s32 arg2, s32 arg3, s32 arg4);
    void writeStripCmd(s32 idx, s32 arg2, s32 arg3);
    void writeTextureCmd(s32 idx, s32 val);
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
    virtual void readUvVertices(GolFileParser* file) = 0;
    virtual void readColorVertices(GolFileParser* file) = 0;
    virtual void readNormalVertices(GolFileParser* file);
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
    virtual void vfunc16(VertexColorAdjust* op) asm("func_800237B4");
    virtual void vfunc17() asm("func_80023788");
};

inline s32 GolModelBase::hasCommands() {
    return unk20 != NULL;
}

inline GolModelMaterialTable* GolModelBase::getMaterialTable() {
    return &materialTable;
}

inline void GolModelBase::getBounds(Vec3f* out, f32* radius) {
    *out = unk24;
    *radius = unk30;
}

inline void GolModelBase::getHalfExtents(Vec3f* out) {
    *out = unk34;
}

inline void GolModelBase::setBounds(Vec3f* pos, f32 radius) {
    unk24 = *pos;
    unk30 = radius;
}

inline u32 GolModelBase::getCommandCount() {
    return unk1C;
}

inline u32 GolModelBase::getCommand(s32 idx) {
    return unk20[idx];
}

inline u32* GolModelBase::getCommands() {
    return unk20;
}

inline void GolModelBase::setCommand(s32 idx, u32 val) {
    unk20[idx] = val;
}

inline void GolModelBase::writeTriangleCmd(s32 idx, s32 arg2, s32 arg3, s32 arg4) {
    unk20[idx] = 0;
    unk20[idx] |= (arg2 & 0x3F) << 22;
    unk20[idx] |= ((arg4 - 1) & 0x3F) << 16;
    unk20[idx] |= arg3 & 0xFFFF;
    unk44 = 1;
}

inline void GolModelBase::writeStripCmd(s32 idx, s32 arg2, s32 arg3) {
    unk20[idx] = 0x10000000;
    unk20[idx] |= (arg3 & 0xFFF) << 16;
    unk20[idx] |= arg2 & 0xFFFF;
    unk44 = 1;
}

inline void GolModelBase::writeTextureCmd(s32 idx, s32 val) {
    unk20[idx] = 0x50000000;
    unk20[idx] |= val & 0xFFFFFF;
    unk44 = 1;
}

inline void GolModelBase::writeMaterialCmd(s32 idx, s32 val) {
    unk20[idx] = 0x40000000;
    unk20[idx] |= val & 0xFFFFFF;
    unk44 = 1;
}

inline void GolModelBase::writeEndCmd(s32 idx) {
    unk20[idx] = 0x60000000;
    unk44 = 1;
}

inline s32 GolModelBase::isDirty() {
    return unk44;
}

inline f32 GolModelBase::getScale() {
    return unk40;
}

inline void GolModelBase::setScale(f32 arg1) {
    unk40 = arg1;
}

inline GolFacePlane* GolModelBase::getPlane(s32 idx) {
    return &unk18[idx];
}

inline s32 GolModelBase::hasNormals() {
    u16 val = unkC->unk2;
    // the named constant keeps the compiler from turning this into a range test
    s32 two = 2;
    s32 result = 0;
    if (val == two || val == 3) {
        result = 1;
    }
    return result;
}

inline u32 GolModelBase::getFaceCount() {
    return unk14->unk0;
}

inline GdbModelIndexArray* GolModelBase::getIndexArrayPtr() {
    return unk14;
}

inline s32 GolModelBase::getHeap() {
    return gModelHeap;
}

#endif
