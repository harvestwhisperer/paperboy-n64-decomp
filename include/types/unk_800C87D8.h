#ifndef UNK_800C87D8_H
#define UNK_800C87D8_H

// tu_8FDA0 holds the out-of-line copies of the inline members (#pragma implementation).
#pragma interface

#include "common.h"
#include "types/vector.h"

class GolModelBase;
class GolModelEntity;
class GolModelMaterialTable;
class GolBoundingVolume;
class GolBoundedEntity;
class GolWorldEntity;
class Unk_80001820;
class Unk_80002C58;
class Unk_800BD150;
class Unk_80002BC8;
class Unk_800034F8;
class Unk_800BCC90;
class GolBillboard;
class Unk_80000FA0;
class Unk_800316E4;
class Unk_800BD420;
class Unk_800B8BC8;

// The description of a world object a track object is loaded from (an entry of the object
// database Unk_800F537C, tu_BCFA0; the class's members are in tu_BCAA0): `names[variant][part]`
// are the resource names, `flags` its options. The round objects made from it are kept in a
// list (`head`..`tail`, linked through Unk_800B8BC8::next), handed out in turn from `cur`.
struct Unk_800C79C0 {
    /* 0x00 */ char name[8];
    /* 0x08 */ char unk8[8];
    /* 0x10 */ char unk10[8];
    /* 0x18 */ s32* unk18;
    /* 0x1C */ u8 unk1C;     // count of unk18
    /* 0x20 */ s32 unk20;
    /* 0x24 */ u8 unk24;
    /* 0x28 */ s32 marked;   // set by func_800F47CC
    /* 0x2C */ char names[3][2][8];
    /* 0x5C */ s32 kind;
    /* 0x60 */ s32 unk60;
    /* 0x64 */ s32 unk64;
    /* 0x68 */ s32 unk68;
    /* 0x6C */ s32 unk6C;
    /* 0x70 */ s32 unk70;
    /* 0x74 */ s32 unk74;
    /* 0x78 */ s32 unk78;
    /* 0x7C */ u8 unk7C;
    /* 0x7D */ u8 unk7D;
    /* 0x80 */ s32 unk80;
    /* 0x84 */ s32 unk84;
    /* 0x88 */ s32 unk88;
    /* 0x8C */ s32 unk8C;
    /* 0x90 */ s32 unk90;
    /* 0x94 */ u8 unk94;
    /* 0x95 */ u8 count;     // objects in the list
    /* 0x96 */ u8 made;      // objects ever added
    /* 0x97 */ u8 partCount; // descriptions this one uses (`parts`)
    /* 0x98 */ u16 flags; // 0x400: has a BBB file; 0x4000: ...; 0x8000: full size (no 0.8 scale)
    /* 0x9A */ u16 unk9A;
    /* 0x9C */ u16 points;   // shown with FXfont when the object is hit
    /* 0x9E */ char unk9E[10];
    /* 0xA8 */ Unk_800B8BC8* head;
    /* 0xAC */ Unk_800B8BC8* tail;
    /* 0xB0 */ Unk_800B8BC8* cur;
    /* 0xB4 */ u32 index;    // in the database
    /* 0xB8 */ char (*parts)[0x30];

    Unk_800C79C0() asm("func_800F4AF0");
    ~Unk_800C79C0();
    void func_800F47CC() asm("func_800F47CC");
    Unk_800B8BC8* func_800F4854() asm("func_800F4854");
    void func_800F4880(Unk_800B8BC8* obj) asm("func_800F4880");
    void func_800F48CC(Unk_800B8BC8* obj) asm("func_800F48CC");
    void func_800F491C(u8 count) asm("func_800F491C");
    void func_800F4954(s32 count) asm("func_800F4954");
    void func_800F49BC(const char* s) asm("func_800F49BC");
    void func_800F49D8(const char* s) asm("func_800F49D8");
    void func_800F49F4(const char* s) asm("func_800F49F4");
    void func_800F4A10(const char* name) asm("func_800F4A10");
    void func_800F4A8C() asm("func_800F4A8C");
    void func_800F4AC4() asm("func_800F4AC4");
};
SIZE_ASSERT(Unk_800C79C0, 0xBC);

// Kinds of the object a track object puts in the world (Unk_800C87D8::flags & TRACKOBJ_KIND).
#define TRACKOBJ_KIND 0x1FF0000
#define TRACKOBJ_ANIMATED 0x10000     // animEntity, an animated model
#define TRACKOBJ_MODEL 0x20000        // entity, a model
#define TRACKOBJ_UNK24 0x40000        // unk24
#define TRACKOBJ_SKELETON 0x100000    // skeleton without an animated model
#define TRACKOBJ_BOUNDED 0x400000     // bounded, a bounding-volume entity
#define TRACKOBJ_ANIM_CHANGED 0x10000000
#define TRACKOBJ_RADIUS_STALE 0x20000000

// A track object: the resources one world object loads through the track-object manager
// (D_801272D0, tu_90C10) and the entity it puts in the world. The low bits of `flags` say
// which resources Unk_800C87D8::load asked for.
class Unk_800C87D8 {
  public:
    /* 0x00 */ s32 flags;
    /* 0x04 */ Unk_800034F8* textures;         // TDB, a texture table
    /* 0x08 */ Unk_80002BC8* materials;        // MDB, a material set
    /* 0x0C */ Unk_80002C58* model;            // GDB, a model
    /* 0x10 */ GolModelMaterialTable* materialTable;
    /* 0x14 */ GolModelEntity* entity;
    /* 0x18 */ Unk_80001820* animEntity;
    /* 0x1C */ Unk_800BD420* skeleton;    // SDB
    /* 0x20 */ Unk_80000FA0* anims;            // ADB
    /* 0x24 */ Unk_800316E4* unk24;
    /* 0x28 */ GolBoundingVolume* boundingVolume; // BVB
    /* 0x2C */ GolBoundedEntity* bounded;
    /* 0x30 */ Unk_800BCC90* unk30;            // BDB
    /* 0x34 */ GolBillboard* billboard;
    /* 0x38 */ GolWorldEntity* world;          // the entity of the kind in flags
    /* 0x3C */ void* unk3C;
    /* 0x40 */ void* bbb;                      // the BBB file's data (func_800C2730)
    /* 0x44 */ f32 radius;

    Unk_800C87D8();
    ~Unk_800C87D8();

    s32 load(Unk_800C79C0* desc, s32 variant, s32 part, s32 parts) asm("func_800C79C0");
    void unload(Unk_800C79C0* desc, s32 variant, s32 part) asm("func_800C7DD0");
    void update(s32 steps) asm("func_800C8040");
    f32 getRadius() asm("func_800C8144");
    void getExtents(Vec3f* out) asm("func_800C8270");
    void getPos(Vec3f* out) asm("func_800C8390");
    void getSkeletonPos(Vec3f* out) asm("func_800C8420");
    void getRotation(Mat3f* out) asm("func_800C84C8");
    void func_800C858C(s32 anim, s32 startFrame) asm("func_800C858C");
    void func_800C85AC(s32 anim) asm("func_800C85AC");
    void func_800C85CC(s32 anim, s32 loop) asm("func_800C85CC");

    s32 func_800C867C();
    void func_800C868C(GolBoundedEntity* e);
    void func_800C86A8(GolBoundingVolume* v);
    void func_800C86B0(void* p);
    void func_800C86C8(void* p);
    void func_800C86E0(GolBillboard* b);
    void func_800C86F8(Unk_800BCC90* p);
    void func_800C8700(Unk_800316E4* e);
    void func_800C871C(Unk_80000FA0* a);
    void func_800C8724(Unk_800BD420* s);
    void func_800C8748(Unk_80001820* e);
    void func_800C8778(GolModelEntity* e);
    void func_800C8794(GolModelMaterialTable* t);
    void func_800C879C(Unk_80002C58* m);
    void func_800C87A4(Unk_80002BC8* m);
    void func_800C87AC(Unk_800034F8* p);
};
SIZE_ASSERT(Unk_800C87D8, 0x48);

#endif
