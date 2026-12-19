#ifndef ODB_FILE_H
#define ODB_FILE_H

#include "common.h"
#include "types/vector.h"

// token_list: a small byte array (OdbFile::animStates); up to three bytes live in the object
// itself, more are allocated. The `.ODB` reader sizes and fills it.
struct TokenList {
    /* 0x0 */ u8 count;
    /* 0x1 */ u8 inl[3];
    /* 0x4 */ u8* data;

    TokenList();
    ~TokenList();

    s32 getAt(s32 i);
    void clear();
    u8 indexOf(s32 value);
    void setAt(s32 token, s8 index);
    void resize(u8 count);
};
SIZE_ASSERT(TokenList, 0x8);

// One 0x30-byte record of an `.ODB` file: a name, a word and three vectors.
struct OdbRecord {
    /* 0x00 */ char name[8];
    /* 0x08 */ s32 value;
    /* 0x0C */ Vec3f pos;
    /* 0x18 */ Vec3f forward;
    /* 0x24 */ Vec3f up;
};
SIZE_ASSERT(OdbRecord, 0x30);

// What Odb_Read (odb_reader) reads an `.ODB` file into (game_object_manager's class, which sizes the
// record array through allocRecords).
struct OdbFile {
    /* 0x00 */ char name[8]; // also the file name
    /* 0x08 */ TokenList* animStates;
    /* 0x0C */ OdbRecord* records;
    /* 0x10 */ u32 count;

    void allocTable();
    void allocRecords(u32 count);
    OdbFile();
    void setName(const char* name);
    void release();
};
SIZE_ASSERT(OdbFile, 0x14);

#endif
