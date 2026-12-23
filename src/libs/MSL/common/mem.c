#include <nitro/types.h>
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/mem_funcs.h"

#pragma thumb on
void *memcpy(void *dst, const void *src, u32 n) {
    const u8 *s = (const u8 *)src;
    u8 *d = (u8 *)dst;

    for (; n != 0; n--) {
        *d++ = *s++;
    }
    return dst;
}

void *memmove(void *dst, const void *src, u32 n) {
    const u8 *s;
    u8 *d;

    if ((const u8 *)src >= (u8 *)dst) {
        s = (const u8 *)src;
        d = (u8 *)dst;
        for (; n != 0; n--) {
            *d++ = *s++;
        }
    } else {
        s = (const u8 *)src + n;
        d = (u8 *)dst + n;
        for (; n != 0; n--) {
            *--d = *--s;
        }
    }
    return dst;
}

s32 memset(s32 p0) {
    ((s32 (*)())__fill_mem)();
    return (s32)p0;
}

void *memchr(const void *src, int c, u32 n) {
    const u8 *p = (const u8 *)src;
    u8 ch = c;

    for (; n != 0; n--) {
        if (*p++ == ch) {
            return (void *)(p - 1);
        }
    }
    return NULL;
}

void *__memrchr(const void *src, int c, u32 n) {
    u8 ch = c;
    const u8 *p = (const u8 *)src + n;

    for (; n != 0; n--) {
        if (*--p == ch) {
            return (void *)p;
        }
    }
    return NULL;
}

int memcmp(const void *a, const void *b, u32 n) {
    const u8 *p1 = (const u8 *)a;
    const u8 *p2 = (const u8 *)b;

    for (; n != 0; n--) {
        if (*p1++ != *p2++) {
            return (p1[-1] < p2[-1]) ? -1 : 1;
        }
    }
    return 0;
}
#pragma thumb reset

