/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_AC_GetMemory();

s32 DWC_AC_GetApWepMode(void) {
    s32 t0 = DWCi_AC_GetMemory(1);
    return *(u8 *)(t0 + 0x23);
}

#pragma thumb reset
