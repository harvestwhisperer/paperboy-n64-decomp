#ifndef GDB_VERTEX_ARRAY_H
#define GDB_VERTEX_ARRAY_H

#include "common.h"
#include "types/vector.h"

class GolFileParser;

struct VertexColorAdjust {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
};

class GdbVertexArray {
  public:
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ Vec3f* unk4;
    /* 0x08 */ // vtable

    GdbVertexArray();
    virtual ~GdbVertexArray();
    virtual void read(GolFileParser* parser);
    virtual void allocate(s32 newCount);
    virtual void free(void);
    virtual void freeNormals(void);
    virtual void getPosition(s32 index, Vec3f* out);
    virtual void getTexCoord(s32 index, Vec3f* out);
    virtual void getNormal(s32 index, Vec3f* out);
    virtual void getColor(s32 index, u8* out);
    virtual void setPosition(s32 index, Vec3f* src);
    virtual void setTexCoord(s32 index, Vec3f* src);
    virtual void setNormal(s32 index, Vec3f* src);
    virtual void setColor(s32 index, u8* src);
    virtual void adjustColors(VertexColorAdjust* op);
    virtual void restoreColors(void);

    u16 getType();
    u16 getCount();
    s32 hasVertices();
    Vec3f* getPositions();

    static void setHeapId(s32 arg0);
};

#endif // GDB_VERTEX_ARRAY_H
