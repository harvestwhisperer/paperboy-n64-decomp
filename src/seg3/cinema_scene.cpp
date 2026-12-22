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
s32 CinemaScene::isLoaded() {
    return platform != NULL;
}

u32 CinemaScene::getSoundBankCount() {
    return soundBankCount;
}

MusSoundBank* CinemaScene::getSoundBank(u32 i) {
    return soundBanks[i];
}

u32 CinemaScene::getStringTableCount() {
    return stringTableCount;
}

u32 CinemaScene::getEmbSetCount() {
    return embCount;
}

ParticleEffectSet* CinemaScene::getEmbSet(u32 i) {
    return &embs[i];
}

CinemaText* CinemaScene::findText(const char* name) {
    return (CinemaText*)textNames.findByName(name);
}

GolStringTable* CinemaScene::getStringTable0() {
    return stringTable0;
}

void CinemaScene::setStringTable0(GolStringTable* table) {
    stringTable0 = table;
}

u32 CinemaScene::getTextCount() {
    return textCount;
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
    fadePool = NULL;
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
    colorRampCount = 0;
    colorRamps = NULL;
    soundCount = 0;
    sounds = NULL;
    positionalSoundCount = 0;
    positionalSounds = NULL;
    particlesCount = 0;
    particleElems = NULL;
    fadeCount = 0;
    fades = NULL;
    textCount = 0;
    texts = NULL;
    imageElemCount = 0;
    imageElems = NULL;
    onEventStartCount = 0;
    onEventStartEffects = NULL;
    onEventStopCount = 0;
    onEventStopEffects = NULL;
    onCameraStartCount = 0;
    onCameraStartEffects = NULL;
    onCameraStopCount = 0;
    onCameraStopEffects = NULL;
    onModelStartCount = 0;
    onModelStartEffects = NULL;
    onModelStopCount = 0;
    onModelStopEffects = NULL;
    onPlacementStartCount = 0;
    onPlacementStartEffects = NULL;
    onPlacementStopCount = 0;
    onPlacementStopEffects = NULL;
    onAmbientStartCount = 0;
    onAmbientStartEffects = NULL;
    onAmbientStopCount = 0;
    onAmbientStopEffects = NULL;
    onLightStartCount = 0;
    onLightStartEffects = NULL;
    onLightStopCount = 0;
    onLightStopEffects = NULL;
    stringTable0 = NULL;
}

// Whether `name` + `ext` is a file.
s32 CinemaScene::fileExists(const char* name, const char* ext) {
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
        if (!fileExists(name, ".ceb")) {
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
        if (!fileExists(name, parser->getExtension())) {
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
                readEffects(parser, CEB_OnEventStart, &onEventStartCount, &onEventStartEffects, &onEventStartNames);
                break;
            case CEB_OnEventStop:
                readEffects(parser, CEB_OnEventStop, &onEventStopCount, &onEventStopEffects, &onEventStopNames);
                break;
            case CEB_OnCameraStart:
                readEffects(parser, CEB_OnCameraStart, &onCameraStartCount, &onCameraStartEffects, &onCameraStartNames);
                break;
            case CEB_OnCameraStop:
                readEffects(parser, CEB_OnCameraStop, &onCameraStopCount, &onCameraStopEffects, &onCameraStopNames);
                break;
            case CEB_OnModelStart:
                readEffects(parser, CEB_OnModelStart, &onModelStartCount, &onModelStartEffects, &onModelStartNames);
                break;
            case CEB_OnModelStop:
                readEffects(parser, CEB_OnModelStop, &onModelStopCount, &onModelStopEffects, &onModelStopNames);
                break;
            case CEB_OnPlacementStart:
                readEffects(parser, CEB_OnPlacementStart, &onPlacementStartCount, &onPlacementStartEffects, &onPlacementStartNames);
                break;
            case CEB_OnPlacementStop:
                readEffects(parser, CEB_OnPlacementStop, &onPlacementStopCount, &onPlacementStopEffects, &onPlacementStopNames);
                break;
            case CEB_OnAmbientStart:
                readEffects(parser, CEB_OnAmbientStart, &onAmbientStartCount, &onAmbientStartEffects, &onAmbientStartNames);
                break;
            case CEB_OnAmbientStop:
                readEffects(parser, CEB_OnAmbientStop, &onAmbientStopCount, &onAmbientStopEffects, &onAmbientStopNames);
                break;
            case CEB_OnLightStart:
                readEffects(parser, CEB_OnLightStart, &onLightStartCount, &onLightStartEffects, &onLightStartNames);
                break;
            case CEB_OnLightStop:
                readEffects(parser, CEB_OnLightStop, &onLightStopCount, &onLightStopEffects, &onLightStopNames);
                break;
            default:
                parser->parseError(PARSEERR_SYNTAX);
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
    delete[] colorRamps;
    delete[] sounds;
    delete[] positionalSounds;
    delete[] particleElems;
    delete fadePool;
    delete[] fades;
    delete[] texts;
    delete[] imageElems;
    delete[] onEventStartEffects;
    delete[] onEventStopEffects;
    delete[] onCameraStartEffects;
    delete[] onCameraStopEffects;
    delete[] onModelStartEffects;
    delete[] onModelStopEffects;
    delete[] onPlacementStartEffects;
    delete[] onPlacementStopEffects;
    delete[] onAmbientStartEffects;
    delete[] onAmbientStopEffects;
    delete[] onLightStartEffects;
    delete[] onLightStopEffects;
    colorRampNames.GolNameTable::clear();
    soundNames.GolNameTable::clear();
    positionalSoundNames.GolNameTable::clear();
    particlesNames.GolNameTable::clear();
    fadeNames.GolNameTable::clear();
    textNames.GolNameTable::clear();
    imageElemNames.GolNameTable::clear();
    onEventStartNames.GolNameTable::clear();
    onEventStopNames.GolNameTable::clear();
    onCameraStartNames.GolNameTable::clear();
    onCameraStopNames.GolNameTable::clear();
    onModelStartNames.GolNameTable::clear();
    onModelStopNames.GolNameTable::clear();
    onPlacementStartNames.GolNameTable::clear();
    onPlacementStopNames.GolNameTable::clear();
    onAmbientStartNames.GolNameTable::clear();
    onAmbientStopNames.GolNameTable::clear();
    onLightStartNames.GolNameTable::clear();
    onLightStopNames.GolNameTable::clear();
    clearFields();
}

// EmbSets: the `.emb` sets.
void CinemaScene::readEmbSets(GolFileParser* parser) {
    u32 i;

    if (embs != NULL) {
        parser->parseError(PARSEERR_UNEXPECTED_KEYWORD);
    }
    parser->expectToken(TOKEN_OPEN_BRACKET);
    if ((embCount = parser->readInt()) == 0) {
        parser->parseError(PARSEERR_EXPECTED_INT);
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
        parser->parseError(PARSEERR_UNEXPECTED_KEYWORD);
    }
    parser->expectToken(TOKEN_OPEN_BRACKET);
    if ((stringTableCount = parser->readInt()) == 0) {
        parser->parseError(PARSEERR_EXPECTED_INT);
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
            char msg[48];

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
        parser->parseError(PARSEERR_UNEXPECTED_KEYWORD);
    }
    parser->expectToken(TOKEN_OPEN_BRACKET);
    if ((soundBankCount = parser->readInt()) == 0) {
        parser->parseError(PARSEERR_EXPECTED_INT);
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
        parser->parseError(PARSEERR_UNEXPECTED_KEYWORD);
    }
    parser->expectToken(TOKEN_OPEN_BRACKET);
    if ((fontCount = parser->readInt()) == 0) {
        parser->parseError(PARSEERR_EXPECTED_INT);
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
        parser->parseError(PARSEERR_UNEXPECTED_KEYWORD);
    }
    parser->expectToken(TOKEN_OPEN_BRACKET);
    if ((imageCount = parser->readInt()) == 0) {
        parser->parseError(PARSEERR_EXPECTED_INT);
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

    if (colorRamps != NULL) {
        parser->parseError(PARSEERR_UNEXPECTED_KEYWORD);
    }
    parser->expectToken(TOKEN_OPEN_BRACKET);
    if ((colorRampCount = parser->readInt()) == 0) {
        parser->parseError(PARSEERR_EXPECTED_INT);
    }
    parser->expectToken(TOKEN_CLOSE_BRACKET);
    parser->expectToken(TOKEN_OPEN_BRACE);
    colorRampNames.GolNameTable::init(colorRampCount);
    Heap_PushId(gCinemaSceneHeapId);
    colorRamps = new CinemaColorRamp[colorRampCount];
    Heap_PopId();
    if (colorRamps == NULL) {
        __assert("", 0, 0, 0);
    }
    for (i = 0; i < colorRampCount; i++) {
        char name[8];

        parser->expectToken(CEB_ColorRamp);
        parser->nextToken();
        strncpy(name, (char*)parser->stringValue, 8);
        colorRampNames.addName(name, &colorRamps[i]);
        colorRamps[i].parseRamp(parser, this);
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

// Sound: cinema_sound's elements.
void CinemaScene::readSounds(GolFileParser* parser) {
    u32 i;

    if (sounds != NULL) {
        parser->parseError(PARSEERR_UNEXPECTED_KEYWORD);
    }
    parser->expectToken(TOKEN_OPEN_BRACKET);
    if ((soundCount = parser->readInt()) == 0) {
        parser->parseError(PARSEERR_EXPECTED_INT);
    }
    parser->expectToken(TOKEN_CLOSE_BRACKET);
    parser->expectToken(TOKEN_OPEN_BRACE);
    soundNames.GolNameTable::init(soundCount);
    Heap_PushId(gCinemaSceneHeapId);
    sounds = new CinemaSound[soundCount];
    Heap_PopId();
    if (sounds == NULL) {
        __assert("", 0, 0, 0);
    }
    for (i = 0; i < soundCount; i++) {
        char name[8];

        parser->expectToken(CEB_Sound);
        parser->nextToken();
        strncpy(name, (char*)parser->stringValue, 8);
        soundNames.addName(name, &sounds[i]);
        sounds[i].parseSound(parser, this);
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

// PositionalSound: cinema_positional_sound's elements.
void CinemaScene::readPositionalSounds(GolFileParser* parser) {
    u32 i;

    if (positionalSounds != NULL) {
        parser->parseError(PARSEERR_UNEXPECTED_KEYWORD);
    }
    parser->expectToken(TOKEN_OPEN_BRACKET);
    if ((positionalSoundCount = parser->readInt()) == 0) {
        parser->parseError(PARSEERR_EXPECTED_INT);
    }
    parser->expectToken(TOKEN_CLOSE_BRACKET);
    parser->expectToken(TOKEN_OPEN_BRACE);
    positionalSoundNames.GolNameTable::init(positionalSoundCount);
    Heap_PushId(gCinemaSceneHeapId);
    positionalSounds = new CinemaPositionalSound[positionalSoundCount];
    Heap_PopId();
    if (positionalSounds == NULL) {
        __assert("", 0, 0, 0);
    }
    for (i = 0; i < positionalSoundCount; i++) {
        char name[8];

        parser->expectToken(CEB_PositionalSound);
        parser->nextToken();
        strncpy(name, (char*)parser->stringValue, 8);
        positionalSoundNames.addName(name, &positionalSounds[i]);
        positionalSounds[i].parsePositional(parser, this);
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

// Particles: cinema_particles's elements.
void CinemaScene::readParticles(GolFileParser* parser) {
    u32 i;

    if (particleElems != NULL) {
        parser->parseError(PARSEERR_UNEXPECTED_KEYWORD);
    }
    parser->expectToken(TOKEN_OPEN_BRACKET);
    if ((particlesCount = parser->readInt()) == 0) {
        parser->parseError(PARSEERR_EXPECTED_INT);
    }
    parser->expectToken(TOKEN_CLOSE_BRACKET);
    parser->expectToken(TOKEN_OPEN_BRACE);
    particlesNames.GolNameTable::init(particlesCount);
    Heap_PushId(gCinemaSceneHeapId);
    particleElems = new CinemaParticles[particlesCount];
    Heap_PopId();
    if (particleElems == NULL) {
        __assert("", 0, 0, 0);
    }
    for (i = 0; i < particlesCount; i++) {
        char name[8];

        parser->expectToken(CEB_Particles);
        parser->nextToken();
        strncpy(name, (char*)parser->stringValue, 8);
        particlesNames.addName(name, &particleElems[i]);
        particleElems[i].parseParticles(parser, this);
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

// Fade: cinema_fade's elements, with screen_fade_pool's object for them.
void CinemaScene::readFades(GolFileParser* parser) {
    u32 i;

    if (fades != NULL) {
        parser->parseError(PARSEERR_UNEXPECTED_KEYWORD);
    }
    parser->expectToken(TOKEN_OPEN_BRACKET);
    if ((fadeCount = parser->readInt()) == 0) {
        parser->parseError(PARSEERR_EXPECTED_INT);
    }
    parser->expectToken(TOKEN_CLOSE_BRACKET);
    parser->expectToken(TOKEN_OPEN_BRACE);
    fadeNames.GolNameTable::init(fadeCount);
    Heap_PushId(gCinemaSceneHeapId);
    fades = new CinemaFade[fadeCount];
    fadePool = new ScreenFadePool();
    Heap_PopId();
    if (fades == NULL) {
        __assert("", 0, 0, 0);
    }
    if (fadePool == NULL) {
        __assert("", 0, 0, 0);
    }
    fadePool->init(2);
    for (i = 0; i < fadeCount; i++) {
        char name[8];

        parser->expectToken(CEB_Fade);
        parser->nextToken();
        strncpy(name, (char*)parser->stringValue, 8);
        fadeNames.addName(name, &fades[i]);
        fades[i].parseFade(parser, this, fadePool, device);
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

// Text: cinema_text's elements.
void CinemaScene::readTexts(GolFileParser* parser) {
    u32 i;

    if (texts != NULL) {
        parser->parseError(PARSEERR_UNEXPECTED_KEYWORD);
    }
    parser->expectToken(TOKEN_OPEN_BRACKET);
    if ((textCount = parser->readInt()) == 0) {
        parser->parseError(PARSEERR_EXPECTED_INT);
    }
    parser->expectToken(TOKEN_CLOSE_BRACKET);
    parser->expectToken(TOKEN_OPEN_BRACE);
    textNames.GolNameTable::init(textCount);
    Heap_PushId(gCinemaSceneHeapId);
    texts = new CinemaText[textCount];
    Heap_PopId();
    if (texts == NULL) {
        __assert("", 0, 0, 0);
    }
    for (i = 0; i < textCount; i++) {
        char name[8];

        parser->expectToken(CEB_Text);
        parser->nextToken();
        strncpy(name, (char*)parser->stringValue, 8);
        textNames.addName(name, &texts[i]);
        texts[i].parseText(parser, this, device);
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

// Image: cinema_screen_element's elements.
void CinemaScene::readImages(GolFileParser* parser) {
    u32 i;

    if (imageElems != NULL) {
        parser->parseError(PARSEERR_UNEXPECTED_KEYWORD);
    }
    parser->expectToken(TOKEN_OPEN_BRACKET);
    if ((imageElemCount = parser->readInt()) == 0) {
        parser->parseError(PARSEERR_EXPECTED_INT);
    }
    parser->expectToken(TOKEN_CLOSE_BRACKET);
    parser->expectToken(TOKEN_OPEN_BRACE);
    imageElemNames.GolNameTable::init(imageElemCount);
    Heap_PushId(gCinemaSceneHeapId);
    imageElems = new CinemaImage[imageElemCount];
    Heap_PopId();
    if (imageElems == NULL) {
        __assert("", 0, 0, 0);
    }
    for (i = 0; i < imageElemCount; i++) {
        char name[8];

        parser->expectToken(CEB_Image);
        parser->nextToken();
        strncpy(name, (char*)parser->stringValue, 8);
        imageElemNames.addName(name, &imageElems[i]);
        imageElems[i].parseImage(parser, this, device);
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
        parser->parseError(PARSEERR_UNEXPECTED_KEYWORD);
    }
    parser->expectToken(TOKEN_OPEN_BRACKET);
    if ((n = parser->readInt()) == 0) {
        parser->parseError(PARSEERR_EXPECTED_INT);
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
        char msg[64];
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
            parser->parseError(PARSEERR_EXPECTED_KEYWORD);
        }
        parser->nextToken();
        strncpy(targetName, (char*)parser->stringValue, 8);
        switch (kind) {
            case CEB_ColorRamp:
                target = (CinemaElement*)colorRampNames.findByName(targetName);
                break;
            case CEB_Sound:
                target = (CinemaElement*)soundNames.findByName(targetName);
                break;
            case CEB_PositionalSound:
                target = (CinemaElement*)positionalSoundNames.findByName(targetName);
                break;
            case CEB_Particles:
                target = (CinemaElement*)particlesNames.findByName(targetName);
                break;
            case CEB_Fade:
                target = (CinemaElement*)fadeNames.findByName(targetName);
                break;
            case CEB_Text:
                target = (CinemaElement*)textNames.findByName(targetName);
                break;
            case CEB_Image:
                target = (CinemaElement*)imageElemNames.findByName(targetName);
                break;
            default:
                parser->parseError(PARSEERR_SYNTAX);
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

        for (i = 0; i < colorRampCount; i++) {
            colorRamps[i].update(t);
        }
        for (i = 0; i < soundCount; i++) {
            sounds[i].update();
        }
        for (i = 0; i < positionalSoundCount; i++) {
            positionalSounds[i].updatePositional();
        }
        for (i = 0; i < embCount; i++) {
            embs[i].update(dt);
        }
        for (i = 0; i < textCount; i++) {
            texts[i].update(t);
        }
        for (i = 0; i < imageElemCount; i++) {
            imageElems[i].update(t);
        }
        for (i = 0; i < particlesCount; i++) {
            particleElems[i].update(dt);
        }
        if (fadePool != NULL) {
            fadePool->update(dt);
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
    l->changed = 1;
    listener.forward = up;
    listener.up = dir;
    vec3_cross(&listener.up, &listener.forward, &listener.left);
    vec3_normalize(&listener.left, &listener.left);
    l->changed = 1;
}

// Puts every element back in its start state.
void CinemaScene::stopElements() {
    u32 i;

    for (i = 0; i < colorRampCount; i++) {
        colorRamps[i].stop();
    }
    for (i = 0; i < soundCount; i++) {
        sounds[i].stop();
    }
    for (i = 0; i < positionalSoundCount; i++) {
        positionalSounds[i].stop();
    }
    for (i = 0; i < textCount; i++) {
        texts[i].stop();
    }
    for (i = 0; i < imageElemCount; i++) {
        imageElems[i].stop();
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

void CinemaScene::bindTexts() {
    u32 i;

    for (i = 0; i < textCount; i++) {
        texts[i].bindText(this, device);
    }
}

void CinemaScene::bindImages() {
    u32 i;

    for (i = 0; i < imageElemCount; i++) {
        imageElems[i].bindImage(device);
    }
}

void CinemaScene::onEventStart(Movie* movie, MovieEvent* ev, MovieEvent* self) {
    GolNameTable* names = &onEventStartNames;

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

void CinemaScene::onEventStop(Movie* movie, MovieEvent* ev, MovieEvent* self) {
    GolNameTable* names = &onEventStopNames;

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

void CinemaScene::onCameraStart(Movie* movie, MovieEvent* ev, MovieCameraEvent* self) {
    GolNameTable* names = &onCameraStartNames;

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

void CinemaScene::onCameraStop(Movie* movie, MovieEvent* ev, MovieCameraEvent* self) {
    GolNameTable* names = &onCameraStopNames;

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

void CinemaScene::onModelStart(Movie* movie, MovieEvent* ev, MovieModelEvent* self) {
    GolNameTable* names = &onModelStartNames;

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

void CinemaScene::onModelStop(Movie* movie, MovieEvent* ev, MovieModelEvent* self) {
    GolNameTable* names = &onModelStopNames;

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

void CinemaScene::onPlacementStart(Movie* movie, MovieEvent* ev, MoviePlacementEvent* self) {
    GolNameTable* names = &onPlacementStartNames;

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

void CinemaScene::onPlacementStop(Movie* movie, MovieEvent* ev, MoviePlacementEvent* self) {
    GolNameTable* names = &onPlacementStopNames;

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

void CinemaScene::onAmbientStart(Movie* movie, MovieEvent* ev, MovieAmbientEvent* self) {
    GolNameTable* names = &onAmbientStartNames;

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

void CinemaScene::onAmbientStop(Movie* movie, MovieEvent* ev, MovieAmbientEvent* self) {
    GolNameTable* names = &onAmbientStopNames;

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

void CinemaScene::onLightStart(Movie* movie, MovieEvent* ev, MovieLightEvent* self) {
    GolNameTable* names = &onLightStartNames;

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

// The effect slots: run every effect of `name` of one kind.
void CinemaScene::onLightStop(Movie* movie, MovieEvent* ev, MovieLightEvent* self) {
    GolNameTable* names = &onLightStopNames;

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

void CinemaScene::drawEffectsLate(GolRenderDevice* device) {
    u32 i;

    if (platform != NULL) {
        placeListener(device->camera);
        for (i = 0; i < embCount; i++) {
            embs[i].drawLate(device);
        }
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

// Draws the image and text elements.
void CinemaScene::drawScreen(GolRenderDevice* device) {
    u32 i;

    if (platform != NULL) {
        device->disableZBuffer(0);
        for (i = 0; i < imageElemCount; i++) {
            imageElems[i].draw(device);
        }
        for (i = 0; i < textCount; i++) {
            texts[i].draw(device);
        }
        if (fadePool != NULL) {
            fadePool->draw(device);
        }
        device->enableZBuffer();
    }
}

void* CinemaScene::findModel(const char* name) {
    return movies->findModel(name);
}

void* CinemaScene::findJointedModel(const char* name) {
    return movies->findJointedModel(name);
}

void* CinemaScene::findBspModel(const char* name) {
    return movies->findBspModel(name);
}

// String table `i`; table 0 can be replaced (setStringTable0).
GolStringTable* CinemaScene::getStringTable(u32 i) {
    if (i == 0 && stringTable0 != NULL) {
        return stringTable0;
    }
    return &stringTables[i];
}

void CinemaScene_SetHeapId(s32 heap) {
    gCinemaSceneHeapId = heap;
}
