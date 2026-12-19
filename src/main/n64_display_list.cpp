#include "common.h"
#include "PR/os_cache.h"
#include "PR/os_convert.h"
#include "types/n64_display_list.h"
#include "src/main/n64_display_list.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

s32 gDisplayListHeapId = -1;

N64DisplayList::N64DisplayList() {
    segment = 0;
    buffer = NULL;
    active = 0;
    capacity = 0;
    count = 0;
}

N64DisplayList::~N64DisplayList() {
    clear();
}

void N64DisplayList::setHeapId(s32 value) {
    gDisplayListHeapId = value;
}

void N64DisplayList::open(s32 id, u32 size) {
    capacity = size >> 3;
    count = 0;
    Heap_PushId(gDisplayListHeapId);
    buffer = new Gfx[capacity];
    Heap_PopId();
    if (buffer == NULL) {
        __assert("", NULL, 0, NULL);
    }
    segment = id;
    active = 0;
}

void N64DisplayList::clear() {
    if (buffer != NULL) {
        delete[] buffer;
        buffer = NULL;
    }
    capacity = 0;
    count = 0;
}

s32 N64DisplayList::reserve(Gfx** out, u32 needed) {
    if (capacity - count - 2 < needed) {
        return 0;
    }
    *out = &buffer[count];
    active = 1;
    return 1;
}

void N64DisplayList::commit(s32 n) {
    active = 0;
    count += n;
}

void N64DisplayList::branch(N64DisplayList* other) {
    if (count >= capacity - 2)
        return;
    gSPDisplayList(buffer, OS_K0_TO_PHYSICAL(other->buffer));
}

void N64DisplayList::close(s32 arg1) {
    if (count >= capacity - 2) {
        count = capacity - 2;
    }
    Gfx* gfx = &buffer[count++];
    if (arg1) {
        gDPFullSync(gfx++);
        count++;
    }
    gSPEndDisplayList(gfx++);
    osWritebackDCache(buffer, count * 8);
}

void N64DisplayList::enableClipping() {
    if (clipping != 0)
        return;
    if (count >= capacity - 2)
        return;
    gSPSetGeometryMode(&buffer[count++], G_CLIPPING);
    clipping = 1;
}

void N64DisplayList::disableClipping() {
    if (clipping == 0)
        return;
    if (count >= capacity - 2)
        return;
    gSPClearGeometryMode(&buffer[count++], G_CLIPPING);
    clipping = 0;
}

// The linker filled the rest of the word after the TU's one literal with junk.
#if defined(VERSION_PAL)
RODATA_JUNK("0x0D, 0x0A, 0x64");
#else
RODATA_JUNK("0x00, 0x00, 0x00");
#endif
