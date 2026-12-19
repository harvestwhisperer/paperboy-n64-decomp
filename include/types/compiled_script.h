#ifndef COMPILED_SCRIPT_H
#define COMPILED_SCRIPT_H

#include "common.h"

// compiled_script: one compiled script of an `.OBB` file (obb_loader's compiler fills it): a token
// (0x27: none), two bytes and a byte-code buffer of `size` bytes. Element of the script arrays
// of ScriptCache's nodes.
struct CompiledScript {
    /* 0x0 */ s32 event;
    /* 0x4 */ u8 group;
    /* 0x5 */ u8 region;
    /* 0x8 */ u8* code;
    /* 0xC */ u32 size;

    CompiledScript();
    ~CompiledScript();

    u8* findEntry(s32 index, s32* out);
    u8* getCode(s32* out);
    void freeCode();
    void allocCode(u32 size);
};
SIZE_ASSERT(CompiledScript, 0x10);

#endif
