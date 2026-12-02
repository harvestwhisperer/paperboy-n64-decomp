#include "common.h"
#include "types/audio.h"
#include "types/gol_stream.h"
#include "src/main/tu_3F820.h"
#include "src/main/tu_49630.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_7FE0.h"

s32 D_80074140 = -1;

// Inline copies of accessors whose out-of-line bodies are in tu_40790 and tu_3F580
// (func_8004008C, func_80040098, func_8003EBE8, func_8003EBF4, func_8003EB78, func_8003EB94,
// func_8003EBB0; tu_3D640: func_8003D1A8, func_8003D12C, func_8003D1EC).
static inline s32 inUse(Unk_800041F0* v) {
    return v->flags & 1;
}

static inline s32 inUse(Unk_80004090* s) {
    return s->voice.flags & 1;
}

static inline void resume(Unk_80004090* s) {
    s->voice.func_8003FB9C();
}

static inline void pause(Unk_80004090* s) {
    s->voice.func_8003FBD8();
}

static inline void setBank(Unk_800041F0* v, Unk_80004100* bank) {
    v->bank = bank;
}

static inline void setBank(Unk_80004090* s, Unk_80004100* bank) {
    s->bank = bank;
    s->voice.bank = bank;
}

static inline void setPos(Unk_80003CE8* s, Vec3f* pos) {
    s->pos = *pos;
}

static inline void setDistances(Unk_80003CE8* s, f32 minDist, f32 maxDist) {
    s->minDist2 = minDist * minDist;
    s->maxDist2 = maxDist * maxDist;
}

static inline void setPitch(Unk_80003CE8* s, f32 pitch) {
    s->pitch = pitch;
}

static inline void poll(Unk_80004090* s) {
    s->voice.func_8003FC3C();
}

// The file size through a pointer, as an inline accessor reads it.
static inline u32 sizeOf(RomFile* f) {
    return f->fileSize;
}

// Loads `<name>.ptr`, `<name>.bfx` and `<name>.wbk` (pointer, effect and wave banks) and sets
// them up in libmus.
void Unk_80004100::vfunc1(const char* name) {
    Unk_80000AE0 file;
    s32 nread;
    u32 len = strlen(name);
    char* path = new char[len + 5];
    char* ext;

    if (path == NULL) {
        __assert("", 0, 0, 0);
    }
    memcpy(path, name, len);
    ext = path + len;
    memcpy(ext, ".ptr", 4);
    ext[4] = '\0';
    if (file.open(path, 2, 0)) {
        __assert("", 0, 0, 0);
    }
    func_8004B3BC(D_80074140);
    this->ptrBank = new u8[sizeOf(&file)];
    func_8004B390();
    if (this->ptrBank == NULL) {
        __assert("", 0, 0, 0);
    }
    if (file.readAt(0, this->ptrBank, sizeOf(&file), &nread)) {
        __assert("", 0, 0, 0);
    }
    file.close();
    this->numEffects = *(s32*)(this->ptrBank + 0x20);
    memcpy(ext, ".bfx", 4);
    if (file.open(path, 2, 0)) {
        __assert("", 0, 0, 0);
    }
    func_8004B3BC(D_80074140);
    this->fxBank = new u8[sizeOf(&file)];
    func_8004B390();
    if (this->fxBank == NULL) {
        __assert("", 0, 0, 0);
    }
    if (file.readAt(0, this->fxBank, sizeOf(&file), &nread)) {
        __assert("", 0, 0, 0);
    }
    file.close();
    memcpy(ext, ".wbk", 4);
    if (file.open(path, 2, 0)) {
        __assert("", 0, 0, 0);
    }
    this->waveBank = (u8*)func_80048D60(&file);
    file.close();
    if (path != NULL) {
        delete[] path;
    }
    MusPtrBankInitialize(this->ptrBank, this->waveBank);
    MusFxBankInitialize(this->fxBank);
    MusFxBankSetPtrBank(this->fxBank, this->ptrBank);
    this->numEffects = MusFxBankNumberOfEffects(this->fxBank);
}

// Stops and frees every voice and positioned sound, then the banks.
void Unk_80004100::vfunc2() {
    u32 i;
    {
        Unk_80004090* src = this->sources;
        while (src != NULL) {
            Unk_80004090* next = src->next;
            src->func_8003EA5C();
            delete src;
            src = next;
        }
    }
    {
        Unk_800041F0* v = this->voices;
        while (v != NULL) {
            Unk_800041F0* next = v->next;
            v->func_8003FF80();
            delete v;
            v = next;
        }
    }
    for (i = 0; i < 48; i++) {
        if (inUse(&this->voicePool[i])) {
            this->voicePool[i].func_8003FF80();
        }
    }
    for (i = 0; i < 48; i++) {
        if (inUse(&this->sourcePool[i])) {
            this->sourcePool[i].func_8003EA5C();
        }
    }
    if (this->fxBank != NULL) {
        delete[] this->fxBank;
        this->fxBank = NULL;
    }
    if (this->ptrBank != NULL) {
        delete[] this->ptrBank;
        this->ptrBank = NULL;
    }
    this->numEffects = 0;
    this->owner = NULL;
    this->next = NULL;
    this->voices = NULL;
    this->sources = NULL;
    this->waveBank = NULL;
}

// Plays an effect at a position from a free pooled positioned sound.
void Unk_80004100::vfunc8(s32 effect, Vec3f* pos, f32 minDist, f32 maxDist, f32 volume, f32 pitch) {
    u32 i;
    if ((u32)effect < (u32)this->numEffects) {
        for (i = 0; i < 48; i++) {
            if (!(inUse(&this->sourcePool[i]))) {
                setBank(&this->sourcePool[i], this);
                this->sourcePool[i].func_8003EA78(effect);
                setPos(&this->sourcePool[i], pos);
                setDistances(&this->sourcePool[i], minDist, maxDist);
                this->sourcePool[i].vfunc5(0);
                setPitch(&this->sourcePool[i], pitch);
                this->sourcePool[i].func_8003CEE8(volume);
                this->sourcePool[i].vfunc1(0);
                return;
            }
        }
    }
}

// Polls every voice and releases the finished pooled ones.
void Unk_80004100::func_8003F1EC() {
    u32 i;
    for (i = 0; i < 48; i++) {
        if (inUse(&this->voicePool[i])) {
            this->voicePool[i].func_8003FC3C();
            if (!this->voicePool[i].vfunc3()) {
                this->voicePool[i].func_8003FF80();
            }
        }
    }
    for (i = 0; i < 48; i++) {
        if (inUse(&this->sourcePool[i])) {
            poll(&this->sourcePool[i]);
            if (!this->sourcePool[i].vfunc3()) {
                this->sourcePool[i].func_8003EA5C();
            }
        }
    }
    {
        Unk_800041F0* v;
        for (v = this->voices; v != NULL; v = v->next) {
            if (v->vfunc3()) {
                v->func_8003FC3C();
            }
        }
    }
    {
        Unk_80004090* src;
        for (src = this->sources; src != NULL; src = src->next) {
            if (src->vfunc3()) {
                poll(src);
            }
        }
    }
}

// Polls, then updates every playing positioned sound for the listeners.
void Unk_80004100::func_8003F388(Unk_8003C700* listeners) {
    u32 i;
    Unk_80004090* src;

    this->func_8003F1EC();
    for (src = this->sources; src != NULL; src = src->next) {
        s32 active = 0;
        if (inUse(src)) {
            active = src->vfunc3() != 0;
        }
        if (active) {
            src->vfunc6(listeners);
        }
    }
    for (i = 0; i < 48; i++) {
        s32 active = 0;
        if (inUse(&this->sourcePool[i])) {
            active = this->sourcePool[i].vfunc3() != 0;
        }
        if (active) {
            this->sourcePool[i].vfunc6(listeners);
        }
    }
}

// Pauses: stops the pooled sounds, pauses the allocated ones.
void Unk_80004100::func_8003F4AC() {
    u32 i;
    for (i = 0; i < 48; i++) {
        if (inUse(&this->voicePool[i])) {
            this->voicePool[i].vfunc2();
        }
    }
    for (i = 0; i < 48; i++) {
        if (inUse(&this->sourcePool[i])) {
            this->sourcePool[i].vfunc2();
        }
    }
    {
        Unk_800041F0* v;
        for (v = this->voices; v != NULL; v = v->next) {
            v->func_8003FBD8();
        }
    }
    {
        Unk_80004090* src;
        for (src = this->sources; src != NULL; src = src->next) {
            pause(src);
        }
    }
}

Unk_80003E38* Unk_80004100::vfunc11() {
    return this->owner;
}

// Resumes the allocated looping sounds.
void Unk_80004100::func_8003F5E0() {
    {
        Unk_800041F0* v;
        for (v = this->voices; v != NULL; v = v->next) {
            v->func_8003FB9C();
        }
    }
    {
        Unk_80004090* src;
        for (src = this->sources; src != NULL; src = src->next) {
            resume(src);
        }
    }
}

void Unk_80004100::vfunc10(Unk_80004090* src) {
    Unk_80004090* prev = NULL;
    Unk_80004090* cur;
    cur = this->sources;
    while (1) {
        if (cur == NULL) {
            break;
        }
        if (cur == src) {
            if (prev == NULL) {
                this->sources = cur->next;
            } else {
                prev->next = cur->next;
            }
            cur->func_8003EA5C();
            delete cur;
            return;
        }
        prev = cur;
        cur = cur->next;
    }
}

Unk_80004090* Unk_80004100::vfunc9(s32 effect) {
    Unk_80004090* src;
    if ((u32)effect >= (u32)this->numEffects) {
        effect = 0;
    }
    func_8004B3BC(D_80074140);
    src = new Unk_80004090();
    func_8004B390();
    if (src == NULL) {
        __assert("", 0, 0, 0);
    }
    setBank(src, this);
    src->next = this->sources;
    this->sources = src;
    src->func_8003EA78(effect);
    src->func_8003CEE8(1.0f);
    return src;
}

void Unk_80004100::vfunc7(Unk_800041F0* v) {
    Unk_800041F0* prev = NULL;
    Unk_800041F0* cur;
    cur = this->voices;
    while (1) {
        if (cur == NULL) {
            break;
        }
        if (cur == v) {
            if (prev == NULL) {
                this->voices = cur->next;
            } else {
                prev->next = cur->next;
            }
            cur->func_8003FF80();
            delete cur;
            return;
        }
        prev = cur;
        cur = cur->next;
    }
}

Unk_800041F0* Unk_80004100::vfunc6(s32 effect) {
    Unk_800041F0* v;
    if ((u32)effect >= (u32)this->numEffects) {
        effect = 0;
    }
    func_8004B3BC(D_80074140);
    v = new Unk_800041F0();
    func_8004B390();
    if (v == NULL) {
        __assert("", 0, 0, 0);
    }
    setBank(v, this);
    v->next = this->voices;
    this->voices = v;
    v->func_8003FFC8(effect);
    v->vfunc4(1.0f);
    return v;
}

// Plays an effect once from a free pooled voice.
void Unk_80004100::vfunc5(s32 effect) {
    u32 i;
    if ((u32)effect < (u32)this->numEffects) {
        for (i = 0; i < 48; i++) {
            if (!(inUse(&this->voicePool[i]))) {
                setBank(&this->voicePool[i], this);
                this->voicePool[i].func_8003FFC8(effect);
                this->voicePool[i].vfunc1(0);
                return;
            }
        }
    }
}

void func_8003F97C(s32 heapId) {
    D_80074140 = heapId;
}

s32 Unk_80004100::vfunc4() {
    return this->numEffects;
}

s32 Unk_80004100::vfunc3() {
    return this->ptrBank != NULL;
}

void Unk_80004100::func_8003F9A0() {
    this->numEffects = 0;
    this->owner = NULL;
    this->next = NULL;
    this->voices = NULL;
    this->sources = NULL;
    this->waveBank = NULL;
}

Unk_80004100::~Unk_80004100() {
    this->vfunc2();
}

Unk_80004100::Unk_80004100() {
    this->fxBank = NULL;
    this->ptrBank = NULL;
    this->func_8003F9A0();
}

u8* Unk_80004100::func_8003FB2C() {
    return this->fxBank;
}

u8* Unk_80004100::func_8003FB38() {
    return this->ptrBank;
}

Unk_80003E38* Unk_80004100::func_8003FB44() {
    return this->owner;
}

void Unk_80004100::func_8003FB50(Unk_80003E38* owner) {
    this->owner = owner;
}

void Unk_80004100::func_8003FB58(Unk_80004100* next) {
    this->next = next;
}

Unk_80004100* Unk_80004100::func_8003FB60() {
    return this->next;
}
