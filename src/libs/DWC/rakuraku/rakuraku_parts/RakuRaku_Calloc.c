// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"
#include "libs/MSL/common/mem.h"

#pragma thumb on

void *RakuRaku_Calloc(u32 n, u32 size) {
    u32 total = n * size;
    void *p = sRakuRaku.alloc(total);
    if (p != NULL) {
        ((void (*)(void *, int, u32))memset)(p, 0, total);
    }
    return p;
}

#pragma thumb reset
