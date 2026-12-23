#include <nitro/types.h>

typedef struct UnkAlloc_020dd5f4 {
    void *ctx;
    void *(*alloc)(void *ctx, u32 size, u32 align);
    void (*free)(void *ctx, void *ptr);
} UnkAlloc_020dd5f4;

typedef struct UnkStruct_020dd5f4 {
    u8 pad000[8];
    UnkAlloc_020dd5f4 *allocator;       /* 0x008 */
    u8 pad00c[0x2fc - 0xc];
    u32 f2fc;                           /* 0x2fc */
    s16 f300;                           /* 0x300 */
    s16 f302;                           /* 0x302 */
    u8 pad304[0x728 - 0x304];
    void *f728;                         /* 0x728 */
    u8 pad72c[0xa28 - 0x72c];
    void *buf;                          /* 0xa28 */
    u32 size;                           /* 0xa2c */
} UnkStruct_020dd5f4;

void OS_Terminate(void);

#pragma thumb on

void WFSi_ReallocBitmap(UnkStruct_020dd5f4 *p, s32 n) {
    if (n < 0) {
        n = p->size;
        p->size = 0;
    }
    if (p->size < (u32)n) {
        int len = p->f2fc == 0 ? p->f302 : p->f300;
        UnkAlloc_020dd5f4 *a;
        void *b;
        p->size = n;
        p->allocator->free(p->allocator->ctx, p->buf);
        len -= 14;
        a = p->allocator;
        b = a->alloc(a->ctx, (((u32)(n + len - 1) / len + 0x1f) & ~3) << 2, 4);
        p->buf = b;
        if (b == NULL) {
            OS_Terminate();
        }
        p->f728 = p->buf;
    }
}

#pragma thumb reset
