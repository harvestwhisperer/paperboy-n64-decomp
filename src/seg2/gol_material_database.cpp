#include "common.h"
#include "types/n64_material_set.h"
#include "types/gol_texture.h"

inline void GolMaterialDatabase::setNext(GolMaterialDatabase* n) {
    next = n;
}

inline GolMaterialDatabase* GolMaterialDatabase::getNext() {
    return next;
}

inline u32 GolMaterialDatabase::getCount() {
    return count;
}

inline GolMaterial* GolMaterialDatabase::findMaterial(const char* name) {
    if (entries == NULL) {
        return NULL;
    }
    return (GolMaterial*)findByName(name);
}

inline s32 GolMaterialDatabase::hasDevice() {
    return device != NULL;
}

#include "types/render/gol_render_device.h"
#include "types/gol_bin_parser.h"
#include "types/gol_file_parser.h"
#include "types/gol_text_parser.h"
#include "src/main/pak_note_name.h"

#ifdef NON_MATCHING
void GolMaterialDatabase::load(GolRenderDevice* dev, const char* path, s32 binary) {  // differs: v0/v1 and t-register choices in three blocks
    GolFileParser* file;
    u32 i;
    GolMaterialSettings exp;
    u32 token;
    GolResourceName name;
    char texName[8];
    char msg[0x80];

    if (device != NULL) {
        clear();
    }
    device = dev;
    dev->addMaterialSet(this);
    source = NULL;
    if (binary) {
        file = new GolBinParser();
        if (file == NULL) {
            __assert("", 0, 0, 0);
        }
        file->setExtension(".mdb");
    } else {
        file = new GolTrackTextParser();
        if (file == NULL) {
            __assert("", 0, 0, 0);
        }
    }
    file->selectDriver(path);
    file->expectToken(0x27);
    count = file->beginArray();
    GolNameTable::init(count);
    allocMaterials();
    for (i = 0; i < count; i++) {
        GolMaterial* material;

        file->expectToken(0x27);
        file->nextToken();
        strncpy((char*)name.data, (char*)file->stringValue, 8);
        material = getMaterial(i);
        addName((char*)name.data, material);
        file->expectToken(5);
        exp.diffuse.c[0] = 0xFF;
        exp.diffuse.c[1] = 0xFF;
        exp.diffuse.c[2] = 0xFF;
        exp.diffuse.c[3] = 0xFF;
        exp.ambient.c[0] = 0xFF;
        exp.ambient.c[1] = 0xFF;
        exp.ambient.c[2] = 0xFF;
        exp.ambient.c[3] = 0xFF;
        exp.flags = 0x50A694;
        exp.texture = NULL;
        exp.alphaFunc = 2;
        exp.alphaRef = 0;
        exp.srcBlend = 1;
        exp.dstBlend = 0;
        while ((token = file->nextToken()) != 6) {
            switch (token) {
                case 0x28:
                    exp.ambient.c[0] = file->readInt();
                    exp.ambient.c[1] = file->readInt();
                    exp.ambient.c[2] = file->readInt();
                    exp.ambient.c[3] = file->readInt();
                    break;
                case 0x29:
                    exp.diffuse.c[0] = file->readInt();
                    exp.diffuse.c[1] = file->readInt();
                    exp.diffuse.c[2] = file->readInt();
                    exp.diffuse.c[3] = file->readInt();
                    break;
                case 0x2A:
                    exp.flags = (exp.flags & ~4) | 2;
                    break;
                case 0x2B:
                    exp.flags = (exp.flags & ~2) | 4;
                    break;
                case 0x2C:
                    file->nextToken();
                    strncpy(texName, (char*)file->stringValue, 8);
                    exp.texture = dev->findTexture(texName);
                    if (exp.texture == NULL) {
                        strcpy(msg, "Mat def file references unknown texture: ");
                        strcat(msg, texName);
                        __assert("", 0, 0, 0);
                    }
                    exp.flags |= 8;
                    break;
                case 0x2D:
                    exp.flags = (exp.flags & ~0x10) | 0x20;
                    break;
                case 0x2E:
                    exp.flags = (exp.flags & ~0x20) | 0x10;
                    break;
                case 0x2F:
                    exp.flags = (exp.flags & ~0x80) | 0x40;
                    switch (file->nextToken()) {
                        case 0x30:
                            exp.alphaFunc = 0;
                            break;
                        case 0x31:
                            exp.alphaFunc = 1;
                            break;
                        case 0x32:
                            exp.alphaFunc = 2;
                            break;
                        case 0x33:
                            exp.alphaFunc = 3;
                            break;
                        case 0x34:
                            exp.alphaFunc = 4;
                            break;
                        case 0x35:
                            exp.alphaFunc = 5;
                            break;
                        case 0x36:
                            exp.alphaFunc = 6;
                            break;
                        case 0x37:
                            exp.alphaFunc = 7;
                            break;
                    }
                    if (exp.alphaFunc != 0 && exp.alphaFunc != 6) {
                        exp.alphaRef = file->readInt();
                    }
                    break;
                case 0x38: {
                    u8* dst = &exp.srcBlend;
                    u32 j;

                    exp.flags = (exp.flags & ~0x1200) | 0x2100;
                    for (j = 0; j < 2; j++) {
                        switch (file->nextToken()) {
                            case 0x39:
                                *dst = 0;
                                break;
                            case 0x3A:
                                *dst = 1;
                                break;
                            case 0x3B:
                                *dst = 2;
                                break;
                            case 0x3C:
                                *dst = 3;
                                break;
                            case 0x3D:
                                *dst = 4;
                                break;
                            case 0x3E:
                                *dst = 5;
                                break;
                            case 0x3F:
                                *dst = 6;
                                break;
                            case 0x40:
                                *dst = 7;
                                break;
                            case 0x41:
                                *dst = 8;
                                break;
                            case 0x42:
                                *dst = 9;
                                break;
                            case 0x43:
                                *dst = 10;
                                break;
                            default:
                                file->parseError(0x13);
                                break;
                        }
                        dst = &exp.dstBlend;
                    }
                    break;
                }
                case 0x44:
                    exp.flags = (exp.flags & ~0x800) | 0x400;
                    break;
                case 0x45:
                    exp.flags = (exp.flags & ~0x400) | 0x800;
                    break;
                case 0x47:
                    exp.flags |= 0x4000;
                    break;
                case 0x48:
                    exp.flags = (exp.flags & ~0x10000) | 0x8000;
                    break;
                case 0x49:
                    exp.flags = (exp.flags & ~0x8000) | 0x10000;
                    break;
                case 0x4A:
                    exp.flags |= 0x20000;
                    break;
                case 0x4B:
                    exp.flags = (exp.flags & ~0x100000) | 0x80000;
                    break;
                case 0x4C:
                    exp.flags = (exp.flags & ~0x400000) | 0x200000;
                    break;
                case 0x46:
                case 0x4D:
                case 0x4E:
                case 0x4F:
                case 0x50:
                    exp.dstBlend = file->readInt();
                    exp.flags = (exp.flags & ~0x2100) | 0x1200;
                    break;
                default:
                    file->parseError(0);
                    break;
            }
        }
        *(GolResourceName*)material->name = name;
        material->importFrom((GolRenderDeviceCaps*)device, &exp);
    }
    file->expectToken(6);
    file->close();
    loadMaterials();
    delete file;
}
#else
INCLUDE_RODATA("src/seg2/gol_material_database", D_800BCF70);

INCLUDE_ASM("src/seg2/gol_material_database", load__19GolMaterialDatabaseP15GolRenderDevicePCcl);

INCLUDE_RODATA("src/seg2/gol_material_database", D_800BCF7C);

INCLUDE_RODATA("src/seg2/gol_material_database", jtbl_800BCFA8);

INCLUDE_RODATA("src/seg2/gol_material_database", jtbl_800BD050);

INCLUDE_RODATA("src/seg2/gol_material_database", jtbl_800BD070);

INCLUDE_RODATA("src/seg2/gol_material_database", D_800BD0A0);
#endif

#ifdef NON_MATCHING
void GolMaterialDatabase::loadMaterials() {  // differs: material and the index swap s0/s1
    u32 i;
    GolMaterialSettings exp;

    if (source != NULL) {
        for (i = 0; i < count; i++) {
            GolMaterial* material = getMaterial(i);
            if (material->flags & 1) {
                continue;
            }
            source->getSettings(i, &exp);
            material->importFrom((GolRenderDeviceCaps*)device, &exp);
            loadMaterial(i);
        }
    } else {
        for (i = 0; i < count; i++) {
            GolMaterial* material = getMaterial(i);
            if (material->flags & 1) {
                continue;
            }
            loadMaterial(i);
        }
    }
}
#else
INCLUDE_ASM("src/seg2/gol_material_database", loadMaterials__19GolMaterialDatabase);
#endif

void GolMaterialDatabase::createDefault(GolRenderDevice* dev, u32 n) {
    if (device != NULL) {
        clear();
    }
    device = dev;
    dev->addMaterialSet(this);
    count = n;
    GolNameTable::init(n);
    allocMaterials();
}

void GolMaterialDatabase::reloadMaterials() {
}

void GolMaterialDatabase::unloadMaterials() {
}

void GolMaterialDatabase::clear() {
    count = 0;
    if (device != NULL) {
        device->removeMaterialSet(this);
        device = NULL;
    }
    if (entries != NULL) {
        GolNameTable::clear();
    }
}

void GolMaterialDatabase::createFromSource(GolRenderDevice* dev, MaterialSource* src, u32 n) {
    if (device != NULL) {
        clear();
    }
    device = dev;
    dev->addMaterialSet(this);
    source = src;
    count = n;
    GolNameTable::init(n);
    allocMaterials();
    loadMaterials();
}

GolMaterialDatabase::~GolMaterialDatabase() {
    clear();
}

GolMaterialDatabase::GolMaterialDatabase() {
    device = NULL;
    next = NULL;
    source = NULL;
    count = 0;
}

#ifndef NON_MATCHING
INCLUDE_ASM("src/seg2/gol_material_database", func_80122178);
#endif
