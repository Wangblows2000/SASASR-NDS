/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sMemory_ac_main[];

s32 DWCi_AC_GetError(void) {
    return *(u32 *)((u8 *)*(u32 *)((u8 *)sMemory_ac_main + 0xc) + 0xc);
}

#pragma thumb reset
