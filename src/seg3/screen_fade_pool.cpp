#include "common.h"
#include "types/screen_fade_pool.h"
#include "types/screen_fade.h"
#include "src/main/operator_new.h"
#include "src/main/game_main.h"
#include "src/seg3/screen_fade_pool.h"

// The heap the fade pool allocates from (-1: the default).
s32 gScreenFadePoolHeapId = -1;

static inline ScreenFade* fadeAt(ScreenFadePool* pool, u32 i) {
    return (ScreenFade*)(i * sizeof(ScreenFade) + (u32)pool->fades);
}

static inline void clear(ScreenFadePool* pool) {
    if (pool->fades != NULL) {
        for (u32 i = 0; i < pool->count; i++) {
            pool->fades[i].release();
        }
        delete[] pool->fades;
        pool->fades = NULL;
    }
    pool->count = 0;
}

// Makes room for `count` fades (on the module's heap), dropping the old ones.
void ScreenFadePool::init(s32 count) {
    if (fades != NULL) {
        clear(this);
    }
    if (count != 0) {
        Heap_PushId(gScreenFadePoolHeapId);
        fades = new ScreenFade[count];
        Heap_PopId();
        if (fades == NULL) {
            __assert("", 0, 0, 0);
        }
        this->count = count;
    }
}

ScreenFadePool::ScreenFadePool() {
    fades = NULL;
    count = 0;
}

ScreenFadePool::~ScreenFadePool() {
    release();
}

void ScreenFadePool::release() {
    clear(this);
}

// Starts a fade in the first free slot; NULL when all are running.
ScreenFade* ScreenFadePool::startFade(u32 duration, s32 fadeIn, GolMaterial* material, GolCameraBase* camera) {
    u32 i;

    for (i = 0; i < count; i++) {
        ScreenFade* fade = fadeAt(this, i);
        if (!(fade->flags & SCREENFADE_ACTIVE)) {
            break;
        }
    }
    if (i == count) {
        return NULL;
    }
    fades[i].start(duration, fadeIn, material, camera);
    return &fades[i];
}

void ScreenFadePool::stopFade(ScreenFade* fade) {
    if (fade->flags & SCREENFADE_ACTIVE) {
        fade->stop();
    }
}

s32 ScreenFadePool::isRunning() {
    for (u32 i = 0; i < count; i++) {
        ScreenFade* fade = fadeAt(this, i);
        if (fade->flags & SCREENFADE_ACTIVE) {
            return TRUE;
        }
    }
    return FALSE;
}

void ScreenFadePool::update(s32 dt) {
    for (u32 i = 0; i < count; i++) {
        ScreenFade* fade = fadeAt(this, i);
        if (fade->flags & SCREENFADE_ACTIVE) {
            fade->update(dt);
        }
    }
}

void ScreenFadePool::draw(GolRenderDevice* dev) {
    for (u32 i = 0; i < count; i++) {
        ScreenFade* fade = fadeAt(this, i);
        if (fade->flags & SCREENFADE_ACTIVE) {
            fade->draw(dev);
        }
    }
}

void ScreenFadePool::stopAll() {
    for (u32 i = 0; i < count; i++) {
        ScreenFade* fade = fadeAt(this, i);
        if (fade->flags & SCREENFADE_ACTIVE) {
            fade->stop();
        }
    }
}

// The linker filled the rest of the word after the TU's one literal with junk.
#if defined(VERSION_PAL)
RODATA_JUNK("0x80, 0x00, 0x00");
#else
RODATA_JUNK("0x0B, 0x38, 0xE8");
#endif

void ScreenFadePool_SetHeapId(s32 heap) {
    gScreenFadePoolHeapId = heap;
}
