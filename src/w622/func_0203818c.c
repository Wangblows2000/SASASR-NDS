#include <nitro/types.h>

typedef struct {
    u8 inited;
    u8 topMode;
    u8 pad2[2];
    s32 sp;
    s32 count;
    u8 *base;
} UnkHeapState_0203818c;

typedef struct {
    u8 *base;
    void *cur;
    u8 *top;
    s32 size;
} UnkHeap_0203818c;

typedef struct UnkBlk_0203818c {
    UnkHeap_0203818c *heap;
    struct UnkBlk_0203818c *prev;
    struct UnkBlk_0203818c *next;
    u32 used;
    u32 magic;
} UnkBlk_0203818c;

extern UnkHeapState_0203818c data_02114f5c;
extern s32 data_02114f6c[3];
extern UnkHeap_0203818c data_02114f98[3];

void func_020d5074(s32 v, void *dst, s32 size);

#pragma thumb on

static inline void InitBlk_0203818c(UnkHeap_0203818c *h) {
    UnkBlk_0203818c *b = (UnkBlk_0203818c *)h->base;
    b->heap = h;
    b->prev = NULL;
    b->next = NULL;
    b->used = 0;
    b->magic = 0x1ea7beef;
}

/* same body as func_0203800c */
static inline void Reset_0203818c(s32 i) {
    data_02114f98[i].cur = data_02114f98[i].base;
    InitBlk_0203818c(&data_02114f98[i]);
}

void func_0203818c(void) {
    u8 init[3];
    int i;
    s32 size;
    u8 inited;
    u8 *base;

    base = data_02114f5c.base;
    inited = data_02114f5c.inited;
    for (i = 0; i < 3; i++) {
        if (inited && i == 0) {
            if (base != data_02114f98[i].base || data_02114f6c[i] != data_02114f98[i].size) {
                Reset_0203818c(i);
                init[i] = TRUE;
            } else {
                init[i] = FALSE;
            }
        } else {
            init[i] = TRUE;
        }
        base += data_02114f6c[i];
    }
    base = data_02114f5c.base;
    for (i = 0; i < 3; i++) {
        size = data_02114f6c[i];
        if (init[i]) {
            s32 end = base - data_02114f5c.base;
            end += size;
            while (end >= 0x2b2c00) {
            }
            data_02114f98[i].base = base;
            data_02114f98[i].cur = base;
            data_02114f98[i].size = size;
            data_02114f98[i].top = base + size;
            func_020d5074(0, data_02114f98[i].base, size);
            InitBlk_0203818c(&data_02114f98[i]);
        }
        base += size;
    }
    data_02114f5c.count = 0;
    data_02114f5c.inited = 1;
}

#pragma thumb reset
