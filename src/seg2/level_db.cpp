#include "common.h"
#include "types/level_db.h"

LevelDb::LevelDb() {
    objectDescs = 0;
    sourceFile = NULL;
    levelName = NULL;
    description = NULL;
    date = NULL;
    textureFile = NULL;
    unk18 = NULL;
    cameraPos.x = 0;
    cameraPos.y = 0;
    cameraPos.z = 0;
    cameraDir.x = 0;
    cameraDir.y = 0;
    cameraDir.z = 0;
    cameraUp.x = 0;
    cameraUp.y = 0;
    cameraUp.z = 0;
}

LevelDb::~LevelDb() {
}

void LevelDb::setSourceFile(const char* s) {
    sourceFile = new char[strlen(s) + 1];
    strcpy(sourceFile, s);
}

void LevelDb::setLevelName(const char* s) {
    levelName = new char[strlen(s) + 1];
    strcpy(levelName, s);
}

void LevelDb::setDescription(const char* s) {
    description = new char[strlen(s) + 1];
    strcpy(description, s);
}

void LevelDb::setDate(const char* s) {
    date = new char[strlen(s) + 1];
    strcpy(date, s);
}

void LevelDb::setTextureFile(const char* s) {
    textureFile = new char[strlen(s) + 1];
    strcpy(textureFile, s);
}

void LevelDb::func_800CAC90(const char* s) {
    unk18 = new char[strlen(s) + 1];
    strcpy(unk18, s);
}

void LevelDb::clearStrings() {
    delete[] sourceFile;
    delete[] levelName;
    delete[] description;
    delete[] date;
    delete[] textureFile;
    objectDescs = 0;
    sourceFile = NULL;
    levelName = NULL;
    description = NULL;
    date = NULL;
    textureFile = NULL;
    unk18 = NULL;
}
