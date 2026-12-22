#include "common.h"
#include "types/gol_movie_set.h"
#include "types/movie_ambient_event.h"
#include "types/movie_camera_event.h"
#include "types/movie_model_event.h"
#include "types/movie_placement_event.h"
#include "types/movie_light_event.h"
#include "types/gol_file_parser.h"
#include "types/render/gol_render_device.h"
#include "src/main/operator_new.h"
#include "src/main/game_main.h"
#include "src/seg3/movie_event.h"
#include "src/seg3/movie.h"
#include "ids/tokens/cdb.h"

// The heap id the movies allocate their events with.
s32 gMovieHeapId = -1;

Movie::Movie() {
    clear();
}

Movie::~Movie() {
    release();
}

void Movie::clear() {
    set = NULL;
    cameraCount = 0;
    cameras = NULL;
    modelCount = 0;
    models = NULL;
    placementCount = 0;
    placements = NULL;
    ambientCount = 0;
    ambients = NULL;
    lightCount = 0;
    lights = NULL;
    eventCount = 0;
    byStart = NULL;
    nextStart = 0;
    byEnd = NULL;
    nextEnd = 0;
    running = NULL;
    flags = 0;
    length = 0;
    time = 0;
    ticks = 0;
    baseRate = 30;
    rate = 30;
    frames = 0;
    cameraDepth = 0;
    memset(cameraStack, 0, sizeof(cameraStack));
    ambient = NULL;
    activeLightCount = 0;
    memset(activeLights, 0, sizeof(activeLights));
    viewport.bottom = 0;
    viewport.top = 0;
    viewport.left = 0;
    viewport.right = 0;
}

// Reads a movie: `{ Camera cameras Model models Placement ... Ambient ambients Light lights
// Rate rate Duration length }`, then sorts its events by start and by end time.
void Movie::read(GolMovieSet* set, GolFileParser* p) {
    u32 i;
    u32 n;
    u32 token;

    if (this->set != NULL) {
        release();
    }
    this->set = set;
    p->expectToken(TOKEN_OPEN_BRACE);
    while ((token = p->nextToken()) != TOKEN_CLOSE_BRACE) {
        switch (token) {
            case CDB_Camera:
                readCameras(p);
                break;
            case CDB_Model:
                readModels(p);
                break;
            case CDB_Placement:
                readPlacements(p);
                break;
            case CDB_Ambient:
                readAmbients(p);
                break;
            case CDB_Light:
                readLights(p);
                break;
            case CDB_Rate:
                rate = baseRate = p->readInt();
                break;
            case CDB_Duration:
                length = p->readInt();
                break;
            default:
                p->parseError(PARSEERR_SYNTAX);
                break;
        }
    }
    if (length == 0) {
        i = 0;
        u32 count = cameraCount;
        for (; i < count; i++) {
            u32 end = ((MovieCameraEvent*)(i * sizeof(MovieCameraEvent) + (u32)cameras))->end;
            if (length < end) {
                length = end;
            }
        }
    }
    eventCount = cameraCount + modelCount + placementCount + ambientCount + lightCount;
    Heap_PushId(gMovieHeapId);
    byStart = new MovieEvent*[eventCount];
    Heap_PopId();
    if (byStart == NULL) {
        __assert("", 0, 0, 0);
    }
    Heap_PushId(gMovieHeapId);
    byEnd = new MovieEvent*[eventCount];
    Heap_PopId();
    if (byEnd == NULL) {
        __assert("", 0, 0, 0);
    }
    n = 0;
    for (i = 0; i < cameraCount; i++) {
        byStart[n] = &cameras[i];
        byEnd[n] = &cameras[i];
        n++;
    }
    for (i = 0; i < modelCount; i++) {
        byStart[n] = &models[i];
        byEnd[n] = &models[i];
        n++;
    }
    for (i = 0; i < placementCount; i++) {
        byStart[n] = &placements[i];
        byEnd[n] = &placements[i];
        n++;
    }
    for (i = 0; i < ambientCount; i++) {
        byStart[n] = &ambients[i];
        byEnd[n] = &ambients[i];
        n++;
    }
    for (i = 0; i < lightCount; i++) {
        byStart[n] = &lights[i];
        byEnd[n] = &lights[i];
        n++;
    }
    qsort(byStart, eventCount, sizeof(MovieEvent*), MovieEvent_CompareStart);
    qsort(byEnd, eventCount, sizeof(MovieEvent*), MovieEvent_CompareEnd);
}

// Frees the events.
void Movie::release() {
    if (byStart != NULL) {
        delete[] byStart;
    }
    if (byEnd != NULL) {
        delete[] byEnd;
    }
    if (cameras != NULL) {
        delete[] cameras;
    }
    if (models != NULL) {
        delete[] models;
    }
    if (placements != NULL) {
        delete[] placements;
    }
    if (ambients != NULL) {
        delete[] ambients;
    }
    if (lights != NULL) {
        delete[] lights;
    }
    clear();
}

void Movie::readCameras(GolFileParser* p) {
    u32 i;

    cameraCount = p->beginArray();
    Heap_PushId(gMovieHeapId);
    cameras = new MovieCameraEvent[cameraCount];
    Heap_PopId();
    if (cameras == NULL) {
        __assert("", 0, 0, 0);
    }
    for (i = 0; i < cameraCount; i++) {
        cameras[i].read(set, p);
    }
    p->expectToken(TOKEN_CLOSE_BRACE);
}

void Movie::readModels(GolFileParser* p) {
    u32 i;

    modelCount = p->beginArray();
    Heap_PushId(gMovieHeapId);
    models = new MovieModelEvent[modelCount];
    Heap_PopId();
    if (models == NULL) {
        __assert("", 0, 0, 0);
    }
    for (i = 0; i < modelCount; i++) {
        models[i].read(set, p);
    }
    p->expectToken(TOKEN_CLOSE_BRACE);
}

void Movie::readPlacements(GolFileParser* p) {
    u32 i;

    placementCount = p->beginArray();
    Heap_PushId(gMovieHeapId);
    placements = new MoviePlacementEvent[placementCount];
    Heap_PopId();
    if (placements == NULL) {
        __assert("", 0, 0, 0);
    }
    for (i = 0; i < placementCount; i++) {
        placements[i].read(p);
    }
    p->expectToken(TOKEN_CLOSE_BRACE);
}

void Movie::readAmbients(GolFileParser* p) {
    u32 i;

    ambientCount = p->beginArray();
    Heap_PushId(gMovieHeapId);
    ambients = new MovieAmbientEvent[ambientCount];
    Heap_PopId();
    if (ambients == NULL) {
        __assert("", 0, 0, 0);
    }
    for (i = 0; i < ambientCount; i++) {
        ambients[i].read(p);
    }
    p->expectToken(TOKEN_CLOSE_BRACE);
}

void Movie::readLights(GolFileParser* p) {
    u32 i;

    lightCount = p->beginArray();
    Heap_PushId(gMovieHeapId);
    lights = new MovieLightEvent[lightCount];
    Heap_PopId();
    if (lights == NULL) {
        __assert("", 0, 0, 0);
    }
    for (i = 0; i < lightCount; i++) {
        lights[i].read(p);
    }
    p->expectToken(TOKEN_CLOSE_BRACE);
}

// Plays (from the start when it has ended).
void Movie::play() {
    if (flags & MOVIE_ENDED) {
        rewind();
    }
    flags = (flags | MOVIE_PLAYING) & ~MOVIE_ENDED;
}

// Rewinds: stops the running events.
void Movie::rewind() {
    time = 0;
    ticks = 0;
    nextStart = 0;
    nextEnd = 0;
    frames = 0;
    while (1) {
        MovieEvent* e = running;
        if (e == NULL) {
            break;
        }
        MovieListener* l = set->listener;
        e->stop(this, l);
        unlinkEvent(running);
    }
    flags &= ~(MOVIE_ENDED | MOVIE_WRAPPED);
}

// Stops playing.
void Movie::stop() {
    flags &= ~(MOVIE_PLAYING | MOVIE_ENDED | MOVIE_WRAPPED);
}

// Advances the movie by `dt` milliseconds: starts and stops the events in between and updates
// the running ones once per frame. At the end it stops, or rewinds when looping.
void Movie::advance(s32 dt) {
    if (flags & MOVIE_PLAYING) {
        s32 step = dt * rate;
        u32 t = ticks + step;
        u32 now = t / 1000;

        if (now >= length) {
            startStopEvents(time, now);
            if (flags & MOVIE_LOOPING) {
                time = 0;
                ticks = 0;
                nextStart = 0;
                nextEnd = 0;
                frames = 0;
                while (1) {
                    MovieEvent* e = running;
                    if (e == NULL) {
                        break;
                    }
                    e->stop(this, set->listener);
                    unlinkEvent(running);
                }
                t = 0;
                now = 0;
                frames = 0;
                flags = (flags & ~(MOVIE_ENDED | MOVIE_WRAPPED)) | MOVIE_WRAPPED;
            } else {
                flags = (flags & ~(MOVIE_PLAYING | MOVIE_WRAPPED)) | MOVIE_ENDED;
                return;
            }
        } else {
            flags &= ~(MOVIE_ENDED | MOVIE_WRAPPED);
        }
        startStopEvents(time, now);
        if (rate == baseRate) {
            frames += (f32)dt;
        } else {
            frames += (f32)(s32)(t - ticks) / (f32)baseRate;
        }
        if (frames >= 1.0f) {
            s32 n = (s32)frames;
            updateEvents(n);
            frames -= (f32)n;
        }
        ticks = t;
        time = now;
    }
}

void Movie::setViewport(Viewport* vp) {
    viewport = *vp;
    flags |= MOVIE_HAS_VIEWPORT;
}

// Draws the movie through `camera` of the camera stack (clamped to the top), with the ambient
// colour and the lights.
void Movie::draw(GolRenderDevice* dev, u32 camera) {
    MovieEvent* e;
    u32 i;

    if (cameraDepth != 0) {
        if (camera >= cameraDepth) {
            camera = cameraDepth - 1;
        }
        if (flags & MOVIE_HAS_VIEWPORT) {
            cameraStack[camera]->setViewport(&viewport);
        }
        dev->setCamera(cameraStack[camera]);
        dev->applyCamera();
        dev->vfunc59(4);
    }
    dev->clearLights();
    if (ambient != NULL || activeLightCount != 0) {
        if (ambient != NULL) {
            dev->setAmbientLight((ColorRGBA*)ambient);
        }
        for (i = 0; i < activeLightCount; i++) {
            dev->addLight(activeLights[i]);
        }
    }
    e = running;
    while (1) {
        if (e == NULL) {
            break;
        }
        e->draw(dev);
        e = e->next;
    }
    e = running;
    while (1) {
        if (e == NULL) {
            break;
        }
        e->drawTranslucent(dev);
        e = e->next;
    }
}

// Updates the running events by `frames` frames.
void Movie::updateEvents(s32 frames) {
    MovieEvent* e;

    e = running;
    while (1) {
        if (e == NULL) {
            break;
        }
        e->update(frames);
        e = e->next;
    }
}

static inline s32 Movie_startsFirst(Movie* m) {
    return m->byStart[m->nextStart]->start <= m->byEnd[m->nextEnd]->end;
}

// Starts the events whose start and stops those whose end lies in `from`..`to`, in time order.
void Movie::startStopEvents(u32 from, u32 to) {
    while (1) {
        if (nextStart < eventCount && Movie_startsFirst(this)) {
            MovieEvent* e = byStart[nextStart];
            u32 t = e->start;
            s32 in = FALSE;
            if (t >= from) {
                in = t <= to;
            }
            if (!in) {
                return;
            }
            if (!e->active) {
                e->begin(this, set->listener);
                linkEvent(byStart[nextStart]);
            }
            nextStart++;
        } else {
            s32 in = FALSE;
            if (nextEnd < eventCount) {
                u32 t = byEnd[nextEnd]->end;
                if (t >= from) {
                    in = t <= to;
                }
            }
            if (!in) {
                return;
            }
            MovieEvent* e = byEnd[nextEnd];
            if (e->active) {
                e->stop(this, set->listener);
                unlinkEvent(byEnd[nextEnd]);
            }
            nextEnd++;
        }
    }
}

// Links a running event at the head.
void Movie::linkEvent(MovieEvent* e) {
    e->prev = NULL;
    if (running != NULL) {
        running->prev = e;
        e->next = running;
    } else {
        e->next = NULL;
    }
    running = e;
}

// Unlinks a running event.
void Movie::unlinkEvent(MovieEvent* e) {
    MovieEvent* prev = e->prev;
    MovieEvent* next = e->next;

    if (prev != NULL) {
        prev->next = next;
    } else {
        running = next;
    }
    if (next != NULL) {
        next->prev = prev;
    }
}

// Pushes a camera (unless it is on the stack); returns its index.
u32 Movie::pushCamera(GolCameraBase* camera) {
    u32 i;

    for (i = 0; i < cameraDepth; i++) {
        if (cameraStack[i] == camera) {
            return i;
        }
    }
    i = cameraDepth++;
    cameraStack[i] = camera;
    return i;
}

// Removes a camera from the stack.
void Movie::removeCamera(GolCameraBase* camera) {
    if (cameraDepth != 0) {
        u32 i;
        for (i = 0; i < cameraDepth; i++) {
            if (cameraStack[i] == camera) {
                break;
            }
        }
        for (; i < cameraDepth - 1; i++) {
            cameraStack[i] = cameraStack[i + 1];
        }
        cameraDepth--;
        cameraStack[cameraDepth] = NULL;
    }
}

void Movie::setAmbient(PackedColor* color) {
    ambient = color;
}

void Movie::removeAmbient(PackedColor* color) {
    if (ambient == color) {
        ambient = NULL;
    }
}

// Adds a light (dropping the oldest of three).
void Movie::addLight(DirectionalLight* light) {
    u32 i;

    for (i = 0; i < activeLightCount; i++) {
        if (activeLights[i] == light) {
            return;
        }
    }
    if (activeLightCount >= 3) {
        removeLight(activeLights[0]);
    }
    activeLights[activeLightCount++] = light;
}

// Removes a light.
void Movie::removeLight(DirectionalLight* light) {
    if (activeLightCount != 0) {
        u32 i;
        for (i = 0; i < activeLightCount; i++) {
            if (activeLights[i] == light) {
                break;
            }
        }
        for (; i < activeLightCount - 1; i++) {
            activeLights[i] = activeLights[i + 1];
        }
        activeLightCount--;
        activeLights[activeLightCount] = NULL;
    }
}

// Finds the models of the model events in the set's worlds.
void Movie::findModels() {
    u32 i;

    for (i = 0; i < modelCount; i++) {
        models[i].findModel();
    }
}

// The camera on top of the stack.
GolCameraBase* Movie::getTopCamera() {
    if (cameraDepth != 0) {
        return cameraStack[cameraDepth - 1];
    }
    return NULL;
}

void Movie_SetHeapId(s32 heap) {
    gMovieHeapId = heap;
}
