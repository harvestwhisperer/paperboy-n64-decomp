#include "common.h"
#include "types/n64_material_set.h"
#include "types/gol_texture.h"

#include "types/render/gol_render_device.h"
#include "types/gol_bin_parser.h"
#include "types/gol_file_parser.h"
#include "types/gol_text_parser.h"
#include "src/main/pak_note_name.h"
#include "ids/tokens/mdb.h"

GolMaterialDatabase::GolMaterialDatabase() {
    device = NULL;
    next = NULL;
    source = NULL;
    count = 0;
}

GolMaterialDatabase::~GolMaterialDatabase() {
    clear();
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

void GolMaterialDatabase::unloadMaterials() {
}

void GolMaterialDatabase::reloadMaterials() {
}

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

void GolMaterialDatabase::load(GolRenderDevice* dev, const char* path, s32 binary) {
    GolFileParser* file;
    u32 i;
    GolMaterialSettings exp;
    u32 token;
    GolResourceName name;
    char texName[8];
    char msg[128];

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
    file->expectToken(MDB_Material);
    count = file->beginArray();
    GolNameTable::init(count);
    allocMaterials();
    for (i = 0; i < count; i++) {
        GolMaterial* material;

        file->expectToken(MDB_Material);
        file->nextToken();
        strncpy((char*)name.data, (char*)file->stringValue, 8);
        material = getMaterial(i);
        addName((char*)name.data, material);
        file->expectToken(TOKEN_OPEN_BRACE);
        exp.diffuse.c[0] = 0xFF;
        exp.diffuse.c[1] = 0xFF;
        exp.diffuse.c[2] = 0xFF;
        exp.diffuse.c[3] = 0xFF;
        exp.ambient.c[0] = 0xFF;
        exp.ambient.c[1] = 0xFF;
        exp.ambient.c[2] = 0xFF;
        exp.ambient.c[3] = 0xFF;
        exp.flags = MATERIAL_DEFAULT;
        exp.texture = NULL;
        exp.alphaFunc = 2;
        exp.alphaRef = 0;
        exp.srcBlend = BLEND_ONE;
        exp.dstBlend = BLEND_ZERO;
        while ((token = file->nextToken()) != TOKEN_CLOSE_BRACE) {
            switch (token) {
                case MDB_Ambient:
                    exp.ambient.c[0] = file->readInt();
                    exp.ambient.c[1] = file->readInt();
                    exp.ambient.c[2] = file->readInt();
                    exp.ambient.c[3] = file->readInt();
                    break;
                case MDB_Diffuse:
                    exp.diffuse.c[0] = file->readInt();
                    exp.diffuse.c[1] = file->readInt();
                    exp.diffuse.c[2] = file->readInt();
                    exp.diffuse.c[3] = file->readInt();
                    break;
                case MDB_Flat:
                    exp.flags = (exp.flags & ~MATERIAL_SMOOTH) | MATERIAL_FLAT;
                    break;
                case MDB_Smooth:
                    exp.flags = (exp.flags & ~MATERIAL_FLAT) | MATERIAL_SMOOTH;
                    break;
                case MDB_Texture:
                    file->nextToken();
                    strncpy(texName, (char*)file->stringValue, 8);
                    exp.texture = dev->findTexture(texName);
                    if (exp.texture == NULL) {
                        strcpy(msg, "Mat def file references unknown texture: ");
                        strcat(msg, texName);
                        __assert("", 0, 0, 0);
                    }
                    exp.flags |= MATERIAL_TEXTURED;
                    break;
                case MDB_Modulate:
                    exp.flags = (exp.flags & ~MATERIAL_DECAL) | MATERIAL_MODULATE;
                    break;
                case MDB_Decal:
                    exp.flags = (exp.flags & ~MATERIAL_MODULATE) | MATERIAL_DECAL;
                    break;
                case MDB_AlphaTest:
                    exp.flags = (exp.flags & ~MATERIAL_NO_ALPHA_TEST) | MATERIAL_ALPHA_TEST;
                    switch (file->nextToken()) {
                        case MDB_AlphaFunc0:
                            exp.alphaFunc = 0;
                            break;
                        case MDB_AlphaFunc1:
                            exp.alphaFunc = 1;
                            break;
                        case MDB_AlphaFunc2:
                            exp.alphaFunc = 2;
                            break;
                        case MDB_AlphaFunc3:
                            exp.alphaFunc = 3;
                            break;
                        case MDB_AlphaFunc4:
                            exp.alphaFunc = 4;
                            break;
                        case MDB_AlphaFunc5:
                            exp.alphaFunc = 5;
                            break;
                        case MDB_AlphaFunc6:
                            exp.alphaFunc = 6;
                            break;
                        case MDB_AlphaFunc7:
                            exp.alphaFunc = 7;
                            break;
                    }
                    if (exp.alphaFunc != 0 && exp.alphaFunc != 6) {
                        exp.alphaRef = file->readInt();
                    }
                    break;
                case MDB_Blend: {
                    u8* dst = &exp.srcBlend;
                    u32 j;

                    exp.flags = (exp.flags & ~(MATERIAL_NO_BLEND | MATERIAL_FOG)) | MATERIAL_BLEND | MATERIAL_NO_FOG;
                    for (j = 0; j < 2; j++) {
                        switch (file->nextToken()) {
                            case MDB_BlendZero:
                                *dst = BLEND_ZERO;
                                break;
                            case MDB_BlendOne:
                                *dst = BLEND_ONE;
                                break;
                            case MDB_BlendFactor2:
                                *dst = 2;
                                break;
                            case MDB_BlendFactor3:
                                *dst = 3;
                                break;
                            case MDB_BlendFactor4:
                                *dst = 4;
                                break;
                            case MDB_BlendFactor5:
                                *dst = 5;
                                break;
                            case MDB_BlendSrcAlpha:
                                *dst = BLEND_SRC_ALPHA;
                                break;
                            case MDB_BlendFactor7:
                                *dst = 7;
                                break;
                            case MDB_BlendInvSrcAlpha:
                                *dst = BLEND_INV_SRC_ALPHA;
                                break;
                            case MDB_BlendFactor9:
                                *dst = 9;
                                break;
                            case MDB_BlendFactor10:
                                *dst = 10;
                                break;
                            default:
                                file->parseError(PARSEERR_EXPECTED_KEYWORD);
                                break;
                        }
                        dst = &exp.dstBlend;
                    }
                    break;
                }
                case MDB_Bilinear:
                    exp.flags = (exp.flags & ~MATERIAL_POINT) | MATERIAL_BILINEAR;
                    break;
                case MDB_PointFilter:
                    exp.flags = (exp.flags & ~MATERIAL_BILINEAR) | MATERIAL_POINT;
                    break;
                case MDB_Flag4000:
                    exp.flags |= MATERIAL_4000;
                    break;
                case MDB_Flag8000:
                    exp.flags = (exp.flags & ~MATERIAL_10000) | MATERIAL_8000;
                    break;
                case MDB_Flag10000:
                    exp.flags = (exp.flags & ~MATERIAL_8000) | MATERIAL_10000;
                    break;
                case MDB_Flag20000:
                    exp.flags |= MATERIAL_20000;
                    break;
                case MDB_Flag80000:
                    exp.flags = (exp.flags & ~MATERIAL_100000) | MATERIAL_80000;
                    break;
                case MDB_Flag200000:
                    exp.flags = (exp.flags & ~MATERIAL_400000) | MATERIAL_200000;
                    break;
                case MDB_Opacity:
                    exp.dstBlend = file->readInt();
                    exp.flags = (exp.flags & ~(MATERIAL_BLEND | MATERIAL_NO_FOG)) | MATERIAL_NO_BLEND | MATERIAL_FOG;
                    break;
                case MDB_Opacity2:
                    exp.dstBlend = file->readInt();
                    exp.flags = (exp.flags & ~(MATERIAL_BLEND | MATERIAL_NO_FOG)) | MATERIAL_NO_BLEND | MATERIAL_FOG;
                    break;
                case MDB_Opacity3:
                    exp.dstBlend = file->readInt();
                    exp.flags = (exp.flags & ~(MATERIAL_BLEND | MATERIAL_NO_FOG)) | MATERIAL_NO_BLEND | MATERIAL_FOG;
                    break;
                case MDB_Opacity4:
                    exp.dstBlend = file->readInt();
                    exp.flags = (exp.flags & ~(MATERIAL_BLEND | MATERIAL_NO_FOG)) | MATERIAL_NO_BLEND | MATERIAL_FOG;
                    break;
                case MDB_Opacity5:
                    exp.dstBlend = file->readInt();
                    exp.flags = (exp.flags & ~(MATERIAL_BLEND | MATERIAL_NO_FOG)) | MATERIAL_NO_BLEND | MATERIAL_FOG;
                    break;
                default:
                    file->parseError(PARSEERR_SYNTAX);
                    break;
            }
        }
        *(GolResourceName*)material->name = name;
        material->importFrom(device, &exp);
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
    file->close();
    loadMaterials();
    delete file;
}

void GolMaterialDatabase::loadMaterials() {
    u32 i;
    GolMaterialSettings exp;

    if (source != NULL) {
        for (i = 0; i < count; i++) {
            GolMaterial* material;
            do {
                material = getMaterial(i);
            } while (0);
            if (material->flags & MATERIAL_LOADED) {
                continue;
            }
            source->getSettings(i, &exp);
            do {
                material->importFrom(device, &exp);
            } while (0);
            loadMaterial(i);
        }
    } else {
        for (i = 0; i < count; i++) {
            GolMaterial* material = getMaterial(i);
            if (material->flags & MATERIAL_LOADED) {
                continue;
            }
            loadMaterial(i);
        }
    }
}
