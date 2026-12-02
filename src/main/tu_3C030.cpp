#include "common.h"
#include "types/unk_80003AD8.h"
#include "types/render/gol_render_device.h"

INCLUDE_RODATA("src/main/tu_3C030", D_80003A80);

INCLUDE_ASM("src/main/tu_3C030", func_8003B430);

INCLUDE_ASM("src/main/tu_3C030", func_8003B8D4);

INCLUDE_RODATA("src/main/tu_3C030", D_80003A9C);

INCLUDE_RODATA("src/main/tu_3C030", D_80003AA4);

INCLUDE_RODATA("src/main/tu_3C030", D_80003AAC);

INCLUDE_RODATA("src/main/tu_3C030", D_80003AB4);

INCLUDE_RODATA("src/main/tu_3C030", D_80003ABC);

INCLUDE_ASM("src/main/tu_3C030", func_8003BFC8);

void Unk_80003AD8::vfunc11(GolRenderDevice* dev) {
    for (u32 i = 0; i < billboardCount; i++) {
        dev->vfunc45((GolBillboard*)((u8*)billboards + i * 0x68));
    }
}

void Unk_80003AD8::vfunc10(GolRenderDevice* r) {
    for (u32 i = 0; i < animEntityCount; i++) {
        animEntities[i].vfunc8(r);
    }
}

void Unk_80003AD8::vfunc9(GolRenderDevice* r) {
    for (u32 i = 0; i < entityCount; i++) {
        entities[i].vfunc8(r);
    }
}

void Unk_80003AD8::vfunc8(GolRenderDevice* dev) {
    for (u32 i = 0; i < unk58; i++) {
        dev->vfunc36((Unk_800316E4*)((u8*)unkA0 + i * 0x88));
    }
}

void* Unk_80003AD8::vfunc21(u32 i) {
    return (u8*)cameras + i * 0x290;
}

void* Unk_80003AD8::vfunc20(u32 i) {
    return (u8*)unk110 + i * 0x14;
}

void* Unk_80003AD8::vfunc19(u32 i) {
    return (u8*)billboards + i * 0x68;
}

void* Unk_80003AD8::vfunc18(u32 i) {
    return (u8*)unk108 + i * 0x2C;
}

void* Unk_80003AD8::vfunc17(u32 i) {
    return (u8*)unk104 + i * 0x1C;
}

void* Unk_80003AD8::vfunc16(u32 i) {
    return &materialTables[i];
}

void* Unk_80003AD8::vfunc15(u32 i) {
    return &models[i];
}

void* Unk_80003AD8::vfunc14(u32 i) {
    return &animSets[i];
}

void* Unk_80003AD8::vfunc13(u32 i) {
    return &materialSets[i];
}

void* Unk_80003AD8::vfunc12(u32 i) {
    return (u8*)textures + i * 0x20;
}

INCLUDE_RODATA("src/main/tu_3C030", _vt.12Unk_80003AD8);

#ifdef NON_MATCHING
Unk_80003AD8::~Unk_80003AD8() {  // differs: the base destructor is the seg3 class's func_801471F0
    Unk_80003AD8::vfunc7();
}
#else
INCLUDE_ASM("src/main/tu_3C030", _._12Unk_80003AD8);
#endif

Unk_80003AD8::Unk_80003AD8() {
    textures = NULL;
    materialSets = NULL;
    animSets = NULL;
    models = NULL;
    materialTables = NULL;
    unk104 = NULL;
    unk108 = NULL;
    billboards = NULL;
    unk110 = NULL;
    cameras = NULL;
}
