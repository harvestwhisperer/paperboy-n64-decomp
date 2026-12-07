#include "common.h"
#include "types/app.h"


void GolApp::closeArchives() {
    for (u32 i = 0; i < this->unk68; i++) {
        this->archives[i].resetRoot();
    }
}

void GolApp::setDisplayMode(s32 a, s32 b, s32 c, s32 d) {
    this->openDisplay(a, b, c, d);
}

void GolApp::func_8000C74C() {
    if (this->unk88 != NULL) {
        this->unk88->vfunc1();
    }
}

void GolApp::swapBuffers() {
    this->unk70->swapBuffers();
}

void GolApp::releaseDisplay() {
    this->closeDisplay();
}

GolApp::~GolApp() {
    this->unk6C = 0;
    this->unk70 = NULL;
    this->unk74 = 0;
    this->unk78 = 0;
    this->unk0 = 0;
    this->unk7C = 0;
    this->unk80 = 0;
    this->unk84 = 0;
    this->unk8C = 0;
    this->unk90 = 0;
    this->unk94 = 0x64;
    this->unk68 = 0;
    this->unk98 = 0;
    this->unk88 = NULL;
}

GolApp::GolApp() {
    this->unk6C = 0;
    this->unk70 = 0;
    this->unk74 = 0;
    this->unk78 = 0;
    this->unk0 = 0;
    this->unk7C = 0;
    this->unk80 = 0;
    this->unk84 = 0;
    this->unk8C = 0;
    this->unk90 = 0;
    this->unk94 = 0x64;
    this->unk68 = 0;
    this->unk98 = 0;
    this->unk88 = 0;
}

void GolApp::reset() {
    this->unk6C = 0;
    this->unk70 = NULL;
    this->unk74 = 0;
    this->unk78 = 0;
    this->unk0 = 0;
    this->unk7C = 0;
    this->unk80 = 0;
    this->unk84 = 0;
    this->unk8C = 0;
    this->unk90 = 0;
    this->unk94 = 0x64;
    this->unk68 = 0;
    this->unk98 = 0;
    this->unk88 = NULL;
}

s32 GolApp::getFlags() {
    return this->unk0;
}

GolFileSource* GolApp::getArchive(s32 idx) {
    return &this->archives[idx];
}

void GolApp::func_8000CA24() {
    this->unk0 &= ~0x4000;
}

void GolApp::func_8000CA38() {
    this->unk0 |= 0x4000;
}

s32 GolApp::func_8000CA48() {
    return this->unk0 & 0x4000;
}

s32 GolApp::getArchiveCount() {
    return this->unk68;
}

s32 GolApp::func_8000CA60() {
    return this->unk98;
}

s32 GolApp::func_8000CA6C() {
    return this->unk0 & 0x10;
}

s32 GolApp::func_8000CA78() {
    return this->unk0 & 0x100;
}

void GolApp::setMaxFrameTicks(s32 v) {
    this->unk94 = v;
}

s32 GolApp::getMaxFrameTicks() {
    return this->unk94;
}

s32 GolApp::getFrameTicks() {
    return this->unk90;
}

s32 GolApp::getTimeStamp() {
    return this->unk8C;
}

s32 GolApp::getRenderDevice() {
    return this->unk78;
}

s32 GolApp::getRenderSurface() {
    return this->unk74;
}

N64DrawState* GolApp::getDrawState() {
    return this->unk70;
}

N64Platform* GolApp::getPlatform() {
    return this->unk6C;
}

s32 GolApp::func_8000CAE0() {
    return this->unk70->unkC & 0x2000;
}

s32 GolApp::func_8000CAF0() {
    return this->unk0 & 8;
}

s32 GolApp::isDisplayOpen() {
    return this->unk0 & 2;
}

s32 GolApp::isOpen() {
    return this->unk0 & 1;
}
