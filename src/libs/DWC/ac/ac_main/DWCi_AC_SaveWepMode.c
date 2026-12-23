/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_AC_GetMemory();
s32 DWCi_AC_ToPublicApType();

void DWCi_AC_SaveWepMode(s32 p0) {
    s32 t0 = DWCi_AC_GetMemory(1);
    s32 t1 = DWCi_AC_GetMemory(0x10);
    s32 t2 = DWCi_AC_ToPublicApType(p0);
    *(u8 *)(t0 + 0x23) = ((u32)(*(u8 *)((t1 + (t2 << 8)) + 0xe6) << 0x1e) >> 0x1e);
}

#pragma thumb reset
