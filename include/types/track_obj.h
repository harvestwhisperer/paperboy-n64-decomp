#ifndef TRACK_OBJ_H
#define TRACK_OBJ_H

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
struct BbbRecord;
class ParticleSystem;
struct Trail;

// The resource names of the two parts of one variant of an object.
struct ObjectDesc_Names {
    /* 0x0 */ char name[2][8];

    ObjectDesc_Names();
    s32 isEmpty();
};
SIZE_ASSERT(ObjectDesc_Names, 0x10);

// ObjectDesc::flags bits: the OCB keywords that set or clear them.
#define OBJDESC_FOLLOWS_GROUND 0x1
#define OBJDESC_NOT_UPRIGHT 0x2
#define OBJDESC_HAS_BBB 0x400
#define OBJDESC_800 0x800
#define OBJDESC_HOUSE 0x1000
#define OBJDESC_NO_GROUND_TILT 0x2000
#define OBJDESC_NO_TEXTURES 0x4000     // loads no textures and materials of its own (AllResources clears it)
#define OBJDESC_FULL_SIZE 0x8000       // no 0.8 scale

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
    /* 0x20 */ s32 ownModel;
    /* 0x24 */ u8 unk24;
    /* 0x28 */ s32 marked;   // set by mark
    /* 0x2C */ ObjectDesc_Names names[3];
    /* 0x5C */ s32 kind;    // OBJKIND_*
    /* 0x60 */ s32 unk60;
    /* 0x64 */ s32 objectClass; // OBJCLASS_*
    /* 0x68 */ s32 unk68;
    /* 0x6C */ s32 unk6C;
    /* 0x70 */ s32 mass;
    /* 0x74 */ s32 bumpSpeed;
    /* 0x78 */ s32 slamSpeed;
    /* 0x7C */ u8 unk7C;
    /* 0x7D */ u8 unk7D;
    /* 0x80 */ s32 movable;
    /* 0x84 */ s32 passThrough;
    /* 0x88 */ s32 alwaysActive;
    /* 0x8C */ s32 facePath;
    /* 0x90 */ s32 isTrack;
    /* 0x94 */ u8 spawnCount;
    /* 0x95 */ u8 count;     // objects in the list
    /* 0x96 */ u8 made;      // objects ever added
    /* 0x97 */ u8 partCount; // descriptions this one uses (`parts`)
    /* 0x98 */ u16 flags; // OBJDESC_*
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
    void release();
    void init();
};
SIZE_ASSERT(ObjectDesc, 0xBC);

// Kinds of the object a track object puts in the world (TrackObj::flags & TRACKOBJ_KIND).
#define TRACKOBJ_KIND 0x1FF0000
#define TRACKOBJ_ANIMATED 0x10000     // animEntity, an animated model
#define TRACKOBJ_MODEL 0x20000        // entity, a model
#define TRACKOBJ_BSP 0x40000          // bspEntity, a model sorted by a BSP tree
#define TRACKOBJ_BILLBOARD 0x80000    // billboard
#define TRACKOBJ_SKELETON 0x100000    // skeleton without an animated model
#define TRACKOBJ_BOUNDED 0x400000     // bounded, a bounding-volume entity
#define TRACKOBJ_PARTICLES 0x800000   // particles
#define TRACKOBJ_TRAIL 0x1000000      // trail
#define TRACKOBJ_ANIM_CHANGED 0x10000000
#define TRACKOBJ_RADIUS_STALE 0x20000000

// TrackObj::flags bits: the resources TrackObj::load is asked for.
#define TRACKRES_MODEL 0x1
#define TRACKRES_MATERIALS 0x2
#define TRACKRES_TEXTURES 0x4
#define TRACKRES_ENTITY 0x8
#define TRACKRES_SKELETON 0x10
#define TRACKRES_ANIMS 0x20
#define TRACKRES_BSP_TREE 0x40
#define TRACKRES_MATERIAL_TABLE 0x80
#define TRACKRES_BILLBOARD 0x100
#define TRACKRES_BOUNDING_VOLUME 0x200
#define TRACKRES_BOUNDED 0x400
#define TRACKRES_PARTICLES 0x800
#define TRACKRES_TRAIL 0x1000
#define TRACKRES_VARIANT0_ANIMS 0x2000 // the animations are variant 0's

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
    /* 0x24 */ GolBspModelEntity* bspEntity;
    /* 0x28 */ GolBoundingVolume* boundingVolume; // BVB
    /* 0x2C */ GolBoundedEntity* bounded;
    /* 0x30 */ BspTree* bspTree;            // BDB
    /* 0x34 */ GolBillboard* billboard;
    /* 0x38 */ GolWorldEntity* world;          // the entity of the kind in flags
    /* 0x3C */ union {
        ParticleSystem* particles;
        Trail* trail;
    };
    /* 0x40 */ BbbRecord* bbb;                 // the BBB file's boxes, one per skeleton node (Bbb_Read)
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
    void setTrail(Trail* t);
    void setParticles(ParticleSystem* p);
    void setBillboard(GolBillboard* b);
    void setBspTree(BspTree* p);
    void setBspEntity(GolBspModelEntity* e);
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
