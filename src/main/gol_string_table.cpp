#include "common.h"
#include "types/gol_stream.h"
#include "types/gol_string_table.h"
#include "types/gol_string.h"
#include "src/main/gol_string_table.h"
#include "src/main/heap_pool_global.h"
#include "src/main/gol_string.h"
#include "src/main/pak_note_name.h"

s32 gGolStringTableHeapId = -1;

s32 GolStringTable::load(const char* filename) {
    u8 buf[2];
    GolFile file;
    s32 bytesRead;
    s32 offset;
    u16 dataCount;
    s32 i;
    u16 value;

    if (indices) {
        freeBuffers();
    }

    if (file.open(filename, OPEN_READ, 0)) {
        return 0;
    }
    if (file.readAt(0, buf, 2, &bytesRead) || bytesRead != 2) {
        return 0;
    }

    offset = 2;
    count = buf[0] + (buf[1] << 8);

    if (file.readAt(offset, buf, offset, &bytesRead)) {
        return 0;
    }
    if (bytesRead != offset) {
        return 0;
    }

    dataCount = buf[0] | (buf[1] << 8);

    Heap_PushId(gGolStringTableHeapId);
    indices = new u16[count];
    data = new u16[dataCount];
    Heap_PopId();

    offset = 4;

    if (indices == NULL || data == NULL) {
        __assert("", 0, 0, 0);
    }

    if (file.readAt(offset, indices, count * 2, &bytesRead)) {
        return 0;
    }

    offset += bytesRead;

    u8* ptr = (u8*)indices;
    for (i = 0; i < count; i++) {
        value = ptr[0] + (ptr[1] << 8);
        indices[i] = value;
        ptr += 2;
    }

    if (file.readAt(offset, data, dataCount * 2, &bytesRead)) {
        return 0;
    }

    file.close();

    ptr = (u8*)data;
    for (i = 0; i < dataCount;) {
        value = ptr[0] + (ptr[1] << 8);
        ptr += 2;
        data[i++] = value;
    }

    return 1;
}

u8 GolStringTable::isLoaded() {
    return loaded;
}

u16 GolStringTable::findIndirect(u16** key) {
    return find(*key);
}

u16 GolStringTable::getCount() {
    return count;
}

void GolStringTable::setHeapId(s32 value) {
    gGolStringTableHeapId = value;
}

GolStringTable::GolStringTable() {
    loaded = 0;
    indices = NULL;
    data = NULL;
    count = 0;
}

GolStringTable::~GolStringTable() {
    if (loaded) {
        cleanup();
    }
}

s32 GolStringTable::init() {
    if (loaded) {
        cleanup();
    }
    if (gGolStringTableHeapId == -1) {
        return 0;
    }
    loaded = 1;
    return 1;
}

s32 GolStringTable::cleanup() {
    if (loaded) {
        if (data) {
            delete data;
        }
        if (indices) {
            delete indices;
        }
        data = NULL;
        indices = NULL;
    }
    return 1;
}

void GolStringTable::freeBuffers() {
    if (indices) {
        delete[] indices;
    }
    if (data) {
        delete[] data;
    }
    indices = NULL;
    data = NULL;
}

s32 GolStringTable::copyTo(GolString* dst, u16 index) {
    if (data == NULL) {
        return 0;
    }
    if (count < index) {
        return 0;
    }
    return dst->attachBuffer(data + indices[index], 0);
}

u16* GolStringTable::getEntry(u16 index) {
    if (data == NULL) {
        return NULL;
    }
    if (count < index) {
        return NULL;
    }
    return data + indices[index];
}

u16 GolStringTable::find(u16* key) {
    for (s32 i = 0; i < count; i++) {
        if (WStr_Equals(key, data + indices[i])) {
            return i;
        }
    }
    return 0xFFFF;
}
