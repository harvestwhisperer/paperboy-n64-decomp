#include "common.h"
#include "types/n64_scene.h"
#include "types/render/gol_render_device.h"
#include "src/main/pak_note_name.h"
#include "src/seg3/world.h"
#include "src/main/heap_pool_global.h"
#include "types/camera/n64_camera.h"
#include "types/material_anim.h"
#include "types/bsp_tree.h"
#include "types/scene/n64_billboard.h"
#include "types/scene/n64_skeleton.h"
#include "types/gol_animation_table.h"
#include "types/n64_texture_set.h"

INCLUDE_RODATA("src/main/n64_scene", D_80003A80);

// Allocates every resource array (heap gWorldHeapId) for the counts the description gives.
#ifdef NON_MATCHING
void N64Scene::allocResources() {  // differs: none; the key function (emits the vtable) and its "" literal wait for vfunc4
    Heap_PushId(gWorldHeapId);
    if (textureCount != 0) {
        textures = new N64TextureSet[textureCount];
        if (textures == NULL) {
            __assert("", NULL, 0, NULL);
        }
    }
    if (materialSetCount != 0) {
        materialSets = new N64MaterialSet[materialSetCount];
        if (materialSets == NULL) {
            __assert("", NULL, 0, NULL);
        }
    }
    if (animSetCount != 0) {
        animSets = new GolAnimationTable[animSetCount];
        if (animSets == NULL) {
            __assert("", NULL, 0, NULL);
        }
    }
    if (modelCount != 0) {
        models = new N64Model[modelCount];
        if (models == NULL) {
            __assert("", NULL, 0, NULL);
        }
    }
    if (materialTableCount != 0) {
        materialTables = new GolModelMaterialTable[materialTableCount];
        if (materialTables == NULL) {
            __assert("", NULL, 0, NULL);
        }
    }
    if (unk30 != 0) {
        unk104 = new N64Skeleton[unk30];
        if (unk104 == NULL) {
            __assert("", NULL, 0, NULL);
        }
    }
    if (unk38 != 0) {
        unk108 = new BspTree[unk38];
        if (unk108 == NULL) {
            __assert("", NULL, 0, NULL);
        }
    }
    if (billboardCount != 0) {
        billboards = new N64Billboard[billboardCount];
        if (billboards == NULL) {
            __assert("", NULL, 0, NULL);
        }
    }
    if (unk70 != 0) {
        unk110 = new MaterialAnim[unk70];
        if (unk110 == NULL) {
            __assert("", NULL, 0, NULL);
        }
    }
    if (cameraCount != 0) {
        cameras = new N64Camera[cameraCount];
        if (cameras == NULL) {
            __assert("", NULL, 0, NULL);
        }
    }
    Heap_PopId();
}
#else
INCLUDE_ASM("src/main/n64_scene", allocResources__8N64Scene);
#endif

// Loads each resource from its name plus the kind's extension, then sets up the billboards:
// an animated one takes its frames from a material table, the others their sprite material.
#ifdef NON_MATCHING
void N64Scene::loadResources() {  // differs: the billboard loop's address arithmetic and registers
    char name[16];
    char msg[64];
    GolRenderDevice* dev = device;
    if (textureCount != 0) {
        for (u32 i = 0; i < textureCount; i++) {
            *(GolResourceName*)name = textureNames[i];
            name[8] = '\0';
            strcat(name, ".tdf");
            textures[i].load(dev, name, useBinaryParser);
        }
    }
    if (materialSetCount != 0) {
        for (u32 i = 0; i < materialSetCount; i++) {
            *(GolResourceName*)name = materialSetNames[i];
            name[8] = '\0';
            strcat(name, ".mdf");
            materialSets[i].load(dev, name, useBinaryParser);
        }
    }
    if (animSetCount != 0) {
        for (u32 i = 0; i < animSetCount; i++) {
            *(GolResourceName*)name = animSetNames[i];
            name[8] = '\0';
            strcat(name, ".adf");
            animSets[i].load(name, useBinaryParser);
        }
    }
    if (modelCount != 0) {
        for (u32 i = 0; i < modelCount; i++) {
            *(GolResourceName*)name = modelNames[i];
            name[8] = '\0';
            strcat(name, ".gdf");
            models[i].load(dev, name, useBinaryParser);
        }
    }
    if (materialTableCount != 0) {
        for (u32 i = 0; i < materialTableCount; i++) {
            *(GolResourceName*)name = materialTableNames[i];
            name[8] = '\0';
            strcat(name, ".gdf");
            materialTables[i].load(dev, name, useBinaryParser);
        }
    }
    if (unk30 != 0) {
        for (u32 i = 0; i < unk30; i++) {
            *(GolResourceName*)name = unk34[i];
            name[8] = '\0';
            strcat(name, ".sdf");
            unk104[i].load(name, useBinaryParser);
        }
    }
    if (unk38 != 0) {
        for (u32 i = 0; i < unk38; i++) {
            *(GolResourceName*)name = unk3C[i];
            name[8] = '\0';
            strcat(name, ".bdf");
            unk108[i].load(name, useBinaryParser);
        }
    }
    if (unk70 != 0) {
        for (u32 i = 0; i < unk70; i++) {
            *(GolResourceName*)name = unk74[i];
            name[8] = '\0';
            strcat(name, ".maf");
            unk110[i].load(dev, name, useBinaryParser);
        }
    }
    if (billboardCount != 0) {
    for (u32 i = 0; i < billboardCount; i++) {
        World_Billboard* desc = &billboardDescs[i];
        f32 radius = desc->radius * desc->radius;
        if (desc->flags & 4) {
            if (desc->frameTable >= materialTableCount) {
                __assert("", NULL, 0, NULL);
            }
            desc = &billboardDescs[i];
            billboards[i].setAnimatedImage(&materialTables[desc->frameTable], desc->frame, desc->width, desc->height, radius);
        } else {
            if (desc->material.data[0] == 0) {
                __assert("", NULL, 0, NULL);
            }
            GolMaterial* material = device->findMaterial((const char*)&billboardDescs[i].material);
            if (material == NULL) {
                strncpy(msg, (const char*)&billboardDescs[i].material, 8);
                msg[8] = '\0';
                strcat(msg, " sprite material not found");
                __assert("", NULL, 0, NULL);
            }
            desc = &billboardDescs[i];
            billboards[i].setImage(material, desc->width, desc->height, radius);
        }
        billboards[i].setPosition(&billboardDescs[i].pos);
        desc = &billboardDescs[i];
        if (desc->flags & 2) {
            billboards[i].unk54 |= 2;
            billboards[i].unk3C = desc->axis;
        }
        bindBillboardTrack(&billboards[i], &billboardDescs[i]);
    }
    }
}
#else
INCLUDE_ASM("src/main/n64_scene", loadResources__8N64Scene);
#endif

INCLUDE_RODATA("src/main/n64_scene", D_80003A9C);

INCLUDE_RODATA("src/main/n64_scene", D_80003AA4);

INCLUDE_RODATA("src/main/n64_scene", D_80003AAC);

INCLUDE_RODATA("src/main/n64_scene", D_80003AB4);

INCLUDE_RODATA("src/main/n64_scene", D_80003ABC);

// Frees the base's data, then every resource array.
void N64Scene::release() {
    World::release();
    if (cameras != NULL) {
        delete[] cameras;
        cameras = NULL;
    }
    if (billboards != NULL) {
        delete[] billboards;
        billboards = NULL;
    }
    if (unk108 != NULL) {
        delete[] unk108;
        unk108 = NULL;
    }
    if (unk104 != NULL) {
        delete[] unk104;
        unk104 = NULL;
    }
    if (materialTables != NULL) {
        delete[] materialTables;
        materialTables = NULL;
    }
    if (models != NULL) {
        delete[] models;
        models = NULL;
    }
    if (animSets != NULL) {
        delete[] animSets;
        animSets = NULL;
    }
    if (materialSets != NULL) {
        delete[] materialSets;
        materialSets = NULL;
    }
    if (textures != NULL) {
        delete[] textures;
        textures = NULL;
    }
    if (unk110 != NULL) {
        delete[] unk110;
        unk110 = NULL;
    }
}

void N64Scene::drawBillboards(GolRenderDevice* dev) {
    for (u32 i = 0; i < billboardCount; i++) {
        dev->drawBillboard(&billboards[i]);
    }
}

void N64Scene::drawAnimEntities(GolRenderDevice* r) {
    for (u32 i = 0; i < animEntityCount; i++) {
        animEntities[i].draw(r);
    }
}

void N64Scene::drawEntities(GolRenderDevice* r) {
    for (u32 i = 0; i < entityCount; i++) {
        entities[i].draw(r);
    }
}

void N64Scene::drawBspModels(GolRenderDevice* dev) {
    for (u32 i = 0; i < unk58; i++) {
        dev->drawSortedModel(&unkA0[i]);
    }
}

N64Camera* N64Scene::getCamera(u32 i) {
    return &cameras[i];
}

MaterialAnim* N64Scene::getMaf(u32 i) {
    return &unk110[i];
}

N64Billboard* N64Scene::getBillboard(u32 i) {
    return &billboards[i];
}

BspTree* N64Scene::getBspTree(u32 i) {
    return &unk108[i];
}

N64Skeleton* N64Scene::getSkeleton(u32 i) {
    return &unk104[i];
}

GolModelMaterialTable* N64Scene::getMaterialTable(u32 i) {
    return &materialTables[i];
}

N64Model* N64Scene::getModel(u32 i) {
    return &models[i];
}

GolAnimationTable* N64Scene::getAnimSet(u32 i) {
    return &animSets[i];
}

N64MaterialSet* N64Scene::getMaterialSet(u32 i) {
    return &materialSets[i];
}

N64TextureSet* N64Scene::getTextureSet(u32 i) {
    return &textures[i];
}

#ifndef NON_MATCHING
INCLUDE_RODATA("src/main/n64_scene", _vt.8N64Scene);
#endif

N64Scene::~N64Scene() {
    N64Scene::release();
}

N64Scene::N64Scene() {
    textures = NULL;
    materialSets = NULL;
    animSets = NULL;
    models = NULL;
    materialTables = NULL;
    unk104 = NULL;
    unk108 = NULL;
    billboards = NULL;
    unk110 = NULL;
    cameras = NULL;
}
