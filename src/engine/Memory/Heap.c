#include <nitro/types.h>
#include "engine/Memory/Heap.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_alloc.h"
#include "libs/NitroSDK/os/os_arena.h"
#include "libs/NitroSDK/os/os_init.h"
#include "libs/NitroSDK/os/os_valarm.h"

typedef struct UnkHeapState_0203818c UnkHeapState_0203818c;
typedef struct UnkStruct_02114f5c_02037f88 UnkStruct_02114f5c_02037f88;
typedef struct W9TBlk W9TBlk;

struct W9TBlk {
    u32 tag;               /* 0x00 */
    Heap *heap;   /* 0x04 */
    u8 *prev;              /* 0x08 */
    u32 magic;             /* 0x0c */
};

struct UnkHeapState_0203818c {
    u8 inited;
    u8 topMode;
    u8 pad2[2];
    s32 sp;
    s32 count;
    u8 *base;
};

struct UnkStruct_02114f5c_02037f88 {
    u8 f0;
    u8 f1;
    u8 pad2[2];
    s32 f4;
    s32 f8;
    void *fc;
    u32 f10;
    u32 f14;
    u32 f18;
    s32 f1c;
};

#pragma thumb on
void Heap_Init(void)
{
    (*(UnkStruct_02114f5c_02037f88 *)&gHeapState).f4 = 0;
    (*(UnkStruct_02114f5c_02037f88 *)&gHeapState).f1c = 0;
    (*(UnkStruct_02114f5c_02037f88 *)&gHeapState).fc = Heap_AllocFromOs(0x2b2c00);
    while ((*(UnkStruct_02114f5c_02037f88 *)&gHeapState).fc == NULL) {
    }
    (*(UnkStruct_02114f5c_02037f88 *)&gHeapState).f0 = 0;
    (*(UnkStruct_02114f5c_02037f88 *)&gHeapState).f1 = 0;
    (*(UnkStruct_02114f5c_02037f88 *)&gHeapState).f10 = 0xf5800;
    (*(UnkStruct_02114f5c_02037f88 *)&gHeapState).f14 = 0x1bd000;
    (*(UnkStruct_02114f5c_02037f88 *)&gHeapState).f18 = 0x20;
    ((void (*)(UnkStruct_02114f5c_02037f88 *))Heap_ApplySizes)(&(*(UnkStruct_02114f5c_02037f88 *)&gHeapState));
}

void Heap_SetSize(s32 p0, s32 p1) {
    s32 v0 = (s32)p1;
    if ((u32)(s32)p1 < (u32)0x14) {
        v0 = 0x14;
    }
    *(u32 *)((u8 *)gHeapSizes + ((s32)p0 << 2)) = ((v0 + 0x1f) & ~0x1f);
}

void Heap_Push(s32 p0) {
    s32 t0 = (*(u32 *)((u8 *)((u8 *)&gHeapState) + 0x4) + 0x1);
    *(u32 *)((u8 *)((u8 *)&gHeapState) + 0x4) = t0;
    *(u32 *)((u8 *)gHeapStack + (t0 << 2)) = p0;
}

s32 Heap_Pop(void) {
    *(u32 *)((u8 *)((u8 *)&gHeapState) + 0x4) = (*(u32 *)((u8 *)((u8 *)&gHeapState) + 0x4) - 0x1);
    return (s32)((u8 *)&gHeapState);
}

void Heap_unk_02038008(void) {
}

#pragma thumb reset

/* Simple stack/top allocator around gHeapState / gHeaps */
#define W9_HEAP_TOP_MAGIC 0x2b3cea12
#define W9_HEAP_BLK_MAGIC 0x1ea7beef

#pragma thumb on
void Heap_Reset(s32 i)
{
    HeapBlock *b;
    gHeaps[i].cur = (HeapBlock *)gHeaps[i].base;
    b = (HeapBlock *)gHeaps[i].base;
    b->heap = &gHeaps[i];
    b->prev = NULL;
    b->next = NULL;
    b->tag = 0;
    b->magic = W9_HEAP_BLK_MAGIC;
}
#pragma thumb reset

/* Simple stack/top allocator around gHeapState / gHeaps */

#pragma thumb on

void *Heap_Alloc(u32 tag, u32 size) {
    if (gHeapState.topMode) {
        Heap *h = &gTempHeap;
        W9TBlk *old = (W9TBlk *)h->tempTop;
        size = ((size + 0x1f) & ~0x1f) + 0x10;
        h->tempTop = (u8 *)old - size;
        ((W9TBlk *)h->tempTop)->prev = (u8 *)old;
        ((W9TBlk *)h->tempTop)->heap = h;
        ((W9TBlk *)h->tempTop)->magic = W9_HEAP_TOP_MAGIC;
        ((W9TBlk *)h->tempTop)->tag = tag;
        gHeapState.count++;
        return h->tempTop + 0x10;
    } else {
        Heap *h;
        HeapBlock *b;
        HeapBlock *n;
        void *ret;
        size = (size + 3) & ~3;
        h = &gHeaps[gHeapStack[gHeapState.sp]];
        b = h->cur;
        ret = b + 1;
        n = (HeapBlock *)((u8 *)ret + size);
        while ((u8 *)(n + 1) >= h->base + h->size) {
#ifdef PLATFORM_DC
            extern void dc_heap_full(u32 tag, u32 size, const void *heap);
            dc_heap_full(tag, size, h);
#endif
        }
        b->tag = tag;
        n->heap = h;
        n->prev = b;
        n->next = 0;
        n->tag = 0;
        n->magic = W9_HEAP_BLK_MAGIC;
        b->next = n;
        h->cur = n;
        return ret;
    }
}

#pragma thumb reset

/* Simple stack/top allocator around gHeapState / gHeaps */

#pragma thumb on

static inline void w9_reset(Heap *hp) {
    u32 *w = (u32 *)hp;
    w[2] = w[0] + w[3];
}

void Heap_Free(void *self, void *ptr) {
    if (ptr == 0) return;
    if (((u32 *)ptr)[-1] == W9_HEAP_TOP_MAGIC) {
        Heap *h;
        W9TBlk *t;
        W9TBlk *b;
        b = (W9TBlk *)ptr - 1;
        ((W9TBlk *)ptr - 1)->tag = 0;
        h = b->heap;
        if (gHeapState.count != 0) gHeapState.count--;
        if ((u8 *)b == b->heap->tempTop) b->heap->tempTop = b->prev;
        if (gHeapState.count == 0) {
w9_reset(&gTempHeap);
            gHeapState.count = 0;
        } else {
            while ((t = (W9TBlk *)h->tempTop)->tag == 0 && (u8 *)t != h->base + h->size) {
                h->tempTop = t->prev;
            }
        }
    } else {
        HeapBlock *b = (HeapBlock *)ptr - 1;
        HeapBlock *p;
        HeapBlock *n;
        HeapBlock *q;
        HeapBlock *cur;
        b->tag = 0;
        p = b;
        while ((q = p->prev) != 0 && q->tag == 0) p = q;
        n = p->next;
        cur = b->heap->cur;
        while (n != cur && n->tag == 0) n = n->next;
        if (n == cur) {
            p->prev = q;
            p->next = 0;
            p->tag = 0;
            p->magic = W9_HEAP_BLK_MAGIC;
            b->heap->cur = p;
        }
    }
}

static inline void InitBlk_0203818c(Heap *h) {
    HeapBlock *b = (HeapBlock *)h->base;
    b->heap = h;
    b->prev = NULL;
    b->next = NULL;
    b->tag = 0;
    b->magic = 0x1ea7beef;
}

/* same body as Heap_Reset */
static inline void Reset_0203818c(s32 i) {
    gHeaps[i].cur = (HeapBlock *)gHeaps[i].base;
    InitBlk_0203818c(&gHeaps[i]);
}

void Heap_ApplySizes(void) {
    u8 init[3];
    int i;
    s32 size;
    u8 inited;
    u8 *base;

    base = (*(UnkHeapState_0203818c *)&gHeapState).base;
    inited = (*(UnkHeapState_0203818c *)&gHeapState).inited;
    for (i = 0; i < 3; i++) {
        if (inited && i == 0) {
            if (base != gHeaps[i].base || ((s32 *)gHeapSizes)[i] != gHeaps[i].size) {
                Reset_0203818c(i);
                init[i] = TRUE;
            } else {
                init[i] = FALSE;
            }
        } else {
            init[i] = TRUE;
        }
        base += ((s32 *)gHeapSizes)[i];
    }
    base = (*(UnkHeapState_0203818c *)&gHeapState).base;
    for (i = 0; i < 3; i++) {
        size = ((s32 *)gHeapSizes)[i];
        if (init[i]) {
            s32 end = base - (*(UnkHeapState_0203818c *)&gHeapState).base;
            end += size;
            while (end >= 0x2b2c00) {
            }
            gHeaps[i].base = base;
            gHeaps[i].cur = (HeapBlock *)base;
            gHeaps[i].size = size;
            gHeaps[i].tempTop = base + size;
            MIi_CpuClear32(0, gHeaps[i].base, size);
            InitBlk_0203818c(&gHeaps[i]);
        }
        base += size;
    }
    (*(UnkHeapState_0203818c *)&gHeapState).count = 0;
    (*(UnkHeapState_0203818c *)&gHeapState).inited = 1;
}

#pragma thumb reset

/* Simple stack/top allocator around gHeapState / gHeaps */

#pragma thumb on

void *Heap_AllocTemp(u32 tag, u32 size) {
    Heap *h = &gTempHeap;
    u8 *old;
    size = ((size + 0x1f) & ~0x1f) + 0x10;
    old = h->tempTop;
    h->tempTop = old - size;
    ((W9TBlk *)h->tempTop)->prev = (u8 *)old;
    ((W9TBlk *)h->tempTop)->heap = h;
    ((W9TBlk *)h->tempTop)->magic = W9_HEAP_TOP_MAGIC;
    ((W9TBlk *)h->tempTop)->tag = tag;
    gHeapState.count++;
    return h->tempTop + 0x10;
}

#pragma thumb reset

/* Simple stack/top allocator around gHeapState / gHeaps */

#pragma thumb on

/* same helper as in Heap_Free */
static inline void ResetTop_020382b0(Heap *hp) {
    u32 *w = (u32 *)hp;
    w[2] = w[0] + w[3];
}

void Heap_FreeTemp(void *self, void *ptr) {
    W9TBlk *t;
    W9TBlk *b;
    Heap *h;

    b = (W9TBlk *)ptr - 1;
    ((W9TBlk *)ptr - 1)->tag = 0;
    h = b->heap;
    if (gHeapState.count != 0) gHeapState.count--;
    if ((u8 *)b == b->heap->tempTop) b->heap->tempTop = b->prev;
    if (gHeapState.count == 0) {
        ResetTop_020382b0(&gTempHeap);
        gHeapState.count = 0;
    } else {
        while ((t = (W9TBlk *)h->tempTop)->tag == 0 && (u8 *)t != h->base + h->size) {
            h->tempTop = t->prev;
        }
    }
}

#pragma thumb reset

/* Simple stack/top allocator around gHeapState / gHeaps */

#pragma thumb on
#pragma opt_propagation off
void Heap_ResetTemp(void)
{
    Heap *h = &gTempHeap;
    h->tempTop = h->base + h->size;
    gHeapState.count = 0;
}
#pragma opt_propagation reset

void *_Znwm(u32 p0) {
    return Heap_Alloc(1, p0);
}

s32 _ZnwmPv(s32 p0, s32 p1) {
    return (s32)p1;
}

void *_Znam(u32 p0) {
    return Heap_Alloc(2, p0);
}

void _ZdlPv(void *p0) {
    Heap_Free((void *)1, p0);
}

void _ZdaPv(void *p0) {
    Heap_Free((void *)2, p0);
}

void NitroStartUp(void) {
    u32 lo;
    u32 hi;
    s32 heap;
    OS_Init();
    lo = OS_GetArenaLo(0);
    hi = OS_GetArenaHi(0);
    lo = (u32)OS_InitAlloc(0, (W49HeapInfo *)lo, (void *)hi, 1);
    OS_SetArenaLo(0, lo);
    lo = (lo + 0x1f) & ~0x1f;
    hi = (hi + 0x1f) & ~0x1f;
    heap = OS_CreateHeap(0, (void *)lo, (void *)hi);
    sOsHeap = heap;
    OS_SetCurrentHeap(0, heap);
    OS_SetArenaLo(0, hi);
    Heap_Init();
}

void *Heap_AllocFromOs(s32 p0) {
    return (void *)OS_AllocFromHeap(0, *(u32 *)((u8 *)&sOsHeap), p0);
}

#pragma thumb reset

