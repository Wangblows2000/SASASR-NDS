#include <nitro/types.h>
#include "libs/NitroSystem/fnd/frameheap.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSystem/fnd/expheap.h"
#include "libs/NitroSystem/fnd/heapcommon.h"
#include "libs/NitroSystem/fnd/list.h"

typedef struct W42HeapHead_AllocFromHead_frameheap W42HeapHead_AllocFromHead_frameheap;
typedef struct W42HeapHead_AllocFromTail_frameheap W42HeapHead_AllocFromTail_frameheap;

struct W42HeapHead_AllocFromHead_frameheap {
    u32 sig;
    W42Link link;
    W42List children;
    u32 start;
    u32 end;
    union {
        u32 word;
        struct {
            u32 opt : 8;
            u32 rest : 24;
        } bits;
    } attr;
};

struct W42HeapHead_AllocFromTail_frameheap {
    u32 sig;
    W42Link link;
    W42List children;
    u32 start;
    u32 end;
    union {
        u32 word;
        struct {
            u32 opt : 8;
            u32 rest : 24;
        } bits;
    } attr;
};

/* intrusive doubly-linked list (link embedded at linkOfs in each object) */

#define W42_LINK(l, o) ((W42Link *)((u8 *)(o) + (l)->linkOfs))

#pragma thumb on
UnkFrmHeap_020c0790 *InitFrameHeap(UnkFrmHeap_020c0790 *h, u32 end, u16 opt) {
    UnkFrmHead_020c0790 *f = &h->frm;
    NNSi_FndInitHeapHead((W42HeapHead_NNSi_FndInitHeapHead *)&h->head, 0x46524d48, (u32)(f + 1), end, opt);
    f->head = h->head.start;
    f->tail = h->head.end;
    f->state = NULL;
    return h;
}
#pragma thumb reset

/* intrusive doubly-linked list (link embedded at linkOfs in each object) */

#pragma thumb on
void *AllocFromHead_frameheap(UnkFrm_020c07bc *f, u32 size, s32 align) {
    u32 mem = ((align - 1) + f->head) & ~(align - 1);
    u32 end = size + mem;
    u16 opt;
    u32 n;
    if (end > f->tail)
        return NULL;
    opt = ((W42HeapHead_AllocFromHead_frameheap *)((u8 *)f - sizeof(W42HeapHead_AllocFromHead_frameheap)))->attr.bits.opt;
    n = end - f->head;
    if (opt & 1)
        MIi_CpuClear32(0, (void *)f->head, n);
    f->head = end;
    return (void *)mem;
}
#pragma thumb reset

/* intrusive doubly-linked list (link embedded at linkOfs in each object) */

#pragma thumb on
void *AllocFromTail_frameheap(UnkFrm_020c07fc *f, u32 size, s32 align) {
    u32 mem = (f->tail - size) & ~(align - 1);
    u16 opt;
    u32 n;
    if (mem < f->head)
        return NULL;
    n = f->tail - mem;
    opt = ((W42HeapHead_AllocFromTail_frameheap *)((u8 *)f - sizeof(W42HeapHead_AllocFromTail_frameheap)))->attr.bits.opt;
    if (opt & 1)
        MIi_CpuClear32(0, (void *)mem, n);
    f->tail = mem;
    return (void *)mem;
}

static inline NNSiFndFrmHeapHead *HeapExt(UnkStruct_020c0838 *heap) {
    return (NNSiFndFrmHeapHead *)((u32)heap + 0x24);
}

void FreeHead(UnkStruct_020c0838 *heap) {
    NNSiFndFrmHeapHead *ext = HeapExt(heap);
    ext->headAllocator = heap->start;
    ext->pState = 0;
}

static inline NNSiFndFrmHeapHead *HeapExt_FreeTail(UnkStruct_020c0848 *heap) {
    return (NNSiFndFrmHeapHead *)((u32)heap + 0x24);
}

void FreeTail(UnkStruct_020c0848 *heap) {
    NNSiFndFrmHeapHead *ext = HeapExt_FreeTail(heap);
    NNSiFndFrmHeapState *s;
    for (s = ext->pState; s != 0; s = s->pPrevState) {
        s->tailAllocator = heap->end;
    }
    ext->tailAllocator = heap->end;
}

void *NNS_FndCreateFrmHeapEx(void *start, u32 size, u16 opt) {
    u32 end = (size + (u32)start) & ~3;
    start = (void *)(((u32)start + 3) & ~3);
    if ((u32)start > end || end - (u32)start < 0x30)
        return NULL;
    return InitFrameHeap(start, end, opt);
}

void NNS_FndDestroyFrmHeap(void) {
    ((s32 (*)())NNSi_FndFinalizeHeap)();
}

void *NNS_FndAllocFromFrmHeapEx(void *heap, u32 size, s32 align) {
    void *f = (u8 *)heap + 0x24;
    if (size == 0)
        size = 1;
    size = (size + 3) & ~3;
    if (align >= 0)
        return AllocFromHead_frameheap(f, size, align);
    return AllocFromTail_frameheap(f, size, -align);
}

void NNS_FndFreeToFrmHeap(s32 p0, s32 p1) {
    if ((1 & (s32)p1) != 0) {
        FreeHead((UnkStruct_020c0838 *)p0);
    }
    if ((2 & (s32)p1) != 0) {
        FreeTail((UnkStruct_020c0848 *)p0);
    }
}

#pragma thumb reset

