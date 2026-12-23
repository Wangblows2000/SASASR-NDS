#include <nitro/types.h>
#include "libs/NitroSystem/fnd/heapcommon.h"
#include "libs/NitroSystem/fnd/expheap.h"
#include "libs/NitroSystem/fnd/list.h"

/* intrusive doubly-linked list (link embedded at linkOfs in each object) */

#define W42_LINK(l, o) ((W42Link *)((u8 *)(o) + (l)->linkOfs))

#pragma thumb on
W42HeapHead_FindContainHeap *FindContainHeap(NNSFndList *l, u32 addr) {
    W42HeapHead_FindContainHeap *h = NULL;
    while ((h = (W42HeapHead_FindContainHeap *)NNS_FndGetNextListObject((u8 *)l, (s32)h)) != NULL) {
        if (h->start <= addr && addr < h->end) {
            W42HeapHead_FindContainHeap *c = FindContainHeap(&h->children, addr);
            if (c != NULL)
                return c;
            return h;
        }
    }
    return NULL;
}

s32 FindListContainHeap(s32 p0) {
    s32 t0 = (s32)FindContainHeap((NNSFndList *)((u8 *)&sRootList), p0);
    s32 v1 = (s32)((u8 *)&sRootList);
    if (t0 != 0) {
        v1 = (t0 + 0xc);
    }
    return v1;
}

#pragma thumb reset

/* intrusive doubly-linked list (link embedded at linkOfs in each object) */

#pragma thumb on
void NNSi_FndInitHeapHead(W42HeapHead_NNSi_FndInitHeapHead *h, u32 sig, u32 start, u32 end, u16 opt) {
    h->sig = sig;
    h->start = start;
    h->end = end;
    h->attr.word = 0;
    h->attr.word &= ~0xff;
    h->attr.word |= (u8)opt;
    NNS_FndInitList((u8 *)&h->children, 4);
    if (sRootListInitialized == 0) {
        NNS_FndInitList((u8 *)&sRootList, 4);
        sRootListInitialized = 1;
    }
    NNS_FndAppendListObject((NNSFndList *)FindListContainHeap((s32)h), (u8 *)h);
}

void NNSi_FndFinalizeHeap(s32 p0) {
    s32 t0 = ((s32 (*)())FindListContainHeap)();
    NNS_FndRemoveListObject((W42List *)t0, (void *)p0);
}

#pragma thumb reset

