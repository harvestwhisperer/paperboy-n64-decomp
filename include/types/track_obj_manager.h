#ifndef TRACK_OBJ_MANAGER_H
#define TRACK_OBJ_MANAGER_H

// The vtable stays asm (INCLUDE_RODATA in track_obj_manager, before the last functions' literals): this
// keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/long_name_table.h"
#include "types/surface/color.h"
#include "types/effect_type4_record.h"

class GolRenderDevice;
class GolModelBase;
class GolModelEntity;
class GolModelMaterialTable;
class GolBoundingVolume;
class GolBoundedEntity;
class GolAnimatedEntity;
class GolAnimationTable;
class GolBspModelEntity;
class N64Platform;
class GolMaterialDatabase;
class N64TextureSet;
class N64MaterialSet;
class N64Model;
class BspTree;
class GolBillboard;
class TrackObj;
struct Trail;
class ParticleSystem;
struct ObjectDesc;
class GolSkeletonBase;

#define TRACKOBJ_MAX_RESOURCES 1500

// The Master.EDB record TrackObjManager::makeBillboard reads (one of the EffectRecord kinds; which
// one is open): the billboard's size and a vector it copies but does not use.
struct Unk_800CA08C : EffectRecord {
    /* 0x20 */ s32 unk20;
    /* 0x24 */ f32 width;
    /* 0x28 */ f32 height;
    /* 0x2C */ u8 pad2C[0xC];
    /* 0x38 */ EffectRecordVec3 unk38;
};
SIZE_ASSERT(Unk_800CA08C, 0x44);

// The track-object manager (gTrackObjManager): loads the resources of track objects by name, each
// once, counting its users (`refs`, `items`, indexed by the name table's value - 1), and
// makes the entities of the track object being loaded (`cur`). The `.xDB` files are binary,
// the `.xDF` ones text (`binary`). The house sets ("ssnons", "sssubs", "ssdelv": non-subscribers,
// subscribers, delivered; "generic") stay loaded for the whole track.
class TrackObjManager : public LongNameTable {
  public:
    /* 0x000C */ N64Platform* factory;
    /* 0x0010 */ GolRenderDevice* device;
    /* 0x0014 */ s32 unk14;
    /* 0x0018 */ s32 binary;
    /* 0x001C */ TrackObj* cur;
    /* 0x0020 */ s32 count;
    /* 0x0024 */ u16 refs[TRACKOBJ_MAX_RESOURCES];
    /* 0x0BDC */ void* items[TRACKOBJ_MAX_RESOURCES];
    /* 0x234C */ N64MaterialSet* houseMaterials[3]; // MDB, material sets
    /* 0x2358 */ N64TextureSet* houseTextures[3];  // TDB, texture tables
    /* 0x2364 */ GolModelMaterialTable* houseTables[3];
    /* 0x2370 */ N64MaterialSet* genericMaterials;
    /* 0x2374 */ N64TextureSet* genericTextures;

    TrackObjManager();
    virtual ~TrackObjManager();                    // _._15TrackObjManager

    inline s32 index(const char* path);

    void loadHouseSets();
    void enterTrackDir();
    void releaseHouseSets();
    N64TextureSet* acquireTextures(const char* name);
    void releaseTextures(const char* name, N64TextureSet* textures);
    N64MaterialSet* acquireMaterials(const char* name);
    GolSkeletonBase* acquireSkeleton(const char* name, void** bbb);
    void releaseSkeleton(const char* name, GolSkeletonBase* skeleton, void** bbb);
    GolAnimationTable* acquireAnims(const char* name, s32 fullSize);
    void releaseAnims(const char* name, GolAnimationTable* anims);
    BspTree* acquireBdb(const char* name);
    N64Model* acquireModel(const char* name, s32 shared);
    void releaseModel(const char* name, s32 shared, N64Model* model);
    void drawWorld();
    GolBoundingVolume* acquireBoundingVolume(const char* name);
    GolBillboard* makeBillboard(const char* name);
    void deleteTrail(void* p);
    Trail* makeTrail();
    void deleteParticles(void* p);
    ParticleSystem* makeParticles();
    void deleteBillboard(GolBillboard* b);
    void deleteBounded(GolBoundedEntity* e);
    GolBoundedEntity* makeBounded();
    void releaseBoundingVolume(const char* name, GolBoundingVolume* v);
    void func_800CA3D8() asm("func_800CA3D8");
    void func_800CA3E0() asm("func_800CA3E0");
    void func_800CA40C() asm("func_800CA40C");
    void deleteEntity(GolModelEntity* e);
    GolModelEntity* makeEntity(s32 fullSize);
    void deleteCulledEntity(GolBspModelEntity* e);
    GolBspModelEntity* makeCulledEntity();
    void deleteAnimEntity(GolAnimatedEntity* e);
    GolAnimatedEntity* makeAnimEntity();
    void deleteMaterialTable(GolModelMaterialTable* t);
    GolModelMaterialTable* makeMaterialTable();
    void releaseBdb(const char* name, BspTree* p);
    void releaseMaterials(const char* name, N64MaterialSet* materials);
    s32 findResource(const char* name);
    void deleteTrackObj(TrackObj* obj, ObjectDesc* desc, u8 variant, u8 part);
    TrackObj* makeTrackObj(ObjectDesc* desc, u8 variant, u8 part, s32 parts, s32 binary);
    void setClearColor(ColorRGBA color);
    GolModelMaterialTable* getHouseTable(s32 i);
    GolRenderDevice* getDevice();
    s32 func_800CAB70() asm("func_800CAB70");
    static TrackObjManager* getInstance();
};
SIZE_ASSERT(TrackObjManager, 0x2378);

#endif
