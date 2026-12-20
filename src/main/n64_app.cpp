#include "common.h"
#include "PR/os.h"
#include "segment_symbols.h"
#include "types/app.h"
#include "types/render/gol_render_device.h"
#include "src/main/n64_platform.h"
#include "src/main/gol_stream.h"
#include "src/main/pak_note_name.h"

// Built -O3 (Makefile O3_SRCS): every function here is deferred to the end of the TU and emitted
// in reverse order of definition, after the platform object's static constructor and destructor.
// So the source is in the reverse of the ROM's order.

// The platform object.
static N64Platform gN64Platform;

N64App::N64App() {
    this->lastFrameTime = 0;
}

N64App::~N64App() {
    this->close();
}

void N64App::open(const char* name, s32 doInit) {
    if (this->flags & APP_OPEN) {
        this->close();
    }
    if (doInit) {
        this->openRomArchive();
    }
    this->createDrawState();
    this->flags |= APP_OPEN;
    u32 t = osGetTime();
    this->lastFrameTime = t;
    this->timeStamp = t / 1000000;
}

void N64App::closeDisplay() {
    N64DrawState* h = this->drawState;
    this->renderSurface = NULL;
    this->renderDevice = NULL;
    if (h != NULL && (h->flags & DRAWSTATE_OPEN)) {
        h->close();
    }
    this->flags &= ~APP_DISPLAY_OPEN;
}

void N64App::close() {
    this->closeDisplay();
    this->flags = 0;
}

void N64App::startControllers() {
    N64ControllerSystem* sub = &this->controllers;
    sub->sched = &this->drawState->scheduler;
    sub->start();
}

void N64App::stopControllers() {
    this->controllers.shutdown();
}

void N64App::createDrawState() {
    this->platform = &this->n64Platform;
    this->drawState = (N64DrawState*)this->n64Platform.getDrawState();
}

void N64App::releaseDrawState() {
    this->platform = 0;
    this->drawState = NULL;
}

void N64App::openRomArchive() {
    GolFile* io = &this->io[0];
    if (io->openRom((s32)jam_ROM_START, romfill_ROM_START - jam_ROM_START, OPEN_READ | OPEN_80, 0x8000)) {
        __assert("", 0, 0, 0);
    }
    GolFileSource* archive = &this->archives[0];
    this->archiveCount = 1;
    archive->open(io);
    gGolStreamArchives = archive;
    gGolStreamArchiveCount = 1;
}

s32 N64App::openDisplay(s32 a, s32 b, s32 c, s32 d) {
    if (this->flags & APP_DISPLAY_OPEN) {
        this->stopControllers();
        this->closeDisplay();
    }
    this->displayWidth = a;
    this->displayHeight = b;
    this->displayDepth = c;
    this->flags = (this->flags & ~(APP_DISPLAY_OPEN | APP_8 | APP_ZBUFFER | APP_20 | APP_ANTI_ALIAS)) |
                  (d & (APP_8 | APP_ZBUFFER | APP_20 | APP_ANTI_ALIAS));
    s32 r = this->getVideoFlags(this->flags);
    s32 result = this->drawState->resetMode(a, b, c, r);
    GolRenderDevice* device = this->drawState->currentDevice;
    this->renderDevice = device;
    this->renderSurface = device->getSurface();
    this->flags |= APP_DISPLAY_OPEN;
    this->startControllers();
    return result;
}

void N64App::vfunc11() {
}

s32 N64App::updateFrame(void* session) {
    OSTime t = osGetTime();
    u32 lo = t;
    u64 dt = lo - this->lastFrameTime;
    this->frameTicks = dt / TICKS_PER_MSEC;
    if (this->maxFrameTicks < this->frameTicks) {
        this->frameTicks = this->maxFrameTicks;
    }
    this->lastFrameTime = lo;
    this->timeStamp = lo / 1000000;
    this->controllers.poll(this->frameTicks);
    return 1;
}

N64ControllerSystem* N64App::getControllerSystem() {
    return &this->controllers;
}

s32 N64App::getVideoFlags(s32 flags) {
    s32 v = DRAWSTATE_DITHER_FILTER;
    if (flags & APP_ZBUFFER) {
        v = DRAWSTATE_DITHER_FILTER | DRAWSTATE_ZBUFFER;
    }
    if (flags & APP_ANTI_ALIAS) {
        v |= DRAWSTATE_ANTI_ALIAS;
    }
    if (osTvType == OS_TV_PAL) {
        v |= DRAWSTATE_PAL;
    } else if (osTvType == OS_TV_MPAL) {
        v |= DRAWSTATE_MPAL;
    }
    return v;
}
