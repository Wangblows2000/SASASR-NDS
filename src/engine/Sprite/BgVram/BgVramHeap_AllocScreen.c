#include <nitro/types.h>

typedef struct {
    u32 addr;
    u32 size;
    u32 used;
    u32 fc;
} Block_0203d8f8;

typedef struct {
    Block_0203d8f8 blk[16];  /* 0x000 */
    u32 count;               /* 0x100 */
    u32 f104;                /* 0x104 */
    u32 total;               /* 0x108 */
} UnkStruct_0203d8f8;

#pragma thumb on

u32 BgVramHeap_AllocScreen(UnkStruct_0203d8f8 *p, u32 size)
{
    u32 ret;
    u32 i;
    u32 j;

    size = (size + 0x7ff) & ~0x7ff;
    ret = 0;
    for (i = 0; i < p->count; i++) {
        Block_0203d8f8 *b = &p->blk[i];
        if (b->used == 0 && b->size >= size) {
            Block_0203d8f8 tmp = *b;
            if (size == p->blk[i].size) {
                b->used = 1;
                ret = b->addr >> 11;
            } else {
                for (j = p->count; j > i; j--) {
                    p->blk[j].addr = p->blk[j - 1].addr;
                    p->blk[j].size = p->blk[j - 1].size;
                    p->blk[j].used = p->blk[j - 1].used;
                    p->blk[j].fc = p->blk[j - 1].fc;
                }
                p->count++;
                p->blk[(u32)(i + 1)].fc = 1;
                p->blk[(u32)(i + 1)].size = tmp.size - size;
                p->blk[(u32)(i + 1)].addr = size + p->blk[i].addr;
                p->blk[(u32)(i + 1)].used = 0;
                p->blk[i].used = 1;
                p->blk[i].size = size;
                ret = p->blk[i].addr >> 11;
            }
            p->total += size;
            break;
        }
    }
    return ret;
}

#pragma thumb reset
