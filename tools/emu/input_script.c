/*
 * mupen64plus input plugin that plays back a button script.
 *
 * Built by tools/emu/run.py; not part of the ROM build. The plugin API types are
 * declared here (matching m64p_plugin.h / m64p_types.h from mupen64plus-core 2.x)
 * so the mupen64plus dev headers are not needed.
 *
 * Script (path in $M64H_SCRIPT), one command per line, '#' starts a comment.
 * Time is counted in controller polls of controller 1 (the game polls once per
 * game frame).
 *
 *   wait N                 no input for N polls
 *   hold BUTTONS N         hold BUTTONS (e.g. A, A+Z, START) for N polls
 *   press BUTTONS          hold for 3 polls, then release for 3 polls
 *   mash BUTTONS N         tap BUTTONS for N polls (3 polls on, then 4/6/8 off in turn,
 *                          so the taps can't stay in step with a game timer)
 *   stick X Y N            analog stick at X,Y (-80..80) for N polls
 *   until ADDR SIZE OP VALUE TIMEOUT MASH X Y [SOFT]
 *                          wait until the SIZE-byte (1/2/4) value at RDRAM address
 *                          ADDR compares true (OP: == != < > <= >= & !&) against
 *                          VALUE; fail after TIMEOUT polls. While waiting, tap the
 *                          MASH button mask (0 = none) and hold the stick at X,Y.
 *                          With SOFT = 1 a timeout is logged and the script goes on.
 *                          run.py writes this form from its friendlier syntax
 *                          (symbols, aliases, constants).
 *   goto XADDR ZADDR X Z TOL TIMEOUT
 *                          steer the stick until the floats at XADDR/ZADDR (the
 *                          player's world x/z) are within TOL of X,Z; fail after
 *                          TIMEOUT polls. Assumes the default camera rotation, where
 *                          stick up = -x/-z and stick right = +x/-z. No pathfinding:
 *                          chain waypoints around obstacles.
 *   log ADDR SIZE [f]      print the SIZE-byte value at ADDR to the log (f: as a float)
 *   poke ADDR SIZE VALUE   write the SIZE-byte VALUE at ADDR (test setup: the clock,
 *                          gold, flags; the game sees it on its next read)
 *   shot NAME              take a screenshot at the next frame (named by run.py)
 *   savestate PATH         save a state file
 *   reset                  hard reset (cartridge save memory is kept)
 *   quit                   stop the emulator (also implied at end of script)
 *
 * Buttons: A B Z L R START DU DD DL DR CU CD CL CR
 */

#include <ctype.h>
#include <dlfcn.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#define EXPORT __attribute__((visibility("default")))

typedef void* m64p_dynlib_handle;
typedef int m64p_error;
typedef int m64p_plugin_type;

#define M64ERR_SUCCESS 0
#define M64PLUGIN_INPUT 4
#define PLUGIN_NONE 1
#define INPUT_API_VERSION 0x020100

#define M64CMD_STOP 6
#define M64P_DBG_PTR_RDRAM 1
#define END_GRACE_POLLS 10
#define M64CMD_STATE_SAVE 11
#define M64CMD_TAKE_NEXT_SCREENSHOT 16
#define M64CMD_RESET 19

typedef struct {
    int Present;
    int RawData;
    int Plugin;
    /* Newer cores append a Type field; it is left untouched. */
} CONTROL;

typedef struct {
    CONTROL* Controls;
} CONTROL_INFO;

typedef union {
    unsigned int Value;
    struct {
        unsigned R_DPAD : 1;
        unsigned L_DPAD : 1;
        unsigned D_DPAD : 1;
        unsigned U_DPAD : 1;
        unsigned START_BUTTON : 1;
        unsigned Z_TRIG : 1;
        unsigned B_BUTTON : 1;
        unsigned A_BUTTON : 1;
        unsigned R_CBUTTON : 1;
        unsigned L_CBUTTON : 1;
        unsigned D_CBUTTON : 1;
        unsigned U_CBUTTON : 1;
        unsigned R_TRIG : 1;
        unsigned L_TRIG : 1;
        unsigned Reserved1 : 1;
        unsigned Reserved2 : 1;
        signed X_AXIS : 8;
        signed Y_AXIS : 8;
    };
} BUTTONS;

typedef m64p_error (*ptr_CoreDoCommand)(int, int, void*);
typedef void* (*ptr_DebugMemGetPointer)(int);

enum { OP_INPUT, OP_SHOT, OP_SAVESTATE, OP_QUIT, OP_UNTIL, OP_LOG, OP_GOTO, OP_RESET, OP_POKE };

typedef struct {
    int op;
    unsigned int buttons; /* low 16 bits of BUTTONS.Value */
    int x, y;
    int polls;          /* OP_UNTIL: timeout */
    unsigned int addr;  /* OP_UNTIL */
    int size;           /* OP_UNTIL */
    char cmp[8];        /* OP_UNTIL */
    unsigned int value; /* OP_UNTIL */
    unsigned int addr2; /* OP_GOTO: z address */
    float gx, gz, tol;  /* OP_GOTO */
    int soft;           /* OP_UNTIL: continue after a timeout */
    char arg[256];
} Step;

static Step* steps;
static int numSteps;
static int stepIndex;
static int stepPollsDone;
static long pollCount;
static ptr_CoreDoCommand coreDoCommand;
static ptr_DebugMemGetPointer debugMemGetPointer;
static Step mashStep;

/* Off-periods for button mashing; varied so taps don't phase-lock with a game cycle. */
static const int mashOffPolls[] = { 4, 6, 8 };
#define MASH_ON_POLLS 3

/* Mash state for until: returns whether the buttons are down on this poll. */
static int mashDown(void) {
    static int timer, cycle;
    int down = timer < MASH_ON_POLLS;
    if (++timer >= MASH_ON_POLLS + mashOffPolls[cycle % 3]) {
        timer = 0;
        cycle++;
    }
    return down;
}
static FILE* logFile;

static void logf_(const char* fmt, ...) __attribute__((format(printf, 1, 2)));
static void logf_(const char* fmt, ...) {
    va_list ap;
    FILE* out = logFile ? logFile : stderr;
    va_start(ap, fmt);
    vfprintf(out, fmt, ap);
    va_end(ap);
    fputc('\n', out);
    fflush(out);
}

static unsigned int parseButtons(const char* s, int* ok) {
    static const struct { const char* name; unsigned int bit; } names[] = {
        { "DR", 1u << 0 }, { "DL", 1u << 1 }, { "DD", 1u << 2 }, { "DU", 1u << 3 },
        { "START", 1u << 4 }, { "Z", 1u << 5 }, { "B", 1u << 6 }, { "A", 1u << 7 },
        { "CR", 1u << 8 }, { "CL", 1u << 9 }, { "CD", 1u << 10 }, { "CU", 1u << 11 },
        { "R", 1u << 12 }, { "L", 1u << 13 },
    };
    unsigned int result = 0;
    char buf[128];
    char* tok;
    char* save;

    *ok = 1;
    if (strcmp(s, "none") == 0) return 0;
    snprintf(buf, sizeof(buf), "%s", s);
    for (tok = strtok_r(buf, "+", &save); tok; tok = strtok_r(NULL, "+", &save)) {
        size_t i;
        int found = 0;
        for (i = 0; i < sizeof(names) / sizeof(names[0]); i++) {
            if (strcasecmp(tok, names[i].name) == 0) {
                result |= names[i].bit;
                found = 1;
            }
        }
        if (!found) *ok = 0;
    }
    return result;
}

static void addStep(Step st) {
    steps = realloc(steps, sizeof(Step) * (numSteps + 1));
    steps[numSteps++] = st;
}

static int loadScript(const char* path) {
    FILE* f = fopen(path, "r");
    char line[512];
    int lineNo = 0;

    if (!f) {
        logf_("[harness] error: cannot open script %s", path);
        return 0;
    }
    while (fgets(line, sizeof(line), f)) {
        char cmd[32] = "", a[256] = "", b[64] = "", c[64] = "";
        char* hash = strchr(line, '#');
        Step st;
        int n, ok = 1;

        lineNo++;
        if (hash) *hash = '\0';
        n = sscanf(line, "%31s %255s %63s %63s", cmd, a, b, c);
        if (n <= 0) continue;
        memset(&st, 0, sizeof(st));

        if (strcmp(cmd, "wait") == 0 && n >= 2) {
            st.op = OP_INPUT;
            st.polls = atoi(a);
            addStep(st);
        } else if (strcmp(cmd, "hold") == 0 && n >= 3) {
            st.op = OP_INPUT;
            st.buttons = parseButtons(a, &ok);
            st.polls = atoi(b);
            addStep(st);
        } else if (strcmp(cmd, "press") == 0 && n >= 2) {
            st.op = OP_INPUT;
            st.buttons = parseButtons(a, &ok);
            st.polls = 3;
            addStep(st);
            st.buttons = 0;
            addStep(st);
        } else if (strcmp(cmd, "mash") == 0 && n >= 3) {
            int total = atoi(b), done = 0, cycle = 0;
            unsigned int buttons = parseButtons(a, &ok);
            st.op = OP_INPUT;
            while (done < total) {
                st.buttons = buttons;
                st.polls = MASH_ON_POLLS;
                addStep(st);
                st.buttons = 0;
                st.polls = mashOffPolls[cycle++ % 3];
                addStep(st);
                done += MASH_ON_POLLS + st.polls;
            }
        } else if (strcmp(cmd, "stick") == 0 && n >= 4) {
            st.op = OP_INPUT;
            st.x = atoi(a);
            st.y = atoi(b);
            st.polls = atoi(c);
            addStep(st);
        } else if (strcmp(cmd, "until") == 0) {
            char size[16], cmp[4], value[32], timeout[32], mash[32];
            int x, y, soft = 0;
            if (sscanf(line, "%31s %255s %15s %3s %31s %31s %31s %d %d %d", cmd, a, size, cmp, value, timeout, mash, &x, &y, &soft) < 9) {
                ok = 0;
            } else {
                st.op = OP_UNTIL;
                st.addr = (unsigned int)strtoul(a, NULL, 0);
                st.size = atoi(size);
                snprintf(st.cmp, sizeof(st.cmp), "%s", cmp);
                st.value = (unsigned int)strtoul(value, NULL, 0);
                st.polls = atoi(timeout);
                st.buttons = (unsigned int)strtoul(mash, NULL, 0);
                st.x = x;
                st.y = y;
                st.soft = soft;
                ok = (st.size == 1 || st.size == 2 || st.size == 4);
                addStep(st);
            }
        } else if (strcmp(cmd, "goto") == 0) {
            char xa[32], za[32];
            if (sscanf(line, "%31s %31s %31s %f %f %f %d", cmd, xa, za, &st.gx, &st.gz, &st.tol, &st.polls) != 7) {
                ok = 0;
            } else {
                st.op = OP_GOTO;
                st.addr = (unsigned int)strtoul(xa, NULL, 0);
                st.addr2 = (unsigned int)strtoul(za, NULL, 0);
                addStep(st);
            }
        } else if (strcmp(cmd, "log") == 0 && n >= 3) {
            st.op = OP_LOG;
            st.addr = (unsigned int)strtoul(a, NULL, 0);
            st.size = atoi(b);
            snprintf(st.arg, sizeof(st.arg), "%s", c);
            ok = (st.size == 1 || st.size == 2 || st.size == 4);
            addStep(st);
        } else if (strcmp(cmd, "poke") == 0 && n >= 4) {
            st.op = OP_POKE;
            st.addr = (unsigned int)strtoul(a, NULL, 0);
            st.size = atoi(b);
            st.value = (unsigned int)strtoul(c, NULL, 0);
            ok = (st.size == 1 || st.size == 2 || st.size == 4);
            addStep(st);
        } else if (strcmp(cmd, "shot") == 0 && n >= 2) {
            st.op = OP_SHOT;
            snprintf(st.arg, sizeof(st.arg), "%s", a);
            addStep(st);
        } else if (strcmp(cmd, "savestate") == 0 && n >= 2) {
            st.op = OP_SAVESTATE;
            snprintf(st.arg, sizeof(st.arg), "%s", a);
            addStep(st);
        } else if (strcmp(cmd, "reset") == 0) {
            st.op = OP_RESET;
            addStep(st);
        } else if (strcmp(cmd, "quit") == 0) {
            st.op = OP_QUIT;
            addStep(st);
        } else {
            ok = 0;
        }
        if (!ok) {
            logf_("[harness] error: %s:%d: cannot parse: %s", path, lineNo, line);
            fclose(f);
            return 0;
        }
    }
    fclose(f);
    return 1;
}

static unsigned char* getRdram(void) {
    static unsigned char* rdram;
    if (!rdram && debugMemGetPointer) rdram = (unsigned char*)debugMemGetPointer(M64P_DBG_PTR_RDRAM);
    return rdram;
}

/* Reads RDRAM the way mupen64plus stores it: 32-bit words in host (little-endian) order. */
static int readMem(unsigned int addr, int size, unsigned int* out) {
    unsigned char* rdram = getRdram();
    unsigned int p = addr & 0x7FFFFF;

    if (!rdram) return 0;
    switch (size) {
        case 4: *out = *(unsigned int*)(rdram + (p & ~3u)); break;
        case 2: *out = *(unsigned short*)(rdram + ((p ^ 2u) & ~1u)); break;
        default: *out = rdram[p ^ 3u]; break;
    }
    return 1;
}

static int writeMem(unsigned int addr, int size, unsigned int value) {
    unsigned char* rdram = getRdram();
    unsigned int p = addr & 0x7FFFFF;

    if (!rdram) return 0;
    switch (size) {
        case 4: *(unsigned int*)(rdram + (p & ~3u)) = value; break;
        case 2: *(unsigned short*)(rdram + ((p ^ 2u) & ~1u)) = (unsigned short)value; break;
        default: rdram[p ^ 3u] = (unsigned char)value; break;
    }
    return 1;
}

static int compare(const char* op, unsigned int a, unsigned int b) {
    if (strcmp(op, "==") == 0) return a == b;
    if (strcmp(op, "!=") == 0) return a != b;
    if (strcmp(op, "<") == 0) return a < b;
    if (strcmp(op, ">") == 0) return a > b;
    if (strcmp(op, "<=") == 0) return a <= b;
    if (strcmp(op, ">=") == 0) return a >= b;
    if (strcmp(op, "&") == 0) return (a & b) != 0;
    if (strcmp(op, "!&") == 0) return (a & b) == 0;
    return 0;
}

/* Runs zero-length steps (shots, savestates, quit) and returns the current input step, or NULL at the end. */
static Step* currentInputStep(void) {
    while (stepIndex < numSteps) {
        Step* st = &steps[stepIndex];
        switch (st->op) {
            case OP_INPUT:
                if (stepPollsDone < st->polls) return st;
                stepIndex++;
                stepPollsDone = 0;
                break;
            case OP_SHOT:
                logf_("[harness] poll=%ld shot %s", pollCount, st->arg);
                if (coreDoCommand) coreDoCommand(M64CMD_TAKE_NEXT_SCREENSHOT, 0, NULL);
                stepIndex++;
                return NULL; /* one frame of no input so the shot lands before the next command */
            case OP_SAVESTATE:
                logf_("[harness] poll=%ld savestate %s", pollCount, st->arg);
                if (coreDoCommand) coreDoCommand(M64CMD_STATE_SAVE, 1, st->arg);
                stepIndex++;
                break;
            case OP_QUIT:
                stepIndex = numSteps;
                break;
            case OP_RESET:
                logf_("[harness] poll=%ld reset", pollCount);
                if (coreDoCommand) coreDoCommand(M64CMD_RESET, 1, NULL);
                stepIndex++;
                return NULL;
            case OP_LOG: {
                unsigned int v = 0;
                if (readMem(st->addr, st->size, &v)) {
                    if (st->arg[0] == 'f') {
                        float f;
                        memcpy(&f, &v, sizeof(f));
                        logf_("[harness] poll=%ld log 0x%08X = %.2f", pollCount, st->addr, f);
                    } else {
                        logf_("[harness] poll=%ld log 0x%08X = 0x%X", pollCount, st->addr, v);
                    }
                }
                stepIndex++;
                break;
            }
            case OP_POKE:
                if (writeMem(st->addr, st->size, st->value)) {
                    logf_("[harness] poll=%ld poke 0x%08X = 0x%X", pollCount, st->addr, st->value);
                } else {
                    logf_("[harness] error: poll=%ld poke 0x%08X: no RDRAM", pollCount, st->addr);
                }
                stepIndex++;
                break;
            case OP_GOTO: {
                unsigned int xv, zv;
                float x, z, dx, dz, sx, sy, len;
                if (!readMem(st->addr, 4, &xv) || !readMem(st->addr2, 4, &zv)) {
                    logf_("[harness] error: poll=%ld cannot read RDRAM", pollCount);
                    stepIndex = numSteps;
                    break;
                }
                memcpy(&x, &xv, sizeof(x));
                memcpy(&z, &zv, sizeof(z));
                dx = st->gx - x;
                dz = st->gz - z;
                if (dx * dx + dz * dz <= st->tol * st->tol) {
                    logf_("[harness] poll=%ld goto %.0f,%.0f ok at %.1f,%.1f after %d polls", pollCount, st->gx, st->gz, x, z, stepPollsDone);
                    stepIndex++;
                    stepPollsDone = 0;
                    break;
                }
                if (stepPollsDone >= st->polls) {
                    logf_("[harness] error: poll=%ld goto %.0f,%.0f timeout at %.1f,%.1f", pollCount, st->gx, st->gz, x, z);
                    stepIndex = numSteps;
                    break;
                }
                stepPollsDone++;
                /* invert world = sx*(1,-1) + sy*(-1,-1) */
                sx = (dx - dz) / 2.0f;
                sy = -(dx + dz) / 2.0f;
                len = sx * sx + sy * sy;
                mashStep = *st;
                mashStep.buttons = 0;
                if (len > 0.0f) {
                    float scale = 80.0f / __builtin_sqrtf(len);
                    mashStep.x = (int)(sx * scale);
                    mashStep.y = (int)(sy * scale);
                }
                return &mashStep;
            }
            case OP_UNTIL: {
                unsigned int v = 0;
                if (!readMem(st->addr, st->size, &v)) {
                    logf_("[harness] error: poll=%ld cannot read RDRAM (DebugMemGetPointer unavailable)", pollCount);
                    stepIndex = numSteps;
                    break;
                }
                if (compare(st->cmp, v, st->value)) {
                    logf_("[harness] poll=%ld until 0x%08X %s 0x%X ok after %d polls", pollCount, st->addr, st->cmp, st->value, stepPollsDone);
                    stepIndex++;
                    stepPollsDone = 0;
                    break;
                }
                if (stepPollsDone >= st->polls) {
                    if (st->soft) {
                        logf_("[harness] poll=%ld soft timeout: 0x%08X is 0x%X, wanted %s 0x%X", pollCount, st->addr, v, st->cmp, st->value);
                        stepIndex++;
                        stepPollsDone = 0;
                        break;
                    }
                    logf_("[harness] error: poll=%ld timeout: 0x%08X is 0x%X, wanted %s 0x%X", pollCount, st->addr, v, st->cmp, st->value);
                    stepIndex = numSteps;
                    break;
                }
                stepPollsDone++;
                mashStep = *st;
                mashStep.buttons = mashDown() ? st->buttons : 0;
                return &mashStep;
            }
        }
    }
    return NULL;
}

EXPORT m64p_error PluginStartup(m64p_dynlib_handle coreHandle, void* context, void (*debugCallback)(void*, int, const char*)) {
    const char* scriptPath = getenv("M64H_SCRIPT");
    const char* logPath = getenv("M64H_LOG");

    (void)context;
    (void)debugCallback;
    if (logPath) logFile = fopen(logPath, "w");
    coreDoCommand = (ptr_CoreDoCommand)dlsym(coreHandle, "CoreDoCommand");
    debugMemGetPointer = (ptr_DebugMemGetPointer)dlsym(coreHandle, "DebugMemGetPointer");
    if (!scriptPath || !loadScript(scriptPath)) {
        logf_("[harness] error: no usable script (set M64H_SCRIPT)");
        numSteps = 0;
    }
    logf_("[harness] loaded %d steps", numSteps);
    return M64ERR_SUCCESS;
}

EXPORT m64p_error PluginShutdown(void) {
    free(steps);
    steps = NULL;
    numSteps = 0;
    if (logFile) {
        fclose(logFile);
        logFile = NULL;
    }
    return M64ERR_SUCCESS;
}

EXPORT m64p_error PluginGetVersion(m64p_plugin_type* type, int* version, int* apiVersion, const char** name, int* caps) {
    if (type) *type = M64PLUGIN_INPUT;
    if (version) *version = 0x010000;
    if (apiVersion) *apiVersion = INPUT_API_VERSION;
    if (name) *name = "input script";
    if (caps) *caps = 0;
    return M64ERR_SUCCESS;
}

EXPORT void InitiateControllers(CONTROL_INFO info) {
    int i;
    for (i = 0; i < 4; i++) {
        info.Controls[i].Present = (i == 0);
        info.Controls[i].RawData = 0;
        info.Controls[i].Plugin = PLUGIN_NONE;
    }
}

EXPORT void GetKeys(int control, BUTTONS* keys) {
    Step* st;
    static int quitSent;
    static int endPolls;

    keys->Value = 0;
    if (control != 0) return;

    pollCount++;
    st = currentInputStep();
    if (st) {
        keys->Value = st->buttons & 0xFFFF;
        keys->X_AXIS = st->x;
        keys->Y_AXIS = st->y;
        if (st->op == OP_INPUT) stepPollsDone++;
    } else if (stepIndex >= numSteps && !quitSent && ++endPolls > END_GRACE_POLLS) {
        /* the grace period lets a screenshot requested on the last line land */
        quitSent = 1;
        logf_("[harness] poll=%ld quit", pollCount);
        if (coreDoCommand) coreDoCommand(M64CMD_STOP, 0, NULL);
    }
}

EXPORT void ControllerCommand(int control, unsigned char* command) { (void)control; (void)command; }
EXPORT void ReadController(int control, unsigned char* command) { (void)control; (void)command; }
EXPORT int RomOpen(void) {
    stepIndex = 0;
    stepPollsDone = 0;
    pollCount = 0;
    return 1;
}
EXPORT void RomClosed(void) {}
EXPORT void SDL_KeyDown(int keymod, int keysym) { (void)keymod; (void)keysym; }
EXPORT void SDL_KeyUp(int keymod, int keysym) { (void)keymod; (void)keysym; }
EXPORT void RenderCallback(void) {}
