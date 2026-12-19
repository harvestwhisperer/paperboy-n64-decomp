#ifndef GAME_SESSION_BASE_H
#define GAME_SESSION_BASE_H

#include "common.h"

class GameComponent;
class GameSessionBase;
class GolDirEntry;
class GolFileSource;
class Unk_8000C74C;
class GolApp;
class GolPlatform;
class N64Platform;
class N64App;
class GolDrawState;
class GolCommonDrawState;
class N64FrameBuffer;
class N64DrawState;
class MusSong_Base;
class MusSong;
class MusicBank;
class MusMusicBank;
class AudioDriver;
class MusAudioDriver;
class GameMusic;

class GameComponent {
  public:
    virtual void vfunc1() asm("func_8000C6B8");
    virtual void vfunc2() asm("func_8000C6B0");
    virtual void vfunc3() asm("func_8000C6A8");
    virtual void vfunc4() asm("func_8000C6A0");
    virtual void vfunc5() asm("func_8000C698");
    virtual void vfunc6() asm("func_8000C690");
    virtual void vfunc7() asm("func_8000C688");
    virtual void vfunc8() asm("func_8000C680");
    virtual void vfunc9() asm("func_8000C678");
    virtual void vfunc10() asm("func_8000C670");
    virtual void vfunc11() asm("func_8000C668");
    virtual void vfunc12() asm("func_8000C660");
};

class GameSessionBase : public GameComponent {
  public:
    GameSessionBase();
    virtual void runFrame() = 0;
    virtual void update() = 0;
    virtual ~GameSessionBase();
    virtual void create(const char* name, s32 arg) = 0;
    virtual void destroy() = 0;
    virtual void run() = 0;

    void deactivate();
    void activate();
    void func_80008294() asm("func_80008294");
    u32 isActive();

    /* 0x4 */ s32 running;
    /* 0x8 */ u32 active;
    /* 0xC */ u8 unkC;
};

#endif
