/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableIrqMask();
s32 OS_EnableIrqMask();

void DWCUtilList_InsertBefore(u8 *p0, u8 *p1) {
    s32 t0 = OS_DisableIrqMask(1);
    *(u32 *)((u8 *)*(u32 *)p0 + 0x4) = p1;
    s32 t1 = *(u32 *)p0;
    *(u32 *)p1 = t1;
    *(u32 *)((u8 *)p1 + 0x4) = (u32)p0;
    *(u32 *)p0 = (u32)p1;
    OS_EnableIrqMask(t0, t1);
}

#pragma thumb reset
