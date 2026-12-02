#include "common.h"
#include "types/gol_bin_parser.h"
#include "types/gol_img_file.h"
#include "types/render/gol_render_device.h"
#pragma implementation "unk_800023D0.h"
#include "types/unk_800023D0.h"
#include "types/unk_800400C0.h"
#include "src/main/tu_29290.h"
#include "src/main/tu_18120.h"
#include "src/main/tu_7FE0.h"

s32 D_80070B80 = 1;

void Unk_800023D0::vfunc8(GolRenderDevice* device, const char* name, s32 useBinaryParser) {
    if (this->device) {
        this->vfunc3();
    }
    this->device = device;
    device->func_8002668C((Unk_80024F30*)this);
    this->source = NULL;

    GolFileParser* file;
    if (useBinaryParser) {
        file = new GolBinParser();
        if (!file)
            __assert("", NULL, 0, NULL);
        file->setExtension(".tdb");
    } else {
        file = new Unk_80002320();
        if (!file)
            __assert("", NULL, 0, NULL);
    }

    file->selectDriver(name);
    file->expectToken(0x27);
    if ((this->count = file->beginArray()) == 0) {
        file->close();
    } else {
        this->GolNameTable::vfunc2(this->count);
        this->vfunc6();
        for (u32 i = 0; i < this->count; i++) {
            GolTexture_Track texName;
            ColorRGBA color;
            u16 flags;
            s32 unk34;
            s32 token;

            file->expectToken(0x27);
            GolTexture* tex = this->vfunc11(i);
            file->nextToken();
            strncpy((char*)texName.data, (char*)file->stringValue, sizeof(texName));
            if (this->device->func_800265CC((char*)texName.data) != NULL) {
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
                    case 0x28:
                        flags |= 4;
                        break;
                    case 0x29:
                        unk34 = file->readInt();
                        flags |= 1;
                        break;
                    case 0x2A:
                        flags = (flags | 8) & ~0x10;
                        break;
                    case 0x2B:
                        flags = (flags | 0x10) & ~8;
                        break;
                    case 0x2C:
                        flags |= 0x20;
                        color.r = file->readInt();
                        color.g = file->readInt();
                        color.b = file->readInt();
                        break;
                    case 0x2D:
                        flags |= 0x100;
                        break;
                    case 0x2E:
                        flags |= 0x200;
                        break;
                    default:
                        file->parseError(0);
                        break;
                }
            }
            tex->unk38 = texName;
            tex->flags = flags;
            tex->unk34 = unk34;
            tex->unk30 = color;
            tex->unk30.a = 0;
            tex->flags |= 0x800;
        }
        file->expectToken(TOKEN_CLOSE_BRACE);
        file->close();
        if (D_80070B80) {
            this->func_80028A38();
        }
    }
    delete file;
}

void Unk_800023D0::func_80028A38() {
    GolTexture_Track texName;
    char path[9];
    Unk_80028A38_Info info;
    GolSurfaceFormat format;
    u32 i = 0;

    if (this->source != NULL) {
        for (; i < this->count; i++) {
            GolTexture* tex = this->vfunc11(i);
            if (tex->unk22 & 1) {
                continue;
            }
            this->source->vfunc1(i, &info);
            u16 flags = info.flags;
            if (this->device->vfunc68()) {
                flags |= 0x40;
            }
            if ((flags & 0x20) && (this->device->flags & 0x200)) {
                flags |= 0x80;
            }
            tex->flags = flags;
            s32 unk34 = info.unk20;
            tex->unk34 = unk34;
            tex->unk30 = info.color;
            tex->unk30.a = 0;
            tex->flags |= 0x800;
            this->device->vfunc4(&info.format, &format, tex->flags & 0x20);
            this->vfunc7(i, &format, info.width, info.height);
            this->source->vfunc2(i, 0, tex);
        }
    } else {
        for (; i < this->count; i++) {
            GolTexture* tex = this->vfunc11(i);
            if (tex->unk22 & 1) {
                continue;
            }
            texName = tex->unk38;
            if (texName.data[0] == 0) {
                continue;
            }
            memcpy(path, &texName, sizeof(texName));
            path[8] = 0;

            GolImgFile* img;
            if (tex->flags & 8) {
                img = &D_8006F630;
            } else {
                img = &D_80070508;
            }
            img->vfunc3(path);
            tex->vfunc16(this->device, img);
            img->vfunc4();
        }
    }
}

void func_80028CE8(s32 value) {
    D_80070B80 = value;
}

void Unk_800023D0::vfunc5() {
}

void Unk_800023D0::vfunc4() {
}

void Unk_800023D0::vfunc3() {
    this->count = 0;
    if (this->device != NULL) {
        this->device->func_80026630((Unk_80024F30*)this);
        this->device = NULL;
    }
    if (this->entries != NULL) {
        this->GolNameTable::vfunc3();
    }
}

void Unk_800023D0::vfunc10(GolRenderDevice* device, u32 count) {
    if (this->device) {
        this->vfunc3();
    }
    this->device = device;
    device->func_8002668C((Unk_80024F30*)this);
    this->count = count;
    this->GolNameTable::vfunc2(count);
    this->vfunc6();
}

void Unk_800023D0::vfunc9(GolRenderDevice* device, Unk_80028A38* source, u32 count) {
    if (this->device) {
        this->vfunc3();
    }
    this->device = device;
    device->func_8002668C((Unk_80024F30*)this);
    this->source = source;
    this->count = count;
    this->vfunc6();
    if (D_80070B80) {
        this->func_80028A38();
    }
}

Unk_800023D0::~Unk_800023D0() {
    this->vfunc3();
}

Unk_800023D0::Unk_800023D0() {
    this->device = NULL;
    this->next = NULL;
    this->source = NULL;
    this->count = 0;
}
