#ifndef SFX_H
#define SFX_H

#include "common.h"
#include "types/vector.h"

// The sound-effect layer over the audio driver (tu_4D370 .. tu_4E790): named sounds
// (Unk_8004DB70) in one registry (Unk_8004DDA0), banks mapping 16-bit sound ids to them
// (Unk_8004D7A0, loaded from "GAMEDATA\AUDIO\<name>.SRB" by tu_4EE50's func_8004E250) in one
// bank list (Unk_8004DB44), and per-object handles (Unk_8004D5DC) that play a bank's sounds
// through the global player D_80076D50 (tu_4D370).

class Unk_8004C74C;
class Unk_8004D7A0;
class Unk_8004DB44;
class Unk_8004DDA0;
class Unk_8004DB70;

class Unk_80004090;
class Unk_80004100;

// The game object a sound belongs to (seg2); only its flags are read here.
struct Unk_8004C158_Owner {
    /* 0x00 */ u8 pad0[0x94];
    /* 0x94 */ u32 flags; // 0x200: the sound keeps its volume
};

// One of the player's eight voices (tu_4C630, constructor func_8004C158): a positioned sound of a
// loaded bank that follows a position (or the listener), restarts when it loops and fades out
// while its owner allows it.
class Unk_8004C158 {
  public:
    /* 0x00 */ s32 active;
    /* 0x04 */ s32 loop;         // the effect's flag in its set: looping
    /* 0x08 */ u8 restartDelay;  // frames before a looping sound counts as stopped
    /* 0x0C */ s32 stopped;
    /* 0x10 */ s32 paused;
    /* 0x14 */ Vec3f* pos;
    /* 0x18 */ Unk_8004C158_Owner* owner;
    /* 0x1C */ Unk_80004090* source;
    /* 0x20 */ Unk_80004100* bank;
    /* 0x24 */ Unk_8004DB70* sound;
    /* 0x28 */ s32 effect;       // set << 16 | index
    /* 0x2C */ f32 fade;
    /* 0x30 */ u32 serial;       // start order (D_80076D30)

    void func_8004BA30() asm("func_8004BA30");
    void func_8004BBE4() asm("func_8004BBE4");
    void func_8004BCE0() asm("func_8004BCE0");
    void func_8004BD90() asm("func_8004BD90");
    s32 func_8004BDEC() asm("func_8004BDEC");
    void func_8004BDF8() asm("func_8004BDF8");
    void func_8004BE54(Unk_8004C158_Owner* owner, Vec3f* pos, s32 effect, Unk_8004DB70* sound) asm("func_8004BE54");
    void func_8004BF3C(f32 pitch) asm("func_8004BF3C");
    void func_8004BF5C(f32 volume) asm("func_8004BF5C");
    void func_8004BF88(f32 volume) asm("func_8004BF88");
    s32 func_8004C00C() asm("func_8004C00C");
    void func_8004C050() asm("func_8004C050");
    void func_8004C09C() asm("func_8004C09C");
    ~Unk_8004C158();
    Unk_8004C158() asm("func_8004C158");
};
SIZE_ASSERT(Unk_8004C158, 0x34);

// The audio driver's listener (returned by Unk_80000830::vfunc9), as the player fills it.
struct Unk_8004D350_Listener {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ u8 padC[0xC];
    /* 0x18 */ Vec3f forward;
    /* 0x24 */ Vec3f up;
    /* 0x30 */ Vec3f right;
    /* 0x3C */ u8 pad3C[0x8];
    /* 0x44 */ s32 dirty;
};

// The sound player (singleton D_80076D50): eight voices (0x34-byte objects of tu_4C630), the
// sound registry and the bank list.
class Unk_8004D350 {
  public:
    /* 0x00 */ s32 active;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ Unk_8004D350_Listener* listener;
    /* 0x0C */ Unk_8004C74C* sets;
    /* 0x10 */ Unk_8004DDA0* sounds;
    /* 0x14 */ Unk_8004DB44* banks;
    /* 0x18 */ Unk_8004C158* voices;
    /* 0x1C */ u8 volume;
    /* 0x1D */ u8 pad1D[3];

    void func_8004C770() asm("func_8004C770");
    void func_8004C8B8(Unk_8004C158_Owner* owner, Vec3f* pos, s32 effect, Unk_8004DB70* sound) asm("func_8004C8B8");
    void func_8004CAA4() asm("func_8004CAA4");
    void func_8004CC2C() asm("func_8004CC2C");
    void func_8004CC90() asm("func_8004CC90");
    void func_8004CCF4(Unk_8004C158_Owner* owner, Vec3f* pos, s32 effect, Unk_8004DB70* sound, f32 volume) asm("func_8004CCF4");
    s32 func_8004CDC0(Unk_8004C158_Owner* owner, Vec3f* pos, s32 effect, Unk_8004DB70* sound) asm("func_8004CDC0");
    void func_8004CE60() asm("func_8004CE60");
    void func_8004CED4(const char* name) asm("func_8004CED4");
    void func_8004CEF4(u8 volume) asm("func_8004CEF4");
    void func_8004CF78(s32 arg) asm("func_8004CF78");
    void func_8004CFE8() asm("func_8004CFE8");
    void func_8004D054(Vec3f* pos) asm("func_8004D054");
    void func_8004D0B8(Vec3f* pos) asm("func_8004D0B8");
    void func_8004D11C(Vec3f* pos, s32 effect) asm("func_8004D11C");
    void func_8004D1C0() asm("func_8004D1C0");
    void func_8004D22C(const char* name) asm("func_8004D22C");
    void func_8004D24C() asm("func_8004D24C");
    ~Unk_8004D350();
    Unk_8004D350() asm("func_8004D350");
};
SIZE_ASSERT(Unk_8004D350, 0x20);

// A named sound of the `.SPB` table (filled by tu_4E9C0): an effect of a sound set with its
// volume; sounds with the same name chain as variants through `variant`.
class Unk_8004DB70 {
  public:
    /* 0x00 */ Unk_8004DB70* next;      // next name in the table
    /* 0x04 */ Unk_8004DB70* variant;   // next sound with this name
    /* 0x08 */ char name[8];
    /* 0x10 */ s32 effect;              // set << 16 | effect index (func_8004C590)
    /* 0x14 */ f32 volume;
    /* 0x18 */ s32 flag;
    /* 0x1C */ s32 variantCount;

    Unk_8004DB70() asm("func_8004DB70");
};
SIZE_ASSERT(Unk_8004DB70, 0x20);

// The sound registry (singleton D_80076D80).
class Unk_8004DDA0 {
  public:
    /* 0x00 */ s32 active;
    /* 0x04 */ Unk_8004DB70* head;

    void func_8004DB90(const char* name) asm("func_8004DB90");
    Unk_8004DB70* func_8004DBAC(const char* set, const char* name) asm("func_8004DBAC");
    Unk_8004DB70* func_8004DC00(const char* name) asm("func_8004DC00");
    Unk_8004DB70* func_8004DC54(const char* name) asm("func_8004DC54");
    void func_8004DCF4() asm("func_8004DCF4");
    void func_8004DD68() asm("func_8004DD68");
    ~Unk_8004DDA0();
    Unk_8004DDA0() asm("func_8004DDA0");
};
SIZE_ASSERT(Unk_8004DDA0, 0x8);

// A sound bank: `count` sound ids and the sounds they play.
class Unk_8004D7A0 {
  public:
    /* 0x00 */ s32 loaded;
    /* 0x04 */ u16 count;
    /* 0x06 */ u16 unk6;
    /* 0x08 */ Unk_8004DB70** sounds;
    /* 0x0C */ u16* ids;
    /* 0x10 */ char name[8];

    void func_8004D5F0(s32 index, u16 id, Unk_8004DB70* sound) asm("func_8004D5F0");
    Unk_8004DB70* func_8004D614(u16 id) asm("func_8004D614");
    void func_8004D6B8(s32 count) asm("func_8004D6B8");
    void func_8004D704() asm("func_8004D704");
    void func_8004D758(const char* name) asm("func_8004D758");
    ~Unk_8004D7A0();
    Unk_8004D7A0() asm("func_8004D7A0");
};
SIZE_ASSERT(Unk_8004D7A0, 0x18);

// The loaded banks (singleton D_80076D70), grown 20 at a time.
class Unk_8004DB44 {
  public:
    /* 0x00 */ s32 active;
    /* 0x04 */ Unk_8004D7A0** banks;
    /* 0x08 */ u16 count;
    /* 0x0A */ u16 capacity;

    Unk_8004D7A0* func_8004D7C0(const char* name) asm("func_8004D7C0");
    void func_8004D908(const char* name) asm("func_8004D908");
    void func_8004D9EC() asm("func_8004D9EC");
    void func_8004DA68() asm("func_8004DA68");
    void func_8004DB0C() asm("func_8004DB0C");
    ~Unk_8004DB44();
    Unk_8004DB44() asm("func_8004DB44");
};
SIZE_ASSERT(Unk_8004DB44, 0xC);

// An object's handle on a bank: plays its sounds at the object's position `pos`.
class Unk_8004D5DC {
  public:
    /* 0x00 */ s32 active;
    /* 0x04 */ Vec3f* pos;
    /* 0x08 */ Unk_8004D7A0* bank;

    void func_8004D380(Unk_8004C158_Owner* owner, u16 id, f32 volume) asm("func_8004D380");
    s32 func_8004D3EC(Unk_8004C158_Owner* owner, u16 id) asm("func_8004D3EC");
    void func_8004D44C() asm("func_8004D44C");
    void func_8004D478() asm("func_8004D478");
    s32 func_8004D4A4(u16 id) asm("func_8004D4A4");
    void func_8004D4C8(Unk_8004C158_Owner* owner, u16 id) asm("func_8004D4C8");
    void func_8004D524() asm("func_8004D524");
    void func_8004D560(const char* bankName, Vec3f* pos) asm("func_8004D560");
    ~Unk_8004D5DC();
    Unk_8004D5DC() asm("func_8004D5DC");
};
SIZE_ASSERT(Unk_8004D5DC, 0xC);

#endif
