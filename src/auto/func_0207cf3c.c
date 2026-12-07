/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212027c[];

s32 func_0207cf3c(void) {
    if (*(u32 *)data_0212027c != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
