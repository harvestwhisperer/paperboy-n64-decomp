#include "common.h"
#include "types/level_db.h"

void LevelDb::clearStrings() {
    delete[] unk4;
    delete[] unk8;
    delete[] unkC;
    delete[] unk10;
    delete[] unk14;
    unk0 = 0;
    unk4 = NULL;
    unk8 = NULL;
    unkC = NULL;
    unk10 = NULL;
    unk14 = NULL;
    unk18 = NULL;
}

void LevelDb::func_800CAC90(const char* s) {
    unk18 = new char[strlen(s) + 1];
    strcpy(unk18, s);
}

void LevelDb::func_800CACDC(const char* s) {
    unk14 = new char[strlen(s) + 1];
    strcpy(unk14, s);
}

void LevelDb::func_800CAD28(const char* s) {
    unk10 = new char[strlen(s) + 1];
    strcpy(unk10, s);
}

void LevelDb::func_800CAD74(const char* s) {
    unkC = new char[strlen(s) + 1];
    strcpy(unkC, s);
}

void LevelDb::func_800CADC0(const char* s) {
    unk8 = new char[strlen(s) + 1];
    strcpy(unk8, s);
}

void LevelDb::func_800CAE0C(const char* s) {
    unk4 = new char[strlen(s) + 1];
    strcpy(unk4, s);
}

LevelDb::~LevelDb() {
}

LevelDb::LevelDb() {
    unk0 = 0;
    unk4 = NULL;
    unk8 = NULL;
    unkC = NULL;
    unk10 = NULL;
    unk14 = NULL;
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
