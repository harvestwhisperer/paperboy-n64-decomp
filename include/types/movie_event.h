#ifndef MOVIE_EVENT_H
#define MOVIE_EVENT_H

#include "common.h"

class Movie;
class MovieListener;
class GolRenderDevice;
class MovieCameraEvent;
class MovieModelEvent;
class MoviePlacementEvent;
class MovieAmbientEvent;
class MovieLightEvent;

// MovieAmbientEvent::flags and MovieLightEvent::flags bits.
#define MOVIELIGHT_FLICKERS 0x1
#define MOVIELIGHT_ON 0x2

// A movie event (movie_event): a named span of a movie's time line, read from a `.cdb` file and
// started and stopped by the movie (Movie) as its time passes `start` and `end`.
// While it runs it is on the movie's list of active events (`prev`/`next`). Subclasses:
// cameras (MovieCameraEvent), models (MovieModelEvent), MoviePlacementEvent, ambient colours (MovieAmbientEvent)
// and lights (MovieLightEvent).
class MovieEvent {
  public:
    /* 0x00 */ char name[8];
    /* 0x08 */ u32 start;
    /* 0x0C */ u32 end;
    /* 0x10 */ s32 active;
    /* 0x14 */ MovieEvent* prev;
    /* 0x18 */ MovieEvent* next;
    /* 0x1C */ // vptr

    MovieEvent();
    virtual ~MovieEvent();
    virtual void update(s32 dt);                // update
    virtual void draw(GolRenderDevice* dev); // draw
    virtual void drawTranslucent(GolRenderDevice* dev); // draw (second pass)
    virtual void begin(Movie* movie, MovieListener* listener); // start
    virtual void stop(Movie* movie, MovieListener* listener); // stop

    void clear();
    s32 isActive();
    u32 getDuration();
    u32 getEnd();
    u32 getStart();
    void setNext(MovieEvent* e);
    MovieEvent* getNext();
    void setPrev(MovieEvent* e);
    MovieEvent* getPrev();
};
SIZE_ASSERT(MovieEvent, 0x20);

// What a movie tells about its events starting and stopping (the movie set's `listener`): one
// start/stop pair per event class, each given the event twice (as the base and as itself).
class MovieListener {
  public:
    virtual void onEventStart(Movie* movie, MovieEvent* e, MovieEvent* self) = 0;
    virtual void onEventStop(Movie* movie, MovieEvent* e, MovieEvent* self) = 0;
    virtual void onCameraStart(Movie* movie, MovieEvent* e, MovieCameraEvent* self) = 0;
    virtual void onCameraStop(Movie* movie, MovieEvent* e, MovieCameraEvent* self) = 0;
    virtual void onModelStart(Movie* movie, MovieEvent* e, MovieModelEvent* self) = 0;
    virtual void onModelStop(Movie* movie, MovieEvent* e, MovieModelEvent* self) = 0;
    virtual void onPlacementStart(Movie* movie, MovieEvent* e, MoviePlacementEvent* self) = 0;
    virtual void onPlacementStop(Movie* movie, MovieEvent* e, MoviePlacementEvent* self) = 0;
    virtual void onAmbientStart(Movie* movie, MovieEvent* e, MovieAmbientEvent* self) = 0;
    virtual void onAmbientStop(Movie* movie, MovieEvent* e, MovieAmbientEvent* self) = 0;
    virtual void onLightStart(Movie* movie, MovieEvent* e, MovieLightEvent* self) = 0;
    virtual void onLightStop(Movie* movie, MovieEvent* e, MovieLightEvent* self) = 0;
};

#endif
