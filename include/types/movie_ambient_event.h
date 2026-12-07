#ifndef MOVIE_AMBIENT_EVENT_H
#define MOVIE_AMBIENT_EVENT_H

// The vtable stays asm (D_8012C9A8) while the destructor keeps its placeholder.
#pragma interface

#include "common.h"
#include "types/movie_event.h"
#include "types/gol_img_file_writer.h"

class GolFileParser;

// A movie's ambient-colour event (tu_108B60; `.cdb` token 0x35): while it runs, `color` is the
// movie's ambient colour; it can flicker like a light (MovieLightEvent).
class MovieAmbientEvent : public MovieEvent {
  public:
    /* 0x20 */ PackedColor color;
    /* 0x24 */ u32 onTime;
    /* 0x28 */ u32 offTime;
    /* 0x2C */ u32 countdown;
    /* 0x30 */ u8 flags;                // 1 flickers, 2 on
    /* 0x34 */ Movie* movie;

    // The ROM's destructor is the implicit one; declared while its row keeps its placeholder.
    virtual ~MovieAmbientEvent();
    void update(s32 dt);
    void begin(Movie* movie, MovieListener* listener);
    void stop(Movie* movie, MovieListener* listener);

    void read(GolFileParser* p);
};
SIZE_ASSERT(MovieAmbientEvent, 0x38);

#endif
