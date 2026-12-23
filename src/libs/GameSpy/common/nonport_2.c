#include <nitro/types.h>
#include "libs/GameSpy/common/nonport.h"
#include "libs/DWC/match/dwc_match.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/string.h"
#include "libs/NitroSDK/os/os_mutex.h"
#include "libs/NitroSDK/os/os_printf.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroSDK/os/os_tick.h"
#include "libs/NitroSDK/os/os_valarm.h"
#include "libs/NitroWiFi/SOC/soc.h"

#pragma thumb on

BOOL IsPrivateIP(const u32 *addr) {
    u32 x = *addr;
    u32 a = (u8)(x >> 24) | ((x >> 8) & 0x0000ff00) | ((x << 8) & 0x00ff0000) | ((x << 24) & 0xff000000);
    s32 b0 = (u8)(a >> 24);
    s32 b1 = (u8)(a >> 16);
    if (b0 == 10) {
        return TRUE;
    }
    if (b0 == 0xac && b1 >= 16 && b1 <= 31) {
        return TRUE;
    }
    if (b0 == 0xc0 && b1 == 0xa8) {
        return TRUE;
    }
    return FALSE;
}

void gsiInitializeCriticalSection(void) {
    ((s32 (*)())OS_InitMutex)();
}

void gsiEnterCriticalSection(void) {
    ((s32 (*)())OS_LockMutex)();
}

void gsiLeaveCriticalSection(void) {
    ((s32 (*)())OS_UnlockMutex)();
}

u32 gsiTimeInSec(u32 *out) {
    u32 t = _ll_udiv(OS_GetTick() << 6, 0x1ff6210);
    if (out != 0) {
        *out = t;
    }
    return t;
}

s32 gsiStartResolvingThread(s32 p0, u8 *p1) {
    gsDebugFormat(8, 3, 0x10, data_0210f164);
    s32 t0 = (s32)SOC_GetHostByName((const char *)p0);
    if (t0 == 0) {
        return -1;
    }
    s32 t1 = ((s32 (*)())gsimalloc)(8);
    if (t1 == 0) {
        return -1;
    }
    *(u32 *)((u8 *)t1 + 0x4) = *(u32 *)*(u32 *)*(u32 *)((u8 *)t0 + 0xc);
    *(u32 *)p1 = t1;
    return 0;
}

void gsiCancelResolvingThread(void) {
    ((s32 (*)())gsifree)();
}

s32 gsiGetResolvedIP(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x4);
    ((s32 (*)())gsifree)();
    return t0;
}

s32 goastrdup(s32 p0) {
    if ((s32)p0 == 0) {
        return 0;
    }
    s32 t0 = strlen((const char *)p0);
    s32 t1 = ((s32 (*)())gsimalloc)((t0 + 0x1));
    if (t1 != 0) {
        strcpy((char *)t1, (const char *)p0);
    }
    return t1;
}

char *_strlwr(char *s) {
    char *ret = s;
    s32 c;
    while ((c = *s) != 0) {
        if (c >= 0 && c < 0x80) {
            c = __lower_mapC[c];
        }
        *s = c;
        s++;
    }
    return ret;
}

void SocketStartUp(void) {
}

void SocketShutDown(void) {
}

u64 current_time(void) {
    return _ll_udiv(OS_GetTick() << 6, 0x82ea);
}

u64 current_time_hires(void) {
    return _ll_udiv(OS_GetTick() * 64000ULL, 0x82ea);
}

void msleep(void) {
    ((s32 (*)())OS_Sleep)();
}

u32 nextlongrand(u32 seed) {
    u32 lo, hi;
    lo = 16807 * (seed & 0xffff);
    hi = 16807 * (seed >> 16);
    lo += (hi & 0x7fff) << 16;
    if (lo > 0x7fffffff) {
        lo = (lo & 0x7fffffff) + 1;
    }
    lo += hi >> 15;
    if (lo > 0x7fffffff) {
        lo = (lo & 0x7fffffff) + 1;
    }
    return lo;
}

void longrand(void) {
    s32 t0 = nextlongrand(*(u32 *)((u8 *)data_0210ef34 + 0x4));
    *(u32 *)((u8 *)data_0210ef34 + 0x4) = t0;
}

void Util_RandSeed(s32 p0) {
    s32 v0;
    if ((s32)p0 != 0) {
        v0 = (0x7fffffff & (s32)p0);
    } else {
        v0 = 1;
    }
    *(u32 *)((u8 *)data_0210ef34 + 0x4) = v0;
}

u32 Util_RandInt(u32 lo, u32 hi) {
    u32 range = hi - lo;
    u32 r;
    if (range == 0) {
        return lo;
    }
    r = ((u32 (*)(void))longrand)() % range;
    return r + lo;
}

void QuartToTrip(const char *in, u8 *out, s32 n) {
    if (n >= 2) {
        out[0] = (in[0] << 2) | (in[1] >> 4);
    }
    if (n >= 3) {
        out[1] = ((in[1] & 0xf) << 4) | (in[2] >> 2);
    }
    if (n >= 4) {
        out[2] = ((in[2] & 3) << 6) | in[3];
    }
}

void TripToQuart(const char *in, char *out, s32 n) {
    u8 buf[3];
    s32 i;
    for (i = 0; i < n; i++) {
        buf[i] = in[i];
    }
    for (; i < 3; i++) {
        buf[i] = 0;
    }
    out[0] = buf[0] >> 2;
    out[1] = ((buf[0] & 3) << 4) | (buf[1] >> 4);
    out[2] = ((buf[1] & 0xf) << 2) | (buf[2] >> 6);
    out[3] = buf[2] & 0x3f;
}

void B64Decode(const s8 *src, u8 *dst, s32 len, s32 *outLen, s32 mode) {
    const s8 *tab;
    s32 i = 0;
    s32 n = 0;
    u8 buf[4];
    s32 c;
    switch (mode) {
    case 1:
        tab = sAlternateEncoding_nonport;
        break;
    case 2:
        tab = sUrlSafeEncoding_nonport;
        break;
    default:
        tab = sDefaultEncoding_nonport;
        break;
    }
    if (len <= 0) {
        if (outLen != NULL) {
            *outLen = 0;
        }
        *dst = 0;
        return;
    }
    for (; i < len && src[i] != tab[2]; i++) {
        c = src[i];
        if (c >= '0' && c <= '9') {
            buf[i % 4] = c + 4;
        } else if (c >= 'a' && c <= 'z') {
            buf[i % 4] = c - 0x47;
        } else if (c >= 'A' && c <= 'Z') {
            buf[i % 4] = c - 0x41;
        } else if (tab[0] == c) {
            buf[i % 4] = 0x3e;
        } else if (tab[1] == c) {
            buf[i % 4] = 0x3f;
        } else if (tab[2] == src[i] || src[i] == 0) {
            break;
        } else {
            if (outLen != NULL) {
                *outLen = 0;
            }
            *dst = 0;
            return;
        }
        if (i % 4 == 3) {
            QuartToTrip(buf, dst + n, 4);
            n += 3;
        }
    }
    if (i != 0 && (i %= 4) != 0) {
        ((void (*)(void *, s32, u32))memset)(buf + i, tab[2], 4 - i);
        QuartToTrip(buf, dst + n, i);
        if (i == 3) {
            n += 2;
        } else {
            n += 1;
        }
    }
    if (outLen != NULL) {
        *outLen = n;
    }
}

void B64Encode(const char *in, char *out, s32 len, s32 mode) {
    const char *tbl;
    char *start = out;
    char *end;
    s32 n;
    s32 c;

    n = len;
    switch (mode) {
    case 1:
        tbl = sAlternateEncoding_nonport;
        break;
    case 2:
        tbl = sUrlSafeEncoding_nonport;
        break;
    default:
        tbl = sDefaultEncoding_nonport;
        break;
    }
    for (; n > 0; n -= 3) {
        TripToQuart(in, out, n < 3 ? n : 3);
        out += 4;
        in += 3;
    }
    end = out;
    c = len % 3;
    if (c == 1) {
        end = out - 2;
    } else if (c == 2) {
        end = out - 1;
    }
    *out = 0;
    while (out > start) {
        out--;
        if (out >= end) {
            c = tbl[2];
        } else {
            c = out[0];
            if (c <= 25) {
                c += 'A';
            } else if (c <= 51) {
                c += 'a' - 26;
            } else if (c <= 61) {
                c -= 4;
            } else if (c == 62) {
                c = tbl[0];
            } else if (c == 63) {
                c = tbl[1];
            } else {
                continue;
            }
        }
        *out = c;
    }
}

void gsiDebugCallback(void) {
}

void gsDebugVaList(s32 type, s32 cat, s32 level, const char *fmt, char *ap) {
    if (gGSIDebugInstance.init == 0) {
        gGSIDebugInstance.init = 1;
        ((void (*)(void *))gsiInitializeCriticalSection)(data_02120e10);
    }
    ((void (*)(void *))gsiEnterCriticalSection)(data_02120e10);
    if (data_02120e28[type][cat] & level) {
        if (gGSIDebugInstance.cb != 0) {
            gGSIDebugInstance.cb(type, cat, level, fmt, ap);
        } else {
            ((void (*)(s32, s32, s32, const char *, char *))gsiDebugCallback)(type, cat, level, fmt, ap);
        }
    }
    ((void (*)(void *))gsiLeaveCriticalSection)(data_02120e10);
}

void gsDebugFormat(s32 type, s32 cat, s32 level, const char *fmt, ...) {
    char *ap = (char *)((u32)&fmt & ~3U) + 4;
    gsDebugVaList(type, cat, level, fmt, ap);
}

void HexEncode16(const u8 *data, char *out, u32 len) {
    u32 odd;
    char *ascii;
    u32 c;
    ascii = out + 0x29;
    odd = len & 1;
    ((void (*)(void *, s32, u32))memset)(out, ' ', 0x40);
    while (len--) {
        c = *data++;
        OS_SPrintf(out, data_0210f190, c);
        if ((c >= 0x80 ? 0 : (__ctype_mapC[c] & 0x10)) != 0) {
            *ascii = c;
        } else {
            *ascii = '.';
        }
        ascii++;
        out += 2;
        if ((len & 1) == odd) {
            *out++ = ' ';
        }
    }
    *out = ' ';
    *ascii = 0;
}

void gsDebugBinary(s32 type, s32 cat, s32 level, const u8 *data, s32 len) {
    char buf[0x50];
    s32 n;
    s32 rem = len;
    while (rem > 0) {
        n = rem < 16 ? rem : 16;
        HexEncode16(data, buf, n);
        gsDebugFormat(type, cat, level, data_0210f198, buf);
        rem -= n;
        data += n;
    }
}

void func_0209c664(void) {
}

void gsMemoryCallbacksSet(s32 p0, s32 p1, s32 p2, s32 p3) {
    *(u32 *)((u8 *)((u8 *)&sStatics_nonport) + 0x8) = p0;
    *(u32 *)((u8 *)((u8 *)&sStatics_nonport) + 0xc) = p1;
    *(u32 *)((u8 *)((u8 *)&sStatics_nonport) + 0x10) = p2;
    *(u32 *)((u8 *)((u8 *)&sStatics_nonport) + 0x14) = p3;
}

void gsimalloc(s32 p0) {
    ((s32 (*)())*(u32 *)((u8 *)((u8 *)&sStatics_nonport) + 0x8))(p0, *(u32 *)((u8 *)((u8 *)&sStatics_nonport) + 0x8));
}

void gsirealloc(s32 p0, s32 p1) {
    ((s32 (*)())*(u32 *)((u8 *)((u8 *)&sStatics_nonport) + 0x10))(p0, p1, *(u32 *)((u8 *)((u8 *)&sStatics_nonport) + 0x10));
}

void gsifree(s32 p0) {
    if ((s32)p0 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)((u8 *)&sStatics_nonport) + 0xc))(p0, *(u32 *)((u8 *)((u8 *)&sStatics_nonport) + 0xc));
    }
}

#pragma thumb reset

