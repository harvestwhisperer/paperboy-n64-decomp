#include "common.h"
#include "types/unk_80129D10.h"
#include "types/unk_8012D950.h"
#include "types/gol_file_parser.h"
#include "types/gol_font_base.h"
#include "types/gol_string_table.h"
#include "types/render/gol_render_device.h"
#include "src/main/tu_8260.h"
#include "src/main/tu_4BF90.h"
#include "src/seg3/tu_F5C80.h"
#include "src/seg3/tu_FB4B0.h"

// Parses the text's block: string-table entry (0x40), text (0x41), font name (0x42) and the
// screen element's tokens.
void Unk_80129D10::func_80133180(GolFileParser* parser, Unk_8012D950* player, GolRenderDevice* dev) {
    u32 token;

    parser->expectToken(5);
    flags = 3;
    while ((token = parser->nextToken()) != 6) {
        switch (token) {
            case 0x40:
                unk50 = parser->readInt();
                unk6C = parser->readInt();
                break;
            case 0x41: {
                char* str;

                parser->nextToken();
                str = (char*)parser->stringValue;
                func_8004B3BC(D_801481B0);
                text = new char[strlen(str) + 1];
                func_8004B390();
                if (text == NULL) {
                    __assert("", 0, 0, 0);
                }
                strcpy(text, str);
                break;
            }
            case 0x42:
                parser->nextToken();
                strncpy(name, (char*)parser->stringValue, 8);
                break;
            default:
                func_801314D0(parser, token, player, dev);
                break;
        }
    }
    if (name[0] == '\0') {
        parser->parseError(0x13);
    }
}

// Draws the text into the rectangle, tinted while the element has a colour.
void Unk_80129D10::vfunc9(GolRenderDevice* dev, s32 x, s32 y, s32 w, s32 h, f32 scaleX,
                          f32 scaleY) {
    ColorRGBA white;

    if (flags & 0x100) {
        font->unk38 = color;
    }
    if (text != NULL) {
        dev->vfunc26(text, font, x, y, scaleX, scaleY, 0, 0);
    } else {
        dev->vfunc27(&string, font, x, y, scaleX, scaleY, 0, 0);
    }
    if (flags & 0x100) {
        white.r = 0xFF;
        white.g = 0xFF;
        white.b = 0xFF;
        white.a = 0xFF;
        font->unk38 = white;
    }
}

void Unk_80129D10::vfunc8(s32* width, s32* height) {
    if (text != NULL) {
        font->func_80019408((u8*)text, width, height);
    } else {
        font->func_80019520(&string, width, height);
    }
}

static inline void clearString(GolString* s) {
    s->data = NULL;
    s->length = 0;
    s->unk6 = 0;
    s->capacity = 0;
}

void Unk_80129D10::func_80133464() {
    clearString(&string);
    if (text != NULL) {
        delete[] text;
    }
    text = NULL;
    font = NULL;
    name[0] = '\0';
    unk50 = 0;
    unk6C = 0;
    func_80131AF0();
    func_8012D5A4();
}

// Fetches the string-table entry (unless the element has its own text) and finds the font.
void Unk_80129D10::func_801334D0(Unk_8012D950* player, GolRenderDevice* dev) {
    char msg[0x40];

    if (text == NULL) {
        if (player->stringTableCount <= (u32)unk50) {
            __assert("", 0, 0, 0);
        }
        func_80130858(player, unk50)->copyTo(&string, unk6C);
    }
    font = dev->func_8002676C(name);
    if (font == NULL) {
        strncpy(msg, name, 8);
        msg[8] = '\0';
        strcat(msg, ": Unable to find font");
        __assert("", 0, 0, 0);
    }
}

void Unk_80129D10::func_801335A8() {
    text = NULL;
    font = NULL;
    name[0] = '\0';
    unk50 = 0;
    unk6C = 0;
    func_80131AF0();
}

// The stub lacks the vtable's 8-byte alignment.
__asm__(".pushsection .rodata\n    .align 3\n.popsection\n");

INCLUDE_RODATA("src/seg3/tu_FB4B0", D_80129D10);

#ifdef NON_MATCHING
Unk_80129D10::~Unk_80129D10() {  // differs: matches; needs its atlas name (_._12Unk_80129D10)
    func_80133464();
}
#else
INCLUDE_ASM("src/seg3/tu_FB4B0", func_801335D4);
#endif

#ifdef NON_MATCHING
Unk_80129D10::Unk_80129D10() {  // differs: matches; needs its atlas name (__12Unk_80129D10)
    func_801335A8();
}
#else
INCLUDE_ASM("src/seg3/tu_FB4B0", func_80133628);
#endif

void func_8013366C(s32 heap) {
    D_801481B0 = heap;
}
