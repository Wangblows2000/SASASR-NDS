#include <nitro/types.h>
#include <w33/darr.h>

#pragma thumb on

void func_0209b1b0(W33Tab *t, const void *elem) {
    s32 h;
    s32 idx;
    if (t == NULL) {
        return;
    }
    h = t->hash(elem, t->nbuckets);
    idx = func_0209af80(t->buckets[h], elem, t->cmp, 0, 0);
    if (idx == -1) {
        func_0209ae78(t->buckets[h], elem);
    } else {
        func_0209af50(t->buckets[h], elem, idx);
    }
}

#pragma thumb reset
