#include <nitro/types.h>
#include "w42/fndlist.h"

#pragma thumb on
W42HeapHead *func_020c0310(W42List *l, u32 addr) {
    W42HeapHead *h = NULL;
    while ((h = func_020c02f0(l, h)) != NULL) {
        if (h->start <= addr && addr < h->end) {
            W42HeapHead *c = func_020c0310(&h->children, addr);
            if (c != NULL)
                return c;
            return h;
        }
    }
    return NULL;
}
#pragma thumb reset
