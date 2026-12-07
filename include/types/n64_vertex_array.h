#ifndef N64_VERTEX_ARRAY_H
#define N64_VERTEX_ARRAY_H

#include "common.h"
#include "types/gdb_vertex_array.h"

struct N64VertexArray_Vertex {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 unkE;
    /* 0x0F */ u8 unkF;
};

struct N64VertexArray : public GdbVertexArray {
    /* 0x0C */ N64VertexArray_Vertex* unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ u8* unk14;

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
