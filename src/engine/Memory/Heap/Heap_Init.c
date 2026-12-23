#include <nitro/types.h>

typedef struct {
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
} UnkStruct_02114f5c_02037f88;

extern UnkStruct_02114f5c_02037f88 gHeapState;

void *Heap_AllocFromOs(u32);
void Heap_ApplySizes(UnkStruct_02114f5c_02037f88 *);

#pragma thumb on
void Heap_Init(void)
{
    gHeapState.f4 = 0;
    gHeapState.f1c = 0;
    gHeapState.fc = Heap_AllocFromOs(0x2b2c00);
    while (gHeapState.fc == NULL) {
    }
    gHeapState.f0 = 0;
    gHeapState.f1 = 0;
    gHeapState.f10 = 0xf5800;
    gHeapState.f14 = 0x1bd000;
    gHeapState.f18 = 0x20;
    Heap_ApplySizes(&gHeapState);
}
#pragma thumb reset
