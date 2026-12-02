#include "common.h"
#include "types/heap.h"

INCLUDE_RODATA("src/main/tu_4B7D0", D_80005410);

INCLUDE_ASM("src/main/tu_4B7D0", alloc__8HeapPoollUl);

void HeapPool::free(s32 idx) {
    this->bumpId(idx);
    if (this->used[idx] != 0) {
        u32 sz = this->heaps[idx].getSize();
        FreeRegion* r = (FreeRegion*)this->heaps[idx].getBase();
        FreeRegion* prev = NULL;
        FreeRegion* cur = this->freeList;
        while (cur != NULL && cur < r) {
            prev = cur;
            cur = cur->next;
        }
        r->size = sz;
        r->next = cur;
        r->prev = prev;
        if (prev == NULL) {
            this->freeList = r;
        } else {
            prev->next = r;
        }
        if (cur != NULL) {
            if ((u8*)r + sz == (u8*)cur) {
                r->next = cur->next;
                r->size += cur->size;
                if (cur->next != NULL) {
                    cur->next->prev = r;
                }
            } else {
                cur->prev = r;
            }
        }
        if (prev != NULL && (u8*)prev + prev->size == (u8*)r) {
            prev->next = r->next;
            prev->size += r->size;
            if (r->next != NULL) {
                r->next->prev = prev;
            }
        }
    }
    this->heaps[idx].reset();
}

u32 HeapPool::maxFreeSize() {
    FreeRegion* r = this->freeList;
    s32 maxSize = 0;
    if (r != NULL) {
        do {
            if (maxSize < r->size) {
                maxSize = r->size;
            }
            r = r->next;
        } while (r != NULL);
    }
    return maxSize & ~0x3F;
}

void HeapPool::bumpId(s32 idx) {
    this->idCounter++;
    this->ids[idx] = this->idCounter;
}

void HeapPool::mergeIds(s32 idxA, s32 idxB) {
    this->idCounter++;
    u32 newId = this->idCounter;
    u32 oldId;
    u32 j;
    oldId = this->ids[idxA];
    for (j = 0; j < 16; j++) {
        if (this->ids[j] == oldId) {
            this->ids[j] = newId;
        }
    }
    oldId = this->ids[idxB];
    for (j = 0; j < 16; j++) {
        if (this->ids[j] == oldId) {
            this->ids[j] = newId;
        }
    }
}

void HeapPool::freePtr(void* ptr) {
    for (u32 i = 0; i < 16; i++) {
        if (this->heaps[i].getSize() != 0) {
            if (ptr >= this->heaps[i].getBase() && ptr < this->heaps[i].getEnd()) {
                this->heaps[i].free(ptr);
                return;
            }
        }
    }
}

void* HeapPool::allocFrom(s32 idx, u32 size) {
    void* p = this->heaps[idx].alloc(size);
    if (p != NULL) {
        return p;
    }
    for (u32 i = 0; i < 16; i++) {
        if (i != idx) {
            if (this->heaps[i].getSize() != 0) {
                if (this->ids[i] == this->ids[idx]) {
                    p = this->heaps[i].alloc(size);
                    if (p != NULL) {
                        return p;
                    }
                }
            }
        }
    }
    return NULL;
}

void HeapPool::initHeap(s32 idx) {
    this->heaps[idx].init();
}

INCLUDE_ASM("src/main/tu_4B7D0", bind__8HeapPoolUlPUcUl);

void HeapPool::reset() {
    for (u32 i = 0; i < 16; i++) {
        if (this->heaps[i].getSize() != 0) {
            this->heaps[i].reset();
        }
    }
    this->base = NULL;
    this->usableSize = 0;
}

void HeapPool::init(u8* base, u32 size, u32 alignShift) {
    if (this->usableSize != 0) {
        this->reset();
    }
    this->base = (u8*)ALIGN_UP(base, 0x40);
    this->usableSize = size - (this->base - base);
    this->freeList = (FreeRegion*)this->base;
    this->freeList->size = size;
    this->freeList->next = NULL;
    this->freeList->prev = NULL;
    memset(&this->ids[0], 0, 0x40);
}

HeapPool::HeapPool() {
    this->base = NULL;
    this->freeList = NULL;
    this->usableSize = 0;
    this->idCounter = 0;
}
