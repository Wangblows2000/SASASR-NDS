/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_GetMemHeader();

s32 DWCi_GetMemSize(void) {
    s32 t0 = DWCi_GetMemHeader();
    return *(u32 *)((u8 *)t0 + 0x4);
}

#pragma thumb reset
