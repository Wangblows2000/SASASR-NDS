/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211948c[];

s32 func_0206782c(void) {
    if (*(u32 *)((u8 *)data_0211948c + 0xc) == 0) {
        if (*(u32 *)data_0211948c == 0) {
            return 1;
        }
    }
    return 0;
}

#pragma thumb reset
