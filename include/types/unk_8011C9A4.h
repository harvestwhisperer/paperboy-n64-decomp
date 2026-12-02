#ifndef UNK_8011C9A4_H
#define UNK_8011C9A4_H

#pragma interface

#include "common.h"

class Unk_800BC6D0;
struct Unk_800CAA20;

// One slot of a Unk_8011C9A4 list: a named resource handle and the effect using it.
struct Unk_8011C9A4_Entry {
    /* 0x00 */ Unk_800BC6D0* effect;
    /* 0x04 */ Unk_800CAA20* handle;
    /* 0x08 */ char name[8];
};
SIZE_ASSERT(Unk_8011C9A4_Entry, 0x10);

// tu_E47D0: a list of resource slots shared by the effects (six of them in Unk_8011CB30). The
// first `active` entries are in use, ordered by their effects' priority; func_8011C3F0 hands a
// slot to an effect (stopping the effect that held it).
class Unk_8011C9A4 {
  public:
    /* 0x00 */ s32 kind; // the list's index in Unk_8011CB30; 7 when cleared
    /* 0x04 */ Unk_8011C9A4_Entry* entries;
    /* 0x08 */ u32 count;
    /* 0x0C */ u32 capacity;
    /* 0x10 */ u32 active;

    Unk_8011C9A4() asm("func_8011C9A4");
    ~Unk_8011C9A4();

    Unk_8011C9A4_Entry* func_8011C3F0(Unk_800BC6D0* effect, u32 index) asm("func_8011C3F0");
    void func_8011C5BC(Unk_800CAA20* handle) asm("func_8011C5BC");
    Unk_800CAA20* func_8011C6CC(const char* name, Unk_800BC6D0* effect) asm("func_8011C6CC");
    Unk_800CAA20* func_8011C770(Unk_800BC6D0* effect) asm("func_8011C770");
    s32 func_8011C7A8(s8 priority) asm("func_8011C7A8");
    void func_8011C7F4(const char* name, Unk_800CAA20* handle) asm("func_8011C7F4");
    void func_8011C8D8(Unk_800CAA20* handle) asm("func_8011C8D8");
    void func_8011C930(void* arg) asm("func_8011C930");
    void func_8011C938() asm("func_8011C938");
    void func_8011C978(s32 kind) asm("func_8011C978");
};
SIZE_ASSERT(Unk_8011C9A4, 0x14);

#endif
