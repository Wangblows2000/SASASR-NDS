// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/GameSpy/serverbrowsing/sb_serverlist.h"

#pragma thumb on

void ParseServerIPPort(u8 *ctx, const u8 *buf, s32 len, u8 *out, u16 *out2) {
    u8 flags;
    if (len < 5) {
        return;
    }
    flags = buf[0];
    out[0] = buf[1];
    out[1] = buf[2];
    out[2] = buf[3];
    out[3] = buf[4];
    if (flags & 0x10) {
        u8 *o;
        if (len - 5 < 2) {
            return;
        }
        o = (u8 *)out2;
        o[0] = buf[5];
        o[1] = buf[6];
    } else {
        *out2 = *(u16 *)(ctx + 0x6ac);
    }
}

#pragma thumb reset
