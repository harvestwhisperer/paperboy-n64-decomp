#ifndef GOL_MODEL_MATERIAL_TABLE_H
#define GOL_MODEL_MATERIAL_TABLE_H

#include "common.h"

class GolRenderDevice;
class GolFileParser;

class GolMaterial;

struct GolModelMaterialTable {
    /* 0x00 */ GolRenderDevice* context;
    /* 0x04 */ u32 count;
    /* 0x08 */ GolMaterial** entries;

    GolModelMaterialTable();
    ~GolModelMaterialTable();

    void read(GolRenderDevice* ctx, GolFileParser* file);
    static void setHeap(s32 value);
    void setMaterial(s32 index, GolMaterial* value);
    void setMaterialByName(s32 index, const char* name);
    s32 findMaterial(const char* name);
    void free();
    void load(GolRenderDevice* ctx, const char* path, s32 useBinaryParser);
    void alloc(GolRenderDevice* ctx, u32 count);
};

#endif
