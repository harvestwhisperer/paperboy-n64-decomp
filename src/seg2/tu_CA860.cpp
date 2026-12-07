#include "common.h"
#include "types/unk_800F7678.h"
#include "types/unk_800EC440.h"
#include "types/unk_800F537C.h"
#include "src/seg2/tu_CA860.h"
#include "types/unk_80128FD8.h"
#include "types/game.h"
#include "types/sfx.h"
#include "types/unk_80001820.h"
#include "types/unk_800CC5A0.h"
#include "types/unk_800B4F90.h"
#include "types/unk_800B5918.h"
#include "types/unk_800BC8F8.h"
#include "types/unk_800C87D8.h"
#include "types/unk_8004b74c.h"
#include "types/unk_800D5E54.h"
#include "src/main/tu_DD50.h"
#include "src/main/tu_4C060.h"
#include "src/main/tu_4C370.h"
#include "src/main/tu_4D370.h"
#include "src/main/tu_8660.h"
#include "src/seg2/tu_94390.h"
#include "src/seg2/tu_967F0.h"
#include "types/unk_800CFBA0.h"
#include "src/seg2/tu_97030.h"
#include "src/seg2/tu_98F50.h"
#include "src/seg2/tu_9C470.h"
#include "src/seg2/tu_9D0B0.h"
#include "src/seg2/tu_9E530.h"
#include "src/seg2/tu_A2C70.h"
#include "src/seg2/tu_A80B0.h"
#include "src/seg2/tu_B3770.h"
#include "src/seg2/tu_B38C0.h"
#include "src/seg2/tu_B4920.h"
#include "src/seg2/tu_D9810.h"
#include "types/unk_80111504.h"
#include "types/unk_80113180.h"
#include "src/seg2/tu_B00E0.h"
#include "src/seg2/tu_BA380.h"
#include "src/seg2/tu_BCAA0.h"
#include "src/seg2/tu_BCFA0.h"
#include "src/seg2/tu_BE2F0.h"
#include "src/seg2/tu_D9920.h"

// Words of other owners' objects that their headers do not have yet (reported).
#define FIELD(type, obj, off) (*(type*)((u8*)(obj) + (off)))

extern "C" {
extern const char D_800BA384[];
extern const char D_800BA388[];
extern const char D_800BA418[];
extern const char D_800BA46C[];
extern const char D_800BA478[];
extern const char D_800BA504[];
extern const char D_800BA634[];
extern const char D_800BA63C[];
}

INCLUDE_RODATA("src/seg2/tu_CA860", D_800B9CD0);

INCLUDE_RODATA("src/seg2/tu_CA860", D_800B9CDC);

// Adds the angle changes of a jump: each angle wraps at pi/2, counting a quarter turn in its
// direction (and playing sound 0xDE on the first and every 16th) when the rate has that sign.
void Unk_80128FD8_Tricks::func_80102480(f32 da, f32 db) {
    f32 a = angle[0] + da;
    f32 b = angle[1] + db;

    if (a > 1.5707964f) {
        if (rate[0] > 0.0f) {
            if (!(++turns[0] & 0x11)) {
                D_80128FD8->vfunc44(0xDE);
            }
        }
        rate[0] = da;
        angle[0] = a - 1.5707964f;
    } else if (a < 0.0f) {
        if (rate[0] < 0.0f) {
            if (!(++turns[1] & 0x11)) {
                D_80128FD8->vfunc44(0xDE);
            }
        }
        rate[0] = da;
        angle[0] = a + 1.5707964f;
    } else {
        angle[0] = a;
    }
    if (b > 1.5707964f) {
        if (rate[1] > 0.0f) {
            if (!(++turns[2] & 0x11)) {
                D_80128FD8->vfunc44(0xDE);
            }
        }
        rate[1] = db;
        angle[1] = b - 1.5707964f;
    } else if (b < 0.0f) {
        if (rate[1] < 0.0f) {
            if (!(++turns[3] & 0x11)) {
                D_80128FD8->vfunc44(0xDE);
            }
        }
        rate[1] = db;
        angle[1] = b + 1.5707964f;
    } else {
        angle[1] = b;
    }
}

// Ends a jump: finishes the last turns, finds the first trick of D_80128740 whose four turn
// counts are reached, awards it (sound, name, label, points) and returns its points.
#ifdef NON_MATCHING
s32 Unk_80128FD8_Tricks::func_8010269C() {  // differs: the award block and the loop are laid out differently (an extra frame slot)
    Unk_80128FD8_Trick* t;
    s32 pts = 0;
    s32 i;

    if (turns[2] > 0 && angle[1] > 1.0471976f) {
        turns[2]++;
    } else if (turns[3] > 0 && angle[1] < 0.5235988f) {
        turns[3]++;
    }
    i = 0;
    if ((turns[0] | turns[1] | turns[2] | turns[3]) != 0) {
        t = D_80128740;
        while (i < D_80128FD0) {
            if (turns[0] < t->count[0] || turns[1] < t->count[1] || turns[2] < t->count[2] ||
                turns[3] < t->count[3]) {
                t++;
                i++;
                continue;
            }
            pts = t->points;
            D_801274D0->func_800CF558(t->sfx);
            func_80107500(t->label, pts, t->sfx);
            name = t->name;
            break;
        }
    }
    points += pts;
    return pts;
}
#else
INCLUDE_ASM("src/seg2/tu_CA860", func_8010269C);
#endif

INCLUDE_RODATA("src/seg2/tu_CA860", D_800BA384);

INCLUDE_RODATA("src/seg2/tu_CA860", D_800BA388);

// Whether the player has no target to throw at (inline in the original: func_801078CC).
static inline s32 Player_noTarget(Unk_80128FD8* p) {
    return p->unk1A4 == 0 && p->unk1A0 == 0;
}

// Whether actions 0x164 or 0x168 are held (inline in the original: func_801077D8).
static inline s32 Player_turning(Unk_80128FD8* p) {
    return p->unk164 != 0 || p->unk168 != 0;
}

// vfunc28: starts the round: the paper objects ("gopapr", faster when 0x280 of D_80128620 is set),
// the paper counts and the round's settings from the player's properties 0x43..0x4A.
#ifdef NON_MATCHING
void Unk_80128FD8::vfunc28() {  // differs: unverified draft (register use and order widely)
    Vec3f p = pos;
    f32 speed;
    Unk_800C79C0* list;
    Unk_800B9300* first;
    Unk_800B9300* o;
    s8 a;
    s8 b;

    if (D_801274A0->difficulty == 0) {
        switch (D_8006AB10->unkE4) {
            case 1:
            case 3:
            case 5:
            case 7:
            case 9: {
                f32 out;
                unk518 = 0;
                items->func_80112260(&unk518, p, &unk500, &unk50C, &out);
                FIELD(f32, D_8012765C, 0x454) = out;
                FIELD(Vec3f, D_8012765C, 0x448) = unk500;
                break;
            }
        }
    }
    Unk_800B9300::vfunc28();
    speed = 1.5f;
    if (D_801274A0->difficulty == 0) {
        speed = 2.0f;
    }
    func_8000D270(unk1E0, "gopapr");
    list = ((Unk_800F537C*)D_80128710)->func_800F5120(unk1E0);
    first = (Unk_800B9300*)list->func_800F4854();
    if (D_80128620->sunday != 0) {
        first->vfunc56(4.0f);
    } else {
        first->vfunc56(speed);
    }
    for (o = first; o != NULL;) {
        if (D_80128620->sunday != 0) {
            o->func_800F9FCC(o->func_800F9FEC() * 4.0f);
        }
        o->flags |= 0x10000;
        o = (Unk_800B9300*)list->func_800F4854();
        if (o == first) {
            break;
        }
    }
    unk4EC = 10;
    unk4F0 = 25;
    unk4E8 = 0;
    unk4F4 = 40;
    if (func_80101078(0x45)) {
        unk4E8 = (s8)func_80100FF0(0x45);
    }
    if (func_80101078(0x46)) {
        unk4EC = (s8)func_80100FF0(0x46);
    }
    if (func_80101078(0x47)) {
        unk4F0 = (s8)func_80100FF0(0x47);
    }
    if (func_80101078(0x48)) {
        unk4F4 = (s8)func_80100FF0(0x48);
    }
    D_8006AB10->unkFC = 1;
    if (func_80101078(0x43)) {
        D_8006AB10->unkFD = (s8)func_80100FF0(0x43);
        D_8006AB10->unkFC = (s8)func_80100FF0(0x43);
    }
    D_8006AB10->unk104 = 1;
    if (func_80101078(0x44)) {
        D_8006AB10->unk104 = (s8)func_80100FF0(0x44);
    }
    a = 1;
    if (func_80101078(0x49)) {
        a = (s8)func_80100FF0(0x49);
    }
    b = 0;
    if (a != 0) {
        D_8006AB10->func_80008EAC();
    }
    if (func_80101078(0x4A)) {
        b = (s8)func_80100FF0(0x4A);
    }
    if (b != 0) {
        D_8006AB10->func_80008EA0();
    }
    func_800FEFFC(1);
    if (D_801274A0->unk18 == 0) {
        func_800F92BC(0x200);
    }
    if (D_80128620->little != 0) {
        func_800F9FCC(func_800F9FEC() * 0.5f);
    }
}
#else
INCLUDE_ASM("src/seg2/tu_CA860", func_80102808);
#endif

INCLUDE_ASM("src/seg2/tu_CA860", func_80102C30);

INCLUDE_RODATA("src/seg2/tu_CA860", D_800BA418);

INCLUDE_RODATA("src/seg2/tu_CA860", D_800BA41C);

INCLUDE_RODATA("src/seg2/tu_CA860", jtbl_800BA420);

INCLUDE_RODATA("src/seg2/tu_CA860", jtbl_800BA448);

INCLUDE_RODATA("src/seg2/tu_CA860", D_800BA46C);

INCLUDE_RODATA("src/seg2/tu_CA860", D_800BA478);

// Shows the arrows of the two throw buttons (0x1A left, 0x1C right) when a target can take a
// paper and the round's HUD allows it.
void Unk_80128FD8::func_80103200() {
    s32 left = func_800D6B40(0x1A);
    s32 right = func_800D6B40(0x1C);
    s32 l = 0;
    s32 r = 0;
    s32 ok = 0;

    if (FIELD(s32, D_801282B0, 0x60) != 0 && D_801274D0->running != 0) {
        ok = (u32)vars[3] > 0;
    }
    if (left) {
        l = 0;
        if (ok) {
            l = func_8010185C(0x79, state) != 0;
        }
    }
    if (right) {
        r = 0;
        if (ok) {
            r = func_8010185C(0x7C, state) != 0;
        }
    }
    if (unk1C4 != 0) {
        if (!l) {
            func_80105F30();
        }
    } else if (unk1C8 != 0) {
        if (!r) {
            func_80105F30();
            if (l) {
                func_80105FE4();
            }
        }
    } else if (l) {
        func_80105FE4();
    } else if (r) {
        func_80105F88();
    }
}

// Reads the held control inputs into the action states.
void Unk_80128FD8::func_8010335C() {
    unk154 = func_800D6B40(0x12);
    unk158 = func_800D6B40(0x14);
    unk15C = func_800D6B40(0xC);
    unk160 = func_800D6B40(0xA);
    unk164 = unk154 && unk158 && unk15C;
    unk168 = unk154 && unk158 && unk160;
    unk16C = unk154 && unk158 && func_800D6B40(0x10);
    unk170 = unk154 && unk158 && func_800D6B40(0xE);
    unk174 = 0;
    unk178 = func_800D6B40(0x16);
    unk17C = func_800D6B40(0x1A);
    unk180 = func_800D6B40(0x1C);
    unk184 = 0;
    unk188 = 0;
    unk18C = 0;
    unk190 = 0;
}

Unk_80128FD8::Unk_80128FD8()
    : unk154(0), unk158(0), unk15C(0), unk160(0), unk164(0), unk168(0), unk16C(0), unk170(0),
      unk174(0), unk178(0), unk17C(0), unk180(0), unk184(0), unk188(0), unk18C(0), unk190(0),
      unk198(0), unk19C(0), unk1A0(0), unk1A4(0), unk1A8(0), unk1AC(0), unk1B0(0), unk1B4(0),
      unk1B8(1), unk1BC(0), unk1C0(0), unk1CC(0), unk1D8(0), unk1DC(0), unk234(0), unk51C(0xA0) {
    D_80128FD8 = this;
}

INCLUDE_ASM("src/seg2/tu_CA860", func_8010359C);

INCLUDE_ASM("src/seg2/tu_CA860", func_80103B14);

INCLUDE_RODATA("src/seg2/tu_CA860", D_800BA504);

// The object the player aims at: the one in front of it (tu_C2F00's func_800FF434 from five
// units ahead) unless it is busy or farther than 30 units, else the nearest that
// func_80106AAC accepts.
#ifdef NON_MATCHING
Unk_800B8BC8* Unk_80128FD8::func_80104568() {  // differs: unverified draft (branch layout of the busy/distance tests)
    Vec3f saved = pos;
    Vec3f ahead;
    Vec3f dir;
    Vec3f up;
    Unk_800B9300* t;

    vfunc30(&dir, &up);
    dir.x *= 5.0f;
    dir.y *= 5.0f;
    dir.z *= 5.0f;
    ahead.x = saved.x + dir.x;
    ahead.y = saved.y + dir.y;
    ahead.z = saved.z + dir.z;
    vfunc32(&ahead, 0);
    t = (Unk_800B9300*)func_800FF434(2);
    if (t != NULL) {
        if (t->func_80100DB8()->subscriber == 0) {
            t = NULL;
        } else {
            Unk_800F7678_Entry* l = t->func_80100DB8();
            s32 busy = 0;
            if (l->delivered != 0 || l->bonus != 0) {
                busy = 1;
            }
            if (busy) {
                t = NULL;
            } else {
                Vec3f a;
                Vec3f b;
                f32 dx;
                f32 dy;
                f32 dz;
                func_800FA30C(&a);
                t->func_800FA30C(&b);
                dx = a.x - b.x;
                dy = a.y - b.y;
                dz = a.z - b.z;
                if (dx * dx + dy * dy + dz * dz > 900.0f) {
                    t = NULL;
                }
            }
        }
    }
    if (t == NULL) {
        t = (Unk_800B9300*)D_80129040->table.func_800EE994(this, func_80106AAC, 30.0f);
    }
    vfunc32(&saved, 0);
    return t;
}
#else
INCLUDE_ASM("src/seg2/tu_CA860", func_80104568);
#endif

// Places the shadow ("SHAD") under the player, between the wheels (0x3A4, 0x410), turned to
// the ground, and fades it with the height.
#ifdef NON_MATCHING
void Unk_80128FD8::func_80104744(s32 a1) {  // differs: unverified draft (vector temporaries and order)
    Vec3f p;
    Vec3f at;
    Vec3f me;
    Vec3f dir;
    Vec3f n;
    Vec3f side;
    Vec3f up;
    f32 d;
    f32 fade;
    Unk_800B8BC8* shadow;

    vfunc30(&dir, &up);
    if (D_801274D0->func_800CFB3C() == 0 && func_80106140() != 0) {
        shadow = (Unk_800B8BC8*)D_80127310->func_800CC3B8("SHAD");
        if (!(shadow->flags & 1)) {
            shadow->func_800FA544();
        }
        func_800FA30C(&me);
        at.x = (unk3A4.ground.x + unk410.ground.x) * 0.5f;
        at.y = (unk3A4.ground.y + unk410.ground.y) * 0.5f;
        at.z = (unk3A4.ground.z + unk410.ground.z) * 0.5f + 0.1f;
        up = unk3A4.normal;
        vec3_normalize(&up, &n);
        d = dir.x * n.x + dir.y * n.y + dir.z * n.z;
        p.x = n.x * d;
        p.y = n.y * d;
        p.z = n.z * d;
        side.x = dir.x - p.x;
        side.y = dir.y - p.y;
        side.z = dir.z - p.z;
        vec3_normalize(&side, &side);
        shadow->vfunc32(&at, 1);
        fade = 1.0f - (me.z - at.z) * 0.05f;
        if (fade > 0.0f) {
            shadow->func_800F9FCC(fade * 3.0f);
            shadow->vfunc31(&side, &up);
            if (a1 != 0) {
                shadow->vfunc27();
            }
        }
        shadow->func_800FA530();
    }
}
#else
INCLUDE_ASM("src/seg2/tu_CA860", func_80104744);
#endif

static inline void Vec_scale(Vec3f* v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void Vec_addTo(Vec3f* p, Vec3f* d) {
    p->x = d->x + p->x;
    p->y = d->y + p->y;
    p->z = d->z + p->z;
}

static inline void Vec_cross(Vec3f* a, Vec3f* b, Vec3f* out) {
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

// vfunc58: kind 0x48 starts a jump (no targets, message 0x86, flag 0x10000000, the trick
// counter reset) and pushes the player by `value` * 0.4 along its stick; then the base's.
void Unk_80128FD8::vfunc58(s32 kind, u8 value) {
    if (kind == 0x48) {
        Vec3f p;
        Vec3f dir;
        Vec3f up;
        Vec3f side;
        f32 angle;
        f32 s;
        f32 fwd;
        f32 lat;

        unk19C = 0;
        unk198 = 0;
        func_800FB8D0(0x86);
        actions |= 0x10000000;
        tricks.func_801075A4();
        vfunc33(&p, &angle);
        s = value * 0.4f;
        fwd = s * -unk1D4;
        lat = s * unk1D0;
        vfunc30(&dir, &up);
        side.x = dir.y * up.z - dir.z * up.y;
        side.y = dir.z * up.x - dir.x * up.z;
        side.z = dir.x * up.y - dir.y * up.x;
        vec3_normalize(&side, &side);
        Vec_scale(&dir, fwd);
        Vec_scale(&side, lat);
        Vec_addTo(&p, &dir);
        Vec_addTo(&p, &side);
        vfunc34(&p, angle);
    }
    Unk_800B9300::vfunc58(kind, value);
}

INCLUDE_RODATA("src/seg2/tu_CA860", D_800BA538);

INCLUDE_RODATA("src/seg2/tu_CA860", D_800BA544);

INCLUDE_RODATA("src/seg2/tu_CA860", D_800BA54C);

INCLUDE_ASM("src/seg2/tu_CA860", func_80104BA8);

// vfunc54: a crash into `other`: unless the player is on a ramp, a comic-book word ("OW",
// "CRASH", "KAPOW", "SMACK", from the random table) in the "FXfont2" effect, sized by the
// camera's setting; then the base's.
#ifdef NON_MATCHING
void Unk_80128FD8::vfunc54(Unk_800B8BC8* other) {  // differs: unverified draft (switches and the font sizes)
    char name[8];
    Unk_800BC8F8* fx;
    s32 show;

    if (func_80105E24() == 0) {
        vfunc42();
        show = 0;
        if (vfunc29() < 101) {
            show = !(flags & 0x80000000);
        }
        if (show) {
            unk230 = 0.0f;
            func_8000D270(name, "FXfont2");
            tricks.func_801075A4();
            fx = (Unk_800BC8F8*)func_800F97B8(name);
            if (fx != NULL) {
                switch (FIELD(s32, D_8012765C, 0x2B4)) {
                    case 0:
                        fx->unk20 = 1.5f;
                        fx->unk28 = 2.0f;
                        break;
                    case 1:
                        fx->unk20 = 2.0f;
                        fx->unk28 = 2.5f;
                        break;
                    case 2:
                        fx->unk20 = 2.5f;
                        fx->unk28 = 3.0f;
                        break;
                    case 3:
                        fx->unk20 = 3.0f;
                        fx->unk28 = 3.5f;
                        break;
                    case 4:
                        fx->unk20 = 3.5f;
                        fx->unk28 = 4.0f;
                        break;
                }
                D_8006B5E0 = (D_8006B5E0 + 1) & 0x3FF;
                switch (D_8006ADE0[D_8006B5E0] & 3) {
                    case 0:
                        fx->func_8011A580("OW", (s32)this);
                        break;
                    case 1:
                        fx->func_8011A580("CRASH", (s32)this);
                        break;
                    case 2:
                        fx->func_8011A580("KAPOW", (s32)this);
                        break;
                    case 3:
                        fx->func_8011A580("SMACK", (s32)this);
                        break;
                }
            }
        }
        Unk_800B8BC8::vfunc54(other);
    }
}
#else
INCLUDE_ASM("src/seg2/tu_CA860", func_8010564C);
#endif

INCLUDE_RODATA("src/seg2/tu_CA860", D_800BA634);

INCLUDE_RODATA("src/seg2/tu_CA860", D_800BA63C);

// Plays the riding animation of the current ground (func_80105A24) and its sounds, with its
// phase from the speed against the property 0x32's top speed.
void Unk_80128FD8::func_80105878() {
    Vec3f p;
    f32 speed;
    f32 top;
    f32 t;
    s32 id;

    if (D_80128FD4 != 0) {
        D_80128FD4--;
    }
    id = func_80105A24();
    if (id != unk51C) {
        vfunc46();
    }
    if (id != 0xA0) {
        if (id != unk51C) {
            unk51C = id;
            vfunc44(id);
            D_80128FD4 = 5;
            if (unk51C == 0xBB) {
                vfunc44(0xBE);
            }
        }
        top = vars[(u8)script->func_800EC374(0x32)];
        speed = 0.0f;
        vfunc33(&p, &speed);
        t = speed / top;
        if (t < 0.0f) {
            t = 0.0f;
        } else if (t > 1.0f) {
            t = 1.0f;
        }
        vfunc52(id, t);
    }
    if (D_80128FD4 == 0 && vfunc48(unk51C) == 0) {
        unk51C = 0xA0;
    }
}

// The riding sound of the ground under the back wheel (0xA0: none, 0xE6: turning).
s32 Unk_80128FD8::func_80105A24() {
    if (unk410.surface == NULL || Player_noTarget(this)) {
        return 0xA0;
    }
    if (Player_turning(this)) {
        return 0xE6;
    }
    switch (unk410.surface->kind) {
        case 0x28:
        case 0x2F:
            return 0xBD;
        case 0x27:
            return 0xB7;
        case 0x2E:
            return 0xBA;
        case 0x2B:
        case 0x32:
            return 0xB9;
        case 0x29:
        case 0x2A:
            return 0xB5;
        case 0x2C:
            return 0xBB;
        case 0x30:
            return 0xBC;
        case 0x2D:
        case 0x33:
            return 0xA0;
    }
    return 0xA0;
}

// Rights the player when it lies upside down (its up below the horizon): up becomes +z and the
// facing is kept level; it crashes into itself (vfunc54) and gets message 0x2E. Returns
// whether it did.
s32 Unk_80128FD8::func_80105AF0() {
    Vec3f dir;
    Vec3f up;
    Vec3f side;

    vfunc30(&dir, &up);
    if (up.z < 0.0f) {
        Vec_cross(&dir, &up, &side);
        up.x = 0.0f;
        up.y = 0.0f;
        up.z = 1.0f;
        Vec_cross(&up, &side, &dir);
        vfunc31(&dir, &up);
        vfunc54(D_80128FD8);
        func_800FB8D0(0x2E);
        unk1B8 = 0;
        return 1;
    }
    return 0;
}

// vfunc44: the base's, then (outside a recording) the music for events 0xCB and 0xCC.
void Unk_80128FD8::vfunc44(s32 id) {
    Unk_800B8BC8::vfunc44(id);
    if (D_8006AB10->unk168 == 0) {
        switch (id) {
            case 0xCB:
                D_80076D50->unk4 = 1;
                if (FIELD(s32, D_8006AB10->unk5DC, 0x24) == 7) {
                    D_80076D20->func_8004B928(0x37, 0);
                } else {
                    D_80076D20->func_8004B928(0x33, 0);
                }
                func_8004B878(D_80076D20, 0x10);
                break;
            case 0xCC:
                D_80076D50->unk4 = 1;
                D_80076D20->func_8004B928(0x32, 0);
                func_8004B878(D_80076D20, 0x10);
                break;
        }
    }
}

// vfunc22: the base's, with the model name "SCPGIRL" (the girl) in game mode 1.
void Unk_80128FD8::vfunc22() {
    desc->unk10[0] = 0;
    if (D_801274A0->unk18 == 1) {
        func_8000D270(desc->unk10, "SCPGIRL");
    }
    Unk_800B8BC8::vfunc22();
}

INCLUDE_RODATA("src/seg2/tu_CA860", D_800BA688);

// Whether either wheel touches something with a nonzero 0x20.
s32 Unk_80128FD8::func_80105D48() {
    if (unk3A4.surface != NULL && unk3A4.surface->unk20 != 0) {
        return 1;
    }
    if (unk410.surface != NULL && unk410.surface->unk20 != 0) {
        return 1;
    }
    return 0;
}

// Ends the pause the player started (func_80106098): clears the actions, resumes the music and
// the round, clears the controls and resets the held states; message 0x37.
void Unk_80128FD8::func_80105D84() {
    actions = 0;
    if (unk1C0 != 0) {
        Unk_800CFBA0* r;
        D_80076B50->func_8004B5C0();
        r = D_801274D0;
        unk1C0 = 0;
        if (r->func_800CFB3C() != 0) {
            r->func_800CFAE4(0);
        }
    }
    FIELD(Unk_800B55D8*, D_80127700, 0x8)->vfunc2();
    func_8010335C();
    func_800FB8D0(0x37);
}

// Whether the ground under the player is a ramp (0x8D, 0x9F, 0xA0).
s32 Unk_80128FD8::func_80105E24() {
    s32 kind = func_800EB390(FIELD(void*, obj, 0x18), anim);
    if (kind == 0x8D || kind == 0x9F || kind == 0xA0) {
        return 1;
    }
    return 0;
}

// Shows effect `id` at `a2`.
void Unk_80128FD8::func_80105E74(s8 id, s32 a2) {
    ((Unk_800BC8F8*)func_80100F78(id))->func_8011A760(a2, NULL, -1);
}

// Writes `str` in the "FXfont" effect.
void Unk_80128FD8::func_80105EB4(const char* str) {
    char name[8];
    Unk_800BC8F8* fx;

    func_8000D270(name, D_800BA63C);
    fx = (Unk_800BC8F8*)func_800F97B8(name);
    if (fx != NULL) {
        fx->func_8011A580(str, (s32)this);
    }
}

void Unk_80128FD8::func_80105F10(s32 a1) {
    if (varCount >= 30) {
        vars[29] = a1;
    }
}

// Hides the throw arrow ("GIarrow").
void Unk_80128FD8::func_80105F30() {
    char name[8];

    unk1C4 = 0;
    unk1C8 = 0;
    func_8000D270(name, D_800BA634);
    func_800F97B8(name)->vfunc8();
}

// Shows the throw arrow to the right.
void Unk_80128FD8::func_80105F88() {
    char name[8];

    unk1C4 = 0;
    unk1C8 = 1;
    func_8000D270(name, D_800BA634);
    func_800F97B8(name)->vfunc7();
}

// Shows the throw arrow to the left.
void Unk_80128FD8::func_80105FE4() {
    char name[8];

    unk1C4 = 1;
    unk1C8 = 0;
    func_8000D270(name, D_800BA634);
    func_800F97B8(name)->vfunc7();
}

// Ends the pause: resumes the music and the round.
void Unk_80128FD8::func_80106040() {
    Unk_800CFBA0* r;

    D_80076B50->func_8004B5C0();
    r = D_801274D0;
    unk1C0 = 0;
    if (r->func_800CFB3C() != 0) {
        r->func_800CFAE4(0);
    }
}

// Starts a pause when the round allows one: pauses the music and the round.
void Unk_80128FD8::func_80106098() {
    if (D_801274D0->running != 0) {
        D_80076B50->func_8004B5FC();
        D_801274D0->func_800CFAE4(unk1C0 = 1);
    }
}

// vfunc53: the base's.
void Unk_80128FD8::vfunc53(Unk_800B8BC8* other) {
    Unk_800B8BC8::vfunc53(other);
}

// Whether the player is fast (vfunc29 above 100).
s32 Unk_80128FD8::func_80106110() {
    return vfunc29() > 100;
}

// Whether the player can throw: not stunned (0x1D8), not in the air (flag 0x10) and on a
// paper route (the current lane's word is 0x3A).
s32 Unk_80128FD8::func_80106140() {
    s32* lane = (s32*)Unk_800B9300::actions[action];
    if (unk1D8 > 0) {
        return 0;
    }
    if ((flags >> 4) & 1) {
        return 0;
    }
    return *lane == 0x3A;
}

// Switches `model` to animation `anim`, keeping the phase of the current one.
void func_80106194(Unk_80001820* model, s32 anim, s32 blend) {
    CmbModelPartData* parts = model->animSet[0]->parts;
    f32 len = parts[model->animIndex].field24;
    f32 newLen = parts[anim].field24;
    model->func_8001F038(anim, blend, model->time / len * newLen, 1, 1, 1);
}

// vfunc37, vfunc36: the object manager's func_800EB57C / func_800EB5F0 (D_801286E0).
void Unk_80128FD8::vfunc37() {
    func_800EB57C(D_801286E0);
}

void Unk_80128FD8::vfunc36() {
    func_800EB5F0(D_801286E0);
}

// Whether any of the four throw actions is held (inline in the original: func_80107934).
static inline s32 Player_throwing(Unk_80128FD8* p) {
    return p->unk184 | p->unk188 | p->unk18C | p->unk190;
}

// Whether a throw can start: a target and no throw held.
static inline s32 Player_canThrow(Unk_80128FD8* p) {
    return Player_noTarget(p) && Player_throwing(p) == 0;
}

// The throw actions: each pair releases / presses one (action 0x190, 0x18C, 0x188, 0x184),
// with its message to the player and its bit in `actions`. A press needs a target and no other
// throw held.
void Unk_80128FD8::func_80106268() {
    if (unk190 != 0) {
        unk190 = 0;
        if (D_801274D0->func_800CFB3C() == 0) {
            func_800FB8D0(0x85);
        }
        actions &= ~0x40000;
    }
}

void Unk_80128FD8::func_801062C8() {
    if (Player_canThrow(this)) {
        unk190 = 1;
        if (D_801274D0->func_800CFB3C() == 0) {
            func_800FB8D0(0x84);
        }
        actions |= 0x40000;
    }
}

void Unk_80128FD8::func_80106364() {
    if (unk18C != 0) {
        unk18C = 0;
        if (D_801274D0->func_800CFB3C() == 0) {
            func_800FB8D0(0x83);
        }
        actions &= ~0x20000;
    }
}

void Unk_80128FD8::func_801063C4() {
    if (Player_canThrow(this)) {
        unk18C = 1;
        if (D_801274D0->func_800CFB3C() == 0) {
            func_800FB8D0(0x82);
        }
        actions |= 0x20000;
    }
}

void Unk_80128FD8::func_80106460() {
    if (unk188 != 0) {
        unk188 = 0;
        if (D_801274D0->func_800CFB3C() == 0) {
            func_800FB8D0(0x81);
        }
        actions &= ~0x10000;
    }
}

void Unk_80128FD8::func_801064C0() {
    if (Player_canThrow(this)) {
        unk188 = 1;
        if (D_801274D0->func_800CFB3C() == 0) {
            func_800FB8D0(0x80);
        }
        actions |= 0x10000;
    }
}

void Unk_80128FD8::func_8010655C() {
    if (unk184 != 0) {
        unk184 = 0;
        if (D_801274D0->func_800CFB3C() == 0) {
            func_800FB8D0(0x7F);
        }
        actions &= ~0x8000;
    }
}

void Unk_80128FD8::func_801065BC() {
    if (Player_canThrow(this)) {
        unk184 = 1;
        if (D_801274D0->func_800CFB3C() == 0) {
            func_800FB8D0(0x7E);
        }
        actions |= 0x8000;
    }
}

// Action 0x180 released: message 0x7D (0x7C when double-tapped, func_801066C8, only on the
// ground); a counted use in game mode 0x238 of D_80128620.
void Unk_80128FD8::func_80106654() {
    unk180 = 0;
    if (D_801274D0->func_800CFB3C() == 0) {
        func_800FB8D0(0x7D);
    }
    if (D_80128620->noBundle != 0) {
        vars[3]++;
    }
    actions |= 0x1000;
}

void Unk_80128FD8::func_801066C8() {
    unk180 = 0;
    if (!((flags >> 4) & 1)) {
        if (D_801274D0->func_800CFB3C() == 0) {
            func_800FB8D0(0x7C);
        }
        if (D_80128620->noBundle != 0) {
            vars[3]++;
        }
        actions |= 0x4000;
    }
}

void Unk_80128FD8::func_80106750() {
    unk180 = 1;
    if (D_801274D0->func_800CFB3C() == 0) {
        func_800FB8D0(0x7B);
    }
}

void Unk_80128FD8::func_80106794() {
    unk17C = 0;
    if (D_801274D0->func_800CFB3C() == 0) {
        func_800FB8D0(0x7A);
    }
    if (D_80128620->noBundle != 0) {
        vars[3]++;
    }
    actions |= 0x800;
}

void Unk_80128FD8::func_80106808() {
    unk17C = 0;
    if (!((flags >> 4) & 1)) {
        if (D_801274D0->func_800CFB3C() == 0) {
            func_800FB8D0(0x79);
        }
        if (D_80128620->noBundle != 0) {
            vars[3]++;
        }
        actions |= 0x2000;
    }
}

void Unk_80128FD8::func_80106890() {
    unk17C = 1;
    if (D_801274D0->func_800CFB3C() == 0) {
        func_800FB8D0(0x78);
    }
}

// Sends message `msg` to the player unless the round is paused.
void Unk_80128FD8::func_801068D4(s32 msg) {
    if (D_801274D0->func_800CFB3C() == 0) {
        func_800FB8D0(msg);
    }
}

// Places the target marker ("TAR") on the screen over the aimed object (0x25C).
void Unk_80128FD8::func_8010691C() {
    if (unk25C != 0) {
        Vec3f p;
        Vec3f s;
        Unk_800B8BC8* mark = (Unk_800B8BC8*)D_80127310->func_800CC3B8(D_800BA418);
        ((Unk_800B8BC8*)unk25C)->func_800FA30C(&p);
        D_80127670->func_800D4450((f32*)&p, (f32*)&s);
        s.x = s.x * 32.0f / (s32)D_8006AAF0 - 16.0f;
        s.y = 12.0f - s.y * 24.0f / (s32)D_8006AAF4;
        mark->vfunc32(&s, 1);
        mark->vfunc27();
    }
}

// The nearest object within 45 units that func_80106A4C accepts.
Unk_800B9300* Unk_80128FD8::func_80106A18() {
    return (Unk_800B9300*)D_80129040->table.func_800EE994(this, func_80106A4C, 45.0f);
}

// Whether `obj` (flag 0x20) is linked to itself through its link's slot 1.
s32 Unk_80128FD8::func_80106A4C(Unk_800B8BC8* obj) {
    if (!((obj->flags >> 5) & 1)) {
        return 0;
    }
    if (((Unk_800B9300*)obj)->func_80100DB8() == NULL) {
        return 0;
    }
    return ((Unk_800B9300*)obj)->func_80100DB8()->func_800F6144(1) == obj;
}

// Whether `obj` (flag 0x20) can take a paper: its kind is not 0xE or 0xA.
s32 Unk_80128FD8::func_80106AAC(Unk_800B8BC8* obj) {
    s32 kind;
    if (!((obj->flags >> 5) & 1)) {
        return 0;
    }
    kind = obj->desc->unk64;
    if (kind == 0xE) {
        return 0;
    }
    return kind != 0xA;
}

// Aims at nothing for `a1` ticks: shows the marker ("TAR").
void Unk_80128FD8::func_80106AEC(s32 a1) {
    unk258 = a1;
    ((Unk_800B8BC8*)D_80127310->func_800CC3B8(D_800BA418))->func_800FA544();
}

// vfunc42: event 8 when the player can throw, the base's, then a stop where it stands.
void Unk_80128FD8::vfunc42() {
    Vec3f v;

    if (func_80106140() != 0) {
        vfunc59(8);
    }
    Unk_800B9300::vfunc42();
    memset(&v, 0, sizeof(v));
    vfunc34(&v, 0.0f);
}

// Stops the player and every paper object ("gopapr" list), after sound `a1`.
void Unk_80128FD8::func_80106B94(s32 a1) {
    Vec3f p;
    f32 angle;
    Unk_800C79C0* list;
    Unk_800B9300* first;
    Unk_800B9300* o;

    vfunc33(&p, &angle);
    D_801274D0->func_800CFA14(a1);
    vfunc42();
    vfunc34(&p, angle);
    list = ((Unk_800F537C*)D_80128710)->func_800F5120(unk1E0);
    o = (Unk_800B9300*)list->func_800F4854();
    if (o != NULL) {
        first = o;
        do {
            o->vfunc42();
            o = (Unk_800B9300*)list->func_800F4854();
        } while (o != first && o != NULL);
    }
}

// An earthquake: removes the player from the object manager, drops the camera, plays
// "FXQUAKE" and sound 0xC4.
void Unk_80128FD8::func_80106C74() {
    char name[8];

    func_800F31FC(D_801286E0, this);
    D_8012765C->springVel += -600.0f;
    func_8000D270(name, D_800BA504);
    func_800F97B8(name)->vfunc7();
    vfunc44(0xC4);
}

// Plays the effect `name` if it is not empty.
void Unk_80128FD8::func_80106D08(const char* name) {
    if (*name != 0) {
        ((Unk_800BC8F8*)func_800F97B8(name))->func_8011A760(0, NULL, -1);
    }
}

// Ends a stun: camera back to 100.
void Unk_80128FD8::func_80106D44() {
    unk1D8 = 0;
    unk1DC = 0;
    D_8012765C->func_800D0338(100.0f);
    func_800FA37C();
}

// Stuns the player for `t` ticks.
void Unk_80128FD8::func_80106D84(s32 t) {
    unk1D8 = t;
    func_800FA3DC();
}

// Picks up a bundle of `n` papers (property 0x37, up to the property 0x38 or 0x37 maximum):
// "FXbundle". Returns 0 when full.
#ifdef NON_MATCHING
s32 Unk_80128FD8::func_80106DA0(s32 n) {  // differs: the slot goes to $a2 (the ROM keeps it there across the call)
    s32 max;
    s32 cur;

    u8 slot;

    script->func_800EC374(0x37);
    if (func_80101078(0x38) != 0) {
        slot = script->func_800EC374(0x38);
    } else {
        slot = script->func_800EC374(0x37);
    }
    max = script->unk1C[slot];
    cur = (s8)func_80100FF0(0x37);
    if (cur >= max) {
        return 0;
    }
    {
        char name[8];
        func_8000D270(name, D_800BA478);
        ((Unk_800BC8F8*)func_800F97B8(name))->func_8011A760(0, NULL, -1);
    }
    cur += n;
    if (max < cur) {
        cur = max;
    }
    func_80101030(0x37, cur);
    return 1;
}
#else
INCLUDE_ASM("src/seg2/tu_CA860", func_80106DA0);
#endif

// Takes power-up `n` (3 and up, property 0x3A): sound 0xBF and "FXpowrup". Returns whether it
// was new.
s32 Unk_80128FD8::func_80106EA4(s32 n) {
    if (n >= 3 && (s8)func_80100FF0(0x3A) != n) {
        char name[8];
        vfunc44(0xBF);
        func_80101030(0x3A, n);
        func_8000D270(name, D_800BA46C);
        ((Unk_800BC8F8*)func_800F97B8(name))->func_8011A760(0, NULL, -1);
        return 1;
    }
    return 0;
}

// The single-action presses and releases (Unk_800B5918::func_800D6150): each sets its held
// state, its `actions` bit and sends its message.
void Unk_80128FD8::func_80106F50() {
    unk194 = (s8)func_80100FF0(0x3A);
    func_801068D4(0x77);
    actions |= 0x2000000;
}

void Unk_80128FD8::func_80106F98() {
    func_801068D4(0x76);
}

void Unk_80128FD8::func_80106FB4() {
    unk174 = 1;
    func_801068D4(0x75);
}

void Unk_80128FD8::func_80106FD8() {
    unk150 = 0;
    actions &= ~0x8000000;
    func_801068D4(0x74);
}

void Unk_80128FD8::func_8010700C() {
    unk150 = 1;
    actions |= 0x8000000;
    func_801068D4(0x73);
}

void Unk_80128FD8::func_80107040() {
    unk14C = 0;
    actions &= ~0x4000000;
    func_801068D4(0x72);
}

void Unk_80128FD8::func_80107074() {
    unk14C = 1;
    actions |= 0x4000000;
    func_801068D4(0x71);
}

void Unk_80128FD8::func_801070A8() {
    unk178 = 0;
    actions |= 0x400;
    func_801068D4(0x70);
}

void Unk_80128FD8::func_801070D4() {
    unk178 = 0;
    actions |= 0x200;
    func_801068D4(0x6F);
}

void Unk_80128FD8::func_80107100() {
    unk178 = 1;
    func_801068D4(0x6E);
}

void Unk_80128FD8::func_80107124() {
    unk170 = 0;
}

void Unk_80128FD8::func_8010712C() {
    unk170 = 1;
}

void Unk_80128FD8::func_80107138() {
    unk16C = 0;
}

void Unk_80128FD8::func_80107140() {
    unk16C = 1;
}

void Unk_80128FD8::func_8010714C() {
    unk168 = 0;
    actions &= ~0x20;
    func_801068D4(0x6D);
}

void Unk_80128FD8::func_8010717C() {
    unk168 = 1;
    actions |= 0x20;
    func_801068D4(0x6C);
}

void Unk_80128FD8::func_801071AC() {
    unk164 = 0;
    actions &= ~0x10;
    func_801068D4(0x6B);
}

void Unk_80128FD8::func_801071DC() {
    unk164 = 1;
    actions |= 0x10;
    func_801068D4(0x6A);
}

void Unk_80128FD8::func_8010720C() {
    unk160 = 0;
    actions &= ~0x8;
    func_801068D4(0x69);
}

void Unk_80128FD8::func_8010723C() {
    unk160 = 1;
    actions |= 0x8;
    func_801068D4(0x68);
}

void Unk_80128FD8::func_8010726C() {
    unk15C = 0;
    actions &= ~0x4;
    func_801068D4(0x67);
}

void Unk_80128FD8::func_8010729C() {
    unk15C = 1;
    actions |= 0x4;
    func_801068D4(0x66);
}

void Unk_80128FD8::func_801072CC() {
    unk158 = 0;
    actions &= ~0x2;
    func_801068D4(0x65);
}

void Unk_80128FD8::func_801072FC() {
    unk158 = 1;
    actions |= 0x2;
    func_801068D4(0x64);
}

void Unk_80128FD8::func_8010732C() {
    unk154 = 0;
    actions &= ~0x1;
    func_801068D4(0x63);
}

// Action 0x154 pressed (message 0x8B): on the bike's states 0, 1, 0x40, 0x41 with a target, a
// wheelie (kind 0x49) and two effect-3 bursts.
void Unk_80128FD8::func_8010735C() {
    u32 state;

    unk154 = 1;
    state = this->state;
    actions |= 1;
    if (state < 2 || state == 0x40 || state == 0x41) {
        if (!Player_noTarget(this)) {
            Unk_800B9300::vfunc58(0x49, 10);
            func_800FB8D0(0x8B);
            func_80105E74(3, (s32)this);
            func_80105E74(3, (s32)this);
        }
    }
}

#ifdef NON_MATCHING
Unk_80128FD8::~Unk_80128FD8() {  // differs: matches; needs its atlas name (_._12Unk_80128FD8) and the base's (_._12Unk_800B9300)
    D_80128FD8 = NULL;
}
#else
INCLUDE_ASM("src/seg2/tu_CA860", func_80107404);
#endif

// vfunc24: keeps the power-up (property 0x3A) in the game context, then the base's.
void Unk_80128FD8::vfunc24() {
    GameSubContext* ctx = D_8006AB10;
    ctx->unkE0 = (s8)func_80100FF0(0x3A);
    Unk_800B9300::vfunc24();
}

// vfunc60: the stick, then the throw arrows.
void Unk_80128FD8::vfunc60(s32 a1, f32 x, f32 y) {
    unk1D0 = x;
    unk1D4 = y;
    func_80103200();
}

// vfunc57: the base's, then a fresh round state (flag 0x200).
void Unk_80128FD8::vfunc57() {
    Unk_800B9300::vfunc57();
    speed = 0;
    unk22C = 0.0f;
    unk230 = 0.0f;
    unk23C.x = 0.0f;
    unk23C.y = 0.0f;
    unk23C.z = 0.0f;
    unk248.x = 0.0f;
    unk248.y = 0.0f;
    unk248.z = 0.0f;
    unk258 = 0;
    unk25C = 0;
    unk238 = 0;
    actions = 0;
    flags |= 0x200;
}

// Shows a trick's label and points ("+%d", "%d") on the HUD (D_80128010).
void Unk_80128FD8_Tricks::func_80107500(const char* lbl, s32 a2, s32 a3) {
    Unk_800B6950* hud = D_80128010;
    char buf[0x18];

    shown = a2;
    unk2C = a3;
    label = lbl;
    hud->func_800DE4F4(lbl);
    if (shown != 0) {
        sprintf(buf, D_800BA384, shown);
    } else {
        buf[0] = 0;
    }
    hud->func_800DE498(buf);
    if (unk2C != 0) {
        sprintf(buf, D_800BA388, unk2C);
    } else {
        buf[0] = 0;
    }
    hud->func_800DE3FC(buf);
}

INCLUDE_RODATA("src/seg2/tu_CA860", D_800BA884);

INCLUDE_ASM("src/seg2/tu_CA860", func_801075A4);

INCLUDE_ASM("src/seg2/tu_CA860", func_801075D4);

// Accessors (inline in the original header, emitted here in reverse order of definition).

void Unk_80128FD8::func_80107604(Vec3f* out) {
    *out = unk50C;
}

void Unk_80128FD8::func_80107624(Vec3f* out) {
    *out = unk500;
}

s32 Unk_80128FD8::func_80107644() {
    return unk1C8;
}

s32 Unk_80128FD8::func_80107650() {
    return unk1C4;
}

void Unk_80128FD8::func_8010765C(s32 v) {
    unk1CC = v;
}

s32 Unk_80128FD8::func_80107664() {
    return unk1CC;
}

void Unk_80128FD8::func_80107670(u32 bits) {
    actions |= bits;
}

void Unk_80128FD8::func_80107680() {
    actions = 0;
}

u32 Unk_80128FD8::func_80107688() {
    return actions;
}

s32 Unk_80128FD8::func_80107694() {
    return unk4FC;
}

s32 Unk_80128FD8::func_801076A0() {
    return unk4F4;
}

s32 Unk_80128FD8::func_801076AC() {
    return unk4F0;
}

s32 Unk_80128FD8::func_801076B8() {
    return unk4EC;
}

s32 Unk_80128FD8::func_801076C4() {
    return unk4E8;
}

Unk_800EFEBC* Unk_80128FD8::func_801076D0() {
    return &unk47C;
}

Unk_800EFEBC* Unk_80128FD8::func_801076D8() {
    return &unk410;
}

Unk_800EFEBC* Unk_80128FD8::func_801076E0() {
    return &unk3A4;
}

Unk_800EFEBC* Unk_80128FD8::func_801076E8() {
    return &unk338;
}

Unk_800EFEBC* Unk_80128FD8::func_801076F0() {
    return &unk2CC;
}

Unk_800EFEBC* Unk_80128FD8::func_801076F8() {
    return &unk260;
}

s32 Unk_80128FD8::func_80107700() {
    return unk1D8;
}

void Unk_80128FD8::func_8010770C(f32 v) {
    unk230 = v;
}

f32 Unk_80128FD8::func_80107714() {
    return unk230;
}

void Unk_80128FD8::func_80107720(Vec3f* v) {
    unk248 = *v;
}

void Unk_80128FD8::func_80107740(Vec3f* out) {
    *out = unk248;
}

void Unk_80128FD8::func_80107760(Vec3f* v) {
    unk23C = *v;
}

void Unk_80128FD8::func_80107780(Vec3f* out) {
    *out = unk23C;
}

f32 Unk_80128FD8::func_801077A0() {
    return unk22C;
}

void Unk_80128FD8::func_801077AC(f32 v) {
    unk22C = v;
}

s32 Unk_80128FD8::func_801077B4() {
    return unk238;
}

f32 Unk_80128FD8::func_801077C0() {
    return unk1D4;
}

f32 Unk_80128FD8::func_801077CC() {
    return unk1D0;
}

s32 Unk_80128FD8::func_801077D8() {
    return Player_turning(this);
}

void Unk_80128FD8::func_801077FC() {
    unk1B8 = 0;
}

void Unk_80128FD8::func_80107804() {
    unk1B8 = 1;
}

void Unk_80128FD8::func_80107810() {
    unk1B4 = 0;
}

void Unk_80128FD8::func_80107818() {
    unk1B4 = 1;
}

void Unk_80128FD8::func_80107824(s32 v) {
    unk1BC = v;
}

void Unk_80128FD8::func_8010782C(s32 v) {
    unk1B0 = v;
}

void Unk_80128FD8::func_80107834(s32 v) {
    unk174 = v;
}

void Unk_80128FD8::func_8010783C(s32 v) {
    unk19C = v;
    if (v != 0) {
        func_80107810();
    }
}

void Unk_80128FD8::func_80107860(s32 v) {
    unk198 = v;
    if (v != 0) {
        func_80107810();
    }
}

s32 Unk_80128FD8::func_80107884() {
    return unk234;
}

void Unk_80128FD8::func_80107890(s32 v) {
    unk234 = v;
}

s32 Unk_80128FD8::func_80107898() {
    return unk1C0;
}

s32 Unk_80128FD8::func_801078A4() {
    return unk1B8;
}

s32 Unk_80128FD8::func_801078B0() {
    return unk1B4;
}

s32 Unk_80128FD8::func_801078BC() {
    return state == 0x33;
}

s32 Unk_80128FD8::func_801078CC() {
    return Player_noTarget(this);
}

s32 Unk_80128FD8::func_801078E8() {
    return unk19C == 0 && unk198 == 0;
}

s32 Unk_80128FD8::func_80107904() {
    return unk1A4;
}

s32 Unk_80128FD8::func_80107910() {
    return unk1A0;
}

s32 Unk_80128FD8::func_8010791C() {
    return unk19C;
}

s32 Unk_80128FD8::func_80107928() {
    return unk198;
}

s32 Unk_80128FD8::func_80107934() {
    return Player_throwing(this);
}

s32 Unk_80128FD8::func_80107954() {
    return unk190;
}

s32 Unk_80128FD8::func_80107960() {
    return unk18C;
}

s32 Unk_80128FD8::func_8010796C() {
    return unk188;
}

s32 Unk_80128FD8::func_80107978() {
    return unk184;
}

s32 Unk_80128FD8::func_80107984() {
    return unk180;
}

s32 Unk_80128FD8::func_80107990() {
    return unk17C;
}

s32 Unk_80128FD8::func_8010799C() {
    return unk178;
}

s32 Unk_80128FD8::func_801079A8() {
    return unk174;
}

s32 Unk_80128FD8::func_801079B4() {
    return unk170;
}

s32 Unk_80128FD8::func_801079C0() {
    return unk16C;
}

s32 Unk_80128FD8::func_801079CC() {
    return unk168;
}

s32 Unk_80128FD8::func_801079D8() {
    return unk164;
}

s32 Unk_80128FD8::func_801079E4() {
    return unk160;
}

s32 Unk_80128FD8::func_801079F0() {
    return unk15C;
}

s32 Unk_80128FD8::func_801079FC() {
    return unk158;
}

s32 Unk_80128FD8::func_80107A08() {
    return unk154;
}

s32 Unk_80128FD8::func_80107A14() {
    return D_80128FD8 != NULL;
}

Unk_80128FD8* Unk_80128FD8::func_80107A24() {
    return D_80128FD8;
}


// The vtable's atlas name for the constructor's store until the rename to _vt.12Unk_80128FD8.

asm(".globl _vt.12Unk_80128FD8\n.set _vt.12Unk_80128FD8, D_800BA688\n");
