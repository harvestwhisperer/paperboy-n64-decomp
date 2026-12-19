#ifndef GROUND_TABLE_H
#define GROUND_TABLE_H

#include "common.h"

// One entry of the gGroundTable table (GroundProbe::surface, what a ground query found), read by Pgb_Read (pgb_scb_reader): two names and
// parameters the file's tags 40-47 set; materials are linked to the entry of their name
// (collision_world_object).
struct GroundType {
    /* 0x00 */ s32 id;
    /* 0x04 */ f32 speedFactor;
    /* 0x08 */ f32 turnFactor;
    /* 0x0C */ f32 speedKeep;
    /* 0x10 */ char name[8];
    /* 0x18 */ char effect[8];
    /* 0x20 */ s32 resetsPlayer;
    /* 0x24 */ f32 slideThreshold;
    /* 0x28 */ f32 slideDamping;

    GroundType();
};
SIZE_ASSERT(GroundType, 0x2C);

// A table of `count` GroundType entries, found by index or by name; one instance
// (gGroundTable).
class GroundTable {
  public:
    /* 0x00 */ u32 count;
    /* 0x04 */ GroundType* entries;

    GroundTable();
    ~GroundTable();
    GroundType* getEntry(u32 index);
    GroundType* findByName(const char* name);
    void freeEntries();
    void allocEntries(u32 count);
    void load(const char* path);
};
SIZE_ASSERT(GroundTable, 0x8);

#endif
