#include "common.h"
#include "types/gol_movie_set.h"
#include "types/n64_scene.h"
#include "types/material_anim.h"
#include "types/material_anim_track.h"
#include "types/app.h"
#include "src/main/operator_new.h"
#include "src/main/game_main.h"
#include "src/seg3/movie_set.h"
#include "ids/tokens/cdb.h"

// The heap id the movie sets allocate with.
s32 gMovieSetHeapId = -1;

s32 GolMovieSet::isLoaded() {
    return platform != NULL;
}

u32 GolMovieSet::getMovieCount() {
    return movieCount;
}

Movie* GolMovieSet::getMovie(u32 i) {
    return &movies[i];
}

// The movie named `name`.
Movie* GolMovieSet::findMovie(const char* name) {
    if (entries == NULL) {
        return NULL;
    }
    return (Movie*)findByName(name);
}

MovieListener* GolMovieSet::getListener() {
    return listener;
}

void GolMovieSet::setListener(MovieListener* l) {
    listener = l;
}

u32 GolMovieSet::getWorldCount() {
    return worldCount;
}

N64Scene* GolMovieSet::getWorld(u32 i) {
    return worlds[i];
}

#include "types/gol_bin_parser.h"
#include "types/gol_text_parser.h"

GolMovieSet::GolMovieSet() {
    reset();
}

GolMovieSet::~GolMovieSet() {
    clear();
}

void GolMovieSet::reset() {
    listener = NULL;
    platform = NULL;
    device = NULL;
    worldCount = 0;
    worlds = NULL;
    worldNames = NULL;
    movieCount = 0;
    movies = NULL;
}

// Loads a movie set from `path` (`.cdb`; text when not `binary`): the worlds' names (Worlds)
// and the movies (Movie); then makes and loads the worlds and finds the movies' models in them.
void GolMovieSet::load(N64Platform* platform, GolRenderDevice* device, const char* path, s32 binary) {
    GolFileParser* p;
    u32 token;
    u32 i;

    if (this->platform != NULL) {
        clear();
    }
    this->platform = platform;
    this->device = device;
    if (binary) {
        p = new GolBinParser;
        if (p == NULL) {
            __assert("", 0, 0, 0);
        }
        p->setExtension(".cdb");
    } else {
        p = new GolMovieSetTextParser;
        if (p == NULL) {
            __assert("", 0, 0, 0);
        }
    }
    p->selectDriver(path);
    while ((token = p->nextToken()) != 0) {
        switch (token) {
            case CDB_Worlds:
                readWorldNames(p);
                break;
            case CDB_Movie:
                readMovies(p);
                break;
            default:
                p->parseError(PARSEERR_SYNTAX);
                break;
        }
    }
    p->close();
    delete p;
    loadWorlds(binary);
    for (i = 0; i < movieCount; i++) {
        movies[i].findModels();
    }
}

// Reads the worlds' names: `[ name ... ]`.
void GolMovieSet::readWorldNames(GolFileParser* p) {
    u32 i;

    worldCount = p->beginArray();
    Heap_PushId(gMovieSetHeapId);
    worlds = new N64Scene*[worldCount];
    worldNames = new char[worldCount][9];
    Heap_PopId();
    if (worlds == NULL || worldNames == NULL) {
        __assert("", 0, 0, 0);
    }
    for (i = 0; i < worldCount; i++) {
        char* n;
        p->nextToken();
        strncpy(worldNames[i], (char*)p->stringValue, 8);
        n = (char*)(i * sizeof(*worldNames) + (u32)worldNames);
        n[8] = '\0';
    }
    p->expectToken(TOKEN_CLOSE_BRACE);
}

// Makes the worlds (through the platform) and loads them by name.
void GolMovieSet::loadWorlds(s32 binary) {
    u32 i;

    if (worldNames != NULL) {
        for (i = 0; i < worldCount; i++) {
            worlds[i] = platform->createScene();
            worlds[i]->load(device, worldNames[i], binary, 1.0f);
        }
    }
}

static inline void* findIn(GolNameTable* t, const char* name) {
    if (t->entries == NULL) {
        return NULL;
    }
    return t->findByName(name);
}

// The camera named `name` in any world.
GolCameraBase* GolMovieSet::findCamera(const char* name) {
    u32 i;

    for (i = 0; i < worldCount; i++) {
        GolCameraBase* r = (GolCameraBase*)findIn(&worlds[i]->cameraNames, name);
        if (r != NULL) {
            return r;
        }
    }
    return NULL;
}

// Frees the worlds (through the platform) and the movies.
void GolMovieSet::clear() {
    u32 i;

    if (worlds != NULL) {
        if (platform != NULL) {
            for (i = 0; i < worldCount; i++) {
                if (worlds[i] != NULL) {
                    worlds[i]->release();
                    platform->destroyScene(worlds[i]);
                }
            }
        }
        if (worlds != NULL) {
            delete[] worlds;
        }
    }
    if (worldNames != NULL) {
        delete[] worldNames;
    }
    if (movies != NULL) {
        delete[] movies;
    }
    GolNameTable::clear();
    listener = NULL;
    platform = NULL;
    device = NULL;
    worldCount = 0;
    worlds = NULL;
    worldNames = NULL;
    movieCount = 0;
    movies = NULL;
}

// Reads the movies: `[ Movie name movie ... ]`, each named in the set's name table.
void GolMovieSet::readMovies(GolFileParser* p) {
    u32 i;

    movieCount = p->beginArray();
    GolNameTable::init(movieCount);
    Heap_PushId(gMovieSetHeapId);
    movies = new Movie[movieCount];
    Heap_PopId();
    if (movies == NULL) {
        __assert("", 0, 0, 0);
    }
    for (i = 0; i < movieCount; i++) {
        char name[8];

        p->expectToken(CDB_Movie);
        p->nextToken();
        strncpy(name, (char*)p->stringValue, 8);
        addName(name, &movies[i]);
        movies[i].read(this, p);
    }
    p->expectToken(TOKEN_CLOSE_BRACE);
}

// The model named `name` in any world.
void* GolMovieSet::findModel(const char* name) {
    u32 i;

    for (i = 0; i < worldCount; i++) {
        void* r = findIn(&worlds[i]->entityNames, name);
        if (r != NULL) {
            return r;
        }
    }
    return NULL;
}

// The jointed model named `name` in any world.
void* GolMovieSet::findJointedModel(const char* name) {
    u32 i;

    for (i = 0; i < worldCount; i++) {
        void* r = findIn(&worlds[i]->animEntityNames, name);
        if (r != NULL) {
            return r;
        }
    }
    return NULL;
}

// The bsp model named `name` in any world.
void* GolMovieSet::findBspModel(const char* name) {
    u32 i;

    for (i = 0; i < worldCount; i++) {
        void* r = findIn(&worlds[i]->bspModelNames, name);
        if (r != NULL) {
            return r;
        }
    }
    return NULL;
}

N64Billboard* GolMovieSet::getBillboard(u32 world, u32 billboard) {
    return worlds[world]->getBillboard(billboard);
}

MaterialAnim* GolMovieSet::getMaf(u32 world, u32 maf) {
    return worlds[world]->getMaf(maf);
}

// Track `track` of `.maf` resource `maf` of world `world`.
MaterialAnimTrack* GolMovieSet::getMafTrack(u32 world, u32 maf, u32 track) {
    return &worlds[world]->getMaf(maf)->tracks[track];
}

void GolMovieSet::setAspect(f32 x) {
    u32 i;

    for (i = 0; i < worldCount; i++) {
        worlds[i]->setAspect(x);
    }
}

void MovieSet_SetHeapId(s32 heap) {
    gMovieSetHeapId = heap;
}
