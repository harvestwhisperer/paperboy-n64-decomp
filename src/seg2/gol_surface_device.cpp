#include "common.h"
#include "types/render/n64_offscreen_device.h"
#include "types/render/draw_state.h"

void GolSurfaceDevice::setSurface(GolSurface* surf) {
    surface = surf;
}

GolSurfaceDevice::GolSurfaceDevice() {
    drawState = NULL;
    surface = NULL;
}

void GolSurfaceDevice::attach(GolCommonDrawState* ds, GolSurface* surf) {
    if (flags & RENDERDEV_OPEN) {
        close();
    }
    this->surface = surf;
    ds->addDevice(this);
    this->drawState = ds;
    flags = RENDERDEV_OPEN;
}

void GolSurfaceDevice::close() {
    if (drawState != NULL) {
        drawState->removeDevice(this);
        drawState = NULL;
    }
}

GolSurface* GolSurfaceDevice::getSurface() {
    return surface;
}

void GolSurfaceDevice::beginScene(s32 flags) {
}
