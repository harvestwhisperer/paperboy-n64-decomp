#include "common.h"
#include "types/unk_80129D60.h"
#include "types/unk_801346BC.h"
#include "types/unk_8013419C.h"
#include "types/gol_file_parser.h"
#include "types/render/gol_render_device.h"

// Parses the element's block: duration (0x61), direction (0x62), material name (0x65), colour
// (0x66) and the common tokens; then looks the material up.
void Unk_80129D60::func_80133680(GolFileParser* parser, Unk_8012D950* player, Unk_801346BC* pool, GolRenderDevice* dev) {
    char name[8];
    u32 token;

    this->pool = pool;
    name[0] = '\0';
    parser->expectToken(5);
    while ((token = parser->nextToken()) != 6) {
        switch (token) {
            case 0x61:
                duration = parser->readInt();
                break;
            case 0x62:
                switch (parser->nextToken()) {
                    case 0x63:
                        flags |= 1;
                        break;
                    case 0x64:
                        flags |= 2;
                        break;
                    default:
                        parser->parseError(0);
                        break;
                }
                break;
            case 0x65:
                parser->nextToken();
                strncpy(name, (char*)parser->stringValue, 8);
                break;
            case 0x66:
                color.r = parser->readInt();
                color.g = parser->readInt();
                color.b = parser->readInt();
                break;
            default:
                func_8012D100(parser, player, token);
                break;
        }
    }
    if (name[0] != '\0') {
        material = dev->func_800264FC(name);
    }
}

// Forgets the fade once it has finished.
void Unk_80129D60::func_80133830() {
    if (fade != NULL && !(fade->flags & 1)) {
        fade = NULL;
    }
}

void Unk_80129D60::vfunc7() {
    if (fade != NULL) {
        pool->func_801344F0(fade);
        fade = NULL;
    }
}

void Unk_80129D60::vfunc2() {
    if (flags & 1) {
        fade = pool->func_80134520(duration, TRUE, material, NULL);
    } else if (flags & 2) {
        fade = pool->func_80134520(duration, FALSE, material, NULL);
    }
    if (fade != NULL) {
        fade->color = color;
    }
}

void Unk_80129D60::func_8013391C() {
    pool = NULL;
    material = NULL;
    fade = NULL;
    duration = 0;
    flags = 0;
    color.r = 0;
    color.g = 0;
    color.b = 0;
    color.a = 0;
    func_8012D5A4();
}

void Unk_80129D60::func_80133958() {
    pool = NULL;
    material = NULL;
    fade = NULL;
    duration = 0;
    flags = 0;
    color.r = 0;
    color.g = 0;
    color.b = 0;
    color.a = 0;
}

INCLUDE_RODATA("src/seg3/tu_FB9B0", D_80129D60);

#ifdef NON_MATCHING
Unk_80129D60::Unk_80129D60() {  // differs: matches; needs its atlas name (__12Unk_80129D60)
    func_80133958();
}
#else
INCLUDE_ASM("src/seg3/tu_FB9B0", func_80133980);
#endif

// The compiler's implicit destructor (_._12Unk_80129D60), emitted with the vtable.
INCLUDE_ASM("src/seg3/tu_FB9B0", func_801339BC);
