#ifndef GDB_MODEL_INDEX_ARRAY_BASE_H
#define GDB_MODEL_INDEX_ARRAY_BASE_H

#include "common.h"

class GolFileParser;

class GdbModelIndexArrayBase {
  public:
    /* 0x00 */ u32 count;
    /* 0x04 */ // vtable

    GdbModelIndexArrayBase();
    virtual ~GdbModelIndexArrayBase();
    virtual void read(GolFileParser* parser) = 0;
    virtual void free();

    u32 getCount();
    s32 isLoaded();
};

#endif
