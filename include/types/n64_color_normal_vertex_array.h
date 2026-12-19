#ifndef N64_COLOR_NORMAL_VERTEX_ARRAY_H
#define N64_COLOR_NORMAL_VERTEX_ARRAY_H

#include "types/n64_color_vertex_array.h"

class GolFileParser;

struct N64ColorNormalVertexArray : N64ColorVertexArray {
    /* 0x18 */ Vec3f* normals;

    N64ColorNormalVertexArray();

    void read(GolFileParser* parser);
    void allocate(s32 newCount);
    void free(void);
    void freeNormals(void);
    void getNormal(s32 index, Vec3f* out);
    void setNormal(s32 index, Vec3f* src);
};

#endif
