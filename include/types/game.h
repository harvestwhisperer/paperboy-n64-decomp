#ifndef GAME_H
#define GAME_H

#include "common.h"
#include "ids/levels.h"
#include "PR/os.h"
#include "types/game_session_base.h"
#include "types/level_slot_flags.h"
#include "types/dispatch_message.h"
#include "types/game_settings.h"
#include "types/headline_db.h"
#include "types/cheat_codes.h"
#include "types/player.h"

class LevelInfo;
class GolRenderDevice;
class LevelTable;
class N64Camera;
class N64App;
class GameMusic;
class N64Platform;
struct PakFileSystem;

// Objects GameSubContext creates (paperboy-n64 `Entry98`, `ObjA8`, `ObjA`..`ObjE`); only their
// sizes and the fields it touches are known.

// A named entry of LevelRecord ("NONE" when built).
struct LevelHighScore {
    /* 0x00 */ s32 score;
    /* 0x04 */ char name[20];
};
SIZE_ASSERT(LevelHighScore, 0x18);

// One of the 0x1C entries of GameSubContext::levelRecords (level_record).
class LevelRecord {
  public:
    /* 0x000 */ s32 roundGrade;
    /* 0x004 */ s32 score; // the score (LevelTable::storeResults)
    /* 0x008 */ s32 objectScore;
    /* 0x00C */ s32 huntScore;
    /* 0x010 */ s32 unk10;
    /* 0x014 */ s32 unk14;
    /* 0x018 */ s32 obstacleScore;
    /* 0x01C */ s32 bossScore;
    /* 0x020 */ s32 stuntScore;
    /* 0x024 */ s32 deliveryScore;
    /* 0x028 */ s32 unk28;
    /* 0x02C */ s32 remaining;
    /* 0x030 */ s32 bonusTotal;
    /* 0x034 */ LevelHighScore entries[5];
    /* 0x0AC */ s32 unkAC;
    /* 0x0B0 */ s32 unkB0;
    /* 0x0B4 */ s32 unkB4;
    /* 0x0B8 */ LevelSlotFlags slots;
    /* 0x13C */ u8 coins; // bit flags
    /* 0x13D */ u8 pad13D[3];
    /* 0x140 */ u32 bestGrade;

    s32 countSubscribers();
    s32 getSubscriberCount();
    s32 countUsed();
    ~LevelRecord();
    LevelRecord();
};
SIZE_ASSERT(LevelRecord, 0x144);


// The save image pak_save_menu writes to and reads from the Controller Pak file "PBOY.1": the
// options, the high scores and the progress of the routes; 12345 at the end marks it valid.
// An entered cheat (CheatEntry) in the save image.
struct PakSaveMenu_SaveCheat {
    /* 0x00 */ s32 index;    // CheatEntry::index
    /* 0x04 */ s32 enabled;  // CheatEntry::enabled
    /* 0x08 */ s32 unk8;     // CheatEntry::unk4
    /* 0x0C */ char name[12]; // the cheat's name, entered again on loading
};
SIZE_ASSERT(PakSaveMenu_SaveCheat, 0x18);

// A slot of LevelSlotFlags in the save image: its two flags.
struct PakSaveMenu_SaveSlot {
    u8 used : 1;
    s8 subscribed : 2;
    u8 pad : 5;
};

// The progress of a level of kind 0 (a route, LevelInfo::kind): its slots' flags.
struct PakSaveMenu_SaveRoute {
    /* 0x00 */ PakSaveMenu_SaveSlot slots[32]; // LevelRecord::slots.slots
    /* 0x20 */ s32 saved;                   // LevelRecord::slots.saved
};
SIZE_ASSERT(PakSaveMenu_SaveRoute, 0x24);

// The progress of a level of another kind.
struct PakSaveMenu_SaveBonus {
    /* 0x0 */ s8 grade1; // LevelInfo::grade1
    /* 0x1 */ s8 grade2; // LevelInfo::grade2
    /* 0x2 */ s8 grade3; // LevelInfo::grade3
    /* 0x4 */ s32 saved; // LevelRecord::slots.saved
};
SIZE_ASSERT(PakSaveMenu_SaveBonus, 0x8);

// A level's high score: the score and the index of the name in PakSaveMenu_Save::names.
struct PakSaveMenu_SaveScore {
    /* 0x0 */ s32 score;
    /* 0x4 */ s8 name; // -1: none
};
SIZE_ASSERT(PakSaveMenu_SaveScore, 0x8);

// LevelRecord::coins and bestGrade.
struct PakSaveMenu_SaveRecord {
    /* 0x0 */ u8 coins;
    /* 0x4 */ u32 bestGrade;
};
SIZE_ASSERT(PakSaveMenu_SaveRecord, 0x8);

#define SAVE_NAME_COUNT 10
#define SAVE_NAME_LENGTH 0xE

struct PakSaveMenu_Save {
    /* 0x000 */ char name[12];       // GameSettings::name
    /* 0x00C */ u8 padC[8];
    /* 0x014 */ u8 musicVolume;
    /* 0x015 */ s8 cameraZoom;
    /* 0x016 */ u8 sfxVolume;
    /* 0x017 */ u8 difficulty;
    /* 0x018 */ u8 unk18;             // GameSettings::unk8
    /* 0x019 */ u8 girl;              // GameSettings::girl
    /* 0x01A */ u8 cheatCount;
    /* 0x01C */ PakSaveMenu_SaveCheat cheats[20];
    /* 0x1FC */ PakSaveMenu_SaveRoute routes[12];
    /* 0x3AC */ PakSaveMenu_SaveBonus bonuses[18];
    /* 0x43C */ PakSaveMenu_SaveScore scores[LEVEL_COUNT][5]; // LevelRecord::entries
    /* 0x89C */ char names[SAVE_NAME_COUNT][SAVE_NAME_LENGTH]; // the high scores' names, each once
    /* 0x928 */ char screen[5];       // GameSubContext::levelSignName
    /* 0x92D */ u8 throwAngle;
    /* 0x92E */ u8 turnSensitivity;            // GameSettings::turnSensitivity
    /* 0x930 */ u32 goalMet[LEVEL_COUNT]; // GameSettings::goalMet
    /* 0x9A0 */ u32 levelUnlocked[LEVEL_COUNT];      // GameSubContext::levelUnlocked
    /* 0xA10 */ u8 summaryKind;          // GameSettings::roundSummary (RoundSummary), field by field
    /* 0xA11 */ u8 summaryLevel;
    /* 0xA12 */ u8 summaryBestGrade;
    /* 0xA14 */ s32 summaryNewBest;
    /* 0xA18 */ s32 summaryFirstCoin;
    /* 0xA1C */ s32 summarySecondCoin;
    /* 0xA20 */ u8 summaryDeliveryPct;
    /* 0xA21 */ u8 buttonLayout;            // GameSubContext::buttonLayout
    /* 0xA24 */ PakSaveMenu_SaveRecord records[LEVEL_COUNT];
    /* 0xB04 */ u32 unlockTotal;           // GameSubContext::unlockTotal
    /* 0xB08 */ s32 magic;            // 12345
};
SIZE_ASSERT(PakSaveMenu_Save, 0xB0C);

class PakManager;
class PakFileSystem;

// pak_save_menu: the Controller Pak menus' saving and loading (one
// instance gPakSaveMenu, GameSubContext::pakSaveMenu): finds the first controller with a pak, saves the
// game to "PBOY.1" or loads it, and picks the screen (UiManager::showScreenById) that tells
// the player how it went.
class PakSaveMenu {
  public:
    /* 0x000 */ PakManager* paks;
    /* 0x004 */ char screen[5];  // the screen to return to
    /* 0x009 */ u8 save[0xC00];  // an PakSaveMenu_Save, then padding
    /* 0xC0C */ s32 quitAfterSave;
    /* 0xC10 */ s32 mode;        // 1..5: what the menu is doing
    /* 0xC14 */ s32 lastStatus;  // the pak's status when last checked
    /* 0xC18 */ s32 busy;
    /* 0xC1C */ s32 newPakDetected;
    /* 0xC20 */ s32 pakDamaged;

    PakSaveMenu();
    ~PakSaveMenu();

    void overwriteSave();
    s32 handleResult(s32 result);
    s32 isSaveMissing();
    s32 isPakFull();
    s32 isPakDamaged();
    void repairPak();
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
    /* 0x000 */ char path[256];

    void pop();
    void push(const char* name);
    void apply();
    void clear();
    void set(const char* s);
    ~DirectoryStack();
    DirectoryStack();
};
SIZE_ASSERT(DirectoryStack, 0x100);

// route_map: the round's map of the route (one instance, gRouteMap; GameSubContext::routeMap):
// the subscribers' houses (`houses`, from gRoute or the "HVhers3" object), their states,
// the objects that mark them (`markers`), the house nearest the player (`nearest`), and the map
// screen's projection (`width`/`height`, `originX`/`originY`).
class RouteMap {
  public:
    /* 0x000 */ s32 loaded;            // set by loadHouses, never read
    /* 0x004 */ GameObject* levelMap;  // its model's entity is drawn with the map camera
    /* 0x008 */ GameObject* neighborhoodMap;
    /* 0x00C */ u16 unkC;            // the map screen's layout (RouteMap_Init: by screen width)
    /* 0x00E */ u16 unkE;
    /* 0x010 */ u16 unk10;
    /* 0x012 */ u16 unk12;
    /* 0x014 */ u16 unk14;
    /* 0x016 */ u16 unk16;
    /* 0x018 */ u16 unk18;
    /* 0x01A */ u16 unk1A;
    /* 0x01C */ f32 arrowHalfWidth;
    /* 0x020 */ f32 arrowHalfHeight;
    /* 0x024 */ u32 markerWidth;           // width of a marker
    /* 0x028 */ u32 markerHeight;           // height of a marker
    /* 0x02C */ u8 count;            // houses
    /* 0x02D */ u8 deliveredPct;
    /* 0x02E */ u8 pad2E[2];
    /* 0x030 */ f32 playerMarkX;           // from LEVELS\<level>.scb
    /* 0x034 */ f32 playerMarkY;
    /* 0x038 */ f32 playerMarkZ;
    /* 0x03C */ GameObject* hersHouse;         // the "HVhers3" object
    /* 0x040 */ s32 fastBlinkOn;           // blinks every 100 ms
    /* 0x044 */ s32 blinkSubscribers;
    /* 0x048 */ s32 blinkNewSubscribers;
    /* 0x04C */ s32 subscribersBlinkOn;           // blinks every 500 ms while blinkSubscribers
    /* 0x050 */ s32 newSubscribersBlinkOn;           // blinks every 500 ms while blinkNewSubscribers
    /* 0x054 */ s32 blinkPlayerIcon;
    /* 0x058 */ s32 playerIconOn;           // blinks every 500 ms while blinkPlayerIcon
    /* 0x05C */ s32 nearest;         // index into houses, -1 if none
    /* 0x060 */ s32 arrowsShown;           // the pause menu's "Arrows: On"; ModelEffect::draw tests it
    /* 0x064 */ s32 miniMapShown;        // the pause menu's "Map: On"
    /* 0x068 */ s32 lostCount;
    /* 0x06C */ s32 newCount;
    /* 0x070 */ s32 subscribedBefore[30];
    /* 0x0E8 */ s32 subscribedNow[30];
    /* 0x160 */ Vec3f houses[50];
    /* 0x3B8 */ s32 shown[50];
    /* 0x480 */ s32 deliveries[30];
    /* 0x4F8 */ s32 lostHouses[30];
    /* 0x570 */ ScriptedObject* markers[50];
    /* 0x638 */ s32 markerCount;
    /* 0x63C */ s32 shownCount;
    /* 0x640 */ s32 unk640;
    /* 0x644 */ u8 deliveredSubs;
    /* 0x645 */ u8 unk645;
    /* 0x646 */ u8 unk646;
    /* 0x647 */ u8 pad647;
    /* 0x648 */ Vec2f mapOffset;       // the houses' offset on the map screen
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

    void release();
    void init();

    void updateNearest(Vec3f* pos);
    void drawArrow(GolRenderDevice* device);
    void drawMarkers(s32 running);
    void drawMarkerText();
    void drawMiniMap();
    void drawHouses();
    void drawPlayerIcon(LevelTable* table, N64Camera* camera);
    void drawMapModel();
    void setScreenCamera();
    void drawPointer();
    void readScbFloats();
    void readScb();
    void findHersHouse();
    void updateMarkerKeys();
    void checkNearHouse(s32 dt);
};
SIZE_ASSERT(RouteMap, 0x658);

class GameSubContext {
  public:
    GameSubContext();
    ~GameSubContext();

    void resetProgress();
    void init();
    u32 getScoreTotal();
    void takeDamage(s32);
    void updateUnlockedLevels();
    void resetUnlockedLevels();
    void finishLevel();
    void advanceState();
    s32 getNextState();
    s32 getState();
    void setNextState(s32);
    void setShowAllObjects();
    void endAutoRunPass();
    void startAutoRunLoop();
    void startAutoRun();
    void setCoinFound(s8);
    s32 isCoinFound(s8);
    s32 isCoinFoundAt(s8, s8);
    void killPlayer();
    void addLives(s32);
    void addLife();
    void resetLives();
    void resetHealth();
    void addHealth(s32);
    void setHeadlinePage(s32);
    u8 countCoins(u8);
    void destroy();
    void createHelpers();

    /* 0x000 */ u32 state;
    /* 0x004 */ u32 nextState;
    /* 0x008 */ u32 pakMenuAtBoot;
    /* 0x00C */ u32 bootRepairTried;
    /* 0x010 */ u32 autoRun;
    /* 0x014 */ u32 autoRunLoop;
    /* 0x018 */ u32 headlineRun;
    /* 0x01C */ u32 cinemaRun;
    /* 0x020 */ u32 showAllObjects;
    /* 0x024 */ u32 levelUnlocked[LEVEL_COUNT]; // 0x24..0x94
    /* 0x094 */ u32 unlockTotal;
    /* 0x098 */ LevelRecord* levelRecords;
    /* 0x09C */ CheatCodes* cheats;
    /* 0x0A0 */ PakSaveMenu* pakSaveMenu;
    /* 0x0A4 */ HeadlineDb* headlineDb;
    /* 0x0A8 */ GameSettings* settings;
    /* 0x0AC */ RouteMap* routeMap;
    /* 0x0B0 */ s32 unkB0;
    /* 0x0B4 */ s32 running;
    /* 0x0B8 */ f32 fov;
    /* 0x0BC */ f32 nearClip;
    /* 0x0C0 */ f32 farClip;
    /* 0x0C4 */ u32 unkC4;
    /* 0x0C8 */ s32 timed;
    /* 0x0CC */ s32 unkCC;
    /* 0x0D0 */ s32 unkD0;
    /* 0x0D4 */ s32 allowClockStop;
    /* 0x0D8 */ u32 unkD8;
    /* 0x0DC */ u32 unkDC;
    /* 0x0E0 */ u32 savedPowerUp;
    /* 0x0E4 */ u32 levelIndex;
    /* 0x0E8 */ u32 highScoreLevel;
    /* 0x0EC */ u32 nextLevelIndex;
    /* 0x0F0 */ u32 currentSong;
    /* 0x0F4 */ u8 subscribersGained;
    /* 0x0F5 */ u8 padF5[3];
    /* 0x0F8 */ u32 timeLeft;
    /* 0x0FC */ s8 lives;
    /* 0x0FD */ u8 startLives;
    /* 0x0FE */ s8 health;
    /* 0x0FF */ s8 maxHealth;
    /* 0x100 */ u32 stateDone;
    /* 0x104 */ u32 deathEndsLevel;
    /* 0x108 */ u32 noLevelPicked;
    /* 0x10C */ u32 unk10C;
    /* 0x110 */ char levelSignName[5]; // "NULL"
    /* 0x115 */ u8 pad115[7];
    /* 0x11C */ u32 useFrontEnd;
    /* 0x120 */ u32 allLevelsOpen;
    /* 0x124 */ u32 useCharDefs;
    /* 0x128 */ u32 tutorialPicked;
    /* 0x12C */ u32 resetLevelSign; // set: the next level start renames levelSignName to "LV1" and clears it
    /* 0x130 */ u32 buttonLayout;
    /* 0x134 */ u32 unk134;
    /* 0x138 */ u32 showFps;
    /* 0x13C */ u32 unk13C;
    /* 0x140 */ u8 buildDate[20]; // 0x140..0x154 (12 byte file read + padding)
    /* 0x154 */ u32 unk154;
    /* 0x158 */ u32 headlinePage;
    /* 0x15C */ u8 coinsBefore; // countCoins() of the level picked from the menu
    /* 0x160 */ u32 unk160;
    /* 0x164 */ u32 recordingDemo;
    /* 0x168 */ u32 playingDemo;
    /* 0x16C */ char demoName[12]; // a level's name (the attract demo's, UiCmd_CountdownToDemo)
    /* 0x178 */ u32 frontEndScreen;
    /* 0x17C */ char levelName[12]; // the current level's name
    /* 0x188 */ f32 mapAngle;             // the map's rotation about z
    /* 0x18C */ Vec3f mapEye;             // the map camera's eye
    /* 0x198 */ Vec3f mapScreenEye;       // the map screen's; not cleared by the constructor
    /* 0x1A4 */ Vec3f miniMapOffset;
    /* 0x1B0 */ char cinemaName[1024]; // "TITLES"; a level's name is copied in too
    /* 0x5B0 */ u32 stateAfterCinema;
    /* 0x5B4 */ u32 skipCinemas;
    /* 0x5B8 */ u32 unk5B8;
    /* 0x5BC */ u32 idleTimer;
    /* 0x5C0 */ u32 unk5C0;
    /* 0x5C4 */ u32 demoRequested;
    /* 0x5C8 */ u32 skipMovie;
    /* 0x5CC */ u32 clockPaused;
    /* 0x5D0 */ s32 lastHeadlinePage;
    /* 0x5D4 */ u32 repeatHeadline;
    /* 0x5D8 */ u32 controlsShown;
    /* 0x5DC */ LevelInfo* levelInfo;
    /* 0x5E0 */ u32 cinemaRunIndex;
    /* 0x5E4 */ u32 mapShowOthers;
    /* 0x5E8 */ u32 mapShowServed;
    /* 0x5EC */ s32 maxSubs;
    /* 0x5F0 */ u32 levelAbandoned;
    /* 0x5F4 */ u32 waitForStart;
    /* 0x5F8 */ u32 unk5F8;
};

extern GameSubContext* gGameSubContext;

// The game object (paperboy-n64 `GameContext`, a behaviour name): owns the app, the audio
// manager and the game state; its one instance is gGameContext.
class GameContext : public GameComponent {
  public:
    /* 0x004 */ s32 screenWidth;
    /* 0x008 */ s32 screenHeight;
    /* 0x00C */ s32 screenDepth;
    /* 0x010 */ s32 binaryFiles;
    /* 0x014 */ OSMesgQueue dmaQueue;
    /* 0x02C */ OSMesg dmaMesg;
    /* 0x030 */ OSIoMesg dmaIoMesg;
    /* 0x048 */ N64App* app;
    /* 0x04C */ GameMusic* music;
    /* 0x050 */ s32 displayFlags;
    /* 0x054 */ GameSubContext subContext;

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
    GolRenderDevice* getRenderDevice();
    N64Platform* getPlatform();
    N64App* getGameApp();
    s32 isAppOpen();
    static s32 exists();
    static GameContext* instance();
    s32 usesBinaryFiles();
};
SIZE_ASSERT(GameContext, 0x650);

#endif
