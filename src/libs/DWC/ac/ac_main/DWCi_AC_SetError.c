/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_AC_GetMemory();
s32 DWCi_AC_GetState();

void DWCi_AC_SetError(s32 p0) {
    s32 t0 = DWCi_AC_GetMemory(1);
    *(u32 *)((u8 *)t0 + 0xc) = p0;
    s32 t1 = DWCi_AC_GetState();
    *(u8 *)((u8 *)t0 + 0xa) = t1;
}

#pragma thumb reset
