#include "common.h"
#include "types/cinema_text.h"
#include "types/cinema_scene.h"
#include "types/gol_file_parser.h"
#include "types/gol_font_base.h"
#include "types/gol_string_table.h"
#include "types/render/gol_render_device.h"
#include "src/main/game_main.h"
#include "src/main/operator_new.h"
#include "src/seg3/cinema_text.h"
#include "ids/tokens/ceb.h"

s32 gCinemaTextHeapId = -1;

// Parses the text's block: StringEntry, text (String), Font name and the screen element's
// tokens.
void CinemaText::parseText(GolFileParser* parser, CinemaScene* player, GolRenderDevice* dev) {
    u32 token;

    parser->expectToken(TOKEN_OPEN_BRACE);
    flags = SCREENELEM_CENTER_X | SCREENELEM_CENTER_Y;
    while ((token = parser->nextToken()) != TOKEN_CLOSE_BRACE) {
        switch (token) {
            case CEB_StringEntry:
                stringTable = parser->readInt();
                stringIndex = parser->readInt();
                break;
            case CEB_String: {
                char* str;

                parser->nextToken();
                str = (char*)parser->stringValue;
                Heap_PushId(gCinemaTextHeapId);
                text = new char[strlen(str) + 1];
                Heap_PopId();
                if (text == NULL) {
                    __assert("", 0, 0, 0);
                }
                strcpy(text, str);
                break;
            }
            case CEB_Font:
                parser->nextToken();
                strncpy(name, (char*)parser->stringValue, 8);
                break;
            default:
                parseScreenToken(parser, token, player, dev);
                break;
        }
    }
    if (name[0] == '\0') {
        parser->parseError(PARSEERR_EXPECTED_KEYWORD);
    }
}

void CinemaText_SetHeapId(s32 heap) {
    gCinemaTextHeapId = heap;
}

CinemaText::CinemaText() {
    initText();
}

CinemaText::~CinemaText() {
    resetText();
}

void CinemaText::initText() {
    text = NULL;
    font = NULL;
    name[0] = '\0';
    stringTable = 0;
    stringIndex = 0;
    initScreen();
}

// Fetches the string-table entry (unless the element has its own text) and finds the font.
void CinemaText::bindText(CinemaScene* player, GolRenderDevice* dev) {
    char msg[64];

    if (text == NULL) {
        if (player->stringTableCount <= (u32)stringTable) {
            __assert("", 0, 0, 0);
        }
        player->getStringTable((u16)stringTable)->copyTo(&string, stringIndex);
    }
    font = dev->findFont(name);
    if (font == NULL) {
        strncpy(msg, name, 8);
        msg[8] = '\0';
        strcat(msg, ": Unable to find font");
        __assert("", 0, 0, 0);
    }
}

static inline void clearString(GolString* s) {
    s->data = NULL;
    s->length = 0;
    s->start = 0;
    s->capacity = 0;
}

void CinemaText::resetText() {
    clearString(&string);
    if (text != NULL) {
        delete[] text;
    }
    text = NULL;
    font = NULL;
    name[0] = '\0';
    stringTable = 0;
    stringIndex = 0;
    initScreen();
    reset();
}

void CinemaText::measure(s32* width, s32* height) {
    if (text != NULL) {
        font->measureCString((u8*)text, width, height);
    } else {
        font->measureString(&string, width, height);
    }
}

// Draws the text into the rectangle, tinted while the element has a colour.
void CinemaText::drawContent(GolRenderDevice* dev, s32 x, s32 y, s32 w, s32 h, f32 scaleX,
                          f32 scaleY) {
    ColorRGBA white;

    if (flags & SCREENELEM_HAS_COLOR) {
        font->color = color;
    }
    if (text != NULL) {
        dev->drawCString(text, font, x, y, scaleX, scaleY, 0, 0);
    } else {
        dev->drawString(&string, font, x, y, scaleX, scaleY, 0, 0);
    }
    if (flags & SCREENELEM_HAS_COLOR) {
        white.r = 0xFF;
        white.g = 0xFF;
        white.b = 0xFF;
        white.a = 0xFF;
        font->color = white;
    }
}
