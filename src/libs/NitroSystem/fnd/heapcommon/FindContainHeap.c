#include <nitro/types.h>
#include "w42/fndlist.h"

#pragma thumb on
W42HeapHead *FindContainHeap(W42List *l, u32 addr) {
    W42HeapHead *h = NULL;
    while ((h = NNS_FndGetNextListObject(l, h)) != NULL) {
        if (h->start <= addr && addr < h->end) {
            W42HeapHead *c = FindContainHeap(&h->children, addr);
            if (c != NULL)
                return c;
            return h;
        }
    }
    return NULL;
}
#pragma thumb reset
