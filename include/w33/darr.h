#ifndef W33_DARR_H
#define W33_DARR_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef void (*W33ElemFree)(void *);
typedef s32 (*W33Cmp)(const void *, const void *);

typedef struct W33Arr {
    s32 count;          /* 0x00 */
    s32 capacity;       /* 0x04 */
    s32 elemSize;       /* 0x08 */
    s32 growBy;         /* 0x0c */
    W33ElemFree elemFree; /* 0x10 */
    void *list;         /* 0x14 */
} W33Arr;

void *gsimalloc(u32 size);
void *gsirealloc(void *p, u32 size);
void gsifree(void *p);
void *ArrayNth(W33Arr *a, s32 n);
void FreeElement_darray(W33Arr *a, s32 n);
void ArrayGrow_darray(W33Arr *a);
void SetElement_darray(W33Arr *a, const void *elem, s32 n);
void ArrayInsertAt(W33Arr *a, const void *elem, s32 n);
void *mylsearch(const void *key, void *base, s32 n, s32 size, W33Cmp cmp);
void *mybsearch(const void *key, void *base, s32 n, s32 size, W33Cmp cmp, s32 *found);

typedef s32 (*W33Hash)(const void *, s32);

typedef struct W33Tab {
    W33Arr **buckets;   /* 0x00 */
    s32 nbuckets;       /* 0x04 */
    W33ElemFree elemFree; /* 0x08 */
    W33Hash hash;       /* 0x0c */
    W33Cmp cmp;         /* 0x10 */
} W33Tab;

W33Arr *ArrayNew(s32 elemSize, s32 growBy, W33ElemFree elemFree);
void ArrayFree(W33Arr *a);
s32 ArrayLength(W33Arr *a);
void ArrayAppend(W33Arr *a, const void *elem);
void ArrayReplaceAt(W33Arr *a, const void *elem, s32 n);
s32 ArraySearch(W33Arr *a, const void *key, W33Cmp cmp, s32 from, BOOL sorted);
void ArrayMapBackwards(W33Arr *a, void (*fn)(void *, void *), void *arg);
void *ArrayMapBackwards2(W33Arr *a, s32 (*fn)(void *, void *), void *arg);

#ifdef __cplusplus
}
#endif
#endif
