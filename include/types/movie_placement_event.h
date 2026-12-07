#ifndef MOVIE_PLACEMENT_EVENT_H
#define MOVIE_PLACEMENT_EVENT_H

// The vtable stays asm (D_8012CB30) while the destructor keeps its placeholder.
#pragma interface

#include "common.h"
#include "types/vector.h"
#include "types/movie_event.h"

class GolFileParser;

// A movie event (movie_placement_event; `.cdb` token 0x37) that carries a position (token 0x33) and two
// vectors (token 0x34; by default (1, 0, 0) and (0, 0, 1)). The movie only starts and stops
// it; its listener reads the vectors.
class MoviePlacementEvent : public MovieEvent {
  public:
    /* 0x20 */ Vec3f pos;
    /* 0x2C */ Vec3f vecA;
    /* 0x38 */ Vec3f vecB;

    MoviePlacementEvent();
    virtual ~MoviePlacementEvent();
    void begin(Movie* movie, MovieListener* listener);
    void stop(Movie* movie, MovieListener* listener);

    void read(GolFileParser* p);
    void resetPlacement();
    void initPlacement();
    void getOrientation(Vec3f* a, Vec3f* b);
    void getPosition(Vec3f* out);
};
SIZE_ASSERT(MoviePlacementEvent, 0x44);

#endif
