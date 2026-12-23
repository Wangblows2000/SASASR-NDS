#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    void *f4;
} UnkHeap_02043694;

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 s);
void NNS_FndSetGroupIDForExpHeap(void *h, s32 tag);
void *NNS_FndAllocFromExpHeapEx(void *h, u32 size, s32 align);

void *NetHeap_AllocAligned(UnkHeap_02043694 *heap, u32 size, s32 align, s32 tag)
{
    u32 s = OS_DisableInterrupts();
    void *p;
    NNS_FndSetGroupIDForExpHeap(heap->f4, tag);
    p = NNS_FndAllocFromExpHeapEx(heap->f4, size, align);
    OS_RestoreInterrupts(s);
    return p;
}

#pragma thumb reset
