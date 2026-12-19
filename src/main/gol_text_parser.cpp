#include "common.h"
#include "types/gol_file_parser.h"

/* Format of an error message (unused here; GolBinParser has its own, gBinParserErrorFormat). */
char* gTextParserErrorFormat = "file %s\non line %d\n";

void GolTextParser::selectDriver(const char*) {
}

char* GolTextParser::getExtension() {
    return ".txt";
}

s32 GolTextParser::nextToken() {
    return 1;
}

s32 GolTextParser::lookupKeyword(char*, s32) {
    return 1;
}

void GolTextParser::parseError(s32) {
}
