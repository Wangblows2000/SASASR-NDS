/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void DWCUtilObj_GetPosition(u8 *p0, s32 p1, u8 *p2, u8 *p3) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    *(u32 *)p2 = ((u32)(0x1ff0000 & *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x8) + ((s32)p1 << 3))) >> 0x10);
    *(u32 *)p3 = ((u32)(*(u32 *)((u8 *)t0 + ((s32)p1 << 3)) << 0x18) >> 0x18);
}

#pragma thumb reset
