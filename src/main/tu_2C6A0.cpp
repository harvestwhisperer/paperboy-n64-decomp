#include "common.h"
#include "PR/os_cache.h"
#include "PR/os_convert.h"
#include "types/unk_8002BD80.h"
#include "src/main/tu_2C6A0.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_7FE0.h"

s32 D_80072BB0 = -1;

void Unk_8002BD80::disableClipping() {
    if (clipping == 0)
        return;
    if (count >= capacity - 2)
        return;
    gSPClearGeometryMode(&buffer[count++], G_CLIPPING);
    clipping = 0;
}

void Unk_8002BD80::enableClipping() {
    if (clipping != 0)
        return;
    if (count >= capacity - 2)
        return;
    gSPSetGeometryMode(&buffer[count++], G_CLIPPING);
    clipping = 1;
}

void Unk_8002BD80::close(s32 arg1) {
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

void Unk_8002BD80::branch(Unk_8002BD80* other) {
    if (count >= capacity - 2)
        return;
    gSPDisplayList(buffer, OS_K0_TO_PHYSICAL(other->buffer));
}

void Unk_8002BD80::func_8002BC14(s32 n) {
    active = 0;
    count += n;
}

s32 Unk_8002BD80::reserve(Gfx** out, u32 needed) {
    if (capacity - count - 2 < needed) {
        return 0;
    }
    *out = &buffer[count];
    active = 1;
    return 1;
}

void Unk_8002BD80::clear() {
    if (buffer != NULL) {
        delete[] buffer;
        buffer = NULL;
    }
    capacity = 0;
    count = 0;
}

void Unk_8002BD80::open(s32 id, u32 size) {
    capacity = size >> 3;
    count = 0;
    func_8004B3BC(D_80072BB0);
    buffer = new Gfx[capacity];
    func_8004B390();
    if (buffer == NULL) {
        __assert("", NULL, 0, NULL);
    }
    segment = id;
    active = 0;
}

void Unk_8002BD80::func_8002BD30(s32 value) {
    D_80072BB0 = value;
}

Unk_8002BD80::~Unk_8002BD80() {
    clear();
}

Unk_8002BD80::Unk_8002BD80() {
    segment = 0;
    buffer = NULL;
    active = 0;
    capacity = 0;
    count = 0;
}

// The linker filled the rest of the word after the TU's one literal with junk.
#if defined(VERSION_PAL)
RODATA_JUNK("0x0D, 0x0A, 0x64");
#else
RODATA_JUNK("0x00, 0x00, 0x00");
#endif
