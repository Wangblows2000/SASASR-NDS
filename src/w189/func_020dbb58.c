#include <nitro/types.h>
#include "w189/sbuf.h"

u32 func_020dc96c(void *a, u32 total);
void func_020d5174(void *dst, s32 v, u32 n);

#pragma thumb on
void func_020dbb58(void *a, BlkPool_w189 *p, u32 total, u32 *bits, u8 *base, s32 blk)
{
    p->base = base;
    p->total = total;
    p->count = (s32)(total + blk - 1) / blk;
    p->used = 0;
    p->bits = bits;
    func_020d5174(bits, 0, func_020dc96c(a, total));
}
#pragma thumb reset
