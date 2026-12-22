#ifndef GOL_MOVIE_SET_H
#define GOL_MOVIE_SET_H

#include "common.h"
#include "types/gol_name_table.h"
#include "types/gol_camera_base.h"
#include "types/movie_event.h"

class GolFileParser;
class GolRenderDevice;
class N64Platform;
struct N64Scene;
struct N64Billboard;
class MaterialAnim;
class MaterialAnimTrack;
class PackedColor;
class DirectionalLight;
class MovieCameraEvent;
class MovieModelEvent;
class MoviePlacementEvent;
class MovieAmbientEvent;
class MovieLightEvent;
class GolMovieSet;

// Movie::flags bits.
#define MOVIE_PLAYING 0x1
#define MOVIE_LOOPING 0x2
#define MOVIE_ENDED 0x4
#define MOVIE_WRAPPED 0x8       // has looped in the last advance
#define MOVIE_HAS_VIEWPORT 0x10

// A movie of a `.cdb` movie set (movie): its events by kind, all of them sorted by start and
// by end time, the running ones, and what they set up for drawing: a stack of cameras, the
// ambient colour and up to three lights. `time` counts `rate` units per millisecond
// (`.cdb` default 30, a frame rate), `length` is in the same units.
class Movie {
  public:
    /* 0x00 */ GolMovieSet* set;
    /* 0x04 */ u32 cameraCount;
    /* 0x08 */ MovieCameraEvent* cameras;
    /* 0x0C */ u32 modelCount;
    /* 0x10 */ MovieModelEvent* models;
    /* 0x14 */ u32 placementCount;               // MoviePlacementEvent events
    /* 0x18 */ MoviePlacementEvent* placements;
    /* 0x1C */ u32 ambientCount;
    /* 0x20 */ MovieAmbientEvent* ambients;
    /* 0x24 */ u32 lightCount;
    /* 0x28 */ MovieLightEvent* lights;
    /* 0x2C */ u32 eventCount;
    /* 0x30 */ MovieEvent** byStart;
    /* 0x34 */ u32 nextStart;
    /* 0x38 */ MovieEvent** byEnd;
    /* 0x3C */ u32 nextEnd;
    /* 0x40 */ MovieEvent* running;
    /* 0x44 */ s32 flags;               // 1 playing, 2 looping, 4 ended, 8 wrapped, 0x10 viewport set
    /* 0x48 */ u32 time;
    /* 0x4C */ u32 length;
    /* 0x50 */ s32 ticks;               // time in rate units per second
    /* 0x54 */ s32 baseRate;
    /* 0x58 */ s32 rate;
    /* 0x5C */ u32 cameraDepth;
    /* 0x60 */ GolCameraBase* cameraStack[8];
    /* 0x80 */ PackedColor* ambient;
    /* 0x84 */ u32 activeLightCount;
    /* 0x88 */ DirectionalLight* activeLights[3];
    /* 0x94 */ f32 frames;              // fraction of a frame not yet given to the events
    /* 0x98 */ Viewport viewport;

    void read(GolMovieSet* set, GolFileParser* p);
    void release();
    void advance(s32 dt);
    void draw(GolRenderDevice* dev, u32 camera);
    void startStopEvents(u32 from, u32 to);
    GolCameraBase* getTopCamera();
    void findModels();
    void removeLight(DirectionalLight* light);
    void addLight(DirectionalLight* light);
    void removeAmbient(PackedColor* color);
    void setAmbient(PackedColor* color);
    void removeCamera(GolCameraBase* camera);
    u32 pushCamera(GolCameraBase* camera);
    void unlinkEvent(MovieEvent* e);
    void linkEvent(MovieEvent* e);
    void updateEvents(s32 frames);
    void setViewport(Viewport* vp);
    void stop();
    void rewind();
    void play();
    void readLights(GolFileParser* p);
    void readAmbients(GolFileParser* p);
    void readPlacements(GolFileParser* p);
    void readModels(GolFileParser* p);
    void readCameras(GolFileParser* p);
    void clear();
    ~Movie();
    Movie();
};
SIZE_ASSERT(Movie, 0xA8);

// A `.cdb` movie set (movie_set): the worlds its movies play in (`.wdb`
// worlds made by the platform) and the movies, by name. The listener hears of every event
// starting and stopping (the cinema's player, cinema_scene).
class GolMovieSet : public GolNameTable {
  public:
    /* 0x0C */ MovieListener* listener;
    /* 0x10 */ N64Platform* platform;
    /* 0x14 */ GolRenderDevice* device;
    /* 0x18 */ u32 worldCount;
    /* 0x1C */ N64Scene** worlds;
    /* 0x20 */ char (*worldNames)[9];
    /* 0x24 */ u32 movieCount;
    /* 0x28 */ Movie* movies;

    GolMovieSet();
    virtual ~GolMovieSet();
    virtual void clear();  // frees everything

    void load(N64Platform* platform, GolRenderDevice* device, const char* path, s32 binary);
    void readMovies(GolFileParser* p);
    void setAspect(f32 x);
    MaterialAnimTrack* getMafTrack(u32 world, u32 maf, u32 track);
    MaterialAnim* getMaf(u32 world, u32 maf);
    N64Billboard* getBillboard(u32 world, u32 billboard);
    void* findBspModel(const char* name);
    void* findJointedModel(const char* name);
    void* findModel(const char* name);
    GolCameraBase* findCamera(const char* name);
    void loadWorlds(s32 binary);
    void readWorldNames(GolFileParser* p);
    void reset();
    N64Scene* getWorld(u32 i);
    u32 getWorldCount();
    void setListener(MovieListener* l);
    MovieListener* getListener();
    Movie* findMovie(const char* name);
    Movie* getMovie(u32 i);
    u32 getMovieCount();
    s32 isLoaded();
};
SIZE_ASSERT(GolMovieSet, 0x2C);

#endif
