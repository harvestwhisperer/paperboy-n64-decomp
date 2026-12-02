#include "common.h"
#include "types/audio.h"
#include "types/gol_stream.h"
#include "src/main/tu_3DE40.h"
#include "src/main/tu_3F820.h"
#include "src/main/tu_49630.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_7FE0.h"

// The file size through a pointer, as an inline accessor reads it.
static inline u32 sizeOf(RomFile* f) {
    return f->fileSize;
}

// The largest free block of a heap, through the pool pointer.
static inline u32 maxFree(HeapPool* pool, s32 id) {
    return pool->heaps[id].maxFreeBlockSize();
}

#ifdef NON_MATCHING
s32 Unk_80003E38::vfunc1(s32 channels) {  // differs: four config loads are scheduled after two more stores
    Unk_80000AE0 file;
    s32 nread;
    s32 size;
    if (this->unk0 & 1) {
        this->vfunc2();
    }
    if (file.open("genmidi.ptr", 2, 0)) {
        __assert(D_80003D9C, 0, 0, 0);
    }
    func_8004B3BC(D_80074114);
    this->ptrbank = new u8[sizeOf(&file)];
    func_8004B390();
    if (this->ptrbank == NULL) {
        __assert(D_80003D9C, 0, 0, 0);
    }
    if (file.readAt(0, this->ptrbank, sizeOf(&file), &nread)) {
        __assert(D_80003D9C, 0, 0, 0);
    }
    file.close();
    if (file.open("genmidi.wbk", 2, 0)) {
        __assert(D_80003D9C, 0, 0, 0);
    }
    this->wbk = (u8*)func_80048D60(&file);
    file.close();
    func_8004B3BC(D_80074114);
    size = maxFree(&D_800768F0, D_80074114) - 0x1000;
    this->heap = new u8[size];
    func_8004B390();
    if (this->heap == NULL) {
        __assert(D_80003D9C, 0, 0, 0);
    }
    memset(this->heap, 0, size);
    this->config.control_flag = 0;
    if ((u32)(channels - 1) >= 0x14U) {
        channels = 0x14;
    }
    this->config.thread_priority = 0x32;
    this->config.syn_output_rate = 0x7080;
    this->config.syn_updates = 0x100;
    this->config.syn_rsp_cmds = 0x1000;
    this->config.syn_num_dma_bufs = 0x24;
    this->config.syn_dma_buf_size = 0x800;
    this->config.channels = channels;
    this->config.heap_length = size;
    this->config.syn_retraceCount = 1;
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
    if (D_800740D0 == 0) {
        memset(D_800AE130, 0, 8);
        osCreateMesgQueue(&D_800AE140, D_800AE160, 0x10);
        osCreateMesgQueue(&D_800AE1A0, D_800AE1B8, 1);
        osScAddClient((OSSched*)this->sched, (OSScClient*)D_800AE130, &D_800AE140);
        osCreateThread(&D_800AE1C0, 0x3D, (void (*)(void*))func_8003D6AC, this, D_800AE370, 0x28);
        osStartThread(&D_800AE1C0);
        D_800740D0 = 1;
    }
    this->unk0 |= 1;
    return 1;
}
#else
INCLUDE_ASM("src/main/tu_3DE40", func_8003D240);
#endif

void Unk_80003E38::vfunc2() {
    MusStop(3, 0);
    while (MusAsk(3) != 0) {
    }
    {
        Unk_80003EC0* node = this->unk68;
        while (node != NULL) {
            Unk_80003EC0* next = node->next;
            delete node;
            node = next;
        }
    }
    {
        Unk_80004100* node = this->unk6C;
        while (node != NULL) {
            Unk_80004100* next = node->next;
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
    memset(&this->config, 0, sizeof(this->config));
    this->heap = NULL;
    this->ptrbank = NULL;
    this->wbk = NULL;
    this->unk6C = 0;
    this->unk68 = 0;
    this->unk70 = 0;
    this->sched = NULL;
    this->Unk_80003BF8::vfunc2();
}

void func_8003D6AC(Unk_80003E38* arg) {
    OSScMsg* msg;
    s32 running = 0;
    while (1) {
        osRecvMesg(&D_800AE140, (OSMesg*)&msg, OS_MESG_BLOCK);
        switch (msg->type) {
            case OS_SC_RETRACE_MSG:
                if (running) {
                    osSendMesg(&D_800AE1A0, (OSMesg)&D_800740D4, OS_MESG_BLOCK);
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

void func_8003D76C(s32 arg0) {
    D_80074114 = arg0;
}

// Waits for the audio thread: posts a sync message and blocks until the next retrace.
void Unk_80003E38::func_8003D778() {
    osSendMesg(&D_800AE140, (OSMesg)&D_800740F4, OS_MESG_BLOCK);
    osRecvMesg(&D_800AE1A0, NULL, OS_MESG_BLOCK);
}

void Unk_80003E38::vfunc13() {
    Unk_80004100* node = this->unk6C;
    while (node != NULL) {
        node->func_8003F388(this->unk8);
        node = node->next;
    }
}

void Unk_80003E38::vfunc4() {
    Unk_80003EC0* sv = this->unk68;
    this->unk70 = 0;
    while (sv != NULL) {
        sv->func_8003DE48();
        sv = sv->next;
    }
    Unk_80004100* n2 = this->unk6C;
    while (n2 != NULL) {
        n2->func_8003F5E0();
        n2 = n2->next;
    }
}

void Unk_80003E38::vfunc3() {
    Unk_80003EC0* sv = this->unk68;
    this->unk70 = 1;
    while (sv != NULL) {
        sv->func_8003DE90();
        sv = sv->next;
    }
    Unk_80004100* n2 = this->unk6C;
    while (n2 != NULL) {
        n2->func_8003F4AC();
        n2 = n2->next;
    }
}

void Unk_80003E38::vfunc10(Unk_8003C700* l) {
    if (l != NULL) {
        this->vfunc12(l);
        if (this->func_8003C804(l)) {
            delete l;
        }
    }
}

INCLUDE_RODATA("src/main/tu_3DE40", D_80003D9C);

INCLUDE_RODATA("src/main/tu_3DE40", D_80003DA0);

INCLUDE_RODATA("src/main/tu_3DE40", D_80003DB0);

Unk_8003C700* Unk_80003E38::vfunc9() {
    Unk_8003C700* node;
    func_8004B3BC(D_80074140);
    node = new Unk_8003C700();
    func_8004B390();
    if (node == NULL) {
        __assert(D_80003D9C, 0, 0, 0);
    }
    return node;
}

#ifdef NON_MATCHING
void Unk_80003E38::vfunc8(Unk_80004100* node) {  // differs: the node argument is copied to $a2 before the first test, not after the head load
    Unk_80004100* prev;
    Unk_80004100* cur;
    if (node != NULL && this->unk6C != NULL) {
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
}
#else
INCLUDE_ASM("src/main/tu_3DE40", func_8003D99C);
#endif

Unk_80004100* Unk_80003E38::vfunc7() {
    Unk_80004100* node;
    func_8004B3BC(D_80074140);
    node = new Unk_80004100();
    func_8004B390();
    if (node == NULL) {
        __assert(D_80003D9C, 0, 0, 0);
    }
    node->owner = this;
    node->next = this->unk6C;
    this->unk6C = node;
    return node;
}

#ifdef NON_MATCHING
void Unk_80003E38::vfunc6(Unk_80003EC0* node) {  // differs: the node argument is copied to $a2 before the first test, not after the head load
    Unk_80003EC0* prev;
    Unk_80003EC0* cur;
    if (node != NULL && this->unk68 != NULL) {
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
}
#else
INCLUDE_ASM("src/main/tu_3DE40", func_8003DAB8);
#endif

Unk_80003EC0* Unk_80003E38::vfunc5() {
    Unk_80003EC0* node;
    func_8004B3BC(D_80074120);
    node = new Unk_80003EC0();
    func_8004B390();
    if (node == NULL) {
        __assert(D_80003D9C, 0, 0, 0);
    }
    node->owner = this;
    node->next = this->unk68;
    this->unk68 = node;
    return node;
}

void func_8003DBD4(Unk_80003E38* self) {
    memset(&self->config, 0, sizeof(self->config));
    self->heap = NULL;
    self->ptrbank = NULL;
    self->wbk = NULL;
    self->unk6C = 0;
    self->unk68 = 0;
    self->unk70 = 0;
    self->sched = NULL;
}

Unk_80003E38::~Unk_80003E38() {
    this->vfunc2();
}

Unk_80003E38::Unk_80003E38() {
    func_8003DBD4(this);
}

INCLUDE_ASM("src/main/tu_3DE40", func_8003DCA4);

s32 func_8003DCC0(Unk_80003E38* self) {
    return self->unk70;
}

s32 func_8003DCCC(Unk_80003E38* self) {
    return self->config.channels;
}

void func_8003DCD8(Unk_80003E38* self, void* arg) {
    self->sched = arg;
}
