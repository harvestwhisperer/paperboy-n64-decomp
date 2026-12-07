#ifndef MOVIE_MODEL_EVENT_H
#define MOVIE_MODEL_EVENT_H

// The vtable stays asm (D_8012C830) while the destructor keeps its placeholder.
#pragma interface

#include "common.h"
#include "types/vector.h"
#include "types/movie_event.h"

class GolFileParser;
struct GolModelEntity;
class GolMovieSet;
class MaterialAnim;
class MaterialAnimTrack;

// A material track a model event plays on its model: track `trackIndex` of `.maf` resource
// `mafIndex` of world `world`, onto material `material` of the model in slot `slot`.
struct MovieModelEvent_Track {
    /* 0x00 */ MaterialAnim* maf;
    /* 0x04 */ MaterialAnimTrack* track;
    /* 0x08 */ u32 world;
    /* 0x0C */ u32 mafIndex;
    /* 0x10 */ u32 trackIndex;
    /* 0x14 */ s32 material;
    /* 0x18 */ s32 slot;
};
SIZE_ASSERT(MovieModelEvent_Track, 0x1C);

// A movie's model event (movie_model_event; `.cdb` token 0x2E): while it runs, a model of the set's
// worlds (found by name: a model, a jointed model or a bsp model; or a world's billboard by
// index) is placed, oriented, animated and drawn, with material tracks.
class MovieModelEvent : public MovieEvent {
  public:
    /* 0x20 */ s32 kind;                // 1 model, 2 jointed model, 3 bsp model, 4 billboard
    /* 0x24 */ GolModelEntity* model;
    /* 0x28 */ GolMovieSet* set;
    union {
        /* 0x2C */ char modelName[8];
        /* 0x2C */ u32 billboard[2];    // kind 4: world, billboard
    };
    /* 0x34 */ Vec3f pos;
    /* 0x40 */ Vec3f vecA;              // the orientation (GolOrientedEntity::setOrientation)
    /* 0x4C */ Vec3f vecB;
    /* 0x58 */ s32 anim;                // jointed models: animation played, -1 none
    /* 0x5C */ u32 trackCount;
    /* 0x60 */ MovieModelEvent_Track* tracks;
    /* 0x64 */ s32 translucent;         // drawn in the second pass

    MovieModelEvent();
    virtual ~MovieModelEvent();
    void update(s32 dt);
    void draw(GolRenderDevice* dev);
    void drawTranslucent(GolRenderDevice* dev);
    void begin(Movie* movie, MovieListener* listener);
    void stop(Movie* movie, MovieListener* listener);

    void read(GolMovieSet* set, GolFileParser* p);
    void findModel();
    void freeTracks();
    void clearModel();
    MovieModelEvent_Track* getTrack(s32 i);
    u32 getTrackCount();
    void setModel(GolModelEntity* m);
    GolModelEntity* getModel();
    GolModelEntity* getJointedModel();
    GolModelEntity* getBspModel();
    s32 getKind();
};
SIZE_ASSERT(MovieModelEvent, 0x68);

#endif
