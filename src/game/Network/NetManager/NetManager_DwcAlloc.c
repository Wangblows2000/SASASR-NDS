#include <nitro/types.h>

#pragma thumb on

extern void **data_027e018c;
void *NetHeap_AllocAligned(void *heap, u32 size, u32 align, s32 tag);
void OS_Terminate(void);

void *NetManager_DwcAlloc(void *self, u32 size, u32 align)
{
    void *p = NetHeap_AllocAligned(*data_027e018c, size, align, 0x3c);
    if (p == NULL) {
        OS_Terminate();
    }
    return p;
}

#pragma thumb reset
