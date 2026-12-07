#ifndef CINEMA_SCENE_H
#define CINEMA_SCENE_H

#include "common.h"
#include "types/gol_name_table.h"
#include "types/audio_driver.h"
#include "types/movie_event.h"

struct GolCameraBase;
struct GolFileParser;
class GolRenderDevice;
class GolStringTable;
class N64Platform;
class MusSoundBank;
class N64FontSet;
struct N64TiledSurfaceSet;
class CinemaImage;
class CinemaParticles;
class CinemaSound;
class CinemaPositionalSound;
class CinemaText;
class CinemaFade;
class CinemaColorRamp;
class ParticleEffectSet;
class MovieEvent;
class MaterialAnim;
class CinemaEffect;
class GolMovieSet;
class ScreenFadePool;

// A scene (cinema_scene): the elements of a ".ceb" file (binary; else a text file): `.emb` sets
// (particle_effect_set) with their material_anim resources, ".srf" string tables, fonts, image sets, sound
// banks, seven kinds of cinema_element scene elements found by name, and twelve kinds of effects that
// switch elements by name. The cinema (cinema_state) plays its movies with one; the scene's listener
// hears its sounds.
class CinemaScene : public MovieListener {
  public:
    /* 0x000 */ // vptr
    /* 0x004 */ N64Platform* platform;    // non-NULL once loaded
    /* 0x008 */ GolRenderDevice* device;
    /* 0x00C */ AudioDriver* sound;
    /* 0x010 */ GolMovieSet* movies;
    /* 0x014 */ SoundListener listener;
    /* 0x064 */ ScreenFadePool* unk64;       // made for the token-0x60 elements
    /* 0x068 */ u32 embCount;              // token 0x27
    /* 0x06C */ ParticleEffectSet* embs;
    /* 0x070 */ MaterialAnim* mafs;        // one per .emb set
    /* 0x074 */ char (*embNames)[9];
    /* 0x078 */ u32 stringTableCount;      // token 0x28
    /* 0x07C */ GolStringTable* stringTables;
    /* 0x080 */ char (*stringTableNames)[13];
    /* 0x084 */ u32 soundBankCount;        // token 0x5C
    /* 0x088 */ MusSoundBank** soundBanks;
    /* 0x08C */ char (*soundBankNames)[9];
    /* 0x090 */ u32 fontCount;             // token 0x29
    /* 0x094 */ N64FontSet** fonts;
    /* 0x098 */ char (*fontNames)[9];
    /* 0x09C */ u32 imageCount;            // token 0x2A
    /* 0x0A0 */ N64TiledSurfaceSet** images;
    /* 0x0A4 */ char (*imageNames)[9];
    // the scene elements by kind (token): a name table, the count, the array
    /* 0x0A8 */ GolNameTable names2B;
    /* 0x0B4 */ u32 count2B;
    /* 0x0B8 */ CinemaColorRamp* elems2B;
    /* 0x0BC */ GolNameTable names2F;
    /* 0x0C8 */ u32 count2F;
    /* 0x0CC */ CinemaSound* elems2F;
    /* 0x0D0 */ GolNameTable names36;
    /* 0x0DC */ u32 count36;
    /* 0x0E0 */ CinemaPositionalSound* elems36;
    /* 0x0E4 */ GolNameTable names3C;
    /* 0x0F0 */ u32 count3C;
    /* 0x0F4 */ CinemaParticles* elems3C;
    /* 0x0F8 */ GolNameTable names60;
    /* 0x104 */ u32 count60;
    /* 0x108 */ CinemaFade* elems60;
    /* 0x10C */ GolNameTable names3F;
    /* 0x118 */ u32 count3F;
    /* 0x11C */ CinemaText* elems3F;
    /* 0x120 */ GolNameTable names4D;
    /* 0x12C */ u32 count4D;
    /* 0x130 */ CinemaImage* elems4D;
    // the effects by kind (token): the count, the array, the first effect of each name
    /* 0x134 */ u32 effectCount50;
    /* 0x138 */ CinemaEffect* effects50;
    /* 0x13C */ GolNameTable effectNames50;
    /* 0x148 */ u32 effectCount51;
    /* 0x14C */ CinemaEffect* effects51;
    /* 0x150 */ GolNameTable effectNames51;
    /* 0x15C */ u32 effectCount52;
    /* 0x160 */ CinemaEffect* effects52;
    /* 0x164 */ GolNameTable effectNames52;
    /* 0x170 */ u32 effectCount53;
    /* 0x174 */ CinemaEffect* effects53;
    /* 0x178 */ GolNameTable effectNames53;
    /* 0x184 */ u32 effectCount54;
    /* 0x188 */ CinemaEffect* effects54;
    /* 0x18C */ GolNameTable effectNames54;
    /* 0x198 */ u32 effectCount55;
    /* 0x19C */ CinemaEffect* effects55;
    /* 0x1A0 */ GolNameTable effectNames55;
    /* 0x1AC */ u32 effectCount56;
    /* 0x1B0 */ CinemaEffect* effects56;
    /* 0x1B4 */ GolNameTable effectNames56;
    /* 0x1C0 */ u32 effectCount57;
    /* 0x1C4 */ CinemaEffect* effects57;
    /* 0x1C8 */ GolNameTable effectNames57;
    /* 0x1D4 */ u32 effectCount58;
    /* 0x1D8 */ CinemaEffect* effects58;
    /* 0x1DC */ GolNameTable effectNames58;
    /* 0x1E8 */ u32 effectCount59;
    /* 0x1EC */ CinemaEffect* effects59;
    /* 0x1F0 */ GolNameTable effectNames59;
    /* 0x1FC */ u32 effectCount5A;
    /* 0x200 */ CinemaEffect* effects5A;
    /* 0x204 */ GolNameTable effectNames5A;
    /* 0x210 */ u32 effectCount5B;
    /* 0x214 */ CinemaEffect* effects5B;
    /* 0x218 */ GolNameTable effectNames5B;
    /* 0x224 */ GolStringTable* stringTable0; // replaces string table 0 when set

    CinemaScene();
    virtual ~CinemaScene();
    void clearFields();                    // clears the pointers and counts
    void load(N64Platform* platform, GolRenderDevice* device, AudioDriver* sound,
                       GolMovieSet* movies, const char* name, s32 binary);
    void release();                    // frees everything
    void readEmbSets(GolFileParser* parser);
    void readStringTables(GolFileParser* parser);
    void loadStringTables();
    void readSoundBanks(GolFileParser* parser);
    void readFonts(GolFileParser* parser);
    void readImageSets(GolFileParser* parser);
    void readColorRamps(GolFileParser* parser);
    void readSounds(GolFileParser* parser);
    void readPositionalSounds(GolFileParser* parser);
    void readParticles(GolFileParser* parser);
    void readFades(GolFileParser* parser);
    void readTexts(GolFileParser* parser);
    void readImages(GolFileParser* parser);
    void readEffects(GolFileParser* parser, s32 token, u32* count, CinemaEffect** effects,
                       GolNameTable* names);
    void update(s32 dt);
    void placeListener(GolCameraBase* camera);
    void stopElements();
    GolStringTable* getStringTable(u32 i);
    void* findBspModel(const char* name);
    void* findJointedModel(const char* name);
    void* findModel(const char* name);
    void drawScreen(GolRenderDevice* device);
    void drawEffects(GolRenderDevice* device);
    void drawEffectsLate(GolRenderDevice* device);
    virtual void onLightStop(Movie* movie, MovieEvent* ev, MovieLightEvent* self);
    virtual void onLightStart(Movie* movie, MovieEvent* ev, MovieLightEvent* self);
    virtual void onAmbientStop(Movie* movie, MovieEvent* ev, MovieAmbientEvent* self);
    virtual void onAmbientStart(Movie* movie, MovieEvent* ev, MovieAmbientEvent* self);
    virtual void onPlacementStop(Movie* movie, MovieEvent* ev, MoviePlacementEvent* self);
    virtual void onPlacementStart(Movie* movie, MovieEvent* ev, MoviePlacementEvent* self);
    virtual void onModelStop(Movie* movie, MovieEvent* ev, MovieModelEvent* self);
    virtual void onModelStart(Movie* movie, MovieEvent* ev, MovieModelEvent* self);
    virtual void onCameraStop(Movie* movie, MovieEvent* ev, MovieCameraEvent* self);
    virtual void onCameraStart(Movie* movie, MovieEvent* ev, MovieCameraEvent* self);
    virtual void onEventStop(Movie* movie, MovieEvent* ev, MovieEvent* self);
    virtual void onEventStart(Movie* movie, MovieEvent* ev, MovieEvent* self);
    void bindImages();
    void bindTexts();
    void loadImageSets(s32 binary);
    void loadFonts(s32 binary);
    void loadSoundBanks();
    void loadEmbSets(s32 binary);
    s32 fileExists(const char* name, const char* ext);

    // inline accessors (emitted at the end of cinema_scene)
    u32 getTextCount();
    void setStringTable0(GolStringTable* table);
    GolStringTable* getStringTable0();
    CinemaText* findText(const char* name);
    ParticleEffectSet* getEmbSet(u32 i);
    u32 getEmbSetCount();
    u32 getStringTableCount();
    MusSoundBank* getSoundBank(u32 i);
    u32 getSoundBankCount();
    s32 isLoaded();
};
SIZE_ASSERT(CinemaScene, 0x228);

#endif
