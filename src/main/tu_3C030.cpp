#include "common.h"
#include "types/unk_80003AD8.h"
#include "types/render/gol_render_device.h"
#include "src/main/tu_7FE0.h"
#include "src/seg3/tu_10B520.h"
#include "src/main/tu_4BF70.h"
#include "types/camera/n64_camera.h"
#include "types/unk_8012D0D0.h"
#include "types/unk_800BCC90.h"
#include "types/scene/unk_800031C0.h"
#include "types/scene/unk_80003140.h"
#include "types/unk_80000FA0.h"
#include "types/unk_800034F8.h"

INCLUDE_RODATA("src/main/tu_3C030", D_80003A80);

// Allocates every resource array (heap D_80148350) for the counts the description gives.
#ifdef NON_MATCHING
void Unk_80003AD8::vfunc3() {  // differs: none; the key function (emits the vtable) and its "" literal wait for vfunc4
    func_8004B3BC(D_80148350);
    if (textureCount != 0) {
        textures = new Unk_800034F8[textureCount];
        if (textures == NULL) {
            __assert("", NULL, 0, NULL);
        }
    }
    if (materialSetCount != 0) {
        materialSets = new Unk_80002BC8[materialSetCount];
        if (materialSets == NULL) {
            __assert("", NULL, 0, NULL);
        }
    }
    if (animSetCount != 0) {
        animSets = new Unk_80000FA0[animSetCount];
        if (animSets == NULL) {
            __assert("", NULL, 0, NULL);
        }
    }
    if (modelCount != 0) {
        models = new Unk_80002C58[modelCount];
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
        unk104 = new Unk_80003140[unk30];
        if (unk104 == NULL) {
            __assert("", NULL, 0, NULL);
        }
    }
    if (unk38 != 0) {
        unk108 = new Unk_800BCC90[unk38];
        if (unk108 == NULL) {
            __assert("", NULL, 0, NULL);
        }
    }
    if (billboardCount != 0) {
        billboards = new Unk_800031C0[billboardCount];
        if (billboards == NULL) {
            __assert("", NULL, 0, NULL);
        }
    }
    if (unk70 != 0) {
        unk110 = new Unk_8012D0D0[unk70];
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
    func_8004B390();
}
#else
INCLUDE_ASM("src/main/tu_3C030", func_8003B430);
#endif

// Loads each resource from its name plus the kind's extension, then sets up the billboards:
// an animated one takes its frames from a material table, the others their sprite material.
#ifdef NON_MATCHING
void Unk_80003AD8::vfunc4() {  // differs: the billboard loop's address arithmetic and registers
    char name[16];
    char msg[64];
    GolRenderDevice* dev = device;
    if (textureCount != 0) {
        for (u32 i = 0; i < textureCount; i++) {
            *(GolTexture_Track*)name = textureNames[i];
            name[8] = '\0';
            strcat(name, ".tdf");
            textures[i].vfunc8(dev, name, useBinaryParser);
        }
    }
    if (materialSetCount != 0) {
        for (u32 i = 0; i < materialSetCount; i++) {
            *(GolTexture_Track*)name = materialSetNames[i];
            name[8] = '\0';
            strcat(name, ".mdf");
            materialSets[i].vfunc8(dev, name, useBinaryParser);
        }
    }
    if (animSetCount != 0) {
        for (u32 i = 0; i < animSetCount; i++) {
            *(GolTexture_Track*)name = animSetNames[i];
            name[8] = '\0';
            strcat(name, ".adf");
            animSets[i].vfunc6(name, useBinaryParser);
        }
    }
    if (modelCount != 0) {
        for (u32 i = 0; i < modelCount; i++) {
            *(GolTexture_Track*)name = modelNames[i];
            name[8] = '\0';
            strcat(name, ".gdf");
            models[i].vfunc8(dev, name, useBinaryParser);
        }
    }
    if (materialTableCount != 0) {
        for (u32 i = 0; i < materialTableCount; i++) {
            *(GolTexture_Track*)name = materialTableNames[i];
            name[8] = '\0';
            strcat(name, ".gdf");
            materialTables[i].func_800216C0(dev, name, useBinaryParser);
        }
    }
    if (unk30 != 0) {
        for (u32 i = 0; i < unk30; i++) {
            *(GolTexture_Track*)name = unk34[i];
            name[8] = '\0';
            strcat(name, ".sdf");
            unk104[i].vfunc5(name, useBinaryParser);
        }
    }
    if (unk38 != 0) {
        for (u32 i = 0; i < unk38; i++) {
            *(GolTexture_Track*)name = unk3C[i];
            name[8] = '\0';
            strcat(name, ".bdf");
            unk108[i].vfunc2(name, useBinaryParser);
        }
    }
    if (unk70 != 0) {
        for (u32 i = 0; i < unk70; i++) {
            *(GolTexture_Track*)name = unk74[i];
            name[8] = '\0';
            strcat(name, ".maf");
            unk110[i].vfunc2(dev, name, useBinaryParser);
        }
    }
    if (billboardCount != 0) {
    for (u32 i = 0; i < billboardCount; i++) {
        Unk_8012CF40_Billboard* desc = &billboardDescs[i];
        f32 radius = desc->radius * desc->radius;
        if (desc->flags & 4) {
            if (desc->frameTable >= materialTableCount) {
                __assert("", NULL, 0, NULL);
            }
            desc = &billboardDescs[i];
            billboards[i].func_801253CC(&materialTables[desc->frameTable], desc->frame, desc->width, desc->height, radius);
        } else {
            if (desc->material.data[0] == 0) {
                __assert("", NULL, 0, NULL);
            }
            GolMaterial* material = device->func_800264FC((const char*)&billboardDescs[i].material);
            if (material == NULL) {
                strncpy(msg, (const char*)&billboardDescs[i].material, 8);
                msg[8] = '\0';
                strcat(msg, " sprite material not found");
                __assert("", NULL, 0, NULL);
            }
            desc = &billboardDescs[i];
            billboards[i].vfunc20(material, desc->width, desc->height, radius);
        }
        billboards[i].vfunc3(&billboardDescs[i].pos);
        desc = &billboardDescs[i];
        if (desc->flags & 2) {
            billboards[i].unk54 |= 2;
            billboards[i].unk3C = desc->axis;
        }
        func_80146A10(&billboards[i], &billboardDescs[i]);
    }
    }
}
#else
INCLUDE_ASM("src/main/tu_3C030", func_8003B8D4);
#endif

INCLUDE_RODATA("src/main/tu_3C030", D_80003A9C);

INCLUDE_RODATA("src/main/tu_3C030", D_80003AA4);

INCLUDE_RODATA("src/main/tu_3C030", D_80003AAC);

INCLUDE_RODATA("src/main/tu_3C030", D_80003AB4);

INCLUDE_RODATA("src/main/tu_3C030", D_80003ABC);

// Frees the base's data, then every resource array.
void Unk_80003AD8::vfunc7() {
    Unk_8012CF40::vfunc7();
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

void Unk_80003AD8::vfunc11(GolRenderDevice* dev) {
    for (u32 i = 0; i < billboardCount; i++) {
        dev->vfunc45(&billboards[i]);
    }
}

void Unk_80003AD8::vfunc10(GolRenderDevice* r) {
    for (u32 i = 0; i < animEntityCount; i++) {
        animEntities[i].vfunc8(r);
    }
}

void Unk_80003AD8::vfunc9(GolRenderDevice* r) {
    for (u32 i = 0; i < entityCount; i++) {
        entities[i].vfunc8(r);
    }
}

void Unk_80003AD8::vfunc8(GolRenderDevice* dev) {
    for (u32 i = 0; i < unk58; i++) {
        dev->vfunc36(&unkA0[i]);
    }
}

N64Camera* Unk_80003AD8::vfunc21(u32 i) {
    return &cameras[i];
}

Unk_8012D0D0* Unk_80003AD8::vfunc20(u32 i) {
    return &unk110[i];
}

Unk_800031C0* Unk_80003AD8::vfunc19(u32 i) {
    return &billboards[i];
}

Unk_800BCC90* Unk_80003AD8::vfunc18(u32 i) {
    return &unk108[i];
}

Unk_80003140* Unk_80003AD8::vfunc17(u32 i) {
    return &unk104[i];
}

GolModelMaterialTable* Unk_80003AD8::vfunc16(u32 i) {
    return &materialTables[i];
}

Unk_80002C58* Unk_80003AD8::vfunc15(u32 i) {
    return &models[i];
}

Unk_80000FA0* Unk_80003AD8::vfunc14(u32 i) {
    return &animSets[i];
}

Unk_80002BC8* Unk_80003AD8::vfunc13(u32 i) {
    return &materialSets[i];
}

Unk_800034F8* Unk_80003AD8::vfunc12(u32 i) {
    return &textures[i];
}

#ifndef NON_MATCHING
INCLUDE_RODATA("src/main/tu_3C030", _vt.12Unk_80003AD8);
#endif

Unk_80003AD8::~Unk_80003AD8() {
    Unk_80003AD8::vfunc7();
}

Unk_80003AD8::Unk_80003AD8() {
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
