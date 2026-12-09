#include "common.h"
#include "types/movie_placement_event.h"
#include "types/gol_file_parser.h"
#include "ids/tokens/cdb.h"

#ifndef NON_MATCHING
INCLUDE_RODATA("src/seg3/movie_placement_event", _vt.19MoviePlacementEvent);
#endif

// Reads the event: `Placement name { Start start Duration duration Position x y z Orientation
// ax ay az bx by bz }`.
void MoviePlacementEvent::read(GolFileParser* p) {
    u32 duration;
    u32 token;

    p->expectToken(CDB_Placement);
    duration = 0;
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
            case CDB_Position:
                pos.x = p->readFloat();
                pos.y = p->readFloat();
                pos.z = p->readFloat();
                break;
            case CDB_Orientation:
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
