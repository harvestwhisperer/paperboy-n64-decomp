#ifndef UNK_8011C070_H
#define UNK_8011C070_H

#pragma interface

#include "common.h"
#include "types/unk_8011AFC4.h"

struct Unk_8011B00C;
struct Unk_8011C0CC;
struct Unk_8011C13C;
struct Unk_8011C19C;
struct Unk_8011C26C;
struct Unk_8011C2DC;
struct Unk_8011C34C;

// tu_E3450: the Master.EDB record database, the one instance D_80129580 (itself a record).
// The EDB reader (tu_8AF90) adds one record per entry by type (func_8011B8D8..func_8011BDB8);
// func_8011B21C loads what each record needs (resources into the lists of D_80129590),
// func_8011B070 releases it and deletes the records.
struct Unk_8011C070 : Unk_8011AFC4 {
    /* 0x20 */ Unk_8011AFC4** records;
    /* 0x24 */ u32 count;
    /* 0x28 */ u32 capacity;

    Unk_8011C070() asm("func_8011C070");
    ~Unk_8011C070();

    void func_8011B070() asm("func_8011B070");
    void func_8011B21C() asm("func_8011B21C");
    void func_8011B3E8(Unk_8011C19C* rec) asm("func_8011B3E8");
    void func_8011B4B8(Unk_8011C34C* rec) asm("func_8011B4B8");
    void func_8011B5C4(Unk_8011C0CC* rec) asm("func_8011B5C4");
    void func_8011B618(Unk_8011C0CC* rec) asm("func_8011B618");
    void func_8011B6A4(Unk_8011B00C* rec) asm("func_8011B6A4");
    void func_8011B6AC(Unk_8011B00C* rec) asm("func_8011B6AC");
    void func_8011B6B4(Unk_8011C34C* rec) asm("func_8011B6B4");
    void func_8011B780(Unk_8011C19C* rec) asm("func_8011B780");
    void func_8011B804(Unk_8011C13C* rec) asm("func_8011B804");
    void func_8011B80C(Unk_8011C13C* rec) asm("func_8011B80C");
    void func_8011B814(Unk_8011C26C* rec) asm("func_8011B814");
    void func_8011B81C(Unk_8011C26C* rec) asm("func_8011B81C");
    void func_8011B824(Unk_8011C2DC* rec) asm("func_8011B824");
    void func_8011B82C(Unk_8011C2DC* rec) asm("func_8011B82C");
    void func_8011B834() asm("func_8011B834");
    Unk_8011C2DC* func_8011B8D8(const char* name) asm("func_8011B8D8");
    Unk_8011C26C* func_8011B9A8(const char* name) asm("func_8011B9A8");
    Unk_8011C13C* func_8011BA78(const char* name) asm("func_8011BA78");
    Unk_8011C34C* func_8011BB48(const char* name) asm("func_8011BB48");
    Unk_8011C19C* func_8011BC18(const char* name) asm("func_8011BC18");
    Unk_8011C0CC* func_8011BCE8(const char* name) asm("func_8011BCE8");
    Unk_8011B00C* func_8011BDB8(const char* name) asm("func_8011BDB8");
    void func_8011BE88(Unk_8011AFC4* rec, const char* name) asm("func_8011BE88");
    Unk_8011AFC4* func_8011BF40(const char* name) asm("func_8011BF40");
    void func_8011BFD4() asm("func_8011BFD4");
    void func_8011C048() asm("func_8011C048");
};
SIZE_ASSERT(Unk_8011C070, 0x2C);

#endif
