#ifndef LIBS_GAMESPY_COMMON_HASHTABLE_H
#define LIBS_GAMESPY_COMMON_HASHTABLE_H

#include <nitro/types.h>
#include "base.h"
#include "libs/GameSpy/common/darray.h"

typedef struct HashImplementation HashImplementation;
typedef struct HashImplementation *HashTable;

typedef ArrayElementFreeFn TableElementFreeFn;

typedef s32 (*TableHashFn)(const void *elem, s32 numBuckets);

typedef s32 (*ArrayCompareFn)(const void *elem1, const void *elem2);

typedef ArrayCompareFn TableCompareFn;

struct HashImplementation {
    /* 000 */ DArray *buckets;  /* nbuckets arrays, growth 4 with TableNew */
    /* 004 */ s32 nbuckets;
    /* 008 */ TableElementFreeFn freefn;  /* stored only; the buckets hold their own copy */
    /* 00c */ TableHashFn hashfn;  /* returns the bucket index */
    /* 010 */ TableCompareFn compfn;
};

typedef s32 (*W33Hash)(const void *, s32);

#ifdef __cplusplus
extern "C" {
#endif

void *TableNew(s32 elemSize, s32 nbuckets, void *hash, void *cmp, void *elemFree);
HashImplementation *TableNew2(s32 elemSize, s32 nbuckets, s32 growBy, W33Hash hash, W33Cmp cmp, W33ElemFree elemFree);
void TableFree(HashImplementation *t);
s32 TableCount(HashImplementation *t);
void TableEnter(HashImplementation *t, const void *elem);
s32 TableRemove(u8 *p0, s32 p1);
s32 TableLookup(u8 *p0, s32 p1);
void TableMapSafe(HashImplementation *t, void (*fn)(void *, void *), void *arg);
void *TableMapSafe2(HashImplementation *t, s32 (*fn)(void *, void *), void *arg);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_COMMON_HASHTABLE_H */
