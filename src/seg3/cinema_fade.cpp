#include "common.h"
#include "types/cinema_fade.h"
#include "types/screen_fade_pool.h"
#include "types/screen_fade.h"
#include "types/gol_file_parser.h"
#include "types/render/gol_render_device.h"
#include "ids/tokens/ceb.h"

// Parses the element's block: Duration, Direction (In/Out), Material name, Color and the common
// tokens; then looks the material up.
void CinemaFade::parseFade(GolFileParser* parser, CinemaScene* player, ScreenFadePool* pool, GolRenderDevice* dev) {
    char name[8];
    u32 token;

    this->pool = pool;
    name[0] = '\0';
    parser->expectToken(TOKEN_OPEN_BRACE);
    while ((token = parser->nextToken()) != TOKEN_CLOSE_BRACE) {
        switch (token) {
            case CEB_Duration:
                duration = parser->readInt();
                break;
            case CEB_Direction:
                switch (parser->nextToken()) {
                    case CEB_In:
                        flags |= CINEFADE_IN;
                        break;
                    case CEB_Out:
                        flags |= CINEFADE_OUT;
                        break;
                    default:
                        parser->parseError(PARSEERR_SYNTAX);
                        break;
                }
                break;
            case CEB_Material:
                parser->nextToken();
                strncpy(name, (char*)parser->stringValue, 8);
                break;
            case CEB_Color:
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

CinemaFade::CinemaFade() {
    initFade();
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

void CinemaFade::begin() {
    if (flags & CINEFADE_IN) {
        fade = pool->startFade(duration, TRUE, material, NULL);
    } else if (flags & CINEFADE_OUT) {
        fade = pool->startFade(duration, FALSE, material, NULL);
    }
    if (fade != NULL) {
        fade->color = color;
    }
}

void CinemaFade::stop() {
    if (fade != NULL) {
        pool->stopFade(fade);
        fade = NULL;
    }
}

// Forgets the fade once it has finished.
void CinemaFade::pollFade() {
    if (fade != NULL && !(fade->flags & 1)) {
        fade = NULL;
    }
}

// The implicit destructor (_._10CinemaFade) and the vtable are emitted here.
