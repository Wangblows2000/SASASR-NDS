#include <nitro/types.h>
#include "libs/NitroSystem/gfd/gfdi_LinkedListVramMan.h"

static inline void W42VBlk_Unlink(W42VBlk **list, W42VBlk *b) {
    W42VBlk *prev = b->prev;
    W42VBlk *next = b->next;
    if (prev != NULL)
        prev->next = next;
    else
        *list = next;
    if (next != NULL)
        next->prev = prev;
}

static inline void W42VBlk_Push(W42VBlk **list, W42VBlk *b) {
    if (*list != NULL)
        (*list)->prev = b;
    b->next = *list;
    b->prev = NULL;
    *list = b;
}

#pragma thumb on
BOOL TryToMergeBlockRegion_(W42VBlk **list, W42VBlk **free, W42VRegion *r) {
    W42VBlk *b;
    W42VBlk *next;
    BOOL merged;
    b = *list;
    merged = FALSE;
    while (b != NULL) {
        next = b->next;
        if (b->start == r->end) {
            r->end = b->start + b->size;
            W42VBlk_Unlink(list, b);
            W42VBlk_Push(free, b);
            merged |= TRUE;
        }
        if (b->start + b->size == r->start) {
            r->start = b->start;
            W42VBlk_Unlink(list, b);
            W42VBlk_Push(free, b);
            merged |= TRUE;
        }
        b = next;
    }
    return merged;
}

void NNSi_GfdDumpLnkVramManFreeListInfo(NNSiGfdLnkVramBlock *n, void (*cb)(u32, u32, void *), void *arg) {
    for (; n != 0; n = n->pBlkNext) {
        cb(n->addr, n->szByte, arg);
    }
}

void NNSi_GfdInitLnkVramMan(u8 *p0) {
    *(u32 *)p0 = 0;
}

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

s32 NNSi_GfdAddNewFreeBlock(u8 *p0, u8 *p1, s32 p2, s32 p3) {
    s32 t0 = *(u32 *)p1;
    if (t0 != 0) {
        *(u32 *)p1 = *(u32 *)((u8 *)t0 + 0xc);
    }
    if (t0 != 0) {
        *(u32 *)t0 = p2;
        *(u32 *)((u8 *)t0 + 0x4) = p3;
        *(u32 *)((u8 *)t0 + 0x8) = 0;
        *(u32 *)((u8 *)t0 + 0xc) = 0;
        s32 t1 = *(u32 *)p0;
        if (t1 != 0) {
            *(u32 *)((u8 *)t1 + 0x8) = t0;
        }
        *(u32 *)((u8 *)t0 + 0xc) = *(u32 *)p0;
        *(u32 *)((u8 *)t0 + 0x8) = 0;
        *(u32 *)p0 = t0;
        return 1;
    }
    return 0;
}

BOOL NNSi_GfdAllocLnkVram(s32 p0, s32 p1, s32 p2, s32 p3) {
    return NNSi_GfdAllocLnkVramAligned((W42VBlk **)p0, (W42VBlk **)p1, (u32 *)p2, p3, 0);
}

static inline W42VBlk *W69VBlk_Pop(W42VBlk **list) {
    W42VBlk *b = *list;
    if (b != NULL) *list = b->next;
    return b;
}

BOOL NNSi_GfdAllocLnkVramAligned(W42VBlk **list, W42VBlk **free, u32 *out, u32 size, u32 align) {
    W42VBlk *found = NULL;
    u32 start;
    u32 need;
    u32 pad;
    W42VBlk *b;
    for (b = *list; b != NULL; b = b->next) {
        if (align > 1) {
            start = (b->start + (align - 1)) & ~(align - 1);
            pad = start - b->start;
            need = size + pad;
        } else {
            start = b->start;
            pad = 0;
            need = size;
        }
        if (b->size >= need) {
            found = b;
            break;
        }
    }
    if (found != NULL) {
        if (pad != 0) {
            W42VBlk *nb = W69VBlk_Pop(free);
            if (nb == NULL) goto fail;
            nb->start = found->start;
            nb->size = pad;
            nb->prev = NULL;
            nb->next = NULL;
            W42VBlk_Push(list, nb);
        }
        found->size -= need;
        found->start += need;
        if (found->size == 0) {
            W42VBlk_Unlink(list, found);
            W42VBlk_Push(free, found);
        }
        *out = start;
        return TRUE;
    }
fail:
    *out = 0;
    return FALSE;
}

void NNSi_GfdMergeAllFreeBlocks(W42VBlk **list, W42VBlk **free) {
    W42VBlk *b = *list;
    W42VRegion r;
    while (b != NULL) {
        r.start = b->start;
        r.end = b->start + b->size;
        if (TryToMergeBlockRegion_(list, free, &r)) {
            b->start = r.start;
            b->size = r.end - r.start;
            b = *list;
        } else {
            b = b->next;
        }
    }
}

BOOL NNSi_GfdFreeLnkVram(W42VBlk **list, W42VBlk **free, u32 start, u32 size) {
    W42VRegion r;
    W42VBlk *b;
    r.start = start;
    r.end = start + size;
    TryToMergeBlockRegion_(list, free, &r);
    b = *free;
    if (b != NULL)
        *free = b->next;
    if (b == NULL)
        return FALSE;
    b->start = r.start;
    b->size = r.end - r.start;
    b->prev = NULL;
    b->next = NULL;
    W42VBlk_Push(list, b);
    return TRUE;
}
#pragma thumb reset

