#include "common.h"
#include "types/render/n64_offscreen_device.h"
#include "types/render/draw_state.h"

void GolSurfaceDevice::beginScene(s32 flags) {
}

GolSurface* GolSurfaceDevice::getSurface() {
    return surface;
}

void GolSurfaceDevice::close() {
    if (drawState != NULL) {
        drawState->removeDevice(this);
        drawState = NULL;
    }
}

void GolSurfaceDevice::attach(GolCommonDrawState* ds, GolSurface* surf) {
    if (flags & 1) {
        close();
    }
    this->surface = surf;
    ds->addDevice(this);
    this->drawState = ds;
    flags = 1;
}

GolSurfaceDevice::GolSurfaceDevice() {
    drawState = NULL;
    surface = NULL;
}

void GolSurfaceDevice::setSurface(GolSurface* surf) {
    surface = surf;
}
