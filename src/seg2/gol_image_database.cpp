#include "common.h"
#include "types/gol_image_database.h"
#include "types/render/gol_render_device.h"
#include "types/gol_bin_parser.h"
#include "types/gol_file_parser.h"
#include "types/gol_text_parser.h"
#include "src/main/pak_note_name.h"
#include "ids/tokens/idb.h"

void GolImageDatabase::load(GolRenderDevice* dev, const char* path, s32 binary) {
    GolFileParser* file;
    u32 i;

    if (count != 0) {
        clear();
    }
    device = dev;
    dev->addTiledSet(this);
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
    file->expectToken(IDB_Image);
    count = file->beginArray();
    if (count == 0) {
        file->close();
        delete file;
        return;
    }
    GolNameTable::init(count);
    i = 0;
    allocSurfaces();
    for (; i < count; i++) {
        TiledSurface* image;
        u16 flags;
        GolResourceName name;
        ColorRGBA colorKey;
        ColorRGBA color;

        file->expectToken(IDB_Image);
        image = getSurface(i);
        flags = 0;
        file->nextToken();
        strncpy((char*)name.data, (char*)file->stringValue, 8);
        addName((char*)name.data, image);
        file->expectToken(TOKEN_OPEN_BRACE);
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
            if (token == TOKEN_CLOSE_BRACE) {
                break;
            }
            switch (token) {
                case IDB_Flip:
                    flags |= TEXTURE_FLIPPED;
                    break;
                case IDB_Bmp:
                    flags = (flags | TEXTURE_BMP) & ~TEXTURE_TGA;
                    break;
                case IDB_Tga:
                    flags = (flags | TEXTURE_TGA) & ~TEXTURE_BMP;
                    break;
                case IDB_ColorKey:
                    flags |= TEXTURE_COLOR_KEYED;
                    colorKey.r = file->readInt();
                    colorKey.g = file->readInt();
                    colorKey.b = file->readInt();
                    break;
                case IDB_Color:
                    color.r = file->readInt();
                    color.g = file->readInt();
                    color.b = file->readInt();
                    break;
                default:
                    file->parseError(PARSEERR_SYNTAX);
                    break;
            }
        }
        image->name = name;
        if (dev->vfunc68()) {
            flags |= TEXTURE_40;
        }
        if (flags & TEXTURE_COLOR_KEYED) {
            if (dev->flags & RENDERDEV_COLOR_KEY_ALPHA) {
                flags |= TEXTURE_COLOR_KEY_ALPHA;
            }
        }
        image->texFlags = flags;
        image->color = color;
        if (flags & TEXTURE_COLOR_KEYED) {
            image->colorKey = colorKey;
            image->texFlags |= TEXTURE_COLOR_KEY_SET;
        }
        image->device = dev;
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
    file->close();
    delete file;
    loadImages();
}

// The atlas row of the destructor is still _._16GolImageDatabase (rename to _._16GolImageDatabase reported),

GolImageDatabase::GolImageDatabase() {
    device = NULL;
    next = NULL;
    count = 0;
}

GolImageDatabase::~GolImageDatabase() {
    clear();
}

void GolImageDatabase::loadImages() {
    u32 i;

    for (i = 0; i < count; i++) {
        TiledSurface* image = getSurface(i);
        if (!(image->flags & MATERIAL_LOADED)) {
            image->load();
        }
    }
}

void GolImageDatabase::createEmpty(GolRenderDevice* dev, u32 n) {
    u32 i;

    if (count != 0) {
        clear();
    }
    device = dev;
    dev->addTiledSet(this);
    i = 0;
    count = n;
    allocSurfaces();
    for (; i < n; i++) {
        TiledSurface* image = getSurface(i);
        image->device = dev;
    }
}

void GolImageDatabase::clear() {
    count = 0;
    if (device != NULL) {
        device->removeTiledSet(this);
        device = NULL;
    }
    if (entries != NULL) {
        GolNameTable::clear();
    }
}

void GolImageDatabase::release() {
}

void GolImageDatabase::restore() {
}
