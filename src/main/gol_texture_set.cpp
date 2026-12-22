#include "common.h"
#include "types/gol_bin_parser.h"
#include "types/gol_img_file.h"
#include "types/render/gol_render_device.h"
#include "types/gol_texture_set.h"
#include "types/gol_text_parser.h"
#include "src/main/gol_texture_set.h"
#include "src/main/tiled_surface.h"
#include "src/main/pak_note_name.h"
#include "ids/tokens/tdb.h"

s32 gTextureSetLoadImages = 1;

void GolTextureSet::load(GolRenderDevice* device, const char* name, s32 useBinaryParser) {
    if (this->device) {
        this->clear();
    }
    this->device = device;
    device->addTextureSet(this);
    this->source = NULL;

    GolFileParser* file;
    if (useBinaryParser) {
        file = new GolBinParser();
        if (!file)
            __assert("", NULL, 0, NULL);
        file->setExtension(".tdb");
    } else {
        file = new GolTextureSetParser();
        if (!file)
            __assert("", NULL, 0, NULL);
    }

    file->selectDriver(name);
    file->expectToken(TDB_Texture);
    if ((this->count = file->beginArray()) == 0) {
        file->close();
    } else {
        this->GolNameTable::init(this->count);
        this->allocTextures();
        for (u32 i = 0; i < this->count; i++) {
            GolResourceName texName;
            ColorRGBA color;
            u16 flags;
            s32 unk34;
            s32 token;

            file->expectToken(TDB_Texture);
            GolTexture* tex = this->getTexture(i);
            file->nextToken();
            strncpy((char*)texName.data, (char*)file->stringValue, sizeof(texName));
            if (this->device->findTexture((char*)texName.data) != NULL) {
                texName.data[0] = 0;
            } else {
                this->addName((char*)texName.data, tex);
            }

            file->expectToken(TOKEN_OPEN_BRACE);
            flags = 0;
            unk34 = 0;
            color.r = 0;
            color.g = 0;
            color.b = 0;
            while ((token = file->nextToken()) != TOKEN_CLOSE_BRACE) {
                switch (token) {
                    case TDB_Flip:
                        flags |= TEXTURE_FLIPPED;
                        break;
                    case TDB_Param:
                        unk34 = file->readInt();
                        flags |= TEXTURE_PARAM;
                        break;
                    case TDB_Bmp:
                        flags = (flags | TEXTURE_BMP) & ~TEXTURE_TGA;
                        break;
                    case TDB_Tga:
                        flags = (flags | TEXTURE_TGA) & ~TEXTURE_BMP;
                        break;
                    case TDB_ColorKey:
                        flags |= TEXTURE_COLOR_KEYED;
                        color.r = file->readInt();
                        color.g = file->readInt();
                        color.b = file->readInt();
                        break;
                    case TDB_Flag100:
                        flags |= TEXTURE_100;
                        break;
                    case TDB_Flag200:
                        flags |= TEXTURE_200;
                        break;
                    default:
                        file->parseError(PARSEERR_SYNTAX);
                        break;
                }
            }
            tex->imageName = texName;
            tex->flags = flags;
            tex->param = unk34;
            tex->colorKey = color;
            tex->colorKey.a = 0;
            tex->flags |= TEXTURE_COLOR_KEY_SET;
        }
        file->expectToken(TOKEN_CLOSE_BRACE);
        file->close();
        if (gTextureSetLoadImages) {
            this->loadImages();
        }
    }
    delete file;
}

void GolTextureSet::loadImages() {
    GolResourceName texName;
    char path[9];
    GolTextureSource_Info info;
    GolSurfaceFormat format;
    u32 i = 0;

    if (this->source != NULL) {
        for (; i < this->count; i++) {
            GolTexture* tex = this->getTexture(i);
            if (tex->surfaceFlags & SURFACE_ALLOCATED) {
                continue;
            }
            this->source->getInfo(i, &info);
            u16 flags = info.flags;
            if (this->device->vfunc68()) {
                flags |= TEXTURE_40;
            }
            if ((flags & TEXTURE_COLOR_KEYED) && (this->device->flags & RENDERDEV_COLOR_KEY_ALPHA)) {
                flags |= TEXTURE_COLOR_KEY_ALPHA;
            }
            tex->flags = flags;
            s32 unk34 = info.param;
            tex->param = unk34;
            tex->colorKey = info.color;
            tex->colorKey.a = 0;
            tex->flags |= TEXTURE_COLOR_KEY_SET;
            this->device->findFormat(&info.format, &format, tex->flags & TEXTURE_COLOR_KEYED);
            this->createTexture(i, &format, info.width, info.height);
            this->source->readImage(i, 0, tex);
        }
    } else {
        for (; i < this->count; i++) {
            GolTexture* tex = this->getTexture(i);
            if (tex->surfaceFlags & SURFACE_ALLOCATED) {
                continue;
            }
            texName = tex->imageName;
            if (texName.data[0] == 0) {
                continue;
            }
            memcpy(path, &texName, sizeof(texName));
            path[8] = 0;

            GolImgFile* img;
            if (tex->flags & TEXTURE_BMP) {
                img = &gBmpReader;
            } else {
                img = &gTgaReader;
            }
            img->open(path);
            tex->loadImage(this->device, img);
            img->close();
        }
    }
}

GolTextureSet::GolTextureSet() {
    this->device = NULL;
    this->next = NULL;
    this->source = NULL;
    this->count = 0;
}

GolTextureSet::~GolTextureSet() {
    this->clear();
}

void GolTextureSet::loadFromSource(GolRenderDevice* device, GolTextureSource* source, u32 count) {
    if (this->device) {
        this->clear();
    }
    this->device = device;
    device->addTextureSet(this);
    this->source = source;
    this->count = count;
    this->allocTextures();
    if (gTextureSetLoadImages) {
        this->loadImages();
    }
}

void GolTextureSet::setup(GolRenderDevice* device, u32 count) {
    if (this->device) {
        this->clear();
    }
    this->device = device;
    device->addTextureSet(this);
    this->count = count;
    this->GolNameTable::init(count);
    this->allocTextures();
}

void GolTextureSet::clear() {
    this->count = 0;
    if (this->device != NULL) {
        this->device->removeTextureSet(this);
        this->device = NULL;
    }
    if (this->entries != NULL) {
        this->GolNameTable::clear();
    }
}

void GolTextureSet::release() {
}

void GolTextureSet::restore() {
}

void TextureSet_SetLoadImages(s32 value) {
    gTextureSetLoadImages = value;
}
