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
class N64TiledSurfaceSet;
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
    /* 0x064 */ ScreenFadePool* fadePool;       // made for the token-0x60 elements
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
    /* 0x0A8 */ GolNameTable colorRampNames;
    /* 0x0B4 */ u32 colorRampCount;
    /* 0x0B8 */ CinemaColorRamp* colorRamps;
    /* 0x0BC */ GolNameTable soundNames;
    /* 0x0C8 */ u32 soundCount;
    /* 0x0CC */ CinemaSound* sounds;
    /* 0x0D0 */ GolNameTable positionalSoundNames;
    /* 0x0DC */ u32 positionalSoundCount;
    /* 0x0E0 */ CinemaPositionalSound* positionalSounds;
    /* 0x0E4 */ GolNameTable particlesNames;
    /* 0x0F0 */ u32 particlesCount;
    /* 0x0F4 */ CinemaParticles* particleElems;
    /* 0x0F8 */ GolNameTable fadeNames;
    /* 0x104 */ u32 fadeCount;
    /* 0x108 */ CinemaFade* fades;
    /* 0x10C */ GolNameTable textNames;
    /* 0x118 */ u32 textCount;
    /* 0x11C */ CinemaText* texts;
    /* 0x120 */ GolNameTable imageElemNames;
    /* 0x12C */ u32 imageElemCount;
    /* 0x130 */ CinemaImage* imageElems;
    // the effects by kind (token): the count, the array, the first effect of each name
    /* 0x134 */ u32 onEventStartCount;
    /* 0x138 */ CinemaEffect* onEventStartEffects;
    /* 0x13C */ GolNameTable onEventStartNames;
    /* 0x148 */ u32 onEventStopCount;
    /* 0x14C */ CinemaEffect* onEventStopEffects;
    /* 0x150 */ GolNameTable onEventStopNames;
    /* 0x15C */ u32 onCameraStartCount;
    /* 0x160 */ CinemaEffect* onCameraStartEffects;
    /* 0x164 */ GolNameTable onCameraStartNames;
    /* 0x170 */ u32 onCameraStopCount;
    /* 0x174 */ CinemaEffect* onCameraStopEffects;
    /* 0x178 */ GolNameTable onCameraStopNames;
    /* 0x184 */ u32 onModelStartCount;
    /* 0x188 */ CinemaEffect* onModelStartEffects;
    /* 0x18C */ GolNameTable onModelStartNames;
    /* 0x198 */ u32 onModelStopCount;
    /* 0x19C */ CinemaEffect* onModelStopEffects;
    /* 0x1A0 */ GolNameTable onModelStopNames;
    /* 0x1AC */ u32 onPlacementStartCount;
    /* 0x1B0 */ CinemaEffect* onPlacementStartEffects;
    /* 0x1B4 */ GolNameTable onPlacementStartNames;
    /* 0x1C0 */ u32 onPlacementStopCount;
    /* 0x1C4 */ CinemaEffect* onPlacementStopEffects;
    /* 0x1C8 */ GolNameTable onPlacementStopNames;
    /* 0x1D4 */ u32 onAmbientStartCount;
    /* 0x1D8 */ CinemaEffect* onAmbientStartEffects;
    /* 0x1DC */ GolNameTable onAmbientStartNames;
    /* 0x1E8 */ u32 onAmbientStopCount;
    /* 0x1EC */ CinemaEffect* onAmbientStopEffects;
    /* 0x1F0 */ GolNameTable onAmbientStopNames;
    /* 0x1FC */ u32 onLightStartCount;
    /* 0x200 */ CinemaEffect* onLightStartEffects;
    /* 0x204 */ GolNameTable onLightStartNames;
    /* 0x210 */ u32 onLightStopCount;
    /* 0x214 */ CinemaEffect* onLightStopEffects;
    /* 0x218 */ GolNameTable onLightStopNames;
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
