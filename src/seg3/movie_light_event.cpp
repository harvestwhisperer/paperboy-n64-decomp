#include "common.h"
#include "types/movie_light_event.h"
#include "types/gol_movie_set.h"
#include "types/gol_file_parser.h"
#include "types/surface/color.h"
#include "ids/tokens/cdb.h"

void MovieLightEvent::begin(Movie* movie, MovieListener* listener) {
    countdown = onTime;
    flags |= MOVIELIGHT_ON;
    movie->addLight(&light);
    MovieEvent::begin(movie, listener);
    if (listener != NULL) {
        listener->onLightStart(movie, this, this);
    }
    this->movie = movie;
}

void MovieLightEvent::stop(Movie* movie, MovieListener* listener) {
    movie->removeLight(&light);
    MovieEvent::stop(movie, listener);
    if (listener != NULL) {
        listener->onLightStop(movie, this, this);
    }
    this->movie = NULL;
}

void MovieLightEvent::update(s32 dt) {
    if (flags & MOVIELIGHT_FLICKERS) {
        if (countdown < (u32)dt) {
            if (flags & MOVIELIGHT_ON) {
                flags &= ~MOVIELIGHT_ON;
                countdown = offTime;
                movie->removeLight(&light);
            } else {
                flags |= MOVIELIGHT_ON;
                countdown = onTime;
                movie->addLight(&light);
            }
        } else {
            countdown -= dt;
        }
    }
    MovieEvent::update(dt);
}

// Reads the event: `Light name { Start start Duration duration Color r g b Direction x y z
// Flicker on off }` (the flicker times in frames of 1/30 s).
void MovieLightEvent::read(GolFileParser* p) {
    Vec3f dir;
    ColorRGBA c;
    u32 duration = 0;
    f32 frameMs;
    u32 token;

    movie = NULL;
    onTime = 0;
    offTime = 0;
    countdown = 0;
    flags = 0;
    p->expectToken(CDB_Light);
    frameMs = 33.333328f;
    p->nextToken();
    strncpy(name, (char*)p->stringValue, 8);
    p->expectToken(TOKEN_OPEN_BRACE);
    while ((token = p->nextToken()) != TOKEN_CLOSE_BRACE) {
        switch (token) {
            case CDB_Start:
                start = p->readInt();
                break;
            case CDB_Duration:
                duration = p->readInt();
                break;
            case CDB_Color:
                c.r = p->readInt();
                c.g = p->readInt();
                c.b = p->readInt();
                c.a = 0xFF;
                light.color.set(*(PackedColor*)&c);
                break;
            case CDB_Direction:
                dir.x = p->readFloat();
                dir.y = p->readFloat();
                dir.z = p->readFloat();
                light.setDirection(&dir);
                break;
            case CDB_Flicker:
                onTime = (s32)(p->readInt() * frameMs);
                offTime = (s32)(p->readInt() * frameMs);
                flags |= MOVIELIGHT_FLICKERS;
                break;
        }
    }
    end = start + duration;
}
