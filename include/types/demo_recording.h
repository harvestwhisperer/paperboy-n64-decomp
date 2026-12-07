#ifndef DEMO_RECORDING_H
#define DEMO_RECORDING_H

// The inline members of the two element classes are emitted (global) in demo_recording only.
#pragma interface

#include "common.h"

class DemoRecording;

// demo_recording: an 8-byte element of DemoRecording's shared pool, two words (-1, 0 when built).
class DemoEvent {
  public:
    /* 0x0 */ s32 unk0;
    /* 0x4 */ s32 unk4;

    DemoEvent();
    ~DemoEvent();
};
SIZE_ASSERT(DemoEvent, 0x8);

// demo_recording: one 0x18-byte entry of DemoRecording: a run of `count` pool elements, a cursor over
// them and two floats.
class DemoFrame {
  public:
    /* 0x00 */ s32 count;
    /* 0x04 */ DemoEvent* items;
    /* 0x08 */ s32 cursor;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ f32 unk10[2];

    DemoFrame();
    ~DemoFrame();
    void func_800CB6E4() asm("func_800CB6E4");
    void release();
    void rewind();
    DemoEvent* nextEvent();
    void addEvent(s32 a, s32 b);
};
SIZE_ASSERT(DemoFrame, 0x18);

// demo_recording: an array of entries (DemoFrame) walked by a cursor, whose elements come from a
// pool of DemoEvent in the last-constructed instance (gDemoRecording).
class DemoRecording {
  public:
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 count;
    /* 0x08 */ DemoFrame* entries;
    /* 0x0C */ s32 cur;
    /* 0x10 */ s32 sub;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 done;
    /* 0x1C */ s32 poolSize;
    /* 0x20 */ DemoEvent* pool;
    /* 0x24 */ s32 poolUsed;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;

    void release();
    void addEvent(s32 a, s32 b);
    void setStick(f32* v);
    void recordFrame();
    void setHeader(s32 a, s32 b);
    DemoFrame* advance();
    DemoFrame* getFrame();
    void finish();
    s32 isFinished();
    s32 framesDiffer(s32 a, s32 b);
    void rewind();
    void freeEvents(DemoEvent* items, s32 count);
    DemoEvent* allocEvents(s32 n);
    void allocate(s32 count, s32 poolSize);
    void clearFinished();
    ~DemoRecording();
    DemoRecording();
};
SIZE_ASSERT(DemoRecording, 0x30);

#endif
