#include "common.h"
#include "types/compiled_script.h"
#include "ids/tokens/obb.h"

void CompiledScript::allocCode(u32 size) {
    if (code != NULL) {
        delete[] code;
        code = NULL;
    }
    event = OBB_EV_None;
    this->size = size;
    if (size != 0) {
        code = new u8[size];
    }
}

void CompiledScript::freeCode() {
    event = 0;
    if (size != 0) {
        if (code != NULL) {
            delete[] code;
        }
        code = NULL;
        size = 0;
    }
}

CompiledScript::CompiledScript() {
    event = 0;
    group = 0xFF;
    region = 0xFF;
    code = NULL;
    size = 0;
}

CompiledScript::~CompiledScript() {
}

u8* CompiledScript::getCode(s32* out) {
    *out = code[1];
    return code;
}

// Walks the byte code's entries ([?][count][?][size][size bytes]) until `index` falls inside
// one; returns the entry's third byte and its size in `out`.
u8* CompiledScript::findEntry(s32 index, s32* out) {
    u8* p = code;
    u8 n = p[1];
    u8 len;
    while (index >= n) {
        p += 3;
        len = *p;
        p++;
        p += len;
        n += p[1];
    }
    p += 2;
    *out = p[1];
    return p;
}
