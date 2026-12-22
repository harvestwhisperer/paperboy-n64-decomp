#include "common.h"
#include <PR/os_libc.h>
#include "types/gol_bin_parser.h"
#include "src/main/gol_bin_parser.h"
#include "src/main/pak_note_name.h"

/* Format of parseError's message prefix. */
char* gBinParserErrorFormat = "file %s\n";

void GolBinParser::selectDriver(const char* path) {
    if (this->state & STREAM_OPEN) {
        this->close();
    }
    const char* ext;
    s32 dotIdx = -1;
    s32 pathLen = 0;
    if (*path != 0) {
        s32 dot = '.';
        do {
            if (path[pathLen] == dot) {
                dotIdx = pathLen;
            }
            pathLen++;
        } while (path[pathLen] != 0);
    }
    if (dotIdx < 0) {
        ext = this->getExtension();
        pathLen += strlen(ext);
        this->path = pathLen < 64 ? this->inlineBuf : new char[pathLen + 1];
        if (this->path == NULL) {
            __assert("", 0, 0, 0);
        }
        strcpy(this->path, path);
        strcat(this->path, ext);
    } else if (this->extension[0] != 0) {
        ext = this->getExtension();
        pathLen += strlen(ext);
        this->path = pathLen < 64 ? this->inlineBuf : new char[pathLen + 1];
        if (this->path == NULL) {
            __assert("", 0, 0, 0);
        }
        strcpy(this->path, path);
        strcpy(this->path + dotIdx, ext);
    } else {
        this->path = pathLen < 64 ? this->inlineBuf : new char[pathLen + 1];
        if (this->path == NULL) {
            __assert("", 0, 0, 0);
        }
        strcpy(this->path, path);
    }
    s32 ret = this->GolStream::open(this->path, OPEN_READ, 0x1000);
    if (ret != 0) {
        this->ioError(ret);
    }
    this->cursor = 0;
    this->unk650 = NULL;
    this->currentType = 0;
    this->pushedBack = 0;
    this->GolFileParser::selectDriver(this->path);
}

static inline char* defaultExtension() {
    return ".bin";
}

s32 GolBinParser::nextToken() {
    if (this->pushedBack != 0) {
        this->pushedBack = 0;
        return this->currentType;
    }

    s32 value;

    s32 token;
    while (1) {
        if (this->repeatCount != 0) {
            token = this->nextRepeatedToken();
        } else {
            if (this->readBytes(1) == 0) {
                return 0;
            }
            token = this->readBuf[0];
        }
        s32 repeatedType;
        u32 idx;
        switch (token) {
            case TOKEN_STRING: {
                s32 actualRead;
                s32 r = this->readAt(this->cursor, this->readBuf, 63, &actualRead);
                if (r != 0) {
                    if (r == IOERR_EOF) {
                        if (actualRead == 0) {
                            this->currentType = 0;
                            return 0;
                        }
                    } else {
                        this->ioError(r);
                    }
                }
                u32 i = 0;
                if (actualRead != 0) {
                    while (1) {
                        if (this->readBuf[i] == 0) {
                            break;
                        }
                        this->stringValue[i] = this->readBuf[i];
                        i++;
                        if (i >= actualRead) {
                            break;
                        }
                    }
                }
                this->stringValue[i] = 0;
                this->currentType = token;
                this->cursor += i + 1;
                return token;
            }
            case TOKEN_FLOAT: {
                if (this->readBytes(4) == 0) {
                    return 0;
                }
                value = this->readBuf[0] + (this->readBuf[1] << 8) + (this->readBuf[2] << 16) + (this->readBuf[3] << 24);
                this->floatValue = *(f32*)&value;
                this->currentType = token;
                return token;
            }
            case TOKEN_INT: {
                if (this->readBytes(4) == 0) {
                    return 0;
                }
                this->currentType = token;
                value = this->readBuf[0] + (this->readBuf[1] << 8) + (this->readBuf[2] << 16) + (this->readBuf[3] << 24);
                this->intValue = value;
                return token;
            }
            case TOKEN_SBYTE:
            case TOKEN_BYTE: {
                if (this->readBytes(1) == 0) {
                    return 0;
                }
                this->intValue = this->readBuf[0];
                this->currentType = TOKEN_INT;
                return TOKEN_INT;
            }
            case TOKEN_SHORT: {
                if (this->readBytes(2) == 0) {
                    return 0;
                }
                this->intValue = (s16)(this->readBuf[0] + (this->readBuf[1] << 8));
                this->currentType = TOKEN_INT;
                return TOKEN_INT;
            }
            case TOKEN_USHORT: {
                if (this->readBytes(2) == 0) {
                    return 0;
                }
                this->intValue = this->readBuf[0] | (this->readBuf[1] << 8);
                this->currentType = TOKEN_INT;
                return TOKEN_INT;
            }
            case TOKEN_FIXED_4096: {
                if (this->readBytes(2) == 0) {
                    return 0;
                }
                this->floatValue = (s16)(this->readBuf[0] + (this->readBuf[1] << 8)) * 0.000244140625f;
                this->currentType = TOKEN_FLOAT;
                return TOKEN_FLOAT;
            }
            case TOKEN_FIXED_32: {
                if (this->readBytes(2) == 0) {
                    return 0;
                }
                this->floatValue = (s16)(this->readBuf[0] + (this->readBuf[1] << 8)) * 0.03125f;
                this->currentType = TOKEN_FLOAT;
                return TOKEN_FLOAT;
            }
            case TOKEN_SHORT_F: {
                if (this->readBytes(2) == 0) {
                    return 0;
                }
                this->floatValue = (s16)(this->readBuf[0] + (this->readBuf[1] << 8));
                this->currentType = TOKEN_FLOAT;
                return TOKEN_FLOAT;
            }
            case TOKEN_NORM_BYTE: {
                if (this->readBytes(1) == 0) {
                    return 0;
                }
                this->currentType = TOKEN_FLOAT;
                value = this->readBuf[0];
                this->floatValue = value * 0.007874015719f;
                return TOKEN_FLOAT;
            }
            case TOKEN_EXT: {
                if (this->readBytes(2) == 0) {
                    return 0;
                }
                token = this->readBuf[0] + (this->readBuf[1] << 8);
                this->currentType = token;
                return token;
            }
            case TOKEN_REPEAT: {
                if (this->readBytes(2) == 0) {
                    return 0;
                }
                this->repeatCount = this->readBuf[0] + (this->readBuf[1] << 8);
                if (this->readBytes(1) == 0) {
                    return 0;
                }
                this->repeatType = this->readBuf[0];
                if (this->repeatType == TOKEN_EXT) {
                    if (this->readBytes(2) == 0) {
                        return 0;
                    }
                    this->repeatType = this->readBuf[0] + (this->readBuf[1] << 8);
                }
                repeatedType = this->repeatType;
                idx = repeatedType - TOKEN_STRUCT_BASE;
                this->inStruct = 0;
                if (idx < 16) {
                    this->structId = idx;
                    if (&this->structDefs[idx][0] == NULL) {
                        this->parseError(PARSEERR_SYNTAX);
                    }
                    this->structPos = 0;
                    this->inStruct = 1;
                } else if (repeatedType == TOKEN_ARRAY) {
                    this->inArray = 1;
                    this->structPos = 0;
                }
                break;
            }
            case TOKEN_ARRAY: {
                this->repeatCount = 1;
                this->inArray = 1;
                this->structPos = 0;
                this->inStruct = 0;
                break;
            }
            case TOKEN_STRUCT_DEF: {
                this->readStructDef();
                if (this->currentType != 0) {
                    break;
                }
                return 0;
            }
            default: {
                idx = token - TOKEN_STRUCT_BASE;
                if (idx < 16) {
                    this->structId = idx;
                    if (&this->structDefs[idx][0] == NULL) {
                        this->parseError(PARSEERR_SYNTAX);
                    }
                    this->structPos = 0;
                    this->inStruct = 1;
                    this->repeatCount = 1;
                    break;
                }
                this->currentType = token;
                return token;
            }
        }
    }
}

GolBinParser::GolBinParser() {
    this->resetStream();
}

void GolBinParser::resetStream() {
    this->cursor = 0;
    this->unk650 = NULL;
    this->init();
}

s32 GolBinParser::close() {
    s32 ret = this->GolFileParser::close();
    this->cursor = 0;
    this->unk650 = NULL;
    this->init();
    return ret;
}

char* GolBinParser::getExtension() {
    if (this->extension[0] != 0) {
        return this->extension;
    }
    return defaultExtension();
}

void GolBinParser::readStructDef() {
    if (this->readBytes(2) == 0) {
        return;
    }
    u32 idx = this->readBuf[0] - TOKEN_STRUCT_BASE;
    u32 count = this->readBuf[1];
    u32 i;
    u32 val;
    this->structLengths[idx] = count;
    for (i = 0; i < count; i++) {
        if (this->readBytes(1) == 0) {
            return;
        }
        val = this->readBuf[0];
        if (val == TOKEN_EXT) {
            if (this->readBytes(2) == 0) {
                return;
            }
            val = this->readBuf[0] + (this->readBuf[1] << 8);
        }
        this->structDefs[idx][i] = val;
    }
}

s32 GolBinParser::readBytes(s32 nbytes) {
    s32 actualRead;
    s32 ret = this->readAt(this->cursor, this->readBuf, nbytes, &actualRead);
    if (ret != 0) {
        if (ret == IOERR_EOF) {
            if (actualRead == 0) {
                this->currentType = 0;
                return 0;
            }
        } else {
            this->ioError(ret);
        }
    }
    if (actualRead != nbytes) {
        this->parseError(PARSEERR_SYNTAX);
    }
    this->cursor += nbytes;
    return 1;
}

s32 GolBinParser::lookupKeyword(char*, s32) {
    return 1;
}

void GolBinParser::parseError(s32 code) {
    if (this->path != NULL) {
        s32 total = strlen(this->path) + strlen(gBinParserErrorFormat) + strlen(this->errorMessage(code));
        this->readBuf[0] = 0;
        if (total < 255) {
            sprintf((char*)this->readBuf, gBinParserErrorFormat, this->path);
        }
        strcat((char*)this->readBuf, this->errorMessage(code));
    }
    __assert("", 0, 0, 0);
}
