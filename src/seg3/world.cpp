#include "common.h"
#pragma implementation "world.h"
#include "types/world.h"
#include "types/gol_file_parser.h"
#include "types/gol_bin_parser.h"
#include "types/gol_bounding_volume.h"
#include "types/gol_bounded_entity.h"
#include "types/gol_camera_base.h"
#include "types/camera/n64_camera.h"
#include "types/gol_animated_entity.h"
#include "types/gol_animation_table.h"
#include "types/gol_img_file_writer.h"
#include "types/gol_skeleton_base.h"
#include "types/material_anim.h"
#include "types/unk_801476D4.h"
#include "types/material_anim_track.h"
#include "types/scene/n64_skeleton.h"
#include "types/scene/n64_billboard.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"
#include "types/n64_model.h"
#include "src/main/gol_model_base.h"
#include "src/main/gol_texture_set.h"
#include "src/seg3/world.h"
#include "ids/tokens/wdb.h"

// Getters and the constructor, emitted (in reverse order) after the vtables.

inline s32 World::isLoaded() {
    return this->device != NULL;
}

inline u32 World::getTextureCount() {
    return this->textureCount;
}

inline u32 World::getMaterialSetCount() {
    return this->materialSetCount;
}

inline u32 World::getAnimSetCount() {
    return this->animSetCount;
}

inline u32 World::getModelCount() {
    return this->modelCount;
}

inline u32 World::getMaterialTableCount() {
    return this->materialTableCount;
}

inline u32 World::getSkeletonCount() {
    return this->unk30;
}

inline u32 World::getBspTreeCount() {
    return this->unk38;
}

inline u32 World::getEntityCount() {
    return this->entityCount;
}

inline u32 World::getAnimEntityCount() {
    return this->animEntityCount;
}

inline u32 World::getBspModelCount() {
    return this->unk58;
}

inline u32 World::getBoundedCount() {
    return this->boundedCount;
}

inline u32 World::getBillboardCount() {
    return this->billboardCount;
}

inline u32 World::getMafCount() {
    return this->unk70;
}

inline u32 World::getCameraCount() {
    return this->cameraCount;
}

inline u32 World::getAmbientCount() {
    return this->ambientCount;
}

inline u32 World::getLightCount() {
    return this->lightCount;
}

inline GolBoundingVolume* World::getBounds(u32 i) {
    return &this->bounds[i];
}

inline GolModelEntity* World::getEntity(u32 i) {
    return &this->entities[i];
}

inline GolAnimatedEntity* World::getAnimEntity(u32 i) {
    return &this->animEntities[i];
}

inline GolBspModelEntity* World::getBspModel(u32 i) {
    return &this->unkA0[i];
}

inline GolBoundedEntity* World::getBoundedEntity(u32 i) {
    return &this->boundedEntities[i];
}

inline GolModelEntity* World::findEntity(const char* name) {
    GolNameTable* names = &this->entityNames;
    GolModelEntity* r;
    if (names->entries != NULL) {
        r = (GolModelEntity*)names->findByName(name);
    } else {
        r = NULL;
    }
    return r;
}

inline GolAnimatedEntity* World::findAnimEntity(const char* name) {
    GolNameTable* names = &this->animEntityNames;
    GolAnimatedEntity* r;
    if (names->entries != NULL) {
        r = (GolAnimatedEntity*)names->findByName(name);
    } else {
        r = NULL;
    }
    return r;
}

inline GolBspModelEntity* World::findBspModel(const char* name) {
    GolNameTable* names = &this->unkA0Names;
    GolBspModelEntity* r;
    if (names->entries != NULL) {
        r = (GolBspModelEntity*)names->findByName(name);
    } else {
        r = NULL;
    }
    return r;
}

inline GolBoundedEntity* World::findBoundedEntity(const char* name) {
    GolNameTable* names = &this->boundedNames;
    GolBoundedEntity* r;
    if (names->entries != NULL) {
        r = (GolBoundedEntity*)names->findByName(name);
    } else {
        r = NULL;
    }
    return r;
}

inline GolCameraBase* World::findCamera(const char* name) {
    GolNameTable* names = &this->cameraNames;
    GolCameraBase* r;
    if (names->entries != NULL) {
        r = (GolCameraBase*)names->findByName(name);
    } else {
        r = NULL;
    }
    return r;
}

inline PackedColor* World::getAmbient(u32 i) {
    return &this->ambients[i];
}

inline Unk_801476D4* World::getLight(u32 i) {
    return &this->lights[i];
}

inline void World::getMafName(u32 i, char* out) {
    strncpy(out, (const char*)&this->unk74[i], 8);
}

inline void World::getEntityDesc(u32 i, World_Object* out) {
    *out = this->entityDescs[i];
}

// Included here: the text parser's implicit destructor is emitted between these getters and the
// constructor.
#include "types/gol_text_parser.h"

inline World::World() {
    this->clear();
}

// Clears the description and the object arrays.
inline void World::clear() {
    this->device = NULL;
    this->textureCount = 0;
    this->textureNames = NULL;
    this->materialSetCount = 0;
    this->materialSetNames = NULL;
    this->animSetCount = 0;
    this->animSetNames = NULL;
    this->modelCount = 0;
    this->modelNames = NULL;
    this->materialTableCount = 0;
    this->materialTableNames = NULL;
    this->unk30 = 0;
    this->unk34 = NULL;
    this->unk38 = 0;
    this->unk3C = NULL;
    this->boundsCount = 0;
    this->boundsNames = NULL;
    this->entityCount = 0;
    this->entityDescs = NULL;
    this->animEntityCount = 0;
    this->animEntityDescs = NULL;
    this->unk58 = 0;
    this->unk5C = NULL;
    this->boundedCount = 0;
    this->boundedDescs = NULL;
    this->billboardCount = 0;
    this->billboardDescs = NULL;
    this->unk70 = 0;
    this->unk74 = NULL;
    this->cameraCount = 0;
    this->cameraDescs = NULL;
    this->ambientCount = 0;
    this->ambientDescs = NULL;
    this->lightCount = 0;
    this->lightDescs = NULL;
    this->useBinaryParser = 0;
    this->bounds = NULL;
    this->entities = NULL;
    this->animEntities = NULL;
    this->unkA0 = NULL;
    this->boundedEntities = NULL;
    this->ambients = NULL;
    this->lights = NULL;
    this->unk90 = 1.0f;
}

// Loads the world description `name`.wdb (a binary file, else text): every block, then the
// resources (vfunc3/vfunc4) and the objects built from the description.
void World::load(GolRenderDevice* dev, const char* name, s32 useBinaryParser, f32 arg) {
    if (this->device != NULL) {
        this->release();
    }
    this->device = dev;
    this->unk90 = arg;

    GolFileParser* file;
    if (useBinaryParser) {
        file = new GolBinParser();
        if (!file)
            __assert("", NULL, 0, NULL);
        file->setExtension(".wdb");
    } else {
        file = new GolTrackTextParser();
        if (!file)
            __assert("", NULL, 0, NULL);
    }

    file->selectDriver(name);
    this->useBinaryParser = useBinaryParser;

    s32 token;
    while ((token = file->nextToken()) != 0) {
        switch (token) {
            case WDB_Textures:
                this->readTextureNames(file);
                break;
            case WDB_MaterialSets:
                this->readMaterialSetNames(file);
                break;
            case WDB_AnimSets:
                this->readAnimSetNames(file);
                break;
            case WDB_Model:
                this->readModelNames(file);
                break;
            case WDB_MaterialTable:
                this->readMaterialTableNames(file);
                break;
            case WDB_Skeleton:
                this->readSkeletonNames(file);
                break;
            case WDB_BspTrees:
                this->readBspTreeNames(file);
                break;
            case WDB_BoundingVolume:
                this->readBoundsNames(file);
                break;
            case WDB_Entity:
                this->readEntities(file);
                break;
            case WDB_AnimEntity:
                this->readAnimEntities(file);
                break;
            case WDB_BspEntity:
                this->readBspModels(file);
                break;
            case WDB_BoundedEntity:
                this->readBoundedEntities(file);
                break;
            case WDB_Billboard:
                this->readBillboards(file);
                break;
            case WDB_Mafs:
                this->readMafNames(file);
                break;
            case WDB_Camera:
                this->readCameras(file);
                break;
            case WDB_AmbientLight:
                this->readAmbientLights(file);
                break;
            case WDB_DirectionalLight:
                this->readDirectionalLights(file);
                break;
        }
    }

    file->close();
    this->allocResources();
    this->allocObjects();
    this->loadResources();
    this->build();
    this->freeDescription();
    delete file;
}

// Frees the description: name tables and placed-object blocks.
void World::freeDescription() {
    if (this->lightDescs != NULL) {
        delete[] this->lightDescs;
        this->lightDescs = NULL;
    }
    if (this->ambientDescs != NULL) {
        delete[] this->ambientDescs;
        this->ambientDescs = NULL;
    }
    if (this->cameraDescs != NULL) {
        delete[] this->cameraDescs;
        this->cameraDescs = NULL;
    }
    if (this->billboardDescs != NULL) {
        delete[] this->billboardDescs;
        this->billboardDescs = NULL;
    }
    if (this->boundedDescs != NULL) {
        delete[] this->boundedDescs;
        this->boundedDescs = NULL;
    }
    if (this->unk5C != NULL) {
        for (u32 i = 0; i < this->unk58; i++) {
            delete[] this->unk5C[i].bindings;
        }
        delete[] this->unk5C;
        this->unk5C = NULL;
    }
    if (this->animEntityDescs != NULL) {
        for (u32 i = 0; i < this->animEntityCount; i++) {
            delete[] this->animEntityDescs[i].bindings;
        }
        delete[] this->animEntityDescs;
        this->animEntityDescs = NULL;
    }
    if (this->entityDescs != NULL) {
        for (u32 i = 0; i < this->entityCount; i++) {
            delete[] this->entityDescs[i].bindings;
        }
        delete[] this->entityDescs;
        this->entityDescs = NULL;
    }
    if (this->unk3C != NULL) {
        delete[] this->unk3C;
        this->unk3C = NULL;
    }
    if (this->boundsNames != NULL) {
        delete[] this->boundsNames;
        this->boundsNames = NULL;
    }
    if (this->unk34 != NULL) {
        delete[] this->unk34;
        this->unk34 = NULL;
    }
    if (this->materialTableNames != NULL) {
        delete[] this->materialTableNames;
        this->materialTableNames = NULL;
    }
    if (this->modelNames != NULL) {
        delete[] this->modelNames;
        this->modelNames = NULL;
    }
    if (this->animSetNames != NULL) {
        delete[] this->animSetNames;
        this->animSetNames = NULL;
    }
    if (this->materialSetNames != NULL) {
        delete[] this->materialSetNames;
        this->materialSetNames = NULL;
    }
    if (this->textureNames != NULL) {
        delete[] this->textureNames;
        this->textureNames = NULL;
    }
}

// Frees everything: the description, the .maf names, the name tables and the objects.
void World::release() {
    this->freeDescription();
    if (this->unk74 != NULL) {
        delete[] this->unk74;
        this->unk74 = NULL;
    }
    this->cameraNames.clear();
    this->entityNames.clear();
    this->animEntityNames.clear();
    this->unkA0Names.clear();
    this->boundedNames.clear();
    if (this->boundedEntities != NULL) {
        delete[] this->boundedEntities;
    }
    if (this->unkA0 != NULL) {
        delete[] this->unkA0;
    }
    if (this->animEntities != NULL) {
        delete[] this->animEntities;
    }
    if (this->entities != NULL) {
        delete[] this->entities;
    }
    if (this->bounds != NULL) {
        delete[] this->bounds;
    }
    if (this->ambients != NULL) {
        delete[] this->ambients;
    }
    if (this->lights != NULL) {
        delete[] this->lights;
    }
    this->clear();
}

// Stores a placed object's distance for model slot 0, squared (unlimited stays unlimited).
static inline void setLodDist(f32* out, f32 dist) {
    if (dist >= 1e37f) {
        *out = 1e37f;
    } else {
        *out = dist * dist;
    }
}

// Reads the placed objects of block Entity: the entities.
void World::readEntities(GolFileParser* file) {
    this->entityCount = file->beginArray();
    this->entityDescs = new World_Object[this->entityCount];
    memset(this->entityDescs, 0, this->entityCount * sizeof(World_Object));

    World_Object* desc = this->entityDescs;
    for (u32 i = 0; i < this->entityCount; desc++, i++) {
        file->expectToken(WDB_Entity);
        if (file->nextToken() != TOKEN_STRING) {
            file->pushedBack = 1;
            desc->name[0] = '\0';
        } else {
            strncpy(desc->name, (char*)file->stringValue, 8);
        }
        file->expectToken(TOKEN_OPEN_BRACE);

        for (u32 j = 0; j < N_ANIM_SLOTS; j++) {
            desc->model[j] = -1;
            desc->materialTable[j] = -1;
        }
        u32 lod = 0;
        desc->dir.x = 1.0f;
        desc->up.z = 1.0f;
        desc->scale = 1.0f;

        while (1) {
            s32 token = file->nextToken();
            if (token == TOKEN_CLOSE_BRACE) {
                break;
            }
            switch (token) {
                case WDB_Model:
                    if (file->nextToken() != TOKEN_INT) {
                        file->parseError(4);
                    }
                    if ((u32)file->intValue >= this->modelCount && this->modelCount != 0) {
                        file->parseError(0xF);
                    }
                    desc->model[lod] = file->intValue;
                    if (file->nextToken() != TOKEN_FLOAT) {
                        file->parseError(3);
                    }
                    if (file->floatValue < 0.0f) {
                        desc->lodDist[lod] = 1e37f;
                    } else {
                        desc->lodDist[lod] = file->floatValue;
                    }
                    lod++;
                    break;
                case WDB_Position:
                    desc->pos.x = file->readFloat();
                    desc->pos.y = file->readFloat();
                    desc->pos.z = file->readFloat();
                    break;
                case WDB_Orientation:
                    desc->dir.x = file->readFloat();
                    desc->dir.y = file->readFloat();
                    desc->dir.z = file->readFloat();
                    desc->up.x = file->readFloat();
                    desc->up.y = file->readFloat();
                    desc->up.z = file->readFloat();
                    break;
                case WDB_MaterialTable: {
                    if (file->nextToken() != TOKEN_INT) {
                        file->parseError(4);
                    }
                    if ((u32)file->intValue >= this->materialTableCount && this->materialTableCount != 0) {
                        file->parseError(0xF);
                    }
                    s32 table = file->intValue;
                    if (file->nextToken() != TOKEN_INT) {
                        file->parseError(4);
                    }
                    if (file->intValue >= N_ANIM_SLOTS) {
                        file->parseError(0xF);
                    }
                    desc->materialTable[file->intValue] = table;
                    break;
                }
                case WDB_Scale:
                    desc->scale = file->readFloat();
                    break;
                case WDB_Tracks:
                    this->readBindings(file, &desc->bindings, &desc->bindingCount);
                    break;
                case WDB_Spin:
                    desc->flags |= 8;
                    desc->unk58 = file->readFloat();
                    desc->unk5C = file->readFloat();
                    break;
                case 0x42:
                    desc->flags |= 2;
                    break;
                case WDB_Rotated:
                    desc->flags |= 4;
                    break;
                default:
                    file->parseError(0);
                    break;
            }
        }
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
}

// Reads the placed objects of block AnimEntity: the animated entities.
void World::readAnimEntities(GolFileParser* file) {
    this->animEntityCount = file->beginArray();
    this->animEntityDescs = new World_Object[this->animEntityCount];
    memset(this->animEntityDescs, 0, this->animEntityCount * sizeof(World_Object));

    World_Object* desc = this->animEntityDescs;
    for (u32 i = 0; i < this->animEntityCount; desc++, i++) {
        file->expectToken(WDB_AnimEntity);
        if (file->nextToken() != TOKEN_STRING) {
            file->pushedBack = 1;
            desc->name[0] = '\0';
        } else {
            strncpy(desc->name, (char*)file->stringValue, 8);
        }
        file->expectToken(TOKEN_OPEN_BRACE);

        for (u32 j = 0; j < N_ANIM_SLOTS; j++) {
            desc->model[j] = -1;
            desc->resource[j] = -1;
            desc->materialTable[j] = -1;
        }
        u32 lod = 0;
        desc->anim = -1;
        desc->animName[0] = '\0';
        desc->dir.x = 1.0f;
        desc->up.z = 1.0f;
        desc->scale = 1.0f;

        while (1) {
            s32 token = file->nextToken();
            if (token == TOKEN_CLOSE_BRACE) {
                break;
            }
            switch (token) {
                case WDB_AnimModel:
                    if ((u32)file->readInt() >= this->modelCount && this->modelCount != 0) {
                        file->parseError(0xF);
                    }
                    desc->model[lod] = file->intValue;
                    if ((u32)file->readInt() >= this->unk30 && this->unk30 != 0) {
                        file->parseError(0xF);
                    }
                    desc->resource[lod] = file->intValue;
                    if ((u32)file->readInt() >= this->animSetCount && this->animSetCount != 0) {
                        file->parseError(0xF);
                    }
                    desc->animSet[lod] = file->intValue;
                    if (file->readFloat() < 0.0f) {
                        desc->lodDist[lod] = 1e37f;
                    } else {
                        desc->lodDist[lod] = file->floatValue;
                    }
                    lod++;
                    break;
                case WDB_Skeleton:
                    if ((u32)file->readInt() >= this->unk30 && this->unk30 != 0) {
                        file->parseError(0xF);
                    }
                    desc->resource[lod] = file->intValue;
                    if ((u32)file->readInt() >= this->animSetCount && this->animSetCount != 0) {
                        file->parseError(0xF);
                    }
                    desc->animSet[lod] = file->intValue;
                    if (file->readFloat() < 0.0f) {
                        desc->lodDist[lod] = 1e37f;
                    } else {
                        desc->lodDist[lod] = file->floatValue;
                    }
                    lod++;
                    break;
                case WDB_Position:
                    desc->pos.x = file->readFloat();
                    desc->pos.y = file->readFloat();
                    desc->pos.z = file->readFloat();
                    break;
                case WDB_Orientation:
                    desc->dir.x = file->readFloat();
                    desc->dir.y = file->readFloat();
                    desc->dir.z = file->readFloat();
                    desc->up.x = file->readFloat();
                    desc->up.y = file->readFloat();
                    desc->up.z = file->readFloat();
                    break;
                case WDB_MaterialTable: {
                    if ((u32)file->readInt() >= this->materialTableCount && this->materialTableCount != 0) {
                        file->parseError(0xF);
                    }
                    s32 table = file->intValue;
                    if (file->readInt() >= N_ANIM_SLOTS) {
                        file->parseError(0xF);
                    }
                    desc->materialTable[file->intValue] = table;
                    break;
                }
                case WDB_Anim: {
                    s32 type = file->nextToken();
                    if (type == TOKEN_STRING) {
                        desc->anim = -1;
                        strncpy(desc->animName, (char*)file->stringValue, 8);
                    } else {
                        if (type != TOKEN_INT) {
                            file->parseError(4);
                        }
                        s32 anim = file->intValue;
                        desc->animName[0] = '\0';
                        desc->anim = anim;
                    }
                    break;
                }
                case WDB_Scale:
                    desc->scale = file->readFloat();
                    break;
                case WDB_Tracks:
                    this->readBindings(file, &desc->bindings, &desc->bindingCount);
                    break;
                case WDB_Spin:
                    desc->flags |= 8;
                    desc->unk58 = file->readFloat();
                    desc->unk5C = file->readFloat();
                    break;
                case 0x42:
                    desc->flags |= 2;
                    break;
                case WDB_Rotated:
                    desc->flags |= 4;
                    break;
                default:
                    file->parseError(0);
                    break;
            }
        }
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
}

// Reads the placed objects of block BspEntity: the unk58 entities (a model and a .bdf tree).
void World::readBspModels(GolFileParser* file) {
    this->unk58 = file->beginArray();
    this->unk5C = new World_Object[this->unk58];
    memset(this->unk5C, 0, this->unk58 * sizeof(World_Object));

    World_Object* desc = this->unk5C;
    for (u32 i = 0; i < this->unk58; desc++, i++) {
        file->expectToken(WDB_BspEntity);
        if (file->nextToken() != TOKEN_STRING) {
            file->pushedBack = 1;
            desc->name[0] = '\0';
        } else {
            strncpy(desc->name, (char*)file->stringValue, 8);
        }
        file->expectToken(TOKEN_OPEN_BRACE);

        for (u32 j = 0; j < N_ANIM_SLOTS; j++) {
            desc->model[j] = -1;
            desc->materialTable[j] = -1;
        }
        u32 lod = 0;
        desc->dir.x = 1.0f;
        desc->up.z = 1.0f;
        desc->scale = 1.0f;

        while (1) {
            s32 token = file->nextToken();
            if (token == TOKEN_CLOSE_BRACE) {
                break;
            }
            switch (token) {
                case WDB_BspModel:
                    if ((u32)file->readInt() >= this->modelCount && this->modelCount != 0) {
                        file->parseError(0xF);
                    }
                    desc->model[lod] = file->intValue;
                    if ((u32)file->readInt() >= this->unk38 && this->unk38 != 0) {
                        file->parseError(0xF);
                    }
                    desc->resource[lod] = file->intValue;
                    if (file->readFloat() < 0.0f) {
                        desc->lodDist[lod] = 1e37f;
                    } else {
                        desc->lodDist[lod] = file->floatValue;
                    }
                    lod++;
                    break;
                case WDB_Position:
                    desc->pos.x = file->readFloat();
                    desc->pos.y = file->readFloat();
                    desc->pos.z = file->readFloat();
                    break;
                case WDB_Orientation:
                    desc->dir.x = file->readFloat();
                    desc->dir.y = file->readFloat();
                    desc->dir.z = file->readFloat();
                    desc->up.x = file->readFloat();
                    desc->up.y = file->readFloat();
                    desc->up.z = file->readFloat();
                    break;
                case WDB_MaterialTable: {
                    if ((u32)file->readInt() >= this->materialTableCount && this->materialTableCount != 0) {
                        file->parseError(0xF);
                    }
                    s32 table = file->intValue;
                    if (file->readInt() >= N_ANIM_SLOTS) {
                        file->parseError(0xF);
                    }
                    desc->materialTable[file->intValue] = table;
                    break;
                }
                case WDB_Tracks:
                    this->readBindings(file, &desc->bindings, &desc->bindingCount);
                    break;
                case WDB_Spin:
                    desc->flags |= 8;
                    desc->unk58 = file->readFloat();
                    desc->unk5C = file->readFloat();
                    break;
                case 0x42:
                    desc->flags |= 2;
                    break;
                default:
                    file->parseError(0);
                    break;
            }
        }
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
}

// Reads the placed objects of block BoundedEntity: the bounded entities (a bounding volume each).
void World::readBoundedEntities(GolFileParser* file) {
    this->boundedCount = file->beginArray();
    this->boundedDescs = new World_Object[this->boundedCount];
    memset(this->boundedDescs, 0, this->boundedCount * sizeof(World_Object));

    World_Object* desc = this->boundedDescs;
    for (u32 i = 0; i < this->boundedCount; desc++, i++) {
        file->expectToken(WDB_BoundedEntity);
        if (file->nextToken() != TOKEN_STRING) {
            file->pushedBack = 1;
            desc->name[0] = '\0';
        } else {
            strncpy(desc->name, (char*)file->stringValue, 8);
        }
        file->expectToken(TOKEN_OPEN_BRACE);
        desc->dir.x = 1.0f;
        desc->up.z = 1.0f;
        desc->materialTable[0] = -1;

        while (1) {
            u32 token = file->nextToken();
            if (token == TOKEN_CLOSE_BRACE) {
                break;
            }
            switch (token) {
                case WDB_BoundingVolume:
                    desc->resource[0] = file->readInt();
                    if ((u32)desc->resource[0] >= this->boundsCount && this->boundsCount != 0) {
                        file->parseError(0xF);
                    }
                    break;
                case WDB_Position:
                    desc->pos.x = file->readFloat();
                    desc->pos.y = file->readFloat();
                    desc->pos.z = file->readFloat();
                    break;
                case WDB_Orientation:
                    desc->dir.x = file->readFloat();
                    desc->dir.y = file->readFloat();
                    desc->dir.z = file->readFloat();
                    desc->up.x = file->readFloat();
                    desc->up.y = file->readFloat();
                    desc->up.z = file->readFloat();
                    break;
                case WDB_MaterialTable: {
                    u32 table = file->readInt();
                    if (table >= this->materialTableCount && this->materialTableCount != 0) {
                        file->parseError(0xF);
                    }
                    desc->materialTable[0] = table;
                    break;
                }
                default:
                    file->parseError(0);
                    break;
            }
        }
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
}

// Reads the billboards of block Billboard.
void World::readBillboards(GolFileParser* file) {
    this->billboardCount = file->beginArray();
    this->billboardDescs = new World_Billboard[this->billboardCount];
    memset(this->billboardDescs, 0, this->billboardCount * sizeof(World_Billboard));

    World_Billboard* desc = this->billboardDescs;
    for (u32 i = 0; i < this->billboardCount; desc++, i++) {
        file->expectToken(WDB_Billboard);
        file->expectToken(TOKEN_OPEN_BRACE);
        desc->radius = 1e37f;

        while (1) {
            s32 token = file->nextToken();
            if (token == TOKEN_CLOSE_BRACE) {
                break;
            }
            switch (token) {
                case WDB_MaterialTable:
                    desc->flags |= 4;
                    desc->frameTable = file->readInt();
                    desc->frame = file->readInt();
                    break;
                case WDB_Position:
                    desc->pos.x = file->readFloat();
                    desc->pos.y = file->readFloat();
                    desc->pos.z = file->readFloat();
                    break;
                case WDB_Axis:
                    desc->flags |= 2;
                    desc->axis.x = file->readFloat();
                    desc->axis.y = file->readFloat();
                    desc->axis.z = file->readFloat();
                    break;
                case WDB_Material:
                    file->nextToken();
                    strncpy((char*)&desc->material, (char*)file->stringValue, 8);
                    break;
                case WDB_Width:
                    desc->width = file->readFloat();
                    break;
                case WDB_Height:
                    desc->height = file->readFloat();
                    break;
                case WDB_Radius:
                    desc->radius = file->readFloat();
                    break;
                case WDB_Tracks:
                    desc->hasTrack = 1;
                    desc->maf = file->readInt();
                    desc->track = file->readInt();
                    break;
                default:
                    file->parseError(0);
                    break;
            }
        }
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
}

// Reads the cameras of block Camera.
void World::readCameras(GolFileParser* file) {
    this->cameraCount = file->beginArray();
    this->cameraDescs = new World_Camera[this->cameraCount];
    memset(this->cameraDescs, 0, this->cameraCount * sizeof(World_Camera));

    World_Camera* desc = this->cameraDescs;
    Vec3f lookAt;
    lookAt.x = 0.0f;
    lookAt.y = 0.0f;
    lookAt.z = 0.0f;
    f32 one = 1.0f;
    for (u32 i = 0; i < this->cameraCount; desc++, i++) {
        file->expectToken(WDB_Camera);
        if (file->nextToken() != TOKEN_STRING) {
            file->pushedBack = 1;
            desc->name[0] = '\0';
        } else {
            strncpy(desc->name, (char*)file->stringValue, 8);
        }
        file->expectToken(TOKEN_OPEN_BRACE);

        s32 hasLookAt = FALSE;
        desc->target = -1;
        desc->dir.x = one;
        desc->nearClip = one;
        desc->up.z = -1.0f;
        desc->farClip = 100.0f;
        desc->fov = 65.0f;

        while (1) {
            s32 token = file->nextToken();
            if (token == TOKEN_CLOSE_BRACE) {
                break;
            }
            switch (token) {
                case WDB_AnimEntity:
                    desc->target = file->readInt();
                    if ((u32)desc->target >= this->animEntityCount && this->animEntityCount != 0) {
                        file->parseError(0xF);
                    }
                    desc->targetNode = file->readInt();
                    break;
                case WDB_Anim: {
                    s32 type = file->nextToken();
                    if (type == TOKEN_STRING) {
                        desc->anim = -1;
                        strncpy(desc->animName, (char*)file->stringValue, 8);
                    } else {
                        if (type != TOKEN_INT) {
                            file->parseError(4);
                        }
                        s32 anim = file->intValue;
                        desc->animName[0] = '\0';
                        desc->anim = anim;
                    }
                    break;
                }
                case WDB_Position:
                    desc->pos.x = file->readFloat();
                    desc->pos.y = file->readFloat();
                    desc->pos.z = file->readFloat();
                    break;
                case WDB_LookAt:
                    hasLookAt = TRUE;
                    lookAt.x = file->readFloat();
                    lookAt.y = file->readFloat();
                    lookAt.z = file->readFloat();
                    break;
                case WDB_Orientation:
                    desc->dir.x = file->readFloat();
                    desc->dir.y = file->readFloat();
                    desc->dir.z = file->readFloat();
                    desc->up.x = -file->readFloat();
                    desc->up.y = -file->readFloat();
                    desc->up.z = -file->readFloat();
                    break;
                case WDB_Near:
                    desc->nearClip = file->readFloat();
                    break;
                case WDB_Far:
                    desc->farClip = file->readFloat();
                    break;
                case WDB_Fov:
                    desc->fov = file->readFloat();
                    break;
                default:
                    file->parseError(0);
                    break;
            }
        }
        if (hasLookAt) {
            desc->dir.x = lookAt.x - desc->pos.x;
            desc->dir.y = lookAt.y - desc->pos.y;
            desc->dir.z = lookAt.z - desc->pos.z;
        }
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
}

// Reads the ambient lights of block AmbientLight.
void World::readAmbientLights(GolFileParser* file) {
    this->ambientCount = file->beginArray();
    this->ambientDescs = new World_Light[this->ambientCount];
    memset(this->ambientDescs, 0, this->ambientCount * sizeof(World_Light));

    for (u32 i = 0; i < this->ambientCount; i++) {
        file->expectToken(WDB_AmbientLight);
        if (file->nextToken() != TOKEN_STRING) {
            file->pushedBack = 1;
        }
        file->expectToken(TOKEN_OPEN_BRACE);

        while (1) {
            s32 token = file->nextToken();
            if (token == TOKEN_CLOSE_BRACE) {
                break;
            }
            switch (token) {
                case WDB_Color:
                    this->ambientDescs[i].r = file->readInt();
                    this->ambientDescs[i].g = file->readInt();
                    this->ambientDescs[i].b = file->readInt();
                    this->ambientDescs[i].a = 0xFF;
                    break;
                default:
                    file->parseError(0);
                    break;
            }
        }
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
}

// Reads the directional lights of block DirectionalLight.
void World::readDirectionalLights(GolFileParser* file) {
    this->lightCount = file->beginArray();
    this->lightDescs = new World_Light[this->lightCount];
    memset(this->lightDescs, 0, this->lightCount * sizeof(World_Light));

    for (u32 i = 0; i < this->lightCount; i++) {
        file->expectToken(WDB_DirectionalLight);
        if (file->nextToken() != TOKEN_STRING) {
            file->pushedBack = 1;
        }
        file->expectToken(TOKEN_OPEN_BRACE);

        while (1) {
            s32 token = file->nextToken();
            if (token == TOKEN_CLOSE_BRACE) {
                break;
            }
            switch (token) {
                case WDB_Color:
                    this->lightDescs[i].r = file->readInt();
                    this->lightDescs[i].g = file->readInt();
                    this->lightDescs[i].b = file->readInt();
                    this->lightDescs[i].a = 0xFF;
                    break;
                case WDB_Direction:
                    this->lightDescs[i].dir.x = file->readFloat();
                    this->lightDescs[i].dir.y = file->readFloat();
                    this->lightDescs[i].dir.z = file->readFloat();
                    break;
                default:
                    file->parseError(0);
                    break;
            }
        }
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
}

// Allocates the objects the description places (heap gWorldHeapId).
void World::allocObjects() {
    Heap_PushId(gWorldHeapId);
    if (this->boundsCount != 0) {
        this->bounds = new GolBoundingVolume[this->boundsCount];
        if (this->bounds == NULL) {
            __assert("", NULL, 0, NULL);
        }
    }
    if (this->entityCount != 0) {
        this->entities = new GolModelEntity[this->entityCount];
        if (this->entities == NULL) {
            __assert("", NULL, 0, NULL);
        }
    }
    if (this->animEntityCount != 0) {
        this->animEntities = new GolAnimatedEntity[this->animEntityCount];
        if (this->animEntities == NULL) {
            __assert("", NULL, 0, NULL);
        }
    }
    if (this->unk58 != 0) {
        this->unkA0 = new GolBspModelEntity[this->unk58];
        if (this->unkA0 == NULL) {
            __assert("", NULL, 0, NULL);
        }
    }
    if (this->boundedCount != 0) {
        this->boundedEntities = new GolBoundedEntity[this->boundedCount];
        if (this->boundedEntities == NULL) {
            __assert("", NULL, 0, NULL);
        }
    }
    if (this->ambientCount != 0) {
        this->ambients = new PackedColor[this->ambientCount];
        if (this->ambients == NULL) {
            __assert("", NULL, 0, NULL);
        }
    }
    if (this->lightCount != 0) {
        this->lights = new Unk_801476D4[this->lightCount];
        if (this->lights == NULL) {
            __assert("", NULL, 0, NULL);
        }
    }
    Heap_PopId();
}

// Track `track` of a .maf resource.
static inline MaterialAnimTrack* mafTrack(MaterialAnim* maf, s32 track) {
    return &maf->tracks[track];
}

// The material table model slot `slot` of an entity draws with (GolModelEntity::getDrawModel).
static inline GolModelMaterialTable* slotTable(GolModelEntity* entity, s32 slot) {
    GolModelBase* model = entity->overrideAnim[slot];
    if (model == NULL) {
        model = entity->anim[slot];
    }
    return &model->materialTable;
}

// Replaces model slot `slot`'s material table (GolModelEntity::setOverrideModel).
static inline void setSlotTable(GolModelEntity* entity, GolModelMaterialTable* table, u32 slot) {
    if (slot == 0) {
        entity->overrideAnim[0] = (GolModelBase*)table;
    }
}

// Binds the .maf tracks a placed object names to the entity's material tables.
static inline void bindTracks(World* world, GolModelEntity* entity, World_Object* desc) {
    for (u32 i = 0; i < desc->bindingCount; i++) {
        World_Binding* b = &desc->bindings[i];
        if (b->maf < world->unk70) {
            MaterialAnimTrack* track = mafTrack(world->getMaf(b->maf), b->track);
            GolModelMaterialTable* table = slotTable(entity, b->slot);
            track->start(table, b->frame, 1);
        }
    }
}

// The material table a bounded entity draws with (GolBoundedEntity +0x68).
static inline GolModelMaterialTable*& boundedTable(GolBoundedEntity* entity) {
    return *(GolModelMaterialTable**)entity->pad68;
}

// Builds the objects from the description, once the resources are loaded: entities, animated
// entities, unk58 entities, bounding volumes, bounded entities, cameras and lights; named objects
// go into the name tables.
#ifdef NON_MATCHING
void World::build() {  // differs: register allocation (i and the radius pointer) and stack slots
    if (this->entityCount != 0) {
        f32 radius[N_ANIM_SLOTS];
        GolModelEntity* entity = this->entities;
        World_Object* desc = this->entityDescs;
        for (u32 i = 0; i < this->entityCount; i++, entity++, desc++) {
            if ((u32)desc->model[0] >= this->modelCount) {
                __assert("", NULL, 0, NULL);
            }
            for (u32 lod = 0; lod < N_ANIM_SLOTS && desc->model[lod] >= 0; lod++) {
                setLodDist(&radius[lod], desc->lodDist[lod]);
                if (desc->materialTable[lod] >= 0) {
                    if (desc->materialTable[lod] >= (s32)this->materialTableCount) {
                        __assert("", NULL, 0, NULL);
                    }
                    setSlotTable(entity, this->getMaterialTable(desc->materialTable[lod]), lod);
                } else {
                    setSlotTable(entity, NULL, lod);
                }
            }
            entity->setModel((GolModelBase*)this->getModel(desc->model[0]), radius[0]);
            entity->setPosition(&desc->pos);
            entity->setOrientation(&desc->dir, &desc->up);
            entity->halfExtent = -1.0f;
            entity->scale = desc->scale;
            if (desc->flags & 8) {
                entity->setYawSpeed(desc->unk58);
                entity->setPitchSpeed(desc->unk5C);
            }
            if (desc->flags & 2) {
                entity->flags |= 2;
            }
            if (desc->flags & 4) {
                entity->flags |= 4;
            }
            bindTracks(this, entity, desc);
            if (desc->name[0] != '\0') {
                if (this->entityNames.entries == NULL) {
                    this->entityNames.GolNameTable::init(this->entityCount);
                }
                this->entityNames.addName(desc->name, &this->entities[i]);
            }
        }
    }

    if (this->animEntityCount != 0) {
        f32 radius[N_ANIM_SLOTS];
        GolAnimatedEntity* entity = this->animEntities;
        World_Object* desc = this->animEntityDescs;
        for (u32 i = 0; i < this->animEntityCount; i++, entity++, desc++) {
            if ((u32)desc->model[0] >= this->modelCount && desc->model[0] >= 0) {
                __assert("", NULL, 0, NULL);
            }
            if ((u32)desc->resource[0] >= this->unk30) {
                __assert("", NULL, 0, NULL);
            }
            for (u32 lod = 0; lod < N_ANIM_SLOTS && desc->resource[lod] >= 0; lod++) {
                setLodDist(&radius[lod], desc->lodDist[lod]);
                if (desc->materialTable[lod] >= 0) {
                    if (desc->materialTable[lod] >= (s32)this->materialTableCount) {
                        __assert("", NULL, 0, NULL);
                    }
                    setSlotTable(entity, this->getMaterialTable(desc->materialTable[lod]), lod);
                } else {
                    setSlotTable(entity, NULL, lod);
                }
            }
            N64Skeleton* skeleton = this->getSkeleton(desc->resource[0]);
            GolAnimationTable* animSet = this->getAnimSet(desc->animSet[0]);
            if (desc->model[0] < 0) {
                entity->setup(skeleton, animSet, radius[0]);
            } else {
                entity->setupWithModel((GolModelBase*)this->getModel(desc->model[0]), skeleton, animSet, radius[0]);
            }
            entity->setPosition(&desc->pos);
            entity->setOrientation(&desc->dir, &desc->up);
            entity->halfExtent = -1.0f;
            entity->scale = desc->scale;
            if (desc->flags & 8) {
                entity->setYawSpeed(desc->unk58);
                entity->setPitchSpeed(desc->unk5C);
            }
            if (desc->animName[0] != '\0') {
                desc->anim = animSet->findAnimIndex(desc->animName);
            }
            if (desc->anim >= 0) {
                entity->setAnim(desc->anim);
                entity->flags |= 0x10000;
            } else {
                entity->flags &= ~0x10000;
            }
            if (desc->flags & 2) {
                entity->flags |= 2;
            }
            if (desc->flags & 4) {
                entity->flags |= 4;
            }
            bindTracks(this, entity, desc);
            if (desc->name[0] != '\0') {
                if (this->animEntityNames.entries == NULL) {
                    this->animEntityNames.GolNameTable::init(this->animEntityCount);
                }
                this->animEntityNames.addName(desc->name, &this->animEntities[i]);
            }
        }
    }

    if (this->unk58 != 0) {
        f32 radius[N_ANIM_SLOTS];
        GolBspModelEntity* entity = this->unkA0;
        World_Object* desc = this->unk5C;
        for (u32 i = 0; i < this->unk58; i++, entity++, desc++) {
            if ((u32)desc->model[0] >= this->modelCount) {
                __assert("", NULL, 0, NULL);
            }
            if ((u32)desc->resource[0] >= this->unk38) {
                __assert("", NULL, 0, NULL);
            }
            for (u32 lod = 0; lod < N_ANIM_SLOTS && desc->model[lod] >= 0; lod++) {
                setLodDist(&radius[lod], desc->lodDist[lod]);
                if (desc->materialTable[lod] >= 0) {
                    if (desc->materialTable[lod] >= (s32)this->materialTableCount) {
                        __assert("", NULL, 0, NULL);
                    }
                    setSlotTable(entity, this->getMaterialTable(desc->materialTable[lod]), lod);
                } else {
                    setSlotTable(entity, NULL, lod);
                }
            }
            entity->setModelTree((GolModelBase*)this->getModel(desc->model[0]), this->getBspTree(desc->resource[0]), radius[0]);
            entity->setPosition(&desc->pos);
            entity->setOrientation(&desc->dir, &desc->up);
            if (desc->flags & 8) {
                entity->setYawSpeed(desc->unk58);
                entity->setPitchSpeed(desc->unk5C);
            }
            if (desc->flags & 2) {
                entity->flags |= 2;
            }
            bindTracks(this, entity, desc);
            if (desc->name[0] != '\0') {
                if (this->unkA0Names.entries == NULL) {
                    this->unkA0Names.GolNameTable::init(this->unk58);
                }
                this->unkA0Names.addName(desc->name, &this->unkA0[i]);
            }
        }
    }

    if (this->boundsCount != 0) {
        for (u32 i = 0; i < this->boundsCount; i++) {
            char name[9];
            *(GolResourceName*)name = this->boundsNames[i];
            name[8] = '\0';
            this->bounds[i].load(this->device, name, this->useBinaryParser);
        }
    }

    if (this->boundedCount != 0) {
    for (u32 i = 0; i < this->boundedCount; i++) {
        if ((u32)this->boundedDescs[i].resource[0] >= this->boundsCount) {
            __assert("", NULL, 0, NULL);
        }
        if (this->boundedDescs[i].materialTable[0] >= 0) {
            if (this->boundedDescs[i].materialTable[0] >= (s32)this->materialTableCount) {
                __assert("", NULL, 0, NULL);
            }
            boundedTable(&this->boundedEntities[i]) = this->getMaterialTable(this->boundedDescs[i].materialTable[0]);
        } else {
            boundedTable(&this->boundedEntities[i]) = NULL;
        }
        this->boundedEntities[i].setVolume(&this->bounds[this->boundedDescs[i].resource[0]]);
        this->boundedEntities[i].setPosition(&this->boundedDescs[i].pos);
        this->boundedEntities[i].setOrientation(&this->boundedDescs[i].dir, &this->boundedDescs[i].up);
        if (this->boundedDescs[i].name[0] != '\0') {
            if (this->boundedNames.entries == NULL) {
                this->boundedNames.GolNameTable::init(this->boundedCount);
            }
            this->boundedNames.addName(this->boundedDescs[i].name, &this->boundedEntities[i]);
        }
    }
    }

    if (this->cameraCount != 0) {
        for (u32 i = 0; i < this->cameraCount; i++) {
            this->setUpCamera(i, this->getCamera(i));
        }
    }

    if (this->ambientCount != 0) {
        for (u32 i = 0; i < this->ambientCount; i++) {
            this->ambients[i].set(*(PackedColor*)&this->ambientDescs[i]);
        }
    }

    if (this->lightCount != 0) {
        for (u32 i = 0; i < this->lightCount; i++) {
            this->lights[i].color.set(*(PackedColor*)&this->lightDescs[i]);
            this->lights[i].setDirection(&this->lightDescs[i].dir);
        }
    }
}
#else
INCLUDE_ASM("src/seg3/world", build__5World);
#endif

static inline void setNearClip(GolCameraBase* camera, f32 value) {
    camera->nearClip = value;
    camera->flags |= 2;
}

static inline void setFarClip(GolCameraBase* camera, f32 value) {
    camera->farClip = value;
    camera->flags |= 2;
}

static inline void setFov(GolCameraBase* camera, f32 value) {
    camera->fov = value;
    camera->flags |= 2;
}

static inline void setPos(GolCameraBase* camera, f32* pos) {
    camera->node->setPosition(pos);
    camera->flags |= 1;
}

static inline void setOrientation(GolCameraBase* camera, f32* dir, f32* up) {
    camera->node->setForwardUp(dir, up);
    camera->flags |= 1;
}

// Sets camera i up from its description: clip planes, field of view, placement, the animated
// entity it follows (and that entity's first animation); a named camera goes into the name table.
#ifdef NON_MATCHING
void World::setUpCamera(u32 i, GolCameraBase* camera) {  // differs: the animation set is loaded into its saved register directly, not copied from $a0
    World_Camera* desc = &this->cameraDescs[i];
    setNearClip(camera, desc->nearClip);
    setFarClip(camera, desc->farClip);
    setFov(camera, desc->fov);
    ::setPos(camera, &desc->pos.x);
    ::setOrientation(camera, &desc->dir.x, &desc->up.x);
    if (desc->target >= 0) {
        GolAnimatedEntity* target = &this->animEntities[desc->target];
        camera->setTarget(target, desc->targetNode);
        if (desc->animName[0] != '\0') {
            desc->anim = target->animSet[0]->findAnimIndex(desc->animName);
        }
        if (desc->anim >= 0) {
            target->setAnim(desc->anim);
            target->flags |= 0x10000;
        } else {
            target->flags &= ~0x10000;
        }
    }
    if (desc->name[0] != '\0') {
        GolNameTable* names = &this->cameraNames;
        if (this->cameraNames.entries == NULL) {
            names->GolNameTable::init(this->cameraCount);
        }
        names->addName(desc->name, camera);
    }
}
#else
INCLUDE_ASM("src/seg3/world", setUpCamera__5WorldUlP13GolCameraBase);
#endif

// Advances the animations by `dt`: the .maf tracks, the entities, the animated entities and the
// cameras.
void World::update(s32 dt) {
    for (u32 i = 0; i < this->unk70; i++) {
        this->getMaf(i)->update(dt);
    }
    for (u32 i = 0; i < this->entityCount; i++) {
        this->entities[i].update(dt);
    }
    for (u32 i = 0; i < this->animEntityCount; i++) {
        this->animEntities[i].update(dt);
    }
    for (u32 i = 0; i < this->cameraCount; i++) {
        this->getCamera(i)->snapToTarget();
    }
}

// Mirrors the world in y: the objects, the models, the billboards, the animation sets and the
// .sdf skeletons.
#ifdef NON_MATCHING
void World::mirrorY() {  // differs: &pos is set up at the top, not before the billboard loop
    Vec3f pos;
    Vec3f* p = &pos;
    u32 i;

    for (i = 0; i < this->entityCount; i++) {
        this->entities[i].mirrorY();
    }
    for (i = 0; i < this->animEntityCount; i++) {
        this->animEntities[i].mirrorY();
    }
    for (i = 0; i < this->unk58; i++) {
        this->unkA0[i].mirrorWithTrees();
    }
    for (i = 0; i < this->boundedCount; i++) {
        this->boundedEntities[i].mirrorY();
    }
    for (i = 0; i < this->modelCount; i++) {
        GolModelBase_MirrorY(this->getModel(i));
    }
    for (i = 0; i < this->billboardCount; i++) {
        N64Billboard* billboard = this->getBillboard(i);
        billboard->getCenter(p);
        p->y = -p->y;
        billboard->setPosition(p);
    }
    for (i = 0; i < this->animSetCount; i++) {
        this->getAnimSet(i)->mirrorY();
    }
    for (i = 0; i < this->unk30; i++) {
        this->getSkeleton(i)->mirrorY();
    }
}
#else
INCLUDE_ASM("src/seg3/world", mirrorY__5World);
#endif
void World::setLoadTextureImages(s32 heap) {
    TextureSet_SetLoadImages(heap);
}

void World_SetHeapId(s32 heap) {
    gWorldHeapId = heap;
}

// Sets every camera's aspect ratio.
void World::setAspect(f32 aspect) {
    for (u32 i = 0; i < this->cameraCount; i++) {
        this->getCamera(i)->setAspect(aspect);
    }
}

// Draws the world: the unk58 entities, the animated entities, the entities and the billboards.
void World::draw() {
    if (this->unk58 != 0) {
        this->drawBspModels(this->device);
    }
    if (this->animEntityCount != 0) {
        this->drawAnimEntities(this->device);
    }
    if (this->entityCount != 0) {
        this->drawEntities(this->device);
    }
    if (this->billboardCount != 0) {
        this->drawBillboards(this->device);
    }
}

// Binds a billboard's .maf track to its frames.
void World::bindBillboardTrack(N64Billboard* billboard, World_Billboard* desc) {
    if (desc->hasTrack) {
        if (!(billboard->unk54 & 4)) {
            __assert("", NULL, 0, NULL);
        }
        if (desc->maf < this->unk70) {
            mafTrack(this->getMaf(desc->maf), desc->track)->start(billboard->GolBillboard::frames, desc->frame, 1);
        }
    }
}

#ifdef NON_MATCHING
void World::bindEntityTracks(GolModelEntity* entity, World_Object* desc) {  // differs: the slot's material table is computed before the track address
    bindTracks(this, entity, desc);
}
#else
INCLUDE_ASM("src/seg3/world", bindEntityTracks__5WorldP14GolModelEntityP12World_Object);
#endif

// Reads a placed object's track bindings (Tracks).
void World::readBindings(GolFileParser* file, World_Binding** bindings, u32* count) {
    u32 n = file->beginArray();
    *count = n;
    World_Binding* b = new World_Binding[n];
    *bindings = b;
    for (u32 i = 0; i < n; i++) {
        b[i].maf = file->readInt();
        b[i].track = file->readInt();
        b[i].frame = file->readInt();
        b[i].slot = file->readInt();
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
}

// The name lists: .maf resources (Mafs), bounding volumes (BoundingVolume), .bdf (BspTrees),
// .sdf (Skeleton), material tables (MaterialTable), models (Model), animation sets (AnimSets),
// material sets (MaterialSets), textures (Textures).
void World::readMafNames(GolFileParser* file) {
    this->unk70 = file->beginArray();
    this->unk74 = new GolResourceName[this->unk70];
    for (u32 i = 0; i < this->unk70; i++) {
        file->nextToken();
        char* name = (char*)&this->unk74[i];
        strncpy(name, (char*)file->stringValue, 8);
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
}

void World::readBoundsNames(GolFileParser* file) {
    this->boundsCount = file->beginArray();
    this->boundsNames = new GolResourceName[this->boundsCount];
    for (u32 i = 0; i < this->boundsCount; i++) {
        file->nextToken();
        char* name = (char*)&this->boundsNames[i];
        strncpy(name, (char*)file->stringValue, 8);
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
}

void World::readBspTreeNames(GolFileParser* file) {
    this->unk38 = file->beginArray();
    this->unk3C = new GolResourceName[this->unk38];
    for (u32 i = 0; i < this->unk38; i++) {
        file->nextToken();
        char* name = (char*)&this->unk3C[i];
        strncpy(name, (char*)file->stringValue, 8);
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
}

void World::readSkeletonNames(GolFileParser* file) {
    this->unk30 = file->beginArray();
    this->unk34 = new GolResourceName[this->unk30];
    for (u32 i = 0; i < this->unk30; i++) {
        file->nextToken();
        char* name = (char*)&this->unk34[i];
        strncpy(name, (char*)file->stringValue, 8);
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
}

void World::readMaterialTableNames(GolFileParser* file) {
    this->materialTableCount = file->beginArray();
    this->materialTableNames = new GolResourceName[this->materialTableCount];
    for (u32 i = 0; i < this->materialTableCount; i++) {
        file->nextToken();
        char* name = (char*)&this->materialTableNames[i];
        strncpy(name, (char*)file->stringValue, 8);
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
}

void World::readModelNames(GolFileParser* file) {
    this->modelCount = file->beginArray();
    this->modelNames = new GolResourceName[this->modelCount];
    for (u32 i = 0; i < this->modelCount; i++) {
        file->nextToken();
        char* name = (char*)&this->modelNames[i];
        strncpy(name, (char*)file->stringValue, 8);
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
}

void World::readAnimSetNames(GolFileParser* file) {
    this->animSetCount = file->beginArray();
    this->animSetNames = new GolResourceName[this->animSetCount];
    for (u32 i = 0; i < this->animSetCount; i++) {
        file->nextToken();
        char* name = (char*)&this->animSetNames[i];
        strncpy(name, (char*)file->stringValue, 8);
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
}

void World::readMaterialSetNames(GolFileParser* file) {
    this->materialSetCount = file->beginArray();
    this->materialSetNames = new GolResourceName[this->materialSetCount];
    for (u32 i = 0; i < this->materialSetCount; i++) {
        file->nextToken();
        char* name = (char*)&this->materialSetNames[i];
        strncpy(name, (char*)file->stringValue, 8);
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
}

void World::readTextureNames(GolFileParser* file) {
    this->textureCount = file->beginArray();
    this->textureNames = new GolResourceName[this->textureCount];
    for (u32 i = 0; i < this->textureCount; i++) {
        file->nextToken();
        char* name = (char*)&this->textureNames[i];
        strncpy(name, (char*)file->stringValue, 8);
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
}

World::~World() {
    this->World::release();
}

