#include "common.h"
#include "types/n64_controller_system.h"
#include "src/main/n64_controller_system.h"

// The requests to the controller thread, by code: 7 queries the controllers, 10 to 23 are the Controller Pak and Rumble Pak
// calls. gContReplyMsg answers each.
static OSScMsg gContQueryMsg = { 7 };
static OSScMsg gContReplyMsg = { 0 };
static OSScMsg gPfsIsPlugMsg = { 10 };
static OSScMsg gPfsInitPakMsg = { 11 };
static OSScMsg gPfsAllocateFileMsg = { 12 };
static OSScMsg gPfsFindFileMsg = { 13 };
static OSScMsg gPfsDeleteFileMsg = { 14 };
static OSScMsg gPfsReadWriteFileMsg = { 15 };
static OSScMsg gPfsRepairIdMsg = { 16 };
static OSScMsg gMotorInitMsg = { 17 };
static OSScMsg gMotorStartMsg = { 18 };
static OSScMsg gMotorStopMsg = { 19 };
static OSScMsg gMotorForceStopMsg = { 23 };
static OSScMsg gPfsNumFilesMsg = { 20 };
static OSScMsg gPfsFileStateMsg = { 21 };
static OSScMsg gPfsFreeBlocksMsg = { 22 };

static s32 gContThreadStarted = 0;
static void (*gContReadCallback)(void) = NULL;

// The request queue (the scheduler's retrace messages arrive here too), the reply queue and the SI event queue.
static OSMesgQueue gContRequestMQ;
static OSMesg gContRequestMsgBuf[16];
static OSMesgQueue gContReplyMQ;
static OSMesg gContReplyMsgBuf[1];
static OSMesgQueue gContSiMQ;
static OSMesg gContSiMsgBuf[1];
static OSMesgQueue gContSpareMQ;
static OSMesg gContSpareMsgBuf[1];
static OSScClient gContScClient;

void N64ControllerSystem::setSched(OSSched* s) {
    this->sched = s;
}

void N64ControllerSystem::init() {
    memset(connected, 0, 0x10);
    memset(pads, 0, 0x30);
    pollReady = 0;
    readIdx = 0;
    writeIdx = 1;
    changeCount = 0;
    InputManager::init();
}

N64ControllerSystem::N64ControllerSystem() {
    init();
}

N64ControllerSystem::~N64ControllerSystem() {
    shutdown();
}

void N64ControllerSystem::refresh() {
    osSendMesg(&gContRequestMQ, &gContQueryMsg, 1);
    osRecvMesg(&gContReplyMQ, NULL, 1);
}

void N64ControllerSystem::startThread() {
    memset(&gContScClient, 0, 8);
    osCreateMesgQueue(&gContRequestMQ, gContRequestMsgBuf, 0x10);
    osCreateMesgQueue(&gContReplyMQ, gContReplyMsgBuf, 1);
    osScAddClient(sched, &gContScClient, &gContRequestMQ);
    osCreateThread(&thread, 2, &ControllerSystem_ThreadMain, this, &stack[sizeof(stack)], 0x33);
    osStartThread(&thread);
    gContThreadStarted = 1;
}

s32 N64ControllerSystem::shutdown() {
    if (unk28 == 0) {
        return 1;
    }
    s32 i = 0;
    do {
        if (entries[i] != NULL) {
            entries[i]->disconnect();
            entries[i] = NULL;
        }
        i++;
    } while (i < 4);
    osStopThread(&thread);
    init();
    return 1;
}

// True for a device bound to a port.
static inline u32 enabledOf(InputDevice* d) {
    return d->enabled;
}

s32 N64ControllerSystem::poll(s32 arg1) {
    s32 result = 0;
    s32 i;
    if (pollReady == 0) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (enabledOf(&devices[i])) {
            ControllerDevice* device = &devices[i];
            device->pad = &pads[readIdx][i];
            s32 r = device->update(arg1);
            if (r != 0) {
                result = r;
            }
        }
    }
    if (result == 0 && changeCount != 0) {
        result = 1;
    }
    s32 t = writeIdx;
    pollReady = 0;
    readIdx = t;
    writeIdx = (t == 0);
    return result;
}

s32 N64ControllerSystem::getChangeCount() {
    return changeCount;
}

s32 N64ControllerSystem::isJoyport(s32 i) {
    return status[i].type & 1;
}

s32 N64ControllerSystem::isAbsolute(s32 i) {
    return status[i].type & 4;
}

s32 N64ControllerSystem::pfsIsPlug(u8* bitpattern) {
    PlugArgs msg;
    msg.bitpattern = bitpattern;
    msgArgs = &msg;
    osSendMesg(&gContRequestMQ, &gPfsIsPlugMsg, 1);
    osRecvMesg(&gContReplyMQ, NULL, 1);
    msgArgs = NULL;
    return msg.out;
}

s32 N64ControllerSystem::pfsInitPak(OSPfs* pfs, s32 controller_no) {
    InitPakArgs msg;
    msg.pfs = pfs;
    msg.controller_no = controller_no;
    msgArgs = &msg;
    osSendMesg(&gContRequestMQ, &gPfsInitPakMsg, 1);
    osRecvMesg(&gContReplyMQ, NULL, 1);
    msgArgs = NULL;
    return msg.out;
}

s32 N64ControllerSystem::tryInitAccessory(OSPfs* pfs, s32 controller_no) {
    s32 v = pfsInitPak(pfs, controller_no);
    s32 pakResult = v;
    if (v == 0xB) {
        v = motorInit(pfs, controller_no);
        if (v == pakResult) {
            return 0xA;
        }
    }
    return v;
}

s32 N64ControllerSystem::pfsAllocateFile(OSPfs* pfs, u16 cc, u32 gc, u8* gn, u8* en, s32 length, s32* file_no) {
    AllocateFileArgs msg;
    msg.pfs = pfs;
    msg.company_code = cc;
    msg.game_code = gc;
    msg.game_name = gn;
    msg.ext_name = en;
    msg.length = length;
    msg.file_no = file_no;
    msgArgs = &msg;
    osSendMesg(&gContRequestMQ, &gPfsAllocateFileMsg, 1);
    osRecvMesg(&gContReplyMQ, NULL, 1);
    msgArgs = NULL;
    return msg.out;
}

s32 N64ControllerSystem::pfsFindFile(OSPfs* pfs, u16 cc, u32 gc, u8* gn, u8* en, s32* file_no) {
    FindFileArgs msg;
    msg.pfs = pfs;
    msg.company_code = cc;
    msg.game_code = gc;
    msg.game_name = gn;
    msg.ext_name = en;
    msg.file_no = file_no;
    msgArgs = &msg;
    osSendMesg(&gContRequestMQ, &gPfsFindFileMsg, 1);
    osRecvMesg(&gContReplyMQ, NULL, 1);
    msgArgs = NULL;
    return msg.out;
}

s32 N64ControllerSystem::pfsDeleteFile(OSPfs* pfs, u16 cc, u32 gc, u8* gn, u8* en) {
    DeleteFileArgs msg;
    msg.pfs = pfs;
    msg.company_code = cc;
    msg.game_code = gc;
    msg.game_name = gn;
    msg.ext_name = en;
    msgArgs = &msg;
    osSendMesg(&gContRequestMQ, &gPfsDeleteFileMsg, 1);
    osRecvMesg(&gContReplyMQ, NULL, 1);
    msgArgs = NULL;
    return msg.out;
}

s32 N64ControllerSystem::pfsReadWriteFile(OSPfs* pfs, s32 file_no, u8 flag, s32 offset, s32 nbytes, u8* data) {
    ReadWriteFileArgs msg;
    msg.pfs = pfs;
    msg.file_no = file_no;
    msg.flag = flag;
    msg.offset = offset;
    msg.nbytes = nbytes;
    msg.data = data;
    msgArgs = &msg;
    osSendMesg(&gContRequestMQ, &gPfsReadWriteFileMsg, 1);
    osRecvMesg(&gContReplyMQ, NULL, 1);
    msgArgs = NULL;
    return msg.out;
}

s32 N64ControllerSystem::pfsRepairId(OSPfs* pfs) {
    RepairIdArgs msg;
    msg.pfs = pfs;
    msgArgs = &msg;
    osSendMesg(&gContRequestMQ, &gPfsRepairIdMsg, 1);
    osRecvMesg(&gContReplyMQ, NULL, 1);
    msgArgs = NULL;
    return msg.out;
}

s32 N64ControllerSystem::motorInit(OSPfs* pfs, s32 channel) {
    MotorArgs msg;
    msg.pfs = pfs;
    msg.channel = channel;
    msgArgs = &msg;
    osSendMesg(&gContRequestMQ, &gMotorInitMsg, 1);
    osRecvMesg(&gContReplyMQ, NULL, 1);
    msgArgs = NULL;
    return msg.out;
}

s32 N64ControllerSystem::motorStart(OSPfs* pfs) {
    MotorArgs msg;
    msg.pfs = pfs;
    msgArgs = &msg;
    osSendMesg(&gContRequestMQ, &gMotorStartMsg, 1);
    osRecvMesg(&gContReplyMQ, NULL, 1);
    msgArgs = NULL;
    return msg.out;
}

s32 N64ControllerSystem::motorStop(OSPfs* pfs) {
    MotorArgs msg;
    msg.pfs = pfs;
    msgArgs = &msg;
    osSendMesg(&gContRequestMQ, &gMotorStopMsg, 1);
    osRecvMesg(&gContReplyMQ, NULL, 1);
    msgArgs = NULL;
    return msg.out;
}

s32 N64ControllerSystem::motorForceStop(OSPfs* pfs) {
    MotorArgs msg;
    msg.pfs = pfs;
    msgArgs = &msg;
    osSendMesg(&gContRequestMQ, &gMotorForceStopMsg, 1);
    osRecvMesg(&gContReplyMQ, NULL, 1);
    msgArgs = NULL;
    return msg.out;
}

s32 N64ControllerSystem::pfsNumFiles(OSPfs* pfs, s32* max_files, s32* files_used) {
    NumFilesArgs msg;
    msg.pfs = pfs;
    msg.max_files = max_files;
    msg.files_used = files_used;
    msgArgs = &msg;
    osSendMesg(&gContRequestMQ, &gPfsNumFilesMsg, 1);
    osRecvMesg(&gContReplyMQ, NULL, 1);
    msgArgs = NULL;
    return msg.out;
}

s32 N64ControllerSystem::pfsFileState(OSPfs* pfs, s32 file_no, OSPfsState* state) {
    FileStateArgs msg;
    msg.pfs = pfs;
    msg.file_no = file_no;
    msg.state = state;
    msgArgs = &msg;
    osSendMesg(&gContRequestMQ, &gPfsFileStateMsg, 1);
    osRecvMesg(&gContReplyMQ, NULL, 1);
    msgArgs = NULL;
    return msg.out;
}

s32 N64ControllerSystem::pfsFreeBlocks(OSPfs* pfs, s32* bytes_not_used) {
    FreeBlocksArgs msg;
    msg.pfs = pfs;
    msg.bytes_not_used = bytes_not_used;
    msgArgs = &msg;
    osSendMesg(&gContRequestMQ, &gPfsFreeBlocksMsg, 1);
    osRecvMesg(&gContReplyMQ, NULL, 1);
    msgArgs = NULL;
    return msg.out;
}

void ControllerSystem_SetReadCallback(void (*fn)(void)) {
    gContReadCallback = fn;
}

ControllerDevice* N64ControllerSystem::findByPort(s32 i) {
    return &devices[i];
}

ControllerDevice* N64ControllerSystem::findOrDefault(s32 i) {
    return &devices[i];
}

void N64ControllerSystem::start() {
    shutdown();
    startThread();
    refresh();
    s32 idx = 0;
    for (s32 i = 0; i < 4; i++) {
        if (connected[i]) {
            devices[i].bind(this, i);
            entries[idx++] = &devices[i];
        }
    }
    unk28 = 1;
}

s32 N64ControllerSystem::restart() {
    for (s32 i = 0; i < 4; i++) {
        if (entries[i] != NULL) {
            entries[i]->disconnect();
            entries[i] = NULL;
        }
    }
    memset(connected, 0, sizeof(connected));
    changeCount = 0;
    refresh();
    s32 idx = 0;
    for (s32 i = 0; i < 4; i++) {
        if (connected[i]) {
            devices[i].bind(this, i);
            entries[idx++] = &devices[i];
        }
    }
    return 1;
}

void ControllerSystem_ThreadMain(void* arg) {
    N64ControllerSystem* this_ = (N64ControllerSystem*)arg;
    OSMesg sp24;
    u8 sp20;
    s32 i;

    osCreateMesgQueue(&gContSpareMQ, gContSpareMsgBuf, 1);
    osCreateMesgQueue(&gContSiMQ, gContSiMsgBuf, 1);
    osSetEventMesg(5, &gContSiMQ, (OSMesg)1);
    osContInit(&gContSiMQ, &sp20, this_->status);

    while (1) {
        osRecvMesg(&gContRequestMQ, &sp24, OS_MESG_BLOCK);
        s16 type = *(s16*)sp24;
        switch (type) {
            case 1: {
                if (this_->unk28 != 0) {
                    osContStartQuery(&gContSiMQ);
                    osRecvMesg(&gContSiMQ, NULL, OS_MESG_BLOCK);
                    osContGetQuery(this_->status);
                    this_->changeCount = 0;
                    for (i = 0; i < 4; i++) {
                        if ((this_->status[i].type & 5) && (this_->connected[i] != !(this_->status[i].errno & 0xC))) {
                            this_->changeCount++;
                        }
                    }
                    osContStartReadData(&gContSiMQ);
                    osRecvMesg(&gContSiMQ, NULL, OS_MESG_BLOCK);
                    osContGetReadData(this_->pads[this_->writeIdx]);
                    this_->pollReady = 1;
                    if (gContReadCallback != NULL) {
                        ((void (*)())gContReadCallback)();
                    }
                }
                break;
            }
            case 4: {
                for (i = 0; i < 4; i++) {
                    ControllerDevice* d = this_->entries[i];
                    if (d != NULL && d->pakPresent != 0) {
                        osMotorInit(&gContSiMQ, &d->pfs, d->port);
                        osMotorStop(&d->pfs);
                        osMotorStop(&d->pfs);
                        osMotorStop(&d->pfs);
                    }
                }
                break;
            }
            case 7: {
                memset(this_->status, 0, sizeof(this_->status));
                osContStartQuery(&gContSiMQ);
                osRecvMesg(&gContSiMQ, NULL, OS_MESG_BLOCK);
                osContGetQuery(this_->status);
                this_->count = 0;
                for (i = 0; i < 4; i++) {
                    if (!(this_->status[i].type & 5)) {
                        this_->connected[i] = 0;
                    } else {
                        this_->connected[i] = (this_->status[i].errno & 0xC) == 0;
                        if (this_->connected[i]) {
                            this_->count++;
                        }
                    }
                }
                osSendMesg(&gContReplyMQ, &gContReplyMsg, OS_MESG_BLOCK);
                break;
            }
            case 10: {
                PlugArgs* args = (PlugArgs*)this_->msgArgs;
                args->out = osPfsIsPlug(&gContSiMQ, args->bitpattern);
                osSendMesg(&gContReplyMQ, &gContReplyMsg, OS_MESG_BLOCK);
                break;
            }
            case 11: {
                InitPakArgs* args = (InitPakArgs*)this_->msgArgs;
                args->out = osPfsInitPak(&gContSiMQ, args->pfs, args->controller_no);
                osSendMesg(&gContReplyMQ, &gContReplyMsg, OS_MESG_BLOCK);
                break;
            }
            case 12: {
                AllocateFileArgs* args = (AllocateFileArgs*)this_->msgArgs;
                args->out = osPfsAllocateFile(args->pfs, args->company_code, args->game_code, args->game_name, args->ext_name, args->length, args->file_no);
                osSendMesg(&gContReplyMQ, &gContReplyMsg, OS_MESG_BLOCK);
                break;
            }
            case 13: {
                FindFileArgs* args = (FindFileArgs*)this_->msgArgs;
                args->out = osPfsFindFile(args->pfs, args->company_code, args->game_code, args->game_name, args->ext_name, args->file_no);
                osSendMesg(&gContReplyMQ, &gContReplyMsg, OS_MESG_BLOCK);
                break;
            }
            case 14: {
                DeleteFileArgs* args = (DeleteFileArgs*)this_->msgArgs;
                args->out = osPfsDeleteFile(args->pfs, args->company_code, args->game_code, args->game_name, args->ext_name);
                osSendMesg(&gContReplyMQ, &gContReplyMsg, OS_MESG_BLOCK);
                break;
            }
            case 15: {
                ReadWriteFileArgs* args = (ReadWriteFileArgs*)this_->msgArgs;
                args->out = osPfsReadWriteFile(args->pfs, args->file_no, args->flag, args->offset, args->nbytes, args->data);
                osSendMesg(&gContReplyMQ, &gContReplyMsg, OS_MESG_BLOCK);
                break;
            }
            case 16: {
                RepairIdArgs* args = (RepairIdArgs*)this_->msgArgs;
                args->out = osPfsRepairId(args->pfs);
                osSendMesg(&gContReplyMQ, &gContReplyMsg, OS_MESG_BLOCK);
                break;
            }
            case 17: {
                MotorArgs* args = (MotorArgs*)this_->msgArgs;
                args->out = osMotorInit(&gContSiMQ, args->pfs, args->channel);
                osSendMesg(&gContReplyMQ, &gContReplyMsg, OS_MESG_BLOCK);
                break;
            }
            case 18: {
                MotorArgs* args = (MotorArgs*)this_->msgArgs;
                args->out = osMotorStart(args->pfs);
                osSendMesg(&gContReplyMQ, &gContReplyMsg, OS_MESG_BLOCK);
                break;
            }
            case 19: {
                MotorArgs* args = (MotorArgs*)this_->msgArgs;
                args->out = osMotorStop(args->pfs);
                osSendMesg(&gContReplyMQ, &gContReplyMsg, OS_MESG_BLOCK);
                break;
            }
            case 23: {
                MotorArgs* args = (MotorArgs*)this_->msgArgs;
                args->out = osMotorStop(args->pfs);
                args->out = osMotorStop(args->pfs);
                args->out = osMotorStop(args->pfs);
                osSendMesg(&gContReplyMQ, &gContReplyMsg, OS_MESG_BLOCK);
                break;
            }
            case 20: {
                NumFilesArgs* args = (NumFilesArgs*)this_->msgArgs;
                args->out = osPfsNumFiles(args->pfs, args->max_files, args->files_used);
                osSendMesg(&gContReplyMQ, &gContReplyMsg, OS_MESG_BLOCK);
                break;
            }
            case 21: {
                FileStateArgs* args = (FileStateArgs*)this_->msgArgs;
                args->out = osPfsFileState(args->pfs, args->file_no, args->state);
                osSendMesg(&gContReplyMQ, &gContReplyMsg, OS_MESG_BLOCK);
                break;
            }
            case 22: {
                FreeBlocksArgs* args = (FreeBlocksArgs*)this_->msgArgs;
                args->out = osPfsFreeBlocks(args->pfs, args->bytes_not_used);
                osSendMesg(&gContReplyMQ, &gContReplyMsg, OS_MESG_BLOCK);
                break;
            }
        }
    }
}
