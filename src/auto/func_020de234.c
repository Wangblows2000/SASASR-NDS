/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212b748[];

s32 func_020de234(void) {
    if (*(u16 *)data_0212b748 != 0) {
        return 0;
    }
    return 3;
}

#pragma thumb reset
