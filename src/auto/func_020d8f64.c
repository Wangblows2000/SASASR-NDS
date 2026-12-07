/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d8f64(u8 *p0) {
    return (*(u32 *)((u8 *)p0 + 0x8) + ((*(u32 *)((u8 *)p0 + 0x4) + (0x3c * *(u32 *)p0)) * 0x3c));
}

#pragma thumb reset
