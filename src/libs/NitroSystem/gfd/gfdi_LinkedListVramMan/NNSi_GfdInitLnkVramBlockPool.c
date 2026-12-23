#include <nitro/types.h>
#include "w42/vramblk.h"

#pragma thumb on

W42VBlk *NNSi_GfdInitLnkVramBlockPool(W42VBlk *b, u32 n) {
    u32 i;
    for (i = 0; i < n - 1; i++) {
        b[i].next = &b[i + 1];
        b[i + 1].prev = &b[i];
    }
    b[0].prev = NULL;
    b[n - 1].next = NULL;
    return b;
}

#pragma thumb reset
