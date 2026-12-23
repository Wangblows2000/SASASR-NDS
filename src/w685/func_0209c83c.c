#include <nitro/types.h>
#include "w34/avail.h"

#pragma thumb on

BOOL func_0209bfb0(void);
s32 func_0209bda4(s32 sock, void *buf, s32 len, s32 flags, W34SockAddr *from, s32 *fromLen);
s32 func_0209c7c0(const char *buf, s32 len, W34SockAddr *from, u32 *result);
void func_0209bd10(s32 sock);
u32 func_0209c198(void);
void func_0209c6f8(void);

s32 func_0209c83c(void) {
    char buf[0x40];
    W34SockAddr from;
    s32 fromLen = 8;
    u32 result;
    s32 n;
    if (data_02120ee4.sock == -1) {
        data_02120e60 = 1;
        return 1;
    }
    if (func_0209bfb0()) {
        n = func_0209bda4(data_02120ee4.sock, buf, 0x40, 0, &from, &fromLen);
        if (func_0209c7c0(buf, n, &from, &result) == 0) {
            func_0209bd10(data_02120ee4.sock);
            /* the dead length local is reused for the first flag test */
            fromLen = result & 1;
            if (fromLen != 0) {
                data_02120e60 = 2;
                return 2;
            }
            if ((result & 2) != 0) {
                data_02120e60 = 3;
                return 3;
            }
            data_02120e60 = 1;
            return 1;
        }
    }
    if (func_0209c198() > data_02120ee4.lastSend + 2000) {
        if (data_02120ee4.tries == 1) {
            func_0209bd10(data_02120ee4.sock);
            data_02120e60 = 1;
            return 1;
        }
        func_0209c6f8();
        data_02120ee4.tries++;
    }
    return 0;
}

#pragma thumb reset
