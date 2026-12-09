#pragma implementation "cinema_sound.h"
#include "common.h"
#include "types/cinema_sound.h"
#include "types/cinema_scene.h"
#include "types/gol_file_parser.h"
#include "types/audio.h"
#include "types/mus_sound_voice.h"

// Starts the effect on a voice of the bank.
void CinemaSound::begin() {
    if (voice == NULL) {
        voice = bank->createVoice(effect);
        voice->setVolume(volume);
        voice->setPan(pan);
        voice->setPitch(pitch);
        voice->setPriority(priority);
        voice->start(loop);
    }
}

// Stops the element once its voice has finished.
void CinemaSound::update() {
    if (voice != NULL && voice->isPlaying() == 0) {
        stop();
    }
}

// Gives the voice back to the bank.
void CinemaSound::stop() {
    if (voice != NULL) {
        bank->destroyVoice(voice);
        voice = NULL;
    }
}

// The rest is emitted after the vtable, in reverse order of definition, with the implicit
// destructor (_._11CinemaSound) last.

inline s32 CinemaSound::hasBank() {
    return bank != NULL;
}

inline CinemaSound::CinemaSound() {
    initSound();
}

inline void CinemaSound::initSound() {
    bank = NULL;
    voice = NULL;
    priority = 0;
    pan = 0.0f;
    loop = 0;
    effect = 0;
    volume = 1.0f;
    pitch = 1.0f;
}

// Parses the element's block; a sound element needs a bank.
inline void CinemaSound::parseSound(GolFileParser* parser, CinemaScene* player) {
    s32 token;

    if (bank != NULL) {
        resetSound();
    }
    parser->expectToken(5);
    while ((token = parser->nextToken()) != 6) {
        if (!parseSoundToken(parser, player, token)) {
            parser->parseError(0);
        }
    }
    if (bank == NULL) {
        parser->parseError(0x13);
    }
}

// Parses one of the sound tokens (0x30..0x35); FALSE for any other.
inline s32 CinemaSound::parseSoundToken(GolFileParser* parser, CinemaScene* player, s32 token) {
    u32 index;

    switch (token) {
        case 0x30:
            index = parser->readInt();
            if (index >= player->soundBankCount) {
                parser->parseError(0xF);
            }
            bank = player->soundBanks[index];
            effect = parser->readInt();
            break;
        case 0x31:
            priority = parser->readInt();
            break;
        case 0x32:
            volume = parser->readFloat();
            break;
        case 0x33:
            pitch = parser->readFloat();
            break;
        case 0x34:
            pan = parser->readFloat();
            break;
        case 0x35:
            loop = 1;
            break;
        default:
            return FALSE;
    }
    return TRUE;
}

inline void CinemaSound::resetSound() {
    bank = NULL;
    voice = NULL;
    priority = 0;
    pan = 0.0f;
    loop = 0;
    effect = 0;
    volume = 1.0f;
    pitch = 1.0f;
    reset();
}
