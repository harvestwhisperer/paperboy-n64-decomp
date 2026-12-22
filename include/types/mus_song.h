#ifndef MUS_SONG_H
#define MUS_SONG_H

// Included ahead of gol_stream.h: mus_song emits the local copy of GolFile's vtable before
// this class's (vtables come out in reverse order of class definition).

#include "common.h"
#include "lib/libmus/src/libmus.h"
#include "types/audio_driver.h"

class MusMusicBank;

// MusSong::flags bits.
#define MUSSONG_LOADED 0x1
#define MUSSONG_PLAYING 0x2
#define MUSSONG_LOOPING 0x4
#define MUSSONG_PAUSED 0x8

// A song: a libmus song binary (`<name>.bin`) of a music group (paperboy-n64 `StructWW`).
class MusSong : public Song {
  public:
    /* 0x04 */ class MusMusicBank* owner;
    /* 0x08 */ MusSong* next;
    /* 0x0C */ u8* data;
    /* 0x10 */ u32 size;
    /* 0x14 */ musHandle handle;
    /* 0x18 */ s32 flags;  // MUSSONG_*
    /* 0x1C */ s32 volume; // 0..0x100
    /* 0x20 */ s32 pan;    // 0..0x100
    /* 0x24 */ s32 unk24;

    MusSong();
    virtual ~MusSong();
    virtual s32 play(s32 loop);
    virtual void stop();
    virtual void pause();
    virtual void resume();
    virtual s32 isPlaying();
    virtual void setVolume(f32 volume);
    virtual void setPan(f32 pan);
    virtual void vfunc8() asm("func_8003E438");
    virtual void setTempo(u16 tempo);

    void load(const char* name);
    void unload();
    MusMusicBank* getOwner();
    s32 isLoaded();
    void setOwner(MusMusicBank*);
    void setNext(MusSong*);
    MusSong* getNext();
};
SIZE_ASSERT(MusSong, 0x28);

// mus_song emits these after its other inline bodies (in reverse order of definition).
inline MusSong* MusSong::getNext() {
    return this->next;
}

inline void MusSong::setNext(MusSong* next) {
    this->next = next;
}

inline void MusSong::setOwner(MusMusicBank* owner) {
    this->owner = owner;
}

inline s32 MusSong::isLoaded() {
    return this->flags & MUSSONG_LOADED;
}

inline MusMusicBank* MusSong::getOwner() {
    return this->owner;
}

#endif
