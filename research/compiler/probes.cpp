/* Compiler probes (docs/compiler.md). Self-contained C++; run with
 *   tools/compare_func.py -t <toolchain> research/compiler/probes.cpp <func[:rom name]> ...
 * Free functions keep their ROM placeholder names through extern "C"; methods are compared
 * against their placeholder with `mangled:func_<vram>`.
 * lzss, HeapPool::alloc and HeapPool::free follow paperboy-n64's matched C++; the rest were
 * written from the asm. */

#include "PR/ultratypes.h"

#define NULL 0

extern "C" void __assert(const char *msg, const char *file, s32 line, const char *prettyMsg);

/* ---- main: two float leaves (main .text) */

struct Probe800220D0 {
    u8 pad[0x34];
    f32 m[3][3];
};

extern "C" void func_800220D0(Probe800220D0 *src, f32 (*dst)[4], f32 scale) {
    dst[0][0] = src->m[0][0] * scale;
    dst[0][1] = src->m[0][1] * scale;
    dst[0][2] = src->m[0][2] * scale;
    dst[1][0] = src->m[1][0] * scale;
    dst[1][1] = src->m[1][1] * scale;
    dst[1][2] = src->m[1][2] * scale;
    dst[2][0] = src->m[2][0] * scale;
    dst[2][1] = src->m[2][1] * scale;
    dst[2][2] = src->m[2][2] * scale;
}

struct ProbeVec3 {
    f32 x, y, z;
};

struct Probe80022168 {
    ProbeVec3 center;
    f32 extent;
    f32 lo;
    f32 hi;
};

extern "C" void func_80022168(Probe80022168 *r, ProbeVec3 *v) {
    r->center = *v;
    r->lo = r->center.x - r->extent;
    r->hi = r->center.x + r->extent;
}

/* ---- main: the decompressor (paperboy-n64's lzss_decompress) */

extern "C" s32 lzss_decompress(u8 *src, u8 *dest) {
    s32 repeat;
    s32 size;
    s32 chunkBit;
    u8 chunkByte;
    int back;

    size = 1;
    *(dest++) = *(src++);
    while (1) {
        chunkByte = *(src++);

        for (chunkBit = 0; chunkBit != 8; chunkBit++) {
            if (chunkByte & 0x80) {
                repeat = *(src++);
                if (repeat == 0x00 && *(src) == 0x00) {
                    return size;
                }

                back = -(((repeat & 0xF0) << 4) + *(src++));
                repeat &= 0xF;

                if (repeat != 0) {
                    repeat = 0x12 - repeat;
                } else {
                    repeat = 0x12 + *(src++);
                }

                while (repeat != 0) {
                    *(dest) = dest[back];
                    size++;
                    repeat--;
                    dest++;
                }
            } else {
                size++;
                *(dest++) = *(src++);
            }

            chunkByte = chunkByte << 1;
        }
    }
}

/* ---- main: two C++ methods of a heap pool (paperboy-n64's HeapPool) */

struct ProbeHeap {
    u8 *base;
    u32 size;
    u32 used;
    u32 alignShift;
    u32 id;
    void *freeList;

    void bind(u8 *base, u32 size, u32 id, u32 alignShift);
    void reset();
    u32 getSize() { return size; }
    u8 *getBase() { return base; }
};

struct ProbeFreeRegion {
    s32 size;
    ProbeFreeRegion *next;
    ProbeFreeRegion *prev;
};

struct ProbeHeapPool {
    u8 *base;
    u32 usableSize;
    ProbeFreeRegion *freeList;
    ProbeHeap heaps[16];
    u32 idCounter;
    u32 ids[16];
    u32 used[16];

    s32 alloc(s32 size, u32 alignShift);
    void free(s32 idx);
    void bumpId(s32 idx);
};

s32 ProbeHeapPool::alloc(s32 size, u32 alignShift) {
    size += 0x3F;
    size &= ~0x3F;
    u32 i;
    for (i = 0; i < 16; i++) {
        if (this->heaps[i].getSize() == 0) {
            break;
        }
    }
    if (i >= 16) {
        __assert("", 0, 0, 0);
    }

    ProbeFreeRegion *r = this->freeList;
    while (r != NULL && r->size < size) {
        r = r->next;
    }
    if (r == NULL) {
        __assert("", 0, 0, 0);
    }

    if (r->size - size >= 0x41U) {
        ProbeFreeRegion *nr = (ProbeFreeRegion *)((u8 *)r + size);
        nr->size = r->size - size;
        nr->next = r->next;
        if (nr->next != NULL) {
            nr->next->prev = nr;
        }
        nr->prev = r;
        r->size = size;
        r->next = nr;
    } else {
        size = r->size;
    }

    if (this->freeList == r) {
        this->freeList = r->next;
        if (this->freeList != NULL) {
            this->freeList->prev = NULL;
        }
    } else {
        r->prev->next = r->next;
    }
    if (r->next != NULL) {
        r->next->prev = r->prev;
    }

    this->heaps[i].bind((u8 *)r, size, i, alignShift);
    this->used[i] = 1;
    this->idCounter++;
    this->ids[i] = this->idCounter;
    return i;
}

void ProbeHeapPool::free(s32 idx) {
    this->bumpId(idx);
    if (this->used[idx] != 0) {
        u32 sz = this->heaps[idx].getSize();
        ProbeFreeRegion *r = (ProbeFreeRegion *)this->heaps[idx].getBase();
        ProbeFreeRegion *prev = NULL;
        ProbeFreeRegion *cur = this->freeList;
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
            if ((u8 *)r + sz == (u8 *)cur) {
                r->next = cur->next;
                r->size += cur->size;
                if (cur->next != NULL) {
                    cur->next->prev = r;
                }
            } else {
                cur->prev = r;
            }
        }
        if (prev != NULL && (u8 *)prev + prev->size == (u8 *)r) {
            prev->next = r->next;
            prev->size += r->size;
            if (r->next != NULL) {
                r->next->prev = prev;
            }
        }
    }
    this->heaps[idx].reset();
}

/* ---- seg2: a float leaf and a non-leaf (the seg3 loader) */

struct Probe800D3138 {
    u8 pad[0x2C4];
    f32 pos;
    f32 vel;
    f32 mass;
    f32 damping;
    f32 stiffness;
};

extern "C" void func_800D3138(Probe800D3138 *s, s32 ticks) {
    f32 dt = ticks * 0.001f;

    f32 spring = -(s->pos * s->stiffness);
    f32 damper = -(s->vel * s->damping);

    s->vel += ((spring + damper) / s->mass) * dt;
    s->pos += s->vel * dt;
}

extern "C" s32 bind__8HeapPoolUlPUcUl(void *pool, u32 size, void *base, u32 alignShift);
extern "C" u8 gHeapPool[];
extern "C" u8 seg3_ROM_START[];
extern "C" u8 jam_ROM_START[];
extern "C" u8 D_80129690[];
extern "C" s32 gSeg3HeapId;
extern "C" s32 gSeg3HeapBound;

extern "C" void func_800C0444(void) {
    gSeg3HeapId = bind__8HeapPoolUlPUcUl(gHeapPool, (jam_ROM_START - seg3_ROM_START) & ~3, D_80129690, 3);
    gSeg3HeapBound = 1;
}

/* ---- seg3: a float leaf */

struct Probe80134BC0 {
    u8 pad[0x15C];
    f32 m[9];
};

extern "C" void func_80134BC0(Probe80134BC0 *src, f32 *dst) {
    dst[0] = src->m[0];
    dst[1] = src->m[1];
    dst[2] = src->m[2];
    dst[3] = src->m[3];
    dst[4] = src->m[4];
    dst[5] = src->m[5];
    dst[6] = src->m[6];
    dst[7] = src->m[7];
    dst[8] = src->m[8];
}
