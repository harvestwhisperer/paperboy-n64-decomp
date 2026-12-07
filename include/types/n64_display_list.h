#ifndef N64_DISPLAY_LIST_H
#define N64_DISPLAY_LIST_H

#include "common.h"
#include <PR/mbi.h>
#include <PR/gbi.h>

struct N64DisplayList {
    /* 0x00 */ s32 segment;
    /* 0x04 */ s32 active;
    /* 0x08 */ s32 clipping;
    /* 0x0C */ u32 capacity;
    /* 0x10 */ u32 count;
    /* 0x14 */ Gfx* buffer;

    N64DisplayList();
    ~N64DisplayList();

    void disableClipping();
    void enableClipping();
    void close(s32 arg1);
    void branch(N64DisplayList* other);
    void commit(s32 n);
    s32 reserve(Gfx** out, u32 needed);
    void clear();
    void open(s32 id, u32 size);

    static void setHeapId(s32 value);
};

#endif
