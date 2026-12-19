#ifndef TRACK_OBJ_H
#define TRACK_OBJ_H

// track_obj holds the out-of-line copies of the inline members (#pragma implementation).
#pragma interface

#include "common.h"
#include "types/vector.h"

struct OdbRecord;
class GolModelBase;
class GolModelEntity;
class GolModelMaterialTable;
class GolBoundingVolume;
class GolBoundedEntity;
class GolWorldEntity;
class GolAnimatedEntity;
class N64Model;
class GolMaterialDatabase;
class N64MaterialSet;
class N64TextureSet;
class BspTree;
class GolBillboard;
class GolAnimationTable;
class GolBspModelEntity;
class GolSkeletonBase;
class GameObject;

// The resource names of the two parts of one variant of an object.
struct ObjectDesc_Names {
    /* 0x0 */ char name[2][8];

    ObjectDesc_Names();
    s32 isEmpty();
};
SIZE_ASSERT(ObjectDesc_Names, 0x10);

// The description of a world object a track object is loaded from (an entry of the object
// database ObjectDescDb, object_desc_db; the class's members are in object_desc): `names[variant].name[part]`
// are the resource names, `flags` its options. The round objects made from it are kept in a
// list (`head`..`tail`, linked through GameObject::next), handed out in turn from `cur`.
struct ObjectDesc {
    /* 0x00 */ char name[8];
    /* 0x08 */ char script[8];
    /* 0x10 */ char soundBank[8];
    /* 0x18 */ s32* unk18;
    /* 0x1C */ u8 unk1C;     // count of unk18
    /* 0x20 */ s32 unk20;
    /* 0x24 */ u8 unk24;
    /* 0x28 */ s32 marked;   // set by mark
    /* 0x2C */ ObjectDesc_Names names[3];
    /* 0x5C */ s32 kind;
    /* 0x60 */ s32 unk60;
    /* 0x64 */ s32 objectClass;
    /* 0x68 */ s32 unk68;
    /* 0x6C */ s32 unk6C;
    /* 0x70 */ s32 unk70;
    /* 0x74 */ s32 unk74;
    /* 0x78 */ s32 unk78;
    /* 0x7C */ u8 unk7C;
    /* 0x7D */ u8 unk7D;
    /* 0x80 */ s32 unk80;
    /* 0x84 */ s32 passThrough;
    /* 0x88 */ s32 unk88;
    /* 0x8C */ s32 unk8C;
    /* 0x90 */ s32 unk90;
    /* 0x94 */ u8 spawnCount;
    /* 0x95 */ u8 count;     // objects in the list
    /* 0x96 */ u8 made;      // objects ever added
    /* 0x97 */ u8 partCount; // descriptions this one uses (`parts`)
    /* 0x98 */ u16 flags; // 0x400: has a BBB file; 0x4000: ...; 0x8000: full size (no 0.8 scale)
    /* 0x9A */ u16 brightness;
    /* 0x9C */ u16 points;   // shown with FXfont when the object is hit
    /* 0x9E */ char spawnName[10];
    /* 0xA8 */ GameObject* head;
    /* 0xAC */ GameObject* tail;
    /* 0xB0 */ GameObject* cur;
    /* 0xB4 */ u32 index;    // in the database
    /* 0xB8 */ OdbRecord* parts;

    ObjectDesc();
    ~ObjectDesc();
    void mark();
    GameObject* nextObject();
    void removeObject(GameObject* obj);
    void addObject(GameObject* obj);
    void func_800F491C(u8 count) asm("func_800F491C");
    void allocParts(s32 count);
    void setSpawnName(const char* s);
    void setSoundBank(const char* s);
    void setScript(const char* s);
    void setName(const char* name);
    void func_800F4A8C() asm("func_800F4A8C");
    void func_800F4AC4() asm("func_800F4AC4");
};
SIZE_ASSERT(ObjectDesc, 0xBC);

// Kinds of the object a track object puts in the world (TrackObj::flags & TRACKOBJ_KIND).
#define TRACKOBJ_KIND 0x1FF0000
#define TRACKOBJ_ANIMATED 0x10000     // animEntity, an animated model
#define TRACKOBJ_MODEL 0x20000        // entity, a model
#define TRACKOBJ_UNK24 0x40000        // unk24
#define TRACKOBJ_SKELETON 0x100000    // skeleton without an animated model
#define TRACKOBJ_BOUNDED 0x400000     // bounded, a bounding-volume entity
#define TRACKOBJ_ANIM_CHANGED 0x10000000
#define TRACKOBJ_RADIUS_STALE 0x20000000

// A track object: the resources one world object loads through the track-object manager
// (gTrackObjManager, track_obj_manager) and the entity it puts in the world. The low bits of `flags` say
// which resources TrackObj::load asked for.
class TrackObj {
  public:
    /* 0x00 */ s32 flags;
    /* 0x04 */ N64TextureSet* textures;         // TDB, a texture table
    /* 0x08 */ N64MaterialSet* materials;        // MDB, a material set
    /* 0x0C */ N64Model* model;            // GDB, a model
    /* 0x10 */ GolModelMaterialTable* materialTable;
    /* 0x14 */ GolModelEntity* entity;
    /* 0x18 */ GolAnimatedEntity* animEntity;
    /* 0x1C */ GolSkeletonBase* skeleton;    // SDB
    /* 0x20 */ GolAnimationTable* anims;            // ADB
    /* 0x24 */ GolBspModelEntity* unk24;
    /* 0x28 */ GolBoundingVolume* boundingVolume; // BVB
    /* 0x2C */ GolBoundedEntity* bounded;
    /* 0x30 */ BspTree* unk30;            // BDB
    /* 0x34 */ GolBillboard* billboard;
    /* 0x38 */ GolWorldEntity* world;          // the entity of the kind in flags
    /* 0x3C */ void* unk3C;
    /* 0x40 */ void* bbb;                      // the BBB file's data (Bbb_Read)
    /* 0x44 */ f32 radius;

    TrackObj();
    ~TrackObj();

    s32 load(ObjectDesc* desc, s32 variant, s32 part, s32 parts);
    void unload(ObjectDesc* desc, s32 variant, s32 part);
    void update(s32 steps);
    f32 getRadius();
    void getExtents(Vec3f* out);
    void getPos(Vec3f* out);
    void getSkeletonPos(Vec3f* out);
    void getRotation(Mat3f* out);
    void setAnimFrom(s32 anim, s32 startFrame);
    void setAnim(s32 anim);
    void playAnim(s32 anim, s32 loop);

    s32 getKind();
    void setBounded(GolBoundedEntity* e);
    void setBoundingVolume(GolBoundingVolume* v);
    void setTrail(void* p);
    void setParticles(void* p);
    void setBillboard(GolBillboard* b);
    void setBdb(BspTree* p);
    void setCulledEntity(GolBspModelEntity* e);
    void setAnims(GolAnimationTable* a);
    void setSkeleton(GolSkeletonBase* s);
    void setAnimEntity(GolAnimatedEntity* e);
    void setEntity(GolModelEntity* e);
    void setMaterialTable(GolModelMaterialTable* t);
    void setModel(N64Model* m);
    void setMaterials(N64MaterialSet* m);
    void setTextures(N64TextureSet* p);
};
SIZE_ASSERT(TrackObj, 0x48);

#endif
