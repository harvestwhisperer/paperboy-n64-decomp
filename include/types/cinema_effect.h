#ifndef CINEMA_EFFECT_H
#define CINEMA_EFFECT_H

#include "common.h"
#include "types/vector.h"

class CinemaElement;
class MovieEvent;
struct GolWorldEntity;

// What the dispatchers read of a movie event (movie_event's MovieEvent subclasses, sent by
// movie through the scene, cinema_scene): the fields after the base's 0x20 bytes.
struct MovieEvent_Payload {
    /* 0x00 */ u8 pad0[0x20];
    union {
        struct {
            /* 0x20 */ s32 kind;  // 2: a jointed model; 1, 3: other models
            /* 0x24 */ GolWorldEntity* entity;
        } attach;
        struct {
            /* 0x20 */ Vec3f pos;
            /* 0x2C */ Vec3f a;
            /* 0x38 */ Vec3f b;
        } place;
        /* 0x20 */ MovieEvent_Payload* source;  // an attach event
    };
};

// An effect of the scene (cinema_scene; arrays of them, chained per name through `next`): a switch
// on a scene element. Each dispatcher forwards one kind of event to the element while `on` is
// set, else stops it (vfunc7).
class CinemaEffect {
  public:
    /* 0x00 */ s32 on;
    /* 0x04 */ CinemaElement* target;
    /* 0x08 */ CinemaEffect* next;

    CinemaEffect();
    void onModelEvent(MovieEvent* event);
    void onLightEvent(MovieEvent* event);
    void onAmbientEvent(MovieEvent* event);
    void onPlaceEvent(MovieEvent* event);
    void onCameraEvent(MovieEvent* event);
    void onEvent();
    void bind(s32 on, CinemaElement* target);
};
SIZE_ASSERT(CinemaEffect, 0xC);

#endif
