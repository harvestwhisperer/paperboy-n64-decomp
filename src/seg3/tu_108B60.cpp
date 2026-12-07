#include "common.h"
#include "types/unk_80142D84.h"
#include "types/unk_8012C9A8.h"
#include "types/unk_8012C898.h"
#include "types/unk_8012C830.h"
#include "types/unk_8012CB30.h"
#include "types/unk_8012C920.h"
#include "types/gol_file_parser.h"
#include "types/render/gol_render_device.h"
#include "types/surface/color.h"
#include "src/main/tu_4BF90.h"
#include "src/main/tu_8260.h"
#include "src/seg3/tu_108960.h"
#include "src/seg3/tu_108B60.h"

// Reads the event: `0x35 name { 0x2B start 0x2C duration 0x38 r g b 0x3C on off }` (the
// flicker times in frames of 1/30 s).
#ifdef NON_MATCHING
// differs: the duration and the 33.33 literal are set up one call later (scheduling)
void Unk_8012C9A8::func_80140830(GolFileParser* p) {
    ColorRGBA c;
    u32 duration = 0;
    f32 frameMs;
    u32 token;

    movie = NULL;
    onTime = 0;
    offTime = 0;
    countdown = 0;
    flags = 0;
    p->expectToken(0x35);
    frameMs = 33.333328f;
    p->nextToken();
    strncpy(name, (char*)p->stringValue, 8);
    p->expectToken(5);
    while ((token = p->nextToken()) != 6) {
        switch (token) {
            case 0x2B:
                start = p->readInt();
                break;
            case 0x2C:
                duration = p->readInt();
                break;
            case 0x38:
                c.r = p->readInt();
                c.g = p->readInt();
                c.b = p->readInt();
                c.a = 0xFF;
                color.func_801215B0(*(Unk_801215CC*)&c);
                break;
            case 0x3C:
                onTime = (s32)(p->readInt() * frameMs);
                offTime = (s32)(p->readInt() * frameMs);
                flags |= 1;
                break;
        }
    }
    end = start + duration;
}
#else
INCLUDE_ASM("src/seg3/tu_108B60", func_80140830);
#endif

#ifndef NON_MATCHING
__asm__(".pushsection .rodata\n    .align 3\n.popsection\n");
INCLUDE_RODATA("src/seg3/tu_108B60", D_8012C9A8);
__asm__(".globl _vt.12Unk_8012C9A8\n.set _vt.12Unk_8012C9A8, D_8012C9A8\n");
#endif

void Unk_8012C9A8::vfunc2(s32 dt) {
    if (flags & 1) {
        if (countdown < (u32)dt) {
            if (flags & 2) {
                flags &= ~2;
                countdown = offTime;
                movie->func_80141970(&color);
            } else {
                flags |= 2;
                countdown = onTime;
                movie->func_80141984(&color);
            }
        } else {
            countdown -= dt;
        }
    }
    Unk_8012C960::vfunc2(dt);
}

void Unk_8012C9A8::vfunc6(Unk_80142D84_Movie* movie, Unk_8013F998* listener) {
    movie->func_80141970(&color);
    Unk_8012C960::vfunc6(movie, listener);
    if (listener != NULL) {
        listener->vfunc10(movie, this, this);
    }
    this->movie = NULL;
}

void Unk_8012C9A8::vfunc5(Unk_80142D84_Movie* movie, Unk_8013F998* listener) {
    countdown = onTime;
    flags |= 2;
    movie->func_80141984(&color);
    Unk_8012C960::vfunc5(movie, listener);
    if (listener != NULL) {
        listener->vfunc9(movie, this, this);
    }
    this->movie = movie;
}

#ifdef NON_MATCHING
// differs: the ROM's is the implicit destructor (no vptr store); needs its atlas name (_._12Unk_8012C9A8)
Unk_8012C9A8::~Unk_8012C9A8() {
}
#else
INCLUDE_ASM("src/seg3/tu_108B60", func_80140BC4);
#endif

// Reads a movie: `{ 0x29 cameras 0x2E models 0x37 ... 0x35 ambients 0x3A lights 0x3B rate
// 0x2C length }`, then sorts its events by start and by end time.
void Unk_80142D84_Movie::func_80140BE0(Unk_80142D84* set, GolFileParser* p) {
    u32 i;
    u32 n;
    u32 token;

    if (this->set != NULL) {
        func_80140FF4();
    }
    this->set = set;
    p->expectToken(5);
    while ((token = p->nextToken()) != 6) {
        switch (token) {
            case 0x29:
                func_801420D4(p);
                break;
            case 0x2E:
                func_80141FB4(p);
                break;
            case 0x37:
                func_80141EA0(p);
                break;
            case 0x35:
                func_80141D5C(p);
                break;
            case 0x3A:
                func_80141C18(p);
                break;
            case 0x3B:
                rate = baseRate = p->readInt();
                break;
            case 0x2C:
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
            u32 end = ((Unk_8012C898*)(i * sizeof(Unk_8012C898) + (u32)cameras))->end;
            if (length < end) {
                length = end;
            }
        }
    }
    eventCount = cameraCount + modelCount + unk14 + ambientCount + lightCount;
    func_8004B3BC(D_80148330);
    byStart = new Unk_8012C960*[eventCount];
    func_8004B390();
    if (byStart == NULL) {
        __assert("", 0, 0, 0);
    }
    func_8004B3BC(D_80148330);
    byEnd = new Unk_8012C960*[eventCount];
    func_8004B390();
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
    qsort(byStart, eventCount, sizeof(Unk_8012C960*), func_80140668);
    qsort(byEnd, eventCount, sizeof(Unk_8012C960*), func_80140630);
}

static inline void Movie_init(Unk_80142D84_Movie* m) {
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
void Unk_80142D84_Movie::func_80140FF4() {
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
void Unk_80142D84_Movie::func_801412B8(s32 dt) {
    if (flags & 1) {
        s32 step = dt * rate;
        u32 t = ticks + step;
        u32 now = t / 1000;

        if (now >= length) {
            func_80141634(time, now);
            if (flags & 2) {
                time = 0;
                ticks = 0;
                nextStart = 0;
                nextEnd = 0;
                frames = 0;
                while (1) {
                    Unk_8012C960* e = running;
                    if (e == NULL) {
                        break;
                    }
                    e->vfunc6(this, set->listener);
                    func_80141A6C(running);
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
        func_80141634(time, now);
        if (rate == baseRate) {
            frames += (f32)dt;
        } else {
            frames += (f32)(s32)(t - ticks) / (f32)baseRate;
        }
        if (frames >= 1.0f) {
            s32 n = (s32)frames;
            func_80141AB4(n);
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
void Unk_80142D84_Movie::func_80141484(GolRenderDevice* dev, u32 camera) {
    Unk_8012C960* e;
    u32 i;

    if (cameraDepth != 0) {
        if (camera >= cameraDepth) {
            camera = cameraDepth - 1;
        }
        if (flags & 0x10) {
            cameraStack[camera]->vfunc4(&viewport);
        }
        dev->vfunc9(cameraStack[camera]);
        dev->vfunc24();
        dev->vfunc59(4);
    }
    dev->vfunc11();
    if (ambient != NULL) {
        dev->vfunc12((ColorRGBA*)ambient);
    }
    for (i = 0; i < activeLightCount; i++) {
        dev->vfunc13((Unk_800263C0*)activeLights[i]);
    }
    e = running;
    while (1) {
        if (e == NULL) {
            break;
        }
        e->vfunc3(dev);
        e = e->next;
    }
    e = running;
    while (1) {
        if (e == NULL) {
            break;
        }
        e->vfunc4(dev);
        e = e->next;
    }
}
#else
INCLUDE_ASM("src/seg3/tu_108B60", func_80141484);
#endif

static inline s32 Movie_startsFirst(Unk_80142D84_Movie* m) {
    return m->byStart[m->nextStart]->start <= m->byEnd[m->nextEnd]->end;
}

// Starts the events whose start and stops those whose end lies in `from`..`to`, in time order.
void Unk_80142D84_Movie::func_80141634(u32 from, u32 to) {
    while (1) {
        if (nextStart < eventCount && Movie_startsFirst(this)) {
            Unk_8012C960* e = byStart[nextStart];
            u32 t = e->start;
            s32 in = FALSE;
            if (t >= from) {
                in = t <= to;
            }
            if (!in) {
                return;
            }
            if (!e->active) {
                e->vfunc5(this, set->listener);
                func_80141A90(byStart[nextStart]);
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
            Unk_8012C960* e = byEnd[nextEnd];
            if (e->active) {
                e->vfunc6(this, set->listener);
                func_80141A6C(byEnd[nextEnd]);
            }
            nextEnd++;
        }
    }
}

void func_801417CC(s32 heap) {
    D_80148330 = heap;
}

// The camera on top of the stack.
GolCameraBase* Unk_80142D84_Movie::func_801417D8() {
    if (cameraDepth != 0) {
        return cameraStack[cameraDepth - 1];
    }
    return NULL;
}

// Finds the models of the model events in the set's worlds.
void Unk_80142D84_Movie::func_80141800() {
    u32 i;

    for (i = 0; i < modelCount; i++) {
        models[i].func_8013F7AC();
    }
}

// Removes a light.
void Unk_80142D84_Movie::func_80141860(Unk_801476D4* light) {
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
void Unk_80142D84_Movie::func_801418EC(Unk_801476D4* light) {
    u32 i;

    for (i = 0; i < activeLightCount; i++) {
        if (activeLights[i] == light) {
            return;
        }
    }
    if (activeLightCount >= 3) {
        func_80141860(activeLights[0]);
    }
    activeLights[activeLightCount++] = light;
}

void Unk_80142D84_Movie::func_80141970(Unk_801215CC* color) {
    if (ambient == color) {
        ambient = NULL;
    }
}

void Unk_80142D84_Movie::func_80141984(Unk_801215CC* color) {
    ambient = color;
}

// Removes a camera from the stack.
void Unk_80142D84_Movie::func_8014198C(GolCameraBase* camera) {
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
u32 Unk_80142D84_Movie::func_80141A18(GolCameraBase* camera) {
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
void Unk_80142D84_Movie::func_80141A6C(Unk_8012C960* e) {
    Unk_8012C960* prev = e->prev;
    Unk_8012C960* next = e->next;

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
void Unk_80142D84_Movie::func_80141A90(Unk_8012C960* e) {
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
void Unk_80142D84_Movie::func_80141AB4(s32 frames) {
    Unk_8012C960* e;

    e = running;
    while (1) {
        if (e == NULL) {
            break;
        }
        e->vfunc2(frames);
        e = e->next;
    }
}

void Unk_80142D84_Movie::func_80141B08(Viewport* vp) {
    viewport = *vp;
    flags |= 0x10;
}

// Stops playing.
void Unk_80142D84_Movie::func_80141B38() {
    flags &= ~0xD;
}

// Rewinds: stops the running events.
void Unk_80142D84_Movie::func_80141B4C() {
    time = 0;
    ticks = 0;
    nextStart = 0;
    nextEnd = 0;
    frames = 0;
    while (1) {
        Unk_8012C960* e = running;
        if (e == NULL) {
            break;
        }
        Unk_8013F998* l = set->listener;
        e->vfunc6(this, l);
        func_80141A6C(running);
    }
    flags &= ~0xC;
}

// Plays (from the start when it has ended).
void Unk_80142D84_Movie::func_80141BCC() {
    if (flags & 4) {
        func_80141B4C();
    }
    flags = (flags | 1) & ~4;
}

void Unk_80142D84_Movie::func_80141C18(GolFileParser* p) {
    u32 i;

    lightCount = p->beginArray();
    func_8004B3BC(D_80148330);
    lights = new Unk_8012C920[lightCount];
    func_8004B390();
    if (lights == NULL) {
        __assert("", 0, 0, 0);
    }
    for (i = 0; i < lightCount; i++) {
        lights[i].func_80140250(p);
    }
    p->expectToken(6);
}

void Unk_80142D84_Movie::func_80141D5C(GolFileParser* p) {
    u32 i;

    ambientCount = p->beginArray();
    func_8004B3BC(D_80148330);
    ambients = new Unk_8012C9A8[ambientCount];
    func_8004B390();
    if (ambients == NULL) {
        __assert("", 0, 0, 0);
    }
    for (i = 0; i < ambientCount; i++) {
        ambients[i].func_80140830(p);
    }
    p->expectToken(6);
}

void Unk_80142D84_Movie::func_80141EA0(GolFileParser* p) {
    u32 i;

    unk14 = p->beginArray();
    func_8004B3BC(D_80148330);
    unk18 = new Unk_8012CB30[unk14];
    func_8004B390();
    if (unk18 == NULL) {
        __assert("", 0, 0, 0);
    }
    for (i = 0; i < unk14; i++) {
        unk18[i].func_80142E80(p);
    }
    p->expectToken(6);
}

void Unk_80142D84_Movie::func_80141FB4(GolFileParser* p) {
    u32 i;

    modelCount = p->beginArray();
    func_8004B3BC(D_80148330);
    models = new Unk_8012C830[modelCount];
    func_8004B390();
    if (models == NULL) {
        __assert("", 0, 0, 0);
    }
    for (i = 0; i < modelCount; i++) {
        models[i].func_8013F480(set, p);
    }
    p->expectToken(6);
}

void Unk_80142D84_Movie::func_801420D4(GolFileParser* p) {
    u32 i;

    cameraCount = p->beginArray();
    func_8004B3BC(D_80148330);
    cameras = new Unk_8012C898[cameraCount];
    func_8004B390();
    if (cameras == NULL) {
        __assert("", 0, 0, 0);
    }
    for (i = 0; i < cameraCount; i++) {
        cameras[i].func_8013FEE0(set, p);
    }
    p->expectToken(6);
}

void Unk_80142D84_Movie::func_801421F4() {
    Movie_init(this);
}

#ifdef NON_MATCHING
// differs: matches; needs its atlas name (_._18Unk_80142D84_Movie)
Unk_80142D84_Movie::~Unk_80142D84_Movie() {
    func_80140FF4();
}
#else
INCLUDE_ASM("src/seg3/tu_108B60", func_801422B4);
#endif

Unk_80142D84_Movie::Unk_80142D84_Movie() {
    func_801421F4();
}
