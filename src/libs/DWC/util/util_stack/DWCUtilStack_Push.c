/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableIrqMask();
s32 FX_ModS32();
s32 OS_Terminate();
s32 OS_EnableIrqMask();

void DWCUtilStack_Push(u8 *p0, s32 p1) {
    s32 t0 = OS_DisableIrqMask(1);
    s32 t1 = FX_ModS32((*(u8 *)((u8 *)p0 + 0x3) + 0x1), *(u16 *)p0);
    s32 t2 = *(u8 *)((u8 *)p0 + 0x2);
    if (t1 == t2) {
        OS_Terminate(t2);
    }
    *(u32 *)((u8 *)((s32)p0 + (*(u8 *)((u8 *)p0 + 0x3) << 2)) + 0x4) = p1;
    *(u8 *)((u8 *)p0 + 0x3) = t1;
    OS_EnableIrqMask(t0);
}

#pragma thumb reset
