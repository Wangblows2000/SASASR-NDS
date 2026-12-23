/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableIrqMask();
s32 OS_EnableIrqMask();

void DWCUtilList_Remove(u8 *p0) {
    s32 t0 = OS_DisableIrqMask(1);
    *(u32 *)((u8 *)*(u32 *)p0 + 0x4) = *(u32 *)((u8 *)p0 + 0x4);
    s32 t1 = *(u32 *)p0;
    *(u32 *)*(u32 *)((u8 *)p0 + 0x4) = t1;
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)p0 = 0;
    OS_EnableIrqMask(t0, 0, t1);
}

#pragma thumb reset
