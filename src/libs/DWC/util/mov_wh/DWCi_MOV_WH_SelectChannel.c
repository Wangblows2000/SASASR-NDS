#include <nitro/types.h>
#include "w30/wctx.h"

#pragma thumb on

s16 DWCi_MOV_WH_SelectChannel(u16 bitmap) {
    s16 last;
    s16 i;
    u16 count;
    u16 n;
    last = 0;
    count = 0;
    for (i = 0; i < 16; i++) {
        if ((1 << i) & bitmap) {
            last = i + 1;
            count++;
        }
    }
    if (count <= 1) {
        return last;
    }
    sState_mov_wh.ctx->rand = sState_mov_wh.ctx->rand * 0x10dcd + 0x3039;
    n = (u16)((count * (sState_mov_wh.ctx->rand & 0xff)) >> 8);
    for (i = 0; i < 16; i++) {
        if (bitmap & 1) {
            if (n == 0) {
                return i + 1;
            }
            n--;
        }
        bitmap >>= 1;
    }
    return 0;
}

#pragma thumb reset
