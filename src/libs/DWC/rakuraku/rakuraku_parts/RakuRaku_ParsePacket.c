// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"

typedef struct UnkStruct_02079880 UnkStruct_02079880;

struct UnkStruct_02079880 {
    u16 f0;
    u16 f2;
};

#pragma thumb on

#define W25_SWAP16(x) ((u16)((((x) >> 8) & 0xff) | (((x) << 8) & 0xff00)))

u8 *RakuRaku_ParsePacket(u8 *p, u32 *a, u32 *n) {
    u32 sum = 0;
    u8 *end;
    u8 *q;
    *a = W25_SWAP16(((UnkStruct_02079880 *)p)->f0);
    *n = W25_SWAP16(((UnkStruct_02079880 *)p)->f2);
    end = p + 6 + *n;
    for (q = p; q < end; q++) {
        sum += *q;
    }
    if ((u16)sum != W25_SWAP16(*(u16 *)end)) {
        return NULL;
    }
    return p + 6;
}

#pragma thumb reset
