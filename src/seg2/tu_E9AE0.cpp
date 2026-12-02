#include "common.h"
#include "types/unk_80002BC8.h"
#include "types/gol_texture.h"

inline void Unk_800BD150::func_801221E0(Unk_80024F30* n) {
    next = n;
}

inline Unk_80024F30* Unk_800BD150::func_801221D4() {
    return next;
}

inline u32 Unk_800BD150::func_801221C8() {
    return count;
}

inline GolMaterial* Unk_800BD150::func_801221A0(const char* name) {
    if (entries == NULL) {
        return NULL;
    }
    return (GolMaterial*)findByName(name);
}

inline s32 Unk_800BD150::func_80122194() {
    return device != NULL;
}

#include "types/render/gol_render_device.h"
#include "types/gol_bin_parser.h"
#include "types/gol_file_parser.h"
#include "types/unk_800400C0.h"
#include "src/main/tu_7FE0.h"

#ifdef NON_MATCHING
void Unk_800BD150::vfunc8(GolRenderDevice* dev, const char* path, s32 binary) {  // differs: v0/v1 and t-register choices in three blocks
    GolFileParser* file;
    u32 i;
    PeacockExport exp;
    u32 token;
    GolTexture_Track name;
    char texName[8];
    char msg[0x80];

    if (device != NULL) {
        vfunc3();
    }
    device = dev;
    dev->func_800265BC((Unk_80024F30*)this);
    source = NULL;
    if (binary) {
        file = new GolBinParser();
        if (file == NULL) {
            __assert("", 0, 0, 0);
        }
        file->setExtension(".mdb");
    } else {
        file = new Unk_80001910();
        if (file == NULL) {
            __assert("", 0, 0, 0);
        }
    }
    file->selectDriver(path);
    file->expectToken(0x27);
    count = file->beginArray();
    GolNameTable::vfunc2(count);
    vfunc6();
    for (i = 0; i < count; i++) {
        GolMaterial* material;

        file->expectToken(0x27);
        file->nextToken();
        strncpy((char*)name.data, (char*)file->stringValue, 8);
        material = vfunc11(i);
        addName((char*)name.data, material);
        file->expectToken(5);
        exp.color1.c[0] = 0xFF;
        exp.color1.c[1] = 0xFF;
        exp.color1.c[2] = 0xFF;
        exp.color1.c[3] = 0xFF;
        exp.color2.c[0] = 0xFF;
        exp.color2.c[1] = 0xFF;
        exp.color2.c[2] = 0xFF;
        exp.color2.c[3] = 0xFF;
        exp.flags = 0x50A694;
        exp.linked = NULL;
        exp.unk10 = 2;
        exp.unk11 = 0;
        exp.unk12 = 1;
        exp.unk13 = 0;
        while ((token = file->nextToken()) != 6) {
            switch (token) {
                case 0x28:
                    exp.color2.c[0] = file->readInt();
                    exp.color2.c[1] = file->readInt();
                    exp.color2.c[2] = file->readInt();
                    exp.color2.c[3] = file->readInt();
                    break;
                case 0x29:
                    exp.color1.c[0] = file->readInt();
                    exp.color1.c[1] = file->readInt();
                    exp.color1.c[2] = file->readInt();
                    exp.color1.c[3] = file->readInt();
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
                    exp.linked = (PeacockLinked*)dev->func_800265CC(texName);
                    if (exp.linked == NULL) {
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
                            exp.unk10 = 0;
                            break;
                        case 0x31:
                            exp.unk10 = 1;
                            break;
                        case 0x32:
                            exp.unk10 = 2;
                            break;
                        case 0x33:
                            exp.unk10 = 3;
                            break;
                        case 0x34:
                            exp.unk10 = 4;
                            break;
                        case 0x35:
                            exp.unk10 = 5;
                            break;
                        case 0x36:
                            exp.unk10 = 6;
                            break;
                        case 0x37:
                            exp.unk10 = 7;
                            break;
                    }
                    if (exp.unk10 != 0 && exp.unk10 != 6) {
                        exp.unk11 = file->readInt();
                    }
                    break;
                case 0x38: {
                    u8* dst = &exp.unk12;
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
                        dst = &exp.unk13;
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
                    exp.unk13 = file->readInt();
                    exp.flags = (exp.flags & ~0x2100) | 0x1200;
                    break;
                default:
                    file->parseError(0);
                    break;
            }
        }
        *(GolTexture_Track*)material->unk14 = name;
        material->func_80020FA4((PeacockContext*)device, &exp);
    }
    file->expectToken(6);
    file->close();
    func_80121E50();
    delete file;
}
#else
INCLUDE_RODATA("src/seg2/tu_E9AE0", D_800BCF70);

INCLUDE_ASM("src/seg2/tu_E9AE0", func_80121700);

INCLUDE_RODATA("src/seg2/tu_E9AE0", D_800BCF7C);

INCLUDE_RODATA("src/seg2/tu_E9AE0", jtbl_800BCFA8);

INCLUDE_RODATA("src/seg2/tu_E9AE0", jtbl_800BD050);

INCLUDE_RODATA("src/seg2/tu_E9AE0", jtbl_800BD070);

INCLUDE_RODATA("src/seg2/tu_E9AE0", D_800BD0A0);
#endif

#ifdef NON_MATCHING
void Unk_800BD150::func_80121E50() {  // differs: material and the index swap s0/s1
    u32 i;
    PeacockExport exp;

    if (source != NULL) {
        for (i = 0; i < count; i++) {
            GolMaterial* material = vfunc11(i);
            if (material->flags & 1) {
                continue;
            }
            source->vfunc1(i, &exp);
            material->func_80020FA4((PeacockContext*)device, &exp);
            vfunc7(i);
        }
    } else {
        for (i = 0; i < count; i++) {
            GolMaterial* material = vfunc11(i);
            if (material->flags & 1) {
                continue;
            }
            vfunc7(i);
        }
    }
}
#else
INCLUDE_ASM("src/seg2/tu_E9AE0", func_80121E50);
#endif

void Unk_800BD150::vfunc10(GolRenderDevice* dev, u32 n) {
    if (device != NULL) {
        vfunc3();
    }
    device = dev;
    dev->func_800265BC((Unk_80024F30*)this);
    count = n;
    GolNameTable::vfunc2(n);
    vfunc6();
}

void Unk_800BD150::vfunc5() {
}

void Unk_800BD150::vfunc4() {
}

void Unk_800BD150::vfunc3() {
    count = 0;
    if (device != NULL) {
        device->func_80026560((Unk_80024F30*)this);
        device = NULL;
    }
    if (entries != NULL) {
        GolNameTable::vfunc3();
    }
}

void Unk_800BD150::vfunc9(GolRenderDevice* dev, Unk_80121E50* src, u32 n) {
    if (device != NULL) {
        vfunc3();
    }
    device = dev;
    dev->func_800265BC((Unk_80024F30*)this);
    source = src;
    count = n;
    GolNameTable::vfunc2(n);
    vfunc6();
    func_80121E50();
}

Unk_800BD150::~Unk_800BD150() {
    vfunc3();
}

Unk_800BD150::Unk_800BD150() {
    device = NULL;
    next = NULL;
    source = NULL;
    count = 0;
}

#ifndef NON_MATCHING
INCLUDE_ASM("src/seg2/tu_E9AE0", func_80122178);
#endif
