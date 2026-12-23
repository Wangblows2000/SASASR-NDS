/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilObj_GetOam(u8 *p0, s32 p1) {
    return (*(u32 *)((u8 *)p0 + 0x8) + ((s32)p1 << 3));
}

#pragma thumb reset
