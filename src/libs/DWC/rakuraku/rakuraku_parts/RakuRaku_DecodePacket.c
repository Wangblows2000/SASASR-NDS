// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"
#include "libs/MSL/common/mem.h"

#pragma thumb on

u32 RakuRaku_DecodePacket(void *ctx, int want, void *dst, void *key) {
    int tag;
    u32 len;
    void *src = RakuRaku_ParsePacket(ctx, (u32 *)&tag, &len);
    if (src == NULL) {
        return 0;
    }
    if (tag != want) {
        return 0;
    }
    if (key != NULL) {
        RakuRaku_AesKeyUnwrap(dst, src, len, key, 0x10);
        len -= 8;
    } else {
        memcpy(dst, src, len);
    }
    return len;
}

#pragma thumb reset
