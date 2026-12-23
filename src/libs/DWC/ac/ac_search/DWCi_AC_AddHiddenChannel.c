/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_AC_GetMemory();

void DWCi_AC_AddHiddenChannel(s32 p0) {
    s32 t0 = DWCi_AC_GetMemory(0x10);
    s32 t1 = *(u16 *)((u8 *)t0 + 0xd1e);
    s32 v2 = (s32)p0;
    if ((u32)(s32)p0 > (u32)t1) {
        v2 = t1;
    }
    *(u16 *)((u8 *)t0 + 0xd16) = (*(u16 *)((u8 *)t0 + 0xd16) | (1 << (v2 - 0x1)));
}

#pragma thumb reset
