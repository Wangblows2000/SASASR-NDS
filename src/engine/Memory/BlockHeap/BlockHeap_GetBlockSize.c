#include <nitro/types.h>

#pragma thumb on

typedef struct UnkHdr_0205e95c {
    u8 *end;
    u32 f4;
} UnkHdr_0205e95c;

BOOL BlockHeap_GetBlockSize(void *o, u8 *p, s32 *out) {
    UnkHdr_0205e95c *h = (UnkHdr_0205e95c *)p - 1;
    *out = h->end - (u8 *)(h + 1);
    return TRUE;
}

#pragma thumb reset
