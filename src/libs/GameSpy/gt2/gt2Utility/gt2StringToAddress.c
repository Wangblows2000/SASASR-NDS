#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xc];
    u32 **addrList;
} UnkHost_020af1f8;

extern const u16 __ctype_mapC[];

char *strchr(const char *s, s32 c);
void memcpy(void *dst, const void *src, u32 n);
s32 atoi(const char *s);
u32 inet_addr(const char *s);
UnkHost_020af1f8 *SOC_GetHostByName(const char *s);

#define IS_DIGIT(c) ((u32)(c) >= 0x80 ? 0 : (__ctype_mapC[(c)] & 8))

BOOL gt2StringToAddress(const char *str, u32 *outAddr, u16 *outPort) {
    char buf[0x104];
    u32 addr = 0;
    const char *colon;
    const char *p;
    u16 port;
    s32 val;
    s32 n;
    UnkHost_020af1f8 *he;

    if (str == NULL || str[0] == 0) {
        addr = 0;
        port = 0;
    } else {
        colon = strchr(str, ':');
        if (colon == NULL) {
            port = 0;
        } else {
            if (colon == str) {
                str = NULL;
            } else {
                n = colon - str;
                memcpy(buf, str, n);
                buf[n] = 0;
                str = buf;
            }
            for (p = colon + 1; *p != 0; p++) {
                if (!IS_DIGIT(*p)) {
                    return FALSE;
                }
            }
            val = atoi(colon + 1);
            if (val < 0 || val > 0xffff) {
                return FALSE;
            }
            port = val;
        }
        if (str != NULL) {
            addr = inet_addr(str);
            if (addr == -1) {
                he = SOC_GetHostByName(str);
                if (he == NULL) {
                    return FALSE;
                }
                addr = **he->addrList;
            }
        }
    }
    if (outAddr != NULL) {
        *outAddr = addr;
    }
    if (outPort != NULL) {
        *outPort = port;
    }
    return TRUE;
}

#pragma thumb reset
