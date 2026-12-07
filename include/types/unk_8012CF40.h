#ifndef UNK_8012CF40_H
#define UNK_8012CF40_H

// The inline members are emitted by tu_10B520 (#pragma implementation) only.
#pragma interface

#include "common.h"
#include "types/gol_texture.h"
#include "types/gol_name_table.h"
#include "types/gol_model_entity.h"
#include "types/vector.h"

class GolFileParser;
class GolRenderDevice;
class GolCameraBase;
class Unk_800034F8;
class Unk_80002BC8;
class Unk_80000FA0;
class Unk_80002C58;
class Unk_80003140;
class Unk_800BCC90;
class Unk_8012D0D0;
class Unk_801215CC;
class Unk_801476D4;
class N64Camera;
struct GolModelMaterialTable;
struct GolBoundingVolume;
struct GolBoundedEntity;
struct Unk_80001820;
struct Unk_800031C0;

// A .maf animation track bound to a placed object's material table (token 0x3E): track `track`
// of .maf resource `maf` drives model slot `slot`, starting at frame `frame`.
struct Unk_8012CF40_Binding {
    /* 0x0 */ u32 maf;
    /* 0x4 */ s32 track;
    /* 0x8 */ s32 frame;
    /* 0xC */ s32 slot;
};
SIZE_ASSERT(Unk_8012CF40_Binding, 0x10);

// A placed object of the world description (0x64 bytes): the entities (token 0x2E), animated
// entities (0x2F), Unk_800316E4 items (0x30) and bounded entities (0x41) all use it. The per-slot
// arrays hold one entry per model slot (N_ANIM_SLOTS); each refers to a resource by its index.
struct Unk_8012CF40_Object {
    /* 0x00 */ char name[8];                     // its key in the scene's name table ("" = none)
    /* 0x08 */ s32 model[N_ANIM_SLOTS];          // .gdf model; -1: none
    /* 0x0C */ s32 resource[N_ANIM_SLOTS];       // .sdf skeleton / .bdf tree / bounding volume
    /* 0x10 */ s32 animSet[N_ANIM_SLOTS];        // .adf animation set (animated entities)
    /* 0x14 */ s32 materialTable[N_ANIM_SLOTS];  // replacement material table; -1: the model's
    /* 0x18 */ f32 lodDist[N_ANIM_SLOTS];        // the slot's distance (< 0 in the file: unlimited)
    /* 0x1C */ s32 anim;                         // first animation by index (-1: by `animName`)
    /* 0x20 */ char animName[8];                 // first animation by name
    /* 0x28 */ Vec3f pos;
    /* 0x34 */ Vec3f dir;
    /* 0x40 */ Vec3f up;
    /* 0x4C */ f32 scale;
    /* 0x50 */ Unk_8012CF40_Binding* bindings;
    /* 0x54 */ u32 bindingCount;
    /* 0x58 */ f32 unk58;                        // flags & 8 (GolModelEntity::func_80023ED4)
    /* 0x5C */ f32 unk5C;                        // flags & 8 (GolModelEntity::func_80023EA8)
    /* 0x60 */ u32 flags;                        // 2, 4: copied to the entity's flags; 8: unk58/unk5C given
};
SIZE_ASSERT(Unk_8012CF40_Object, 0x64);

// A billboard of the world description (0x38 bytes, token 0x37).
struct Unk_8012CF40_Billboard {
    /* 0x00 */ GolTexture_Track material; // the sprite material's name (when not animated)
    /* 0x08 */ Vec3f pos;
    /* 0x14 */ Vec3f axis;                // GolBillboard::unk3C, when flags & 2
    /* 0x20 */ f32 width;
    /* 0x24 */ f32 height;
    /* 0x28 */ f32 radius;
    /* 0x2C */ u16 flags;                 // 2: axis given; 4: animated
    /* 0x2E */ u16 maf;                   // hasTrack: the .maf resource that animates it
    /* 0x30 */ u16 track;                 // hasTrack: the track in it
    /* 0x32 */ u16 hasTrack;
    /* 0x34 */ u16 frameTable;            // animated: material table of the frames
    /* 0x36 */ u16 frame;                 // animated: the first frame
};
SIZE_ASSERT(Unk_8012CF40_Billboard, 0x38);

// A camera of the world description (0x4C bytes, token 0x43).
struct Unk_8012CF40_Camera {
    /* 0x00 */ char name[8];
    /* 0x08 */ s32 target;                // animated entity it follows; -1: none
    /* 0x0C */ s32 targetNode;
    /* 0x10 */ s32 anim;                  // the target's animation by index (-1: by `animName`)
    /* 0x14 */ char animName[8];
    /* 0x1C */ Vec3f pos;
    /* 0x28 */ Vec3f dir;                 // a look-at point in the file (token 0x44) becomes a direction
    /* 0x34 */ Vec3f up;                  // negated from the file
    /* 0x40 */ f32 nearClip;
    /* 0x44 */ f32 farClip;
    /* 0x48 */ f32 fov;
};
SIZE_ASSERT(Unk_8012CF40_Camera, 0x4C);

// A light of the world description (0x10 bytes): ambient lights (token 0x48) use the colour,
// directional ones (0x49) the direction too.
struct Unk_8012CF40_Light {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
    /* 0x4 */ Vec3f dir;
};
SIZE_ASSERT(Unk_8012CF40_Light, 0x10);

// seg3 (tu_10B520): a world read from a .wdb description: per kind of resource a count and a
// table of names (0x08..0x44, 0x70), the placed objects, billboards, cameras and lights
// (0x48..0x8C), and the objects built from them (0x94..0xAC), with name tables for lookups.
// vfunc6 loads the file; a subclass (Unk_80003AD8) owns the resources (vfunc3/vfunc4).
class Unk_8012CF40 {
  public:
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
    /* 0x40 */ u32 boundsCount;            // bounding volumes (loaded here)
    /* 0x44 */ GolTexture_Track* boundsNames;
    /* 0x48 */ u32 entityCount;
    /* 0x4C */ Unk_8012CF40_Object* entityDescs;
    /* 0x50 */ u32 animEntityCount;
    /* 0x54 */ Unk_8012CF40_Object* animEntityDescs;
    /* 0x58 */ u32 unk58;
    /* 0x5C */ Unk_8012CF40_Object* unk5C;
    /* 0x60 */ u32 boundedCount;
    /* 0x64 */ Unk_8012CF40_Object* boundedDescs;
    /* 0x68 */ u32 billboardCount;
    /* 0x6C */ Unk_8012CF40_Billboard* billboardDescs;
    /* 0x70 */ u32 unk70;                  // .maf resources
    /* 0x74 */ GolTexture_Track* unk74;
    /* 0x78 */ u32 cameraCount;
    /* 0x7C */ Unk_8012CF40_Camera* cameraDescs;
    /* 0x80 */ u32 ambientCount;
    /* 0x84 */ Unk_8012CF40_Light* ambientDescs;
    /* 0x88 */ u32 lightCount;
    /* 0x8C */ Unk_8012CF40_Light* lightDescs;
    /* 0x90 */ f32 unk90;                  // vfunc6's last argument
    /* 0x94 */ GolBoundingVolume* bounds;
    /* 0x98 */ GolModelEntity* entities;
    /* 0x9C */ Unk_80001820* animEntities;
    /* 0xA0 */ Unk_800316E4* unkA0;        // unk58 entities
    /* 0xA4 */ GolBoundedEntity* boundedEntities;
    /* 0xA8 */ Unk_801215CC* ambients;
    /* 0xAC */ Unk_801476D4* lights;
    /* 0xB0 */ GolNameTable entityNames;
    /* 0xBC */ GolNameTable animEntityNames;
    /* 0xC8 */ GolNameTable unkA0Names;
    /* 0xD4 */ GolNameTable boundedNames;
    /* 0xE0 */ GolNameTable cameraNames;
    /* 0xEC */ // vptr

    Unk_8012CF40() asm("__12Unk_8012CF40");
    virtual void vfunc1() asm("func_80143520");                         // frees the description
    virtual void vfunc2() asm("func_801452C0");                         // allocates the objects
    virtual void vfunc3() = 0;                                          // allocates the resources
    virtual void vfunc4() = 0;                                          // loads them from their files
    virtual ~Unk_8012CF40();                                            // _._12Unk_8012CF40
    virtual void vfunc6(GolRenderDevice* dev, const char* name, s32 useBinaryParser, f32 arg)
        asm("func_801431F0");                                           // loads `name`.wdb
    virtual void vfunc7() asm("func_801437B4");                         // frees everything
    virtual void vfunc8(GolRenderDevice* dev) = 0;      // draws the 0x88-byte items
    virtual void vfunc9(GolRenderDevice* r) = 0;        // draws the entities
    virtual void vfunc10(GolRenderDevice* r) = 0;       // draws the animated entities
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
    virtual void vfunc22(s32 heap) asm("func_801468C0");                // sets tu_29290's heap id

    void func_801439C4(GolFileParser* file) asm("func_801439C4");
    void func_80143E14(GolFileParser* file) asm("func_80143E14");
    void func_8014434C(GolFileParser* file) asm("func_8014434C");
    void func_8014470C(GolFileParser* file) asm("func_8014470C");
    void func_801449A4(GolFileParser* file) asm("func_801449A4");
    void func_80144BEC(GolFileParser* file) asm("func_80144BEC");
    void func_80144FA0(GolFileParser* file) asm("func_80144FA0");
    void func_80145110(GolFileParser* file) asm("func_80145110");
    void func_801455C8() asm("func_801455C8");
    void func_80146388(u32 i, GolCameraBase* camera) asm("func_80146388");
    void func_80146554(s32 dt) asm("func_80146554");
    void func_8014669C() asm("func_8014669C");
    void func_801468E8(f32 aspect) asm("func_801468E8");
    void func_80146960() asm("func_80146960");
    void func_80146A10(Unk_800031C0* billboard, Unk_8012CF40_Billboard* desc) asm("func_80146A10");
    void func_80146AC4(GolModelEntity* entity, Unk_8012CF40_Object* desc) asm("func_80146AC4");
    void func_80146B94(GolFileParser* file, Unk_8012CF40_Binding** bindings, u32* count)
        asm("func_80146B94");
    void func_80146C50(GolFileParser* file) asm("func_80146C50");
    void func_80146CF0(GolFileParser* file) asm("func_80146CF0");
    void func_80146D90(GolFileParser* file) asm("func_80146D90");
    void func_80146E30(GolFileParser* file) asm("func_80146E30");
    void func_80146ED0(GolFileParser* file) asm("func_80146ED0");
    void func_80146F70(GolFileParser* file) asm("func_80146F70");
    void func_80147010(GolFileParser* file) asm("func_80147010");
    void func_801470B0(GolFileParser* file) asm("func_801470B0");
    void func_80147150(GolFileParser* file) asm("func_80147150");
    void func_8014727C() asm("func_8014727C");

    void func_801473B4(u32 i, Unk_8012CF40_Object* out) asm("func_801473B4");
    void func_8014740C(u32 i, char* out) asm("func_8014740C");
    Unk_801476D4* func_80147438(u32 i) asm("func_80147438");
    Unk_801215CC* func_80147448(u32 i) asm("func_80147448");
    GolCameraBase* func_80147458(const char* name) asm("func_80147458");
    GolBoundedEntity* func_8014748C(const char* name) asm("func_8014748C");
    Unk_800316E4* func_801474C0(const char* name) asm("func_801474C0");
    Unk_80001820* func_801474F4(const char* name) asm("func_801474F4");
    GolModelEntity* func_80147528(const char* name) asm("func_80147528");
    GolBoundedEntity* func_8014755C(u32 i) asm("func_8014755C");
    Unk_800316E4* func_80147574(u32 i) asm("func_80147574");
    Unk_80001820* func_8014758C(u32 i) asm("func_8014758C");
    GolModelEntity* func_801475AC(u32 i) asm("func_801475AC");
    GolBoundingVolume* func_801475C4(u32 i) asm("func_801475C4");
    u32 func_801475E4() asm("func_801475E4");
    u32 func_801475F0() asm("func_801475F0");
    u32 func_801475FC() asm("func_801475FC");
    u32 func_80147608() asm("func_80147608");
    u32 func_80147614() asm("func_80147614");
    u32 func_80147620() asm("func_80147620");
    u32 func_8014762C() asm("func_8014762C");
    u32 func_80147638() asm("func_80147638");
    u32 func_80147644() asm("func_80147644");
    u32 func_80147650() asm("func_80147650");
    u32 func_8014765C() asm("func_8014765C");
    u32 func_80147668() asm("func_80147668");
    u32 func_80147674() asm("func_80147674");
    u32 func_80147680() asm("func_80147680");
    u32 func_8014768C() asm("func_8014768C");
    u32 func_80147698() asm("func_80147698");
    s32 func_801476A4() asm("func_801476A4");
};
SIZE_ASSERT(Unk_8012CF40, 0xF0);

#endif
