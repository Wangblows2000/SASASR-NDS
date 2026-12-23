/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_mb_wm[];

s32 MBi_GetTgid(void) {
    return *(u16 *)((u8 *)*(u32 *)((u8 *)sWork_mb_wm + 0xc) + 0xc);
}

#pragma thumb reset
