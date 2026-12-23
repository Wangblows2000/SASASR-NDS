#ifndef LIBS_GAMESPY_COMMON_DARRAY_H
#define LIBS_GAMESPY_COMMON_DARRAY_H

#include <nitro/types.h>
#include "base.h"

typedef struct DArrayImplementation DArrayImplementation;
typedef struct DArrayImplementation *DArray;

typedef void (*ArrayElementFreeFn)(void *elem);

struct DArrayImplementation {
    /* 000 */ s32 count;  /* number of elements */
    /* 004 */ s32 capacity;  /* allocated elements */
    /* 008 */ s32 elemsize;  /* 0x08 bytes per element */
    /* 00c */ s32 growby;  /* elements added by ArrayGrow; 0 at creation becomes 8 */
    /* 010 */ ArrayElementFreeFn elemfreefn;  /* called by ArrayFree, ArrayDeleteAt, ArrayReplaceAt; may be NULL */
    /* 014 */ void *list;  /* element data */
};

typedef void (*W33ElemFree)(void *);

typedef s32 (*W33Cmp)(const void *, const void *);

#ifdef __cplusplus
extern "C" {
#endif

void FreeElement_darray(DArrayImplementation *p, s32 i);
void ArrayGrow_darray(DArrayImplementation *p);
void SetElement_darray(u8 *p0, s32 p1, s32 p2);
DArrayImplementation *ArrayNew(s32 elemSize, s32 growBy, W33ElemFree elemFree);
void ArrayFree(DArrayImplementation *a);
s32 ArrayLength(u8 *p0);
void *ArrayNth(DArrayImplementation *p, s32 i);
void ArrayAppend(u8 *p0, s32 p1);
void ArrayInsertAt(DArrayImplementation *a, const void *elem, s32 n);
void ArrayInsertSorted(DArrayImplementation *a, const void *elem, W33Cmp cmp);
void ArrayRemoveAt(u8 *p0, s32 p1);
void ArrayDeleteAt(s32 p0, s32 p1);
void ArrayReplaceAt(s32 p0, s32 p1, s32 p2);
void ArraySort(u8 *p0, s32 p1);
s32 ArraySearch(DArrayImplementation *a, const void *key, W33Cmp cmp, s32 from, BOOL sorted);
void ArrayMapBackwards(DArrayImplementation *a, void (*fn)(void *, void *), void *arg);
void *ArrayMapBackwards2(DArrayImplementation *a, s32 (*fn)(void *, void *), void *arg);
void ArrayClear(void *a);
void *mylsearch(const void *key, void *base, s32 n, s32 size, W33Cmp cmp);
void *mybsearch(const void *key, void *base, s32 n, s32 size, W33Cmp cmp, s32 *found);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_COMMON_DARRAY_H */
