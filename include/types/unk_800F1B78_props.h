#ifndef UNK_800F1B78_PROPS_H
#define UNK_800F1B78_PROPS_H

#include "common.h"
#include "types/vector.h"

// Slots of Unk_800F1B78_Props::names for a UI element (Unk_800B7570::links): the elements a
// menu item leads to, found by name on first use.
#define UI_LINK_NEXT 1  // the next element of the same screen
#define UI_LINK_BACK 2  // the screen the "back" action opens
#define UI_LINK_CHILD 3 // the element group shown with this one
#define UI_LINK_COUNT 11

// How a caption (type 5, Unk_800B7DD8) reads the colour bytes.
struct Unk_800B7DD8_Style {
    /* 0x0 */ u8 colour; // 7 and above: 0
    /* 0x1 */ u8 scale;  // percent; 0xFF: 1.0
};

// The properties block of an object-list record (Unk_800F1B78::props) and of the game object
// made from it (Unk_800B8BC8::props, a copy): by the record's `type` one of Props1..7
// (func_800F0EBC), all starting with this. tu_AFA30, the UI element's TU, defines its methods.
struct Unk_800F1B78_Props {
    /* 0x00 */ char names[UI_LINK_COUNT][5]; // "NULL" when unset; a UI element's links
    /* 0x37 */ char text[0x14];
    /* 0x4B */ union {
        u8 color[4];                  // RGBA, white by default
        Unk_800B7DD8_Style style;
    };
    /* 0x4F */ u8 pad4F;
    /* 0x50 */ s32 hidden;

    Unk_800F1B78_Props();
    void func_800E7990(s32 value) asm("func_800E7990"); // sets hidden
    void func_800E7998(u8* rgba) asm("func_800E7998");
};

// type 1: a model with a caption (Unk_800B7B50)
struct Unk_800F1B78_Props1 : Unk_800F1B78_Props {
};

// type 5: a caption that blinks or scrolls (Unk_800B7DD8)
struct Unk_800F1B78_Props5 : Unk_800F1B78_Props {
    /* 0x54 */ s32 blinks;
    /* 0x58 */ s32 scrolls;
    /* 0x5C */ s32 onTime;      // blinking: time shown
    /* 0x60 */ s32 offTime;     // blinking: time hidden
    /* 0x64 */ s32 duration;    // 0: forever
    /* 0x68 */ f32 scrollStep;
    /* 0x6C */ s32 direction;   // 0: up, 1: down
    /* 0x70 */ f32 top;
    /* 0x74 */ f32 bottom;
    /* 0x78 */ f32 start;
    /* 0x7C */ char caption[0x3C];
    /* 0xB8 */ f32 delay;       // before the caption shows

    Unk_800F1B78_Props5();
};

// type 3
struct Unk_800F1B78_Props3 : Unk_800F1B78_Props {
    /* 0x54 */ s32 unk54;
    /* 0x58 */ u8 unk58;

    Unk_800F1B78_Props3();
};

// type 4
struct Unk_800F1B78_Props4 : Unk_800F1B78_Props {
    /* 0x54 */ u8 pad54[0x10];
    /* 0x64 */ s32 unk64;
    /* 0x68 */ s32 unk68;
    /* 0x6C */ char unk6C[0x10];
    /* 0x7C */ Vec3f unk7C;
    /* 0x88 */ Vec3f unk88;
    /* 0x94 */ Vec3f unk94;
    /* 0xA0 */ s32 unkA0;
    /* 0xA4 */ s32 unkA4;
    /* 0xA8 */ s32 unkA8;
    /* 0xAC */ s32 unkAC;

    Unk_800F1B78_Props4();
    void func_800E7958(Vec3f* v) asm("func_800E7958");
    void func_800E7974(Vec3f* out) asm("func_800E7974");
};

// type 2: options to step through (Unk_800B78B0)
struct Unk_800F1B78_Props2 : Unk_800F1B78_Props {
    /* 0x54 */ u8 count;
    /* 0x55 */ u8 index;
    /* 0x56 */ char options[5][0x14];
    /* 0xBA */ u8 padBA[2];

    Unk_800F1B78_Props2();
    void func_800E7A18() asm("func_800E7A18"); // the next option (index wraps at count)
};

// One of type 6's 0x8C entries.
struct Unk_800F1B78_Props6_Entry {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 pad1[0x1F];
};

// type 6
struct Unk_800F1B78_Props6 : Unk_800F1B78_Props {
    /* 0x54 */ s32 unk54;
    /* 0x58 */ Unk_800F1B78_Props6_Entry entries[0x8C];

    Unk_800F1B78_Props6();
};

// type 7
struct Unk_800F1B78_Props7 : Unk_800F1B78_Props {
    /* 0x54 */ u8 color2[4];

    Unk_800F1B78_Props7();
};

#endif
