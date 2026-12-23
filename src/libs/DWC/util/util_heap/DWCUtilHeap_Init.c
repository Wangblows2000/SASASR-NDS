/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MI_CpuFill8();
s32 NNS_FndCreateExpHeapEx();
extern u8 sHeap_util_heap[];
s32 OS_Terminate();

void DWCUtilHeap_Init(s32 p0) {
    MI_CpuFill8(p0, 0, 0x40000);
    s32 t0 = NNS_FndCreateExpHeapEx(p0, 0x40000, 0);
    *(u32 *)sHeap_util_heap = t0;
    if (t0 == 0) {
        OS_Terminate(t0, sHeap_util_heap);
    }
}

#pragma thumb reset
