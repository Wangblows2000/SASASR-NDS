// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"

#pragma thumb on

void Decode_rakuraku(u32 *out, const u8 *in, u32 len) {
    u32 j;
    for (j = 0; j < len; j += 4) {
        *out++ = (u32)in[j] | ((u32)in[j + 1] << 8) | ((u32)in[j + 2] << 16) | ((u32)in[j + 3] << 24);
    }
}

#pragma thumb reset
