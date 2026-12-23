#include <nitro/types.h>
#include <w18/blkheap.h>

#pragma thumb on

void BlockHeap_Free(W18BlkHeap *h, void *ptr) {
    W18Blk *b;
    W18Blk *next;
    W18Blk *p;
    W18Blk *n;
    u32 flags;
    W18Blk *prev;
    if (ptr == NULL) {
        return;
    }
    b = (W18Blk *)((u8 *)ptr - 8);
    next = b->next;
    flags = 0;
    if (next->prev & 1) {
        flags |= 1;
    }
    prev = (W18Blk *)(b->prev & ~1);
    if (prev->prev & 1) {
        flags |= 2;
    }
    switch (flags) {
    case 0:
        p = h->sentinel;
        for (n = p->fnext; n != h->sentinel && n < b; n = n->fnext) {
            p = n;
        }
        b->fprev = p;
        p->fnext = b;
        b->fnext = n;
        n->fprev = b;
        b->prev |= 1;
        break;
    case 1:
        b->fprev = next->fprev;
        b->fprev->fnext = b;
        b->fnext = next->fnext;
        b->fnext->fprev = b;
        n = next->next;
        b->next = n;
        n->prev = (n->prev & 1) | (u32)b;
        b->prev |= 1;
        break;
    case 2:
        prev->next = next;
        next->prev = (next->prev & 1) | (u32)prev;
        break;
    case 3:
        n = next->next;
        prev->next = n;
        n->prev = (n->prev & 1) | (u32)prev;
        prev->fnext = next->fnext;
        prev->fnext->fprev = prev;
        break;
    }
}

#pragma thumb reset
