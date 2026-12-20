#include "common.h"
#include "PR/os_vi.h"
#include "types/render/draw_state.h"
#include "src/main/n64_draw_state.h"
#include "src/main/n64_camera.h"

u64 gSchedulerStack[0x2000 / sizeof(u64)];

// The bits of an index into sViModeTable: the video mode of a display.
#define VIMODE_INTERLACED 0x1
#define VIMODE_ANTI_ALIAS 0x2
#define VIMODE_32BIT 0x4
#define VIMODE_HIGH_RES 0x8
#define VIMODE_PAL 0x10
#define VIMODE_MPAL 0x20

static const s32 sViModeTable[] = {
    OS_VI_NTSC_LPN1, OS_VI_NTSC_LPF1, OS_VI_NTSC_LAN1, OS_VI_NTSC_LAF1,
    OS_VI_NTSC_LPN2, OS_VI_NTSC_LPF2, OS_VI_NTSC_LAN2, OS_VI_NTSC_LAF2,
    OS_VI_NTSC_HPF1, OS_VI_NTSC_HPN1, OS_VI_NTSC_HAF1, OS_VI_NTSC_HAN1,
    OS_VI_NTSC_HPF2, OS_VI_NTSC_HPN2,
    -1, -1,
#if defined(VERSION_PAL)
    OS_VI_FPAL_LPN1, OS_VI_FPAL_LPF1, OS_VI_FPAL_LAN1, OS_VI_FPAL_LAF1,
    OS_VI_FPAL_LPN2, OS_VI_FPAL_LPF2, OS_VI_FPAL_LAN2, OS_VI_FPAL_LAF2,
    OS_VI_FPAL_HPF1, OS_VI_FPAL_HPN1, OS_VI_FPAL_HAF1, OS_VI_FPAL_HAN1,
    OS_VI_FPAL_HPF2, OS_VI_FPAL_HPN2,
#else
    OS_VI_PAL_LPN1, OS_VI_PAL_LPF1, OS_VI_PAL_LAN1, OS_VI_PAL_LAF1,
    OS_VI_PAL_LPN2, OS_VI_PAL_LPF2, OS_VI_PAL_LAN2, OS_VI_PAL_LAF2,
    OS_VI_PAL_HPF1, OS_VI_PAL_HPN1, OS_VI_PAL_HAF1, OS_VI_PAL_HAN1,
    OS_VI_PAL_HPF2, OS_VI_PAL_HPN2,
#endif
    -1, -1,
    OS_VI_MPAL_LPN1, OS_VI_MPAL_LPF1, OS_VI_MPAL_LAN1, OS_VI_MPAL_LAF1,
    OS_VI_MPAL_LPN2, OS_VI_MPAL_LPF2, OS_VI_MPAL_LAN2, OS_VI_MPAL_LAF2,
    OS_VI_MPAL_HPF1, OS_VI_MPAL_HPN1, OS_VI_MPAL_HAF1, OS_VI_MPAL_HAN1,
    OS_VI_MPAL_HPF2, OS_VI_MPAL_HPN2,
    -1, -1,
};

s32 N64DrawState::applyVideoMode() {
    s32 idx = 0;
    if (this->flags & DRAWSTATE_INTERLACED) {
        idx |= VIMODE_INTERLACED;
    }
    if (this->flags & DRAWSTATE_ANTI_ALIAS) {
        idx |= VIMODE_ANTI_ALIAS;
    }
    if (this->depth == 32) {
        idx |= VIMODE_32BIT;
    }
    if ((u32)this->height > 240U) {
        idx |= VIMODE_HIGH_RES;
    }
    if (this->flags & DRAWSTATE_PAL) {
        idx |= VIMODE_PAL;
    } else if (this->flags & DRAWSTATE_MPAL) {
        idx |= VIMODE_MPAL;
    }
    s32 vimode = sViModeTable[idx];
    OSViMode* vi_mode = &osViModeTable[vimode];
    if (this->schedulerCreated == 0) {
        osCreateScheduler(&this->scheduler, gSchedulerStack + ARRAY_COUNT(gSchedulerStack), 19, vimode, 1);
        this->schedulerCreated = 1;
    } else {
        osViSetMode(vi_mode);
    }
    osViBlack(1);

#if defined(VERSION_US)
    this->unblankOnSwap = 1;
#endif

    if (idx & VIMODE_HIGH_RES) {
        if (this->width != 640) {
            vi_mode->comRegs.width = this->width;
            vi_mode->comRegs.xScale = (s32)((this->width << 10) / 640.0f);
            vi_mode->fldRegs[1].origin = vi_mode->fldRegs[0].origin = this->width << 1;
        }
        if (this->height != 480) {
            vi_mode->fldRegs[1].yScale = vi_mode->fldRegs[0].yScale = (s32)((this->height << 10) / 480.0f);
        }
    } else {
        vi_mode->comRegs.width = this->width;
        vi_mode->comRegs.xScale = (s32)((this->width << 10) / 640.0f);
        vi_mode->fldRegs[1].origin = vi_mode->fldRegs[0].origin = this->width << 1;
    }
    this->applyViFeatures();
    return 0;
}

OSMesgQueue* N64DrawState::getSchedulerCmdQueue() {
    return osScGetCmdQ(&this->scheduler);
}

OSSched* N64DrawState::getScheduler() {
    return &this->scheduler;
}

s32 N64DrawState::isUnblankOnSwap() {
    return this->unblankOnSwap;
}

void N64DrawState::clearUnblankOnSwap() {
    this->unblankOnSwap = 0;
}

N64DrawState::N64DrawState() {
    memset(&this->scheduler, 0, sizeof(OSSched));
    this->surface = &this->frameBuffer;
    this->currentDevice = &this->renderContext;
    this->schedulerCreated = 0;
    this->unblankOnSwap = 0;
}

N64DrawState::~N64DrawState() {
    this->close();
}

s32 N64DrawState::startRenderContext() {
    N64RenderContext* inner = &this->renderContext;
    s32 ret;
    if (inner->flags & RENDERDEV_OPEN) {
        ret = inner->N64RenderContext::restore();
    } else {
        inner->open(this, &this->frameBuffer, this->flags & DRAWSTATE_ZBUFFER, 640);
        ret = 0;
    }
    return ret;
}

void N64DrawState::enableDitherFilter() {
    this->flags |= DRAWSTATE_DITHER_FILTER;
    this->applyViFeatures();
}

void N64DrawState::disableDitherFilter() {
    this->flags &= ~DRAWSTATE_DITHER_FILTER;
    this->applyViFeatures();
}

void N64DrawState::applyViFeatures() {
    u32 flags = 0;
    flags |= (this->flags & (DRAWSTATE_GAMMA | DRAWSTATE_GAMMA_DITHER)) ? OS_VI_GAMMA_ON : OS_VI_GAMMA_OFF;
    flags |= (this->flags & DRAWSTATE_GAMMA_DITHER) ? OS_VI_GAMMA_DITHER_ON : OS_VI_GAMMA_DITHER_OFF;
    flags |= (this->flags & DRAWSTATE_DITHER_FILTER) ? OS_VI_DITHER_FILTER_ON : OS_VI_DITHER_FILTER_OFF;
    flags |= (this->flags & DRAWSTATE_DIVOT) ? OS_VI_DIVOT_ON : OS_VI_DIVOT_OFF;
    osViSetSpecialFeatures(flags);
}
