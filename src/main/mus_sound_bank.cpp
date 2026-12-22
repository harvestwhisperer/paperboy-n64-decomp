#include "common.h"
// Ahead of audio.h: the local copy of GolFile's vtable comes after this TU's (reverse order of definition).
#include "types/gol_stream.h"
#include "types/audio.h"
#include "src/main/mus_sound_bank.h"
#include "src/main/rom_file.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

s32 gSoundBankHeapId = -1;

// Inline copies of accessors whose out-of-line bodies are in mus_sound_voice and mus_sound_source
// (isInUse, setOwner, isInUse, setBank, resume, pause,
// poll; sound_source: setPosition, setDistances, setPitch).
static inline s32 inUse(MusSoundVoice* v) {
    return v->flags & MUSVOICE_IN_USE;
}

static inline s32 inUse(MusSoundSource* s) {
    return s->voice.flags & MUSVOICE_IN_USE;
}

static inline void resume(MusSoundSource* s) {
    s->voice.resume();
}

static inline void pause(MusSoundSource* s) {
    s->voice.pause();
}

static inline void setBank(MusSoundVoice* v, MusSoundBank* bank) {
    v->bank = bank;
}

static inline void setBank(MusSoundSource* s, MusSoundBank* bank) {
    s->bank = bank;
    s->voice.bank = bank;
}

static inline void setPos(SoundSource* s, Vec3f* pos) {
    s->pos = *pos;
}

static inline void setDistances(SoundSource* s, f32 minDist, f32 maxDist) {
    s->minDist2 = minDist * minDist;
    s->maxDist2 = maxDist * maxDist;
}

static inline void setPitch(SoundSource* s, f32 pitch) {
    s->pitch = pitch;
}

static inline void poll(MusSoundSource* s) {
    s->voice.poll();
}

// Loads `<name>.ptr`, `<name>.bfx` and `<name>.wbk` (pointer, effect and wave banks) and sets
// them up in libmus.
void MusSoundBank::load(const char* name) {
    GolFile file;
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
    if (file.open(path, OPEN_READ, 0)) {
        __assert("", 0, 0, 0);
    }
    Heap_PushId(gSoundBankHeapId);
    this->ptrBank = new u8[file.getFileSize()];
    Heap_PopId();
    if (this->ptrBank == NULL) {
        __assert("", 0, 0, 0);
    }
    if (file.readAt(0, this->ptrBank, file.getFileSize(), &nread)) {
        __assert("", 0, 0, 0);
    }
    file.close();
    this->numEffects = *(s32*)(this->ptrBank + 0x20);
    memcpy(ext, ".bfx", 4);
    if (file.open(path, OPEN_READ, 0)) {
        __assert("", 0, 0, 0);
    }
    Heap_PushId(gSoundBankHeapId);
    this->fxBank = new u8[file.getFileSize()];
    Heap_PopId();
    if (this->fxBank == NULL) {
        __assert("", 0, 0, 0);
    }
    if (file.readAt(0, this->fxBank, file.getFileSize(), &nread)) {
        __assert("", 0, 0, 0);
    }
    file.close();
    memcpy(ext, ".wbk", 4);
    if (file.open(path, OPEN_READ, 0)) {
        __assert("", 0, 0, 0);
    }
    this->waveBank = (u8*)file.getRomAddress();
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
void MusSoundBank::unload() {
    u32 i;
    {
        MusSoundSource* src = this->sources;
        while (src != NULL) {
            MusSoundSource* next = src->next;
            src->releaseVoice();
            delete src;
            src = next;
        }
    }
    {
        MusSoundVoice* v = this->voices;
        while (v != NULL) {
            MusSoundVoice* next = v->next;
            v->release();
            delete v;
            v = next;
        }
    }
    for (i = 0; i < 48; i++) {
        if (inUse(&this->voicePool[i])) {
            this->voicePool[i].release();
        }
    }
    for (i = 0; i < 48; i++) {
        if (inUse(&this->sourcePool[i])) {
            this->sourcePool[i].releaseVoice();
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
void MusSoundBank::playEffectAt(s32 effect, Vec3f* pos, f32 minDist, f32 maxDist, f32 volume, f32 pitch) {
    u32 i;
    if ((u32)effect < (u32)this->numEffects) {
        for (i = 0; i < 48; i++) {
            if (!(inUse(&this->sourcePool[i]))) {
                setBank(&this->sourcePool[i], this);
                this->sourcePool[i].init(effect);
                setPos(&this->sourcePool[i], pos);
                setDistances(&this->sourcePool[i], minDist, maxDist);
                this->sourcePool[i].setPriority(0);
                setPitch(&this->sourcePool[i], pitch);
                this->sourcePool[i].setVolume(volume);
                this->sourcePool[i].start(0);
                return;
            }
        }
    }
}

// Polls every voice and releases the finished pooled ones.
void MusSoundBank::poll() {
    u32 i;
    for (i = 0; i < 48; i++) {
        if (inUse(&this->voicePool[i])) {
            this->voicePool[i].poll();
            if (!this->voicePool[i].isPlaying()) {
                this->voicePool[i].release();
            }
        }
    }
    for (i = 0; i < 48; i++) {
        if (inUse(&this->sourcePool[i])) {
            ::poll(&this->sourcePool[i]);
            if (!this->sourcePool[i].isPlaying()) {
                this->sourcePool[i].releaseVoice();
            }
        }
    }
    {
        MusSoundVoice* v;
        for (v = this->voices; v != NULL; v = v->next) {
            if (v->isPlaying()) {
                v->poll();
            }
        }
    }
    {
        MusSoundSource* src;
        for (src = this->sources; src != NULL; src = src->next) {
            if (src->isPlaying()) {
                ::poll(src);
            }
        }
    }
}

// Polls, then updates every playing positioned sound for the listeners.
void MusSoundBank::update(SoundListener* listeners) {
    u32 i;
    MusSoundSource* src;

    this->poll();
    for (src = this->sources; src != NULL; src = src->next) {
        s32 active = 0;
        if (inUse(src)) {
            active = src->isPlaying() != 0;
        }
        if (active) {
            src->update(listeners);
        }
    }
    for (i = 0; i < 48; i++) {
        s32 active = 0;
        if (inUse(&this->sourcePool[i])) {
            active = this->sourcePool[i].isPlaying() != 0;
        }
        if (active) {
            this->sourcePool[i].update(listeners);
        }
    }
}

// Pauses: stops the pooled sounds, pauses the allocated ones.
void MusSoundBank::pause() {
    u32 i;
    for (i = 0; i < 48; i++) {
        if (inUse(&this->voicePool[i])) {
            this->voicePool[i].stop();
        }
    }
    for (i = 0; i < 48; i++) {
        if (inUse(&this->sourcePool[i])) {
            this->sourcePool[i].stop();
        }
    }
    {
        MusSoundVoice* v;
        for (v = this->voices; v != NULL; v = v->next) {
            v->pause();
        }
    }
    {
        MusSoundSource* src;
        for (src = this->sources; src != NULL; src = src->next) {
            ::pause(src);
        }
    }
}

MusSoundBank* MusSoundBank::getNext() {
    return this->next;
}

void MusSoundBank::setNext(MusSoundBank* next) {
    this->next = next;
}

void MusSoundBank::setOwner(MusAudioDriver* owner) {
    this->owner = owner;
}

MusAudioDriver* MusSoundBank::getOwner() {
    return this->owner;
}

u8* MusSoundBank::getPtrBank() {
    return this->ptrBank;
}

u8* MusSoundBank::getFxBank() {
    return this->fxBank;
}

MusSoundBank::MusSoundBank() {
    this->fxBank = NULL;
    this->ptrBank = NULL;
    this->clear();
}

MusSoundBank::~MusSoundBank() {
    this->unload();
}

void MusSoundBank::clear() {
    this->numEffects = 0;
    this->owner = NULL;
    this->next = NULL;
    this->voices = NULL;
    this->sources = NULL;
    this->waveBank = NULL;
}

s32 MusSoundBank::isLoaded() {
    return this->ptrBank != NULL;
}

s32 MusSoundBank::getEffectCount() {
    return this->numEffects;
}

void MusSoundBank_SetHeapId(s32 heapId) {
    gSoundBankHeapId = heapId;
}

// Plays an effect once from a free pooled voice.
void MusSoundBank::playEffect(s32 effect) {
    u32 i;
    if ((u32)effect < (u32)this->numEffects) {
        for (i = 0; i < 48; i++) {
            if (!(inUse(&this->voicePool[i]))) {
                setBank(&this->voicePool[i], this);
                this->voicePool[i].init(effect);
                this->voicePool[i].start(0);
                return;
            }
        }
    }
}

MusSoundVoice* MusSoundBank::createVoice(s32 effect) {
    MusSoundVoice* v;
    if ((u32)effect >= (u32)this->numEffects) {
        effect = 0;
    }
    Heap_PushId(gSoundBankHeapId);
    v = new MusSoundVoice();
    Heap_PopId();
    if (v == NULL) {
        __assert("", 0, 0, 0);
    }
    setBank(v, this);
    v->next = this->voices;
    this->voices = v;
    v->init(effect);
    v->setVolume(1.0f);
    return v;
}

void MusSoundBank::destroyVoice(MusSoundVoice* v) {
    MusSoundVoice* prev = NULL;
    MusSoundVoice* cur;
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
            cur->release();
            delete cur;
            return;
        }
        prev = cur;
        cur = cur->next;
    }
}

MusSoundSource* MusSoundBank::createSource(s32 effect) {
    MusSoundSource* src;
    if ((u32)effect >= (u32)this->numEffects) {
        effect = 0;
    }
    Heap_PushId(gSoundBankHeapId);
    src = new MusSoundSource();
    Heap_PopId();
    if (src == NULL) {
        __assert("", 0, 0, 0);
    }
    setBank(src, this);
    src->next = this->sources;
    this->sources = src;
    src->init(effect);
    src->setVolume(1.0f);
    return src;
}

void MusSoundBank::destroySource(MusSoundSource* src) {
    MusSoundSource* prev = NULL;
    MusSoundSource* cur;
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
            cur->releaseVoice();
            delete cur;
            return;
        }
        prev = cur;
        cur = cur->next;
    }
}

// Resumes the allocated looping sounds.
void MusSoundBank::resume() {
    {
        MusSoundVoice* v;
        for (v = this->voices; v != NULL; v = v->next) {
            v->resume();
        }
    }
    {
        MusSoundSource* src;
        for (src = this->sources; src != NULL; src = src->next) {
            ::resume(src);
        }
    }
}

MusAudioDriver* MusSoundBank::getDriver() {
    return this->owner;
}
