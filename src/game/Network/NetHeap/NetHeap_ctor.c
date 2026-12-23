/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Heap_Push();
s32 Heap_Alloc();
s32 NNS_FndCreateExpHeapEx();
s32 Heap_Pop();

s32 NetHeap_ctor(u8 *p0, s32 p1) {
    Heap_Push(0);
    s32 t0 = Heap_Alloc(3, p1);
    *(u32 *)p0 = t0;
    s32 t1 = NNS_FndCreateExpHeapEx(t0, p1, 0);
    *(u32 *)((u8 *)p0 + 0x4) = t1;
    Heap_Pop();
    return (s32)p0;
}

#pragma thumb reset
