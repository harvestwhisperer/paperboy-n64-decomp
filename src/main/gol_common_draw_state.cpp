#include "common.h"
#include "types/render/draw_state.h"

s32 GolCommonDrawState::vfunc31() {
    return 0;
}

s32 GolCommonDrawState::vfunc32() {
    return 0;
}

s32 GolCommonDrawState::vfunc33() {
    return 0;
}

GolRenderDevice* GolCommonDrawState::getCurrentDevice() {
    return this->unk1C;
}

GolCommonDrawState::GolCommonDrawState() {
    this->unk18 = NULL;
    this->unk1C = NULL;
}

s32 GolCommonDrawState::resetMode(s32 a, s32 b, s32 c, s32 d) {
    s32 ret = GolDrawState::resetMode(a, b, c, d);
    if (ret) {
        return ret;
    }

    s32 tmp = this->startRenderContext();
    if (tmp) {
        return tmp;
    }

    return 0;
}

void GolCommonDrawState::close() {
    GolRenderDevice* node = this->unk18;
    while (node != NULL) {
        GolRenderDevice* nx = node->next;
        node->close();
        node = nx;
    }
    GolDrawState::close();
}

void GolCommonDrawState::suspend() {
    GolRenderDevice* node = this->unk18;
    while (node != NULL) {
        node->release();
        node = node->next;
    }
    GolDrawState::suspend();
}

s32 GolCommonDrawState::setMode(s32 a, s32 b, s32 c, s32 d) {
    GolDrawState::setMode(a, b, c, d);

    s32 ret = this->startRenderContext();
    if (ret) {
        return ret;
    }

    GolRenderDevice* node = this->unk18;
    while (node != NULL) {
        if (node != this->unk1C) {
            node->restore();
        }
        node = node->next;
    }

    return 0;
}

void GolCommonDrawState::addDevice(GolRenderDevice* node) {
    node->next = this->unk18;
    this->unk18 = node;
}

void GolCommonDrawState::removeDevice(GolRenderDevice* node) {
    GolRenderDevice* head = this->unk18;
    if (head == NULL) {
        return;
    }
    if (node == head) {
        this->unk18 = node->next;
        return;
    }
    GolRenderDevice* prev = head;
    GolRenderDevice* curr = head->next;
    while (curr != NULL) {
        if (curr == node) {
            prev->next = curr->next;
            curr->next = NULL;
            return;
        }
        GolRenderDevice* next = curr->next;
        prev = curr;
        curr = next;
    }
}

s32 GolCommonDrawState::vfunc12() {
    return 1;
}

s32 GolCommonDrawState::vfunc11() {
    return 0x10;
}

s32 GolCommonDrawState::vfunc13() {
    return 1;
}

s32 GolCommonDrawState::vfunc14() {
    return 1;
}

s32 GolCommonDrawState::vfunc15() {
    return 1;
}

s32 GolCommonDrawState::vfunc16() {
    return 1;
}

s32 GolCommonDrawState::vfunc17() {
    return 1;
}

s32 GolCommonDrawState::vfunc18() {
    return 1;
}

s32 GolCommonDrawState::vfunc19() {
    return 1;
}

s32 GolCommonDrawState::vfunc20() {
    return 1;
}

s32 GolCommonDrawState::vfunc21() {
    return 1;
}

s32 GolCommonDrawState::vfunc22() {
    return 1;
}

s32 GolCommonDrawState::vfunc23() {
    return 1;
}

s32 GolCommonDrawState::vfunc24() {
    return 1;
}

s32 GolCommonDrawState::vfunc28() {
    return 1;
}

s32 GolCommonDrawState::vfunc29() {
    return 1;
}

s32 GolCommonDrawState::vfunc25() {
    return 0;
}

s32 GolCommonDrawState::vfunc27() {
    return 1;
}

s32 GolCommonDrawState::vfunc30() {
    return 0;
}

s32 GolCommonDrawState::vfunc26() {
    return 0;
}
