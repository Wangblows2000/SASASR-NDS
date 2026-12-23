#include <nitro/types.h>

typedef struct UnkAlloc_020dd504 {
    void *ctx;
    void *(*alloc)(void *ctx, u32 size, u32 align);
    void (*free)(void *ctx, void *ptr);
} UnkAlloc_020dd504;

typedef struct UnkStruct_020dd504 {
    u32 f000;                           /* 0x000 */
    u32 f004;                           /* 0x004 */
    void *obj;                          /* 0x008 */
    void (*cb)(void *obj, u32 a);       /* 0x00c */
    u8 pad010[0x414 - 0x10];
    void *buf;                          /* 0x414 */
    u32 bufSize;                        /* 0x418 */
    u8 pad41c[0x470 - 0x41c];
    UnkAlloc_020dd504 *allocator;       /* 0x470 */
    u8 pad474[0x750 - 0x474];
    u8 q[4];                            /* 0x750 */
} UnkStruct_020dd504;

void WBT_ResetContext(void *q, u32 a);

#pragma thumb on

void WFS_EndParentContext(UnkStruct_020dd504 *p) {
    if (p->obj != NULL) {
        p->cb(p->obj, 0);
        p->allocator->free(p->allocator->ctx, p->obj);
        p->obj = NULL;
    }
    WBT_ResetContext(p->q, 0);
    if (p->buf != NULL) {
        p->allocator->free(p->allocator->ctx, p->buf);
        p->buf = NULL;
        p->bufSize = 0;
    }
}

#pragma thumb reset
