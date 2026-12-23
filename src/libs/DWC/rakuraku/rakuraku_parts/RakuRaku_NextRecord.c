// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"

typedef struct UnkStruct_020798f0 UnkStruct_020798f0;

struct UnkStruct_020798f0 {
    u16 f0;
    u16 f2;
};

#pragma thumb on

#define W25_SWAP16(x) ((u16)((((x) >> 8) & 0xff) | (((x) << 8) & 0xff00)))

u8 *RakuRaku_NextRecord(u8 **pp, u8 *limit, u32 *a, u32 *n) {
    u8 *p = *pp;
    if (p >= limit) {
        return NULL;
    }
    *a = W25_SWAP16(((UnkStruct_020798f0 *)p)->f0);
    *n = W25_SWAP16(((UnkStruct_020798f0 *)p)->f2);
    p += 4;
    *pp = p + (((*n + 0xb) & ~7) - 4);
    return p;
}

#pragma thumb reset
