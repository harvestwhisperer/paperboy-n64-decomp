#ifndef UNK_80142D84_H
#define UNK_80142D84_H

// The vtable stays asm (D_8012CB00) while the destructor keeps its placeholder.
#pragma interface

#include "common.h"
#include "types/gol_name_table.h"
#include "types/gol_camera_base.h"
#include "types/unk_8012C960.h"

class GolFileParser;
class GolRenderDevice;
class Unk_80003278;
struct Unk_80003AD8;
struct Unk_800031C0;
class Unk_8012D0D0;
class Unk_80148174;
class Unk_801215CC;
class Unk_801476D4;
class Unk_8012C898;
class Unk_8012C830;
class Unk_8012CB30;
class Unk_8012C9A8;
class Unk_8012C920;
class Unk_80142D84;

// A movie of a `.cdb` movie set (tu_108B60): its events by kind, all of them sorted by start and
// by end time, the running ones, and what they set up for drawing: a stack of cameras, the
// ambient colour and up to three lights. `time` counts `rate` units per millisecond
// (`.cdb` default 30, a frame rate), `length` is in the same units.
class Unk_80142D84_Movie {
  public:
    /* 0x00 */ Unk_80142D84* set;
    /* 0x04 */ u32 cameraCount;
    /* 0x08 */ Unk_8012C898* cameras;
    /* 0x0C */ u32 modelCount;
    /* 0x10 */ Unk_8012C830* models;
    /* 0x14 */ u32 unk14;               // Unk_8012CB30 events
    /* 0x18 */ Unk_8012CB30* unk18;
    /* 0x1C */ u32 ambientCount;
    /* 0x20 */ Unk_8012C9A8* ambients;
    /* 0x24 */ u32 lightCount;
    /* 0x28 */ Unk_8012C920* lights;
    /* 0x2C */ u32 eventCount;
    /* 0x30 */ Unk_8012C960** byStart;
    /* 0x34 */ u32 nextStart;
    /* 0x38 */ Unk_8012C960** byEnd;
    /* 0x3C */ u32 nextEnd;
    /* 0x40 */ Unk_8012C960* running;
    /* 0x44 */ s32 flags;               // 1 playing, 2 looping, 4 ended, 8 wrapped, 0x10 viewport set
    /* 0x48 */ u32 time;
    /* 0x4C */ u32 length;
    /* 0x50 */ s32 ticks;               // time in rate units per second
    /* 0x54 */ s32 baseRate;
    /* 0x58 */ s32 rate;
    /* 0x5C */ u32 cameraDepth;
    /* 0x60 */ GolCameraBase* cameraStack[8];
    /* 0x80 */ Unk_801215CC* ambient;
    /* 0x84 */ u32 activeLightCount;
    /* 0x88 */ Unk_801476D4* activeLights[3];
    /* 0x94 */ f32 frames;              // fraction of a frame not yet given to the events
    /* 0x98 */ Viewport viewport;

    void func_80140BE0(Unk_80142D84* set, GolFileParser* p) asm("func_80140BE0");
    void func_80140FF4() asm("func_80140FF4");
    void func_801412B8(s32 dt) asm("func_801412B8");
    void func_80141484(GolRenderDevice* dev, u32 camera) asm("func_80141484");
    void func_80141634(u32 from, u32 to) asm("func_80141634");
    GolCameraBase* func_801417D8() asm("func_801417D8");
    void func_80141800() asm("func_80141800");
    void func_80141860(Unk_801476D4* light) asm("func_80141860");
    void func_801418EC(Unk_801476D4* light) asm("func_801418EC");
    void func_80141970(Unk_801215CC* color) asm("func_80141970");
    void func_80141984(Unk_801215CC* color) asm("func_80141984");
    void func_8014198C(GolCameraBase* camera) asm("func_8014198C");
    u32 func_80141A18(GolCameraBase* camera) asm("func_80141A18");
    void func_80141A6C(Unk_8012C960* e) asm("func_80141A6C");
    void func_80141A90(Unk_8012C960* e) asm("func_80141A90");
    void func_80141AB4(s32 frames) asm("func_80141AB4");
    void func_80141B08(Viewport* vp) asm("func_80141B08");
    void func_80141B38() asm("func_80141B38");
    void func_80141B4C() asm("func_80141B4C");
    void func_80141BCC() asm("func_80141BCC");
    void func_80141C18(GolFileParser* p) asm("func_80141C18");
    void func_80141D5C(GolFileParser* p) asm("func_80141D5C");
    void func_80141EA0(GolFileParser* p) asm("func_80141EA0");
    void func_80141FB4(GolFileParser* p) asm("func_80141FB4");
    void func_801420D4(GolFileParser* p) asm("func_801420D4");
    void func_801421F4() asm("func_801421F4");
    ~Unk_80142D84_Movie();
    Unk_80142D84_Movie() asm("func_801422F8");
};
SIZE_ASSERT(Unk_80142D84_Movie, 0xA8);

// A `.cdb` movie set (tu_10A650; vtable D_8012CB00): the worlds its movies play in (`.wdb`
// worlds made by the platform) and the movies, by name. The listener hears of every event
// starting and stopping (the cinema's player, tu_F5C80).
class Unk_80142D84 : public GolNameTable {
  public:
    /* 0x0C */ Unk_8013F998* listener;
    /* 0x10 */ Unk_80003278* platform;
    /* 0x14 */ GolRenderDevice* device;
    /* 0x18 */ u32 worldCount;
    /* 0x1C */ Unk_80003AD8** worlds;
    /* 0x20 */ char (*worldNames)[9];
    /* 0x24 */ u32 movieCount;
    /* 0x28 */ Unk_80142D84_Movie* movies;

    Unk_80142D84() asm("func_80142D84");
    virtual ~Unk_80142D84();
    virtual void vfunc3() asm("func_80142510");  // frees everything

    void func_80142320(Unk_80003278* platform, GolRenderDevice* device, const char* path, s32 binary) asm("func_80142320");
    void func_8014266C(GolFileParser* p) asm("func_8014266C");
    void func_801427E8(f32 x) asm("func_801427E8");
    Unk_80148174* func_80142854(u32 world, u32 maf, u32 track) asm("func_80142854");
    Unk_8012D0D0* func_801428B0(u32 world, u32 maf) asm("func_801428B0");
    Unk_800031C0* func_801428EC(u32 world, u32 billboard) asm("func_801428EC");
    void* func_80142928(const char* name) asm("func_80142928");
    void* func_801429AC(const char* name) asm("func_801429AC");
    void* func_80142A30(const char* name) asm("func_80142A30");
    GolCameraBase* func_80142AB4(const char* name) asm("func_80142AB4");
    void func_80142B38(s32 binary) asm("func_80142B38");
    void func_80142C0C(GolFileParser* p) asm("func_80142C0C");
    void func_80142D18() asm("func_80142D18");
    Unk_80003AD8* func_80142DDC(u32 i) asm("func_80142DDC");
    u32 func_80142DF4() asm("func_80142DF4");
    void func_80142E00(Unk_8013F998* l) asm("func_80142E00");
    Unk_8013F998* func_80142E08() asm("func_80142E08");
    Unk_80142D84_Movie* func_80142E14(const char* name) asm("func_80142E14");
    Unk_80142D84_Movie* func_80142E3C(u32 i) asm("func_80142E3C");
    u32 func_80142E5C() asm("func_80142E5C");
    s32 func_80142E68() asm("func_80142E68");
};
SIZE_ASSERT(Unk_80142D84, 0x2C);

#endif
