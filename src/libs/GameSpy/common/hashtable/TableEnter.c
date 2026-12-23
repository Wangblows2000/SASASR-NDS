#include <nitro/types.h>
#include <w33/darr.h>

#pragma thumb on

void TableEnter(W33Tab *t, const void *elem) {
    s32 h;
    s32 idx;
    if (t == NULL) {
        return;
    }
    h = t->hash(elem, t->nbuckets);
    idx = ArraySearch(t->buckets[h], elem, t->cmp, 0, 0);
    if (idx == -1) {
        ArrayAppend(t->buckets[h], elem);
    } else {
        ArrayReplaceAt(t->buckets[h], elem, idx);
    }
}

#pragma thumb reset
