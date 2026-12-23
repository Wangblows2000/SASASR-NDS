#include <nitro/types.h>
#include "libs/GameSpy/common/hashtable.h"
#include "libs/GameSpy/common/darray.h"
#include "libs/GameSpy/common/nonport.h"

#pragma thumb on

void *TableNew(s32 elemSize, s32 nbuckets, void *hash, void *cmp, void *elemFree) {
    return TableNew2(elemSize, nbuckets, 4, hash, cmp, elemFree);
}

HashImplementation *TableNew2(s32 elemSize, s32 nbuckets, s32 growBy, W33Hash hash, W33Cmp cmp, W33ElemFree elemFree) {
    HashImplementation *t = ((void * (*)(u32))gsimalloc)(sizeof(HashImplementation));
    s32 i;
    t->buckets = ((void * (*)(u32))gsimalloc)(nbuckets * sizeof(DArrayImplementation *));
    for (i = 0; i < nbuckets; i++) {
        t->buckets[i] = ArrayNew(elemSize, growBy, elemFree);
    }
    t->nbuckets = nbuckets;
    t->freefn = elemFree;
    t->compfn = cmp;
    t->hashfn = hash;
    return t;
}

void TableFree(HashImplementation *t) {
    s32 i;
    if (t != NULL) {
        for (i = 0; i < t->nbuckets; i++) {
            ArrayFree(t->buckets[i]);
        }
        gsifree((s32)t->buckets);
        gsifree((s32)t);
    }
}

s32 TableCount(HashImplementation *t) {
    s32 sum = 0;
    s32 i;
    if (t == NULL) {
        return sum;
    }
    for (i = 0; i < t->nbuckets; i++) {
        sum += ArrayLength((u8 *)t->buckets[i]);
    }
    return sum;
}

void TableEnter(HashImplementation *t, const void *elem) {
    s32 h;
    s32 idx;
    if (t == NULL) {
        return;
    }
    h = t->hashfn(elem, t->nbuckets);
    idx = ArraySearch(t->buckets[h], elem, t->compfn, 0, 0);
    if (idx == -1) {
        ArrayAppend((u8 *)t->buckets[h], (s32)elem);
    } else {
        ArrayReplaceAt((s32)t->buckets[h], (s32)elem, idx);
    }
}

s32 TableRemove(u8 *p0, s32 p1) {
    if ((s32)p0 == 0) {
        return 0;
    }
    s32 t0 = ((s32 (*)())*(u32 *)((u8 *)p0 + 0xc))(p1, *(u32 *)((u8 *)p0 + 0x4));
    s32 t1 = ArraySearch((DArrayImplementation *)*(u32 *)((u8 *)*(u32 *)p0 + (t0 << 2)), (const void *)p1, (W33Cmp)*(u32 *)((u8 *)p0 + 0x10), 0, 0);
    if (t1 == -1) {
        return 0;
    }
    ArrayDeleteAt(*(u32 *)((u8 *)*(u32 *)p0 + (t0 << 2)), t1);
    return 1;
}

s32 TableLookup(u8 *p0, s32 p1) {
    if ((s32)p0 == 0) {
        return 0;
    }
    s32 t0 = ((s32 (*)())*(u32 *)((u8 *)p0 + 0xc))(p1, *(u32 *)((u8 *)p0 + 0x4));
    s32 t1 = ArraySearch((DArrayImplementation *)*(u32 *)((u8 *)*(u32 *)p0 + (t0 << 2)), (const void *)p1, (W33Cmp)*(u32 *)((u8 *)p0 + 0x10), 0, 0);
    s32 v2 = 0;
    if (t1 != -1) {
        s32 t3 = (s32)ArrayNth((DArrayImplementation *)*(u32 *)((u8 *)*(u32 *)p0 + (t0 << 2)), t1);
        v2 = t3;
    }
    return v2;
}

void TableMapSafe(HashImplementation *t, void (*fn)(void *, void *), void *arg) {
    s32 i;
    for (i = 0; i < t->nbuckets; i++) {
        ArrayMapBackwards(t->buckets[i], fn, arg);
    }
}

void *TableMapSafe2(HashImplementation *t, s32 (*fn)(void *, void *), void *arg) {
    s32 i;
    void *p;
    for (i = 0; i < t->nbuckets; i++) {
        p = ArrayMapBackwards2(t->buckets[i], fn, arg);
        if (p != NULL) {
            return p;
        }
    }
    return NULL;
}

#pragma thumb reset

