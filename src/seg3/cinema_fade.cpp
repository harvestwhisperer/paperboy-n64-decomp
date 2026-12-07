#include "common.h"
#include "types/cinema_fade.h"
#include "types/screen_fade_pool.h"
#include "types/screen_fade.h"
#include "types/gol_file_parser.h"
#include "types/render/gol_render_device.h"

// Parses the element's block: duration (0x61), direction (0x62), material name (0x65), colour
// (0x66) and the common tokens; then looks the material up.
void CinemaFade::parseFade(GolFileParser* parser, CinemaScene* player, ScreenFadePool* pool, GolRenderDevice* dev) {
    char name[8];
    u32 token;

    this->pool = pool;
    name[0] = '\0';
    parser->expectToken(5);
    while ((token = parser->nextToken()) != 6) {
        switch (token) {
            case 0x61:
                duration = parser->readInt();
                break;
            case 0x62:
                switch (parser->nextToken()) {
                    case 0x63:
                        flags |= 1;
                        break;
                    case 0x64:
                        flags |= 2;
                        break;
                    default:
                        parser->parseError(0);
                        break;
                }
                break;
            case 0x65:
                parser->nextToken();
                strncpy(name, (char*)parser->stringValue, 8);
                break;
            case 0x66:
                color.r = parser->readInt();
                color.g = parser->readInt();
                color.b = parser->readInt();
                break;
            default:
                parseModel(parser, player, token);
                break;
        }
    }
    if (name[0] != '\0') {
        material = dev->findMaterial(name);
    }
}

// Forgets the fade once it has finished.
void CinemaFade::pollFade() {
    if (fade != NULL && !(fade->flags & 1)) {
        fade = NULL;
    }
}

void CinemaFade::stop() {
    if (fade != NULL) {
        pool->stopFade(fade);
        fade = NULL;
    }
}

void CinemaFade::begin() {
    if (flags & 1) {
        fade = pool->startFade(duration, TRUE, material, NULL);
    } else if (flags & 2) {
        fade = pool->startFade(duration, FALSE, material, NULL);
    }
    if (fade != NULL) {
        fade->color = color;
    }
}

void CinemaFade::resetFade() {
    pool = NULL;
    material = NULL;
    fade = NULL;
    duration = 0;
    flags = 0;
    color.r = 0;
    color.g = 0;
    color.b = 0;
    color.a = 0;
    reset();
}

void CinemaFade::initFade() {
    pool = NULL;
    material = NULL;
    fade = NULL;
    duration = 0;
    flags = 0;
    color.r = 0;
    color.g = 0;
    color.b = 0;
    color.a = 0;
}

INCLUDE_RODATA("src/seg3/cinema_fade", _vt.10CinemaFade);

CinemaFade::CinemaFade() {
    initFade();
}

// The compiler's implicit destructor (_._10CinemaFade), emitted with the vtable.
INCLUDE_ASM("src/seg3/cinema_fade", _._10CinemaFade);
