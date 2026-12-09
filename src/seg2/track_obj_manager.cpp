#include "common.h"
#include "types/track_obj_manager.h"
#include "types/track_obj.h"
#include "types/trail.h"
#include "types/particle_system.h"
#include "types/gol_model_entity.h"
#include "types/n64_texture_set.h"
#include "types/n64_material_set.h"
#include "types/n64_model.h"
#include "types/bsp_tree.h"
#include "types/gol_animated_entity.h"
#include "types/gol_animation_table.h"
#include "types/scene/n64_skeleton.h"
#include "types/scene/gol_billboard.h"
#include "types/gol_bounded_entity.h"
#include "types/gol_bounding_volume.h"
#include "types/gol_model_material_table.h"
#include "types/gol_stream.h"
#include "types/render/gol_render_device.h"
#include "types/game.h"
#include "types/app.h"
#include "src/main/pak_note_name.h"
#include "src/main/name_utils.h"
#include "src/main/gol_stream.h"
#include "src/seg2/track_obj_manager.h"
#include "src/seg2/directory_stack.h"
#include "src/seg2/level_table.h"
#include "src/seg2/bbb_reader.h"
#include "src/seg2/object_desc.h"
#include "src/seg2/effect_database.h"
#include "src/seg2/session_runner.h"
#include "src/seg2/ui_manager.h"
#include "src/seg2/camera_rig.h"
#include "src/seg2/collision_manager.h"
#include "src/seg2/cheat_codes.h"
#include "src/seg2/object_name_table.h"
#include "src/seg2/player.h"
#include "src/main/game_context.h"
#include "types/session_runner.h"
#include "types/game_state.h"
#include "types/ui_manager.h"
#include "types/camera_rig.h"
#include "types/collision_manager.h"
#include "types/collide_object.h"
#include "types/cheat_codes.h"
#include "types/object_name_table.h"
#include "types/game_object_manager.h"
#include "types/game_object.h"
#include "types/camera/n64_camera.h"
#include "types/effect_database.h"

INCLUDE_RODATA("src/seg2/track_obj_manager", D_800B4620);

// The index of the resource file `path` in refs/items (by its first 12 characters), added
// with no users when it is new.
inline s32 TrackObjManager::index(const char* path) {
    char key[16];
    s32 v;
    s32 i;

    key[0] = '\0';
    Str_AppendBounded(key, path, 12);
    v = findByName(key);
    i = v - 1;
    if (v == 0) {
        i = count;
        refs[i] = 0;
        items[i] = NULL;
        count++;
        addName(key, (void*)(i + 1));
    }
    return i;
}

// The three functions stay asm together in the matching build: the first two are drafts, and
// the house set names are the first one's literals.
#ifdef NON_MATCHING
// Loads the house texture and material sets and makes their material tables.
void TrackObjManager::loadHouseSets() {  // differs: i = 0 is scheduled before the device load
    ColorRGBA color;
    u32 i;

    binary = gGameContextPtr->unk10;
    factory = gGameContextPtr->unk48->unk6C;
    i = 0;
    device = (GolRenderDevice*)gGameContextPtr->unk48->unk78;
    color.r = 0x38;
    color.g = 0x48;
    color.b = 0x72;
    color.a = 0;
    setClearColor(color);
    init(TRACKOBJ_MAX_RESOURCES);
    char nons[8];
    char subs[8];
    char delv[8];
    char generic[8];
    DirectoryStack* tags;
    Name8_Copy(nons, "ssnons");
    Name8_Copy(subs, "sssubs");
    Name8_Copy(delv, "ssdelv");
    Name8_Copy(generic, "generic");
    tags = gDirectoryStack;
    tags->push("TrackObj");
    tags->push("S");
    houseTextures[0] = acquireTextures(nons);
    houseTextures[1] = acquireTextures(subs);
    houseTextures[2] = acquireTextures(delv);
    genericTextures = acquireTextures(generic);
    houseMaterials[0] = acquireMaterials(nons);
    houseMaterials[1] = acquireMaterials(subs);
    houseMaterials[2] = acquireMaterials(delv);
    genericMaterials = acquireMaterials(generic);
    tags->pop();
    tags->pop();
    houseTables[0] = new GolModelMaterialTable;
    houseTables[1] = new GolModelMaterialTable;
    houseTables[2] = new GolModelMaterialTable;
    houseTables[0]->alloc(device, 1);
    houseTables[1]->alloc(device, 1);
    houseTables[2]->alloc(device, 1);
    for (; i < 3; i++) {
        u32 j;
        for (j = 0; j < houseMaterials[i]->count; j++) {
            GolMaterial* material = houseMaterials[i]->getMaterial(j);
            houseTables[i]->setMaterial(j, material);
        }
    }
}

// Makes the track's directory (GAMEDATA\TRACKS\<track>) the current one, then GAMEDATA.
void TrackObjManager::enterTrackDir() {  // differs: &track is kept in s1 instead of rebuilt; registers
    char file[0x50];
    char dir[0x50];
    char track[8];
    char name[8];
    char unused[8];
    LevelInfo* entry = gLevelTable->levels[gGameSubContext->levelIndex];

    strcpy(dir, "GAMEDATA\\TRACKS\\");
    Name8_ToBaseName(track, entry->track);
    Name8_ToString(name, track);
    strcat(dir, name);
    GolStream::setCurrentDir(dir);
    strcpy(file, name);
    strcat(file, ".WDF");
    GolStream::setCurrentDir("GAMEDATA");
}

// Releases the house sets.
void TrackObjManager::releaseHouseSets() {  // matches; kept with the two above
    char nons[8];
    char subs[8];
    char delv[8];
    char generic[8];

    Name8_Copy(nons, "ssnons");
    Name8_Copy(subs, "sssubs");
    Name8_Copy(delv, "ssdelv");
    Name8_Copy(generic, "generic");
    houseTables[2]->free();
    houseTables[1]->free();
    houseTables[0]->free();
    delete houseTables[2];
    delete houseTables[1];
    delete houseTables[0];
    releaseMaterials(delv, houseMaterials[2]);
    releaseMaterials(subs, houseMaterials[1]);
    releaseMaterials(nons, houseMaterials[0]);
    releaseMaterials(generic, genericMaterials);
    releaseTextures(delv, houseTextures[2]);
    releaseTextures(subs, houseTextures[1]);
    releaseTextures(nons, houseTextures[0]);
    releaseTextures(generic, genericTextures);
    device->waitIdle();
    clear();
    factory = NULL;
    device = NULL;
}
#else
INCLUDE_RODATA("src/seg2/track_obj_manager", D_800B4628);

INCLUDE_RODATA("src/seg2/track_obj_manager", D_800B4630);

INCLUDE_RODATA("src/seg2/track_obj_manager", D_800B4638);

INCLUDE_RODATA("src/seg2/track_obj_manager", D_800B4640);

INCLUDE_ASM("src/seg2/track_obj_manager", loadHouseSets__15TrackObjManager);

INCLUDE_ASM("src/seg2/track_obj_manager", enterTrackDir__15TrackObjManager);

INCLUDE_ASM("src/seg2/track_obj_manager", releaseHouseSets__15TrackObjManager);
#endif

// The texture table `name`.TDB (.TDF), loaded by its first user; NULL without the file.
N64TextureSet* TrackObjManager::acquireTextures(const char* name) {
    char path[16];
    s32 i;

    if (binary) {
        Name8_MakeFileName(path, name, "TDB");
    } else {
        Name8_MakeFileName(path, name, "TDF");
    }
    if (GolStream::findFile(path) == 8) {
        return NULL;
    }
    i = index(path);
    if (refs[i] == 0) {
        N64TextureSet* textures = factory->createTextureSet();
        textures->load(device, path, binary);
        items[i] = textures;
    }
    refs[i]++;
    return (N64TextureSet*)items[i];
}

void TrackObjManager::releaseTextures(const char* name, N64TextureSet* textures) {
    char path[16];
    s32 i;

    if (textures != NULL) {
        if (binary) {
            Name8_MakeFileName(path, name, "TDB");
        } else {
            Name8_MakeFileName(path, name, "TDF");
        }
        i = index(path);
        if (--refs[i] == 0) {
            textures->clear();
            factory->destroyTextureSet(textures);
        }
    }
}

// The material set `name`.MDB (.MDF), loaded by its first user.
N64MaterialSet* TrackObjManager::acquireMaterials(const char* name) {
    char path[16];
    s32 i;

    if (binary) {
        Name8_MakeFileName(path, name, "MDB");
    } else {
        Name8_MakeFileName(path, name, "MDF");
    }
    i = index(path);
    if (refs[i] == 0) {
        N64MaterialSet* materials = factory->createMaterialSet();
        materials->load(device, path, binary);
        items[i] = materials;
    }
    refs[i]++;
    return (N64MaterialSet*)items[i];
}

// The skeleton `name`.SDB (.SDF); with `bbb`, also the data of `name`.BBB (.BBF).
GolSkeletonBase* TrackObjManager::acquireSkeleton(const char* name, void** bbb) {
    char path[16];
    s32 i;

    if (bbb != NULL) {
        if (binary) {
            Name8_MakeFileName(path, name, "BBB");
        } else {
            Name8_MakeFileName(path, name, "BBF");
        }
        i = index(path);
        if (refs[i] == 0) {
            items[i] = Bbb_Read(name);
        }
        refs[i]++;
        *bbb = items[i];
    }
    if (binary) {
        Name8_MakeFileName(path, name, "SDB");
    } else {
        Name8_MakeFileName(path, name, "SDF");
    }
    i = index(path);
    if (refs[i] == 0) {
        N64Skeleton* skeleton = factory->createSkeleton();
        skeleton->load(path, binary);
        items[i] = skeleton;
    }
    refs[i]++;
    return (GolSkeletonBase*)items[i];
}

void TrackObjManager::releaseSkeleton(const char* name, GolSkeletonBase* skeleton, void** bbb) {
    char path[16];
    s32 i;

    if (binary) {
        Name8_MakeFileName(path, name, "SDB");
    } else {
        Name8_MakeFileName(path, name, "SDF");
    }
    i = index(path);
    if (--refs[i] == 0) {
        ((N64Skeleton*)skeleton)->clear();
        factory->destroySkeleton((N64Skeleton*)skeleton);
    }
    if (*bbb != NULL) {
        if (binary) {
            Name8_MakeFileName(path, name, "BBB");
        } else {
            Name8_MakeFileName(path, name, "BBF");
        }
        i = index(path);
        if (--refs[i] == 0) {
            delete[] (u8*)*bbb;
            *bbb = NULL;
        }
    }
}

// The animation set `name`.ADB (.ADF); its parts' positions are scaled by 0.8 unless
// `fullSize`.
GolAnimationTable* TrackObjManager::acquireAnims(const char* name, s32 fullSize) {
    char path[16];
    s32 i;

    if (binary) {
        Name8_MakeFileName(path, name, "ADB");
    } else {
        Name8_MakeFileName(path, name, "ADF");
    }
    i = index(path);
    if (refs[i] == 0) {
        GolAnimationTable* anims = (GolAnimationTable*)new u8[sizeof(GolAnimationTable)];
        GolAnimationTable tmp;
        memcpy(anims, &tmp, sizeof(GolAnimationTable));
        u32 n;
        u32 p;

        anims->load(path, binary);
        n = anims->numParts;
        if (!fullSize) {
            for (p = 0; p < n; p++) {
                Vec3f pos;
                CmbModelPartData* part = &anims->parts[p];
                part->getPos((f32*)&pos);
                pos.x *= 0.8f;
                pos.y *= 0.8f;
                pos.z *= 0.8f;
                part->setPos((f32*)&pos);
            }
        }
        items[i] = anims;
    }
    refs[i]++;
    return (GolAnimationTable*)items[i];
}

void TrackObjManager::releaseAnims(const char* name, GolAnimationTable* anims) {
    char path[16];
    s32 i;

    if (binary) {
        Name8_MakeFileName(path, name, "ADB");
    } else {
        Name8_MakeFileName(path, name, "ADF");
    }
    i = index(path);
    if (--refs[i] == 0) {
        anims->clear();
        anims->~GolAnimationTable();
        delete[] (u8*)anims;
    }
}

// The BDB (.BDF) file `name`.
BspTree* TrackObjManager::acquireBdb(const char* name) {
    char path[16];
    s32 i;

    if (binary) {
        Name8_MakeFileName(path, name, "BDB");
    } else {
        Name8_MakeFileName(path, name, "BDF");
    }
    i = index(path);
    if (refs[i] == 0) {
        BspTree* obj = factory->createBspTree();
        obj->load(path, binary);
        items[i] = obj;
    }
    refs[i]++;
    return (BspTree*)items[i];
}

// The model `name`.GDB (.GDF): shared through the cache, or a copy of its own.
N64Model* TrackObjManager::acquireModel(const char* name, s32 own) {
    char path[16];
    s32 i;

    if (binary) {
        Name8_MakeFileName(path, name, "GDB");
    } else {
        Name8_MakeFileName(path, name, "GDF");
    }
    if (!own) {
        i = index(path);
        if (refs[i] == 0) {
            N64Model* model = factory->createModel();
            model->load(device, path, binary);
            items[i] = model;
        }
        refs[i]++;
        return (N64Model*)items[i];
    } else {
        N64Model* model = factory->createModel();
        model->load(device, path, binary);
        return model;
    }
}

void TrackObjManager::releaseModel(const char* name, s32 own, N64Model* model) {
    char path[16];
    s32 i;

    if (binary) {
        Name8_MakeFileName(path, name, "GDB");
    } else {
        Name8_MakeFileName(path, name, "GDF");
    }
    if (!own) {
        i = index(path);
        if (--refs[i] != 0) {
            return;
        }
    }
    model->free();
    factory->destroyModel(model);
}

// The frame: the current game state's world when it has level data and no UI screen covers it
// (the backdrop, else the "BG" object through the rig's fixed camera; the cheat's extra pass, the
// collision world object, the round's objects), then the state's and the UI's drawing.
#ifdef NON_MATCHING
void TrackObjManager::drawWorld() {  // differs: this and objects swap s4/s5
    D_801272B0 = 0;
    D_801272B4 = 0;
    gGameSubContext->getState();
    device->beginScene(1);
    s32 inWorld = FALSE;
    GameState* state = gSessionRunner->child;
    GameObjectManager* objects = gGameObjectManager;
    if (state->loadsLevelData()) {
        inWorld = gUiManager->unkB4 == 0;
    }
    if (inWorld) {
        GolRenderDevice* dev = (GolRenderDevice*)gGameContextPtr->unk48->unk78;
        CameraRig* rig = gCameraRig;

        gUiManager->saveCamera();
        if (!gGameObjectManager->drawBackdrop()) {
            N64Camera* view = rig->unk8;
            dev->setCamera(rig->unkC);
            dev->applyCamera();
            GameObject* bg = gObjectNameTable->find("BG");
            bg->appear();
            dev->disableZBuffer(0);
            bg->render();
            dev->enableZBuffer();
            bg->disappear();
            dev->setCamera(view);
            dev->applyCamera();
        }
        CollideObject* world = gCollisionManager->unk0.world;
        if (gCheatCodes->unk23C != 0) {
            dev->vfunc50();
        }
        if (D_801272C4 != 0) {
            world->render();
        }
        world->disappear();
        if (D_801272C0 != 0) {
            device->vfunc53();
            objects->draw();
        }
        world->appear();
    }
    if (state != NULL) {
        state->draw();
    }
    gUiManager->draw();
    device->endScene();
    gGameContextPtr->unk48->swapBuffers();
}
#else
INCLUDE_ASM("src/seg2/track_obj_manager", drawWorld__15TrackObjManager);
#endif

// The bounding volume `name`.BVB (.BVF).
GolBoundingVolume* TrackObjManager::acquireBoundingVolume(const char* name) {
    char path[16];
    s32 i;

    if (binary) {
        Name8_MakeFileName(path, name, "BVB");
    } else {
        Name8_MakeFileName(path, name, "BVF");
    }
    i = index(path);
    if (refs[i] == 0) {
        GolBoundingVolume* volume = new GolBoundingVolume;
        volume->load(device, name, binary);
        items[i] = volume;
    }
    refs[i]++;
    return (GolBoundingVolume*)items[i];
}

// The billboard of an image's record in Master.EDB: its size from the record (marking it used),
// else 1 x 1, with the current object's first material.
static inline void setBillboardImage(GolBillboard* b, GolMaterial* material, f32 width, f32 height) {
    b->setImage(material, width, height, 1e37f);
}

GolBillboard* TrackObjManager::makeBillboard(const char* name) {
    GolBillboard* b = new GolBillboard;
    Unk_800CA08C* rec = (Unk_800CA08C*)gEffectDatabase->findByName(name);

    rec->unk4 = 1;
    if (rec != NULL) {
        f32 width = rec->width;
        f32 height = rec->height;
        EffectRecordVec3 v = rec->unk38;
        setBillboardImage(b, cur->materials->getMaterial(0), width, height);
    } else {
        GolMaterial* material = cur->materials->getMaterial(0);
        f32 size = 1.0f;
        setBillboardImage(b, material, size, size);
    }
    return b;
}

// Deletes the current object's trail (the argument is not used).
void TrackObjManager::deleteTrail(void* p) {
    delete (Trail*)cur->unk3C;
}

Trail* TrackObjManager::makeTrail() {
    return new Trail;
}

void TrackObjManager::deleteParticles(void* p) {
    delete (ParticleSystem*)cur->unk3C;
}

ParticleSystem* TrackObjManager::makeParticles() {
    return new ParticleSystem;
}

void TrackObjManager::deleteBillboard(GolBillboard* b) {
    delete cur->billboard;
}

void TrackObjManager::deleteBounded(GolBoundedEntity* e) {
    delete e;
}

GolBoundedEntity* TrackObjManager::makeBounded() {
    GolBoundedEntity* e = new GolBoundedEntity;
    e->setVolume(cur->boundingVolume);
    return e;
}

void TrackObjManager::releaseBoundingVolume(const char* name, GolBoundingVolume* volume) {
    char path[16];
    s32 i;

    if (binary) {
        Name8_MakeFileName(path, name, "BVB");
    } else {
        Name8_MakeFileName(path, name, "BVF");
    }
    i = index(path);
    if (--refs[i] == 0 && volume != NULL) {
        delete volume;
    }
}

void TrackObjManager::func_800CA3D8() {
}

void TrackObjManager::func_800CA3E0() {
    device->endScene();
}

#ifdef NON_MATCHING
void TrackObjManager::func_800CA40C() {  // differs: device and its vtable in swapped registers
    gGameSubContext->getState();
    device->beginScene(1);
}
#else
INCLUDE_ASM("src/seg2/track_obj_manager", func_800CA40C);
#endif

#ifndef NON_MATCHING
// The vtable's alignment, which the compiler would emit with it.
__asm__(".pushsection .rodata\n    .align 3\n.popsection\n");
INCLUDE_RODATA("src/seg2/track_obj_manager", _vt.15TrackObjManager);
#endif

void TrackObjManager::deleteEntity(GolModelEntity* e) {
    e->reset();
    delete e;
}

// A model entity of the current object's model, at 0.8 of its size unless `fullSize`.
GolModelEntity* TrackObjManager::makeEntity(s32 fullSize) {
    GolModelEntity* e = new GolModelEntity;
    Vec3f size;

    e->setModel(cur->model, 21904.0f);
    size = cur->model->halfExtent;
    if (!fullSize) {
        Vec3f* v = &size;
        f32 k = 0.8f;
        v->x *= k;
        v->y *= k;
        v->z *= k;
    }
    e->setTarget(&size);
    return e;
}

void TrackObjManager::deleteCulledEntity(GolBspModelEntity* e) {
    e->reset();
    delete e;
}

// An entity of the current object's model with its BSP tree (BDB).
GolBspModelEntity* TrackObjManager::makeCulledEntity() {
    GolBspModelEntity* e = new GolBspModelEntity;
    e->setModelTree(cur->model, cur->unk30, 1e37f);
    return e;
}

void TrackObjManager::deleteAnimEntity(GolAnimatedEntity* e) {
    e->reset();
    delete e;
}

GolAnimatedEntity* TrackObjManager::makeAnimEntity() {
    GolAnimatedEntity* e = new GolAnimatedEntity;
    e->setupWithModel(cur->model, (N64Skeleton*)cur->skeleton, cur->anims, 1e37f);
    return e;
}

void TrackObjManager::deleteMaterialTable(GolModelMaterialTable* table) {
    table->free();
    delete table;
}

GolModelMaterialTable* TrackObjManager::makeMaterialTable() {
    GolModelMaterialTable* table = new GolModelMaterialTable;
    table->alloc(device, cur->model->materialTable.count);
    return table;
}

void TrackObjManager::releaseBdb(const char* name, BspTree* obj) {
    char path[16];
    s32 i;

    if (binary) {
        Name8_MakeFileName(path, name, "BDB");
    } else {
        Name8_MakeFileName(path, name, "BDF");
    }
    i = index(path);
    if (--refs[i] == 0) {
        obj->release();
        factory->destroyBspTree(obj);
    }
}

void TrackObjManager::releaseMaterials(const char* name, N64MaterialSet* materials) {
    char path[16];
    s32 i;

    if (binary) {
        Name8_MakeFileName(path, name, "MDB");
    } else {
        Name8_MakeFileName(path, name, "MDF");
    }
    i = index(path);
    if (--refs[i] == 0) {
        materials->clear();
        factory->destroyMaterialSet(materials);
    }
}

s32 TrackObjManager::findResource(const char* path) {
    return index(path);
}

// Unloads a track object and deletes it.
void TrackObjManager::deleteTrackObj(TrackObj* obj, ObjectDesc* desc, u8 variant, u8 part) {
    cur = obj;
    obj->unload(desc, variant, part);
    delete obj;
}

// Makes and loads a track object (the parts in `parts`) for part `part` of variant `variant`.
TrackObj* TrackObjManager::makeTrackObj(ObjectDesc* desc, u8 variant, u8 part, s32 parts, s32 binary) {
    if (desc != NULL) {
        desc->mark();
    }
    cur = new TrackObj;
    this->binary = binary;
    cur->load(desc, variant, part, parts);
    return cur;
}

void TrackObjManager::setClearColor(ColorRGBA color) {
    device->setClearColor(&color);
}

TrackObjManager::~TrackObjManager() {
    gTrackObjManager = NULL;
}

TrackObjManager::TrackObjManager() {
    unk14 = 0;
    count = 0;
    gTrackObjManager = this;
}

GolModelMaterialTable* TrackObjManager::getHouseTable(s32 i) {
    return houseTables[i];
}

GolRenderDevice* TrackObjManager::getDevice() {
    return device;
}

s32 TrackObjManager::func_800CAB70() {
    return unk14;
}

TrackObjManager* TrackObjManager::getInstance() {
    return gTrackObjManager;
}

// The vtable's compiler name until the atlas has it.
#ifndef NON_MATCHING
#endif
