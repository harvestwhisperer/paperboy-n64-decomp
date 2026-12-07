#ifndef UNK_800B8BC8_H
#define UNK_800B8BC8_H

// tu_BFF50 emits the vtable and the inline members (#pragma implementation); other TUs inline
// the accessors and call the rest.
#pragma interface

#include "common.h"
#include "types/unk_800B4700.h"
#include "types/unk_801113AC.h"
#include "types/sfx.h"
#include "types/surface/color.h"

class Unk_800BC580;
class Unk_800BC6D0;
class Unk_80113180;
class Unk_80113994;
class Unk_800F097C;
class Unk_800F1B78;
struct Unk_800C79C0;
struct Unk_800F1B78_Props;

// Unk_800B8BC8::flags
#define GAMEOBJ_ACTIVE 0x1         // updated and drawn
#define GAMEOBJ_REMOVED 0x2        // taken out of the world (func_800FA504)
#define GAMEOBJ_SOUND_4 0x4        // with 0x8: sounds play while unk_D0 is clear
#define GAMEOBJ_SOUND_8 0x8
#define GAMEOBJ_10 0x10
#define GAMEOBJ_INSTANCED 0x20     // made from a record (Unk_800F1B78) of the object list
#define GAMEOBJ_NO_Z 0x40          // collides without the depth test (func_800F7DC0)
#define GAMEOBJ_LISTED 0x80        // in the moving-object list (D_80129040)
#define GAMEOBJ_100 0x100
#define GAMEOBJ_200 0x200          // its sounds keep their volume (tu_4C630)
#define GAMEOBJ_400 0x400
#define GAMEOBJ_COIN 0x800         // drops a coin ("GIcoin") once (func_800F839C)
#define GAMEOBJ_COIN_DROPPED 0x1000
#define GAMEOBJ_2000 0x2000
#define GAMEOBJ_HIDDEN 0x8000      // func_800FA484
#define GAMEOBJ_10000 0x10000
#define GAMEOBJ_20000 0x20000

// tu_BFF50: the game object nearly all of seg2 works with (paperboy-n64's game objects): a
// world entity that shows a world object (`obj`, Unk_800BC580) made from an object
// description (`desc`), with effects (`effects`), collision spheres, named data blocks and a
// sound handle (`sounds`). The object list (tu_B8300) builds them from its records; children
// (`children`) follow their parent's position and orientation. Every kind of game object
// (tu_C2F00, tu_CA860, the tu_CFE20.. effect objects, seg3's) derives from it.
class Unk_800B8BC8 : public Unk_800B4700 {
  public:
    /* 0x38 */ Unk_801113AC link;
    /* 0x5C */ Unk_800BC580* obj;        // the world object it shows
    /* 0x60 */ Unk_800BC6D0* effects;    // its effects, a list through Unk_800BC6D0::next
    /* 0x64 */ u8 unk64;                 // the record's unk9
    /* 0x65 */ u8 unk65;                 // the record's properties type
    /* 0x66 */ u8 numItems;
    /* 0x67 */ u8 numSpheres;
    /* 0x68 */ u8 numBlobs;
    /* 0x69 */ u8 numValues;
    /* 0x6C */ Unk_800F1B78_Props* props; // a copy of the record's properties block
    /* 0x70 */ Unk_800C79C0* desc;       // the object description it was made from
    /* 0x74 */ Unk_80113180* items;
    /* 0x78 */ Unk_80113994* spheres;    // collision spheres
    /* 0x7C */ Unk_800F097C* blobs;      // named data blocks
    /* 0x80 */ s32* values;
    /* 0x84 */ Unk_800B8BC8** children;  // follow this object (func_800F7F70)
    /* 0x88 */ Unk_800B8BC8* next;   // the next instance of its description (tu_B8300)
    /* 0x8C */ Unk_800B8BC8* parent;
    /* 0x90 */ u32 numChildren;
    /* 0x94 */ u32 flags;                // GAMEOBJ_*
    /* 0x98 */ Unk_8004D5DC sounds;      // the sound bank of its description
    /* 0xA4 */ Vec3f offset;             // its place in the parent's frame
    /* 0xB0 */ Vec3f dir;                // its orientation in the parent's frame
    /* 0xBC */ Vec3f up;
    /* 0xC8 */ s32 unkC8;
    /* 0xCC */ u16 unkCC;                // the record's unk48
    /* 0xCE */ u8 unkCE;                 // the record's unk4A
    /* 0xD0 */ s32 unkD0;                // set by vfunc40; mutes the sounds of GAMEOBJ_SOUND_*

    Unk_800B8BC8() asm("__12Unk_800B8BC8");

    // Slots 22-56, after Unk_800B4A50's vfunc20 and destructor; the inline ones are in-class,
    // the others are defined in tu_BFF50.
    virtual void vfunc22() asm("func_800F9BF8");                     // opens the sound bank
    virtual void vfunc23(Unk_800BC580* obj) asm("func_800FA644");    // sets the world object
    virtual void vfunc24() asm("func_800F7B70");                     // releases everything
    virtual void vfunc25() {
    }
    Unk_800B8BC8* func_800FAA54() {
        return parent;
    }
    void func_800FAA4C(Unk_800B8BC8* p) {
        parent = p;
    }
    void func_800FAA44(Unk_800B8BC8* obj) {
        next = obj;
    }
    Unk_800B8BC8* func_800FAA38() {
        return next;
    }
    Unk_800BC580* func_800FAA2C() {
        return obj;
    }
    u32 func_800FAA1C() {
        return (flags >> 5) & 1;
    }
    u32 func_800FAA0C() {
        return (flags >> 9) & 1;
    }
    u32 func_800FA9FC() {
        return (flags >> 8) & 1;
    }
    u32 func_800FA9EC() {
        return (flags >> 10) & 1;
    }
    u32 func_800FA9E0() {
        return (flags >> 16) & 1;
    }
    void func_800FA9CC() {
        flags |= GAMEOBJ_10000;
    }
    u32 func_800FA9BC() {
        return (flags >> 17) & 1;
    }
    void func_800FA9A8() {
        flags |= GAMEOBJ_20000;
    }
    void func_800FA980(s32 on) {
        if (on) {
            flags |= GAMEOBJ_COIN;
        } else {
            flags &= ~GAMEOBJ_COIN;
        }
    }
    u32 func_800FA970() {
        return (flags >> 11) & 1;
    }
    void func_800FA948(s32 on) {
        if (on) {
            flags |= GAMEOBJ_COIN_DROPPED;
        } else {
            flags &= ~GAMEOBJ_COIN_DROPPED;
        }
    }
    u32 func_800FA938() {
        return (flags >> 12) & 1;
    }
    void func_800FA910(s32 on) {
        if (on) {
            flags |= GAMEOBJ_2000;
        } else {
            flags &= ~GAMEOBJ_2000;
        }
    }
    u32 func_800FA900() {
        return (flags >> 13) & 1;
    }
    Unk_80113180* func_800FA8F4() {
        return items;
    }
    Unk_80113994* func_800FA8E8() {
        return spheres;
    }
    Unk_800F097C* func_800FA8DC() {
        return blobs;
    }
    s32* func_800FA8D0() {
        return values;
    }
    Unk_800F1B78_Props* func_800FA8C4() {
        return props;
    }
    s32 func_800FA8B8() {
        return props != NULL;
    }
    Unk_800C79C0* func_800FA8AC() {
        return desc;
    }
    Unk_801113AC* func_800FA8A4() {
        return &link;
    }
    void func_800FA888(Vec3f* out) {
        *out = pos;
    }
    virtual void vfunc26(s32 steps) asm("func_800FA5C0");            // advances the effects
    virtual s32 vfunc27() asm("func_800FA554");                      // draws
    virtual void vfunc28() asm("func_800F9F94");                     // starts: coin check, sounds
    virtual s32 vfunc29() asm("func_800FA014");                      // the description's unk70
    virtual void vfunc30(Vec3f* dir, Vec3f* up) asm("func_800FA188"); // orientation
    virtual void vfunc31(Vec3f* dir, Vec3f* up) asm("func_800FA104"); // sets the orientation
    virtual void vfunc32(Vec3f* pos, s32 arg) asm("func_800FA040");  // sets the position
    virtual void vfunc33(Vec3f* v, f32* f) asm("func_800FA02C");
    virtual void vfunc34(Vec3f* v, f32 f) asm("func_800FA024");
    virtual void vfunc35(Vec3f* axes, Vec3f* local, const char* name) asm("func_800F8064"); // attaches a new object
    virtual void vfunc36() {
    }
    virtual void vfunc37() {
    }
    u32 func_800FA86C() {
        return (flags >> 7) & 1;
    }
    u32 func_800FA860() {
        return flags & GAMEOBJ_ACTIVE;
    }
    u32 func_800FA850() {
        return (flags >> 1) & 1;
    }
    u32 func_800FA840() {
        return (flags >> 15) & 1;
    }
    s32 func_800FA834() {
        return unkD0;
    }
    s32 func_800FA810() {
        s32 on;

        if (flags & (GAMEOBJ_SOUND_4 | GAMEOBJ_SOUND_8)) {
            on = unkD0 == 0;
        } else {
            on = 0;
        }
        return on;
    }
    u32 func_800FA800() {
        return (flags >> 3) & 1;
    }
    void func_800FA7F0() {
        flags |= GAMEOBJ_SOUND_8;
    }
    void func_800FA7DC() {
        flags &= ~GAMEOBJ_SOUND_8;
    }
    u32 func_800FA7CC() {
        return (flags >> 4) & 1;
    }
    virtual void vfunc38() asm("func_800FA504");                     // removes it from the world
    virtual void vfunc39() asm("func_800FA484");                     // hides it
    virtual void vfunc40() asm("func_800F9580");
    virtual void vfunc41(s32 arg, f32 value) {
        flags |= GAMEOBJ_10;
    }
    virtual void vfunc42() {
        flags &= ~GAMEOBJ_10;
    }
    u32 func_800FA798() {
        return (flags >> 6) & 1;
    }
    void func_800FA788() {
        flags |= GAMEOBJ_NO_Z;
    }
    void func_800FA774() {
        flags &= ~GAMEOBJ_NO_Z;
    }
    u8 func_800FA768() {
        return unk64;
    }
    virtual void vfunc43(s32 id) asm("func_800F9B7C");               // plays a sound of the bank
    virtual void vfunc44(s32 id) asm("func_800F9B50");               // the same, by game sound id
    virtual void vfunc45() asm("func_800F9A10");
    virtual void vfunc46() asm("func_800F99E4");
    virtual s32 vfunc47(s32 id) asm("func_800F9AF0");
    virtual s32 vfunc48(s32 id) asm("func_800F9AC4");
    virtual s32 vfunc49(s32 id) asm("func_800F94E0");                // whether the sound plays
    virtual s32 vfunc50(s32 id) asm("func_800F94B4");
    virtual void vfunc51(s32 id, f32 volume) asm("func_800F9A68");
    virtual void vfunc52(s32 id, f32 volume) asm("func_800F9A3C");
    virtual void vfunc53(Unk_800B8BC8* other) asm("func_800F9860");  // hit sounds
    virtual void vfunc54(Unk_800B8BC8* other) asm("func_800F88F8");
    virtual void vfunc55(s32 kind) asm("func_800F9594");             // adds its score
    virtual void vfunc56(f32 speed) asm("func_800F958C");
    virtual ~Unk_800B8BC8();

    s32 func_800F7DC0(Unk_800B8BC8* other, f32* depth, Vec3f* normal, Vec3f* point) asm("func_800F7DC0");
    void func_800F7F70(Unk_800B8BC8* parent) asm("func_800F7F70");
    void func_800F839C() asm("func_800F839C");
    void func_800F8484(Unk_800F1B78* rec) asm("func_800F8484");
    void func_800F879C(u8 count) asm("func_800F879C");
    void func_800F89F8(Vec3f extent, Vec3f offset, Vec3f dir, Vec3f up) asm("func_800F89F8");
    void func_800F8CD4() asm("func_800F8CD4");
    void func_800F91A0() asm("func_800F91A0");
    void func_800F92BC(s32 brightness) asm("func_800F92BC");
    s32 func_800F9458() asm("func_800F9458");
    void func_800F950C(s32 i, s32 v) asm("func_800F950C");
    s32 func_800F9520(s32 i) asm("func_800F9520");
    Unk_800F097C* func_800F9538(s32 i) asm("func_800F9538");
    Unk_80113994* func_800F9550(s32 i) asm("func_800F9550");
    Unk_80113180* func_800F9568(s32 i) asm("func_800F9568");
    void func_800F95D4(ColorRGBA* colors, u32 count) asm("func_800F95D4");
    void func_800F96A4(Vec3f* pos, f32 radius) asm("func_800F96A4");
    s32 func_800F97B0() asm("func_800F97B0");
    Unk_800BC6D0* func_800F97B8(const char* name) asm("func_800F97B8");
    void func_800F9810(Unk_800BC6D0* effect) asm("func_800F9810");
    u32 func_800F9820() asm("func_800F9820");
    u32 func_800F9838() asm("func_800F9838");
    u32 func_800F9850() asm("func_800F9850");
    void func_800F9934(Unk_800B8BC8* other) asm("func_800F9934");
    void func_800F9BDC() asm("func_800F9BDC");
    void func_800F9C88(u8 count) asm("func_800F9C88");
    void func_800F9CE4(u8 count) asm("func_800F9CE4");
    void func_800F9DCC(u8 count) asm("func_800F9DCC");
    u8 func_800F9EB4() asm("func_800F9EB4");
    u8 func_800F9EC0() asm("func_800F9EC0");
    u8 func_800F9ECC() asm("func_800F9ECC");
    u8 func_800F9ED8() asm("func_800F9ED8");
    void func_800F9EE4() asm("func_800F9EE4");
    void func_800F9EEC() asm("func_800F9EEC");
    void func_800F9FCC(f32 scale) asm("func_800F9FCC");
    f32 func_800F9FEC() asm("func_800F9FEC");
    f32 func_800FA1C8() asm("func_800FA1C8");
    f32 func_800FA210() asm("func_800FA210");
    f32 func_800FA258() asm("func_800FA258");
    f32 func_800FA2A0() asm("func_800FA2A0");
    f32 func_800FA2E8() asm("func_800FA2E8");
    void func_800FA30C(Vec3f* out) asm("func_800FA30C");
    s32 func_800FA330(Unk_800B8BC8* other, f32* depth, Vec3f* normal, Vec3f* point) asm("func_800FA330");
    void func_800FA37C() asm("func_800FA37C");
    void func_800FA3DC() asm("func_800FA3DC");
    void func_800FA41C() asm("func_800FA41C");
    void func_800FA4B8() asm("func_800FA4B8");
    void func_800FA530() asm("func_800FA530");
    void func_800FA544() asm("func_800FA544");
    void func_800FA5F4(s32 i, Unk_800B8BC8* child) asm("func_800FA5F4");
    void func_800FA608(u32 count) asm("func_800FA608");
};
SIZE_ASSERT(Unk_800B8BC8, 0xD4);

#endif
