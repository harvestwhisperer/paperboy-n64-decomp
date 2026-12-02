#pragma implementation "unk_80003BF8.h"
#include "common.h"
#include "types/unk_80003BF8.h"

void Unk_80003BF8::vfunc12(Unk_8003C700* l) {
    Unk_8003C700* prev;
    Unk_8003C700* cur;
    if (this->unk8 == NULL) {
        return;
    }
    if (this->unk8 == l) {
        this->unk8 = l->activeNext;
        l->activeNext = NULL;
        return;
    }
    prev = this->unk8;
    cur = prev->activeNext;
    while (1) {
        if (cur == NULL) {
            break;
        }
        if (cur == l) {
            prev->activeNext = cur->activeNext;
            cur->activeNext = NULL;
            return;
        }
        prev = cur;
        cur = cur->activeNext;
    }
}

void Unk_80003BF8::vfunc11(Unk_8003C700* l) {
    Unk_8003C700* cur;
    for (cur = this->unk8; cur != NULL; cur = cur->activeNext) {
        if (cur == l) {
            return;
        }
    }
    l->activeNext = this->unk8;
    this->unk8 = l;
}

Unk_8003C700* Unk_80003BF8::func_8003C804(Unk_8003C700* l) {
    Unk_8003C700* prev;
    Unk_8003C700* cur;
    if (this->unk4 == NULL) {
        return NULL;
    }
    if (this->unk4 == l) {
        this->unk4 = l->next;
        l->next = NULL;
        return l;
    }
    prev = this->unk4;
    cur = prev->next;
    while (1) {
        if (cur == NULL) {
            break;
        }
        if (cur == l) {
            prev->next = cur->next;
            cur->next = NULL;
            return cur;
        }
        prev = cur;
        cur = cur->next;
    }
    return NULL;
}

void Unk_80003BF8::func_8003C870(Unk_8003C700* l) {
    Unk_8003C700* cur;
    for (cur = this->unk4; cur != NULL; cur = cur->next) {
        if (cur == l) {
            return;
        }
    }
    l->next = this->unk4;
    this->unk4 = l;
}

inline Unk_80003BA0::~Unk_80003BA0() {
}

inline Unk_80003BF8::Unk_80003BF8() {
    this->unk0 = 0;
    this->unk8 = NULL;
    this->unk4 = NULL;
    this->unkC = 1.0f;
    this->unk10 = 1.0f;
}

inline Unk_80003BF8::~Unk_80003BF8() {
    this->vfunc2();
}

inline void Unk_80003BF8::vfunc2() {
    this->unk0 = 0;
    this->unk8 = NULL;
    this->unkC = 1.0f;
    this->unk10 = 1.0f;
}
