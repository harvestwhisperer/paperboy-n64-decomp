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

// parseError codes: the index of their text in gParseErrorMessages.
#define PARSEERR_SYNTAX 0
#define PARSEERR_NUMERIC_TOO_LONG 1
#define PARSEERR_EXPECTED_STRING 2
#define PARSEERR_EXPECTED_FLOAT 3
#define PARSEERR_EXPECTED_INT 4
#define PARSEERR_EXPECTED_OPEN_BRACE 5
#define PARSEERR_EXPECTED_CLOSE_BRACE 6
#define PARSEERR_EXPECTED_OPEN_BRACKET 7
#define PARSEERR_EXPECTED_CLOSE_BRACKET 8
#define PARSEERR_EXPECTED_COMMA 9
#define PARSEERR_EXPECTED_SEMICOLON 10
#define PARSEERR_EXPECTED_EOF 11
#define PARSEERR_EXPECTED_STRING_OR_BRACKET 12
#define PARSEERR_INVALID_KEYWORD 13
#define PARSEERR_INVALID_STRING 14
#define PARSEERR_INVALID_VALUE 15
#define PARSEERR_DUPLICATE_NAME 16
#define PARSEERR_UNSUPPORTED 17
#define PARSEERR_UNEXPECTED_KEYWORD 18
#define PARSEERR_EXPECTED_KEYWORD 19
#define PARSEERR_COUNT 20

struct GolFileParser : public RomFile {
    /* 0x030 */ s32 pushedBack;
    /* 0x034 */ s32 currentType;
    /* 0x038 */ s32 intValue;
    /* 0x03C */ f32 unk3C;
    /* 0x040 */ f32 floatValue;
    /* 0x044 */ u8 stringValue[64];
    /* 0x084 */ u8 unk84[0x20];
    /* 0x0A4 */ u8 readBuf[256];
    /* 0x1A4 */ char* path;
    /* 0x1A8 */ char inlineBuf[64];
    /* 0x1E8 */ s32 cursor;
    /* 0x1EC */ char extension[5];
    /* 0x1F4 */ s32 repeatCount;
    /* 0x1F8 */ s32 repeatType;
    /* 0x1FC */ s32 inArray;
    /* 0x200 */ s32 inStruct;
    /* 0x204 */ s32 structId;
    /* 0x208 */ u32 structPos;
    /* 0x20C */ u32 structDefs[16][16];
    /* 0x60C */ u32 structLengths[16];
    /* 0x64C */ GolStream* stream; // the archive's stream the file is read from (selectDriver)

    GolFileParser();
    virtual ~GolFileParser();
    virtual s32 close();
    virtual void selectDriver(const char* path);
    virtual char* getExtension();
    virtual void parseError(s32 code) = 0;
    virtual s32 nextToken();
    virtual s32 lookupKeyword(char* name, s32 len);

    void init();
    void expectToken(s32 arg1);
    s32 beginArray();
    s32 nextRepeatedToken();
    void setExtension(const char* src);
    void ioError(s32 err);
    const char* errorMessage(s32 code);
    f32 readFloat();
    s32 readInt();
    u8* getString();
    s32 getInt();
    f32 getFloat();
    f32 func_800469AC() asm("func_800469AC");
    s32 pushBack();
    s32 getCurrentType();
    char* getPath();
    u8* readString();
    u8* readName();
    void expectCloseBrace();
    void expectOpenBrace();
    void expectCloseBracket();
    void expectOpenBracket();
    void readToken(s32 arg1);
};

/* A GolFileParser whose virtuals do nothing (text files, ".txt"); its vtable and implicit
 * destructor are in gol_text_parser, its subclasses' vtables are local copies. */
class GolTextParser : public GolFileParser {
  public:
    /* 0x650 */ u8 pad650[8];

    virtual void selectDriver(const char* path);
    virtual char* getExtension();
    virtual void parseError(s32 code);
    virtual s32 nextToken();
    virtual s32 lookupKeyword(char* name, s32 len);
};

struct GolKeywordParser_Entry {
    /* 0x0 */ s32 length;
    /* 0x4 */ s32 value;
    /* 0x8 */ char* name;
};
SIZE_ASSERT(GolKeywordParser_Entry, 0xC);

/* A parser with a keyword table, indexed by first letter. */
class GolKeywordParser : public GolTextParser {
  public:
    /* 0x658 */ s32 count;
    /* 0x65C */ u32* alphaIndex;
    /* 0x660 */ GolKeywordParser_Entry* entries;
    /* 0x664 */ s32* readyFlag;
    /* 0x668 */ char* lastMatch;

    GolKeywordParser();
    virtual s32 lookupKeyword(char* name, s32 len);

    void prepare();
    char* getLastMatch();
    s32 isReady();
};

#endif
