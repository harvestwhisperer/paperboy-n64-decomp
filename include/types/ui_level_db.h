#ifndef UI_LEVEL_DB_H
#define UI_LEVEL_DB_H

#include "common.h"
#include "types/level_db.h"

class UiManager;

// ui_level_db: a level section (LevelDb) the six game states build (constructor) and load
// (load) from a script in a named directory, then from the hazard's own `<TYPE>.LDB`;
// its one instance is gUiLevelDb. uiManager is gUiManager (ui_manager) when loaded.
class UiLevelDb : public LevelDb {
  public:
    /* 0x48 */ UiManager* uiManager;
    /* 0x4C */ char dirName[0x20];
    /* 0x6C */ char dbName[8];

    void loadHudDb();
    virtual void* createObject(ObjectRecord* arg, s32 a2);
    void clear();
    void load(const char* dir, const char* path);
    ~UiLevelDb();
    UiLevelDb();
    void getName(char* out);
    void setName(const char* dirName);
    virtual void* getWorld();
    static UiLevelDb* getInstance();
};
SIZE_ASSERT(UiLevelDb, 0x74);

#endif
