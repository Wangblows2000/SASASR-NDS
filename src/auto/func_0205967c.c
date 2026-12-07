/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0205967c(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x34) == 0) {
        return 1;
    }
    *(u8 *)((u8 *)p0 + 0x71) = 0;
    return 0;
}

#pragma thumb reset
