#ifndef PATH_H
#define PATH_H

#include "common.h"
#include "types/vector.h"

// path's path: `count` points (`points`, a byte per point in `flags`), the length of the
// segment ending at each point (`segLen`) and the length up to each point (`cumLen`), both
// rebuilt by updateLengths. `type` 1 is a polyline, 2 a cardinal spline of tension `tension`;
// a `closed` path joins its last point to the first. Moving or turning a `relative` path moves
// its points. strict_path_motion's behaviour follows one; ldb_reader builds them.
class Path {
  public:
    /* 0x00 */ s32 type;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 tension;
    /* 0x0C */ u32 count;      // scripted_object reads it as a byte (`(u8)count`: lbu 0xF)
    /* 0x10 */ s32 global;
    /* 0x14 */ s32 closed;
    /* 0x18 */ s32 relative;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ Vec3f* points;
    /* 0x24 */ f32* segLen;
    /* 0x28 */ f32* cumLen;
    /* 0x2C */ u8* flags;

    void rotateAbout(Vec3f* center, f32 angle);
    void updateLengths();
    u32 getPointAt(f32 dist, Vec3f* out, u32 hint);
    void interpolate(u32 seg, f32 t, Vec3f* out);
    void addNodes(u32 n);
    void insertNode(u32 index);
    void removeNodes(u32 index, u32 n);
    void project(u8* hint, Vec3f pos, Vec3f* dir, Vec3f* point, f32* flag);
    void getNodeDirection(u8 index, Vec3f* out);
    u8 findNearestNode(Vec3f* pos);
    u8 climbToNearestNode(u8 index, Vec3f* pos);
    void getSegmentDirection(u8 index, Vec3f* out);
    void setNodeFlag(u32 index, u8 flag);
    u8 getNodeFlag(u32 index);
    void setNode(u32 index, Vec3f* v);
    void getNode(u32 index, Vec3f* out);
    void getNodeDistance(u32 index, f32* out);
    void grow(u32 n);
    f32 getTension();
    void setTension(f32 tension);
    void setRelative(Vec3f* origin, s32 relative);
    f32 getLength();
    void getPointInSegment(u32 seg, f32 dist, Vec3f* out);
    void copy(Path* other);
    void assign(Path* other);
    void func_80113060() asm("func_80113060");
    void translate(Vec3f* offset);
    ~Path();
    Path();
    void func_80113060(Path* other) asm("func_80113060");
};
SIZE_ASSERT(Path, 0x30);

#endif
