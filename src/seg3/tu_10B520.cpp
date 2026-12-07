#include "common.h"
#pragma implementation "unk_8012CF40.h"
#include "types/unk_8012CF40.h"
#include "types/gol_file_parser.h"
#include "types/gol_bin_parser.h"
#include "types/gol_bounding_volume.h"
#include "types/gol_bounded_entity.h"
#include "types/gol_camera_base.h"
#include "types/camera/n64_camera.h"
#include "types/unk_80001820.h"
#include "types/unk_80000FA0.h"
#include "types/unk_800BCEE0.h"
#include "types/unk_800BD420.h"
#include "types/unk_8012D0D0.h"
#include "types/unk_801476D4.h"
#include "types/unk_80147E30.h"
#include "types/scene/unk_80003140.h"
#include "types/scene/unk_800031C0.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_7FE0.h"
#include "types/unk_80002C58.h"
#include "src/main/tu_23450.h"
#include "src/main/tu_29290.h"
#include "src/seg3/tu_10B520.h"

// Getters and the constructor, emitted (in reverse order) after the vtables.

inline s32 Unk_8012CF40::func_801476A4() {
    return this->device != NULL;
}

inline u32 Unk_8012CF40::func_80147698() {
    return this->textureCount;
}

inline u32 Unk_8012CF40::func_8014768C() {
    return this->materialSetCount;
}

inline u32 Unk_8012CF40::func_80147680() {
    return this->animSetCount;
}

inline u32 Unk_8012CF40::func_80147674() {
    return this->modelCount;
}

inline u32 Unk_8012CF40::func_80147668() {
    return this->materialTableCount;
}

inline u32 Unk_8012CF40::func_8014765C() {
    return this->unk30;
}

inline u32 Unk_8012CF40::func_80147650() {
    return this->unk38;
}

inline u32 Unk_8012CF40::func_80147644() {
    return this->entityCount;
}

inline u32 Unk_8012CF40::func_80147638() {
    return this->animEntityCount;
}

inline u32 Unk_8012CF40::func_8014762C() {
    return this->unk58;
}

inline u32 Unk_8012CF40::func_80147620() {
    return this->boundedCount;
}

inline u32 Unk_8012CF40::func_80147614() {
    return this->billboardCount;
}

inline u32 Unk_8012CF40::func_80147608() {
    return this->unk70;
}

inline u32 Unk_8012CF40::func_801475FC() {
    return this->cameraCount;
}

inline u32 Unk_8012CF40::func_801475F0() {
    return this->ambientCount;
}

inline u32 Unk_8012CF40::func_801475E4() {
    return this->lightCount;
}

inline GolBoundingVolume* Unk_8012CF40::func_801475C4(u32 i) {
    return &this->bounds[i];
}

inline GolModelEntity* Unk_8012CF40::func_801475AC(u32 i) {
    return &this->entities[i];
}

inline Unk_80001820* Unk_8012CF40::func_8014758C(u32 i) {
    return &this->animEntities[i];
}

inline Unk_800316E4* Unk_8012CF40::func_80147574(u32 i) {
    return &this->unkA0[i];
}

inline GolBoundedEntity* Unk_8012CF40::func_8014755C(u32 i) {
    return &this->boundedEntities[i];
}

inline GolModelEntity* Unk_8012CF40::func_80147528(const char* name) {
    GolNameTable* names = &this->entityNames;
    GolModelEntity* r;
    if (names->entries != NULL) {
        r = (GolModelEntity*)names->findByName(name);
    } else {
        r = NULL;
    }
    return r;
}

inline Unk_80001820* Unk_8012CF40::func_801474F4(const char* name) {
    GolNameTable* names = &this->animEntityNames;
    Unk_80001820* r;
    if (names->entries != NULL) {
        r = (Unk_80001820*)names->findByName(name);
    } else {
        r = NULL;
    }
    return r;
}

inline Unk_800316E4* Unk_8012CF40::func_801474C0(const char* name) {
    GolNameTable* names = &this->unkA0Names;
    Unk_800316E4* r;
    if (names->entries != NULL) {
        r = (Unk_800316E4*)names->findByName(name);
    } else {
        r = NULL;
    }
    return r;
}

inline GolBoundedEntity* Unk_8012CF40::func_8014748C(const char* name) {
    GolNameTable* names = &this->boundedNames;
    GolBoundedEntity* r;
    if (names->entries != NULL) {
        r = (GolBoundedEntity*)names->findByName(name);
    } else {
        r = NULL;
    }
    return r;
}

inline GolCameraBase* Unk_8012CF40::func_80147458(const char* name) {
    GolNameTable* names = &this->cameraNames;
    GolCameraBase* r;
    if (names->entries != NULL) {
        r = (GolCameraBase*)names->findByName(name);
    } else {
        r = NULL;
    }
    return r;
}

inline Unk_801215CC* Unk_8012CF40::func_80147448(u32 i) {
    return &this->ambients[i];
}

inline Unk_801476D4* Unk_8012CF40::func_80147438(u32 i) {
    return &this->lights[i];
}

inline void Unk_8012CF40::func_8014740C(u32 i, char* out) {
    strncpy(out, (const char*)&this->unk74[i], 8);
}

inline void Unk_8012CF40::func_801473B4(u32 i, Unk_8012CF40_Object* out) {
    *out = this->entityDescs[i];
}

// Included here: the text parser's implicit destructor is emitted between these getters and the
// constructor.
#include "types/unk_800400C0.h"

inline Unk_8012CF40::Unk_8012CF40() {
    this->func_8014727C();
}

// Clears the description and the object arrays.
inline void Unk_8012CF40::func_8014727C() {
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
void Unk_8012CF40::vfunc6(GolRenderDevice* dev, const char* name, s32 useBinaryParser, f32 arg) {
    if (this->device != NULL) {
        this->vfunc7();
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
        file = new Unk_80001910();
        if (!file)
            __assert("", NULL, 0, NULL);
    }

    file->selectDriver(name);
    this->useBinaryParser = useBinaryParser;

    s32 token;
    while ((token = file->nextToken()) != 0) {
        switch (token) {
            case 0x27:
                this->func_80147150(file);
                break;
            case 0x28:
                this->func_801470B0(file);
                break;
            case 0x29:
                this->func_80147010(file);
                break;
            case 0x2A:
                this->func_80146F70(file);
                break;
            case 0x2B:
                this->func_80146ED0(file);
                break;
            case 0x2C:
                this->func_80146E30(file);
                break;
            case 0x2D:
                this->func_80146D90(file);
                break;
            case 0x40:
                this->func_80146CF0(file);
                break;
            case 0x2E:
                this->func_801439C4(file);
                break;
            case 0x2F:
                this->func_80143E14(file);
                break;
            case 0x30:
                this->func_8014434C(file);
                break;
            case 0x41:
                this->func_8014470C(file);
                break;
            case 0x37:
                this->func_801449A4(file);
                break;
            case 0x3D:
                this->func_80146C50(file);
                break;
            case 0x43:
                this->func_80144BEC(file);
                break;
            case 0x48:
                this->func_80144FA0(file);
                break;
            case 0x49:
                this->func_80145110(file);
                break;
        }
    }

    file->close();
    this->vfunc3();
    this->vfunc2();
    this->vfunc4();
    this->func_801455C8();
    this->vfunc1();
    delete file;
}

// Frees the description: name tables and placed-object blocks.
void Unk_8012CF40::vfunc1() {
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
void Unk_8012CF40::vfunc7() {
    this->vfunc1();
    if (this->unk74 != NULL) {
        delete[] this->unk74;
        this->unk74 = NULL;
    }
    this->cameraNames.vfunc3();
    this->entityNames.vfunc3();
    this->animEntityNames.vfunc3();
    this->unkA0Names.vfunc3();
    this->boundedNames.vfunc3();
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
    this->func_8014727C();
}

// Stores a placed object's distance for model slot 0, squared (unlimited stays unlimited).
static inline void setLodDist(f32* out, f32 dist) {
    if (dist >= 1e37f) {
        *out = 1e37f;
    } else {
        *out = dist * dist;
    }
}

// Reads the placed objects of block 0x2E: the entities.
void Unk_8012CF40::func_801439C4(GolFileParser* file) {
    this->entityCount = file->beginArray();
    this->entityDescs = new Unk_8012CF40_Object[this->entityCount];
    memset(this->entityDescs, 0, this->entityCount * sizeof(Unk_8012CF40_Object));

    Unk_8012CF40_Object* desc = this->entityDescs;
    for (u32 i = 0; i < this->entityCount; desc++, i++) {
        file->expectToken(0x2E);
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
                case 0x2A:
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
                case 0x31:
                    desc->pos.x = file->readFloat();
                    desc->pos.y = file->readFloat();
                    desc->pos.z = file->readFloat();
                    break;
                case 0x32:
                    desc->dir.x = file->readFloat();
                    desc->dir.y = file->readFloat();
                    desc->dir.z = file->readFloat();
                    desc->up.x = file->readFloat();
                    desc->up.y = file->readFloat();
                    desc->up.z = file->readFloat();
                    break;
                case 0x2B: {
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
                case 0x36:
                    desc->scale = file->readFloat();
                    break;
                case 0x3E:
                    this->func_80146B94(file, &desc->bindings, &desc->bindingCount);
                    break;
                case 0x3F:
                    desc->flags |= 8;
                    desc->unk58 = file->readFloat();
                    desc->unk5C = file->readFloat();
                    break;
                case 0x42:
                    desc->flags |= 2;
                    break;
                case 0x4C:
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

// Reads the placed objects of block 0x2F: the animated entities.
void Unk_8012CF40::func_80143E14(GolFileParser* file) {
    this->animEntityCount = file->beginArray();
    this->animEntityDescs = new Unk_8012CF40_Object[this->animEntityCount];
    memset(this->animEntityDescs, 0, this->animEntityCount * sizeof(Unk_8012CF40_Object));

    Unk_8012CF40_Object* desc = this->animEntityDescs;
    for (u32 i = 0; i < this->animEntityCount; desc++, i++) {
        file->expectToken(0x2F);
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
                case 0x33:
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
                case 0x2C:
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
                case 0x31:
                    desc->pos.x = file->readFloat();
                    desc->pos.y = file->readFloat();
                    desc->pos.z = file->readFloat();
                    break;
                case 0x32:
                    desc->dir.x = file->readFloat();
                    desc->dir.y = file->readFloat();
                    desc->dir.z = file->readFloat();
                    desc->up.x = file->readFloat();
                    desc->up.y = file->readFloat();
                    desc->up.z = file->readFloat();
                    break;
                case 0x2B: {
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
                case 0x35: {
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
                case 0x36:
                    desc->scale = file->readFloat();
                    break;
                case 0x3E:
                    this->func_80146B94(file, &desc->bindings, &desc->bindingCount);
                    break;
                case 0x3F:
                    desc->flags |= 8;
                    desc->unk58 = file->readFloat();
                    desc->unk5C = file->readFloat();
                    break;
                case 0x42:
                    desc->flags |= 2;
                    break;
                case 0x4C:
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

// Reads the placed objects of block 0x30: the unk58 entities (a model and a .bdf tree).
void Unk_8012CF40::func_8014434C(GolFileParser* file) {
    this->unk58 = file->beginArray();
    this->unk5C = new Unk_8012CF40_Object[this->unk58];
    memset(this->unk5C, 0, this->unk58 * sizeof(Unk_8012CF40_Object));

    Unk_8012CF40_Object* desc = this->unk5C;
    for (u32 i = 0; i < this->unk58; desc++, i++) {
        file->expectToken(0x30);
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
                case 0x34:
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
                case 0x31:
                    desc->pos.x = file->readFloat();
                    desc->pos.y = file->readFloat();
                    desc->pos.z = file->readFloat();
                    break;
                case 0x32:
                    desc->dir.x = file->readFloat();
                    desc->dir.y = file->readFloat();
                    desc->dir.z = file->readFloat();
                    desc->up.x = file->readFloat();
                    desc->up.y = file->readFloat();
                    desc->up.z = file->readFloat();
                    break;
                case 0x2B: {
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
                case 0x3E:
                    this->func_80146B94(file, &desc->bindings, &desc->bindingCount);
                    break;
                case 0x3F:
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

// Reads the placed objects of block 0x41: the bounded entities (a bounding volume each).
void Unk_8012CF40::func_8014470C(GolFileParser* file) {
    this->boundedCount = file->beginArray();
    this->boundedDescs = new Unk_8012CF40_Object[this->boundedCount];
    memset(this->boundedDescs, 0, this->boundedCount * sizeof(Unk_8012CF40_Object));

    Unk_8012CF40_Object* desc = this->boundedDescs;
    for (u32 i = 0; i < this->boundedCount; desc++, i++) {
        file->expectToken(0x41);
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
                case 0x40:
                    desc->resource[0] = file->readInt();
                    if ((u32)desc->resource[0] >= this->boundsCount && this->boundsCount != 0) {
                        file->parseError(0xF);
                    }
                    break;
                case 0x31:
                    desc->pos.x = file->readFloat();
                    desc->pos.y = file->readFloat();
                    desc->pos.z = file->readFloat();
                    break;
                case 0x32:
                    desc->dir.x = file->readFloat();
                    desc->dir.y = file->readFloat();
                    desc->dir.z = file->readFloat();
                    desc->up.x = file->readFloat();
                    desc->up.y = file->readFloat();
                    desc->up.z = file->readFloat();
                    break;
                case 0x2B: {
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

// Reads the billboards of block 0x37.
void Unk_8012CF40::func_801449A4(GolFileParser* file) {
    this->billboardCount = file->beginArray();
    this->billboardDescs = new Unk_8012CF40_Billboard[this->billboardCount];
    memset(this->billboardDescs, 0, this->billboardCount * sizeof(Unk_8012CF40_Billboard));

    Unk_8012CF40_Billboard* desc = this->billboardDescs;
    for (u32 i = 0; i < this->billboardCount; desc++, i++) {
        file->expectToken(0x37);
        file->expectToken(TOKEN_OPEN_BRACE);
        desc->radius = 1e37f;

        while (1) {
            s32 token = file->nextToken();
            if (token == TOKEN_CLOSE_BRACE) {
                break;
            }
            switch (token) {
                case 0x2B:
                    desc->flags |= 4;
                    desc->frameTable = file->readInt();
                    desc->frame = file->readInt();
                    break;
                case 0x31:
                    desc->pos.x = file->readFloat();
                    desc->pos.y = file->readFloat();
                    desc->pos.z = file->readFloat();
                    break;
                case 0x38:
                    desc->flags |= 2;
                    desc->axis.x = file->readFloat();
                    desc->axis.y = file->readFloat();
                    desc->axis.z = file->readFloat();
                    break;
                case 0x39:
                    file->nextToken();
                    strncpy((char*)&desc->material, (char*)file->stringValue, 8);
                    break;
                case 0x3A:
                    desc->width = file->readFloat();
                    break;
                case 0x3B:
                    desc->height = file->readFloat();
                    break;
                case 0x3C:
                    desc->radius = file->readFloat();
                    break;
                case 0x3E:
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

// Reads the cameras of block 0x43.
void Unk_8012CF40::func_80144BEC(GolFileParser* file) {
    this->cameraCount = file->beginArray();
    this->cameraDescs = new Unk_8012CF40_Camera[this->cameraCount];
    memset(this->cameraDescs, 0, this->cameraCount * sizeof(Unk_8012CF40_Camera));

    Unk_8012CF40_Camera* desc = this->cameraDescs;
    Vec3f lookAt;
    lookAt.x = 0.0f;
    lookAt.y = 0.0f;
    lookAt.z = 0.0f;
    f32 one = 1.0f;
    for (u32 i = 0; i < this->cameraCount; desc++, i++) {
        file->expectToken(0x43);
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
                case 0x2F:
                    desc->target = file->readInt();
                    if ((u32)desc->target >= this->animEntityCount && this->animEntityCount != 0) {
                        file->parseError(0xF);
                    }
                    desc->targetNode = file->readInt();
                    break;
                case 0x35: {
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
                case 0x31:
                    desc->pos.x = file->readFloat();
                    desc->pos.y = file->readFloat();
                    desc->pos.z = file->readFloat();
                    break;
                case 0x44:
                    hasLookAt = TRUE;
                    lookAt.x = file->readFloat();
                    lookAt.y = file->readFloat();
                    lookAt.z = file->readFloat();
                    break;
                case 0x32:
                    desc->dir.x = file->readFloat();
                    desc->dir.y = file->readFloat();
                    desc->dir.z = file->readFloat();
                    desc->up.x = -file->readFloat();
                    desc->up.y = -file->readFloat();
                    desc->up.z = -file->readFloat();
                    break;
                case 0x45:
                    desc->nearClip = file->readFloat();
                    break;
                case 0x46:
                    desc->farClip = file->readFloat();
                    break;
                case 0x47:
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

// Reads the ambient lights of block 0x48.
void Unk_8012CF40::func_80144FA0(GolFileParser* file) {
    this->ambientCount = file->beginArray();
    this->ambientDescs = new Unk_8012CF40_Light[this->ambientCount];
    memset(this->ambientDescs, 0, this->ambientCount * sizeof(Unk_8012CF40_Light));

    for (u32 i = 0; i < this->ambientCount; i++) {
        file->expectToken(0x48);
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
                case 0x4A:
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

// Reads the directional lights of block 0x49.
void Unk_8012CF40::func_80145110(GolFileParser* file) {
    this->lightCount = file->beginArray();
    this->lightDescs = new Unk_8012CF40_Light[this->lightCount];
    memset(this->lightDescs, 0, this->lightCount * sizeof(Unk_8012CF40_Light));

    for (u32 i = 0; i < this->lightCount; i++) {
        file->expectToken(0x49);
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
                case 0x4A:
                    this->lightDescs[i].r = file->readInt();
                    this->lightDescs[i].g = file->readInt();
                    this->lightDescs[i].b = file->readInt();
                    this->lightDescs[i].a = 0xFF;
                    break;
                case 0x4B:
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

// Allocates the objects the description places (heap D_80148350).
void Unk_8012CF40::vfunc2() {
    func_8004B3BC(D_80148350);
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
        this->animEntities = new Unk_80001820[this->animEntityCount];
        if (this->animEntities == NULL) {
            __assert("", NULL, 0, NULL);
        }
    }
    if (this->unk58 != 0) {
        this->unkA0 = new Unk_800316E4[this->unk58];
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
        this->ambients = new Unk_801215CC[this->ambientCount];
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
    func_8004B390();
}

// Track `track` of a .maf resource.
static inline Unk_80147E30* mafTrack(Unk_8012D0D0* maf, s32 track) {
    return &((Unk_80147E30*)maf->unk0[2])[track];
}

// The material table model slot `slot` of an entity draws with (GolModelEntity::func_80024A50).
static inline GolModelMaterialTable* slotTable(GolModelEntity* entity, s32 slot) {
    GolModelBase* model = entity->overrideAnim[slot];
    if (model == NULL) {
        model = entity->anim[slot];
    }
    return &model->materialTable;
}

// Replaces model slot `slot`'s material table (GolModelEntity::func_80024A2C).
static inline void setSlotTable(GolModelEntity* entity, GolModelMaterialTable* table, u32 slot) {
    if (slot == 0) {
        entity->overrideAnim[0] = (GolModelBase*)table;
    }
}

// Binds the .maf tracks a placed object names to the entity's material tables.
static inline void bindTracks(Unk_8012CF40* world, GolModelEntity* entity, Unk_8012CF40_Object* desc) {
    for (u32 i = 0; i < desc->bindingCount; i++) {
        Unk_8012CF40_Binding* b = &desc->bindings[i];
        if (b->maf < world->unk70) {
            Unk_80147E30* track = mafTrack(world->vfunc20(b->maf), b->track);
            GolModelMaterialTable* table = slotTable(entity, b->slot);
            track->func_80148024(table, b->frame, 1);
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
void Unk_8012CF40::func_801455C8() {  // differs: register allocation (i and the radius pointer) and stack slots
    if (this->entityCount != 0) {
        f32 radius[N_ANIM_SLOTS];
        GolModelEntity* entity = this->entities;
        Unk_8012CF40_Object* desc = this->entityDescs;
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
                    setSlotTable(entity, this->vfunc16(desc->materialTable[lod]), lod);
                } else {
                    setSlotTable(entity, NULL, lod);
                }
            }
            entity->vfunc21((GolModelBase*)this->vfunc15(desc->model[0]), radius[0]);
            entity->vfunc3(&desc->pos);
            entity->vfunc16(&desc->dir, &desc->up);
            entity->halfExtent = -1.0f;
            entity->scale = desc->scale;
            if (desc->flags & 8) {
                entity->func_80023ED4(desc->unk58);
                entity->func_80023EA8(desc->unk5C);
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
                    this->entityNames.GolNameTable::vfunc2(this->entityCount);
                }
                this->entityNames.addName(desc->name, &this->entities[i]);
            }
        }
    }

    if (this->animEntityCount != 0) {
        f32 radius[N_ANIM_SLOTS];
        Unk_80001820* entity = this->animEntities;
        Unk_8012CF40_Object* desc = this->animEntityDescs;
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
                    setSlotTable(entity, this->vfunc16(desc->materialTable[lod]), lod);
                } else {
                    setSlotTable(entity, NULL, lod);
                }
            }
            Unk_80003140* skeleton = this->vfunc17(desc->resource[0]);
            Unk_80000FA0* animSet = this->vfunc14(desc->animSet[0]);
            if (desc->model[0] < 0) {
                entity->func_8001FFC8(skeleton, animSet, radius[0]);
            } else {
                entity->func_80020004((GolModelBase*)this->vfunc15(desc->model[0]), skeleton, animSet, radius[0]);
            }
            entity->vfunc3(&desc->pos);
            entity->vfunc16(&desc->dir, &desc->up);
            entity->halfExtent = -1.0f;
            entity->scale = desc->scale;
            if (desc->flags & 8) {
                entity->func_80023ED4(desc->unk58);
                entity->func_80023EA8(desc->unk5C);
            }
            if (desc->animName[0] != '\0') {
                desc->anim = animSet->func_800117D8(desc->animName);
            }
            if (desc->anim >= 0) {
                entity->func_8001FEB8(desc->anim);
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
                    this->animEntityNames.GolNameTable::vfunc2(this->animEntityCount);
                }
                this->animEntityNames.addName(desc->name, &this->animEntities[i]);
            }
        }
    }

    if (this->unk58 != 0) {
        f32 radius[N_ANIM_SLOTS];
        Unk_800316E4* entity = this->unkA0;
        Unk_8012CF40_Object* desc = this->unk5C;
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
                    setSlotTable(entity, this->vfunc16(desc->materialTable[lod]), lod);
                } else {
                    setSlotTable(entity, NULL, lod);
                }
            }
            entity->vfunc25((GolModelBase*)this->vfunc15(desc->model[0]), this->vfunc18(desc->resource[0]), radius[0]);
            entity->vfunc3(&desc->pos);
            entity->vfunc16(&desc->dir, &desc->up);
            if (desc->flags & 8) {
                entity->func_80023ED4(desc->unk58);
                entity->func_80023EA8(desc->unk5C);
            }
            if (desc->flags & 2) {
                entity->flags |= 2;
            }
            bindTracks(this, entity, desc);
            if (desc->name[0] != '\0') {
                if (this->unkA0Names.entries == NULL) {
                    this->unkA0Names.GolNameTable::vfunc2(this->unk58);
                }
                this->unkA0Names.addName(desc->name, &this->unkA0[i]);
            }
        }
    }

    if (this->boundsCount != 0) {
        for (u32 i = 0; i < this->boundsCount; i++) {
            char name[9];
            *(GolTexture_Track*)name = this->boundsNames[i];
            name[8] = '\0';
            this->bounds[i].vfunc2(this->device, name, this->useBinaryParser);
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
            boundedTable(&this->boundedEntities[i]) = this->vfunc16(this->boundedDescs[i].materialTable[0]);
        } else {
            boundedTable(&this->boundedEntities[i]) = NULL;
        }
        this->boundedEntities[i].func_8011F124(&this->bounds[this->boundedDescs[i].resource[0]]);
        this->boundedEntities[i].vfunc3(&this->boundedDescs[i].pos);
        this->boundedEntities[i].vfunc16(&this->boundedDescs[i].dir, &this->boundedDescs[i].up);
        if (this->boundedDescs[i].name[0] != '\0') {
            if (this->boundedNames.entries == NULL) {
                this->boundedNames.GolNameTable::vfunc2(this->boundedCount);
            }
            this->boundedNames.addName(this->boundedDescs[i].name, &this->boundedEntities[i]);
        }
    }
    }

    if (this->cameraCount != 0) {
        for (u32 i = 0; i < this->cameraCount; i++) {
            this->func_80146388(i, this->vfunc21(i));
        }
    }

    if (this->ambientCount != 0) {
        for (u32 i = 0; i < this->ambientCount; i++) {
            this->ambients[i].func_801215B0(*(Unk_801215CC*)&this->ambientDescs[i]);
        }
    }

    if (this->lightCount != 0) {
        for (u32 i = 0; i < this->lightCount; i++) {
            this->lights[i].func_801215B0(*(Unk_801215CC*)&this->lightDescs[i]);
            this->lights[i].func_801476B0(&this->lightDescs[i].dir);
        }
    }
}
#else
INCLUDE_ASM("src/seg3/tu_10B520", func_801455C8);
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
    camera->node->vfunc18(pos);
    camera->flags |= 1;
}

static inline void setOrientation(GolCameraBase* camera, f32* dir, f32* up) {
    camera->node->vfunc10(dir, up);
    camera->flags |= 1;
}

// The animation set of an animated entity's model slot 0.
static inline Unk_80000FA0* animSetOf(Unk_80001820* entity) {
    return entity->animSet[0];
}

// Sets camera i up from its description: clip planes, field of view, placement, the animated
// entity it follows (and that entity's first animation); a named camera goes into the name table.
#ifdef NON_MATCHING
void Unk_8012CF40::func_80146388(u32 i, GolCameraBase* camera) {  // differs: the animation set is loaded into its saved register directly, not copied from $a0
    Unk_8012CF40_Camera* desc = &this->cameraDescs[i];
    setNearClip(camera, desc->nearClip);
    setFarClip(camera, desc->farClip);
    setFov(camera, desc->fov);
    setPos(camera, &desc->pos.x);
    setOrientation(camera, &desc->dir.x, &desc->up.x);
    if (desc->target >= 0) {
        Unk_80001820* target = &this->animEntities[desc->target];
        camera->func_80014E4C(target, desc->targetNode);
        if (desc->animName[0] != '\0') {
            desc->anim = target->animSet[0]->func_800117D8(desc->animName);
        }
        if (desc->anim >= 0) {
            target->func_8001FEB8(desc->anim);
            target->flags |= 0x10000;
        } else {
            target->flags &= ~0x10000;
        }
    }
    if (desc->name[0] != '\0') {
        GolNameTable* names = &this->cameraNames;
        if (this->cameraNames.entries == NULL) {
            names->GolNameTable::vfunc2(this->cameraCount);
        }
        names->addName(desc->name, camera);
    }
}
#else
INCLUDE_ASM("src/seg3/tu_10B520", func_80146388);
#endif

// Advances the animations by `dt`: the .maf tracks, the entities, the animated entities and the
// cameras.
void Unk_8012CF40::func_80146554(s32 dt) {
    for (u32 i = 0; i < this->unk70; i++) {
        this->vfunc20(i)->func_80147C70(dt);
    }
    for (u32 i = 0; i < this->entityCount; i++) {
        this->entities[i].vfunc4(dt);
    }
    for (u32 i = 0; i < this->animEntityCount; i++) {
        this->animEntities[i].vfunc4(dt);
    }
    for (u32 i = 0; i < this->cameraCount; i++) {
        this->vfunc21(i)->func_80014BF0();
    }
}

// Mirrors the world in y: the objects, the models, the billboards, the animation sets and the
// .sdf skeletons.
#ifdef NON_MATCHING
void Unk_8012CF40::func_8014669C() {  // differs: &pos is set up at the top, not before the billboard loop
    Vec3f pos;
    Vec3f* p = &pos;
    u32 i;

    for (i = 0; i < this->entityCount; i++) {
        this->entities[i].func_8002205C();
    }
    for (i = 0; i < this->animEntityCount; i++) {
        this->animEntities[i].func_8002205C();
    }
    for (i = 0; i < this->unk58; i++) {
        this->unkA0[i].func_8011D550();
    }
    for (i = 0; i < this->boundedCount; i++) {
        this->boundedEntities[i].func_8002205C();
    }
    for (i = 0; i < this->modelCount; i++) {
        func_80023638(this->vfunc15(i));
    }
    for (i = 0; i < this->billboardCount; i++) {
        Unk_800031C0* billboard = this->vfunc19(i);
        billboard->func_80122414(p);
        p->y = -p->y;
        billboard->vfunc3(p);
    }
    for (i = 0; i < this->animSetCount; i++) {
        this->vfunc14(i)->func_800113CC();
    }
    for (i = 0; i < this->unk30; i++) {
        this->vfunc17(i)->func_80124D58();
    }
}
#else
INCLUDE_ASM("src/seg3/tu_10B520", func_8014669C);
#endif
void Unk_8012CF40::vfunc22(s32 heap) {
    func_80028CE8(heap);
}

void func_801468DC(s32 heap) {
    D_80148350 = heap;
}

// Sets every camera's aspect ratio.
void Unk_8012CF40::func_801468E8(f32 aspect) {
    for (u32 i = 0; i < this->cameraCount; i++) {
        this->vfunc21(i)->func_80014E60(aspect);
    }
}

// Draws the world: the unk58 entities, the animated entities, the entities and the billboards.
void Unk_8012CF40::func_80146960() {
    if (this->unk58 != 0) {
        this->vfunc8(this->device);
    }
    if (this->animEntityCount != 0) {
        this->vfunc10(this->device);
    }
    if (this->entityCount != 0) {
        this->vfunc9(this->device);
    }
    if (this->billboardCount != 0) {
        this->vfunc11(this->device);
    }
}

// Binds a billboard's .maf track to its frames.
void Unk_8012CF40::func_80146A10(Unk_800031C0* billboard, Unk_8012CF40_Billboard* desc) {
    if (desc->hasTrack) {
        if (!(billboard->unk54 & 4)) {
            __assert("", NULL, 0, NULL);
        }
        if (desc->maf < this->unk70) {
            mafTrack(this->vfunc20(desc->maf), desc->track)->func_80148024(billboard->GolBillboard::frames, desc->frame, 1);
        }
    }
}

#ifdef NON_MATCHING
void Unk_8012CF40::func_80146AC4(GolModelEntity* entity, Unk_8012CF40_Object* desc) {  // differs: the slot's material table is computed before the track address
    bindTracks(this, entity, desc);
}
#else
INCLUDE_ASM("src/seg3/tu_10B520", func_80146AC4);
#endif

// Reads a placed object's track bindings (token 0x3E).
void Unk_8012CF40::func_80146B94(GolFileParser* file, Unk_8012CF40_Binding** bindings, u32* count) {
    u32 n = file->beginArray();
    *count = n;
    Unk_8012CF40_Binding* b = new Unk_8012CF40_Binding[n];
    *bindings = b;
    for (u32 i = 0; i < n; i++) {
        b[i].maf = file->readInt();
        b[i].track = file->readInt();
        b[i].frame = file->readInt();
        b[i].slot = file->readInt();
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
}

// The name lists: .maf resources (0x3D), bounding volumes (0x40), .bdf (0x2D), .sdf (0x2C),
// material tables (0x2B), models (0x2A), animation sets (0x29), material sets (0x28), textures
// (0x27).
void Unk_8012CF40::func_80146C50(GolFileParser* file) {
    this->unk70 = file->beginArray();
    this->unk74 = new GolTexture_Track[this->unk70];
    for (u32 i = 0; i < this->unk70; i++) {
        file->nextToken();
        char* name = (char*)&this->unk74[i];
        strncpy(name, (char*)file->stringValue, 8);
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
}

void Unk_8012CF40::func_80146CF0(GolFileParser* file) {
    this->boundsCount = file->beginArray();
    this->boundsNames = new GolTexture_Track[this->boundsCount];
    for (u32 i = 0; i < this->boundsCount; i++) {
        file->nextToken();
        char* name = (char*)&this->boundsNames[i];
        strncpy(name, (char*)file->stringValue, 8);
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
}

void Unk_8012CF40::func_80146D90(GolFileParser* file) {
    this->unk38 = file->beginArray();
    this->unk3C = new GolTexture_Track[this->unk38];
    for (u32 i = 0; i < this->unk38; i++) {
        file->nextToken();
        char* name = (char*)&this->unk3C[i];
        strncpy(name, (char*)file->stringValue, 8);
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
}

void Unk_8012CF40::func_80146E30(GolFileParser* file) {
    this->unk30 = file->beginArray();
    this->unk34 = new GolTexture_Track[this->unk30];
    for (u32 i = 0; i < this->unk30; i++) {
        file->nextToken();
        char* name = (char*)&this->unk34[i];
        strncpy(name, (char*)file->stringValue, 8);
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
}

void Unk_8012CF40::func_80146ED0(GolFileParser* file) {
    this->materialTableCount = file->beginArray();
    this->materialTableNames = new GolTexture_Track[this->materialTableCount];
    for (u32 i = 0; i < this->materialTableCount; i++) {
        file->nextToken();
        char* name = (char*)&this->materialTableNames[i];
        strncpy(name, (char*)file->stringValue, 8);
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
}

void Unk_8012CF40::func_80146F70(GolFileParser* file) {
    this->modelCount = file->beginArray();
    this->modelNames = new GolTexture_Track[this->modelCount];
    for (u32 i = 0; i < this->modelCount; i++) {
        file->nextToken();
        char* name = (char*)&this->modelNames[i];
        strncpy(name, (char*)file->stringValue, 8);
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
}

void Unk_8012CF40::func_80147010(GolFileParser* file) {
    this->animSetCount = file->beginArray();
    this->animSetNames = new GolTexture_Track[this->animSetCount];
    for (u32 i = 0; i < this->animSetCount; i++) {
        file->nextToken();
        char* name = (char*)&this->animSetNames[i];
        strncpy(name, (char*)file->stringValue, 8);
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
}

void Unk_8012CF40::func_801470B0(GolFileParser* file) {
    this->materialSetCount = file->beginArray();
    this->materialSetNames = new GolTexture_Track[this->materialSetCount];
    for (u32 i = 0; i < this->materialSetCount; i++) {
        file->nextToken();
        char* name = (char*)&this->materialSetNames[i];
        strncpy(name, (char*)file->stringValue, 8);
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
}

void Unk_8012CF40::func_80147150(GolFileParser* file) {
    this->textureCount = file->beginArray();
    this->textureNames = new GolTexture_Track[this->textureCount];
    for (u32 i = 0; i < this->textureCount; i++) {
        file->nextToken();
        char* name = (char*)&this->textureNames[i];
        strncpy(name, (char*)file->stringValue, 8);
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
}

Unk_8012CF40::~Unk_8012CF40() {
    this->Unk_8012CF40::vfunc7();
}

