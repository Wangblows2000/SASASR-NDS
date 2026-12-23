/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MATH_CountLeadingZerosFunc();
s32 WBT_CallPacketRecvHook();

void WFS_CallParentPacketRecvHook(s32 p0, u8 *p1) {
    s32 t0 = MATH_CountLeadingZerosFunc(((*(u32 *)((u8 *)p1 + 0x8) - 0x1) & ~*(u32 *)((u8 *)p1 + 0x8)), ~*(u32 *)((u8 *)p1 + 0x8));
    s32 t1 = *(u32 *)p1;
    s32 t2 = *(u32 *)((u8 *)p1 + 0x4);
    *(u32 *)((u8 *)p0 + 0x474) = (*(u32 *)((u8 *)p0 + 0x474) | (1 << (0x20 - t0)));
    WBT_CallPacketRecvHook(((u8 *)p0 + 0x750), (0x20 - t0), t1, t2);
}

#pragma thumb reset
