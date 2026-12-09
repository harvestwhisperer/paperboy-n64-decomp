#include "common.h"
#include "types/level_db.h"

void LevelDb::clearStrings() {
    delete[] sourceFile;
    delete[] levelName;
    delete[] description;
    delete[] date;
    delete[] textureFile;
    unk0 = 0;
    sourceFile = NULL;
    levelName = NULL;
    description = NULL;
    date = NULL;
    textureFile = NULL;
    unk18 = NULL;
}

void LevelDb::func_800CAC90(const char* s) {
    unk18 = new char[strlen(s) + 1];
    strcpy(unk18, s);
}

void LevelDb::func_800CACDC(const char* s) {
    textureFile = new char[strlen(s) + 1];
    strcpy(textureFile, s);
}

void LevelDb::func_800CAD28(const char* s) {
    date = new char[strlen(s) + 1];
    strcpy(date, s);
}

void LevelDb::func_800CAD74(const char* s) {
    description = new char[strlen(s) + 1];
    strcpy(description, s);
}

void LevelDb::func_800CADC0(const char* s) {
    levelName = new char[strlen(s) + 1];
    strcpy(levelName, s);
}

void LevelDb::func_800CAE0C(const char* s) {
    sourceFile = new char[strlen(s) + 1];
    strcpy(sourceFile, s);
}

LevelDb::~LevelDb() {
}

LevelDb::LevelDb() {
    unk0 = 0;
    sourceFile = NULL;
    levelName = NULL;
    description = NULL;
    date = NULL;
    textureFile = NULL;
    unk18 = NULL;
    unk1C = 0;
    unk20 = 0;
    unk24 = 0;
    unk34 = 0;
    unk38 = 0;
    unk3C = 0;
    unk28 = 0;
    unk2C = 0;
    unk30 = 0;
}
