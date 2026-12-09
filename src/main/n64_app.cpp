#include "common.h"
#include "PR/os.h"
#include "segment_symbols.h"
#include "types/app.h"
#include "types/render/gol_render_device.h"
#include "src/main/n64_platform.h"
#include "src/main/gol_stream.h"
#include "src/main/pak_note_name.h"

#ifdef NON_MATCHING
// The platform object; the compiler writes its static constructor and destructor.
// differs: -O2 emits them after the TU's functions, _GLOBAL_.D first; under -O3, with the
// methods defined in the reverse of the ROM's order (constructor first), the whole TU matches
// (docs/compiler.md, research/decomp/main_n64_app.md)
static N64Platform gN64Platform;
#else
INCLUDE_ASM("src/main/n64_app", _GLOBAL_.I.gN64Platform);

INCLUDE_ASM("src/main/n64_app", _GLOBAL_.D.gN64Platform);
#endif

s32 N64App::getVideoFlags(s32 flags) {
    s32 v = 0x80;
    if (flags & 0x10) {
        v = 0x1080;
    }
    if (flags & 0x40) {
        v |= 0x8;
    }
    if (osTvType == 0) {
        v |= 0x10;
    } else if (osTvType == 2) {
        v |= 0x100000;
    }
    return v;
}

N64ControllerSystem* N64App::getControllerSystem() {
    return &this->subD0E8;
}

s32 N64App::updateFrame() {
    OSTime t = osGetTime();
    u32 lo = t;
    u64 dt = lo - this->unk11AA8;
    this->unk90 = dt / 0xB71B;
    if (this->unk94 < this->unk90) {
        this->unk90 = this->unk94;
    }
    this->unk11AA8 = lo;
    this->unk8C = lo / 1000000;
    this->subD0E8.poll(this->unk90);
    return 1;
}

void N64App::vfunc11() {
}

s32 N64App::openDisplay(s32 a, s32 b, s32 c, s32 d) {
    if (this->unk0 & 2) {
        this->stopControllers();
        this->closeDisplay();
    }
    this->unk7C = a;
    this->unk80 = b;
    this->unk84 = c;
    this->unk0 = (this->unk0 & ~0x7A) | (d & 0x78);
    s32 r = this->getVideoFlags(this->unk0);
    s32 result = this->unk70->resetMode(a, b, c, r);
    GolRenderDevice* device = this->unk70->unk1C;
    this->unk78 = (s32)device;
    this->unk74 = (s32)device->getSurface();
    this->unk0 |= 2;
    this->startControllers();
    return result;
}

void N64App::openRomArchive() {
    GolFile* io = &this->io[0];
    if (io->openRom((s32)jam_ROM_START, romfill_ROM_START - jam_ROM_START, 0x82, 0x8000)) {
        __assert("", 0, 0, 0);
    }
    GolFileSource* archive = &this->archives[0];
    this->unk68 = 1;
    archive->open(io);
    gGolStreamArchives = archive;
    gGolStreamArchiveCount = 1;
}

void N64App::releaseDrawState() {
    this->unk6C = 0;
    this->unk70 = NULL;
}

void N64App::createDrawState() {
    this->unk6C = &this->inner;
    this->unk70 = (N64DrawState*)this->inner.getDrawState();
}

void N64App::stopControllers() {
    this->subD0E8.shutdown();
}

void N64App::startControllers() {
    N64ControllerSystem* sub = &this->subD0E8;
    sub->sched = &this->unk70->scheduler;
    sub->start();
}

void N64App::close() {
    this->closeDisplay();
    this->unk0 = 0;
}

void N64App::closeDisplay() {
    N64DrawState* h = this->unk70;
    this->unk74 = 0;
    this->unk78 = 0;
    if (h != NULL && (h->unkC & 1)) {
        h->close();
    }
    this->unk0 &= ~2;
}

void N64App::open(const char* name, s32 doInit) {
    if (this->unk0 & 1) {
        this->close();
    }
    if (doInit) {
        this->openRomArchive();
    }
    this->createDrawState();
    this->unk0 |= 1;
    u32 t = osGetTime();
    this->unk11AA8 = t;
    this->unk8C = t / 1000000;
}

N64App::~N64App() {
    this->close();
}

N64App::N64App() {
    this->unk11AA8 = 0;
}
