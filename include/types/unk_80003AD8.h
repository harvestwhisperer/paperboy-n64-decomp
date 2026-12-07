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

class GolRenderDevice;
class Unk_800034F8;
class Unk_80003140;
class Unk_800BCC90;
class Unk_8012D0D0;
class N64Camera;
struct Unk_800031C0;

// A billboard of the scene description (0x38 bytes).
struct Unk_8012CF40_Billboard {
    /* 0x00 */ GolTexture_Track material; // the sprite material's name (when not animated)
    /* 0x08 */ Vec3f pos;
    /* 0x14 */ Vec3f axis;                // GolBillboard::unk3C, when flags & 2
    /* 0x20 */ f32 width;
    /* 0x24 */ f32 height;
    /* 0x28 */ f32 radius;
    /* 0x2C */ u16 flags;                 // 2: axis given; 4: animated
    /* 0x2E */ u8 pad2E[6];
    /* 0x34 */ u16 frameTable;            // animated: material table of the frames
    /* 0x36 */ u16 frame;                 // animated: the first frame
};
SIZE_ASSERT(Unk_8012CF40_Billboard, 0x38);

// seg3 (tu_10B520): a scene description read from a file: per kind a count and a name table
// (counts at 0x08..0x78), and the scene's entities. Only what tu_3C030 uses is modelled.
struct Unk_8012CF40 {
    /* 0x00 */ GolRenderDevice* device;
    /* 0x04 */ s32 useBinaryParser;       // load the resources from binary files
    /* 0x08 */ u32 textureCount;
    /* 0x0C */ GolTexture_Track* textureNames;
    /* 0x10 */ u32 materialSetCount;
    /* 0x14 */ GolTexture_Track* materialSetNames;
    /* 0x18 */ u32 animSetCount;
    /* 0x1C */ GolTexture_Track* animSetNames;
    /* 0x20 */ u32 modelCount;
    /* 0x24 */ GolTexture_Track* modelNames;
    /* 0x28 */ u32 materialTableCount;
    /* 0x2C */ GolTexture_Track* materialTableNames;
    /* 0x30 */ u32 unk30;                  // .sdf resources
    /* 0x34 */ GolTexture_Track* unk34;
    /* 0x38 */ u32 unk38;                  // .bdf resources
    /* 0x3C */ GolTexture_Track* unk3C;
    /* 0x40 */ u8 pad40[8];
    /* 0x48 */ u32 entityCount;
    /* 0x4C */ u8 pad4C[4];
    /* 0x50 */ u32 animEntityCount;
    /* 0x54 */ u8 pad54[4];
    /* 0x58 */ u32 unk58;
    /* 0x5C */ u8 pad5C[0xC];
    /* 0x68 */ u32 billboardCount;
    /* 0x6C */ Unk_8012CF40_Billboard* billboardDescs;
    /* 0x70 */ u32 unk70;                  // .maf resources
    /* 0x74 */ GolTexture_Track* unk74;
    /* 0x78 */ u32 cameraCount;
    /* 0x7C */ u8 pad7C[0x1C];
    /* 0x98 */ GolModelEntity* entities;
    /* 0x9C */ Unk_80001820* animEntities;
    /* 0xA0 */ Unk_800316E4* unkA0;   // unk58 entities
    /* 0xA4 */ u8 padA4[0x48];
    /* 0xEC */ // vptr

    Unk_8012CF40() asm("__12Unk_8012CF40");
    virtual void vfunc1() asm("func_80143520");
    virtual void vfunc2() asm("func_801452C0");
    virtual void vfunc3() = 0;                          // allocates the resources
    virtual void vfunc4() = 0;                          // loads them from their files
    virtual ~Unk_8012CF40();                            // _._12Unk_8012CF40
    virtual void vfunc6(GolRenderDevice* dev, const char* name, s32 binary, f32 scale) asm("func_801431F0");
    virtual void vfunc7() = 0;                          // frees the resources
    virtual void vfunc8(GolRenderDevice* dev) = 0;      // draws the 0x88-byte items
    virtual void vfunc9(GolRenderDevice* r) = 0;          // draws the entities
    virtual void vfunc10(GolRenderDevice* r) = 0;         // draws the animated entities
    virtual void vfunc11(GolRenderDevice* dev) = 0;     // draws the billboards
    virtual Unk_800034F8* vfunc12(u32 i) = 0;  // texture set i
    virtual Unk_80002BC8* vfunc13(u32 i) = 0;  // material set i
    virtual Unk_80000FA0* vfunc14(u32 i) = 0;  // animation set i
    virtual Unk_80002C58* vfunc15(u32 i) = 0;  // model i
    virtual GolModelMaterialTable* vfunc16(u32 i) = 0;  // material table i
    virtual Unk_80003140* vfunc17(u32 i) = 0;
    virtual Unk_800BCC90* vfunc18(u32 i) = 0;
    virtual Unk_800031C0* vfunc19(u32 i) = 0;  // billboard i
    virtual Unk_8012D0D0* vfunc20(u32 i) = 0;
    virtual N64Camera* vfunc21(u32 i) = 0;  // camera i
    virtual void vfunc22() asm("func_801468C0");

    void func_801437B4() asm("func_801437B4");
    void func_80146A10(Unk_800031C0* billboard, Unk_8012CF40_Billboard* desc) asm("func_80146A10");
    void func_801468E8(f32 x) asm("func_801468E8");
};
SIZE_ASSERT(Unk_8012CF40, 0xF0);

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
