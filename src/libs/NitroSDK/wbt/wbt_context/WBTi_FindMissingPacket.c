#include <nitro/types.h>
#include "w189/sbuf.h"

#pragma thumb on
s32 WBTi_FindMissingPacket(BlkPool_w189 *p)
{
    s32 first;
    s32 b;
    u32 *wp;
    s32 i;
    s32 n;
    u32 *bits;
    n = p->count;
    i = p->last + 1;
    if (i >= n) {
        i = 0;
    }
    bits = p->bits;
    wp = bits + (i >> 5);
    first = i;
    b = i & 0x1f;
    do {
        if (!(*wp & (1 << b))) {
            goto out;
        }
        i++;
        if (i >= n) {
            i = 0;
            b = 0;
            wp = bits;
        } else if (++b >= 0x20) {
            b = 0;
            wp++;
        }
    } while (i != first);
    i = -1;
out:
    return i;
}
#pragma thumb reset
