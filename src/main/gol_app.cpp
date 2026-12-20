#include "common.h"
#include "types/app.h"

s32 GolApp::isOpen() {
    return this->flags & APP_OPEN;
}

s32 GolApp::isDisplayOpen() {
    return this->flags & APP_DISPLAY_OPEN;
}

s32 GolApp::func_8000CAF0() {
    return this->flags & APP_8;
}

s32 GolApp::func_8000CAE0() {
    return this->drawState->flags & DRAWSTATE_2000;
}

N64Platform* GolApp::getPlatform() {
    return this->platform;
}

N64DrawState* GolApp::getDrawState() {
    return this->drawState;
}

GolSurface* GolApp::getRenderSurface() {
    return this->renderSurface;
}

GolRenderDevice* GolApp::getRenderDevice() {
    return this->renderDevice;
}

s32 GolApp::getTimeStamp() {
    return this->timeStamp;
}

s32 GolApp::getFrameTicks() {
    return this->frameTicks;
}

s32 GolApp::getMaxFrameTicks() {
    return this->maxFrameTicks;
}

void GolApp::setMaxFrameTicks(s32 v) {
    this->maxFrameTicks = v;
}

s32 GolApp::func_8000CA78() {
    return this->flags & APP_100;
}

s32 GolApp::usesZBuffer() {
    return this->flags & APP_ZBUFFER;
}

s32 GolApp::func_8000CA60() {
    return this->unk98;
}

s32 GolApp::getArchiveCount() {
    return this->archiveCount;
}

s32 GolApp::func_8000CA48() {
    return this->flags & APP_4000;
}

void GolApp::func_8000CA38() {
    this->flags |= APP_4000;
}

void GolApp::func_8000CA24() {
    this->flags &= ~APP_4000;
}

GolFileSource* GolApp::getArchive(s32 idx) {
    return &this->archives[idx];
}

s32 GolApp::getFlags() {
    return this->flags;
}

void GolApp::reset() {
    this->platform = 0;
    this->drawState = NULL;
    this->renderSurface = NULL;
    this->renderDevice = NULL;
    this->flags = 0;
    this->displayWidth = 0;
    this->displayHeight = 0;
    this->displayDepth = 0;
    this->timeStamp = 0;
    this->frameTicks = 0;
    this->maxFrameTicks = 100;
    this->archiveCount = 0;
    this->unk98 = 0;
    this->unk88 = NULL;
}

GolApp::GolApp() {
    this->platform = 0;
    this->drawState = 0;
    this->renderSurface = NULL;
    this->renderDevice = NULL;
    this->flags = 0;
    this->displayWidth = 0;
    this->displayHeight = 0;
    this->displayDepth = 0;
    this->timeStamp = 0;
    this->frameTicks = 0;
    this->maxFrameTicks = 100;
    this->archiveCount = 0;
    this->unk98 = 0;
    this->unk88 = 0;
}

GolApp::~GolApp() {
    this->platform = 0;
    this->drawState = NULL;
    this->renderSurface = NULL;
    this->renderDevice = NULL;
    this->flags = 0;
    this->displayWidth = 0;
    this->displayHeight = 0;
    this->displayDepth = 0;
    this->timeStamp = 0;
    this->frameTicks = 0;
    this->maxFrameTicks = 100;
    this->archiveCount = 0;
    this->unk98 = 0;
    this->unk88 = NULL;
}

void GolApp::releaseDisplay() {
    this->closeDisplay();
}

void GolApp::swapBuffers() {
    this->drawState->swapBuffers();
}

void GolApp::func_8000C74C() {
    if (this->unk88 != NULL) {
        this->unk88->vfunc1();
    }
}

void GolApp::setDisplayMode(s32 a, s32 b, s32 c, s32 d) {
    this->openDisplay(a, b, c, d);
}

void GolApp::closeArchives() {
    for (u32 i = 0; i < this->archiveCount; i++) {
        this->archives[i].resetRoot();
    }
}
