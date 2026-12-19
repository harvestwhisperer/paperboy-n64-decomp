#include "common.h"
#include "src/seg2/screen_table.h"

// The screens: id and name; 0x39 ends the table.
static ScreenTable_Entry gScreenTableEntries[] = {
    { 0x00, "NCE0" },
    { 0x0B, "TOP" },
    { 0x0C, "TT1" },
    { 0x0D, "GMWM" },
    { 0x01, "AA00" },
    { 0x02, "AB00" },
    { 0x03, "AC00" },
    { 0x04, "AD00" },
    { 0x05, "AE00" },
    { 0x06, "MCB0" },
    { 0x07, "AH00" },
    { 0x08, "AF00" },
    { 0x09, "AI00" },
    { 0x0A, "NC00" },
    { 0x10, "BA00" },
    { 0x11, "BB00" },
    { 0x12, "BC00" },
    { 0x13, "BD00" },
    { 0x14, "BE00" },
    { 0x15, "BG00" },
    { 0x16, "BH00" },
    { 0x17, "BF00" },
    { 0x18, "BI00" },
    { 0x19, "BJ00" },
    { 0x1A, "CA00" },
    { 0x1B, "CB00" },
    { 0x1C, "CC00" },
    { 0x1D, "CD00" },
    { 0x1E, "CE00" },
    { 0x1F, "CG00" },
    { 0x20, "CH00" },
    { 0x21, "CF00" },
    { 0x22, "CI00" },
    { 0x23, "FA00" },
    { 0x24, "Q1NO" },
    { 0x25, "Q2NO" },
    { 0x27, "DF00" },
    { 0x26, "DE00" },
    { 0x28, "SGJ1" },
    { 0x29, "DC00" },
    { 0x2C, "DD00" },
    { 0x2A, "SGM1" },
    { 0x2B, "DJ00" },
    { 0x2D, "DA00" },
    { 0x30, "EA00" },
    { 0x31, "EB00" },
    { 0x32, "EC00" },
    { 0x33, "ED00" },
    { 0x35, "EE00" },
    { 0x34, "EF00" },
    { 0x36, "EG00" },
    { 0x2E, "EI00" },
    { 0x2F, "EJ00" },
    { 0x37, "EK00" },
    { 0x38, "EL00" },
    { 0x39, NULL },
};

ScreenTable* gScreenTable = NULL;
ScreenTable_Entry* gScreenEntries = gScreenTableEntries;

ScreenTable::ScreenTable() {
    count = 0;
    gScreenTable = this;
}

ScreenTable::~ScreenTable() {
    gScreenTable = NULL;
}

// The name of screen `id`, or NULL.
const char* ScreenTable::getScreenName(s32 id) {
    ScreenTable_Entry* e = gScreenEntries;
    while (e->id != 0x39) {
        if (e->id == id) {
            return e->name;
        }
        e++;
    }
    return NULL;
}

// Counts the screen table's entries.
void ScreenTable::countScreens() {
    ScreenTable_Entry* e = gScreenEntries;
    s32 n = 0;
    while (e->id != 0x39) {
        e++;
        n++;
    }
    count = n;
}

void ScreenTable::init() {
}

void ScreenTable::release() {
}

// The linker filled the rest of the word after the last literal.
#if defined(VERSION_US)
RODATA_JUNK("0x6E, 0x64, 0x42");
#else
RODATA_JUNK("0x00, 0x00, 0x00");
#endif
