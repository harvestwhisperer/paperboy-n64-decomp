#ifndef MOVIE_CAMERA_EVENT_H
#define MOVIE_CAMERA_EVENT_H

// The vtable stays asm (D_8012C898) while the destructor keeps its placeholder.
#pragma interface

#include "common.h"
#include "types/movie_event.h"

class GolFileParser;
struct GolCameraBase;
class GolMovieSet;

// A movie's camera event (movie_camera_event; `.cdb` token 0x29): while it runs, the world camera named
// `cameraName` is on top of the movie's camera stack, optionally playing animation `anim` of
// the model it follows.
class MovieCameraEvent : public MovieEvent {
  public:
    /* 0x20 */ GolCameraBase* camera;   // found by name when the event first starts
    /* 0x24 */ char cameraName[8];
    /* 0x2C */ GolMovieSet* set;
    /* 0x30 */ s32 anim;                // -1: none

    MovieCameraEvent();
    // The ROM's destructor is the implicit one; declared while its row keeps its placeholder.
    virtual ~MovieCameraEvent();
    void update(s32 dt);
    void begin(Movie* movie, MovieListener* listener);
    void stop(Movie* movie, MovieListener* listener);

    void read(GolMovieSet* set, GolFileParser* p);
    GolCameraBase* getCamera();
};
SIZE_ASSERT(MovieCameraEvent, 0x34);

#endif
