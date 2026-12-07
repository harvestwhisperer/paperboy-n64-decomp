#include "common.h"
#include "types/unk_80129C10.h"
#include "types/unk_8012D950.h"
#include "types/gol_file_parser.h"
#include "types/audio.h"
#include "types/unk_800041F0.h"

INCLUDE_RODATA("src/seg3/tu_FA860", D_80129C10);

// Starts the effect on a voice of the bank.
void Unk_80129C10::vfunc2() {
    if (voice == NULL) {
        voice = bank->vfunc6(effect);
        voice->vfunc4(volume);
        voice->vfunc5(pan);
        voice->vfunc6(pitch);
        voice->vfunc7(priority);
        voice->vfunc1(loop);
    }
}

// Stops the element once its voice has finished.
void Unk_80129C10::func_80132604() {
    if (voice != NULL && voice->vfunc3() == 0) {
        vfunc7();
    }
}

// Gives the voice back to the bank.
void Unk_80129C10::vfunc7() {
    if (voice != NULL) {
        bank->vfunc7(voice);
        voice = NULL;
    }
}

void Unk_80129C10::func_801326AC() {
    bank = NULL;
    voice = NULL;
    priority = 0;
    pan = 0.0f;
    loop = 0;
    effect = 0;
    volume = 1.0f;
    pitch = 1.0f;
    func_8012D5A4();
}

// Parses one of the sound tokens (0x30..0x35); FALSE for any other.
s32 Unk_80129C10::func_801326EC(GolFileParser* parser, Unk_8012D950* player, s32 token) {
    u32 index;

    switch (token) {
        case 0x30:
            index = parser->readInt();
            if (index >= player->bankCount) {
                parser->parseError(0xF);
            }
            bank = player->banks[index];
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

// Parses the element's block; a sound element needs a bank.
void Unk_80129C10::func_80132800(GolFileParser* parser, Unk_8012D950* player) {
    s32 token;

    if (bank != NULL) {
        func_801326AC();
    }
    parser->expectToken(5);
    while ((token = parser->nextToken()) != 6) {
        if (!func_801326EC(parser, player, token)) {
            parser->parseError(0);
        }
    }
    if (bank == NULL) {
        parser->parseError(0x13);
    }
}

void Unk_80129C10::func_801328D0() {
    bank = NULL;
    voice = NULL;
    priority = 0;
    pan = 0.0f;
    loop = 0;
    effect = 0;
    volume = 1.0f;
    pitch = 1.0f;
}

#ifdef NON_MATCHING
Unk_80129C10::Unk_80129C10() {  // differs: matches; needs its atlas name (__12Unk_80129C10)
    func_801328D0();
}
#else
INCLUDE_ASM("src/seg3/tu_FA860", func_801328FC);
#endif

s32 Unk_80129C10::func_80132938() {
    return bank != NULL;
}

// The compiler's implicit destructor (_._12Unk_80129C10), emitted with the vtable.
INCLUDE_ASM("src/seg3/tu_FA860", func_80132944);
