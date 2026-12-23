// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/NitroWiFi/ssl/ssl_sha1.h"

#pragma thumb on
void char_from_long_sha1(u8 *out, const u32 *in, u32 len) {
    u32 i;
    u32 v;
    len /= 4;
    for (i = 0; i < len; i++) {
        v = *in++;
        *out++ = v >> 24;
        *out++ = v >> 16;
        *out++ = v >> 8;
        *out++ = v;
    }
}
#pragma thumb reset
