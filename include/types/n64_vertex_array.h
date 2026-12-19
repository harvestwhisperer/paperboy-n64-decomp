#ifndef N64_VERTEX_ARRAY_H
#define N64_VERTEX_ARRAY_H

#include "common.h"
#include "types/gdb_vertex_array.h"

struct N64VertexArray_Vertex {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
    /* 0x06 */ s16 flag;
    /* 0x08 */ s16 s;
    /* 0x0A */ s16 t;
    /* 0x0C */ u8 r;
    /* 0x0D */ u8 g;
    /* 0x0E */ u8 b;
    /* 0x0F */ u8 a;
};

struct N64VertexArray : public GdbVertexArray {
    /* 0x0C */ N64VertexArray_Vertex* vertices;
    /* 0x10 */ s32 colorsAdjusted;
    /* 0x14 */ u8* savedColors;

    N64VertexArray();
    ~N64VertexArray();

    void free(void);
    void adjustColors(VertexColorAdjust* adj);
    void restoreColors(void);

    N64VertexArray_Vertex* getVertex(s32 index);
    u16 getNumVertices();
    s32 isAllocated();

    static void setVertexHeapId(s32 arg0);
};

#endif // N64_VERTEX_ARRAY_H
