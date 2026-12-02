#ifndef UNK_800BFF2C_H
#define UNK_800BFF2C_H

#include "common.h"

class GameSubContext;
class Unk_800B1938;
class Unk_800B1B40;

// The 0xC-byte object func_800BFF50 creates for each game state (paperboy-n64 `SceneNode`): it
// makes the game session (Unk_800B1938) for the state, runs it, and destroys it. Its one
// instance is D_801258C0. tu_881A0.
class Unk_800BFF2C {
  public:
    /* 0x00 */ GameSubContext* sub;
    /* 0x04 */ Unk_800B1938* session;
    /* 0x08 */ Unk_800B1B40* child;  // the state object

    Unk_800BFF2C() asm("__12Unk_800BFF2C");
    ~Unk_800BFF2C();

    void func_800BFDC0() asm("func_800BFDC0");
    void func_800BFE30() asm("func_800BFE30");
    void func_800BFE5C(GameSubContext* sub) asm("func_800BFE5C");
};
SIZE_ASSERT(Unk_800BFF2C, 0xC);

#endif
