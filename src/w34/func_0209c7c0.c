#include <nitro/types.h>
#include "w34/avail.h"

#pragma thumb on

extern char data_0210f1c4[];

s32 func_020e1324(const void *a, const void *b, u32 n);

s32 func_0209c7c0(const char *buf, s32 len, W34SockAddr *from, u32 *result) {
    u32 v;
    if (len < 7) {
        return 1;
    }
    if (func_020e1324(&from->addr, &data_02120eec, 4) != 0) {
        return 1;
    }
    if (from->port != data_02120ee4.addr.port) {
        return 1;
    }
    if (func_020e1324(buf, data_0210f1c4, 3) != 0) {
        return 1;
    }
    v = ((buf[3] << 24) & 0xff000000) | ((buf[4] << 16) & 0xff0000);
    v |= (buf[5] << 8) & 0xff00;
    v |= (u8)buf[6];
    *result = v;
    return 0;
}

#pragma thumb reset
