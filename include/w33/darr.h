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

void *func_0209c67c(u32 size);
void *func_0209c68c(void *p, u32 size);
void func_0209c69c(void *p);
void *func_0209ae60(W33Arr *a, s32 n);
void func_0209adb0(W33Arr *a, s32 n);
void func_0209adc4(W33Arr *a);
void func_0209ade0(W33Arr *a, const void *elem, s32 n);
void func_0209ae88(W33Arr *a, const void *elem, s32 n);
void *func_0209b060(const void *key, void *base, s32 n, s32 size, W33Cmp cmp);
void *func_0209b09c(const void *key, void *base, s32 n, s32 size, W33Cmp cmp, s32 *found);

typedef s32 (*W33Hash)(const void *, s32);

typedef struct W33Tab {
    W33Arr **buckets;   /* 0x00 */
    s32 nbuckets;       /* 0x04 */
    W33ElemFree elemFree; /* 0x08 */
    W33Hash hash;       /* 0x0c */
    W33Cmp cmp;         /* 0x10 */
} W33Tab;

W33Arr *func_0209adf8(s32 elemSize, s32 growBy, W33ElemFree elemFree);
void func_0209ae30(W33Arr *a);
s32 func_0209ae5c(W33Arr *a);
void func_0209ae78(W33Arr *a, const void *elem);
void func_0209af50(W33Arr *a, const void *elem, s32 n);
s32 func_0209af80(W33Arr *a, const void *key, W33Cmp cmp, s32 from, BOOL sorted);
void func_0209aff8(W33Arr *a, void (*fn)(void *, void *), void *arg);
void *func_0209b018(W33Arr *a, s32 (*fn)(void *, void *), void *arg);

#ifdef __cplusplus
}
#endif
#endif
