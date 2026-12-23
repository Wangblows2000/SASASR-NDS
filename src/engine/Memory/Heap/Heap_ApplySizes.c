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

extern UnkHeapState_0203818c gHeapState;
extern s32 gHeapSizes[3];
extern UnkHeap_0203818c gHeaps[3];

void MIi_CpuClear32(s32 v, void *dst, s32 size);

#pragma thumb on

static inline void InitBlk_0203818c(UnkHeap_0203818c *h) {
    UnkBlk_0203818c *b = (UnkBlk_0203818c *)h->base;
    b->heap = h;
    b->prev = NULL;
    b->next = NULL;
    b->used = 0;
    b->magic = 0x1ea7beef;
}

/* same body as Heap_Reset */
static inline void Reset_0203818c(s32 i) {
    gHeaps[i].cur = gHeaps[i].base;
    InitBlk_0203818c(&gHeaps[i]);
}

void Heap_ApplySizes(void) {
    u8 init[3];
    int i;
    s32 size;
    u8 inited;
    u8 *base;

    base = gHeapState.base;
    inited = gHeapState.inited;
    for (i = 0; i < 3; i++) {
        if (inited && i == 0) {
            if (base != gHeaps[i].base || gHeapSizes[i] != gHeaps[i].size) {
                Reset_0203818c(i);
                init[i] = TRUE;
            } else {
                init[i] = FALSE;
            }
        } else {
            init[i] = TRUE;
        }
        base += gHeapSizes[i];
    }
    base = gHeapState.base;
    for (i = 0; i < 3; i++) {
        size = gHeapSizes[i];
        if (init[i]) {
            s32 end = base - gHeapState.base;
            end += size;
            while (end >= 0x2b2c00) {
            }
            gHeaps[i].base = base;
            gHeaps[i].cur = base;
            gHeaps[i].size = size;
            gHeaps[i].top = base + size;
            MIi_CpuClear32(0, gHeaps[i].base, size);
            InitBlk_0203818c(&gHeaps[i]);
        }
        base += size;
    }
    gHeapState.count = 0;
    gHeapState.inited = 1;
}

#pragma thumb reset
