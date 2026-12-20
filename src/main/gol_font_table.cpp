#include "common.h"
#include "types/gol_bin_parser.h"
#include "types/render/gol_render_device.h"
#include "types/gol_font_table.h"
#include "types/gol_text_parser.h"
#include "src/main/pak_note_name.h"
#include "ids/tokens/fdb.h"

void GolFontTable::load(GolRenderDevice* device, const char* name, s32 useBinaryParser) {
    u16 chars[100];
    Bytes8 fontName;
    ColorRGBA color;
    ColorRGBA color2;
    u16 count;

    if (this->count != 0) {
        this->clear();
    }
    this->device = device;
    device->addFontSet(this);

    GolFileParser* file;
    if (useBinaryParser) {
        file = new GolBinParser();
        if (!file)
            __assert("", NULL, 0, NULL);
        file->setExtension(".fdb");
    } else {
        file = new GolFontTableTextParser();
        if (!file)
            __assert("", NULL, 0, NULL);
    }

    file->selectDriver(name);
    file->expectToken(FDB_Font);
    if ((this->count = file->beginArray()) == 0) {
        file->close();
        delete file;
        return;
    }

    this->GolNameTable::init(this->count);
    this->allocArrays();
    for (u32 i = 0; i < this->count; i++) {
        u16 flags;
        s32 token;

        file->expectToken(FDB_Font);
        GolFontBase* font = this->getFont(i);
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
                case FDB_Bmp:
                    flags = (flags | TEXTURE_BMP) & ~TEXTURE_TGA;
                    break;
                case FDB_Tga:
                    flags = (flags | TEXTURE_TGA) & ~TEXTURE_BMP;
                    break;
                case FDB_ColorKey:
                    flags |= TEXTURE_COLOR_KEYED;
                    color.r = file->readInt();
                    color.g = file->readInt();
                    color.b = file->readInt();
                    break;
                case FDB_Spacing:
                    font->spacing = file->readInt();
                    break;
                case FDB_Chars:
                    this->readCharList(file, chars, &count);
                    this->numChars[i] = count;
                    this->allocCharSet(i);
                    memcpy(this->chars[i], chars, count * sizeof(u16));
                    this->chars[i][count] = 0;
                    if (!this->charSets[i].attachBuffer(this->chars[i], this->numChars[i] + 1))
                        __assert("", NULL, 0, NULL);
                    break;
                case FDB_Color:
                    color2.r = file->readInt();
                    color2.g = file->readInt();
                    color2.b = file->readInt();
                    break;
                default:
                    file->parseError(PARSEERR_SYNTAX);
                    break;
            }
        }
        font->imageName.raw = fontName;
        font->flags = flags;
        font->color = color2;
        if (flags & TEXTURE_COLOR_KEYED) {
            font->colorKey = color;
            font->flags |= TEXTURE_COLOR_KEY_SET;
        }
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
    file->close();
    delete file;
    this->buildFonts();
}

void GolFontTable::readCharList(GolFileParser* file, u16* chars, u16* count) {
    char buf[4];
    s32 token;
    u32 ch;

    *count = 0;
    if (file->nextToken() != TOKEN_OPEN_BRACKET) {
        file->parseError(PARSEERR_EXPECTED_OPEN_BRACKET);
    }
    while ((token = file->nextToken()) != TOKEN_CLOSE_BRACKET) {
        switch (token) {
            case TOKEN_STRING:
                if (strlen((char*)file->stringValue) >= 2) {
                    file->parseError(PARSEERR_SYNTAX);
                }
                strncpy(buf, (char*)file->stringValue, 1);
                ch = (u8)buf[0];
                chars[*count] = ch;
                break;
            case TOKEN_INT:
                ch = file->intValue;
                if (ch > 0xFFFF) {
                    file->parseError(PARSEERR_SYNTAX);
                }
                chars[*count] = ch;
                break;
            default:
                file->parseError(PARSEERR_SYNTAX);
                break;
        }
        (*count)++;
    }
}

GolFontTable::GolFontTable() {
    this->device = NULL;
    this->count = 0;
}

GolFontTable::~GolFontTable() {
    this->clear();
}

void GolFontTable::buildFonts() {
    for (u32 i = 0; i < this->count; i++) {
        this->getFont(i)->createFromTable(this->device, &this->charSets[i], this->numChars[i]);
    }
}

void GolFontTable::clear() {
    this->count = 0;
    if (this->device != NULL) {
        this->device->removeFontSet(this);
        this->device = NULL;
    }
    if (this->entries != NULL) {
        this->GolNameTable::clear();
    }
}

void GolFontTable::invalidate() {
}

void GolFontTable::restore() {
}
