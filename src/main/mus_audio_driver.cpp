#include "common.h"
#include "types/audio.h"
#include "src/main/mus_audio_driver.h"

void MusAudioDriver_SetScheduler(MusAudioDriver* self, void* arg) {
    self->sched = arg;
}

s32 MusAudioDriver_GetChannelCount(MusAudioDriver* self) {
    return self->config.channels;
}

s32 MusAudioDriver_IsPaused(MusAudioDriver* self) {
    return self->unk70;
}

// After the accessors: the compiler puts the local copy of GolFile's destructor (init's file) between
// them and the constructor.
#include "types/gol_stream.h"
#include "src/main/mus_music_bank.h"
#include "src/main/mus_sound_bank.h"
#include "src/main/rom_file.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

s32 gAudioThreadStarted = 0;
OSScMsg gAudioSyncReplyMsg = { 0 };
OSScMsg gAudioSyncRequestMsg = { 0x63 };
s32 gAudioDriverHeapId = -1;

static OSScClient gAudioScClient;
static OSMesgQueue gAudioThreadMQ;
static OSMesg gAudioThreadMsgBuf[16];
static OSMesgQueue gAudioSyncMQ;
static OSMesg gAudioSyncMsgBuf[1];
static OSThread gAudioThread;
static u8 gAudioThreadStack[0x400];

MusAudioDriver::MusAudioDriver() {
    MusAudioDriver_Clear(this);
}

MusAudioDriver::~MusAudioDriver() {
    this->shutdown();
}

void MusAudioDriver_Clear(MusAudioDriver* self) {
    memset(&self->config, 0, sizeof(self->config));
    self->heap = NULL;
    self->ptrbank = NULL;
    self->wbk = NULL;
    self->unk6C = 0;
    self->unk68 = 0;
    self->unk70 = 0;
    self->sched = NULL;
}

s32 MusAudioDriver::init(s32 channels) {
    GolFile file;
    s32 nread;
    s32 size;
    if (this->unk0 & 1) {
        this->shutdown();
    }
    if (file.open("genmidi.ptr", 2, 0)) {
        __assert("", 0, 0, 0);
    }
    Heap_PushId(gAudioDriverHeapId);
    this->ptrbank = new u8[file.getFileSize()];
    Heap_PopId();
    if (this->ptrbank == NULL) {
        __assert("", 0, 0, 0);
    }
    if (file.readAt(0, this->ptrbank, file.getFileSize(), &nread)) {
        __assert("", 0, 0, 0);
    }
    file.close();
    if (file.open("genmidi.wbk", 2, 0)) {
        __assert("", 0, 0, 0);
    }
    this->wbk = (u8*)RomFile_GetRomAddress(&file);
    file.close();
    Heap_PushId(gAudioDriverHeapId);
    size = gHeapPool.maxFree(gAudioDriverHeapId) - 0x1000;
    this->heap = new u8[size];
    Heap_PopId();
    if (this->heap == NULL) {
        __assert("", 0, 0, 0);
    }
    memset(this->heap, 0, size);
    this->config.control_flag = 0;
    if ((u32)(channels - 1) >= 0x14U) {
        channels = 0x14;
    }
    this->config.channels = channels;
    this->config.thread_priority = 0x32;
    this->config.heap_length = size;
    this->config.syn_output_rate = 0x7080;
    this->config.syn_updates = 0x100;
    this->config.syn_rsp_cmds = 0x1000;
    this->config.syn_retraceCount = 1;
    this->config.syn_num_dma_bufs = 0x24;
    this->config.syn_dma_buf_size = 0x800;
    this->config.control_flag = 0;
    this->config.fifo_length = 0x80;
    this->config.default_fxbank = NULL;
    this->config.sched = this->sched;
    this->config.heap = this->heap;
    this->config.ptr = this->ptrbank;
    this->config.wbk = this->wbk;
    if (MusInitialize(&this->config) <= 0) {
        return 0;
    }
    if (gAudioThreadStarted == 0) {
        memset(&gAudioScClient, 0, sizeof(gAudioScClient));
        osCreateMesgQueue(&gAudioThreadMQ, gAudioThreadMsgBuf, 0x10);
        osCreateMesgQueue(&gAudioSyncMQ, gAudioSyncMsgBuf, 1);
        osScAddClient((OSSched*)this->sched, &gAudioScClient, &gAudioThreadMQ);
        osCreateThread(&gAudioThread, 0x3D, (void (*)(void*))MusAudioDriver_ThreadMain, this, gAudioThreadStack, 0x28);
        osStartThread(&gAudioThread);
        gAudioThreadStarted = 1;
    }
    this->unk0 |= 1;
    return 1;
}

void MusAudioDriver::shutdown() {
    MusStop(3, 0);
    while (MusAsk(3) != 0) {
    }
    {
        MusMusicBank* node = this->unk68;
        while (node != NULL) {
            MusMusicBank* next = node->next;
            delete node;
            node = next;
        }
    }
    {
        MusSoundBank* node = this->unk6C;
        while (node != NULL) {
            MusSoundBank* next = node->next;
            delete node;
            node = next;
        }
    }
    if (this->heap != NULL) {
        delete[] this->heap;
    }
    if (this->ptrbank != NULL) {
        delete[] this->ptrbank;
    }
    MusAudioDriver_Clear(this);
    this->AudioDriver::shutdown();
}

MusMusicBank* MusAudioDriver::createMusicBank() {
    MusMusicBank* node;
    Heap_PushId(gMusicBankHeapId);
    node = new MusMusicBank();
    Heap_PopId();
    if (node == NULL) {
        __assert("", 0, 0, 0);
    }
    node->owner = this;
    node->next = this->unk68;
    this->unk68 = node;
    return node;
}

void MusAudioDriver::destroyMusicBank(MusMusicBank* bank) {
    if (bank == NULL || this->unk68 == NULL) {
        return;
    }
    MusMusicBank* node = bank;
    MusMusicBank* prev;
    MusMusicBank* cur;
    if (this->unk68 == node) {
        this->unk68 = node->next;
        delete node;
        return;
    }
    prev = this->unk68;
    cur = prev->next;
    while (1) {
        if (cur == NULL) {
            break;
        }
        if (cur == node) {
            prev->next = cur->next;
            delete cur;
            return;
        }
        prev = cur;
        cur = cur->next;
    }
}

MusSoundBank* MusAudioDriver::createSoundBank() {
    MusSoundBank* node;
    Heap_PushId(gSoundBankHeapId);
    node = new MusSoundBank();
    Heap_PopId();
    if (node == NULL) {
        __assert("", 0, 0, 0);
    }
    node->owner = this;
    node->next = this->unk6C;
    this->unk6C = node;
    return node;
}

void MusAudioDriver::destroySoundBank(MusSoundBank* bank) {
    if (bank == NULL || this->unk6C == NULL) {
        return;
    }
    MusSoundBank* node = bank;
    MusSoundBank* prev;
    MusSoundBank* cur;
    if (this->unk6C == node) {
        this->unk6C = node->next;
        delete node;
        return;
    }
    prev = this->unk6C;
    cur = prev->next;
    while (1) {
        if (cur == NULL) {
            break;
        }
        if (cur == node) {
            prev->next = cur->next;
            delete cur;
            return;
        }
        prev = cur;
        cur = cur->next;
    }
}

SoundListener* MusAudioDriver::createListener() {
    SoundListener* node;
    Heap_PushId(gSoundBankHeapId);
    node = new SoundListener();
    Heap_PopId();
    if (node == NULL) {
        __assert("", 0, 0, 0);
    }
    return node;
}

void MusAudioDriver::destroyListener(SoundListener* l) {
    if (l != NULL) {
        this->deactivateListener(l);
        if (this->removeListener(l)) {
            delete l;
        }
    }
}

void MusAudioDriver::pauseAll() {
    MusMusicBank* sv = this->unk68;
    this->unk70 = 1;
    while (sv != NULL) {
        sv->pauseSongs();
        sv = sv->next;
    }
    MusSoundBank* n2 = this->unk6C;
    while (n2 != NULL) {
        n2->pause();
        n2 = n2->next;
    }
}

void MusAudioDriver::resumeAll() {
    MusMusicBank* sv = this->unk68;
    this->unk70 = 0;
    while (sv != NULL) {
        sv->resumeSongs();
        sv = sv->next;
    }
    MusSoundBank* n2 = this->unk6C;
    while (n2 != NULL) {
        n2->resume();
        n2 = n2->next;
    }
}

void MusAudioDriver::update(s32) {
    MusSoundBank* node = this->unk6C;
    while (node != NULL) {
        node->update(this->unk8);
        node = node->next;
    }
}

// Waits for the audio thread: posts a sync message and blocks until the next retrace.
void MusAudioDriver::syncAudioThread() {
    osSendMesg(&gAudioThreadMQ, (OSMesg)&gAudioSyncRequestMsg, OS_MESG_BLOCK);
    osRecvMesg(&gAudioSyncMQ, NULL, OS_MESG_BLOCK);
}

void MusAudioDriver_SetHeapId(s32 arg0) {
    gAudioDriverHeapId = arg0;
}

void MusAudioDriver_ThreadMain(MusAudioDriver* arg) {
    OSScMsg* msg;
    s32 running = 0;
    while (1) {
        osRecvMesg(&gAudioThreadMQ, (OSMesg*)&msg, OS_MESG_BLOCK);
        switch (msg->type) {
            case OS_SC_RETRACE_MSG:
                if (running) {
                    osSendMesg(&gAudioSyncMQ, (OSMesg)&gAudioSyncReplyMsg, OS_MESG_BLOCK);
                    running = 0;
                }
                break;
            case OS_SC_PRE_NMI_MSG:
                MusStop(3, 0);
                break;
            case 0x63:
                running = 1;
                break;
        }
    }
}
