#include <nitro/types.h>
#include "w42/fndlist.h"

extern s32 sRootListInitialized;
extern W42List sRootList;

W42List *FindListContainHeap(W42HeapHead *h);

#pragma thumb on
void NNSi_FndInitHeapHead(W42HeapHead *h, u32 sig, u32 start, u32 end, u16 opt) {
    h->sig = sig;
    h->start = start;
    h->end = end;
    h->attr.word = 0;
    h->attr.word &= ~0xff;
    h->attr.word |= (u8)opt;
    NNS_FndInitList(&h->children, 4);
    if (sRootListInitialized == 0) {
        NNS_FndInitList(&sRootList, 4);
        sRootListInitialized = 1;
    }
    NNS_FndAppendListObject(FindListContainHeap(h), h);
}
#pragma thumb reset
