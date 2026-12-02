#ifndef N64_CONTROLLER_SYSTEM_H
#define N64_CONTROLLER_SYSTEM_H

#include "types/input/input_manager.h"

extern "C" {
#include <PR/sched.h>
}

struct N64ControllerSystem : public InputManager {
    /* 0x0054 */ s32 readIdx;
    /* 0x0058 */ s32 writeIdx;
    /* 0x005C */ s32 connected[4];
    /* 0x006C */ OSContStatus status[4];
    /* 0x007C */ s32 changeCount;
    /* 0x0080 */ s32 pollReady;
    /* 0x0084 */ u8 unk84[4];
    /* 0x0088 */ OSThread thread;
    /* 0x????*/ u8 stack[0x4000];
    /* 0x4238 */ OSContPad pads[2][4];
    /* 0x4268 */ ControllerDevice devices[4];
    /* 0x47A8 */ void* msgArgs;
    /* 0x47AC */ OSSched* sched;

    N64ControllerSystem();
    virtual void init();
    virtual ~N64ControllerSystem();
    virtual ControllerDevice* findByPort(s32 i);
    virtual ControllerDevice* findOrDefault(s32 i);
    virtual s32 shutdown();
    virtual s32 restart();
    virtual s32 poll(s32 arg1);
    virtual s32 getChangeCount();

    void func_80046BC0() asm("func_80046BC0");
    s32 pfsFreeBlocks(OSPfs* pfs, s32* bytes_not_used);
    s32 pfsFileState(OSPfs* pfs, s32 file_no, OSPfsState* state);
    s32 pfsNumFiles(OSPfs* pfs, s32* max_files, s32* files_used);
    s32 func_800474F8(OSPfs* pfs) asm("func_800474F8");
    s32 motorStop(OSPfs* pfs);
    s32 motorStart(OSPfs* pfs);
    s32 motorInit(OSPfs* pfs, s32 channel);
    s32 pfsRepairId(OSPfs* pfs);
    s32 pfsReadWriteFile(OSPfs* pfs, s32 file_no, u8 flag, s32 offset, s32 nbytes, u8* data);
    s32 pfsDeleteFile(OSPfs* pfs, u16 cc, u32 gc, u8* gn, u8* en);
    s32 pfsFindFile(OSPfs* pfs, u16 cc, u32 gc, u8* gn, u8* en, s32* file_no);
    s32 pfsAllocateFile(OSPfs* pfs, u16 cc, u32 gc, u8* gn, u8* en, s32 length, s32* file_no);
    s32 tryInitAccessory(OSPfs* pfs, s32 controller_no);
    s32 pfsInitPak(OSPfs* pfs, s32 controller_no);
    s32 pfsIsPlug(u8* bitpattern);
    s32 isAbsolute(s32 i);
    s32 isJoyport(s32 i);
    void startThread() asm("func_80047C28");
    void refresh() asm("func_80047CF4");
    void setSched(OSSched* s) asm("func_80047EC8");
};

/* Argument blocks the controller thread reads from `msgArgs` for each Controller Pak / Rumble
 * Pak request; each holds the libultra call's parameters and its result (`out`). */
struct PlugArgs {
    u8* bitpattern;
    s32 out;
};

struct InitPakArgs {
    OSPfs* pfs;
    s32 controller_no;
    s32 out;
};

struct AllocateFileArgs {
    OSPfs* pfs;
    u16 company_code;
    u32 game_code;
    u8* game_name;
    u8* ext_name;
    s32 length;
    s32* file_no;
    s32 out;
};

struct FindFileArgs {
    OSPfs* pfs;
    u16 company_code;
    u32 game_code;
    u8* game_name;
    u8* ext_name;
    s32* file_no;
    s32 out;
};

struct DeleteFileArgs {
    OSPfs* pfs;
    u16 company_code;
    u32 game_code;
    u8* game_name;
    u8* ext_name;
    s32 out;
};

struct ReadWriteFileArgs {
    OSPfs* pfs;
    s32 file_no;
    u8 flag;
    s32 offset;
    s32 nbytes;
    u8* data;
    s32 out;
};

struct RepairIdArgs {
    OSPfs* pfs;
    s32 out;
};

struct MotorArgs {
    OSPfs* pfs;
    s32 channel;
    s32 out;
};

struct NumFilesArgs {
    OSPfs* pfs;
    s32* max_files;
    s32* files_used;
    s32 out;
};

struct FileStateArgs {
    OSPfs* pfs;
    s32 file_no;
    OSPfsState* state;
    s32 out;
};

struct FreeBlocksArgs {
    OSPfs* pfs;
    s32* bytes_not_used;
    s32 out;
};

#endif
