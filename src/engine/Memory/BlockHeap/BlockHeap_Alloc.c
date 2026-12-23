#include <nitro/types.h>
#include <w18/blkheap.h>

#pragma thumb on

void *BlockHeap_Alloc(W18BlkHeap *h, u32 size) {
    W18Blk *b;
    W18Blk *nb;
    W18Blk *n;
    u8 *data;
    size = (size + 7) & ~7;
    for (b = h->sentinel->fnext; b != h->sentinel; b = b->fnext) {
        if (size <= (u32)b->next - (u32)((u8 *)b + 8)) {
            break;
        }
    }
    if (b != h->sentinel) {
        data = (u8 *)b + 8;
        n = b->next;
        if ((u32)n - (u32)data - size <= 0x10) {
            b->fprev->fnext = b->fnext;
            b->fnext->fprev = b->fprev;
            b->prev &= ~1;
            return data;
        }
        nb = (W18Blk *)(data + size);
        nb->next = n;
        n->prev = (n->prev & 1) | (u32)nb;
        nb->prev = (u32)b | 1;
        ((W18Blk *)(nb->prev & ~1))->next = nb;
        nb->fnext = b->fnext;
        nb->fnext->fprev = nb;
        nb->fprev = b->fprev;
        nb->fprev->fnext = nb;
        b->prev &= ~1;
        return data;
    }
    return NULL;
}

#pragma thumb reset
