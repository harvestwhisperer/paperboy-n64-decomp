#include "common.h"

/* Character classes, indexed by the character: 0x01 space, 0x02 upper case, 0x04 lower case,
 * 0x08 digit, 0x10 hex letter, 0x20 control, 0x40 punctuation. */
u8 D_80064360[256] = {
    0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x01, 0x01, 0x01, 0x01, 0x01, 0x20, 0x20,
    0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20,
    0x01, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40,
    0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40,
    0x40, 0x12, 0x12, 0x12, 0x12, 0x12, 0x12, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02,
    0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x40, 0x40, 0x40, 0x40, 0x40,
    0x40, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04,
    0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x40, 0x40, 0x40, 0x40, 0x20,
    0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20,
    0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20,
    0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20,
    0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20,
    0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20,
    0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20,
    0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20,
    0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20,
};

long D_80064460 = 1;

char* D_80078EE0;

INCLUDE_RODATA("lib/libc/src/libc", D_80000460);

void qsort(void* base, size_t num, size_t width, int (*comp)(const void*, const void*)) {
    char* lo;
    char* hi;
    char* mid;
    char* loguy;
    char* higuy;
    size_t size;
    char* lostk[30];
    char* histk[30];
    s32 stkptr;

    if (num < 2 || width == 0) {
        return;
    }
    stkptr = 0;
    lo = base;
    hi = (char*)base + width * (num - 1);

recurse:
    size = (hi - lo) / width + 1;
    if (size <= 8) {
        shortsort(lo, hi, width, comp);
    } else {
        mid = lo + (size / 2) * width;
        swap(mid, lo, width);
        loguy = lo;
        higuy = hi + width;
        for (;;) {
            do {
                loguy += width;
            } while (loguy <= hi && comp(loguy, lo) <= 0);
            do {
                higuy -= width;
            } while (higuy > lo && comp(higuy, lo) >= 0);
            if (higuy < loguy) {
                break;
            }
            swap(loguy, higuy, width);
        }
        swap(lo, higuy, width);
        if (higuy - 1 - lo >= hi - loguy) {
            if (lo + width < higuy) {
                lostk[stkptr] = lo;
                histk[stkptr] = higuy - width;
                ++stkptr;
            }
            if (loguy < hi) {
                lo = loguy;
                goto recurse;
            }
        } else {
            if (loguy < hi) {
                lostk[stkptr] = loguy;
                histk[stkptr] = hi;
                ++stkptr;
            }
            if (lo + width < higuy) {
                hi = higuy - width;
                goto recurse;
            }
        }
    }
    --stkptr;
    if (stkptr >= 0) {
        lo = lostk[stkptr];
        hi = histk[stkptr];
        goto recurse;
    }
}

char* strtok(char* string, const char* control) {
    u8* str;
    const u8* ctrl = (const u8*)control;
    u8 map[32];
    s32 count;

    for (count = 0; count < 32; count++) {
        map[count] = 0;
    }
    do {
        map[*ctrl >> 3] |= (1 << (*ctrl & 7));
    } while (*ctrl++);

    if (string != 0) {
        str = (u8*)string;
    } else {
        str = (u8*)D_80078EE0;
    }

    while ((map[*str >> 3] & (1 << (*str & 7))) && *str) {
        str++;
    }
    string = (char*)str;
    for (; *str; str++) {
        if (map[*str >> 3] & (1 << (*str & 7))) {
            *str++ = 0;
            break;
        }
    }
    D_80078EE0 = (char*)str;
    if (string == (char*)str) {
        return 0;
    }
    return string;
}

int memcmp(const void* s1, const void* s2, size_t n) {
    const u8* u1 = (const u8*)s1;
    const u8* u2 = (const u8*)s2;
    u32 i;

    for (i = 0; i < n; i++) {
        if (u1[i] == u2[i]) {
            continue;
        }

        if (u2[i] < u1[i])
            return 1;
        return -1;
    }

    return 0;
}

void* memset(void* dst, int c, size_t n) {
    u8* p;
    u8* end;

    for (p = (u8*)dst, end = p + n; p < end; p++) {
        *p = c;
    }

    return dst;
}

int strcmp(const char* str1, const char* str2) {
    u32 i = 0;
    u8 a;
    u8 b;

    do {
        a = str1[i];
        b = str2[i];
        if (a != b) {
            if (b < a) {
                return 1;
            }
            return -1;
        }
        i++;
    } while (a != 0);
    return 0;
}

char* strcpy(char* dst, const char* src) {
    s32 i = 0;
    if (*src != 0) {
        do {
            dst[i++] = *src++;
        } while (*src != 0);
    }
    dst[i] = 0;
    return dst;
}

int rand(void) {
    s32 next = (D_80064460 * 0x343FD) + 0x269EC3;
    D_80064460 = next;
    return (next >> 16) & 0x7FFF;
}

void srand(unsigned seed) {
    D_80064460 = seed;
}

int atoi(const char* str) {
    s32 sign = 1;
    s32 result;
    s32 len;

    if (*str == '-') {
        str++;
        sign = -1;
    }
    result = 0;
    len = strlen(str);
    while (len != 0) {
        len--;
        result += (str[len] - '0') * sign;
        sign *= 10;
    }
    return result;
}

double atof(const char* str) {
    double scale = 1.0;
    double fscale = 0.1;
    double result;
    s32 i;
    s32 j;

    if (*str == '-') {
        str++;
        scale = -1.0;
        fscale = -0.1;
    }
    for (i = 0; str[i] != '.'; i++) {
        if (str[i] == 0) {
            if (i == 0) {
                return 0.0;
            }
            break;
        }
    }
    result = 0.0;
    for (j = i; j != 0;) {
        j--;
        result += (str[j] - '0') * scale;
        scale *= 10.0;
    }
    if (str[i] == 0) {
        return result;
    }
    for (j = i + 1; str[j] != 0; j++) {
        result += (str[j] - '0') * fscale;
        fscale *= 0.1;
    }
    return result;
}

char* strcat(char* dst, const char* src) {
    s32 dst_len = 0;
    s32 i;

    if (*dst != 0) {
        do {
            dst_len++;
        } while (dst[dst_len] != 0);
    }
    i = 0;
    if (*src != 0) {
        do {
            dst[dst_len + i++] = *src++;
        } while (*src != 0);
    }
    dst[dst_len + i] = 0;
    return dst;
}

int stricmp(const char* dst, const char* src) {
    int f;
    int l;

    do {
        if (((f = (u8)*dst++) >= 'A') && (f <= 'Z')) {
            f -= 'A' - 'a';
        }
        if (((l = (u8)*src++) >= 'A') && (l <= 'Z')) {
            l -= 'A' - 'a';
        }
    } while (f && f == l);

    return f - l;
}

char* strncat(char* dst, const char* src, size_t n) {
    s32 dst_len = 0;
    u32 i;

    if (*dst != 0) {
        do {
            dst_len++;
        } while (dst[dst_len] != 0);
    }
    i = 0;
    if (*src != 0) {
        do {
            if (i >= n) {
                goto end;
            }
            dst[dst_len + i++] = *src++;
        } while (*src != 0);
    }
end:
    dst[dst_len + i] = 0;
    return dst;
}

int strncmp(const char* str1, const char* str2, size_t num) {
    u32 i;
    u8 temp_a3;
    u8 temp_v1;

    for (i = 0; i < num; i++) {
        temp_a3 = (u8)str1[i];
        temp_v1 = (u8)str2[i];

        if (temp_a3 != temp_v1) {
            if (temp_v1 < temp_a3) {
                return 1;
            } else {
                return -1;
            }
        }
        if (temp_a3 == 0) {
            return 0;
        }
    }

    return 0;
}

char* strncpy(char* dst, const char* src, size_t n) {
    u32 i = 0;

    if (*src != 0) {
        do {
            if (i >= n) {
                goto end;
            }
            dst[i++] = *src++;
        } while (*src != 0);
    }
    if (i < n) {
        dst[i] = 0;
    }
end:
    return dst;
}

static inline int to_upper(int c) {
    if ((u32)(c - 'a') < 26) {
        return c - 0x20;
    }
    return c;
}

int strnicmp(const char* str1, const char* str2, size_t n) {
    u32 i;
    u8 a;
    u8 b;

    for (i = 0; i < n; i++) {
        if (to_upper(a = *str1) != to_upper(b = *str2)) {
            if (to_upper(a) > to_upper(b)) {
                return 1;
            }
            return -1;
        }
        if (a == 0) {
            return 0;
        }
        str1++;
        str2++;
    }
    return 0;
}

char* strrchr(const char* str, int c) {
    s32 i = strlen(str) - 1;

    while (i >= 0) {
        if ((u8)str[i] == c) {
            return (char*)&str[i];
        }
        i--;
    }
    return 0;
}

char* strstr(const char* str1, const char* str2) {
    char* cp = (char*)str1;
    char* s1;
    char* s2;

    if (*str2 == 0) {
        return (char*)str1;
    }
    while (*cp != 0) {
        s1 = cp;
        s2 = (char*)str2;
        while (*s1 != 0 && *s2 != 0 && *s1 == *s2) {
            s1++;
            s2++;
        }
        if (*s2 == 0) {
            return cp;
        }
        cp++;
    }
    return 0;
}

char* strupr(char* str) {
    char temp_a1;
    char* var_v1;

    for (var_v1 = str; *var_v1 != 0; var_v1++) {
        temp_a1 = *var_v1;
        if ((temp_a1 >= 'a') && (temp_a1 <= 'z')) {
            *var_v1 = temp_a1 + ('A' - 'a');
        }
    }

    return str;
}

int tolower(int c) {
    if ((u32)(c - 'A') < 26) {
        return c + 0x20;
    }
    return c;
}

int toupper(int c) {
    if ((u32)(c - 'a') < 26) {
        return c - 0x20;
    }
    return c;
}

void shortsort(void* lo, void* hi, s32 width, int (*comp)(const void*, const void*)) {
    void* p;
    void* max;
    void* cur;

    while (lo < hi) {
        cur = lo + width;
        max = lo;
        if (hi >= cur) {
            p = cur;
            do {
                if (comp(p, max) > 0) {
                    max = cur;
                }
                cur += width;
                p = cur;
            } while (hi >= cur);
        }
        swap(max, hi, width);
        hi -= width;
    }
}

void swap(void* a, void* b, s32 width) {
    u8* pa = (u8*)a;
    u8* pb = (u8*)b;
    s32 i = width - 1;

    if (pa == pb) {
        return;
    }

    while (i != -1) {
        u8 tmp = *pa;
        i--;
        *pa++ = *pb;
        *pb++ = tmp;
    }
}

void func_80006A4C(void) {
}
