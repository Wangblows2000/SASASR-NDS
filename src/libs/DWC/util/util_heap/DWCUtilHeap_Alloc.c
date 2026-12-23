/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilHeap_AllocRaw();
s32 MI_CpuFill8();

s32 DWCUtilHeap_Alloc(s32 p0) {
    s32 t0 = DWCUtilHeap_AllocRaw();
    MI_CpuFill8(t0, 0, p0);
    return t0;
}

#pragma thumb reset
