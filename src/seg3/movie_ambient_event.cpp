#include "common.h"
#include "types/movie_ambient_event.h"
#include "types/gol_movie_set.h"
#include "types/gol_file_parser.h"
#include "types/surface/color.h"
#include "ids/tokens/cdb.h"

void MovieAmbientEvent::begin(Movie* movie, MovieListener* listener) {
    countdown = onTime;
    flags |= MOVIELIGHT_ON;
    movie->setAmbient(&color);
    MovieEvent::begin(movie, listener);
    if (listener != NULL) {
        listener->onAmbientStart(movie, this, this);
    }
    this->movie = movie;
}

void MovieAmbientEvent::stop(Movie* movie, MovieListener* listener) {
    movie->removeAmbient(&color);
    MovieEvent::stop(movie, listener);
    if (listener != NULL) {
        listener->onAmbientStop(movie, this, this);
    }
    this->movie = NULL;
}

void MovieAmbientEvent::update(s32 dt) {
    if (flags & MOVIELIGHT_FLICKERS) {
        if (countdown < (u32)dt) {
            if (flags & MOVIELIGHT_ON) {
                flags &= ~MOVIELIGHT_ON;
                countdown = offTime;
                movie->removeAmbient(&color);
            } else {
                flags |= MOVIELIGHT_ON;
                countdown = onTime;
                movie->setAmbient(&color);
            }
        } else {
            countdown -= dt;
        }
    }
    MovieEvent::update(dt);
}

// Reads the event: `Ambient name { Start start Duration duration Color r g b Flicker on off }`
// (the flicker times in frames of 1/30 s).
void MovieAmbientEvent::read(GolFileParser* p) {
    ColorRGBA c;
    u32 duration = 0;
    u32 token;

    movie = NULL;
    onTime = 0;
    offTime = 0;
    countdown = 0;
    flags = 0;
    p->expectToken(CDB_Ambient);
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
                color.set(*(PackedColor*)&c);
                break;
            case CDB_Flicker:
                onTime = (s32)(p->readInt() * 33.333328f);
                offTime = (s32)(p->readInt() * 33.333328f);
                flags |= MOVIELIGHT_FLICKERS;
                break;
        }
    }
    end = start + duration;
}
