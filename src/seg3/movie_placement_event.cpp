#include "common.h"
#include "types/movie_placement_event.h"
#include "types/gol_file_parser.h"

#ifndef NON_MATCHING
INCLUDE_RODATA("src/seg3/movie_placement_event", _vt.19MoviePlacementEvent);
#endif

// Reads the event: `0x37 name { 0x2B start 0x2C duration 0x33 x y z 0x34 ax ay az bx by bz }`.
void MoviePlacementEvent::read(GolFileParser* p) {
    u32 duration;
    u32 token;

    p->expectToken(0x37);
    duration = 0;
    p->nextToken();
    strncpy(name, (char*)p->stringValue, 8);
    p->expectToken(5);
    while ((token = p->nextToken()) != 6) {
        switch (token) {
            case 0x2B:
                start = p->readInt();
                break;
            case 0x2C:
                duration = p->readInt();
                break;
            case 0x33:
                pos.x = p->readFloat();
                pos.y = p->readFloat();
                pos.z = p->readFloat();
                break;
            case 0x34:
                vecA.x = p->readFloat();
                vecA.y = p->readFloat();
                vecA.z = p->readFloat();
                vecB.x = p->readFloat();
                vecB.y = p->readFloat();
                vecB.z = p->readFloat();
                break;
        }
    }
    end = start + duration;
}

void MoviePlacementEvent::stop(Movie* movie, MovieListener* listener) {
    MovieEvent::stop(movie, listener);
    if (listener != NULL) {
        listener->onPlacementStop(movie, this, this);
    }
}

void MoviePlacementEvent::begin(Movie* movie, MovieListener* listener) {
    MovieEvent::begin(movie, listener);
    if (listener != NULL) {
        listener->onPlacementStart(movie, this, this);
    }
}

void MoviePlacementEvent::resetPlacement() {
    pos.x = 0;
    pos.y = 0;
    pos.z = 0;
    vecA.y = 0;
    vecA.z = 0;
    vecB.x = 0;
    vecB.y = 0;
    vecA.x = 1.0f;
    vecB.z = 1.0f;
}

void MoviePlacementEvent::initPlacement() {
    pos.x = 0;
    pos.y = 0;
    pos.z = 0;
    vecA.y = 0;
    vecA.z = 0;
    vecB.x = 0;
    vecB.y = 0;
    vecA.x = 1.0f;
    vecB.z = 1.0f;
}

MoviePlacementEvent::~MoviePlacementEvent() {
    resetPlacement();
}

MoviePlacementEvent::MoviePlacementEvent() {
    initPlacement();
}

void MoviePlacementEvent::getOrientation(Vec3f* a, Vec3f* b) {
    *a = vecA;
    *b = vecB;
}

void MoviePlacementEvent::getPosition(Vec3f* out) {
    *out = pos;
}
