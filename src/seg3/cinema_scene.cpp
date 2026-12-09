#include "common.h"
#include "types/cinema_scene.h"
#include "types/app.h"
#include "types/audio.h"
#include "types/gol_bin_parser.h"
#include "types/gol_camera_base.h"
#include "types/gol_file_parser.h"
#include "types/gol_string_table.h"
#include "types/gol_transform_base.h"
#include "types/render/gol_render_device.h"
#include "types/n64_font_set.h"
#include "types/n64_tiled_surface_set.h"
#include "types/cinema_image.h"
#include "types/cinema_particles.h"
#include "types/cinema_positional_sound.h"
#include "types/cinema_text.h"
#include "types/cinema_fade.h"
#include "types/cinema_color_ramp.h"
#include "types/particle_effect_set.h"
#include "types/material_anim.h"
#include "types/cinema_effect.h"
#include "types/screen_fade_pool.h"
#include "src/main/operator_new.h"
#include "src/main/game_main.h"
#include "src/main/math.h"
#include "types/gol_movie_set.h"
#include "types/movie_model_event.h"
#include "types/movie_camera_event.h"
#include "types/movie_light_event.h"
#include "types/movie_ambient_event.h"
#include "types/movie_placement_event.h"
#include "src/seg3/movie_set.h"
#include "src/seg3/cinema_scene.h"
#include "ids/tokens/ceb.h"

// Emitted after the text parser's local destructor, in reverse order of definition.
inline s32 CinemaScene::isLoaded() {
    return platform != NULL;
}

inline u32 CinemaScene::getSoundBankCount() {
    return soundBankCount;
}

inline MusSoundBank* CinemaScene::getSoundBank(u32 i) {
    return soundBanks[i];
}

inline u32 CinemaScene::getStringTableCount() {
    return stringTableCount;
}

inline u32 CinemaScene::getEmbSetCount() {
    return embCount;
}

inline ParticleEffectSet* CinemaScene::getEmbSet(u32 i) {
    return &embs[i];
}

inline CinemaText* CinemaScene::findText(const char* name) {
    return (CinemaText*)names3F.findByName(name);
}

inline GolStringTable* CinemaScene::getStringTable0() {
    return stringTable0;
}

inline void CinemaScene::setStringTable0(GolStringTable* table) {
    stringTable0 = table;
}

inline u32 CinemaScene::getTextCount() {
    return count3F;
}

#include "types/gol_text_parser.h"

// The heap the scene's arrays come from (-1: the default; CinemaScene_SetHeapId).
s32 gCinemaSceneHeapId = -1;

CinemaScene::CinemaScene() {
    clearFields();
}

CinemaScene::~CinemaScene() {
    release();
}

void CinemaScene::clearFields() {
    platform = NULL;
    device = NULL;
    sound = NULL;
    movies = NULL;
    unk64 = NULL;
    embCount = 0;
    embs = NULL;
    mafs = NULL;
    embNames = NULL;
    stringTableCount = 0;
    stringTables = NULL;
    stringTableNames = NULL;
    soundBankCount = 0;
    soundBanks = NULL;
    soundBankNames = NULL;
    fontCount = 0;
    fonts = NULL;
    fontNames = NULL;
    imageCount = 0;
    images = NULL;
    imageNames = NULL;
    count2B = 0;
    elems2B = NULL;
    count2F = 0;
    elems2F = NULL;
    count36 = 0;
    elems36 = NULL;
    count3C = 0;
    elems3C = NULL;
    count60 = 0;
    elems60 = NULL;
    count3F = 0;
    elems3F = NULL;
    count4D = 0;
    elems4D = NULL;
    effectCount50 = 0;
    effects50 = NULL;
    effectCount51 = 0;
    effects51 = NULL;
    effectCount52 = 0;
    effects52 = NULL;
    effectCount53 = 0;
    effects53 = NULL;
    effectCount54 = 0;
    effects54 = NULL;
    effectCount55 = 0;
    effects55 = NULL;
    effectCount56 = 0;
    effects56 = NULL;
    effectCount57 = 0;
    effects57 = NULL;
    effectCount58 = 0;
    effects58 = NULL;
    effectCount59 = 0;
    effects59 = NULL;
    effectCount5A = 0;
    effects5A = NULL;
    effectCount5B = 0;
    effects5B = NULL;
    stringTable0 = NULL;
}

// Whether `name` + `ext` is a file (fileExists).
static inline s32 fileExists(const char* name, const char* ext) {
    char* path = new char[strlen(name) + strlen(ext) + 1];
    s32 err;

    if (path == NULL) {
        __assert("", 0, 0, 0);
    }
    strcpy(path, name);
    strcat(path, ext);
    err = GolStream::findFile(path);
    delete[] path;
    return err == 0;
}

// Loads the scene `name` (".ceb" when binary): frees the one loaded, reads the elements, then
// loads their files.
void CinemaScene::load(N64Platform* platform, GolRenderDevice* device,
                                 AudioDriver* sound, GolMovieSet* movies, const char* name,
                                 s32 binary) {
    GolFileParser* parser;
    s32 token;

    if (this->platform != NULL) {
        release();
    }
    if (binary) {
        if (!::fileExists(name, ".ceb")) {
            return;
        }
        parser = new GolBinParser();
        if (parser == NULL) {
            __assert("", 0, 0, 0);
        }
        parser->setExtension(".ceb");
    } else {
        parser = new GolTrackTextParser();
        if (parser == NULL) {
            __assert("", 0, 0, 0);
        }
        if (!::fileExists(name, parser->getExtension())) {
            delete parser;
            return;
        }
    }
    this->platform = platform;
    this->device = device;
    this->movies = movies;
    this->sound = sound;
    sound->activateListener(&listener);
    parser->selectDriver(name);
    while ((token = parser->nextToken()) != 0) {
        switch (token) {
            case CEB_EmbSets:
                readEmbSets(parser);
                break;
            case CEB_StringTables:
                readStringTables(parser);
                break;
            case CEB_SoundBanks:
                readSoundBanks(parser);
                break;
            case CEB_Fonts:
                readFonts(parser);
                break;
            case CEB_ImageSets:
                readImageSets(parser);
                break;
            case CEB_ColorRamp:
                readColorRamps(parser);
                break;
            case CEB_Sound:
                readSounds(parser);
                break;
            case CEB_PositionalSound:
                readPositionalSounds(parser);
                break;
            case CEB_Particles:
                readParticles(parser);
                break;
            case CEB_Fade:
                readFades(parser);
                break;
            case CEB_Text:
                readTexts(parser);
                break;
            case CEB_Image:
                readImages(parser);
                break;
            case CEB_OnEventStart:
                readEffects(parser, CEB_OnEventStart, &effectCount50, &effects50, &effectNames50);
                break;
            case CEB_OnEventStop:
                readEffects(parser, CEB_OnEventStop, &effectCount51, &effects51, &effectNames51);
                break;
            case CEB_OnCameraStart:
                readEffects(parser, CEB_OnCameraStart, &effectCount52, &effects52, &effectNames52);
                break;
            case CEB_OnCameraStop:
                readEffects(parser, CEB_OnCameraStop, &effectCount53, &effects53, &effectNames53);
                break;
            case CEB_OnModelStart:
                readEffects(parser, CEB_OnModelStart, &effectCount54, &effects54, &effectNames54);
                break;
            case CEB_OnModelStop:
                readEffects(parser, CEB_OnModelStop, &effectCount55, &effects55, &effectNames55);
                break;
            case CEB_OnPlacementStart:
                readEffects(parser, CEB_OnPlacementStart, &effectCount56, &effects56, &effectNames56);
                break;
            case CEB_OnPlacementStop:
                readEffects(parser, CEB_OnPlacementStop, &effectCount57, &effects57, &effectNames57);
                break;
            case CEB_OnAmbientStart:
                readEffects(parser, CEB_OnAmbientStart, &effectCount58, &effects58, &effectNames58);
                break;
            case CEB_OnAmbientStop:
                readEffects(parser, CEB_OnAmbientStop, &effectCount59, &effects59, &effectNames59);
                break;
            case CEB_OnLightStart:
                readEffects(parser, CEB_OnLightStart, &effectCount5A, &effects5A, &effectNames5A);
                break;
            case CEB_OnLightStop:
                readEffects(parser, CEB_OnLightStop, &effectCount5B, &effects5B, &effectNames5B);
                break;
            default:
                parser->parseError(0);
                break;
        }
    }
    parser->close();
    delete parser;
    loadEmbSets(binary);
    loadStringTables();
    loadSoundBanks();
    loadFonts(binary);
    loadImageSets(binary);
    bindTexts();
    bindImages();
}

void CinemaScene::release() {
    u32 i;

    if (sound != NULL) {
        sound->deactivateListener(&listener);
    }
    if (soundBanks != NULL) {
        for (i = 0; i < soundBankCount; i++) {
            if (soundBanks[i] != NULL) {
                sound->destroySoundBank(soundBanks[i]);
            }
        }
        delete[] soundBanks;
    }
    delete[] soundBankNames;
    if (fonts != NULL) {
        for (i = 0; i < fontCount; i++) {
            if (fonts[i] != NULL) {
                platform->destroyFontSet(fonts[i]);
            }
        }
        delete[] fonts;
    }
    delete[] fontNames;
    if (images != NULL) {
        for (i = 0; i < imageCount; i++) {
            if (images[i] != NULL) {
                platform->destroyTiledSurfaceSet(images[i]);
            }
        }
        delete[] images;
    }
    delete[] imageNames;
    delete[] embs;
    delete[] embNames;
    delete[] mafs;
    delete[] stringTables;
    delete[] stringTableNames;
    delete[] elems2B;
    delete[] elems2F;
    delete[] elems36;
    delete[] elems3C;
    delete unk64;
    delete[] elems60;
    delete[] elems3F;
    delete[] elems4D;
    delete[] effects50;
    delete[] effects51;
    delete[] effects52;
    delete[] effects53;
    delete[] effects54;
    delete[] effects55;
    delete[] effects56;
    delete[] effects57;
    delete[] effects58;
    delete[] effects59;
    delete[] effects5A;
    delete[] effects5B;
    names2B.GolNameTable::clear();
    names2F.GolNameTable::clear();
    names36.GolNameTable::clear();
    names3C.GolNameTable::clear();
    names60.GolNameTable::clear();
    names3F.GolNameTable::clear();
    names4D.GolNameTable::clear();
    effectNames50.GolNameTable::clear();
    effectNames51.GolNameTable::clear();
    effectNames52.GolNameTable::clear();
    effectNames53.GolNameTable::clear();
    effectNames54.GolNameTable::clear();
    effectNames55.GolNameTable::clear();
    effectNames56.GolNameTable::clear();
    effectNames57.GolNameTable::clear();
    effectNames58.GolNameTable::clear();
    effectNames59.GolNameTable::clear();
    effectNames5A.GolNameTable::clear();
    effectNames5B.GolNameTable::clear();
    clearFields();
}

// EmbSets: the `.emb` sets.
void CinemaScene::readEmbSets(GolFileParser* parser) {
    u32 i;

    if (embs != NULL) {
        parser->parseError(0x12);
    }
    parser->expectToken(TOKEN_OPEN_BRACKET);
    if ((embCount = parser->readInt()) == 0) {
        parser->parseError(4);
    }
    parser->expectToken(TOKEN_CLOSE_BRACKET);
    parser->expectToken(TOKEN_OPEN_BRACE);
    Heap_PushId(gCinemaSceneHeapId);
    embs = new ParticleEffectSet[embCount];
    mafs = new MaterialAnim[embCount];
    Heap_PopId();
    embNames = new char[embCount][9];
    if (embs == NULL || mafs == NULL || embNames == NULL) {
        __assert("", 0, 0, 0);
    }
    i = 0;
    while (1) {
        if (i >= embCount) {
            break;
        }
        parser->nextToken();
        strncpy(embNames[i], (char*)parser->stringValue, 8);
        embNames[i][8] = '\0';
        i++;
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

// StringTables: the string tables (".srf").
void CinemaScene::readStringTables(GolFileParser* parser) {
    u32 i;

    if (stringTables != NULL) {
        parser->parseError(0x12);
    }
    parser->expectToken(TOKEN_OPEN_BRACKET);
    if ((stringTableCount = parser->readInt()) == 0) {
        parser->parseError(4);
    }
    parser->expectToken(TOKEN_CLOSE_BRACKET);
    parser->expectToken(TOKEN_OPEN_BRACE);
    Heap_PushId(gCinemaSceneHeapId);
    stringTables = new GolStringTable[stringTableCount];
    Heap_PopId();
    stringTableNames = new char[stringTableCount][13];
    if (stringTables == NULL || stringTableNames == NULL) {
        __assert("", 0, 0, 0);
    }
    i = 0;
    while (1) {
        if (i >= stringTableCount) {
            break;
        }
        parser->nextToken();
        strncpy(stringTableNames[i], (char*)parser->stringValue, 8);
        stringTableNames[i][8] = '\0';
        strcat(stringTableNames[i], ".srf");
        stringTables[i].init();
        i++;
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

// Loads the string tables.
void CinemaScene::loadStringTables() {
    u32 i;

    if (stringTableNames != NULL) {
        for (i = 0; i < stringTableCount; i++) {
            char msg[0x30];

            stringTables[i].init();
            if (!stringTables[i].load(stringTableNames[i])) {
                strcpy(msg, "Unable to open: ");
                strcat(msg, stringTableNames[i]);
                __assert("", 0, 0, 0);
            }
        }
        delete[] stringTableNames;
        stringTableNames = NULL;
    }
}

// SoundBanks: the sound banks.
void CinemaScene::readSoundBanks(GolFileParser* parser) {
    u32 i;

    if (soundBanks != NULL) {
        parser->parseError(0x12);
    }
    parser->expectToken(TOKEN_OPEN_BRACKET);
    if ((soundBankCount = parser->readInt()) == 0) {
        parser->parseError(4);
    }
    parser->expectToken(TOKEN_CLOSE_BRACKET);
    parser->expectToken(TOKEN_OPEN_BRACE);
    Heap_PushId(gCinemaSceneHeapId);
    soundBanks = new MusSoundBank*[soundBankCount];
    Heap_PopId();
    if (soundBanks == NULL) {
        __assert("", 0, 0, 0);
    }
    soundBankNames = new char[soundBankCount][9];
    if (soundBankNames == NULL) {
        __assert("", 0, 0, 0);
    }
    i = 0;
    while (1) {
        if (i >= soundBankCount) {
            break;
        }
        parser->nextToken();
        strncpy(soundBankNames[i], (char*)parser->stringValue, 8);
        soundBankNames[i][8] = '\0';
        soundBanks[i] = sound->createSoundBank();
        i++;
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

// Fonts: the fonts.
void CinemaScene::readFonts(GolFileParser* parser) {
    u32 i;

    if (fonts != NULL) {
        parser->parseError(0x12);
    }
    parser->expectToken(TOKEN_OPEN_BRACKET);
    if ((fontCount = parser->readInt()) == 0) {
        parser->parseError(4);
    }
    parser->expectToken(TOKEN_CLOSE_BRACKET);
    parser->expectToken(TOKEN_OPEN_BRACE);
    Heap_PushId(gCinemaSceneHeapId);
    fonts = new N64FontSet*[fontCount];
    Heap_PopId();
    fontNames = new char[fontCount][9];
    if (fonts == NULL || fontNames == NULL) {
        __assert("", 0, 0, 0);
    }
    i = 0;
    while (1) {
        if (i >= fontCount) {
            break;
        }
        parser->nextToken();
        strncpy(fontNames[i], (char*)parser->stringValue, 8);
        fontNames[i][8] = '\0';
        i++;
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

// ImageSets: the image sets.
void CinemaScene::readImageSets(GolFileParser* parser) {
    u32 i;

    if (images != NULL) {
        parser->parseError(0x12);
    }
    parser->expectToken(TOKEN_OPEN_BRACKET);
    if ((imageCount = parser->readInt()) == 0) {
        parser->parseError(4);
    }
    parser->expectToken(TOKEN_CLOSE_BRACKET);
    parser->expectToken(TOKEN_OPEN_BRACE);
    Heap_PushId(gCinemaSceneHeapId);
    images = new N64TiledSurfaceSet*[imageCount];
    Heap_PopId();
    imageNames = new char[imageCount][9];
    if (images == NULL || imageNames == NULL) {
        __assert("", 0, 0, 0);
    }
    i = 0;
    while (1) {
        if (i >= imageCount) {
            break;
        }
        parser->nextToken();
        strncpy(imageNames[i], (char*)parser->stringValue, 8);
        imageNames[i][8] = '\0';
        i++;
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

// ColorRamp: cinema_color_ramp's elements.
void CinemaScene::readColorRamps(GolFileParser* parser) {
    u32 i;

    if (elems2B != NULL) {
        parser->parseError(0x12);
    }
    parser->expectToken(TOKEN_OPEN_BRACKET);
    if ((count2B = parser->readInt()) == 0) {
        parser->parseError(4);
    }
    parser->expectToken(TOKEN_CLOSE_BRACKET);
    parser->expectToken(TOKEN_OPEN_BRACE);
    names2B.GolNameTable::init(count2B);
    Heap_PushId(gCinemaSceneHeapId);
    elems2B = new CinemaColorRamp[count2B];
    Heap_PopId();
    if (elems2B == NULL) {
        __assert("", 0, 0, 0);
    }
    for (i = 0; i < count2B; i++) {
        char name[8];

        parser->expectToken(CEB_ColorRamp);
        parser->nextToken();
        strncpy(name, (char*)parser->stringValue, 8);
        names2B.addName(name, &elems2B[i]);
        elems2B[i].parseRamp(parser, this);
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

// Sound: cinema_sound's elements.
void CinemaScene::readSounds(GolFileParser* parser) {
    u32 i;

    if (elems2F != NULL) {
        parser->parseError(0x12);
    }
    parser->expectToken(TOKEN_OPEN_BRACKET);
    if ((count2F = parser->readInt()) == 0) {
        parser->parseError(4);
    }
    parser->expectToken(TOKEN_CLOSE_BRACKET);
    parser->expectToken(TOKEN_OPEN_BRACE);
    names2F.GolNameTable::init(count2F);
    Heap_PushId(gCinemaSceneHeapId);
    elems2F = new CinemaSound[count2F];
    Heap_PopId();
    if (elems2F == NULL) {
        __assert("", 0, 0, 0);
    }
    for (i = 0; i < count2F; i++) {
        char name[8];

        parser->expectToken(CEB_Sound);
        parser->nextToken();
        strncpy(name, (char*)parser->stringValue, 8);
        names2F.addName(name, &elems2F[i]);
        elems2F[i].parseSound(parser, this);
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

// PositionalSound: cinema_positional_sound's elements.
void CinemaScene::readPositionalSounds(GolFileParser* parser) {
    u32 i;

    if (elems36 != NULL) {
        parser->parseError(0x12);
    }
    parser->expectToken(TOKEN_OPEN_BRACKET);
    if ((count36 = parser->readInt()) == 0) {
        parser->parseError(4);
    }
    parser->expectToken(TOKEN_CLOSE_BRACKET);
    parser->expectToken(TOKEN_OPEN_BRACE);
    names36.GolNameTable::init(count36);
    Heap_PushId(gCinemaSceneHeapId);
    elems36 = new CinemaPositionalSound[count36];
    Heap_PopId();
    if (elems36 == NULL) {
        __assert("", 0, 0, 0);
    }
    for (i = 0; i < count36; i++) {
        char name[8];

        parser->expectToken(CEB_PositionalSound);
        parser->nextToken();
        strncpy(name, (char*)parser->stringValue, 8);
        names36.addName(name, &elems36[i]);
        elems36[i].parsePositional(parser, this);
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

// Particles: cinema_particles's elements.
void CinemaScene::readParticles(GolFileParser* parser) {
    u32 i;

    if (elems3C != NULL) {
        parser->parseError(0x12);
    }
    parser->expectToken(TOKEN_OPEN_BRACKET);
    if ((count3C = parser->readInt()) == 0) {
        parser->parseError(4);
    }
    parser->expectToken(TOKEN_CLOSE_BRACKET);
    parser->expectToken(TOKEN_OPEN_BRACE);
    names3C.GolNameTable::init(count3C);
    Heap_PushId(gCinemaSceneHeapId);
    elems3C = new CinemaParticles[count3C];
    Heap_PopId();
    if (elems3C == NULL) {
        __assert("", 0, 0, 0);
    }
    for (i = 0; i < count3C; i++) {
        char name[8];

        parser->expectToken(CEB_Particles);
        parser->nextToken();
        strncpy(name, (char*)parser->stringValue, 8);
        names3C.addName(name, &elems3C[i]);
        elems3C[i].parseParticles(parser, this);
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

// Fade: cinema_fade's elements, with screen_fade_pool's object for them.
void CinemaScene::readFades(GolFileParser* parser) {
    u32 i;

    if (elems60 != NULL) {
        parser->parseError(0x12);
    }
    parser->expectToken(TOKEN_OPEN_BRACKET);
    if ((count60 = parser->readInt()) == 0) {
        parser->parseError(4);
    }
    parser->expectToken(TOKEN_CLOSE_BRACKET);
    parser->expectToken(TOKEN_OPEN_BRACE);
    names60.GolNameTable::init(count60);
    Heap_PushId(gCinemaSceneHeapId);
    elems60 = new CinemaFade[count60];
    unk64 = new ScreenFadePool();
    Heap_PopId();
    if (elems60 == NULL) {
        __assert("", 0, 0, 0);
    }
    if (unk64 == NULL) {
        __assert("", 0, 0, 0);
    }
    unk64->init(2);
    for (i = 0; i < count60; i++) {
        char name[8];

        parser->expectToken(CEB_Fade);
        parser->nextToken();
        strncpy(name, (char*)parser->stringValue, 8);
        names60.addName(name, &elems60[i]);
        elems60[i].parseFade(parser, this, unk64, device);
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

// Text: cinema_text's elements.
void CinemaScene::readTexts(GolFileParser* parser) {
    u32 i;

    if (elems3F != NULL) {
        parser->parseError(0x12);
    }
    parser->expectToken(TOKEN_OPEN_BRACKET);
    if ((count3F = parser->readInt()) == 0) {
        parser->parseError(4);
    }
    parser->expectToken(TOKEN_CLOSE_BRACKET);
    parser->expectToken(TOKEN_OPEN_BRACE);
    names3F.GolNameTable::init(count3F);
    Heap_PushId(gCinemaSceneHeapId);
    elems3F = new CinemaText[count3F];
    Heap_PopId();
    if (elems3F == NULL) {
        __assert("", 0, 0, 0);
    }
    for (i = 0; i < count3F; i++) {
        char name[8];

        parser->expectToken(CEB_Text);
        parser->nextToken();
        strncpy(name, (char*)parser->stringValue, 8);
        names3F.addName(name, &elems3F[i]);
        elems3F[i].parseText(parser, this, device);
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

// Image: cinema_screen_element's elements.
void CinemaScene::readImages(GolFileParser* parser) {
    u32 i;

    if (elems4D != NULL) {
        parser->parseError(0x12);
    }
    parser->expectToken(TOKEN_OPEN_BRACKET);
    if ((count4D = parser->readInt()) == 0) {
        parser->parseError(4);
    }
    parser->expectToken(TOKEN_CLOSE_BRACKET);
    parser->expectToken(TOKEN_OPEN_BRACE);
    names4D.GolNameTable::init(count4D);
    Heap_PushId(gCinemaSceneHeapId);
    elems4D = new CinemaImage[count4D];
    Heap_PopId();
    if (elems4D == NULL) {
        __assert("", 0, 0, 0);
    }
    for (i = 0; i < count4D; i++) {
        char name[8];

        parser->expectToken(CEB_Image);
        parser->nextToken();
        strncpy(name, (char*)parser->stringValue, 8);
        names4D.addName(name, &elems4D[i]);
        elems4D[i].parseImage(parser, this, device);
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

// OnEventStart..OnLightStop: effects, each `token { name { kind On|Off element } }`: effects of
// one name are linked from the first; each switches an element of `kind` found by name.
void CinemaScene::readEffects(GolFileParser* parser, s32 token, u32* count,
                                 CinemaEffect** effects, GolNameTable* names) {
    s32 on = 0;
    CinemaElement* target = NULL;
    u32 n;
    CinemaEffect* arr;
    CinemaEffect* e;
    CinemaEffect* end;

    if (*effects != NULL) {
        parser->parseError(0x12);
    }
    parser->expectToken(TOKEN_OPEN_BRACKET);
    if ((n = parser->readInt()) == 0) {
        parser->parseError(4);
    }
    parser->expectToken(TOKEN_CLOSE_BRACKET);
    parser->expectToken(TOKEN_OPEN_BRACE);
    *count = n;
    names->init(n);
    Heap_PushId(gCinemaSceneHeapId);
    arr = new CinemaEffect[n];
    Heap_PopId();
    if (arr == NULL) {
        __assert("", 0, 0, 0);
    }
    *effects = arr;
    e = arr;
    for (end = e + n; e < end; e++) {
        char name[8];
        char targetName[8];
        char msg[0x40];
        CinemaEffect* first;
        s32 kind;
        s32 state;

        parser->expectToken(token);
        parser->nextToken();
        strncpy(name, (char*)parser->stringValue, 8);
        first = (CinemaEffect*)names->findByName(name);
        if (first != NULL) {
            e->next = first->next;
            first->next = e;
        } else {
            names->addName(name, e);
        }
        parser->expectToken(TOKEN_OPEN_BRACE);
        kind = parser->nextToken();
        state = parser->nextToken();
        if (state == CEB_On) {
            on = 1;
        } else if (state == CEB_Off) {
            on = 0;
        } else {
            parser->parseError(0x13);
        }
        parser->nextToken();
        strncpy(targetName, (char*)parser->stringValue, 8);
        switch (kind) {
            case CEB_ColorRamp:
                target = (CinemaElement*)names2B.findByName(targetName);
                break;
            case CEB_Sound:
                target = (CinemaElement*)names2F.findByName(targetName);
                break;
            case CEB_PositionalSound:
                target = (CinemaElement*)names36.findByName(targetName);
                break;
            case CEB_Particles:
                target = (CinemaElement*)names3C.findByName(targetName);
                break;
            case CEB_Fade:
                target = (CinemaElement*)names60.findByName(targetName);
                break;
            case CEB_Text:
                target = (CinemaElement*)names3F.findByName(targetName);
                break;
            case CEB_Image:
                target = (CinemaElement*)names4D.findByName(targetName);
                break;
            default:
                parser->parseError(0);
                break;
        }
        if (target == NULL) {
            strncpy(msg, targetName, 8);
            msg[8] = '\0';
            strcat(msg, ": Unable to find effect");
            __assert("", 0, 0, 0);
        }
        e->bind(on, target);
        parser->expectToken(TOKEN_CLOSE_BRACE);
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

// Advances the elements by `dt` milliseconds.
void CinemaScene::update(s32 dt) {
    u32 i;

    if (platform != NULL) {
        f32 t = dt * 0.001f;

        for (i = 0; i < count2B; i++) {
            elems2B[i].update(t);
        }
        for (i = 0; i < count2F; i++) {
            elems2F[i].update();
        }
        for (i = 0; i < count36; i++) {
            elems36[i].updatePositional();
        }
        for (i = 0; i < embCount; i++) {
            embs[i].update(dt);
        }
        for (i = 0; i < count3F; i++) {
            elems3F[i].update(t);
        }
        for (i = 0; i < count4D; i++) {
            elems4D[i].update(t);
        }
        for (i = 0; i < count3C; i++) {
            elems3C[i].update(dt);
        }
        if (unk64 != NULL) {
            unk64->update(dt);
        }
    }
}

static inline void vec3_cross(Vec3f* a, Vec3f* b, Vec3f* out) {
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

// Puts the listener at the camera, facing along it.
void CinemaScene::placeListener(GolCameraBase* camera) {
    Vec3f pos;
    Vec3f up;
    Vec3f dir;
    SoundListener* l;

    camera->node->getPosition(&pos.x);
    camera->node->getForward(&up.x);
    camera->node->getUp(&dir.x);
    l = &listener;
    dir.x = -dir.x;
    dir.y = -dir.y;
    dir.z = -dir.z;
    listener.pos = pos;
    l->unk44 = 1;
    listener.unk18 = up;
    listener.unk24 = dir;
    vec3_cross(&listener.unk24, &listener.unk18, &listener.unk30);
    vec3_normalize(&listener.unk30, &listener.unk30);
    l->unk44 = 1;
}

// Puts every element back in its start state.
void CinemaScene::stopElements() {
    u32 i;

    for (i = 0; i < count2B; i++) {
        elems2B[i].stop();
    }
    for (i = 0; i < count2F; i++) {
        elems2F[i].stop();
    }
    for (i = 0; i < count36; i++) {
        elems36[i].stop();
    }
    for (i = 0; i < count3F; i++) {
        elems3F[i].stop();
    }
    for (i = 0; i < count4D; i++) {
        elems4D[i].stop();
    }
}

void CinemaScene_SetHeapId(s32 heap) {
    gCinemaSceneHeapId = heap;
}

// String table `i`; table 0 can be replaced (setStringTable0).
GolStringTable* CinemaScene::getStringTable(u32 i) {
    if (i == 0 && stringTable0 != NULL) {
        return stringTable0;
    }
    return &stringTables[i];
}

void* CinemaScene::findBspModel(const char* name) {
    return movies->findBspModel(name);
}

void* CinemaScene::findJointedModel(const char* name) {
    return movies->findJointedModel(name);
}

void* CinemaScene::findModel(const char* name) {
    return movies->findModel(name);
}

// Draws the image and text elements.
void CinemaScene::drawScreen(GolRenderDevice* device) {
    u32 i;

    if (platform != NULL) {
        device->disableZBuffer(0);
        for (i = 0; i < count4D; i++) {
            elems4D[i].draw(device);
        }
        for (i = 0; i < count3F; i++) {
            elems3F[i].draw(device);
        }
        if (unk64 != NULL) {
            unk64->draw(device);
        }
        device->enableZBuffer();
    }
}

void CinemaScene::drawEffects(GolRenderDevice* device) {
    u32 i;

    if (platform != NULL) {
        for (i = 0; i < embCount; i++) {
            embs[i].draw(device);
        }
    }
}

void CinemaScene::drawEffectsLate(GolRenderDevice* device) {
    u32 i;

    if (platform != NULL) {
        placeListener(device->unk8);
        for (i = 0; i < embCount; i++) {
            embs[i].drawLate(device);
        }
    }
}

// The effect slots: run every effect of `name` of one kind.
void CinemaScene::onLightStop(Movie* movie, MovieEvent* ev, MovieLightEvent* self) {
    GolNameTable* names = &effectNames5B;

    if (names->entries != NULL) {
        CinemaEffect* e = (CinemaEffect*)names->findByName(ev->name);

        while (1) {
            if (e == NULL) {
                break;
            }
            e->onLightEvent(self);
            e = e->next;
        }
    }
}

void CinemaScene::onLightStart(Movie* movie, MovieEvent* ev, MovieLightEvent* self) {
    GolNameTable* names = &effectNames5A;

    if (names->entries != NULL) {
        CinemaEffect* e = (CinemaEffect*)names->findByName(ev->name);

        while (1) {
            if (e == NULL) {
                break;
            }
            e->onLightEvent(self);
            e = e->next;
        }
    }
}

void CinemaScene::onAmbientStop(Movie* movie, MovieEvent* ev, MovieAmbientEvent* self) {
    GolNameTable* names = &effectNames59;

    if (names->entries != NULL) {
        CinemaEffect* e = (CinemaEffect*)names->findByName(ev->name);

        while (1) {
            if (e == NULL) {
                break;
            }
            e->onAmbientEvent(self);
            e = e->next;
        }
    }
}

void CinemaScene::onAmbientStart(Movie* movie, MovieEvent* ev, MovieAmbientEvent* self) {
    GolNameTable* names = &effectNames58;

    if (names->entries != NULL) {
        CinemaEffect* e = (CinemaEffect*)names->findByName(ev->name);

        while (1) {
            if (e == NULL) {
                break;
            }
            e->onAmbientEvent(self);
            e = e->next;
        }
    }
}

void CinemaScene::onPlacementStop(Movie* movie, MovieEvent* ev, MoviePlacementEvent* self) {
    GolNameTable* names = &effectNames57;

    if (names->entries != NULL) {
        CinemaEffect* e = (CinemaEffect*)names->findByName(ev->name);

        while (1) {
            if (e == NULL) {
                break;
            }
            e->onPlaceEvent(self);
            e = e->next;
        }
    }
}

void CinemaScene::onPlacementStart(Movie* movie, MovieEvent* ev, MoviePlacementEvent* self) {
    GolNameTable* names = &effectNames56;

    if (names->entries != NULL) {
        CinemaEffect* e = (CinemaEffect*)names->findByName(ev->name);

        while (1) {
            if (e == NULL) {
                break;
            }
            e->onPlaceEvent(self);
            e = e->next;
        }
    }
}

void CinemaScene::onModelStop(Movie* movie, MovieEvent* ev, MovieModelEvent* self) {
    GolNameTable* names = &effectNames55;

    if (names->entries != NULL) {
        CinemaEffect* e = (CinemaEffect*)names->findByName(ev->name);

        while (1) {
            if (e == NULL) {
                break;
            }
            e->onModelEvent(self);
            e = e->next;
        }
    }
}

void CinemaScene::onModelStart(Movie* movie, MovieEvent* ev, MovieModelEvent* self) {
    GolNameTable* names = &effectNames54;

    if (names->entries != NULL) {
        CinemaEffect* e = (CinemaEffect*)names->findByName(ev->name);

        while (1) {
            if (e == NULL) {
                break;
            }
            e->onModelEvent(self);
            e = e->next;
        }
    }
}

void CinemaScene::onCameraStop(Movie* movie, MovieEvent* ev, MovieCameraEvent* self) {
    GolNameTable* names = &effectNames53;

    if (names->entries != NULL) {
        CinemaEffect* e = (CinemaEffect*)names->findByName(ev->name);

        while (1) {
            if (e == NULL) {
                break;
            }
            e->onCameraEvent(self);
            e = e->next;
        }
    }
}

void CinemaScene::onCameraStart(Movie* movie, MovieEvent* ev, MovieCameraEvent* self) {
    GolNameTable* names = &effectNames52;

    if (names->entries != NULL) {
        CinemaEffect* e = (CinemaEffect*)names->findByName(ev->name);

        while (1) {
            if (e == NULL) {
                break;
            }
            e->onCameraEvent(self);
            e = e->next;
        }
    }
}

void CinemaScene::onEventStop(Movie* movie, MovieEvent* ev, MovieEvent* self) {
    GolNameTable* names = &effectNames51;

    if (names->entries != NULL) {
        CinemaEffect* e = (CinemaEffect*)names->findByName(ev->name);

        while (1) {
            if (e == NULL) {
                break;
            }
            e->onEvent();
            e = e->next;
        }
    }
}

void CinemaScene::onEventStart(Movie* movie, MovieEvent* ev, MovieEvent* self) {
    GolNameTable* names = &effectNames50;

    if (names->entries != NULL) {
        CinemaEffect* e = (CinemaEffect*)names->findByName(ev->name);

        while (1) {
            if (e == NULL) {
                break;
            }
            e->onEvent();
            e = e->next;
        }
    }
}

void CinemaScene::bindImages() {
    u32 i;

    for (i = 0; i < count4D; i++) {
        elems4D[i].bindImage(device);
    }
}

void CinemaScene::bindTexts() {
    u32 i;

    for (i = 0; i < count3F; i++) {
        elems3F[i].bindText(this, device);
    }
}

// Makes and loads the image sets.
void CinemaScene::loadImageSets(s32 binary) {
    u32 i;

    if (imageNames != NULL) {
        for (i = 0; i < imageCount; i++) {
            images[i] = platform->createTiledSurfaceSet();
            images[i]->load(device, imageNames[i], binary);
        }
        delete[] imageNames;
        imageNames = NULL;
    }
}

// Makes and loads the fonts.
void CinemaScene::loadFonts(s32 binary) {
    u32 i;

    if (fontNames != NULL) {
        for (i = 0; i < fontCount; i++) {
            fonts[i] = platform->createFontSet();
            fonts[i]->load(device, fontNames[i], binary);
        }
        delete[] fontNames;
        fontNames = NULL;
    }
}

// Loads the sound banks.
void CinemaScene::loadSoundBanks() {
    u32 i;

    if (soundBankNames != NULL) {
        for (i = 0; i < soundBankCount; i++) {
            soundBanks[i]->load(soundBankNames[i]);
        }
        delete[] soundBankNames;
        soundBankNames = NULL;
    }
}

// Loads the `.emb` sets and their resources.
void CinemaScene::loadEmbSets(s32 binary) {
    u32 i;

    if (embNames != NULL) {
        for (i = 0; i < embCount; i++) {
            mafs[i].load(device, embNames[i], binary);
            embs[i].load(3, platform, device, &mafs[i], embNames[i], binary);
        }
        delete[] embNames;
        embNames = NULL;
    }
}

s32 CinemaScene::fileExists(const char* name, const char* ext) {
    return ::fileExists(name, ext);
}
