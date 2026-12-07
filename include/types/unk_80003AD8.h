#ifndef UNK_80003AD8_H
#define UNK_80003AD8_H

#include "common.h"
#include "types/gol_model_entity.h"
#include "types/gol_model_material_table.h"
#include "types/unk_80001820.h"
#include "types/unk_80002BC8.h"
#include "types/unk_80002C58.h"
#include "types/gol_texture.h"
#include "types/vector.h"
#include "types/unk_8012CF40.h"

class GolRenderDevice;
class Unk_800034F8;
class Unk_80003140;
class Unk_800BCC90;
class Unk_8012D0D0;
class N64Camera;
struct Unk_800031C0;

// The game's scene: the resources each kind of name refers to (.tdf texture sets, .mdf
// material sets, .adf animation sets, .gdf models, .sdf/.bdf/.maf ...), built by vfunc3/vfunc4.
struct Unk_80003AD8 : Unk_8012CF40 {
    /* 0x0F0 */ Unk_800034F8* textures;
    /* 0x0F4 */ Unk_80002BC8* materialSets;
    /* 0x0F8 */ Unk_80000FA0* animSets;
    /* 0x0FC */ Unk_80002C58* models;
    /* 0x100 */ GolModelMaterialTable* materialTables;
    /* 0x104 */ Unk_80003140* unk104;
    /* 0x108 */ Unk_800BCC90* unk108;
    /* 0x10C */ Unk_800031C0* billboards;
    /* 0x110 */ Unk_8012D0D0* unk110;
    /* 0x114 */ N64Camera* cameras;

    Unk_80003AD8();
    void vfunc3() asm("func_8003B430");
    void vfunc4() asm("func_8003B8D4");
    ~Unk_80003AD8();
    void vfunc7() asm("func_8003BFC8");
    void vfunc8(GolRenderDevice* dev) asm("func_8003C4DC");
    void vfunc9(GolRenderDevice* r) asm("func_8003C45C");
    void vfunc10(GolRenderDevice* r) asm("func_8003C3DC");
    void vfunc11(GolRenderDevice* dev) asm("func_8003C360");
    Unk_800034F8* vfunc12(u32 i) asm("func_8003C648");
    Unk_80002BC8* vfunc13(u32 i) asm("func_8003C638");
    Unk_80000FA0* vfunc14(u32 i) asm("func_8003C620");
    Unk_80002C58* vfunc15(u32 i) asm("func_8003C600");
    GolModelMaterialTable* vfunc16(u32 i) asm("func_8003C5E8");
    Unk_80003140* vfunc17(u32 i) asm("func_8003C5D0");
    Unk_800BCC90* vfunc18(u32 i) asm("func_8003C5B0");
    Unk_800031C0* vfunc19(u32 i) asm("func_8003C590");
    Unk_8012D0D0* vfunc20(u32 i) asm("func_8003C578");
    N64Camera* vfunc21(u32 i) asm("func_8003C558");
};
SIZE_ASSERT(Unk_80003AD8, 0x118);

#endif
