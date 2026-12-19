#ifndef GDB_MODEL_INDEX_ARRAY_H
#define GDB_MODEL_INDEX_ARRAY_H

#include "common.h"
#include "types/gdb_model_index_array_base.h"

class GdbModelIndexArray : public GdbModelIndexArrayBase {
  public:
    struct Indices {
        /* 0x0 */ u8 opcode; // the RSP command byte (0 in the data; N64Model ORs G_TRI2 in)
        /* 0x1 */ u8 a;
        /* 0x2 */ u8 b;
        /* 0x3 */ u8 c;
    };

    /* 0x08 */ GdbModelIndexArray::Indices* triangles;

    GdbModelIndexArray();
    virtual ~GdbModelIndexArray();
    virtual void read(GolFileParser* parser);
    virtual void free();
    virtual void allocate(s32 count);

    GdbModelIndexArray::Indices* getTriangles();
    void setTriangle(s32 idx, const GdbModelIndexArray::Indices* src);
    GdbModelIndexArray::Indices* getTriangle(s32 idx);
};

#endif
