#ifndef UNK_80003AD8_H
#define UNK_80003AD8_H

#include "common.h"
#include "types/gol_model_entity.h"
#include "types/gol_model_material_table.h"
#include "types/unk_80001820.h"
#include "types/unk_80002BC8.h"
#include "types/unk_80002C58.h"

class GolRenderDevice;
struct SceneRenderer;

// seg3 (tu_10B520): a scene description read from a file: per kind a count and a name table
// (counts at 0x08..0x78), and the scene's entities. Only what tu_3C030 uses is modelled.
struct Unk_8012CF40 {
    /* 0x00 */ GolRenderDevice* device;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ u32 textureCount;
    /* 0x0C */ void* textureNames;
    /* 0x10 */ u32 materialSetCount;
    /* 0x14 */ void* materialSetNames;
    /* 0x18 */ u32 animSetCount;
    /* 0x1C */ void* animSetNames;
    /* 0x20 */ u32 modelCount;
    /* 0x24 */ void* modelNames;
    /* 0x28 */ u32 materialTableCount;
    /* 0x2C */ void* materialTableNames;
    /* 0x30 */ u32 unk30;
    /* 0x34 */ void* unk34;
    /* 0x38 */ u32 unk38;
    /* 0x3C */ void* unk3C;
    /* 0x40 */ u8 pad40[8];
    /* 0x48 */ u32 entityCount;
    /* 0x4C */ u8 pad4C[4];
    /* 0x50 */ u32 animEntityCount;
    /* 0x54 */ u8 pad54[4];
    /* 0x58 */ u32 unk58;
    /* 0x5C */ u8 pad5C[0xC];
    /* 0x68 */ u32 billboardCount;
    /* 0x6C */ u8 pad6C[4];
    /* 0x70 */ u32 unk70;
    /* 0x74 */ u8 pad74[4];
    /* 0x78 */ u32 cameraCount;
    /* 0x7C */ u8 pad7C[0x1C];
    /* 0x98 */ GolModelEntity* entities;
    /* 0x9C */ Unk_80001820* animEntities;
    /* 0xA0 */ void* unkA0;           // unk58 items of 0x88 bytes
    /* 0xA4 */ u8 padA4[0x48];
    /* 0xEC */ // vptr

    Unk_8012CF40() asm("func_80147338");
    virtual void vfunc1() asm("func_80143520");
    virtual void vfunc2() asm("func_801452C0");
    virtual void vfunc3() = 0;                          // allocates the resources
    virtual void vfunc4() = 0;                          // loads them from their files
    virtual ~Unk_8012CF40();                            // func_801471F0
    virtual void vfunc6() asm("func_801431F0");
    virtual void vfunc7() = 0;                          // frees the resources
    virtual void vfunc8(GolRenderDevice* dev) = 0;      // draws the 0x88-byte items
    virtual void vfunc9(SceneRenderer* r) = 0;          // draws the entities
    virtual void vfunc10(SceneRenderer* r) = 0;         // draws the animated entities
    virtual void vfunc11(GolRenderDevice* dev) = 0;     // draws the billboards
    virtual void* vfunc12(u32 i) = 0;                   // texture set i
    virtual void* vfunc13(u32 i) = 0;                   // material set i
    virtual void* vfunc14(u32 i) = 0;                   // animation set i
    virtual void* vfunc15(u32 i) = 0;                   // model i
    virtual void* vfunc16(u32 i) = 0;                   // material table i
    virtual void* vfunc17(u32 i) = 0;
    virtual void* vfunc18(u32 i) = 0;
    virtual void* vfunc19(u32 i) = 0;                   // billboard i
    virtual void* vfunc20(u32 i) = 0;
    virtual void* vfunc21(u32 i) = 0;                   // camera i
    virtual void vfunc22() asm("func_801468C0");

    void func_801437B4() asm("func_801437B4");
};
SIZE_ASSERT(Unk_8012CF40, 0xF0);

// The game's scene: the resources each kind of name refers to (.tdf texture sets, .mdf
// material sets, .adf animation sets, .gdf models, .sdf/.bdf/.maf ...), built by vfunc3/vfunc4.
struct Unk_80003AD8 : Unk_8012CF40 {
    /* 0x0F0 */ void* textures;          // Unk_800034F8[textureCount] (0x20 each)
    /* 0x0F4 */ Unk_80002BC8* materialSets;
    /* 0x0F8 */ Unk_80000FA0* animSets;
    /* 0x0FC */ Unk_80002C58* models;
    /* 0x100 */ GolModelMaterialTable* materialTables;
    /* 0x104 */ void* unk104;            // 0x1C each (ctor func_80037F8C)
    /* 0x108 */ void* unk108;            // 0x2C each (ctor func_8011EFD8)
    /* 0x10C */ void* billboards;        // 0x68 each (GolBillboard subclass, vtable D_800031C0)
    /* 0x110 */ void* unk110;            // 0x14 each (ctor func_80147DA0)
    /* 0x114 */ void* cameras;           // N64Camera (0x290 each)

    Unk_80003AD8();
    void vfunc3() asm("func_8003B430");
    void vfunc4() asm("func_8003B8D4");
    ~Unk_80003AD8();
    void vfunc7() asm("func_8003BFC8");
    void vfunc8(GolRenderDevice* dev) asm("func_8003C4DC");
    void vfunc9(SceneRenderer* r) asm("func_8003C45C");
    void vfunc10(SceneRenderer* r) asm("func_8003C3DC");
    void vfunc11(GolRenderDevice* dev) asm("func_8003C360");
    void* vfunc12(u32 i) asm("func_8003C648");
    void* vfunc13(u32 i) asm("func_8003C638");
    void* vfunc14(u32 i) asm("func_8003C620");
    void* vfunc15(u32 i) asm("func_8003C600");
    void* vfunc16(u32 i) asm("func_8003C5E8");
    void* vfunc17(u32 i) asm("func_8003C5D0");
    void* vfunc18(u32 i) asm("func_8003C5B0");
    void* vfunc19(u32 i) asm("func_8003C590");
    void* vfunc20(u32 i) asm("func_8003C578");
    void* vfunc21(u32 i) asm("func_8003C558");
};
SIZE_ASSERT(Unk_80003AD8, 0x118);

#endif
