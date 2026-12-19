#ifndef GAME_H
#define GAME_H

#include "common.h"
#include "PR/os.h"
#include "types/game_session_base.h"
#include "types/level_slot_flags.h"
#include "types/dispatch_message.h"
#include "types/game_settings.h"
#include "types/headline_db.h"
#include "types/cheat_codes.h"
#include "types/player.h"

class N64App;
class GameMusic;
class N64Platform;
struct PakFileSystem;

// Objects GameSubContext creates (paperboy-n64 `Entry98`, `ObjA8`, `ObjA`..`ObjE`); only their
// sizes and the fields it touches are known.

// A named entry of LevelRecord ("NONE" when built).
struct LevelHighScore {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ char name[0x14];
};
SIZE_ASSERT(LevelHighScore, 0x18);

// One of the 0x1C entries of GameSubContext::unk98 (level_record).
class LevelRecord {
  public:
    /* 0x000 */ s32 unk0;
    /* 0x004 */ u32* unk4; // a flag word: bit n is setFlag/testFlag's flag n
    /* 0x008 */ s32 unk8;
    /* 0x00C */ s32 unkC;
    /* 0x010 */ s32 unk10;
    /* 0x014 */ s32 unk14;
    /* 0x018 */ s32 unk18;
    /* 0x01C */ s32 unk1C;
    /* 0x020 */ s32 unk20;
    /* 0x024 */ s32 unk24;
    /* 0x028 */ s32 unk28;
    /* 0x02C */ s32 unk2C;
    /* 0x030 */ s32 unk30;
    /* 0x034 */ LevelHighScore entries[5];
    /* 0x0AC */ s32 unkAC;
    /* 0x0B0 */ s32 unkB0;
    /* 0x0B4 */ s32 unkB4;
    /* 0x0B8 */ LevelSlotFlags slots;
    /* 0x13C */ u8 unk13C; // bit flags
    /* 0x13D */ u8 pad13D[3];
    /* 0x140 */ u32 unk140;

    s32 countSubscribers();
    s32 getSubscriberCount();
    s32 countMarked();
    ~LevelRecord();
    LevelRecord();
    void setFlag(s32 bit, s32 set);
    s32 testFlag(s32 bit);
};
SIZE_ASSERT(LevelRecord, 0x144);


// The save image pak_save_menu writes to and reads from the Controller Pak file "PBOY.1": the
// options, the high scores and the progress of the routes; 12345 at the end marks it valid.
// An entered cheat (CheatEntry) in the save image.
struct PakSaveMenu_SaveCheat {
    /* 0x00 */ s32 index;    // CheatEntry::index
    /* 0x04 */ s32 enabled;  // CheatEntry::enabled
    /* 0x08 */ s32 unk8;     // CheatEntry::unk4
    /* 0x0C */ char name[0xC]; // the cheat's name, entered again on loading
};
SIZE_ASSERT(PakSaveMenu_SaveCheat, 0x18);

// A slot of LevelSlotFlags in the save image: its two flags.
struct PakSaveMenu_SaveSlot {
    u8 flag31 : 1;
    s8 flag30 : 2;
    u8 pad : 5;
};

// The progress of a level of kind 0 (a route, LevelInfo::unk24): its slots' flags.
struct PakSaveMenu_SaveRoute {
    /* 0x00 */ PakSaveMenu_SaveSlot slots[32]; // LevelRecord::slots.slots
    /* 0x20 */ s32 unk20;                   // LevelRecord::slots.unk0
};
SIZE_ASSERT(PakSaveMenu_SaveRoute, 0x24);

// The progress of a level of another kind.
struct PakSaveMenu_SaveBonus {
    /* 0x0 */ s8 unk0; // LevelInfo::unk30
    /* 0x1 */ s8 unk1; // LevelInfo::unk34
    /* 0x2 */ s8 unk2; // LevelInfo::unk38
    /* 0x4 */ s32 unk4; // LevelRecord::slots.unk0
};
SIZE_ASSERT(PakSaveMenu_SaveBonus, 0x8);

// A level's high score: the score and the index of the name in PakSaveMenu_Save::names.
struct PakSaveMenu_SaveScore {
    /* 0x0 */ s32 score;
    /* 0x4 */ s8 name; // -1: none
};
SIZE_ASSERT(PakSaveMenu_SaveScore, 0x8);

// LevelRecord::unk13C and unk140.
struct PakSaveMenu_SaveRecord {
    /* 0x0 */ u8 unk13C;
    /* 0x4 */ u32 unk140;
};
SIZE_ASSERT(PakSaveMenu_SaveRecord, 0x8);

#define SAVE_NAME_COUNT 10
#define SAVE_NAME_LENGTH 0xE

struct PakSaveMenu_Save {
    /* 0x000 */ char name[0xC];       // GameSettings::name
    /* 0x00C */ u8 padC[8];
    /* 0x014 */ u8 musicVolume;
    /* 0x015 */ s8 cameraZoom;
    /* 0x016 */ u8 sfxVolume;
    /* 0x017 */ u8 difficulty;
    /* 0x018 */ u8 unk18;             // GameSettings::unk8
    /* 0x019 */ u8 girl;              // GameSettings::unk18
    /* 0x01A */ u8 cheatCount;
    /* 0x01C */ PakSaveMenu_SaveCheat cheats[20];
    /* 0x1FC */ PakSaveMenu_SaveRoute routes[12];
    /* 0x3AC */ PakSaveMenu_SaveBonus bonuses[18];
    /* 0x43C */ PakSaveMenu_SaveScore scores[0x1C][5]; // LevelRecord::entries
    /* 0x89C */ char names[SAVE_NAME_COUNT][SAVE_NAME_LENGTH]; // the high scores' names, each once
    /* 0x928 */ char screen[5];       // GameSubContext::unk110
    /* 0x92D */ u8 throwAngle;
    /* 0x92E */ u8 unk92E;            // GameSettings::unk1E
    /* 0x930 */ u32 settings20[0x1C]; // GameSettings::unk20
    /* 0x9A0 */ u32 sub24[0x1C];      // GameSubContext::unk24
    /* 0xA10 */ u8 summary0;          // GameSettings::unk90 (RoundSummary), field by field
    /* 0xA11 */ u8 summary1;
    /* 0xA12 */ u8 summary2;
    /* 0xA14 */ s32 summary4;
    /* 0xA18 */ s32 summary8;
    /* 0xA1C */ s32 summaryC;
    /* 0xA20 */ u8 summary10;
    /* 0xA21 */ u8 unkA21;            // GameSubContext::unk130
    /* 0xA24 */ PakSaveMenu_SaveRecord records[0x1C];
    /* 0xB04 */ u32 unkB04;           // GameSubContext::unk94
    /* 0xB08 */ s32 magic;            // 12345
};
SIZE_ASSERT(PakSaveMenu_Save, 0xB0C);

class PakManager;
class PakFileSystem;

// pak_save_menu: the Controller Pak menus' saving and loading (constructor __11PakSaveMenu, one
// instance gPakSaveMenu, GameSubContext::unkA0): finds the first controller with a pak, saves the
// game to "PBOY.1" or loads it, and picks the screen (UiManager::showScreenById) that tells
// the player how it went.
class PakSaveMenu {
  public:
    /* 0x000 */ PakManager* paks;
    /* 0x004 */ char screen[5];  // the screen to return to
    /* 0x009 */ u8 save[0xC00];  // an PakSaveMenu_Save, then padding
    /* 0xC0C */ s32 unkC0C;
    /* 0xC10 */ s32 mode;        // 1..5: what the menu is doing
    /* 0xC14 */ s32 lastStatus;  // the pak's status when last checked
    /* 0xC18 */ s32 busy;
    /* 0xC1C */ s32 unkC1C;
    /* 0xC20 */ s32 unkC20;

    PakSaveMenu();
    ~PakSaveMenu();

    void askDeleteSave();
    s32 handleResult(s32 result);
    s32 isPakUnreadable();
    s32 isPakFull();
    s32 wasPakSwapped();
    void startMode();
    void loadGame();
    void saveGame();
    void startSave();
    void buildSaveImage();
    void applySaveImage();
    s32 touchPak();
    void checkPakForMenu();
    void checkPakForLoad();
    void checkPakForSave();
    void pollPak(s32 dt);
    void rereadPak();
    void rereadPakStatus();
    PakFileSystem* getPak();
    u8 getPort();
    s32 isPal();
    s32 hasRoomForSave(PakFileSystem* pak);
    s32 readSave(s32* status);
    s32 isPakReady();
    void notePakChange(s32 a);
    void ackPakChange();
    void shutdown();
    void init();
    void setReturnScreen(const char* name);
};
SIZE_ASSERT(PakSaveMenu, 0xC24);

// directory_stack: the game's working directory (its one instance is gDirectoryStack): a path, pushed and
// popped one component at a time, each change copied to GolStream's current directory.
class DirectoryStack {
  public:
    /* 0x000 */ char path[0x100];

    void pop();
    void push(const char* name);
    void apply();
    void clear();
    void set(const char* s);
    ~DirectoryStack();
    DirectoryStack();
};
SIZE_ASSERT(DirectoryStack, 0x100);

// route_map: the round's map of the route (one instance, gRouteMap; GameSubContext::unkAC):
// the subscribers' houses (`houses`, from gRoute or the "HVhers3" object), their states,
// the objects that mark them (`markers`), the house nearest the player (`nearest`), and the map
// screen's projection (`width`/`height`, `originX`/`originY`).
class RouteMap {
  public:
    /* 0x000 */ u8 pad0[0x4];
    /* 0x004 */ GameObject* unk4;  // its model's entity is drawn with the map camera
    /* 0x008 */ GameObject* unk8;
    /* 0x00C */ u16 unkC;            // the map screen's layout (RouteMap_Init: by screen width)
    /* 0x00E */ u16 unkE;
    /* 0x010 */ u16 unk10;
    /* 0x012 */ u16 unk12;
    /* 0x014 */ u16 unk14;
    /* 0x016 */ u16 unk16;
    /* 0x018 */ u16 unk18;
    /* 0x01A */ u16 unk1A;
    /* 0x01C */ f32 unk1C;
    /* 0x020 */ f32 unk20;
    /* 0x024 */ u32 unk24;           // width of a marker
    /* 0x028 */ u32 unk28;           // height of a marker
    /* 0x02C */ u8 count;            // houses
    /* 0x02D */ u8 unk2D;
    /* 0x02E */ u8 pad2E[2];
    /* 0x030 */ f32 playerMarkX;           // from LEVELS\<level>.scb
    /* 0x034 */ f32 playerMarkY;
    /* 0x038 */ f32 playerMarkZ;
    /* 0x03C */ void* unk3C;         // the "HVhers3" object
    /* 0x040 */ s32 unk40;           // blinks every 100 ms
    /* 0x044 */ s32 unk44;
    /* 0x048 */ s32 unk48;
    /* 0x04C */ s32 unk4C;           // blinks every 500 ms while unk44
    /* 0x050 */ s32 unk50;           // blinks every 500 ms while unk48
    /* 0x054 */ s32 unk54;
    /* 0x058 */ s32 unk58;           // blinks every 500 ms while unk54
    /* 0x05C */ s32 nearest;         // index into houses, -1 if none
    /* 0x060 */ s32 unk60;           // tested by ModelEffect::draw
    /* 0x064 */ u8 pad64[4];
    /* 0x068 */ s32 unk68;
    /* 0x06C */ s32 unk6C;
    /* 0x070 */ s32 unk70[30];
    /* 0x0E8 */ s32 unkE8[30];
    /* 0x160 */ Vec3f houses[50];
    /* 0x3B8 */ s32 shown[50];
    /* 0x480 */ s32 unk480[30];
    /* 0x4F8 */ s32 unk4F8[30];
    /* 0x570 */ ScriptedObject* markers[50];
    /* 0x638 */ s32 markerCount;
    /* 0x63C */ s32 shownCount;
    /* 0x640 */ s32 unk640;
    /* 0x644 */ u8 unk644;
    /* 0x645 */ u8 unk645;
    /* 0x646 */ u8 unk646;
    /* 0x647 */ u8 pad647[0x650 - 0x647];
    /* 0x650 */ u32 originX;
    /* 0x654 */ u32 originY;

    RouteMap();
    ~RouteMap();

    void loadLevelMap();
    void loadNeighborhoodMap();
    void applyLevelPlacement();
    void loadHouses();
    void placeHersHouse(s32);
    void collectMarkers(s32);
    void markLostSubscribers();
    void markDeliveries();
    void drawMap();
    void update(u32 dt);
    void countShownHouses();
    void updateBlinks(s32 dt);
    void updateMarkers();
    void func_800E38A8(Vec3f* in, Vec3f* out) asm("func_800E38A8");
    void toMapFrame(Vec3f* in, Vec3f* out);
    s32 getNearestHouse(Vec3f* out);
    void findNearestShown(Vec3f* pos);
    void drawModel();
    void countNewSubscribers();
    void countLostSubscribers();
    void drawScreen();
    void loadHouseStates(s32 arg);
    void loadSubscriberStates();
};
SIZE_ASSERT(RouteMap, 0x658);

// Three words GameSubContext clears together (twice: 0x18C, 0x1A4).
struct GameSubContext_Sub {
    /* 0x0 */ u32 unk0;
    /* 0x4 */ u32 unk4;
    /* 0x8 */ u32 unk8;

    void clear() {
        unk8 = 0;
        unk4 = 0;
        unk0 = 0;
    }
};

class GameSubContext {
  public:
    GameSubContext();
    ~GameSubContext();

    void resetProgress();
    void init();
    u32 getScoreTotal() asm("getScoreTotal__14GameSubContextl");
    void takeDamage(s32);
    void updateUnlockedLevels();
    void resetUnlockedLevels();
    void finishLevel();
    void advanceState();
    s32 getNextState();
    s32 getState();
    void setNextState(s32);
    void func_80008C88() asm("func_80008C88");
    void func_80008C94() asm("func_80008C94");
    void func_80008CA0() asm("func_80008CA0");
    void func_80008CC4() asm("func_80008CC4");
    void setLevelFlag(s8);
    s32 testLevelFlag(s8);
    s32 testLevelFlagAt(s8, s8);
    void killPlayer();
    void addLives(s32);
    void addLife();
    void resetLives();
    void resetHealth();
    void addHealth(s32);
    void setHelpPage(s32);
    u8 countLevelFlags(u8);
    void destroy();
    void createHelpers();

    /* 0x000 */ u32 unk0;
    /* 0x004 */ u32 unk4;
    /* 0x008 */ u32 unk8;
    /* 0x00C */ u32 unkC;
    /* 0x010 */ u32 unk10;
    /* 0x014 */ u32 unk14;
    /* 0x018 */ u32 unk18;
    /* 0x01C */ u32 unk1C;
    /* 0x020 */ u32 unk20;
    /* 0x024 */ u32 unk24[0x1C]; // 0x24..0x94
    /* 0x094 */ u32 unk94;
    /* 0x098 */ LevelRecord* unk98;
    /* 0x09C */ CheatCodes* unk9C;
    /* 0x0A0 */ PakSaveMenu* unkA0;
    /* 0x0A4 */ HeadlineDb* unkA4;
    /* 0x0A8 */ GameSettings* unkA8;
    /* 0x0AC */ RouteMap* unkAC;
    /* 0x0B0 */ s32 unkB0;
    /* 0x0B4 */ s32 unkB4;
    /* 0x0B8 */ f32 unkB8;
    /* 0x0BC */ f32 unkBC;
    /* 0x0C0 */ f32 unkC0;
    /* 0x0C4 */ u32 unkC4;
    /* 0x0C8 */ s32 unkC8;
    /* 0x0CC */ s32 unkCC;
    /* 0x0D0 */ s32 unkD0;
    /* 0x0D4 */ s32 unkD4;
    /* 0x0D8 */ u32 unkD8;
    /* 0x0DC */ u32 unkDC;
    /* 0x0E0 */ u32 unkE0;
    /* 0x0E4 */ u32 levelIndex;
    /* 0x0E8 */ u32 unkE8;
    /* 0x0EC */ u32 unkEC;
    /* 0x0F0 */ u32 currentSong;
    /* 0x0F4 */ u8 unkF4;
    /* 0x0F5 */ u8 padF5[3];
    /* 0x0F8 */ u32 unkF8;
    /* 0x0FC */ u8 unkFC;
    /* 0x0FD */ u8 unkFD;
    /* 0x0FE */ s8 unkFE;
    /* 0x0FF */ s8 unkFF;
    /* 0x100 */ u32 unk100;
    /* 0x104 */ u32 unk104;
    /* 0x108 */ u32 unk108;
    /* 0x10C */ u32 unk10C;
    /* 0x110 */ char unk110[5]; // "NULL"
    /* 0x115 */ u8 pad115[7];
    /* 0x11C */ u32 unk11C;
    /* 0x120 */ u32 unk120;
    /* 0x124 */ u32 unk124;
    /* 0x128 */ u32 unk128;
    /* 0x12C */ u32 unk12C; // set: the next level start renames unk110 to "LV1" and clears it
    /* 0x130 */ u32 unk130;
    /* 0x134 */ u32 unk134;
    /* 0x138 */ u32 unk138;
    /* 0x13C */ u32 unk13C;
    /* 0x140 */ u8 unk140[20]; // 0x140..0x154 (12 byte file read + padding)
    /* 0x154 */ u32 unk154;
    /* 0x158 */ u32 unk158;
    /* 0x15C */ u32 pad15C;
    /* 0x160 */ u32 unk160;
    /* 0x164 */ u32 unk164;
    /* 0x168 */ u32 unk168;
    /* 0x16C */ char unk16C[12]; // a level's name (the attract demo's, UiCmd_CountdownToDemo)
    /* 0x178 */ u32 unk178;
    /* 0x17C */ char unk17C[12]; // the current level's name
    /* 0x188 */ u32 unk188;
    /* 0x18C */ GameSubContext_Sub unk18C;
    /* 0x198 */ u8 pad198[12];
    /* 0x1A4 */ GameSubContext_Sub unk1A4;
    /* 0x1B0 */ char unk1B0[7]; // "TITLES"
    /* 0x1B7 */ u8 pad1B7;
    /* 0x1B8 */ u8 pad1B8[0x3F8];
    /* 0x5B0 */ u32 unk5B0;
    /* 0x5B4 */ u32 unk5B4;
    /* 0x5B8 */ u32 unk5B8;
    /* 0x5BC */ u32 unk5BC;
    /* 0x5C0 */ u32 unk5C0;
    /* 0x5C4 */ u32 unk5C4;
    /* 0x5C8 */ u32 unk5C8;
    /* 0x5CC */ u32 unk5CC;
    /* 0x5D0 */ s32 unk5D0;
    /* 0x5D4 */ u32 unk5D4;
    /* 0x5D8 */ u32 unk5D8;
    /* 0x5DC */ u32 unk5DC;
    /* 0x5E0 */ u32 unk5E0;
    /* 0x5E4 */ u32 unk5E4;
    /* 0x5E8 */ u32 unk5E8;
    /* 0x5EC */ s32 unk5EC;
    /* 0x5F0 */ u32 unk5F0;
    /* 0x5F4 */ u32 unk5F4;
    /* 0x5F8 */ u32 unk5F8;
};

extern GameSubContext* gGameSubContext;

// The game object (paperboy-n64 `GameContext`, a behaviour name): owns the app, the audio
// manager and the game state; its one instance is D_8006A480.
class GameContext : public GameComponent {
  public:
    /* 0x004 */ s32 unk4;
    /* 0x008 */ s32 unk8;
    /* 0x00C */ s32 unkC;
    /* 0x010 */ s32 unk10;
    /* 0x014 */ OSMesgQueue unk14;
    /* 0x02C */ OSMesg unk2C;
    /* 0x030 */ OSIoMesg unk30;
    /* 0x048 */ N64App* unk48;
    /* 0x04C */ GameMusic* unk4C;
    /* 0x050 */ s32 unk50;
    /* 0x054 */ GameSubContext unk54;

    GameContext();
    virtual ~GameContext();

    void mainLoop();
    void shutdown();
    void startup();
    void run();
    void destroyApp();
    s32 createApp(s32, u8**);

    GameSubContext* getSubContext();
    void getControllerSystem();
    N64App* getApp();
    s32 getRenderDevice();
    N64Platform* getPlatform();
    N64App* getGameApp();
    s32 isAppOpen();
    static s32 exists();
    static GameContext* instance();
    s32 func_80008194() asm("func_80008194");
};
SIZE_ASSERT(GameContext, 0x650);

#endif
