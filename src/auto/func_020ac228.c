/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020ac228(u8 *p0) {
    if ((s32)p0 == 0) {
        return 0;
    }
    if (*(u32 *)((u8 *)p0 + 0x4) == 2) {
        return *(u32 *)((u8 *)p0 + 0xc);
    }
    return (s32)((u8 *)p0 + 0xc);
}

#pragma thumb reset
