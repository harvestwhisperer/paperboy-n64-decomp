#ifndef GAME_SESSION_H
#define GAME_SESSION_H

#include "common.h"
#include "types/game_session_base.h"

class GolRenderDevice;
class ChaseCamera;
class GameContext;
class GameSubContext;
class N64App;
class SoundFrontEnd;
class DirectoryStack;
class DebugText;
class LevelTable;
class TrackObjManager;
class RoundClock;
class FreeCamera;
class InputHandler;
class GameObjectManager;
class WorldObjectFactory;
class DemoRecording;
class MessageDispatcher;
class CameraRig;
class InputRouter;
class ScriptCache;
class ObjectRecordList;
class ObjectDescDb;
class MotionStateFactory;
class CollisionManager;
class GroundTable;
class EffectMaster;

// The game session (paperboy-n64 `GameData`): made by SessionRunner for each game state, it
// creates and owns the subsystems of a level or a menu (create), runs its frames (runFrame,
// which calls update) and destroys them (destroy). Its one instance is gGameSession. Methods in game_session_frame,
// game_session and game_session_clock.
class GameSession : public GameSessionBase {
  public:
    /* 0x10 */ DirectoryStack* directories;  // directory stack ("GAMEDATA")
    /* 0x14 */ SoundFrontEnd* sound;  // sound front end
    /* 0x18 */ TrackObjManager* trackObjs;
    /* 0x1C */ DebugText* debugText;  // debug text ("game.fdb")
    /* 0x20 */ MessageDispatcher* dispatcher;
    /* 0x24 */ ScriptCache* scripts;
    /* 0x28 */ RoundClock* roundClock;
    /* 0x2C */ CollisionManager* collision;
    /* 0x30 */ GroundTable* ground;  // "LEVELS\GROUND.PGB"
    /* 0x34 */ GameObjectManager* objects;
    /* 0x38 */ WorldObjectFactory* objectFactory;
    /* 0x3C */ ObjectDescDb* objectDescs;  // the `.OCB` object definitions
    /* 0x40 */ ObjectRecordList* records;
    /* 0x44 */ MotionStateFactory* motionFactory;
    /* 0x48 */ LevelTable* levels;  // the level table (`LEVELS\*.UDB`)
    /* 0x4C */ InputRouter* inputRouter;
    /* 0x50 */ InputHandler* playerInput;
    /* 0x54 */ InputHandler* freeCameraInput;
    /* 0x58 */ InputHandler* chaseCameraInput;
    /* 0x5C */ InputHandler* menuInput;
    /* 0x60 */ CameraRig* cameraRig;
    /* 0x64 */ FreeCamera* freeCamera;
    /* 0x68 */ ChaseCamera* chaseCamera;
    /* 0x6C */ DemoRecording* demoRecording;  // the demo being played
    /* 0x70 */ EffectMaster* effectMaster;
    /* 0x74 */ GameContext* game;
    /* 0x78 */ N64App* app;
    /* 0x7C */ GolRenderDevice* renderDevice;
    /* 0x80 */ GameSubContext* sub;
    /* 0x84 */ s32 unk84;
    /* 0x88 */ s32 unk88;
    /* 0x8C */ s32 waitTime;  // time (ms) since the last ...
    /* 0x90 */ s32 pauseMenuState;  // pause menu state

    GameSession();
    virtual void runFrame();
    virtual void update();
    virtual ~GameSession();
    // Called with ("paperboy.udb", 1), which it ignores.
    virtual void create(const char* name, s32 arg);
    virtual void destroy();
    virtual void run();

    void startLevel();
    void func_800BE914(s32 v) asm("func_800BE914");
    s32 getPauseMenuState();
    void func_800BFA74(s32, s32) asm("func_800BFA74");
    void func_800BFA7C() asm("func_800BFA7C");
    void func_800BFA84() asm("func_800BFA84");
    void func_800BFA8C() asm("func_800BFA8C");
    void stopRoundClock();
};
SIZE_ASSERT(GameSession, 0x94);

#endif
