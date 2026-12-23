#include <nitro/types.h>

void *InitFrameHeap(void *start, u32 end, u16 opt);

#pragma thumb on
void *NNS_FndCreateFrmHeapEx(void *start, u32 size, u16 opt) {
    u32 end = (size + (u32)start) & ~3;
    start = (void *)(((u32)start + 3) & ~3);
    if ((u32)start > end || end - (u32)start < 0x30)
        return NULL;
    return InitFrameHeap(start, end, opt);
}
#pragma thumb reset
