#ifndef UNK_800F7678_H
#define UNK_800F7678_H

#include "common.h"
#include "types/vector.h"

class Unk_800B8BC8;
class Unk_800B9300;
class Unk_8004A6AC;

// A key of a house (0xC bytes): the name of an object description and the unk64 of the object
// of it that belongs to the house.
struct Unk_800F79A8_Key {
    /* 0x0 */ char name[8];
    /* 0x8 */ s32 value;
};
SIZE_ASSERT(Unk_800F79A8_Key, 0xC);

// A 0x54-byte slot of tu_BE2F0's owner (D_80128720): a house of the route. Its round objects
// point at it (Unk_800B9300::slot) and up to two more register in `objs`.
struct Unk_800F79A8_Entry {
    /* 0x00 */ s32 subscriber;
    /* 0x04 */ s32 delivered;
    /* 0x08 */ s32 bonus;        // the paper went in (tu_BD9A0's func_800F59C4)
    /* 0x0C */ s32 damaged;
    /* 0x10 */ s32 inUse;
    /* 0x14 */ Vec3f unk14;
    /* 0x20 */ u32 objCountA;
    /* 0x24 */ u32 objCapA;      // grows by 20
    /* 0x28 */ Unk_800B9300** objsA;
    /* 0x2C */ u32 objCountB;
    /* 0x30 */ u32 objCapB;
    /* 0x34 */ Unk_800B9300** objsB;
    /* 0x38 */ u32 keyCount;
    /* 0x3C */ u32 keyCap;
    /* 0x40 */ Unk_800F79A8_Key* keys;
    /* 0x44 */ char* name;
    /* 0x48 */ Unk_800B8BC8* objs[2];
    /* 0x50 */ u32 objCount;

    Unk_800F79A8_Entry() asm("func_800F69CC");
    ~Unk_800F79A8_Entry();
    void func_800F55C0(Unk_800B9300* obj) asm("func_800F55C0");
    void func_800F5708(Unk_800B9300* obj) asm("func_800F5708");
    void func_800F5858() asm("func_800F5858");
    void func_800F59C4(f32 dist) asm("func_800F59C4");
    void func_800F5CF8() asm("func_800F5CF8");
    void func_800F5E20(s32 id) asm("func_800F5E20");
    void func_800F5E98(s32 id) asm("func_800F5E98");
    s32 func_800F5F3C(const char* name, s32 value) asm("func_800F5F3C");
    s32 func_800F5FD0(s32 f) asm("func_800F5FD0");
    s32 func_800F6040(s32 f) asm("func_800F6040");
    s32 func_800F60BC(Unk_800B9300* obj) asm("func_800F60BC");
    void func_800F60D0(const char* name) asm("func_800F60D0");
    Unk_800B9300* func_800F6144(s32 i) asm("func_800F6144");
    void func_800F615C(u32 sub) asm("func_800F615C");
    void func_800F6200() asm("func_800F6200");
    void func_800F625C() asm("func_800F625C");
    void func_800F62B8() asm("func_800F62B8");
    void func_800F6368() asm("func_800F6368");
    s32 func_800F639C(s32 pct) asm("func_800F639C");
    void func_800F63E8(s32 key, s8 value) asm("func_800F63E8");
    void func_800F6480(s32 key) asm("func_800F6480");
    void func_800F64E8() asm("func_800F64E8");
    void func_800F6540() asm("func_800F6540");
    void func_800F65F8(Unk_800B9300* obj) asm("func_800F65F8");
    void func_800F6698(const char* name, s32 value) asm("func_800F6698");
    void func_800F677C(Unk_800B9300* obj) asm("func_800F677C");
    void func_800F680C() asm("func_800F680C");
    void func_800F6898() asm("func_800F6898");
    void func_800F6974() asm("func_800F6974");
};
SIZE_ASSERT(Unk_800F79A8_Entry, 0x54);

// The route (tu_BE2F0; its one instance is D_80128720): 32 houses, `count` of them on the
// route in `order`, and the counts and delivery percentages made from them.
struct Unk_800F79A8 {
    /* 0x000 */ u8 count;
    /* 0x004 */ Unk_800F79A8_Entry houses[32];
    /* 0xA84 */ Unk_800F79A8_Entry* order[32];
    /* 0xB04 */ u8 total;
    /* 0xB05 */ u8 subscribers;
    /* 0xB06 */ u8 delivered;
    /* 0xB07 */ u8 deliveredSubs;
    /* 0xB08 */ s8 thresholds[5]; // [0..3]: subscribers gained at the end for these percentages; [4] defaults to 1
    /* 0xB10 */ s32 mode;
    /* 0xB14 */ s32 subPct;       // delivered subscribers, percent
    /* 0xB18 */ s32 pct;          // subscribers, percent of the houses
    /* 0xB1C */ s32 damagedCount;
    /* 0xB20 */ s32 dirty;
    /* 0xB24 */ s32 finished;

    Unk_800F79A8() asm("__12Unk_800F79A8");
    ~Unk_800F79A8();
    void func_800F6A30() asm("func_800F6A30");
    void func_800F6BA0(u8 n, Unk_8004A6AC* save) asm("func_800F6BA0");
    void func_800F6D74() asm("func_800F6D74");
    void func_800F6EC4(s32 i, s8 value) asm("func_800F6EC4");
    s8 func_800F6ED0(s32 i) asm("func_800F6ED0");
    u32 func_800F6EE0(Unk_800F79A8_Entry* house) asm("func_800F6EE0");
    Unk_800F79A8_Entry* func_800F6F38(const char* name, s32 value) asm("func_800F6F38");
    void func_800F6FD8() asm("func_800F6FD8");
    s32 func_800F7054() asm("func_800F7054");
    void func_800F70A8() asm("func_800F70A8");
    void func_800F7114(u8 n) asm("func_800F7114");
    void func_800F71BC(Unk_8004A6AC* save) asm("func_800F71BC");
    void func_800F727C(Unk_8004A6AC* save) asm("func_800F727C");
    void func_800F7344(s32 unused, Unk_8004A6AC* save) asm("func_800F7344");
    void func_800F74A4(Unk_8004A6AC* save, s32 level) asm("func_800F74A4");
    void func_800F7508(Unk_800B9300* obj) asm("func_800F7508");
    void func_800F75D8(Unk_800F79A8_Entry* house, Unk_800B8BC8* obj) asm("func_800F75D8");
    void func_800F7628(Unk_800F79A8_Entry* house, Unk_800B9300* obj) asm("func_800F7628");
    Unk_800F79A8_Entry* func_800F7678() asm("func_800F7678");
    Unk_800F79A8_Entry* func_800F76DC(u8 i) asm("func_800F76DC");
    void func_800F7708(Unk_800F79A8_Entry* house) asm("func_800F7708");
    u8 func_800F77A0() asm("func_800F77A0");
    void func_800F77AC() asm("func_800F77AC");
    void func_800F7800() asm("func_800F7800");
    void func_800F785C(const char* name) asm("func_800F785C");
};
SIZE_ASSERT(Unk_800F79A8, 0xB28);

// A set of bytes (tu_BE2F0; the `.OBB` holders' unk18, tu_B38C0).
struct Unk_800F7A64 {
    /* 0x0 */ u8 count;
    /* 0x4 */ s8* items;

    Unk_800F7A64() asm("func_800F7A64");
    ~Unk_800F7A64();
    void func_800F7A74() asm("func_800F7A74");
    s32 func_800F7AAC(s32 v) asm("func_800F7AAC"); // tu_B38C0 passes its s32 on unchanged
    s32 func_800F7AE8(s32 v) asm("func_800F7AE8");
    void func_800F7B20(s8 v, s8 i) asm("func_800F7B20");
    void func_800F7B38(s32 n) asm("func_800F7B38");
};
SIZE_ASSERT(Unk_800F7A64, 0x8);

#endif
