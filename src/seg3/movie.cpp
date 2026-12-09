#include "common.h"
#include "types/gol_movie_set.h"
#include "types/movie_ambient_event.h"
#include "types/movie_camera_event.h"
#include "types/movie_model_event.h"
#include "types/movie_placement_event.h"
#include "types/movie_light_event.h"
#include "types/gol_file_parser.h"
#include "types/render/gol_render_device.h"
#include "types/surface/color.h"
#include "src/main/operator_new.h"
#include "src/main/game_main.h"
#include "src/seg3/movie_event.h"
#include "src/seg3/movie.h"
#include "ids/tokens/cdb.h"

// Reads the event: `Ambient name { Start start Duration duration Color r g b Flicker on off }`
// (the flicker times in frames of 1/30 s).
#ifdef NON_MATCHING
// differs: the duration and the 33.33 literal are set up one call later (scheduling)
void MovieAmbientEvent::read(GolFileParser* p) {
    ColorRGBA c;
    u32 duration = 0;
    f32 frameMs;
    u32 token;

    movie = NULL;
    onTime = 0;
    offTime = 0;
    countdown = 0;
    flags = 0;
    p->expectToken(CDB_Ambient);
    frameMs = 33.333328f;
    p->nextToken();
    strncpy(name, (char*)p->stringValue, 8);
    p->expectToken(TOKEN_OPEN_BRACE);
    while ((token = p->nextToken()) != TOKEN_CLOSE_BRACE) {
        switch (token) {
            case CDB_Start:
                start = p->readInt();
                break;
            case CDB_Duration:
                duration = p->readInt();
                break;
            case CDB_Color:
                c.r = p->readInt();
                c.g = p->readInt();
                c.b = p->readInt();
                c.a = 0xFF;
                color.set(*(PackedColor*)&c);
                break;
            case CDB_Flicker:
                onTime = (s32)(p->readInt() * frameMs);
                offTime = (s32)(p->readInt() * frameMs);
                flags |= 1;
                break;
        }
    }
    end = start + duration;
}
#else
INCLUDE_ASM("src/seg3/movie", read__17MovieAmbientEventP13GolFileParser);
#endif

#ifndef NON_MATCHING
__asm__(".pushsection .rodata\n    .align 3\n.popsection\n");
INCLUDE_RODATA("src/seg3/movie", _vt.17MovieAmbientEvent);
#endif

void MovieAmbientEvent::update(s32 dt) {
    if (flags & 1) {
        if (countdown < (u32)dt) {
            if (flags & 2) {
                flags &= ~2;
                countdown = offTime;
                movie->removeAmbient(&color);
            } else {
                flags |= 2;
                countdown = onTime;
                movie->setAmbient(&color);
            }
        } else {
            countdown -= dt;
        }
    }
    MovieEvent::update(dt);
}

void MovieAmbientEvent::stop(Movie* movie, MovieListener* listener) {
    movie->removeAmbient(&color);
    MovieEvent::stop(movie, listener);
    if (listener != NULL) {
        listener->onAmbientStop(movie, this, this);
    }
    this->movie = NULL;
}

void MovieAmbientEvent::begin(Movie* movie, MovieListener* listener) {
    countdown = onTime;
    flags |= 2;
    movie->setAmbient(&color);
    MovieEvent::begin(movie, listener);
    if (listener != NULL) {
        listener->onAmbientStart(movie, this, this);
    }
    this->movie = movie;
}

#ifdef NON_MATCHING
// differs: the ROM's is the implicit destructor (no vptr store); needs its atlas name (_._17MovieAmbientEvent)
MovieAmbientEvent::~MovieAmbientEvent() {
}
#else
INCLUDE_ASM("src/seg3/movie", _._17MovieAmbientEvent);
#endif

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
                p->parseError(0);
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
    eventCount = cameraCount + modelCount + unk14 + ambientCount + lightCount;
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
    for (i = 0; i < unk14; i++) {
        byStart[n] = &unk18[i];
        byEnd[n] = &unk18[i];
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

static inline void Movie_init(Movie* m) {
    m->set = NULL;
    m->cameraCount = 0;
    m->cameras = NULL;
    m->modelCount = 0;
    m->models = NULL;
    m->unk14 = 0;
    m->unk18 = NULL;
    m->ambientCount = 0;
    m->ambients = NULL;
    m->lightCount = 0;
    m->lights = NULL;
    m->eventCount = 0;
    m->byStart = NULL;
    m->nextStart = 0;
    m->byEnd = NULL;
    m->nextEnd = 0;
    m->running = NULL;
    m->flags = 0;
    m->length = 0;
    m->time = 0;
    m->ticks = 0;
    m->baseRate = 30;
    m->rate = 30;
    m->frames = 0;
    m->cameraDepth = 0;
    memset(m->cameraStack, 0, sizeof(m->cameraStack));
    m->ambient = NULL;
    m->activeLightCount = 0;
    memset(m->activeLights, 0, sizeof(m->activeLights));
    m->viewport.bottom = 0;
    m->viewport.top = 0;
    m->viewport.left = 0;
    m->viewport.right = 0;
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
    if (unk18 != NULL) {
        delete[] unk18;
    }
    if (ambients != NULL) {
        delete[] ambients;
    }
    if (lights != NULL) {
        delete[] lights;
    }
    Movie_init(this);
}

// Advances the movie by `dt` milliseconds: starts and stops the events in between and updates
// the running ones once per frame. At the end it stops, or rewinds when looping.
void Movie::advance(s32 dt) {
    if (flags & 1) {
        s32 step = dt * rate;
        u32 t = ticks + step;
        u32 now = t / 1000;

        if (now >= length) {
            startStopEvents(time, now);
            if (flags & 2) {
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
                flags = (flags & ~0xC) | 8;
            } else {
                flags = (flags & ~9) | 4;
                return;
            }
        } else {
            flags &= ~0xC;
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

// Draws the movie through `camera` of the camera stack (clamped to the top), with the ambient
// colour and the lights.
#ifdef NON_MATCHING
// differs: the ROM tests the ambient colour with bnez and copies the light loop's guard into both paths
void Movie::draw(GolRenderDevice* dev, u32 camera) {
    MovieEvent* e;
    u32 i;

    if (cameraDepth != 0) {
        if (camera >= cameraDepth) {
            camera = cameraDepth - 1;
        }
        if (flags & 0x10) {
            cameraStack[camera]->setViewport(&viewport);
        }
        dev->setCamera(cameraStack[camera]);
        dev->applyCamera();
        dev->vfunc59(4);
    }
    dev->clearLights();
    if (ambient != NULL) {
        dev->setAmbientLight((ColorRGBA*)ambient);
    }
    for (i = 0; i < activeLightCount; i++) {
        dev->addLight((DirectionalLight*)activeLights[i]);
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
#else
INCLUDE_ASM("src/seg3/movie", draw__5MovieP15GolRenderDeviceUl);
#endif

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

void Movie_SetHeapId(s32 heap) {
    gMovieHeapId = heap;
}

// The camera on top of the stack.
GolCameraBase* Movie::getTopCamera() {
    if (cameraDepth != 0) {
        return cameraStack[cameraDepth - 1];
    }
    return NULL;
}

// Finds the models of the model events in the set's worlds.
void Movie::findModels() {
    u32 i;

    for (i = 0; i < modelCount; i++) {
        models[i].findModel();
    }
}

// Removes a light.
void Movie::removeLight(Unk_801476D4* light) {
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

// Adds a light (dropping the oldest of three).
void Movie::addLight(Unk_801476D4* light) {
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

void Movie::removeAmbient(PackedColor* color) {
    if (ambient == color) {
        ambient = NULL;
    }
}

void Movie::setAmbient(PackedColor* color) {
    ambient = color;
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

void Movie::setViewport(Viewport* vp) {
    viewport = *vp;
    flags |= 0x10;
}

// Stops playing.
void Movie::stop() {
    flags &= ~0xD;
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
    flags &= ~0xC;
}

// Plays (from the start when it has ended).
void Movie::play() {
    if (flags & 4) {
        rewind();
    }
    flags = (flags | 1) & ~4;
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

void Movie::readPlacements(GolFileParser* p) {
    u32 i;

    unk14 = p->beginArray();
    Heap_PushId(gMovieHeapId);
    unk18 = new MoviePlacementEvent[unk14];
    Heap_PopId();
    if (unk18 == NULL) {
        __assert("", 0, 0, 0);
    }
    for (i = 0; i < unk14; i++) {
        unk18[i].read(p);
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

void Movie::clear() {
    Movie_init(this);
}

Movie::~Movie() {
    release();
}

Movie::Movie() {
    clear();
}
