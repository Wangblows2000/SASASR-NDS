// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"

#pragma thumb on

void Encode_rakuraku(u8 *out, const u32 *in, u32 len) {
    u32 j;
    for (j = 0; j < len; j += 4) {
        out[j] = (u8)*in;
        out[j + 1] = (u8)(*in >> 8);
        out[j + 2] = (u8)(*in >> 16);
        out[j + 3] = (u8)(*in >> 24);
        in++;
    }
}

#pragma thumb reset
