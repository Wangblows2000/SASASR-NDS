#include <nitro/types.h>
#include "libs/GameSpy/common/darray.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/msl_qsort.h"

#pragma thumb on

void FreeElement_darray(DArrayImplementation *p, s32 i) {
    if (p->elemfreefn != NULL) {
        void *e = ArrayNth(p, i);
        p->elemfreefn(e);
    }
}

void ArrayGrow_darray(DArrayImplementation *p) {
    p->capacity += p->growby;
    p->list = ((void * (*)(void *, s32))gsirealloc)(p->list, p->capacity * p->elemsize);
}

void SetElement_darray(u8 *p0, s32 p1, s32 p2) {
    s32 t0 = (s32)ArrayNth((DArrayImplementation *)p0, p2);
    memcpy((void *)t0, (const void *)p1, *(u32 *)((u8 *)p0 + 0x8));
}

DArrayImplementation *ArrayNew(s32 elemSize, s32 growBy, W33ElemFree elemFree) {
    DArrayImplementation *a = ((void * (*)(u32))gsimalloc)(sizeof(DArrayImplementation));
    if (growBy == 0) {
        growBy = 8;
    }
    a->count = 0;
    a->capacity = growBy;
    a->elemsize = elemSize;
    a->growby = growBy;
    a->elemfreefn = elemFree;
    if (growBy) { a->list = ((void * (*)(u32))gsimalloc)(growBy * a->elemsize); } else { a->list = NULL; }
    return a;
}

void ArrayFree(DArrayImplementation *a) {
    s32 i;
    for (i = 0; i < a->count; i++) {
        FreeElement_darray(a, i);
    }
    gsifree((s32)a->list);
    gsifree((s32)a);
}

s32 ArrayLength(u8 *p0) {
    return *(u32 *)p0;
}

void *ArrayNth(DArrayImplementation *p, s32 i) {
    if (i < 0 || i >= p->count) {
        return NULL;
    }
    return p->list + p->elemsize * i;
}

void ArrayAppend(u8 *p0, s32 p1) {
    if ((s32)p0 != 0) {
        ArrayInsertAt((DArrayImplementation *)p0, (const void *)p1, *(u32 *)p0);
    }
}

void ArrayInsertAt(DArrayImplementation *a, const void *elem, s32 n) {
    s32 last;
    if (a->count == a->capacity) {
        ArrayGrow_darray(a);
    }
    a->count++;
    last = a->count - 1;
    if (n < last) {
        memmove(ArrayNth(a, n + 1), ArrayNth(a, n), (last - n) * a->elemsize);
    }
    SetElement_darray((u8 *)a, (s32)elem, n);
}

void ArrayInsertSorted(DArrayImplementation *a, const void *elem, W33Cmp cmp) {
    s32 found;
    u8 *p = mybsearch(elem, a->list, a->count, a->elemsize, cmp, &found);
    ArrayInsertAt(a, elem, (s32)(p - (u8 *)a->list) / a->elemsize);
}

void ArrayRemoveAt(u8 *p0, s32 p1) {
    s32 t0 = *(u32 *)p0;
    s32 t1 = (*(u32 *)p0 - 0x1);
    if ((s32)p1 < t1) {
        s32 t2 = ((s32 (*)())ArrayNth)(p0, p1, t0);
        s32 t3 = ((s32 (*)())ArrayNth)(p0, ((u8 *)p1 + 0x1));
        ((s32 (*)())memmove)(t2, t3, (*(u32 *)((u8 *)p0 + 0x8) * (t1 - (s32)p1)), *(u32 *)((u8 *)p0 + 0x8));
    }
    *(u32 *)p0 = (*(u32 *)p0 - 0x1);
}

void ArrayDeleteAt(s32 p0, s32 p1) {
    ((s32 (*)())FreeElement_darray)();
    ArrayRemoveAt((u8 *)p0, p1);
}

void ArrayReplaceAt(s32 p0, s32 p1, s32 p2) {
    FreeElement_darray((DArrayImplementation *)p0, p2);
    SetElement_darray((u8 *)p0, p1, p2);
}

void ArraySort(u8 *p0, s32 p1) {
    qsort((void *)*(u32 *)((u8 *)p0 + 0x14), *(u32 *)p0, *(u32 *)((u8 *)p0 + 0x8), (UnkCmp_020e2a58)p1);
}

s32 ArraySearch(DArrayImplementation *a, const void *key, W33Cmp cmp, s32 from, BOOL sorted) {
    s32 found = 1;
    s32 count;
    u8 *p;
    if (a == NULL || (count = a->count) == 0) {
        return -1;
    }
    if (sorted) {
        p = mybsearch(key, ArrayNth(a, from), count - from, a->elemsize, cmp, &found);
    } else {
        p = mylsearch(key, ArrayNth(a, from), count - from, a->elemsize, cmp);
    }
    if (p != NULL && found) {
        return (s32)(p - (u8 *)a->list) / a->elemsize;
    }
    return -1;
}

void ArrayMapBackwards(DArrayImplementation *a, void (*fn)(void *, void *), void *arg) {
    s32 i;
    for (i = a->count - 1; i >= 0; i--) {
        fn(ArrayNth(a, i), arg);
    }
}

void *ArrayMapBackwards2(DArrayImplementation *a, s32 (*fn)(void *, void *), void *arg) {
    s32 i;
    void *p;
    for (i = a->count - 1; i >= 0; i--) {
        p = ArrayNth(a, i);
        if (fn(p, arg) == 0) {
            return p;
        }
    }
    return NULL;
}

void ArrayClear(void *a) {
    s32 i;
    for (i = ArrayLength(a) - 1; i >= 0; i--) {
        ArrayDeleteAt((s32)a, i);
    }
}

void *mylsearch(const void *key, void *base, s32 n, s32 size, W33Cmp cmp) {
    s32 i;
    s32 off;
    for (i = 0; i < n; i++) {
        off = size * i;
        if (cmp(key, (u8 *)base + off) == 0) {
            return (u8 *)base + off;
        }
    }
    return NULL;
}

void *mybsearch(const void *key, void *base, s32 n, s32 size, W33Cmp cmp, s32 *found) {
    s32 lo = 0;
    s32 hi = n - 1;
    s32 mid;
    s32 c;
    *found = 0;
    while (lo <= hi) {
        mid = (lo + hi) >> 1;
        c = cmp((u8 *)base + mid * size, key);
        if (c == 0) {
            *found = 1;
        }
        if (c < 0) {
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return (u8 *)base + lo * size;
}

#pragma thumb reset

