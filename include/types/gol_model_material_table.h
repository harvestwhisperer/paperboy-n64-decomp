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

    void func_80021380(GolRenderDevice* ctx, GolFileParser* file) asm("func_80021380");
    static void func_8002151C(s32 value) asm("func_8002151C");
    void func_80021528(s32 index, GolMaterial* value) asm("func_80021528");
    void func_8002153C(s32 index, const char* name) asm("func_8002153C");
    s32 func_800215DC(const char* name) asm("func_800215DC");
    void func_80021680() asm("func_80021680");
    void func_800216C0(GolRenderDevice* ctx, const char* path, s32 useBinaryParser) asm("func_800216C0");
    void func_80021808(GolRenderDevice* ctx, u32 count) asm("func_80021808");
};

#endif
