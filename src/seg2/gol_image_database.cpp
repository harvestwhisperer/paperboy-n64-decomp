#include "common.h"
#include "types/gol_image_database.h"
#include "types/surface/tiled_surface.h"

inline void GolImageDatabase::setNext(GolImageDatabase* n) {
    next = n;
}

inline GolImageDatabase* GolImageDatabase::getNext() {
    return next;
}

inline void GolImageDatabase::setImageName(u32 index, GolResourceName* n) {
    getImage(index)->name = *n;
}

inline void GolImageDatabase::setImageFlags(u32 index, u16 texFlags) {
    getImage(index)->texFlags = texFlags;
}

inline void GolImageDatabase::setColorKey(u32 index, ColorRGBA* colorKey) {
    TiledSurface* image = getImage(index);
    image->colorKey = *colorKey;
    image->texFlags |= 0x800;
}

inline u32 GolImageDatabase::getCount() {
    return count;
}

inline TiledSurface* GolImageDatabase::findImage(const char* name) {
    if (entries == NULL) {
        return NULL;
    }
    return (TiledSurface*)findByName(name);
}

inline s32 GolImageDatabase::hasImages() {
    return count != 0;
}

#include "types/surface/tiled_surface.h"
#include "types/render/gol_render_device.h"
#include "types/gol_bin_parser.h"
#include "types/gol_file_parser.h"
#include "types/gol_text_parser.h"
#include "src/main/pak_note_name.h"

void GolImageDatabase::load(GolRenderDevice* dev, const char* path, s32 binary) {
    GolFileParser* file;
    u32 i;

    if (count != 0) {
        clear();
    }
    device = dev;
    dev->addTiledSet((GolTiledSurfaceSet*)this);
    if (binary) {
        file = new GolBinParser();
        if (file == NULL) {
            __assert("", 0, 0, 0);
        }
        file->setExtension(".idb");
    } else {
        file = new GolTrackTextParser();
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
    GolNameTable::init(count);
    i = 0;
    allocImages();
    for (; i < count; i++) {
        TiledSurface* image;
        u16 flags;
        GolResourceName name;
        ColorRGBA colorKey;
        ColorRGBA color;

        file->expectToken(0x27);
        image = getImage(i);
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

void GolImageDatabase::reloadImages() {
}

void GolImageDatabase::unloadImages() {
}

void GolImageDatabase::clear() {
    count = 0;
    if (device != NULL) {
        device->removeTiledSet((GolTiledSurfaceSet*)this);
        device = NULL;
    }
    if (entries != NULL) {
        GolNameTable::clear();
    }
}

void GolImageDatabase::createEmpty(GolRenderDevice* dev, u32 n) {
    u32 i;

    if (count != 0) {
        clear();
    }
    device = dev;
    dev->addTiledSet((GolTiledSurfaceSet*)this);
    i = 0;
    count = n;
    allocImages();
    for (; i < n; i++) {
        TiledSurface* image = getImage(i);
        image->device = dev;
    }
}

void GolImageDatabase::func_8012110C() {
    u32 i;

    for (i = 0; i < count; i++) {
        TiledSurface* image = getImage(i);
        if (!(image->flags & 1)) {
            image->load();
        }
    }
}

GolImageDatabase::~GolImageDatabase() {
    clear();
}

// The atlas row of the destructor is still _._16GolImageDatabase (rename to _._16GolImageDatabase reported),

GolImageDatabase::GolImageDatabase() {
    device = NULL;
    next = NULL;
    count = 0;
}
