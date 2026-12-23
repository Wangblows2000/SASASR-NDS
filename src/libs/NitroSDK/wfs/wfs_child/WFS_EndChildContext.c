#include <nitro/types.h>

typedef struct UnkAlloc_020ddaec {
    void *ctx;
    void *(*alloc)(void *ctx, u32 size, u32 align);
    void (*free)(void *ctx, void *ptr);
} UnkAlloc_020ddaec;

typedef struct UnkStruct_020ddaec {
    u8 pad000[8];
    UnkAlloc_020ddaec *allocator;                   /* 0x008 */
    u8 pad00c[4];
    u8 q[4];                                        /* 0x010 */
    u8 pad014[0xa28 - 0x14];
    void *fa28;                                     /* 0xa28 */
    u8 pada2c[0xa34 - 0xa2c];
    void *fa34;                                     /* 0xa34 */
    u8 pada38[0xa6c - 0xa38];
    void (*cb)(void *arg, u32 a, void *arg2);       /* 0xa6c */
    void *cbArg;                                    /* 0xa70 */
    void (*cb2)(struct UnkStruct_020ddaec *p);      /* 0xa74 */
} UnkStruct_020ddaec;

void WBT_ResetContext(void *q, u32 a);

#pragma thumb on

void WFS_EndChildContext(UnkStruct_020ddaec *p) {
    p->allocator->free(p->allocator->ctx, p->fa28);
    WBT_ResetContext(p->q, 0);
    if (p->fa34 != NULL) {
        p->allocator->free(p->allocator->ctx, p->fa34);
        p->fa34 = NULL;
    }
    if (p->cb != NULL) {
        p->cb(p->cbArg, 0, p->cbArg);
    }
    if (p->cb2 != NULL) {
        p->cb2(p);
    }
}

#pragma thumb reset
