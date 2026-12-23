#include <nitro/types.h>
#include "w189/sbuf.h"

u32 WBT_CalcBitmapLength(void *a, u32 total);
void MI_CpuFill8(void *dst, s32 v, u32 n);

#pragma thumb on
void WBTi_InitRecvToken(void *a, BlkPool_w189 *p, u32 total, u32 *bits, u8 *base, s32 blk)
{
    p->base = base;
    p->total = total;
    p->count = (s32)(total + blk - 1) / blk;
    p->used = 0;
    p->bits = bits;
    MI_CpuFill8(bits, 0, WBT_CalcBitmapLength(a, total));
}
#pragma thumb reset
