#include <nitro/types.h>
#include "libs/MSL/common/mbstring.h"
#include "libs/MSL/common/string.h"

typedef struct UnkConv_020e11ec UnkConv_020e11ec;
typedef struct UnkLocale_020e11ec UnkLocale_020e11ec;

struct UnkConv_020e11ec {
    s32 (*conv)(void *a, const void *b, u32 n);
};

struct UnkLocale_020e11ec {
    u32 _0;
    u32 _4;
    UnkConv_020e11ec *conv;
};

#pragma thumb on
s32 mbtowc(void *a, const void *b, u32 n) {
    return (*(UnkLocale_020e11ec *)_current_locale).conv->conv(a, b, n);
}

s32 __mbtowc_noconv(u8 *p0, u8 *p1, s32 p2) {
    if ((s32)p1 == 0) {
        return 0;
    }
    if ((s32)p2 == 0) {
        return -1;
    }
    if ((s32)p0 != 0) {
        *(u16 *)p0 = *(u8 *)p1;
    }
    if (*(u8 *)p1 == 0) {
        return 0;
    }
    return 1;
}

s32 __wctomb_noconv(u8 *p0, s32 p1) {
    if ((s32)p0 == 0) {
        return 0;
    }
    *(u8 *)p0 = p1;
    return 1;
}

void wctomb(s32 p0, s32 p1) {
    ((s32 (*)())*(u32 *)((u8 *)*(u32 *)((u8 *)_current_locale + 0x8) + 0x4))(p0, p1, *(u32 *)((u8 *)*(u32 *)((u8 *)_current_locale + 0x8) + 0x4));
}

u32 wcstombs(char *s, const u16 *pwcs, u32 n) {
    char buf[4];
    u32 count = 0;
    u32 len;

    if (s == NULL || pwcs == NULL) {
        return 0;
    }
    while (count <= n) {
        if (*pwcs == 0) {
            s[count] = 0;
            break;
        }
        len = ((s32 (*)(char *, u16))wctomb)(buf, *pwcs++);
        if (count + len > n) {
            break;
        }
        strncpy(s + count, buf, len);
        count += len;
    }
    return count;
}
#pragma thumb reset

