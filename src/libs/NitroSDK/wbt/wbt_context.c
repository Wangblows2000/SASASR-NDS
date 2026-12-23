#include <nitro/types.h>
#include "libs/NitroSDK/wbt/wbt_context.h"
#include "libs/NitroSDK/mi/mi_memory.h"

/* bounded output buffer used by the formatter */

/* bitmap-tracked block pool */

#pragma thumb on
void WBTi_InitRecvToken(void *a, WBTRecvToken *p, u32 total, u32 *bits, u8 *base, s32 blk)
{
    p->buffer = base;
    p->blockLength = total;
    p->packetTotal = (s32)(total + blk - 1) / blk;
    p->recvCount = 0;
    p->bitmap = bits;
    MI_CpuFill8(bits, 0, WBT_CalcBitmapLength((s32)a, total));
}
#pragma thumb reset

/* bounded output buffer used by the formatter */

/* bitmap-tracked block pool */

#pragma thumb on
BOOL WBTi_StoreRecvPacket(WBTRecvToken *p, s32 idx, u32 size, void *dst)
{
    BOOL r = FALSE;
    u32 off;
    u32 rem;
    u8 *src;
    if (!(p->bitmap[idx >> 5] & (1 << (idx & 0x1f)))) {
        off = idx * size;
        rem = p->blockLength - off;
        src = p->buffer;
        if (size > rem) {
            size = rem;
        }
        MI_CpuCopy8(dst, src + off, size);
        p->bitmap[idx >> 5] |= (1 << (idx & 0x1f));
        p->recvCount++;
        r = TRUE;
    }
    return r;
}
#pragma thumb reset

/* bounded output buffer used by the formatter */

/* bitmap-tracked block pool */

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

