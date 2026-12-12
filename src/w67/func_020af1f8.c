#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xc];
    u32 **addrList;
} UnkHost_020af1f8;

extern const u16 data_02102e5c[];

char *func_020e3954(const char *s, s32 c);
void func_020e1294(void *dst, const void *src, u32 n);
s32 func_020e49ac(const char *s);
u32 func_0209be34(const char *s);
UnkHost_020af1f8 *func_020b8b48(const char *s);

#define IS_DIGIT(c) ((u32)(c) >= 0x80 ? 0 : (data_02102e5c[(c)] & 8))

BOOL func_020af1f8(const char *str, u32 *outAddr, u16 *outPort) {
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
        colon = func_020e3954(str, ':');
        if (colon == NULL) {
            port = 0;
        } else {
            if (colon == str) {
                str = NULL;
            } else {
                n = colon - str;
                func_020e1294(buf, str, n);
                buf[n] = 0;
                str = buf;
            }
            for (p = colon + 1; *p != 0; p++) {
                if (!IS_DIGIT(*p)) {
                    return FALSE;
                }
            }
            val = func_020e49ac(colon + 1);
            if (val < 0 || val > 0xffff) {
                return FALSE;
            }
            port = val;
        }
        if (str != NULL) {
            addr = func_0209be34(str);
            if (addr == -1) {
                he = func_020b8b48(str);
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
