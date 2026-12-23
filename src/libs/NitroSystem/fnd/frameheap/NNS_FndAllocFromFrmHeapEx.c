#include <nitro/types.h>

void *AllocFromHead_frameheap(void *f, u32 size, s32 align);
void *AllocFromTail_frameheap(void *f, u32 size, s32 align);

#pragma thumb on
void *NNS_FndAllocFromFrmHeapEx(void *heap, u32 size, s32 align) {
    void *f = (u8 *)heap + 0x24;
    if (size == 0)
        size = 1;
    size = (size + 3) & ~3;
    if (align >= 0)
        return AllocFromHead_frameheap(f, size, align);
    return AllocFromTail_frameheap(f, size, -align);
}
#pragma thumb reset
