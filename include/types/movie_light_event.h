#ifndef MOVIE_LIGHT_EVENT_H
#define MOVIE_LIGHT_EVENT_H

// The vtable stays asm (D_8012C920) while the destructor keeps its placeholder.
#pragma interface

#include "common.h"
#include "types/movie_event.h"
#include "types/unk_801476D4.h"

class GolFileParser;

// A movie's light event (movie_light_event; `.cdb` token 0x3A): while it runs, `light` is one of the
// movie's lights; it can flicker, on for `onTime` and off for `offTime` milliseconds.
class MovieLightEvent : public MovieEvent {
  public:
    /* 0x20 */ Unk_801476D4 light;
    /* 0x30 */ u32 onTime;
    /* 0x34 */ u32 offTime;
    /* 0x38 */ u32 countdown;
    /* 0x3C */ u8 flags;                // 1 flickers, 2 on
    /* 0x40 */ Movie* movie;

    // The ROM's destructor is the implicit one; declared while its row keeps its placeholder.
    virtual ~MovieLightEvent();
    void update(s32 dt);
    void begin(Movie* movie, MovieListener* listener);
    void stop(Movie* movie, MovieListener* listener);

    void read(GolFileParser* p);
};
SIZE_ASSERT(MovieLightEvent, 0x44);

#endif
