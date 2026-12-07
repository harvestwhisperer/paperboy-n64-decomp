#ifndef MUS_SOUND_SOURCE_H
#define MUS_SOUND_SOURCE_H

// Interface only: mus_sound_source keeps the vtable as asm, so its functions keep their ROM order.
#pragma interface

#include "common.h"
#include "types/sound_source.h"
#include "types/mus_sound_voice.h"

class MusSoundBank;

// A positioned sound effect: a sound source driving a voice (mus_sound_source).
class MusSoundSource : public SoundSource {
  public:
    /* 0x38 */ class MusSoundBank* bank;
    /* 0x3C */ MusSoundSource* next;
    /* 0x40 */ MusSoundVoice voice;

    MusSoundSource();
    virtual ~MusSoundSource();
    virtual void start(s32 loop);
    virtual void stop();
    virtual s32 isPlaying();
    virtual class MusSoundBank* getBank();
    virtual void setPriority(s32 priority);
    virtual void update(SoundListener* listeners);

    void releaseVoice();
    void init(s32 effect);
    void resume();
    void pause();
    void poll();
    s32 isInUse();
    void setBank(class MusSoundBank*);
    void setNext(MusSoundSource*);
    MusSoundSource* getNext();
};
SIZE_ASSERT(MusSoundSource, 0x68);

#endif
