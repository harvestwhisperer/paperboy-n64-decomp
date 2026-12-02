#include "common.h"
#include "types/unk_800BCE78.h"
#include "types/surface/tiled_surface.h"

inline void Unk_800BCE78::func_80121358(Unk_800BCE78* n) {
    next = n;
}

inline Unk_800BCE78* Unk_800BCE78::func_8012134C() {
    return next;
}

inline void Unk_800BCE78::func_801212F8(u32 index, GolTexture_Track* n) {
    vfunc9(index)->name = *n;
}

inline void Unk_800BCE78::func_801212C0(u32 index, u16 texFlags) {
    vfunc9(index)->texFlags = texFlags;
}

inline void Unk_800BCE78::func_80121270(u32 index, ColorRGBA* colorKey) {
    TiledSurface* image = vfunc9(index);
    image->colorKey = *colorKey;
    image->texFlags |= 0x800;
}

inline u32 Unk_800BCE78::func_80121264() {
    return count;
}

inline TiledSurface* Unk_800BCE78::func_8012123C(const char* name) {
    if (entries == NULL) {
        return NULL;
    }
    return (TiledSurface*)findByName(name);
}

inline s32 Unk_800BCE78::func_80121230() {
    return count != 0;
}

#include "types/surface/tiled_surface.h"
#include "types/render/gol_render_device.h"
#include "types/gol_bin_parser.h"
#include "types/gol_file_parser.h"
#include "types/unk_800400C0.h"
#include "src/main/tu_7FE0.h"

void Unk_800BCE78::vfunc8(GolRenderDevice* dev, const char* path, s32 binary) {
    GolFileParser* file;
    u32 i;

    if (count != 0) {
        vfunc3();
    }
    device = dev;
    dev->func_8002675C((Unk_80024F30*)this);
    if (binary) {
        file = new GolBinParser();
        if (file == NULL) {
            __assert("", 0, 0, 0);
        }
        file->setExtension(".idb");
    } else {
        file = new Unk_80001910();
        if (file == NULL) {
            __assert("", 0, 0, 0);
        }
    }
    file->selectDriver(path);
    file->expectToken(0x27);
    count = file->beginArray();
    if (count == 0) {
        file->close();
        delete file;
        return;
    }
    GolNameTable::vfunc2(count);
    i = 0;
    vfunc4();
    for (; i < count; i++) {
        TiledSurface* image;
        u16 flags;
        GolTexture_Track name;
        ColorRGBA colorKey;
        ColorRGBA color;

        file->expectToken(0x27);
        image = vfunc9(i);
        flags = 0;
        file->nextToken();
        strncpy((char*)name.data, (char*)file->stringValue, 8);
        addName((char*)name.data, image);
        file->expectToken(5);
        colorKey.r = 0;
        colorKey.g = 0;
        colorKey.b = 0;
        colorKey.a = 0xFF;
        color.r = 0xFF;
        color.g = 0xFF;
        color.b = 0xFF;
        color.a = 0xFF;
        for (;;) {
            s32 token = file->nextToken();
            if (token == 6) {
                break;
            }
            switch (token) {
                case 0x28:
                    flags |= 4;
                    break;
                case 0x29:
                    flags = (flags | 8) & ~0x10;
                    break;
                case 0x2A:
                    flags = (flags | 0x10) & ~8;
                    break;
                case 0x2B:
                    flags |= 0x20;
                    colorKey.r = file->readInt();
                    colorKey.g = file->readInt();
                    colorKey.b = file->readInt();
                    break;
                case 0x2C:
                    color.r = file->readInt();
                    color.g = file->readInt();
                    color.b = file->readInt();
                    break;
                default:
                    file->parseError(0);
                    break;
            }
        }
        image->name = name;
        if (dev->vfunc68()) {
            flags |= 0x40;
        }
        if (flags & 0x20) {
            if (dev->flags & 0x200) {
                flags |= 0x80;
            }
        }
        image->texFlags = flags;
        image->unk46 = color;
        if (flags & 0x20) {
            image->colorKey = colorKey;
            image->texFlags |= 0x800;
        }
        image->device = dev;
    }
    file->expectToken(6);
    file->close();
    delete file;
    func_8012110C();
}

void Unk_800BCE78::vfunc6() {
}

void Unk_800BCE78::vfunc5() {
}

void Unk_800BCE78::vfunc3() {
    count = 0;
    if (device != NULL) {
        device->func_80026700((Unk_80024F30*)this);
        device = NULL;
    }
    if (entries != NULL) {
        GolNameTable::vfunc3();
    }
}

void Unk_800BCE78::vfunc7(GolRenderDevice* dev, u32 n) {
    u32 i;

    if (count != 0) {
        vfunc3();
    }
    device = dev;
    dev->func_8002675C((Unk_80024F30*)this);
    i = 0;
    count = n;
    vfunc4();
    for (; i < n; i++) {
        TiledSurface* image = vfunc9(i);
        image->device = dev;
    }
}

void Unk_800BCE78::func_8012110C() {
    u32 i;

    for (i = 0; i < count; i++) {
        TiledSurface* image = vfunc9(i);
        if (!(image->flags & 1)) {
            image->vfunc5();
        }
    }
}

Unk_800BCE78::~Unk_800BCE78() {
    vfunc3();
}

// The atlas row of the destructor is still func_8012118C (rename to _._12Unk_800BCE78 reported),
// and tu_2EBF0's asm calls it by that name.
__asm__(".globl func_8012118C\n.set func_8012118C, _._12Unk_800BCE78\n");

Unk_800BCE78::Unk_800BCE78() {
    device = NULL;
    next = NULL;
    count = 0;
}
