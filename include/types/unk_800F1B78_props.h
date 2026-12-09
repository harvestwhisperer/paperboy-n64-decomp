#ifndef UNK_800F1B78_PROPS_H
#define UNK_800F1B78_PROPS_H

#include "common.h"
#include "types/vector.h"

// Slots of ObjectRecord_Props::names for a UI element (UiElement::links): the elements a
// menu item leads to, found by name on first use.
#define UI_LINK_NEXT 1  // the next element of the same screen
#define UI_LINK_BACK 2  // the screen the "back" action opens
#define UI_LINK_CHILD 3 // the element group shown with this one
#define UI_LINK_COUNT 11

// How a caption (type 5, UiCaption) reads the colour bytes.
struct UiCaption_Style {
    /* 0x0 */ u8 colour; // 7 and above: 0
    /* 0x1 */ u8 scale;  // percent; 0xFF: 1.0
};

// The properties block of an object-list record (ObjectRecord::props) and of the game object
// made from it (GameObject::props, a copy): by the record's `type` one of Props1..7
// (makeProps), all starting with this. ui_element, the UI element's TU, defines its methods.
struct ObjectRecord_Props {
    /* 0x00 */ char names[UI_LINK_COUNT][5]; // "NULL" when unset; a UI element's links
    /* 0x37 */ char text[0x14];
    /* 0x4B */ union {
        u8 color[4];                  // RGBA, white by default
        UiCaption_Style style;
    };
    /* 0x4F */ u8 pad4F;
    /* 0x50 */ s32 hidden;

    ObjectRecord_Props();
    void setHidden(s32 value); // sets hidden
    void setColor(u8* rgba);
};

// type 1: a model with a caption (UiModelItem)
struct ObjectRecord_Props1 : ObjectRecord_Props {
};

// type 5: a caption that blinks or scrolls (UiCaption)
struct ObjectRecord_Props5 : ObjectRecord_Props {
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

    ObjectRecord_Props5();
};

// type 3
struct ObjectRecord_Props3 : ObjectRecord_Props {
    /* 0x54 */ s32 rowSpacing;
    /* 0x58 */ u8 rowsShown;

    ObjectRecord_Props3();
};

// type 4
struct ObjectRecord_Props4 : ObjectRecord_Props {
    /* 0x54 */ u8 pad54[0x10];
    /* 0x64 */ s32 unk64;
    /* 0x68 */ s32 unk68;
    /* 0x6C */ char level[0x10];
    /* 0x7C */ Vec3f mapEye;
    /* 0x88 */ Vec3f unk88;
    /* 0x94 */ Vec3f unk94;
    /* 0xA0 */ s32 unkA0;
    /* 0xA4 */ s32 unkA4;
    /* 0xA8 */ s32 unkA8;
    /* 0xAC */ s32 unkAC;

    ObjectRecord_Props4();
    void setStartPos(Vec3f* v);
    void getStartPos(Vec3f* out);
};

// type 2: options to step through (UiOptionItem)
struct ObjectRecord_Props2 : ObjectRecord_Props {
    /* 0x54 */ u8 count;
    /* 0x55 */ u8 index;
    /* 0x56 */ char options[5][0x14];
    /* 0xBA */ u8 padBA[2];

    ObjectRecord_Props2();
    void nextOption(); // the next option (index wraps at count)
};

// One of type 6's 0x8C entries.
struct ObjectRecord_Props6_Entry {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 pad1[0x1F];
};

// type 6
struct ObjectRecord_Props6 : ObjectRecord_Props {
    /* 0x54 */ s32 lineCount;
    /* 0x58 */ ObjectRecord_Props6_Entry entries[0x8C];

    ObjectRecord_Props6();
};

// type 7
struct ObjectRecord_Props7 : ObjectRecord_Props {
    /* 0x54 */ u8 color2[4];

    ObjectRecord_Props7();
};

#endif
