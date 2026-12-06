#ifndef UNK_800F1B78_PROPS_H
#define UNK_800F1B78_PROPS_H

#include "common.h"

// The properties blocks of an object-list record (Unk_800F1B78::props, by `type`, made by
// func_800F0EBC). All start with eleven 5-byte names ("NULL" when unset), a flag byte, a colour
// (white) and a word.
struct Unk_800F1B78_Props {
    /* 0x00 */ char names[11][5];
    /* 0x37 */ u8 unk37;
    /* 0x38 */ u8 pad38[0x13];
    /* 0x4B */ u8 color[4];
    /* 0x4F */ u8 pad4F;
    /* 0x50 */ s32 unk50;

    Unk_800F1B78_Props() {
        for (s32 i = 0; i < 11; i++) {
            strcpy(names[i], "NULL");
        }
        unk37 = 0;
        color[0] = 0xFF;
        color[1] = 0xFF;
        color[2] = 0xFF;
        color[3] = 0xFF;
        unk50 = 0;
    }
};

// type 1
struct Unk_800F1B78_Props1 : Unk_800F1B78_Props {
};

// type 5
struct Unk_800F1B78_Props5 : Unk_800F1B78_Props {
    /* 0x54 */ s32 unk54[10];
    /* 0x7C */ u8 unk7C;
    /* 0x7D */ u8 pad7D[0x3B];
    /* 0xB8 */ s32 unkB8;

    Unk_800F1B78_Props5() {
        for (s32 i = 0; i < 10; i++) {
            unk54[i] = 0;
        }
        unk7C = 0;
        unkB8 = 0;
    }
};

// type 3
struct Unk_800F1B78_Props3 : Unk_800F1B78_Props {
    /* 0x54 */ s32 unk54;
    /* 0x58 */ u8 unk58;

    Unk_800F1B78_Props3() {
        unk54 = 0;
        unk58 = 0;
    }
};

// type 4
struct Unk_800F1B78_Props4 : Unk_800F1B78_Props {
    /* 0x54 */ u8 pad54[0x10];
    /* 0x64 */ s32 unk64;
    /* 0x68 */ s32 unk68;
    /* 0x6C */ u8 pad6C[0x10];
    /* 0x7C */ s32 unk7C[9];
    /* 0xA0 */ s32 unkA0;
    /* 0xA4 */ s32 unkA4;
    /* 0xA8 */ s32 unkA8;
    /* 0xAC */ s32 unkAC;

    Unk_800F1B78_Props4() {
        unkA0 = -1;
        unk64 = 0;
        unk68 = 0;
        unkA4 = 0;
        unkA8 = 0;
        unkAC = 0;
        for (s32 i = 0; i < 9; i++) {
            unk7C[i] = 0;
        }
    }
};

// One of type 2's five named entries.
struct Unk_800F1B78_Props2_Entry {
    /* 0x00 */ char name[5];
    /* 0x05 */ u8 pad5[0xF];
};

// type 2
struct Unk_800F1B78_Props2 : Unk_800F1B78_Props {
    /* 0x54 */ u8 unk54;
    /* 0x55 */ u8 unk55;
    /* 0x56 */ Unk_800F1B78_Props2_Entry entries[5];
    /* 0xBA */ u8 padBA[2];

    Unk_800F1B78_Props2() {
        unk54 = 0;
        unk55 = 0;
        for (s32 i = 0; i < 5; i++) {
            strcpy(entries[i].name, "NULL");
        }
    }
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

    Unk_800F1B78_Props6() {
        unk54 = 0;
        for (u32 i = 0; i < 0x8C; i++) {
            entries[i].unk0 = 0;
        }
    }
};

// type 7
struct Unk_800F1B78_Props7 : Unk_800F1B78_Props {
    /* 0x54 */ u8 color2[4];

    Unk_800F1B78_Props7() {
        color2[0] = 0xFF;
        color2[1] = 0xFF;
        color2[2] = 0xFF;
        color2[3] = 0xFF;
    }
};

#endif
