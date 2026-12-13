#include <nitro/types.h>
#include "w189/sbuf.h"

void func_020d5208(void *dst, const void *src, u32 n);

#pragma thumb on
BOOL func_020dbb90(BlkPool_w189 *p, s32 idx, u32 size, void *dst)
{
    BOOL r = FALSE;
    u32 off;
    u32 rem;
    u8 *src;
    if (!(p->bits[idx >> 5] & (1 << (idx & 0x1f)))) {
        off = idx * size;
        rem = p->total - off;
        src = p->base;
        if (size > rem) {
            size = rem;
        }
        func_020d5208(dst, src + off, size);
        p->bits[idx >> 5] |= (1 << (idx & 0x1f));
        p->used++;
        r = TRUE;
    }
    return r;
}
#pragma thumb reset
