#include "common.h"
#include "types/gol_bin_parser.h"
#include "types/render/gol_render_device.h"
#pragma implementation "unk_80001498.h"
#include "types/unk_80001498.h"
#include "types/unk_800400C0.h"
#include "src/main/tu_7FE0.h"

void Unk_80001498::vfunc9(GolRenderDevice* device, const char* name, s32 useBinaryParser) {
    u16 chars[100];
    GolFontBase_Bytes8 fontName;
    ColorRGBA color;
    ColorRGBA color2;
    u16 count;

    if (this->count != 0) {
        this->vfunc3();
    }
    this->device = device;
    device->func_8002682C((Unk_80024F30*)this);

    GolFileParser* file;
    if (useBinaryParser) {
        file = new GolBinParser();
        if (!file)
            __assert("", NULL, 0, NULL);
        file->setExtension(".fdb");
    } else {
        file = new Unk_800013E8();
        if (!file)
            __assert("", NULL, 0, NULL);
    }

    file->selectDriver(name);
    file->expectToken(0x27);
    if ((this->count = file->beginArray()) == 0) {
        file->close();
        delete file;
        return;
    }

    this->GolNameTable::vfunc2(this->count);
    this->vfunc4();
    for (u32 i = 0; i < this->count; i++) {
        u16 flags;
        s32 token;

        file->expectToken(0x27);
        GolFontBase* font = this->vfunc10(i);
        flags = 0;
        file->nextToken();
        strncpy((char*)fontName.b, (char*)file->stringValue, sizeof(fontName));
        this->addName((char*)fontName.b, font);

        file->expectToken(TOKEN_OPEN_BRACE);
        color.r = 0;
        color.g = 0;
        color.b = 0;
        color.a = 0xFF;
        color2.r = 0xFF;
        color2.g = 0xFF;
        color2.b = 0xFF;
        color2.a = 0xFF;
        while ((token = file->nextToken()) != TOKEN_CLOSE_BRACE) {
            switch (token) {
                case 0x28:
                    flags = (flags | 8) & ~0x10;
                    break;
                case 0x29:
                    flags = (flags | 0x10) & ~8;
                    break;
                case 0x2A:
                    flags |= 0x20;
                    color.r = file->readInt();
                    color.g = file->readInt();
                    color.b = file->readInt();
                    break;
                case 0x2C:
                    font->unk1C = file->readInt();
                    break;
                case 0x2B:
                    this->func_800171D0(file, chars, &count);
                    this->numChars[i] = count;
                    this->vfunc5(i);
                    memcpy(this->chars[i], chars, count * sizeof(u16));
                    this->chars[i][count] = 0;
                    if (!this->charSets[i].func_800106BC(this->chars[i], this->numChars[i] + 1))
                        __assert("", NULL, 0, NULL);
                    break;
                case 0x2D:
                    color2.r = file->readInt();
                    color2.g = file->readInt();
                    color2.b = file->readInt();
                    break;
                default:
                    file->parseError(0);
                    break;
            }
        }
        font->unk2C.raw = fontName;
        font->unk28 = flags;
        font->unk38 = color2;
        if (flags & 0x20) {
            font->unk34 = color;
            font->unk28 |= 0x800;
        }
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
    file->close();
    delete file;
    this->func_80017398();
}

void Unk_80001498::func_800171D0(GolFileParser* file, u16* chars, u16* count) {
    char buf[4];
    s32 token;
    u32 ch;

    *count = 0;
    if (file->nextToken() != TOKEN_OPEN_BRACKET) {
        file->parseError(TOKEN_OPEN_BRACKET);
    }
    while ((token = file->nextToken()) != TOKEN_CLOSE_BRACKET) {
        switch (token) {
            case TOKEN_STRING:
                if (strlen((char*)file->stringValue) >= 2) {
                    file->parseError(0);
                }
                strncpy(buf, (char*)file->stringValue, 1);
                ch = (u8)buf[0];
                chars[*count] = ch;
                break;
            case TOKEN_INT:
                ch = file->intValue;
                if (ch > 0xFFFF) {
                    file->parseError(0);
                }
                chars[*count] = ch;
                break;
            default:
                file->parseError(0);
                break;
        }
        (*count)++;
    }
}

void Unk_80001498::vfunc8() {
}

void Unk_80001498::vfunc7() {
}

void Unk_80001498::vfunc3() {
    this->count = 0;
    if (this->device != NULL) {
        this->device->func_800267D0((Unk_80024F30*)this);
        this->device = NULL;
    }
    if (this->entries != NULL) {
        this->GolNameTable::vfunc3();
    }
}

void Unk_80001498::func_80017398() {
    for (u32 i = 0; i < this->count; i++) {
        this->vfunc10(i)->func_80019BE8(this->device, &this->charSets[i], this->numChars[i]);
    }
}

Unk_80001498::~Unk_80001498() {
    this->vfunc3();
}

Unk_80001498::Unk_80001498() {
    this->device = NULL;
    this->count = 0;
}
