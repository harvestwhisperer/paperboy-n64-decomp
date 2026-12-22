#include "common.h"
#include <PR/os_libc.h>
#include "types/gol_file_parser.h"
#include "types/gol_file_source.h"
#include "src/main/gol_file_parser.h"
#include "src/main/gol_stream.h"
#include "src/main/pak_note_name.h"

char* gIoErrorFormat = "I/O error occurred\nfile %s\n";

// The text of each parseError code.
const char* gParseErrorMessages[] = {
    "Syntax error",
    "Numeric too long",
    "Expected string",
    "Expected float",
    "Expected int",
    "Expected left curly",
    "Expected right curly",
    "Expected left bracket",
    "Expected right bracket",
    "Expected comma",
    "Expected semicolon",
    "Expected EOF",
    "Expected string or bracket",
    "Invalid keyword",
    "Invalid string",
    "Invalid value",
    "Duplicate name",
    "Unsupported",
    "Unexpected keyword",
    "Expected keyword",
};

const u32 sArrayTokenSequence[] = { TOKEN_OPEN_BRACKET, TOKEN_INT, TOKEN_CLOSE_BRACKET, TOKEN_CLOSE_BRACKET };

void GolFileParser::readToken(s32 arg1) {
    this->expectToken(arg1);
}

void GolFileParser::expectOpenBracket() {
    this->expectToken(TOKEN_OPEN_BRACKET);
}

void GolFileParser::expectCloseBracket() {
    this->expectToken(TOKEN_CLOSE_BRACKET);
}

void GolFileParser::expectOpenBrace() {
    this->expectToken(TOKEN_OPEN_BRACE);
}

void GolFileParser::expectCloseBrace() {
    this->expectToken(TOKEN_CLOSE_BRACE);
}

u8* GolFileParser::readName() {
    this->nextToken();
    return this->stringValue;
}

u8* GolFileParser::readString() {
    this->nextToken();
    return this->stringValue;
}

char* GolFileParser::getPath() {
    return this->path;
}

s32 GolFileParser::getCurrentType() {
    return this->currentType;
}

s32 GolFileParser::pushBack() {
    this->pushedBack = 1;
    return 1;
}

f32 GolFileParser::func_800469AC() {
    return this->unk3C;
}

f32 GolFileParser::getFloat() {
    return this->floatValue;
}

s32 GolFileParser::getInt() {
    return this->intValue;
}

u8* GolFileParser::getString() {
    return this->stringValue;
}

GolFileParser::GolFileParser() {
    this->init();
}

GolFileParser::~GolFileParser() {
    if (this->path != NULL && this->path != this->inlineBuf) {
        delete[] this->path;
    }
}

void GolFileParser::init() {
    this->pushedBack = 0;
    this->currentType = 0;
    this->stringValue[0] = 0;
    this->unk84[0] = 0;
    this->path = NULL;
    memset(this->extension, 0, sizeof(this->extension));
    this->repeatCount = 0;
    this->repeatType = 0;
    this->inArray = 0;
    this->inStruct = 0;
    this->structId = 0;
    this->structPos = 0;
    memset(this->structDefs, 0, sizeof(this->structDefs));
    memset(this->structLengths, 0, sizeof(this->structLengths));
    this->stream = NULL;
}

s32 GolFileParser::close() {
    s32 ret = this->GolStream::close();
    if (this->path != NULL && this->path != this->inlineBuf) {
        delete[] this->path;
        this->path = NULL;
    }
    return ret;
}

const char* GolFileParser::errorMessage(s32 code) {
    if (code >= PARSEERR_COUNT) {
        __assert("", 0, 0, 0);
    }
    return gParseErrorMessages[code];
}

void GolFileParser::ioError(s32 err) {
    if (this->path != NULL) {
        s32 total = strlen(this->path) + strlen(gIoErrorFormat) + strlen(GolStream::errorMessage(err));
        this->readBuf[0] = 0;
        if (total < 255) {
            sprintf((char*)this->readBuf, gIoErrorFormat, this->path);
        }
        strcat((char*)this->readBuf, GolStream::errorMessage(err));
    }
    __assert("", 0, 0, 0);
}

void GolFileParser::selectDriver(const char*) {
    u32 offset = this->archiveIndex * sizeof(GolFileSource);
    this->stream = ((GolFileSource*)(offset + (u32)gGolStreamArchives))->io;
}

char* GolFileParser::getExtension() {
    if (this->extension[0]) {
        return this->extension;
    }
    return (char*)".txt";
}

void GolFileParser::setExtension(const char* src) {
    strncpy(this->extension, src, 5);
    this->extension[4] = 0;
}

s32 GolFileParser::nextToken() {
    return 0;
}

s32 GolFileParser::nextRepeatedToken() {
    s32 ret;
    if (this->inStruct) {
        u32 idx = this->structPos;
        ret = this->structDefs[this->structId][idx];
        idx++;
        this->structPos = idx;
        if (idx < this->structLengths[this->structId]) {
            return ret;
        }
        this->structPos = 0;
    } else if (this->inArray) {
        u32 idx = this->structPos;
        ret = sArrayTokenSequence[idx];
        idx++;
        this->structPos = idx;
        if (idx < 4u) {
            return ret;
        }
        this->structPos = 0;
    } else {
        ret = this->repeatType;
    }
    this->repeatCount--;
    if (this->repeatCount == 0) {
        this->inStruct = 0;
        this->inArray = 0;
    }
    return ret;
}

s32 GolFileParser::lookupKeyword(char*, s32) {
    return 0;
}

s32 GolFileParser::beginArray() {
    this->expectToken(TOKEN_OPEN_BRACKET);
    this->readInt();
    this->expectToken(TOKEN_CLOSE_BRACKET);
    this->expectToken(TOKEN_OPEN_BRACE);
    return this->intValue;
}

f32 GolFileParser::readFloat() {
    if (this->pushedBack != 0) {
        this->pushedBack = 0;
        return this->floatValue;
    }
    s32 cur1E8 = this->cursor;
    GolStream* stream = this->stream;
    u32 total = cur1E8 + this->fileOffset;
    u32 base = stream->bufferStart;
    s32 raw;
    if (total >= base && stream->bufferEnd >= total + 5) {
        s32 pos = total - base;
        s32 op;
        if (this->repeatCount != 0) {
            op = this->nextRepeatedToken();
        } else {
            op = this->stream->buffer[pos];
            pos++;
            this->cursor = cur1E8 + 1;
        }
        this->currentType = TOKEN_FLOAT;
        switch (op) {
            case TOKEN_FLOAT: {
                raw = this->stream->buffer[pos] + (this->stream->buffer[pos + 1] << 8) + (this->stream->buffer[pos + 2] << 16) + (this->stream->buffer[pos + 3] << 24);
                f32 fval = *(f32*)&raw;
                this->cursor += 4;
                this->floatValue = fval;
                return fval;
            }
            case TOKEN_FIXED_4096: {
                f32 fval = (f32)(s16)(this->stream->buffer[pos] + (this->stream->buffer[pos + 1] << 8)) * 0.000244140625f;
                this->cursor += 2;
                this->floatValue = fval;
                return fval;
            }
            case TOKEN_FIXED_32: {
                f32 fval = (f32)(s16)(this->stream->buffer[pos] + (this->stream->buffer[pos + 1] << 8)) * 0.03125f;
                this->cursor += 2;
                this->floatValue = fval;
                return fval;
            }
            case TOKEN_SHORT_F: {
                f32 fval = (f32)(s16)(this->stream->buffer[pos] + (this->stream->buffer[pos + 1] << 8));
                this->cursor += 2;
                this->floatValue = fval;
                return fval;
            }
            case TOKEN_NORM_BYTE: {
                raw = this->stream->buffer[pos];
                f32 fval = (f32)raw * 0.007874015719f;
                this->cursor += 1;
                this->floatValue = fval;
                return fval;
            }
        }
        this->cursor = cur1E8;
    }
    this->nextToken();
    return this->floatValue;
}

s32 GolFileParser::readInt() {
    if (this->pushedBack != 0) {
        this->pushedBack = 0;
        return this->intValue;
    }
    s32 value;
    s32 cur1E8 = this->cursor;
    GolStream* stream = this->stream;
    u32 total = cur1E8 + this->fileOffset;
    u32 base = stream->bufferStart;
    if (total >= base && stream->bufferEnd >= total + 5) {
        s32 pos = total - base;
        s32 op;
        if (this->repeatCount != 0) {
            op = this->nextRepeatedToken();
        } else {
            op = this->stream->buffer[pos];
            pos++;
            this->cursor = cur1E8 + 1;
        }
        this->currentType = TOKEN_INT;
        switch (op) {
            case TOKEN_INT: {
                s32 raw = this->stream->buffer[pos] + (this->stream->buffer[pos + 1] << 8) + (this->stream->buffer[pos + 2] << 16) + (this->stream->buffer[pos + 3] << 24);
                this->cursor += 4;
                do { this->intValue = raw; } while (0);
                value = raw;
                goto done;
            }
            case TOKEN_SBYTE:
            case TOKEN_BYTE: {
                this->cursor++;
                return this->intValue = this->stream->buffer[pos];
            }
            case TOKEN_SHORT: {
                u8* p = this->stream->buffer + pos;
                u32 b0 = p[0];
                u32 b1 = p[1];
                this->cursor += 2;
                return this->intValue = (s16)(b0 + (b1 << 8));
            }
            case TOKEN_USHORT: {
                u8* p = this->stream->buffer + pos;
                u32 b0 = p[0];
                u32 b1 = p[1];
                this->cursor += 2;
                return this->intValue = b0 | (b1 << 8);
            }
        }
        this->cursor = cur1E8;
    }
    this->nextToken();
    return this->intValue;
done:
    return value;
}

void GolFileParser::expectToken(s32 arg1) {
    if (this->pushedBack != 0) {
        this->pushedBack = 0;
        return;
    }
    u32 base = this->cursor;
    GolStream* stream = this->stream;
    u32 total = base + this->fileOffset;
    if (total < stream->bufferStart || stream->bufferEnd < total + 1) {
        this->nextToken();
        return;
    }
    this->currentType = arg1;
    if (this->repeatCount != 0) {
        if (this->inStruct) {
            if (++this->structPos < this->structLengths[this->structId])
                return;
            this->structPos = 0;
        } else if (this->inArray) {
            if (++this->structPos < 4)
                return;
            this->structPos = 0;
        }
        if (--this->repeatCount == 0) {
            this->inStruct = 0;
            this->inArray = 0;
        }
        return;
    }
    GolStream* d2 = this->stream;
    if (d2->buffer[total - d2->bufferStart] == arg1) {
        this->cursor++;
        return;
    }
    this->nextToken();
}
