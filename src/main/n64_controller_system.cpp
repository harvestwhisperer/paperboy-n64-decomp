#include "common.h"
#include "types/n64_controller_system.h"
#include "src/main/n64_controller_system.h"

// OSContStatus::type of a controller, and the errno bits of a port without an answer.
#define CONT_STICK_TYPES (CONT_ABSOLUTE | CONT_JOYPORT)
#define CONT_FAILED (CONT_NO_RESPONSE_ERROR | CONT_OVERRUN_ERROR)

// The requests to the controller thread, by code: 7 queries the controllers, 10 to 23 are the Controller Pak and Rumble Pak
// calls. sContReplyMsg answers each.
static OSScMsg sContQueryMsg = { 7 };
static OSScMsg sContReplyMsg = { 0 };
static OSScMsg sPfsIsPlugMsg = { 10 };
static OSScMsg sPfsInitPakMsg = { 11 };
static OSScMsg sPfsAllocateFileMsg = { 12 };
static OSScMsg sPfsFindFileMsg = { 13 };
static OSScMsg sPfsDeleteFileMsg = { 14 };
static OSScMsg sPfsReadWriteFileMsg = { 15 };
static OSScMsg sPfsRepairIdMsg = { 16 };
static OSScMsg sMotorInitMsg = { 17 };
static OSScMsg sMotorStartMsg = { 18 };
static OSScMsg sMotorStopMsg = { 19 };
static OSScMsg sMotorForceStopMsg = { 23 };
static OSScMsg sPfsNumFilesMsg = { 20 };
static OSScMsg sPfsFileStateMsg = { 21 };
static OSScMsg sPfsFreeBlocksMsg = { 22 };

static s32 sContThreadStarted = 0;
static void (*sContReadCallback)(void) = NULL;

// The request queue (the scheduler's retrace messages arrive here too), the reply queue and the SI event queue.
static OSMesgQueue sContRequestMQ;
static OSMesg sContRequestMsgBuf[16];
static OSMesgQueue sContReplyMQ;
static OSMesg sContReplyMsgBuf[1];
static OSMesgQueue sContSiMQ;
static OSMesg sContSiMsgBuf[1];
static OSMesgQueue sContSpareMQ;
static OSMesg sContSpareMsgBuf[1];
static OSScClient sContScClient;

void N64ControllerSystem::setSched(OSSched* s) {
    this->sched = s;
}

void N64ControllerSystem::init() {
    memset(connected, 0, sizeof(connected));
    memset(pads, 0, sizeof(pads));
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
    osSendMesg(&sContRequestMQ, &sContQueryMsg, 1);
    osRecvMesg(&sContReplyMQ, NULL, 1);
}

void N64ControllerSystem::startThread() {
    memset(&sContScClient, 0, 8);
    osCreateMesgQueue(&sContRequestMQ, sContRequestMsgBuf, ARRAY_COUNT(sContRequestMsgBuf));
    osCreateMesgQueue(&sContReplyMQ, sContReplyMsgBuf, 1);
    osScAddClient(sched, &sContScClient, &sContRequestMQ);
    osCreateThread(&thread, 2, &ControllerSystem_ThreadMain, this, &stack[sizeof(stack)], 51);
    osStartThread(&thread);
    sContThreadStarted = 1;
}

s32 N64ControllerSystem::shutdown() {
    if (started == 0) {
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
    return status[i].type & CONT_ABSOLUTE;
}

s32 N64ControllerSystem::isAbsolute(s32 i) {
    return status[i].type & CONT_JOYPORT;
}

s32 N64ControllerSystem::pfsIsPlug(u8* bitpattern) {
    PlugArgs msg;
    msg.bitpattern = bitpattern;
    msgArgs = &msg;
    osSendMesg(&sContRequestMQ, &sPfsIsPlugMsg, 1);
    osRecvMesg(&sContReplyMQ, NULL, 1);
    msgArgs = NULL;
    return msg.out;
}

s32 N64ControllerSystem::pfsInitPak(OSPfs* pfs, s32 controller_no) {
    InitPakArgs msg;
    msg.pfs = pfs;
    msg.controller_no = controller_no;
    msgArgs = &msg;
    osSendMesg(&sContRequestMQ, &sPfsInitPakMsg, 1);
    osRecvMesg(&sContReplyMQ, NULL, 1);
    msgArgs = NULL;
    return msg.out;
}

s32 N64ControllerSystem::tryInitAccessory(OSPfs* pfs, s32 controller_no) {
    s32 v = pfsInitPak(pfs, controller_no);
    s32 pakResult = v;
    if (v == PFS_ERR_DEVICE) {
        v = motorInit(pfs, controller_no);
        if (v == pakResult) {
            return PFS_ERR_ID_FATAL;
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
    osSendMesg(&sContRequestMQ, &sPfsAllocateFileMsg, 1);
    osRecvMesg(&sContReplyMQ, NULL, 1);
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
    osSendMesg(&sContRequestMQ, &sPfsFindFileMsg, 1);
    osRecvMesg(&sContReplyMQ, NULL, 1);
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
    osSendMesg(&sContRequestMQ, &sPfsDeleteFileMsg, 1);
    osRecvMesg(&sContReplyMQ, NULL, 1);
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
    osSendMesg(&sContRequestMQ, &sPfsReadWriteFileMsg, 1);
    osRecvMesg(&sContReplyMQ, NULL, 1);
    msgArgs = NULL;
    return msg.out;
}

s32 N64ControllerSystem::pfsRepairId(OSPfs* pfs) {
    RepairIdArgs msg;
    msg.pfs = pfs;
    msgArgs = &msg;
    osSendMesg(&sContRequestMQ, &sPfsRepairIdMsg, 1);
    osRecvMesg(&sContReplyMQ, NULL, 1);
    msgArgs = NULL;
    return msg.out;
}

s32 N64ControllerSystem::motorInit(OSPfs* pfs, s32 channel) {
    MotorArgs msg;
    msg.pfs = pfs;
    msg.channel = channel;
    msgArgs = &msg;
    osSendMesg(&sContRequestMQ, &sMotorInitMsg, 1);
    osRecvMesg(&sContReplyMQ, NULL, 1);
    msgArgs = NULL;
    return msg.out;
}

s32 N64ControllerSystem::motorStart(OSPfs* pfs) {
    MotorArgs msg;
    msg.pfs = pfs;
    msgArgs = &msg;
    osSendMesg(&sContRequestMQ, &sMotorStartMsg, 1);
    osRecvMesg(&sContReplyMQ, NULL, 1);
    msgArgs = NULL;
    return msg.out;
}

s32 N64ControllerSystem::motorStop(OSPfs* pfs) {
    MotorArgs msg;
    msg.pfs = pfs;
    msgArgs = &msg;
    osSendMesg(&sContRequestMQ, &sMotorStopMsg, 1);
    osRecvMesg(&sContReplyMQ, NULL, 1);
    msgArgs = NULL;
    return msg.out;
}

s32 N64ControllerSystem::motorForceStop(OSPfs* pfs) {
    MotorArgs msg;
    msg.pfs = pfs;
    msgArgs = &msg;
    osSendMesg(&sContRequestMQ, &sMotorForceStopMsg, 1);
    osRecvMesg(&sContReplyMQ, NULL, 1);
    msgArgs = NULL;
    return msg.out;
}

s32 N64ControllerSystem::pfsNumFiles(OSPfs* pfs, s32* max_files, s32* files_used) {
    NumFilesArgs msg;
    msg.pfs = pfs;
    msg.max_files = max_files;
    msg.files_used = files_used;
    msgArgs = &msg;
    osSendMesg(&sContRequestMQ, &sPfsNumFilesMsg, 1);
    osRecvMesg(&sContReplyMQ, NULL, 1);
    msgArgs = NULL;
    return msg.out;
}

s32 N64ControllerSystem::pfsFileState(OSPfs* pfs, s32 file_no, OSPfsState* state) {
    FileStateArgs msg;
    msg.pfs = pfs;
    msg.file_no = file_no;
    msg.state = state;
    msgArgs = &msg;
    osSendMesg(&sContRequestMQ, &sPfsFileStateMsg, 1);
    osRecvMesg(&sContReplyMQ, NULL, 1);
    msgArgs = NULL;
    return msg.out;
}

s32 N64ControllerSystem::pfsFreeBlocks(OSPfs* pfs, s32* bytes_not_used) {
    FreeBlocksArgs msg;
    msg.pfs = pfs;
    msg.bytes_not_used = bytes_not_used;
    msgArgs = &msg;
    osSendMesg(&sContRequestMQ, &sPfsFreeBlocksMsg, 1);
    osRecvMesg(&sContReplyMQ, NULL, 1);
    msgArgs = NULL;
    return msg.out;
}

void ControllerSystem_SetReadCallback(void (*fn)(void)) {
    sContReadCallback = fn;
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
    started = 1;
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

    osCreateMesgQueue(&sContSpareMQ, sContSpareMsgBuf, 1);
    osCreateMesgQueue(&sContSiMQ, sContSiMsgBuf, 1);
    osSetEventMesg(5, &sContSiMQ, (OSMesg)1);
    osContInit(&sContSiMQ, &sp20, this_->status);

    while (1) {
        osRecvMesg(&sContRequestMQ, &sp24, OS_MESG_BLOCK);
        s16 type = *(s16*)sp24;
        switch (type) {
            case 1: {
                if (this_->started != 0) {
                    osContStartQuery(&sContSiMQ);
                    osRecvMesg(&sContSiMQ, NULL, OS_MESG_BLOCK);
                    osContGetQuery(this_->status);
                    this_->changeCount = 0;
                    for (i = 0; i < 4; i++) {
                        if ((this_->status[i].type & CONT_STICK_TYPES) && (this_->connected[i] != !(this_->status[i].errno & CONT_FAILED))) {
                            this_->changeCount++;
                        }
                    }
                    osContStartReadData(&sContSiMQ);
                    osRecvMesg(&sContSiMQ, NULL, OS_MESG_BLOCK);
                    osContGetReadData(this_->pads[this_->writeIdx]);
                    this_->pollReady = 1;
                    if (sContReadCallback != NULL) {
                        ((void (*)())sContReadCallback)();
                    }
                }
                break;
            }
            case 4: {
                for (i = 0; i < 4; i++) {
                    ControllerDevice* d = this_->entries[i];
                    if (d != NULL && d->rumblePakPresent != 0) {
                        osMotorInit(&sContSiMQ, &d->pfs, d->port);
                        osMotorStop(&d->pfs);
                        osMotorStop(&d->pfs);
                        osMotorStop(&d->pfs);
                    }
                }
                break;
            }
            case 7: {
                memset(this_->status, 0, sizeof(this_->status));
                osContStartQuery(&sContSiMQ);
                osRecvMesg(&sContSiMQ, NULL, OS_MESG_BLOCK);
                osContGetQuery(this_->status);
                this_->count = 0;
                for (i = 0; i < 4; i++) {
                    if (!(this_->status[i].type & CONT_STICK_TYPES)) {
                        this_->connected[i] = 0;
                    } else {
                        this_->connected[i] = (this_->status[i].errno & CONT_FAILED) == 0;
                        if (this_->connected[i]) {
                            this_->count++;
                        }
                    }
                }
                osSendMesg(&sContReplyMQ, &sContReplyMsg, OS_MESG_BLOCK);
                break;
            }
            case 10: {
                PlugArgs* args = (PlugArgs*)this_->msgArgs;
                args->out = osPfsIsPlug(&sContSiMQ, args->bitpattern);
                osSendMesg(&sContReplyMQ, &sContReplyMsg, OS_MESG_BLOCK);
                break;
            }
            case 11: {
                InitPakArgs* args = (InitPakArgs*)this_->msgArgs;
                args->out = osPfsInitPak(&sContSiMQ, args->pfs, args->controller_no);
                osSendMesg(&sContReplyMQ, &sContReplyMsg, OS_MESG_BLOCK);
                break;
            }
            case 12: {
                AllocateFileArgs* args = (AllocateFileArgs*)this_->msgArgs;
                args->out = osPfsAllocateFile(args->pfs, args->company_code, args->game_code, args->game_name, args->ext_name, args->length, args->file_no);
                osSendMesg(&sContReplyMQ, &sContReplyMsg, OS_MESG_BLOCK);
                break;
            }
            case 13: {
                FindFileArgs* args = (FindFileArgs*)this_->msgArgs;
                args->out = osPfsFindFile(args->pfs, args->company_code, args->game_code, args->game_name, args->ext_name, args->file_no);
                osSendMesg(&sContReplyMQ, &sContReplyMsg, OS_MESG_BLOCK);
                break;
            }
            case 14: {
                DeleteFileArgs* args = (DeleteFileArgs*)this_->msgArgs;
                args->out = osPfsDeleteFile(args->pfs, args->company_code, args->game_code, args->game_name, args->ext_name);
                osSendMesg(&sContReplyMQ, &sContReplyMsg, OS_MESG_BLOCK);
                break;
            }
            case 15: {
                ReadWriteFileArgs* args = (ReadWriteFileArgs*)this_->msgArgs;
                args->out = osPfsReadWriteFile(args->pfs, args->file_no, args->flag, args->offset, args->nbytes, args->data);
                osSendMesg(&sContReplyMQ, &sContReplyMsg, OS_MESG_BLOCK);
                break;
            }
            case 16: {
                RepairIdArgs* args = (RepairIdArgs*)this_->msgArgs;
                args->out = osPfsRepairId(args->pfs);
                osSendMesg(&sContReplyMQ, &sContReplyMsg, OS_MESG_BLOCK);
                break;
            }
            case 17: {
                MotorArgs* args = (MotorArgs*)this_->msgArgs;
                args->out = osMotorInit(&sContSiMQ, args->pfs, args->channel);
                osSendMesg(&sContReplyMQ, &sContReplyMsg, OS_MESG_BLOCK);
                break;
            }
            case 18: {
                MotorArgs* args = (MotorArgs*)this_->msgArgs;
                args->out = osMotorStart(args->pfs);
                osSendMesg(&sContReplyMQ, &sContReplyMsg, OS_MESG_BLOCK);
                break;
            }
            case 19: {
                MotorArgs* args = (MotorArgs*)this_->msgArgs;
                args->out = osMotorStop(args->pfs);
                osSendMesg(&sContReplyMQ, &sContReplyMsg, OS_MESG_BLOCK);
                break;
            }
            case 23: {
                MotorArgs* args = (MotorArgs*)this_->msgArgs;
                args->out = osMotorStop(args->pfs);
                args->out = osMotorStop(args->pfs);
                args->out = osMotorStop(args->pfs);
                osSendMesg(&sContReplyMQ, &sContReplyMsg, OS_MESG_BLOCK);
                break;
            }
            case 20: {
                NumFilesArgs* args = (NumFilesArgs*)this_->msgArgs;
                args->out = osPfsNumFiles(args->pfs, args->max_files, args->files_used);
                osSendMesg(&sContReplyMQ, &sContReplyMsg, OS_MESG_BLOCK);
                break;
            }
            case 21: {
                FileStateArgs* args = (FileStateArgs*)this_->msgArgs;
                args->out = osPfsFileState(args->pfs, args->file_no, args->state);
                osSendMesg(&sContReplyMQ, &sContReplyMsg, OS_MESG_BLOCK);
                break;
            }
            case 22: {
                FreeBlocksArgs* args = (FreeBlocksArgs*)this_->msgArgs;
                args->out = osPfsFreeBlocks(args->pfs, args->bytes_not_used);
                osSendMesg(&sContReplyMQ, &sContReplyMsg, OS_MESG_BLOCK);
                break;
            }
        }
    }
}
