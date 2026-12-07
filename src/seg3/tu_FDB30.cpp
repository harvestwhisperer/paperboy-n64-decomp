#include "common.h"
#include "types/unk_80135CAC.h"
#include "types/unk_8012D0D0.h"
#include "types/gol_file_parser.h"
#include "types/gol_name_table.h"
#include "types/render/gol_render_device.h"
#include "src/main/tu_4BF90.h"
#include "src/main/tu_8260.h"
#include "src/seg3/tu_FDB30.h"

// Parses one named emitter description (token 0x27, the name, then a `{ }` block) and adds it
// to `names`.
void Unk_80135CAC::func_80135800(Unk_8012D0D0* maf, GolRenderDevice* dev, GolFileParser* parser,
                                 GolNameTable* names) {
    char materialName[8];
    char name[8];
    u32 i;
    s32 token;

    if (points != NULL) {
        delete[] points;
        points = NULL;
        func_80135BD0();
    }
    this->maf = maf;
    frame = NULL;
    material = NULL;
    parser->expectToken(0x27);
    parser->nextToken();
    strncpy(name, (char*)parser->stringValue, 8);
    names->addName(name, this);
    parser->expectToken(5);
    while ((token = parser->nextToken()) != 6) {
        switch (token) {
            case 0x28:
                interval = 1000.0f / parser->readFloat();
                break;
            case 0x29:
                chance = (s32)(parser->readFloat() * 256.0f);
                break;
            case 0x35:
                priority = parser->readInt();
                break;
            case 0x2C:
                width = parser->readFloat();
                break;
            case 0x2D:
                height = parser->readFloat();
                break;
            case 0x31:
                widthGrowth = parser->readFloat();
                break;
            case 0x32:
                heightGrowth = parser->readFloat();
                break;
            case 0x33:
                radius = parser->readFloat();
                break;
            case 0x2F:
                lifetime = parser->readInt();
                break;
            case 0x30:
                duration = parser->readInt();
                break;
            case 0x2A:
                accel.x = parser->readFloat();
                accel.y = parser->readFloat();
                accel.z = parser->readFloat();
                break;
            case 0x2E:
                frame = &((Unk_80135CAC_Frame*)maf->unk0[2])[parser->readInt()];
                break;
            case 0x34:
                parser->nextToken();
                strncpy(materialName, (char*)parser->stringValue, 8);
                material = dev->func_800264FC(materialName);
                break;
            case 0x2B:
                parser->expectToken(7);
                pointCount = parser->readInt();
                parser->expectToken(8);
                func_8004B3BC(D_801481E0);
                points = new Vec3f[pointCount];
                if (points == NULL) {
                    __assert("", 0, 0, 0);
                }
                func_8004B390();
                parser->expectToken(5);
                for (i = 0; i < pointCount; i++) {
                    points[i].x = parser->readFloat();
                    points[i].y = parser->readFloat();
                    points[i].z = parser->readFloat();
                }
                parser->expectToken(6);
                break;
            default:
                parser->parseError(0);
                break;
        }
    }
}

void Unk_80135CAC::func_80135B74(Vec3f* out) {
    out->x = accel.x;
    out->y = accel.y;
    out->z = accel.z;
}

void Unk_80135CAC::func_80135B90(Vec3f* out, u32 index) {
    out->x = points[index].x;
    out->y = points[index].y;
    out->z = points[index].z;
}

void Unk_80135CAC::func_80135BD0() {
    points = NULL;
    pointCount = 0;
    frame = NULL;
    maf = NULL;
    material = NULL;
    interval = 0;
    chance = 0;
    widthGrowth = 0.0f;
    heightGrowth = 0.0f;
    accel.x = 0.0f;
    accel.y = 0.0f;
    accel.z = 0.0f;
    radius = 0.0f;
    lifetime = 0;
    priority = 0;
    duration = -1;
    width = 1.0f;
    height = 1.0f;
}

void Unk_80135CAC::func_80135C28() {
    if (points != NULL) {
        delete[] points;
        points = NULL;
    }
    func_80135BD0();
}

#ifdef NON_MATCHING
Unk_80135CAC::~Unk_80135CAC() {  // differs: matches; needs its atlas name (_._12Unk_80135CAC)
    func_80135C28();
}
#else
INCLUDE_ASM("src/seg3/tu_FDB30", func_80135C68);
#endif

#ifdef NON_MATCHING
Unk_80135CAC::Unk_80135CAC() {  // differs: matches; needs its atlas name (__12Unk_80135CAC)
    func_80135BD0();
}
#else
INCLUDE_ASM("src/seg3/tu_FDB30", func_80135CAC);
#endif
