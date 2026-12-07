#include "common.h"
#pragma implementation "unk_800D5E54.h"
#include "types/unk_800D5E54.h"
#include "types/unk_800B55D8.h"
#include "types/n64_controller_system.h"
#include "types/input/input_device.h"
#include "types/app.h"
#include "types/game.h"
#include "src/main/tu_8660.h"
#include "src/seg2/tu_9D0B0.h"
#include "src/seg2/tu_9E530.h"

// Inlined into the router's constructor and destructor; #pragma implementation also emits
// them at the end of the TU, in reverse order.
inline Unk_800D5E54_Port::Unk_800D5E54_Port() {
    flags = 0;
    timer = 0;
    strength = 0;
}

inline Unk_800D5E54_Port::~Unk_800D5E54_Port() {
}

#ifdef NON_MATCHING
void Unk_800D5E54::func_800D4CD0() {  // differs: the port loop keeps its counter and offset in other registers; flags set through a computed address
    input = D_8006AB04->unk48->vfunc13();
    mode = 0;
    for (s32 i = 0; i < 4; i++) {
        handlers[i] = NULL;
    }
    for (s32 port = 0; port < 1; port++) {
        ControllerDevice* dev = input->entries[port];
        if (dev != NULL && dev->pakInit() == 0) {
            ports[port].flags |= 1;
        }
    }
}
#else
INCLUDE_ASM("src/seg2/tu_9D0B0", func_800D4CD0);
#endif

#ifdef NON_MATCHING
void Unk_800D5E54::func_800D4DA0(s32 port) {  // differs: the ROM reloads the port's flags for each test (offset + this)
    if (port < 1 && D_8006AB10->unk168 == 0 && (ports[port].flags & 1) && (ports[port].flags & 2)) {
        ControllerDevice* dev = input->entries[port];
        if (dev != NULL && dev->vfunc37() == 0) {
            Unk_800D5E54_Port* p = &ports[port];
            p->timer = 0;
            p->strength = 0;
            p->flags &= ~2;
        }
    }
}
#else
INCLUDE_ASM("src/seg2/tu_9D0B0", func_800D4DA0);
#endif

#ifdef NON_MATCHING
void Unk_800D5E54::func_800D4E54(Unk_800B55D8* handler, ControllerDevice* dev) {  // differs: the handler and device swap registers; float zero kept in another register
    Unk_80004458_Base* q = &handler->queue;
    f32 x = dev->getAxisValue(1);
    f32 y = dev->getAxisValue(2);
    f32 ax;

    ax = x;
    if (x < 0.0f) {
        ax = -x;
    }
    if (ax < 32.0f) {
        x = 0.0f;
    }
    ax = y;
    if (y < 0.0f) {
        ax = -y;
    }
    if (ax < 32.0f) {
        y = 0.0f;
    }

    if (x != 0.0f) {
        if (x > 0.0f) {
            if (D_80127704 < 0.0f) {
                q->vfunc2((s32)dev, dev->func_80041814()[1], 0);
            }
            if (D_80127704 <= 0.0f) {
                q->vfunc1((s32)dev, dev->func_80041814()[0], 0);
            }
        } else {
            if (D_80127704 > 0.0f) {
                q->vfunc2((s32)dev, dev->func_80041814()[0], 0);
            }
            if (D_80127704 >= 0.0f) {
                q->vfunc1((s32)dev, dev->func_80041814()[1], 0);
            }
        }
    } else if (D_80127704 < 0.0f) {
        q->vfunc2((s32)dev, dev->func_80041814()[1], 0);
    } else if (D_80127704 > 0.0f) {
        q->vfunc2((s32)dev, dev->func_80041814()[0], 0);
    }

    if (y != 0.0f) {
        if (y > 0.0f) {
            if (D_80127708 < 0.0f) {
                q->vfunc2((s32)dev, dev->func_80041814()[2], 0);
            }
            if (D_80127708 <= 0.0f) {
                q->vfunc1((s32)dev, dev->func_80041814()[3], 0);
            }
        } else {
            if (D_80127708 > 0.0f) {
                q->vfunc2((s32)dev, dev->func_80041814()[3], 0);
            }
            if (D_80127708 >= 0.0f) {
                q->vfunc1((s32)dev, dev->func_80041814()[2], 0);
            }
        }
    } else if (D_80127708 < 0.0f) {
        q->vfunc2((s32)dev, dev->func_80041814()[2], 0);
    } else if (D_80127708 > 0.0f) {
        q->vfunc2((s32)dev, dev->func_80041814()[3], 0);
    }

    D_80127704 = x;
    D_80127708 = y;
}
#else
INCLUDE_ASM("src/seg2/tu_9D0B0", func_800D4E54);
#endif

#ifdef NON_MATCHING
s32 Unk_800D5E54::func_800D5224() {  // differs: this and the bound handler swap saved registers
    ControllerDevice* dev = (ControllerDevice*)input->unk3C;
    Unk_800B55D8* bound = NULL;
    if (dev != NULL) {
        bound = (Unk_800B55D8*)dev->handler;
    }
    for (s32 i = 0; i < 4; i++) {
        if (handlers[i] == NULL) {
            continue;
        }
        if (handlers[i] == bound) {
            func_800D4E54(bound, dev);
        }
        switch (handlers[i]->vfunc3()) {
            case 0:
                return 0;
            case 8:
                return 8;
            case 2:
                mode = (mode + 1) % 4;
                func_800D5914(mode);
                return 2;
        }
    }
    return -1;
}
#else
INCLUDE_ASM("src/seg2/tu_9D0B0", func_800D5224);
#endif

#ifdef NON_MATCHING
void Unk_800D5E54::func_800D5358(s32 i) {  // differs: loop and pointer registers differ
    Unk_800B55D8* h = handlers[i];
    ControllerDevice* dev;
    s32 a;

    if (h == NULL) {
        return;
    }
    f32* axes = h->axes;
    for (a = 0; a < 2; a++) {
        axes[a] = 0.0f;
    }
    for (s32 port = 0; port < 1; port++) {
        dev = input->entries[port];
        if (dev == NULL || (Unk_800B55D8*)dev->handler != h) {
            continue;
        }
        for (a = 0; a < 2; a++) {
            axes[a] += dev->getAxisValue(1 << a);
            if ((h->unk44[a].unk0 & 0x30000000) && dev->getButtonState(h->unk44[a].unk0)) {
                axes[a] += 1.0f;
            }
            if ((h->unk44[a].unk4 & 0x30000000) && dev->getButtonState(h->unk44[a].unk4)) {
                axes[a] += -1.0f;
            }
        }
    }
    dev = input->unk3C;
    if (dev != NULL && (Unk_800B55D8*)dev->handler == h) {
        for (a = 0; a < 2; a++) {
            axes[a] += dev->getAxisValue(1 << a) * 0.0625f;
        }
    }
    dev = input->unk38;
    if (dev != NULL && (Unk_800B55D8*)dev->handler == h) {
        for (a = 0; a < 2; a++) {
            if (dev->getButtonState(h->unk34[a].unk0)) {
                axes[a] += 1.0f;
            }
            if (dev->getButtonState(h->unk34[a].unk4)) {
                axes[a] += -1.0f;
            }
        }
    }
    for (a = 0; a < 2; a++) {
        if (axes[a] > 1.0f) {
            axes[a] = 1.0f;
        } else if (axes[a] < -1.0f) {
            axes[a] = -1.0f;
        }
    }
}
#else
INCLUDE_ASM("src/seg2/tu_9D0B0", func_800D5358);
#endif

#ifdef NON_MATCHING
void Unk_800D5E54::func_800D5668(s32 dt) {  // differs: the port loop's address computation (offset + this, flags reloaded)
    s32 i;
    for (i = 0; i < 4; i++) {
        if (handlers[i] != NULL) {
            func_800D5358(i);
            handlers[i]->vfunc4(dt);
        }
    }
    for (i = 0; i < 1; i++) {
        s32 running = FALSE;
        if (ports[i].flags & 2) {
            running = !(ports[i].flags & 4);
        }
        if (running) {
            ports[i].timer -= dt;
            if (ports[i].timer <= 0) {
                func_800D4DA0(i);
            }
        }
    }
}
#else
INCLUDE_ASM("src/seg2/tu_9D0B0", func_800D5668);
#endif

static inline Unk_800B55D8_Maps* Handler_maps(Unk_800B55D8* h, s32 i) {
    return &h->maps[i];
}

#ifdef NON_MATCHING
void Unk_800D5E54::func_800D5760(s32 handler, s32 device) {  // differs: the maps element address is copied to a second register
    ControllerDevice* dev = NULL;
    switch (device) {
        case -1:
            break;
        case 2:
            dev = input->unk38;
            break;
        case 1:
            dev = input->unk3C;
            break;
        default:
            dev = input->entries[device];
            break;
    }
    if (dev == NULL) {
        return;
    }
    if (handler == -1) {
        dev->handler = NULL;
        dev->func_80041854(NULL, NULL);
        dev->disable();
    } else if (handlers[handler] != NULL) {
        dev->handler = (InputDevice::Callback*)handlers[handler];
        dev->hasAnalogHooks = 1;
        dev->enable();
        dev->func_80041854(Handler_maps(handlers[handler], device)->buttons,
                           Handler_maps(handlers[handler], device)->axes);
    }
}
#else
INCLUDE_ASM("src/seg2/tu_9D0B0", func_800D5760);
#endif

void Unk_800D5E54::func_800D5884(f32 deadzone) {
    ControllerDevice* dev = input->entries[0];
    if (dev != NULL) {
        dev->setDeadzone(deadzone * 11.0f);
    }
}

u16 func_800D58D4(u16* map, s32 code) {
    for (u16 i = 0; i < 16; i++) {
        if (map[i] == code * 2) {
            return i;
        }
    }
    return 0xFFFF;
}

void Unk_800D5E54::func_800D5914(s32 m) {
    mode = m;
    switch (m) {
        case 1:
            func_800D5760(1, 0);
            func_800D5760(2, 2);
            func_800D5760(2, 1);
            break;
        case 2:
            func_800D5760(2, 0);
            func_800D5760(2, 2);
            func_800D5760(2, 1);
            break;
        case 3:
            func_800D5760(3, 0);
            func_800D5760(3, 2);
            func_800D5760(3, 1);
            break;
        case 0:
            func_800D5760(0, 0);
            func_800D5760(0, 2);
            func_800D5760(0, 1);
            break;
    }
}

void Unk_800D5E54::func_800D5A20(s32 i, Unk_800B55D8* handler) {
    handlers[i] = handler;
}

void Unk_800D5E54::func_800D5A30() {
    s32 i;
    for (i = 0; i < 3; i++) {
        func_800D5760(-1, i);
    }
    for (i = 0; i < 1; i++) {
        func_800D4DA0(i);
    }
}

void Unk_800D5E54::func_800D5A94() {
}

void Unk_800D5E54::func_800D5A9C() {
    ((Unk_800B5918*)handlers[1])->func_800D7030(1);
}

void Unk_800D5E54::func_800D5ABC() {
    for (s32 port = 0; port < 1; port++) {
        ControllerDevice* dev = input->entries[port];
        if (dev != NULL) {
            dev->pakCheck();
        }
    }
}

#ifdef NON_MATCHING
void Unk_800D5E54::func_800D5B20(s32 port) {  // differs: the ROM reloads the port's flags for each test (offset + this)
    if (port < 1) {
        s32 on = FALSE;
        if (ports[port].flags & 1) {
            on = (ports[port].flags & 2) != 0;
        }
        if (on) {
            ControllerDevice* dev = input->entries[port];
            if (dev != NULL) {
                dev->vfunc36();
            }
        }
        ports[port].flags &= ~4;
    }
}
#else
INCLUDE_ASM("src/seg2/tu_9D0B0", func_800D5B20);
#endif

#ifdef NON_MATCHING
void Unk_800D5E54::func_800D5BD4(s32 port) {  // differs: the ROM reloads the port's flags for each test (offset + this)
    if (port < 1) {
        s32 on = FALSE;
        if (ports[port].flags & 1) {
            on = (ports[port].flags & 2) != 0;
        }
        if (on) {
            ControllerDevice* dev = input->entries[port];
            if (dev == NULL) {
                return;
            }
            dev->vfunc37();
        }
        ports[port].flags |= 4;
    }
}
#else
INCLUDE_ASM("src/seg2/tu_9D0B0", func_800D5BD4);
#endif

#ifdef NON_MATCHING
void Unk_800D5E54::func_800D5C74(s32 port, s32 time, f32 strength) {  // differs: the port's address is offset + this
    if (port < 1 && D_8006AB10->unk168 == 0 && (ports[port].flags & 1)) {
        ControllerDevice* dev = input->entries[port];
        if (dev != NULL && dev->vfunc36() == 0) {
            Unk_800D5E54_Port* p = &ports[port];
            if (p->timer < time) {
                p->timer = time;
                p->strength = strength;
            }
            p->flags |= 2;
        }
    }
}
#else
INCLUDE_ASM("src/seg2/tu_9D0B0", func_800D5C74);
#endif

s32 Unk_800D5E54::func_800D5D3C() {
    input = D_8006AB04->unk48->vfunc13();
    for (u8 i = 0; i < 1; i++) {
        ControllerDevice* dev = input->entries[0];
        if (dev != NULL) {
            return dev->pakInit() == 0;
        }
    }
    return 0;
}

void Unk_800D5E54::func_800D5DB8() {
    for (s32 i = 0; i < 4; i++) {
        if (handlers[i] != NULL) {
            handlers[i]->queue.func_80040B70();
        }
    }
}

Unk_800D5E54::~Unk_800D5E54() {
    D_80127700 = NULL;
}

Unk_800D5E54::Unk_800D5E54() {
    D_80127700 = this;
}

// The atlas's names for the destructors and the port's constructor until it has the compiler's.
asm(".globl func_800D5E04\n.set func_800D5E04, _._12Unk_800D5E54\n"
    ".globl func_800D5E90\n.set func_800D5E90, _._17Unk_800D5E54_Port\n"
    ".globl func_800D5EB4\n.set func_800D5EB4, __17Unk_800D5E54_Port\n");
