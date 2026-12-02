#ifndef UNK_800B4A50_H
#define UNK_800B4A50_H

#include "common.h"
#include "types/gol_world_entity.h"

// A GolWorldEntity with one more (empty) virtual and a virtual destructor (tu_98440); the base
// of Unk_800B4700 (tu_92F70) and, through it, of the player's world entity (tu_BFF50).
class Unk_800B4A50 : public GolWorldEntity {
  public:
    Unk_800B4A50() asm("func_800D0090");
    // Takes a 12-byte struct by value (it stores $a1-$a3 to their home slots).
    virtual void vfunc20(Vec3f v) asm("func_800D00C4");
    virtual ~Unk_800B4A50();
};

#endif
