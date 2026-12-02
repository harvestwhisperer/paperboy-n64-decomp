#ifndef GOL_FILE_PARSER_H
#define GOL_FILE_PARSER_H

#include "common.h"
#include "types/gol_stream.h"

enum ParrotToken {
    TOKEN_STRING = 0x02,
    TOKEN_FLOAT = 0x03,
    TOKEN_INT = 0x04,
    TOKEN_OPEN_BRACE = 0x05,
    TOKEN_CLOSE_BRACE = 0x06,
    TOKEN_OPEN_BRACKET = 0x07,
    TOKEN_CLOSE_BRACKET = 0x08,
    TOKEN_SBYTE = 0x0B,
    TOKEN_BYTE = 0x0C,
    TOKEN_SHORT = 0x0D,
    TOKEN_USHORT = 0x0E,
    TOKEN_FIXED_4096 = 0x0F, // s16 * (1/4096)
    TOKEN_FIXED_32 = 0x10, // s16 * (1/32)
    TOKEN_SHORT_F = 0x11, // s16 as float
    TOKEN_NORM_BYTE = 0x12, // byte * (1/127)
    TOKEN_EXT = 0x13, // 16-bit extended token follows
    TOKEN_REPEAT = 0x14,
    TOKEN_ARRAY = 0x15,
    TOKEN_STRUCT_DEF = 0x16,
    TOKEN_STRUCT_BASE = 0x17 // user struct IDs are 0x17..0x26
};

struct ParrotDriver {
    /* 0x00 */ u8 pad00[0x18];
    /* 0x18 */ u32 dataStart;
    /* 0x1C */ u32 dataEnd;
    /* 0x20 */ u8* data;
};

struct GolFileParser : public RomFile {
    /* 0x030 */ s32 pushedBack;
    /* 0x034 */ s32 currentType;
    /* 0x038 */ s32 intValue;
    /* 0x03C */ f32 unk3C;
    /* 0x040 */ f32 floatValue;
    /* 0x044 */ u8 stringValue[0x40];
    /* 0x084 */ u8 unk84[0x20];
    /* 0x0A4 */ u8 readBuf[0x100];
    /* 0x1A4 */ char* path;
    /* 0x1A8 */ char inlineBuf[0x40];
    /* 0x1E8 */ s32 cursor;
    /* 0x1EC */ char extension[5];
    /* 0x1F4 */ s32 repeatCount;
    /* 0x1F8 */ s32 repeatType;
    /* 0x1FC */ s32 inArray;
    /* 0x200 */ s32 inStruct;
    /* 0x204 */ s32 structId;
    /* 0x208 */ u32 structPos;
    /* 0x20C */ u32 structDefs[16][16];
    /* 0x60C */ u32 structLengths[0x10];
    /* 0x64C */ ParrotDriver* driver;

    GolFileParser();
    virtual ~GolFileParser();
    virtual s32 close();
    virtual void selectDriver(const char* path);
    virtual char* getExtension();
    virtual void parseError(s32 code) = 0;
    virtual s32 nextToken();
    virtual s32 vfunc21(char* name, s32 len) asm("func_800465BC");

    void init();
    void expectToken(s32 arg1);
    s32 beginArray();
    s32 nextRepeatedToken();
    void setExtension(const char* src);
    void ioError(s32 err);
    const char* errorMessage(s32 code);
    f32 readFloat();
    s32 readInt();
    u8* func_8004698C() asm("func_8004698C");
    s32 getInt() asm("func_80046994");
    f32 getFloat() asm("func_800469A0");
    f32 func_800469AC() asm("func_800469AC");
    s32 pushBack() asm("func_800469B8");
    s32 getCurrentType() asm("func_800469C4");
    char* getPath() asm("func_800469D0");
    u8* func_800469DC() asm("func_800469DC");
    u8* func_80046A14() asm("func_80046A14");
    void expectCloseBrace() asm("func_80046A4C");
    void expectOpenBrace() asm("func_80046A68");
    void expectCloseBracket() asm("func_80046A84");
    void expectOpenBracket() asm("func_80046AA0");
    void readToken(s32 arg1) asm("func_80046ABC");
};

/* A GolFileParser with concrete virtuals; only its subclasses have vtables. */
class Unk_800400C0 : public GolFileParser {
  public:
    /* 0x650 */ u8 pad650[8];

    virtual void selectDriver(const char* path);
    virtual char* getExtension();
    virtual void parseError(s32 code);
    virtual s32 nextToken();
    virtual s32 vfunc21(char* name, s32 len) asm("func_800400C8");
};

struct Unk_800052E0_Entry {
    /* 0x0 */ s32 length;
    /* 0x4 */ s32 value;
    /* 0x8 */ char* name;
};
SIZE_ASSERT(Unk_800052E0_Entry, 0xC);

/* A parser with a keyword table, indexed by first letter. */
class Unk_800052E0 : public Unk_800400C0 {
  public:
    /* 0x658 */ s32 count;
    /* 0x65C */ u32* alphaIndex;
    /* 0x660 */ Unk_800052E0_Entry* entries;
    /* 0x664 */ s32* readyFlag;
    /* 0x668 */ char* lastMatch;

    Unk_800052E0();
    virtual s32 vfunc21(char* name, s32 len) asm("func_80049F18");

    void prepare();
    char* getLastMatch();
    s32 isReady();
};

#endif
