#include <nitro/types.h>
#include "libs/GameSpy/gp/gpiUtility.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/GameSpy/gp/gpiCallback.h"
#include "libs/MSL/common/string.h"
#include "libs/MSL/common/strtoul.h"

#pragma thumb on

void strzcpy(s32 p0, s32 p1, s32 p2) {
    ((s32 (*)())strncpy)();
    *(u8 *)(((s32)p0 + (s32)p2) - 0x1) = 0;
}

BOOL gpiCheckForError(u8 **p, const char *s, s32 flag) {
    u8 *o = *p;
    char buf[0x10];
    if (strncmp(s, data_021114f0, 7) == 0) {
    if (gpiValueForKey(s, data_021114f8, buf, 0x10)) {
        *(s32 *)(o + 0x5b8) = ((int (*)(const char *))atoi)(buf);
    }
    if (!gpiValueForKey(s, data_02111500, (char *)o, 0x100)) {
            o[0] = 0;
        }
        if (flag) {
            BOOL b = strstr(s, data_0211150c) != 0 ? TRUE : FALSE;
            gpiCallErrorCallback(p, 4, b ? 1 : 0);
        }
        return TRUE;
    }
    return FALSE;
}

BOOL gpiValueForKey(const char *src, const char *key, char *dst, int n) {
    int i = 0;
    char term = key[i];
    char *f = strstr(src, key);
    char *p;
    char c;
    if (f == 0) {
        return i;
    }
    p = f + strlen(key);
    while (i < n - 1 && (c = p[i]) != 0 && c != term) {
        dst[i] = c;
        i++;
    }
    dst[i] = 0;
    return TRUE;
}

int gpiCheckSocketConnect(void *p, s32 sock, s32 *out) {
    s32 wr = 0;
    s32 ex = 0;
    s32 r = GSISocketSelect(sock, 0, (BOOL *)&wr, (BOOL *)&ex);
    if (r == -1) {
        gsDebugFormat(1, 0, 1, data_02111514);
        gpiSetError(p, 5, (s32)data_02111528);
        gpiCallErrorCallback(p, 3, 1);
        return 3;
    }
    if (r > 0) {
        if (ex != 0) {
            gsDebugFormat(1, 0, 1, data_02111560);
            *out = 4;
            return 0;
        }
        if (wr != 0) {
            gsDebugFormat(1, 0, 8, data_02111578);
            *out = 3;
            return 0;
        }
    }
    *out = 0;
    return 0;
}

int gpiReadKeyAndValue(u8 **p, const char *s, s32 *pos, char *key, char *val) {
    const char *start;
    char c;
    s32 m;
    s32 n;
    start = s + *pos;
    if (*start != '\\') {
        gpiSetError((u8 *)p, 1, (s32)data_02111590);
        gpiCallErrorCallback(p, 3, 1);
        return 3;
    }
    s = start + 2;
    c = start[1];
    n = 0;
    while (c != '\\') {
        if (c == 0) {
            gpiSetError((u8 *)p, 1, (s32)data_02111590);
            gpiCallErrorCallback(p, 3, 1);
            return 3;
        }
        if (n == 0x1ff) {
            gpiSetError((u8 *)p, 1, (s32)data_02111590);
            gpiCallErrorCallback(p, 3, 1);
            return 3;
        }
        *key = c;
        c = *s;
        key++;
        n++;
        s++;
    }
    *key = 0;
    m = 0;
    while ((c = *s++) != '\\' && c != 0) {
        if (m == 0x1ff) {
            gpiSetError((u8 *)p, 1, (s32)data_02111590);
            gpiCallErrorCallback(p, 3, 1);
            return 3;
        }
        *val = c;
        val++;
        m++;
    }
    *val = 0;
    *pos += s - start - 1;
    return 0;
}

void gpiSetError(u8 *p0, s32 p1, s32 p2) {
    s32 t0 = *(u32 *)p0;
    strzcpy(*(u32 *)p0, p2, 0x100);
    *(u32 *)((u8 *)t0 + 0x5b8) = p1;
}

void gpiSetErrorString(u8 *p0, s32 p1) {
    strzcpy(*(u32 *)p0, p1, 0x100);
}

void gpiEncodeString(const char *s, char *out) {
    char buf[0x20];
    u32 i;
    u32 len = strlen(s);
    Util_RandSeed(0x79707367);
    for (i = 0; i < len; i++) {
        char k = Util_RandInt(0, 0xff);
        buf[i] = s[i] ^ k;
    }
    buf[i] = 0;
    B64Encode(buf, out, len, 1);
}

#pragma thumb reset

