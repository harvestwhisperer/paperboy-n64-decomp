#ifndef GAME_SESSION_H
#define GAME_SESSION_H

// The vtable stays asm (INCLUDE_RODATA in game_session): compiled, it would follow literals that
// come after it in the ROM.
#pragma interface

#include "common.h"
#include "types/game_session_base.h"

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
// creates and owns the subsystems of a level or a menu (vfunc16), runs a frame (vfunc13, then
// vfunc14) and destroys them (vfunc17). Its one instance is D_80125894. Methods in game_session_frame,
// game_session and game_session_clock.
class GameSession : public GameSessionBase {
  public:
    /* 0x10 */ DirectoryStack* unk10;  // directory stack ("GAMEDATA")
    /* 0x14 */ SoundFrontEnd* unk14;  // sound front end
    /* 0x18 */ TrackObjManager* unk18;
    /* 0x1C */ DebugText* unk1C;  // debug text ("game.fdb")
    /* 0x20 */ MessageDispatcher* unk20;
    /* 0x24 */ ScriptCache* unk24;
    /* 0x28 */ RoundClock* unk28;
    /* 0x2C */ CollisionManager* unk2C;
    /* 0x30 */ GroundTable* unk30;  // "LEVELS\GROUND.PGB"
    /* 0x34 */ GameObjectManager* unk34;
    /* 0x38 */ WorldObjectFactory* unk38;
    /* 0x3C */ ObjectDescDb* unk3C;  // the `.OCB` object definitions
    /* 0x40 */ ObjectRecordList* unk40;
    /* 0x44 */ MotionStateFactory* unk44;
    /* 0x48 */ LevelTable* unk48;  // the level table (`LEVELS\*.UDB`)
    /* 0x4C */ InputRouter* unk4C;
    /* 0x50 */ InputHandler* unk50;
    /* 0x54 */ InputHandler* unk54;
    /* 0x58 */ InputHandler* unk58;
    /* 0x5C */ InputHandler* unk5C;
    /* 0x60 */ CameraRig* unk60;
    /* 0x64 */ FreeCamera* unk64;
    /* 0x68 */ void* unk68;
    /* 0x6C */ DemoRecording* unk6C;  // the demo being played
    /* 0x70 */ EffectMaster* unk70;
    /* 0x74 */ GameContext* game;
    /* 0x78 */ N64App* app;
    /* 0x7C */ s32 unk7C;
    /* 0x80 */ GameSubContext* sub;
    /* 0x84 */ s32 unk84;
    /* 0x88 */ s32 unk88;
    /* 0x8C */ s32 unk8C;  // time (ms) since the last ...
    /* 0x90 */ s32 unk90;  // pause menu state

    GameSession();
    virtual ~GameSession();
    virtual void runFrame() asm("func_800BD7E0");
    virtual void update();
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
